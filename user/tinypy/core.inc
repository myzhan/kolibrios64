; Generated native x86-64 assembly.
kexit:
        push rbp
        mov rbp, rsp
        movsxd rsi, edi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
abort:
        push rbp
        mov rbp, rsp
        lea rsi, [pyt_L_str]
        push 2
        pop rdi
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call kexit
fprintf:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 2512
        mov r10, rsi
        lea rsi, [rbp - 224]
        mov qword[rsi + 16], rdx
        mov qword[rsi + 24], rcx
        mov qword[rsi + 32], r8
        mov qword[rsi + 40], r9
        test al, al
        je pyt_LBB2_2
        movaps dqword[rbp - 176], xmm0
        movaps dqword[rbp - 160], xmm1
        movaps dqword[rbp - 144], xmm2
        movaps dqword[rbp - 128], xmm3
        movaps dqword[rbp - 112], xmm4
        movaps dqword[rbp - 96], xmm5
        movaps dqword[rbp - 80], xmm6
        movaps dqword[rbp - 64], xmm7
pyt_LBB2_2:
        lea rcx, [rbp - 48]
        mov qword[rcx + 16], rsi
        lea rax, [rbp + 16]
        mov qword[rcx + 8], rax
        mov rax, 206158430224
        mov qword[rcx], rax
        lea rbx, [rbp - 2528]
        mov esi, 2304
        mov rdi, rbx
        mov rdx, r10
        call vsnprintf
        mov r14d, eax
        mov rdi, rbx
        call fputs
        mov eax, r14d
        add rsp, 2512
        pop rbx
        pop r14
        pop rbp
        ret
malloc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp rdi, 8388591
        jbe pyt_LBB3_2
        xor r14d, r14d
        jmp pyt_LBB3_9
pyt_LBB3_2:
        add rdi, 16
        call class_for
        push 1
        pop r15
        mov ecx, eax
        shl r15, cl
        mov r12d, eax
        lea r13, [bins]
        mov r14, qword[r13 + 8*r12]
        test r14, r14
        jne pyt_LBB3_8
        cmp r15, 4097
        mov ebx, 4096
        cmovae rbx, r15
        xor r14d, r14d
        push 10
        pop rdi
        push 48
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle pyt_LBB3_9
        sub rax, r15
pyt_LBB3_5:
        test rbx, rbx
        je pyt_LBB3_7
        lea rcx, [rax + rbx]
        mov rdx, qword[r13 + 8*r12]
        mov qword[rax + rbx], rdx
        sub rbx, r15
        mov qword[r13 + 8*r12], rcx
        jmp pyt_LBB3_5
pyt_LBB3_7:
        mov r14, qword[r13 + 8*r12]
pyt_LBB3_8:
        mov rax, qword[r14]
        mov qword[r13 + 8*r12], rax
        mov qword[r14 + 8], r15
        add r14, 16
pyt_LBB3_9:
        mov rax, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
class_for:
        push rbp
        mov rbp, rsp
        push 4
        pop rcx
        push 1
        pop rax
pyt_LBB4_1:
        inc ecx
        mov rdx, rax
        shl rdx, cl
        cmp rdx, rdi
        jb pyt_LBB4_1
        mov eax, ecx
        pop rbp
        ret
free:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test rdi, rdi
        je pyt_LBB5_3
        mov rbx, rdi
        mov rdi, qword[rdi - 8]
        add rbx, -16
        cmp rdi, 65536
        jb pyt_LBB5_2
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
pyt_LBB5_2:
        call class_for
        mov eax, eax
        lea rcx, [bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
pyt_LBB5_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
realloc:
        test rdi, rdi
        je pyt_LBB6_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        test rsi, rsi
        je pyt_LBB6_2
        mov r14, qword[rbx - 8]
        add r14, -16
        cmp rsi, r14
        jbe pyt_LBB6_7
        mov rdi, rsi
        call malloc
        test rax, rax
        je pyt_LBB6_5
        mov r15, rax
        mov rdi, rax
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov rdi, rbx
        call free
        mov rbx, r15
        jmp pyt_LBB6_7
pyt_LBB6_8:
        mov rdi, rsi
        jmp malloc
pyt_LBB6_2:
        mov rdi, rbx
        call free
pyt_LBB6_5:
        xor ebx, ebx
pyt_LBB6_7:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
memmove:
        push rbp
        mov rbp, rsp
        cmp rdi, rsi
        jbe pyt_LBB7_5
        mov rax, rdx
pyt_LBB7_2:
        sub rax, 1
        jb pyt_LBB7_4
        mov cl, byte[rsi + rdx - 1]
        mov byte[rdi + rdx - 1], cl
        mov rdx, rax
        jmp pyt_LBB7_2
pyt_LBB7_5:
        pop rbp
        jmp memcpy
pyt_LBB7_4:
        mov rax, rdi
        pop rbp
        ret
memcmp:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
pyt_LBB8_1:
        cmp rdx, rcx
        je pyt_LBB8_4
        movzx r8d, byte[rdi + rcx]
        movzx r9d, byte[rsi + rcx]
        inc rcx
        cmp r8b, r9b
        je pyt_LBB8_1
        sub r8d, r9d
        mov eax, r8d
pyt_LBB8_4:
        pop rbp
        ret
strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
pyt_LBB9_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne pyt_LBB9_1
        pop rbp
        ret
strcmp:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
pyt_LBB10_1:
        movzx eax, byte[rdi + rcx]
        mov dl, byte[rsi + rcx]
        test eax, eax
        je pyt_LBB10_4
        cmp al, dl
        jne pyt_LBB10_4
        inc rcx
        jmp pyt_LBB10_1
pyt_LBB10_4:
        movzx ecx, dl
        sub eax, ecx
        pop rbp
        ret
strncmp:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
pyt_LBB11_1:
        cmp rdx, rcx
        je pyt_LBB11_5
        movzx r8d, byte[rdi + rcx]
        mov r9b, byte[rsi + rcx]
        test r8d, r8d
        je pyt_LBB11_4
        inc rcx
        cmp r8b, r9b
        je pyt_LBB11_1
pyt_LBB11_4:
        movzx eax, r9b
        sub r8d, eax
        mov eax, r8d
pyt_LBB11_5:
        pop rbp
        ret
strcpy:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call strlen
        lea rdx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp memcpy
strcat:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call strlen
        lea rdi, [rax + r14]
        mov rsi, rbx
        call strcpy
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
strchr:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        movsx ecx, sil
pyt_LBB14_1:
        movsx edx, byte[rax]
        cmp ecx, edx
        je pyt_LBB14_4
        inc rax
        test dl, dl
        jne pyt_LBB14_1
        xor eax, eax
pyt_LBB14_4:
        pop rbp
        ret
strrchr:
        push rbp
        mov rbp, rsp
        movsx ecx, sil
        xor eax, eax
pyt_LBB15_1:
        movsx edx, byte[rdi]
        cmp ecx, edx
        cmove rax, rdi
        inc rdi
        test edx, edx
        jne pyt_LBB15_1
        pop rbp
        ret
fputs:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call strlen
        mov rdi, rbx
        mov rsi, rax
        call output
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
output:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov r13d, 512
        push 14
        pop r15
        push 1
        pop r12
pyt_LBB17_1:
        test rbx, rbx
        je pyt_LBB17_3
        cmp rbx, r13
        mov ecx, 512
        cmovb rcx, rbx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        xor r8d, r8d
        call native_call
        sub rbx, rax
        add r14, rax
        test rax, rax
        jg pyt_LBB17_1
pyt_LBB17_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fputc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        lea rdi, [rbp - 9]
        mov byte[rdi], bl
        push 1
        pop rsi
        call output
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
fflush:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
vsnprintf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r8, rdx
        lea r15, [rbp - 49]
        xor r13d, r13d
        push 8
        pop rbx
        xor r9d, r9d
pyt_LBB20_1:
        movzx edx, byte[r8]
        cmp edx, 37
        je pyt_LBB20_6
        test edx, edx
        je pyt_LBB20_84
        lea rax, [r9 + 1]
        cmp rax, rsi
        jae pyt_LBB20_5
        mov byte[rdi + r9], dl
        jmp pyt_LBB20_5
pyt_LBB20_6:
        mov r11b, byte[r8 + 1]
        cmp r11b, 42
        jne pyt_LBB20_7
        mov edx, dword[rcx]
        cmp rdx, 40
        ja pyt_LBB20_12
        mov rax, rdx
        add rax, qword[rcx + 16]
        add edx, 8
        mov dword[rcx], edx
        jmp pyt_LBB20_13
pyt_LBB20_7:
        inc r8
        xor r12d, r12d
        mov eax, r11d
pyt_LBB20_8:
        lea edx, [rax - 48]
        cmp dl, 9
        ja pyt_LBB20_14
        movzx eax, al
        imul edx, r12d, 10
        lea r12d, [rdx + rax]
        add r12d, -48
        mov al, byte[r8 + 1]
        inc r8
        jmp pyt_LBB20_8
pyt_LBB20_12:
        mov rax, qword[rcx + 8]
        lea rdx, [rax + 8]
        mov qword[rcx + 8], rdx
pyt_LBB20_13:
        add r8, 2
        mov r12d, dword[rax]
        mov al, byte[r8]
pyt_LBB20_14:
        cmp al, 46
        jne pyt_LBB20_15
        mov al, byte[r8 + 1]
        cmp al, 42
        jne pyt_LBB20_17
        mov edx, dword[rcx]
        cmp rdx, 40
        ja pyt_LBB20_22
        mov rax, rdx
        add rax, qword[rcx + 16]
        add edx, 8
        mov dword[rcx], edx
        jmp pyt_LBB20_23
pyt_LBB20_15:
        push -1
        pop rdx
        jmp pyt_LBB20_24
pyt_LBB20_17:
        inc r8
        xor edx, edx
pyt_LBB20_18:
        lea r10d, [rax - 48]
        cmp r10b, 9
        ja pyt_LBB20_24
        movzx eax, al
        imul edx, edx, 10
        add edx, eax
        add edx, -48
        mov al, byte[r8 + 1]
        inc r8
        jmp pyt_LBB20_18
pyt_LBB20_22:
        mov rax, qword[rcx + 8]
        lea rdx, [rax + 8]
        mov qword[rcx + 8], rdx
pyt_LBB20_23:
        add r8, 2
        mov edx, dword[rax]
pyt_LBB20_24:
        mov r14b, 1
        xor r10d, r10d
pyt_LBB20_25:
        movzx eax, byte[r8]
        cmp eax, 108
        je pyt_LBB20_87
        cmp eax, 122
        jne pyt_LBB20_27
pyt_LBB20_87:
        inc r8
        mov r10b, 1
        xor r14d, r14d
        jmp pyt_LBB20_25
pyt_LBB20_27:
        test eax, eax
        je pyt_LBB20_84
        cmp eax, 37
        je pyt_LBB20_44
        cmp eax, 99
        je pyt_LBB20_40
        cmp eax, 111
        je pyt_LBB20_57
        cmp eax, 115
        jne pyt_LBB20_45
        mov r10d, dword[rcx]
        cmp r10, 40
        ja pyt_LBB20_34
        mov rax, r10
        add rax, qword[rcx + 16]
        add r10d, 8
        mov dword[rcx], r10d
        jmp pyt_LBB20_35
pyt_LBB20_40:
        mov edx, dword[rcx]
        cmp rdx, 40
        ja pyt_LBB20_42
        mov rax, rdx
        add rax, qword[rcx + 16]
        add edx, 8
        mov dword[rcx], edx
        jmp pyt_LBB20_43
pyt_LBB20_45:
        mov edx, eax
        and dl, -33
        cmp dl, 88
        push 10
        pop rbx
        push 16
        pop rdx
        cmove rbx, rdx
        cmp al, 112
        cmove rbx, rdx
        cmp eax, 105
        je pyt_LBB20_47
        cmp eax, 100
        jne pyt_LBB20_57
pyt_LBB20_47:
        mov edx, dword[rcx]
        test r14b, 1
        je pyt_LBB20_48
        cmp edx, 40
        ja pyt_LBB20_54
        mov r10, rdx
        add r10, qword[rcx + 16]
        add edx, 8
        mov dword[rcx], edx
        jmp pyt_LBB20_55
pyt_LBB20_57:
        cmp al, 112
        setne r14b
        not r10b
        mov edx, dword[rcx]
        test r10b, r14b
        jne pyt_LBB20_62
        cmp edx, 40
        ja pyt_LBB20_60
        mov r10, rdx
        add r10, qword[rcx + 16]
        add edx, 8
        mov dword[rcx], edx
        jmp pyt_LBB20_61
pyt_LBB20_62:
        cmp edx, 40
        ja pyt_LBB20_64
        mov r10, rdx
        add r10, qword[rcx + 16]
        add edx, 8
        mov dword[rcx], edx
        jmp pyt_LBB20_65
pyt_LBB20_42:
        mov rax, qword[rcx + 8]
        lea rdx, [rax + 8]
        mov qword[rcx + 8], rdx
pyt_LBB20_43:
        mov al, byte[rax]
pyt_LBB20_44:
        mov byte[rbp - 49], al
        mov r14, r15
        push 1
        pop rax
        jmp pyt_LBB20_73
pyt_LBB20_34:
        mov rax, qword[rcx + 8]
        lea r10, [rax + 8]
        mov qword[rcx + 8], r10
pyt_LBB20_35:
        mov r14, qword[rax]
        test r14, r14
        lea rax, [pyt_L_str_1]
        cmove r14, rax
        xor eax, eax
pyt_LBB20_36:
        test edx, edx
        sets r10b
        cmp eax, edx
        setl bl
        or bl, r10b
        cmp bl, 1
        jne pyt_LBB20_37
        movsxd r10, eax
        cmp byte[r14 + r10], 0
        je pyt_LBB20_37
        inc eax
        jmp pyt_LBB20_36
pyt_LBB20_37:
        push 8
        pop rbx
        jmp pyt_LBB20_73
pyt_LBB20_60:
        mov r10, qword[rcx + 8]
        lea rdx, [r10 + 8]
        mov qword[rcx + 8], rdx
pyt_LBB20_61:
        mov r10, qword[r10]
        jmp pyt_LBB20_66
pyt_LBB20_64:
        mov r10, qword[rcx + 8]
        lea rdx, [r10 + 8]
        mov qword[rcx + 8], rdx
pyt_LBB20_65:
        mov r10d, dword[r10]
pyt_LBB20_66:
        mov r15b, 1
        jmp pyt_LBB20_67
pyt_LBB20_48:
        cmp edx, 40
        ja pyt_LBB20_50
        mov r10, qword[rcx + 16]
        add r10, rdx
        add edx, 8
        mov dword[rcx], edx
        jmp pyt_LBB20_51
pyt_LBB20_54:
        mov r10, qword[rcx + 8]
        lea rdx, [r10 + 8]
        mov qword[rcx + 8], rdx
pyt_LBB20_55:
        movsxd rdx, dword[r10]
        jmp pyt_LBB20_56
pyt_LBB20_50:
        mov r10, qword[rcx + 8]
        lea rdx, [r10 + 8]
        mov qword[rcx + 8], rdx
pyt_LBB20_51:
        mov rdx, qword[r10]
pyt_LBB20_56:
        mov r10, rdx
        neg r10
        cmovs r10, rdx
        test rdx, rdx
        setns r15b
pyt_LBB20_67:
        cmp al, 88
        lea r13, [pyt_L_str_3]
        lea rax, [pyt_L_str_2]
        cmove r13, rax
        lea r14, [rbp - 49]
pyt_LBB20_68:
        mov rax, r10
        xor edx, edx
        div rbx
        mov dl, byte[r13 + rdx]
        mov byte[r14], dl
        dec r14
        cmp rbx, r10
        mov r10, rax
        jbe pyt_LBB20_68
        test r15b, r15b
        je pyt_LBB20_71
        inc r14
        jmp pyt_LBB20_72
pyt_LBB20_71:
        mov byte[r14], 45
pyt_LBB20_72:
        lea rax, [rbp - 48]
        lea r15, [rbp - 49]
        xor r13d, r13d
        push 8
        pop rbx
        sub eax, r14d
pyt_LBB20_73:
        cmp r11b, 48
        sete dl
        shl dl, 4
        or dl, 32
pyt_LBB20_74:
        cmp r12d, eax
        jle pyt_LBB20_75
        lea r10, [r9 + 1]
        cmp r10, rsi
        jae pyt_LBB20_82
        mov byte[rdi + r9], dl
pyt_LBB20_82:
        dec r12d
        mov r9, r10
        jmp pyt_LBB20_74
pyt_LBB20_75:
        test eax, eax
        cmovle eax, r13d
        neg rax
        push 1
        pop rdx
pyt_LBB20_76:
        lea r10, [rax + rdx]
        cmp r10, 1
        je pyt_LBB20_83
        lea r10, [r9 + 1]
        cmp r10, rsi
        jae pyt_LBB20_79
        mov r11b, byte[r14 + rdx - 1]
        mov byte[rdi + r9], r11b
pyt_LBB20_79:
        inc rdx
        mov r9, r10
        jmp pyt_LBB20_76
pyt_LBB20_83:
        mov rax, r9
pyt_LBB20_5:
        inc r8
        mov r9, rax
        jmp pyt_LBB20_1
pyt_LBB20_84:
        test rsi, rsi
        je pyt_LBB20_86
        lea rax, [rsi - 1]
        cmp r9, rsi
        cmovb rax, r9
        mov byte[rdi + rax], 0
pyt_LBB20_86:
        mov eax, r9d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
snprintf:
        push rbp
        mov rbp, rsp
        sub rsp, 208
        lea r10, [rbp - 208]
        mov qword[r10 + 24], rcx
        mov qword[r10 + 32], r8
        mov qword[r10 + 40], r9
        test al, al
        je pyt_LBB21_2
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
pyt_LBB21_2:
        lea rcx, [rbp - 32]
        mov qword[rcx + 16], r10
        lea rax, [rbp + 16]
        mov qword[rcx + 8], rax
        mov rax, 206158430232
        mov qword[rcx], rax
        call vsnprintf
        add rsp, 208
        pop rbp
        ret
sprintf:
        push rbp
        mov rbp, rsp
        sub rsp, 208
        mov r10, rsi
        lea rsi, [rbp - 208]
        mov qword[rsi + 16], rdx
        mov qword[rsi + 24], rcx
        mov qword[rsi + 32], r8
        mov qword[rsi + 40], r9
        test al, al
        je pyt_LBB22_2
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
pyt_LBB22_2:
        lea rcx, [rbp - 32]
        mov qword[rcx + 16], rsi
        lea rax, [rbp + 16]
        mov qword[rcx + 8], rax
        mov rax, 206158430224
        mov qword[rcx], rax
        push -1
        pop rsi
        mov rdx, r10
        call vsnprintf
        add rsp, 208
        pop rbp
        ret
printf:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 2512
        mov r10, rdi
        lea rdi, [rbp - 224]
        mov qword[rdi + 8], rsi
        mov qword[rdi + 16], rdx
        mov qword[rdi + 24], rcx
        mov qword[rdi + 32], r8
        mov qword[rdi + 40], r9
        test al, al
        je pyt_LBB23_2
        movaps dqword[rbp - 176], xmm0
        movaps dqword[rbp - 160], xmm1
        movaps dqword[rbp - 144], xmm2
        movaps dqword[rbp - 128], xmm3
        movaps dqword[rbp - 112], xmm4
        movaps dqword[rbp - 96], xmm5
        movaps dqword[rbp - 80], xmm6
        movaps dqword[rbp - 64], xmm7
pyt_LBB23_2:
        lea rcx, [rbp - 48]
        mov qword[rcx + 16], rdi
        lea rax, [rbp + 16]
        mov qword[rcx + 8], rax
        mov rax, 206158430216
        mov qword[rcx], rax
        lea rbx, [rbp - 2528]
        mov esi, 2304
        mov rdi, rbx
        mov rdx, r10
        call vsnprintf
        mov r14d, eax
        mov rdi, rbx
        call fputs
        mov eax, r14d
        add rsp, 2512
        pop rbx
        pop r14
        pop rbp
        ret
open:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea ecx, [rax + 1]
        test rax, rax
        push -1
        pop rax
        cmovns eax, ecx
        pop rbp
        ret
close:
        push rbp
        mov rbp, rsp
        dec edi
        movsxd rsi, edi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
read:
        push rbp
        mov rbp, rsp
        mov rcx, rdx
        mov rdx, rsi
        dec edi
        movsxd rsi, edi
        push 5
        pop rdi
        xor r8d, r8d
        call native_call
        test rax, rax
        js pyt_LBB26_2
        pop rbp
        ret
pyt_LBB26_2:
        lea rsi, [pyt_L_str_4]
        push 2
        pop rdi
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call kexit
getcwd:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rcx, rsi
        mov rbx, rdi
        xor r14d, r14d
        push 10
        pop rdi
        push 75
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        cmovs rbx, r14
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
stat:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        mov r14, rdi
        push 11
        pop rdi
        push 38
        pop rsi
        lea rcx, [rbp - 80]
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test eax, eax
        js pyt_LBB28_1
        mov rax, qword[rbp - 80]
        mov qword[rbx], rax
        mov eax, dword[rbp - 72]
        and eax, 16
        shl eax, 10
        mov qword[rbx + 8], rax
        and qword[rbx + 16], 0
        mov eax, 5381
pyt_LBB28_3:
        movzx ecx, byte[r14]
        test rcx, rcx
        je pyt_LBB28_5
        imul rax, rax, 33
        inc r14
        add rax, rcx
        jmp pyt_LBB28_3
pyt_LBB28_1:
        push -1
        pop rax
        jmp pyt_LBB28_6
pyt_LBB28_5:
        mov qword[rbx + 24], rax
        xor eax, eax
pyt_LBB28_6:
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
strtoul:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rax, rdi
pyt_LBB29_1:
        movzx ecx, byte[rax]
        cmp ecx, 9
        je pyt_LBB29_3
        cmp ecx, 32
        jne pyt_LBB29_4
pyt_LBB29_3:
        inc rax
        jmp pyt_LBB29_1
pyt_LBB29_4:
        cmp ecx, 43
        je pyt_LBB29_6
        cmp ecx, 45
        jne pyt_LBB29_7
pyt_LBB29_6:
        inc rax
pyt_LBB29_7:
        test edx, -17
        jne pyt_LBB29_15
        cmp byte[rax], 48
        jne pyt_LBB29_11
        movzx r8d, byte[rax + 1]
        or r8d, 32
        cmp r8d, 120
        jne pyt_LBB29_12
        add rax, 2
        push 16
        pop rdx
        jmp pyt_LBB29_15
pyt_LBB29_11:
        push 10
        jmp pyt_LBB29_13
pyt_LBB29_12:
        push 8
pyt_LBB29_13:
        pop r8
        test edx, edx
        cmove edx, r8d
pyt_LBB29_15:
        movsxd r10, edx
        xor r9d, r9d
        push 36
        pop r11
        xor r8d, r8d
pyt_LBB29_16:
        movsx ebx, byte[rax + r9]
        lea r14d, [rbx - 48]
        cmp r14d, 10
        jb pyt_LBB29_18
        or ebx, 32
        lea r14d, [rbx - 97]
        add ebx, -87
        cmp r14d, 26
        cmovae ebx, r11d
        mov r14d, ebx
pyt_LBB29_18:
        cmp r14d, edx
        jae pyt_LBB29_20
        imul r8, r10
        mov ebx, r14d
        add r8, rbx
        inc r9
        jmp pyt_LBB29_16
pyt_LBB29_20:
        test rsi, rsi
        je pyt_LBB29_22
        add rax, r9
        test r9, r9
        cmove rax, rdi
        mov qword[rsi], rax
pyt_LBB29_22:
        mov rax, r8
        neg rax
        cmp cl, 45
        cmovne rax, r8
        pop rbx
        pop r14
        pop rbp
        ret
strtoll:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp strtoul
atoi:
        push rbp
        mov rbp, rsp
        push 10
        pop rdx
        xor esi, esi
        pop rbp
        jmp strtoul
        align 4
pyt_LCPI32_0:
        dd 0x40000000
ldexp:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        movsd qword[rbp - 16], xmm0
        fld qword[rbp - 16]
        fld dword[pyt_LCPI32_0]
        fstp tbyte[rsp + 16]
        fstp tbyte[rsp]
        call scaled
        fstp qword[rbp - 8]
        movsd xmm0, qword[rbp - 8]
        add rsp, 48
        pop rbp
        ret
scaled:
        push rbp
        mov rbp, rsp
        fld tbyte[rbp + 32]
        fld tbyte[rbp + 16]
        fldz
        fxch st1
        fucomi st1
        fstp st1
        jne pyt_LBB33_1
        jnp pyt_LBB33_5
pyt_LBB33_1:
        test edi, edi
        jns pyt_LBB33_3
        fld1
        fdivrp st2, st0
        neg edi
        jmp pyt_LBB33_3
pyt_LBB33_4:
        test dil, 1
        fld st0
        fmul st0, st2
        fcmove st0, st1
        fstp st1
        shr edi, 1
        fxch st1
        fmul st0, st0
        fxch st1
pyt_LBB33_3:
        test edi, edi
        jg pyt_LBB33_4
pyt_LBB33_5:
        fstp st1
        pop rbp
        ret
        align 4
pyt_LCPI34_0:
        dd 0x41200000
strtold:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 64
        mov rbx, rsi
        movzx r12d, byte[rdi]
        cmp r12d, 45
        je pyt_LBB34_2
        cmp r12d, 43
        jne pyt_LBB34_3
pyt_LBB34_2:
        inc rdi
pyt_LBB34_3:
        xor ecx, ecx
        fldz
        push 1
        pop rax
        xor r14d, r14d
pyt_LBB34_4:
        movsx edx, byte[rdi]
        test edx, edx
        je pyt_LBB34_12
        test ecx, ecx
        jne pyt_LBB34_8
        cmp dl, 46
        jne pyt_LBB34_8
        inc rdi
        mov ecx, eax
        jmp pyt_LBB34_4
pyt_LBB34_8:
        lea esi, [rdx - 48]
        cmp esi, 9
        ja pyt_LBB34_10
        fmul dword[pyt_LCPI34_0]
        inc rdi
        mov dword[rbp - 36], esi
        fiadd dword[rbp - 36]
        sub r14d, ecx
        jmp pyt_LBB34_4
pyt_LBB34_10:
        or dl, 32
        cmp dl, 101
        jne pyt_LBB34_12
        inc rdi
        lea r15, [rbp - 56]
        push 10
        pop rdx
        mov rsi, r15
        fstp tbyte[rbp - 48]
        call strtoul
        fld tbyte[rbp - 48]
        mov rdi, qword[r15]
        cmp rax, -65535
        mov rcx, -65536
        cmovge rcx, rax
        mov eax, 65536
        cmp rcx, rax
        cmovge rcx, rax
        add r14d, ecx
pyt_LBB34_12:
        test rbx, rbx
        je pyt_LBB34_14
        mov qword[rbx], rdi
pyt_LBB34_14:
        cmp r12b, 45
        fld st0
        fchs
        fxch st1
        fcmove st0, st1
        fstp st1
        fld dword[pyt_LCPI34_0]
        fstp tbyte[rsp + 16]
        fstp tbyte[rsp]
        mov edi, r14d
        call scaled
        add rsp, 64
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
strtod:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        call strtold
        fstp qword[rbp - 8]
        movsd xmm0, qword[rbp - 8]
        add rsp, 16
        pop rbp
        ret
strtof:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        call strtold
        fstp dword[rbp - 4]
        movss xmm0, dword[rbp - 4]
        add rsp, 16
        pop rbp
        ret
time:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        push 13
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbx], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
localtime:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor r14d, r14d
        push 13
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, eax
        shr ecx, 16
        add ecx, -1900
        mov dword[localtime.tm+20], ecx
        lea rcx, [localtime.tm]
        mov edx, eax
        shr edx, 8
        mov esi, 255
        and edx, esi
        dec edx
        cmp edx, 12
        cmovae edx, r14d
        mov dword[localtime.tm+16], edx
        and eax, esi
        mov dword[localtime.tm+12], eax
        movzx eax, byte[rbx + 2]
        mov dword[localtime.tm+8], eax
        movzx eax, byte[rbx + 1]
        mov dword[localtime.tm+4], eax
        movzx eax, byte[rbx]
        mov dword[localtime.tm], eax
        mov rax, rcx
        pop rbx
        pop r14
        pop rbp
        ret
fwrite:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        imul rsi, rdx
        call output
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_tp_list_realloc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edx
        cmp edx, 1
        adc ebx, 0
        mov r14, rsi
        mov rdi, qword[rsi + 8]
        movsxd rsi, ebx
        shl rsi, 5
        call realloc
        test rax, rax
        je pyt_LBB40_2
        mov qword[r14 + 8], rax
        mov dword[r14 + 20], ebx
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB40_2:
        call memory_error
_tp_list_set:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rdi
        test edx, edx
        js pyt_LBB41_2
        cmp edx, dword[rsi + 16]
        jge pyt_LBB41_2
        lea rax, [rbp + 16]
        mov rcx, qword[rsi + 8]
        mov edx, edx
        shl rdx, 5
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rcx + rdx + 16], xmm1
        movups dqword[rcx + rdx], xmm0
        mov rdi, rbx
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        jmp tp_grey
pyt_LBB41_2:
        lea r14, [pyt_L_str_5]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
_tp_raise:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rbx, rdi
        lea r14, [rbp + 16]
        test rdi, rdi
        je pyt_LBB42_5
        cmp dword[rbx + 51440], 0
        jne pyt_LBB42_2
pyt_LBB42_5:
        lea rdi, [pyt_L_str_88]
        xor eax, eax
        call printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_echo
        lea rdi, [pyt_L_str_18]
        xor eax, eax
        call printf
        push 1
        pop rdi
        call kexit
pyt_LBB42_2:
        cmp dword[r14], 0
        je pyt_LBB42_4
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rbx + 51464], xmm1
        movups dqword[rbx + 51448], xmm0
pyt_LBB42_4:
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        mov rbp, qword[rbx + 51400]
        mov rax, qword[rbx + 51408]
        mov rsp, qword[rbx + 51416]
        jmp rax
tp_string:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call strlen
        mov qword[r14], 2
        and qword[r14 + 8], 0
        mov qword[r14 + 16], rbx
        mov dword[r14 + 24], eax
        and dword[r14 + 28], 0
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
tp_grey:
        push rbp
        mov rbp, rsp
        mov eax, dword[rbp + 16]
        cmp eax, 2
        setge dl
        mov rcx, qword[rbp + 24]
        test rcx, rcx
        setne sil
        and sil, dl
        cmp sil, 1
        jne pyt_LBB44_2
        cmp dword[rcx], 0
        je pyt_LBB44_3
pyt_LBB44_2:
        pop rbp
        ret
pyt_LBB44_3:
        mov dword[rcx], 1
        and eax, 2147483643
        xor ecx, ecx
        cmp eax, 2
        sete cl
        mov rsi, qword[rdi + 8*rcx + 52008]
        mov edx, dword[rsi + 16]
        pop rbp
        jmp _tp_list_insertx
_tp_list_free:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        mov rdi, qword[rsi + 8]
        call free
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp free
_tp_list_get:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        test ecx, ecx
        js pyt_LBB46_3
        cmp ecx, dword[rdx + 16]
        jge pyt_LBB46_3
        mov rax, qword[rdx + 8]
        mov ecx, ecx
        shl rcx, 5
        movups xmm0, dqword[rax + rcx]
        movups xmm1, dqword[rax + rcx + 16]
        movups dqword[rdi + 16], xmm1
        movups dqword[rdi], xmm0
        mov rax, rdi
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB46_3:
        lea r14, [pyt_L_str_5]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
_tp_list_insertx:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, edx
        mov rbx, rsi
        mov eax, dword[rsi + 16]
        mov edx, dword[rsi + 20]
        cmp eax, edx
        jl pyt_LBB47_2
        add edx, edx
        mov rsi, rbx
        call _tp_list_realloc
        mov eax, dword[rbx + 16]
pyt_LBB47_2:
        lea r15, [rbp + 16]
        sub eax, r14d
        jle pyt_LBB47_3
        mov rcx, qword[rbx + 8]
        movsxd r14, r14d
        mov rdx, r14
        shl rdx, 5
        lea rsi, [rcx + rdx]
        lea rdi, [rcx + rdx]
        add rdi, 32
        movsxd rdx, eax
        shl rdx, 5
        call memmove
        jmp pyt_LBB47_5
pyt_LBB47_3:
        movsxd r14, r14d
pyt_LBB47_5:
        mov rax, qword[rbx + 8]
        shl r14, 5
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rax + r14 + 16], xmm1
        movups dqword[rax + r14], xmm0
        inc dword[rbx + 16]
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_tp_list_appendx:
        push rbp
        mov rbp, rsp
        mov edx, dword[rsi + 16]
        pop rbp
        jmp _tp_list_insertx
_tp_list_insert:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        mov rbx, rdi
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        call _tp_list_insertx
        mov rdi, rbx
        add rsp, 40
        pop rbx
        pop rbp
        jmp tp_grey
_tp_list_append:
        push rbp
        mov rbp, rsp
        mov edx, dword[rsi + 16]
        pop rbp
        jmp _tp_list_insert
_tp_list_pop:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, ecx
        mov rbx, rdx
        mov r14, rdi
        call _tp_list_get
        mov eax, dword[rbx + 16]
        lea ecx, [rax - 1]
        cmp r15d, ecx
        je pyt_LBB51_2
        mov rcx, qword[rbx + 8]
        movsxd rdi, r15d
        shl rdi, 5
        add rdi, rcx
        inc r15d
        movsxd rsi, r15d
        sub eax, esi
        shl rsi, 5
        add rsi, rcx
        movsxd rdx, eax
        shl rdx, 5
        call memmove
        mov ecx, dword[rbx + 16]
        dec ecx
pyt_LBB51_2:
        mov dword[rbx + 16], ecx
        mov rax, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_tp_list_find:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r14, rsi
        mov r15, rdi
        lea r12, [rbp + 16]
        xor r13d, r13d
        xor ebx, ebx
pyt_LBB52_1:
        movsxd rax, dword[r14 + 16]
        cmp rbx, rax
        jge pyt_LBB52_2
        mov rax, qword[r14 + 8]
        movups xmm0, dqword[rax + r13]
        movups xmm1, dqword[rax + r13 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r15
        call tp_cmp
        test eax, eax
        je pyt_LBB52_5
        inc rbx
        add r13, 32
        jmp pyt_LBB52_1
pyt_LBB52_2:
        push -1
        pop rax
        jmp pyt_LBB52_6
pyt_LBB52_5:
        mov eax, ebx
pyt_LBB52_6:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_cmp:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov edx, dword[rbp + 16]
        mov r14d, edx
        sub r14d, dword[rbp + 48]
        jne pyt_LBB53_23
        test edx, edx
        je pyt_LBB53_22
        lea rcx, [rbp + 48]
        lea rax, [rbp + 16]
        cmp edx, 1
        je pyt_LBB53_21
        cmp edx, 2
        je pyt_LBB53_15
        cmp edx, 3
        je pyt_LBB53_16
        cmp edx, 6
        je pyt_LBB53_17
        cmp edx, 5
        je pyt_LBB53_18
        cmp edx, 4
        jne pyt_LBB53_24
        mov r15, qword[rax + 8]
        mov r12, qword[rcx + 8]
        push -1
        pop r13
        xor ebx, ebx
pyt_LBB53_9:
        mov eax, dword[r15 + 16]
        mov ecx, dword[r12 + 16]
        mov r14d, eax
        sub r14d, ecx
        cmovl ecx, eax
        movsxd rax, ecx
        inc r13
        cmp r13, rax
        jge pyt_LBB53_23
        mov rax, qword[r15 + 8]
        mov rcx, qword[r12 + 8]
        cmp dword[rax + rbx], 4
        jne pyt_LBB53_13
        cmp dword[rcx + rbx], 4
        jne pyt_LBB53_13
        mov rax, qword[rax + rbx + 8]
        sub rax, qword[rcx + rbx + 8]
        cqo
        push 24
        pop rcx
        idiv rcx
        mov r14, rax
        jmp pyt_LBB53_14
pyt_LBB53_13:
        add rax, rbx
        add rcx, rbx
        movups xmm0, dqword[rcx]
        movups xmm1, dqword[rcx + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movupd xmm0, dqword[rax]
        movupd xmm1, dqword[rax + 16]
        movupd dqword[rsp + 16], xmm1
        movupd dqword[rsp], xmm0
        mov r14, rdi
        call tp_cmp
        mov rdi, r14
        mov r14d, eax
pyt_LBB53_14:
        add rbx, 32
        test r14d, r14d
        je pyt_LBB53_9
        jmp pyt_LBB53_23
pyt_LBB53_15:
        mov edx, dword[rax + 24]
        mov r8d, dword[rcx + 24]
        mov r14d, edx
        sub r14d, r8d
        cmovl r8d, edx
        mov rdi, qword[rax + 16]
        mov rsi, qword[rcx + 16]
        movsxd rdx, r8d
        call memcmp
        test eax, eax
        cmovne r14d, eax
        jmp pyt_LBB53_23
pyt_LBB53_16:
        mov rax, qword[rax + 8]
        sub rax, qword[rcx + 8]
        push 72
        jmp pyt_LBB53_19
pyt_LBB53_17:
        mov r14d, dword[rax + 16]
        sub r14d, dword[rcx + 16]
        jmp pyt_LBB53_23
pyt_LBB53_18:
        mov rax, qword[rax + 8]
        sub rax, qword[rcx + 8]
        push 104
pyt_LBB53_19:
        pop rcx
        cqo
        idiv rcx
        mov r14, rax
        jmp pyt_LBB53_23
pyt_LBB53_21:
        movsd xmm0, qword[rax + 8]
        subsd xmm0, qword[rcx + 8]
        xorpd xmm1, xmm1
        xor eax, eax
        ucomisd xmm0, xmm1
        seta al
        ucomisd xmm1, xmm0
        push -1
        pop r14
        cmovbe r14d, eax
        jmp pyt_LBB53_23
pyt_LBB53_22:
        mov r14d, edx
pyt_LBB53_23:
        mov eax, r14d
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB53_24:
        lea r14, [pyt_L_str_69]
        mov rbx, rdi
        mov rdi, r14
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r14
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_index:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 160
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 128]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx + 51296]
        movups xmm1, dqword[rbx + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 96]
        mov rdi, r12
        mov rsi, rbx
        call tp_get
        mov rsi, qword[r15 + 8]
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_list_find
        test eax, eax
        js pyt_LBB54_2
        cvtsi2sd xmm0, eax
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movsd qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 160
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB54_2:
        lea r14, [pyt_L_str_6]
        mov rdi, r14
        call strlen
        mov qword[rbp - 64], 2
        and qword[rbp - 56], 0
        mov qword[rbp - 48], r14
        mov dword[rbp - 40], eax
        and dword[rbp - 36], 0
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_get:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov r13, rsi
        mov r14, rdi
        lea r15, [rbp + 48]
        lea rbx, [rbp + 16]
        mov r12d, dword[rbx]
        cmp r12d, 3
        jne pyt_LBB55_9
        mov eax, dword[rbx + 16]
        test eax, eax
        je pyt_LBB55_56
        cmp eax, 2
        jne pyt_LBB55_6
        mov r12, rbx
        mov rbx, r15
        lea r15, [pyt_L_str_50]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rsi, [rbp - 112]
        push 8
        pop rdx
        mov rdi, r13
        call _tp_lookup_
        test eax, eax
        je pyt_LBB55_5
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 72]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, r13
        xor eax, eax
        call tp_params_v
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 112]
        movups xmm1, dqword[rbp - 96]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        mov rsi, r13
        call tp_call
        jmp pyt_LBB55_57
pyt_LBB55_9:
        cmp r12d, 4
        jne pyt_LBB55_28
        mov eax, dword[r15]
        test eax, eax
        je pyt_LBB55_27
        cmp eax, 2
        je pyt_LBB55_14
        cmp eax, 1
        jne pyt_LBB55_44
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov r12, rbx
        mov rbx, r15
        lea r15, [rbp - 72]
        mov rdi, r15
        mov rsi, r13
        call tp_len
        cvttsd2si eax, qword[r15 + 8]
        cvttsd2si edx, qword[rbx + 8]
        mov ecx, edx
        sar ecx, 31
        and ecx, eax
        add ecx, edx
        mov rdx, qword[r12 + 8]
        mov rdi, r14
        mov rsi, r13
        call _tp_list_get
        jmp pyt_LBB55_57
pyt_LBB55_28:
        mov eax, dword[r15]
        cmp r12d, 2
        jne pyt_LBB55_44
        cmp eax, 2
        je pyt_LBB55_34
        cmp eax, 1
        jne pyt_LBB55_44
        mov ecx, dword[rbx + 24]
        cvttsd2si edx, qword[r15 + 8]
        mov eax, edx
        sar eax, 31
        and eax, ecx
        add eax, edx
        js pyt_LBB55_55
        cmp eax, ecx
        jge pyt_LBB55_55
        mov rcx, qword[rbx + 16]
        mov eax, eax
        movzx eax, byte[rcx + rax]
        mov qword[r14], 2
        and qword[r14 + 8], 0
        lea rax, [2*rax + 51480]
        add rax, r13
        mov qword[r14 + 16], rax
        mov qword[r14 + 24], 1
        jmp pyt_LBB55_57
pyt_LBB55_44:
        mov qword[rbp - 120], r14
        cmp eax, 4
        jne pyt_LBB55_55
        mov rcx, rbx
        mov rbx, r15
        movups xmm0, dqword[rcx]
        movups xmm1, dqword[rcx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 72]
        mov rdi, r15
        mov rsi, r13
        call tp_len
        cvttsd2si r14d, qword[r15 + 8]
        movups xmm0, dqword[pyt_L__const_tp_number_val]
        movaps dqword[rbp - 112], xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val+16]
        movaps dqword[rbp - 96], xmm0
        and qword[rbp - 104], 0
        movaps xmm0, dqword[rbp - 112]
        movaps xmm1, dqword[rbp - 96]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r15
        mov qword[rbp - 80], r13
        mov rsi, r13
        call tp_get
        mov r13d, dword[r15]
        test r13d, r13d
        je pyt_LBB55_48
        cmp r13d, 1
        jne pyt_LBB55_58
        cvttsd2si r13d, qword[rbp - 64]
pyt_LBB55_48:
        movups xmm0, dqword[pyt_L__const_tp_number_val]
        movaps dqword[rbp - 112], xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val+16]
        movaps dqword[rbp - 96], xmm0
        mov rax, 4607182418800017408
        mov qword[rbp - 104], rax
        movaps xmm0, dqword[rbp - 112]
        movaps xmm1, dqword[rbp - 96]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r15
        mov rsi, qword[rbp - 80]
        call tp_get
        mov eax, dword[r15]
        mov ecx, r14d
        test eax, eax
        je pyt_LBB55_51
        cmp eax, 1
        jne pyt_LBB55_58
        cvttsd2si ecx, qword[rbp - 64]
pyt_LBB55_51:
        mov edx, r13d
        sar edx, 31
        and edx, r14d
        add edx, r13d
        xor eax, eax
        test edx, edx
        cmovg eax, edx
        cmp eax, r14d
        cmovge eax, r14d
        mov edx, ecx
        sar edx, 31
        and edx, r14d
        add edx, ecx
        cmp r14d, edx
        cmovl edx, r14d
        cmp eax, edx
        cmovg edx, eax
        cmp r12d, 4
        jne pyt_LBB55_53
        sub edx, eax
        lea rcx, [rbp + 16]
        mov rsi, qword[rcx + 8]
        movsxd rcx, eax
        shl rcx, 5
        add rcx, qword[rsi + 8]
        mov r14, qword[rbp - 120]
        mov rdi, r14
        mov rsi, qword[rbp - 80]
        call tp_list_n
        jmp pyt_LBB55_57
pyt_LBB55_53:
        cmp r12d, 2
        mov r13, qword[rbp - 80]
        lea r8, [rbp + 16]
        jne pyt_LBB55_55
        mov rcx, qword[r8 + 16]
        mov rdi, qword[rbp - 120]
        mov qword[rdi + 16], rcx
        movups xmm0, dqword[r8]
        movups dqword[rdi], xmm0
        mov esi, dword[r8 + 24]
        sar r14d, 31
        and r14d, esi
        add r14d, eax
        xor eax, eax
        test r14d, r14d
        cmovg eax, r14d
        mov r14, rdi
        mov edi, dword[r8 + 28]
        cmp eax, esi
        cmovge eax, esi
        mov r8d, edx
        sar r8d, 31
        and r8d, esi
        add r8d, edx
        cmp esi, r8d
        cmovl r8d, esi
        cmp eax, r8d
        cmovg r8d, eax
        mov dword[r14 + 28], edi
        cdqe
        add rcx, rax
        mov qword[r14 + 16], rcx
        sub r8d, eax
        mov dword[r14 + 24], r8d
        jmp pyt_LBB55_57
pyt_LBB55_5:
        mov r15, rbx
        mov rbx, r12
pyt_LBB55_6:
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rsi, [rbp - 72]
        push 8
        pop rdx
        mov rdi, r13
        call _tp_lookup_
        test eax, eax
        je pyt_LBB55_56
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
pyt_LBB55_8:
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        jmp pyt_LBB55_57
pyt_LBB55_56:
        mov rdx, qword[rbx + 8]
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        mov rsi, r13
        call _tp_dict_get
        jmp pyt_LBB55_57
pyt_LBB55_14:
        mov r12, r15
        lea r15, [pyt_L_str_52]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r13
        call tp_cmp
        test eax, eax
        je pyt_LBB55_15
        lea r15, [pyt_L_str_7]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r13
        call tp_cmp
        test eax, eax
        je pyt_LBB55_18
        lea r15, [pyt_L_str_53]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r13
        call tp_cmp
        test eax, eax
        je pyt_LBB55_20
        lea r15, [pyt_L_str_54]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r13
        call tp_cmp
        test eax, eax
        je pyt_LBB55_22
        lea r15, [pyt_L_str_55]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r13
        call tp_cmp
        test eax, eax
        je pyt_LBB55_24
        lea r15, [pyt_L_str_56]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r13
        call tp_cmp
        test eax, eax
        jne pyt_LBB55_55
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 72]
        push 1
        pop rdx
        mov rsi, r13
        xor eax, eax
        call tp_params_v
        lea r15, [rbp - 72]
        mov rdi, r15
        mov rsi, r13
        call tp_copy
        mov rax, qword[rbx + 8]
        and dword[rax + 16], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        jmp pyt_LBB55_8
pyt_LBB55_27:
        mov rdx, qword[rbx + 8]
        mov rdi, r14
        mov rsi, r13
        xor ecx, ecx
        call _tp_list_pop
        jmp pyt_LBB55_57
pyt_LBB55_34:
        mov r12, r15
        lea r15, [pyt_L_str_57]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r13
        call tp_cmp
        test eax, eax
        je pyt_LBB55_35
        lea r15, [pyt_L_str_58]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r13
        call tp_cmp
        test eax, eax
        je pyt_LBB55_37
        lea r15, [pyt_L_str_53]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r13
        call tp_cmp
        test eax, eax
        je pyt_LBB55_39
        lea r15, [pyt_L_str_59]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r13
        call tp_cmp
        test eax, eax
        je pyt_LBB55_41
        lea r15, [pyt_L_str_60]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r13
        call tp_cmp
        test eax, eax
        jne pyt_LBB55_55
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [tp_replace]
        jmp pyt_LBB55_16
pyt_LBB55_15:
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [tp_append]
        jmp pyt_LBB55_16
pyt_LBB55_35:
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [tp_join]
        jmp pyt_LBB55_16
pyt_LBB55_18:
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [tp_pop]
        jmp pyt_LBB55_16
pyt_LBB55_37:
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [tp_split]
        jmp pyt_LBB55_16
pyt_LBB55_20:
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [tp_index]
        jmp pyt_LBB55_16
pyt_LBB55_39:
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [tp_str_index]
        jmp pyt_LBB55_16
pyt_LBB55_22:
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [tp_sort]
        jmp pyt_LBB55_16
pyt_LBB55_41:
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [tp_strip]
        jmp pyt_LBB55_16
pyt_LBB55_24:
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [tp_extend]
pyt_LBB55_16:
        mov rdi, r14
        mov rsi, r13
        call tp_method
pyt_LBB55_57:
        mov rax, r14
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB55_55:
        lea rbx, [pyt_L_str_62]
        mov rdi, rbx
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], rbx
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r13
        call _tp_raise
pyt_LBB55_58:
        lea r14, [pyt_L_str_61]
        mov rdi, r14
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r14
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 80]
        call _tp_raise
_tp_list_new:
        push rbp
        mov rbp, rsp
        push 24
        pop rdi
        pop rbp
        jmp calloc
calloc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call malloc
        test rax, rax
        je pyt_LBB57_1
        mov rdi, rax
        xor esi, esi
        mov rdx, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp memset
pyt_LBB57_1:
        call memory_error
_tp_list_copy:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 64
        mov r14, rsi
        mov rbx, rdi
        mov r12, qword[rbp + 24]
        call _tp_list_new
        mov r15, rax
        movups xmm0, dqword[r12]
        movups dqword[rax], xmm0
        mov rax, qword[r12 + 16]
        and dword[r15], 0
        mov qword[r15 + 16], rax
        movsxd rdi, dword[r12 + 16]
        mov dword[r15 + 20], edi
        shl rdi, 5
        call calloc
        mov qword[r15 + 8], rax
        mov rsi, qword[r12 + 8]
        movsxd rdx, dword[r12 + 16]
        shl rdx, 5
        mov rdi, rax
        call memcpy
        mov qword[rbp - 64], 4
        mov qword[rbp - 56], r15
        xorps xmm0, xmm0
        movups dqword[rbp - 48], xmm0
        mov rdi, r14
        call tp_gcinc
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_grey
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 64
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tp_track:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call tp_gcinc
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        mov rax, r14
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
tp_append:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 128
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 64]
        mov rdi, r12
        mov rsi, r14
        call tp_get
        mov rsi, qword[r15 + 8]
        mov edx, dword[rsi + 16]
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call _tp_list_insert
        movups xmm0, dqword[tp_None+16]
        movups dqword[rbx + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 128
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tp_pop:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 104
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        mov rdi, r15
        call tp_get
        mov rdx, qword[r15 + 8]
        mov ecx, dword[rdx + 16]
        dec ecx
        mov rdi, r14
        mov rsi, rbx
        call _tp_list_pop
        mov rax, r14
        add rsp, 104
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_insert:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 136]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 104]
        mov rdi, r12
        mov rsi, r14
        call tp_get
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 72]
        push 1
        pop rdx
        mov rdi, r12
        mov rsi, r14
        call tp_type
        cvttsd2si r12d, qword[r12 + 8]
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r13, [rbp - 72]
        mov rdi, r13
        mov rsi, r14
        call tp_get
        mov rsi, qword[r15 + 8]
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        mov edx, r12d
        call _tp_list_insert
        movups xmm0, dqword[tp_None+16]
        movups dqword[rbx + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_type:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        cmp dword[rbp + 16], edx
        jne pyt_LBB63_2
        lea rax, [rbp + 16]
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rdi + 16], xmm1
        movups dqword[rdi], xmm0
        mov rax, rdi
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB63_2:
        mov rbx, rsi
        lea r14, [pyt_L_str_185]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_extend:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 128
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 96]
        call tp_get
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 64]
        mov rsi, r14
        call tp_get
        xor r15d, r15d
        xor r12d, r12d
pyt_LBB64_1:
        mov rax, qword[rbp - 56]
        movsxd rcx, dword[rax + 16]
        cmp r12, rcx
        jge pyt_LBB64_3
        mov rsi, qword[rbp - 88]
        mov rax, qword[rax + 8]
        mov edx, dword[rsi + 16]
        movups xmm0, dqword[rax + r15]
        movups xmm1, dqword[rax + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call _tp_list_insert
        inc r12
        add r15, 32
        jmp pyt_LBB64_1
pyt_LBB64_3:
        movups xmm0, dqword[tp_None+16]
        movups dqword[rbx + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 128
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tp_list_nt:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        movups xmm0, dqword[pyt_L__const_tp_list_r+16]
        movups dqword[rdi + 16], xmm0
        movups xmm0, dqword[pyt_L__const_tp_list_r]
        movups dqword[rdi], xmm0
        call _tp_list_new
        mov qword[rbx + 8], rax
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
tp_list:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        mov r14, rdi
        call _tp_list_new
        mov qword[rbp - 48], 4
        mov qword[rbp - 40], rax
        xorps xmm0, xmm0
        movups dqword[rbp - 32], xmm0
        mov rdi, rbx
        call tp_gcinc
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        mov rax, r14
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
tp_list_n:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rcx
        mov r13d, edx
        mov r15, rsi
        mov r14, rdi
        call tp_list
        mov qword[rbp - 48], r14
        mov r12, qword[r14 + 8]
        mov rsi, r12
        mov edx, r13d
        call _tp_list_realloc
        xor r14d, r14d
        test r13d, r13d
        cmovg r14d, r13d
pyt_LBB67_1:
        sub r14, 1
        jb pyt_LBB67_3
        mov edx, dword[r12 + 16]
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r15
        mov rsi, r12
        call _tp_list_insert
        add rbx, 32
        jmp pyt_LBB67_1
pyt_LBB67_3:
        mov rax, qword[rbp - 48]
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_tp_sort_cmp:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        movups xmm0, dqword[rsi]
        movups xmm1, dqword[rsi + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rdi]
        movups xmm1, dqword[rdi + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        xor edi, edi
        call tp_cmp
        add rsp, 64
        pop rbp
        ret
tp_sort:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov qword[rbp - 56], rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 144]
        mov rdi, r15
        mov qword[rbp - 80], rsi
        call tp_get
        mov rax, qword[r15 + 8]
        mov r12, qword[rax + 8]
        mov r15d, dword[rax + 16]
        movsxd rax, r15d
        mov qword[rbp - 64], rax
pyt_LBB69_1:
        mov ecx, r15d
        mov eax, r15d
        cdq
        push 2
        pop rsi
        idiv esi
        inc ecx
        cmp ecx, 3
        jb pyt_LBB69_9
        mov r15d, eax
        cdqe
        xor ecx, ecx
pyt_LBB69_3:
        cmp rax, qword[rbp - 64]
        jge pyt_LBB69_1
        mov qword[rbp - 72], rax
        shl rax, 5
        movups xmm0, dqword[r12 + rax]
        movups xmm1, dqword[r12 + rax + 16]
        movaps dqword[rbp - 96], xmm1
        movaps dqword[rbp - 112], xmm0
        mov dword[rbp - 44], ecx
        mov r13d, ecx
pyt_LBB69_5:
        lea ebx, [r15 + r13]
        cmp ebx, r15d
        jl pyt_LBB69_8
        movsxd r14, r13d
        shl r14, 5
        movaps xmm0, dqword[rbp - 112]
        movaps xmm1, dqword[rbp - 96]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r12 + r14]
        movups xmm1, dqword[r12 + r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 80]
        call tp_cmp
        test eax, eax
        jle pyt_LBB69_8
        add r14, r12
        movsxd rax, ebx
        shl rax, 5
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[r12 + rax + 16], xmm1
        movups dqword[r12 + rax], xmm0
        sub r13d, r15d
        jmp pyt_LBB69_5
pyt_LBB69_8:
        movsxd rax, ebx
        shl rax, 5
        movaps xmm0, dqword[rbp - 112]
        movaps xmm1, dqword[rbp - 96]
        movups dqword[r12 + rax + 16], xmm1
        movups dqword[r12 + rax], xmm0
        mov rax, qword[rbp - 72]
        inc rax
        mov ecx, dword[rbp - 44]
        inc ecx
        jmp pyt_LBB69_3
pyt_LBB69_9:
        movups xmm0, dqword[tp_None+16]
        mov rax, qword[rbp - 56]
        movups dqword[rax + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rax], xmm0
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_lua_hash:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        sar ecx, 5
        xor eax, eax
        cmp esi, 4
        jl pyt_LBB70_2
        mov eax, dword[rdi]
pyt_LBB70_2:
        mov edx, ecx
        not edx
        add eax, esi
pyt_LBB70_3:
        cmp esi, ecx
        jle pyt_LBB70_5
        mov r8d, eax
        shl r8d, 5
        mov r9d, eax
        sar r9d, 2
        add r9d, r8d
        movsxd r8, esi
        movzx r8d, byte[rdi + r8 - 1]
        add r8d, r9d
        xor eax, r8d
        add esi, edx
        jmp pyt_LBB70_3
pyt_LBB70_5:
        pop rbp
        ret
_tp_dict_free:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        mov rdi, qword[rsi + 8]
        call free
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp free
tp_hash:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov qword[rbp - 48], rdi
        mov r14d, dword[rbp + 16]
        test r14d, r14d
        je pyt_LBB72_9
        lea rdi, [rbp + 16]
        cmp r14d, 6
        je pyt_LBB72_17
        cmp r14d, 2
        je pyt_LBB72_10
        cmp r14d, 3
        je pyt_LBB72_7
        cmp r14d, 4
        je pyt_LBB72_11
        cmp r14d, 5
        je pyt_LBB72_7
        cmp r14d, 1
        jne pyt_LBB72_18
pyt_LBB72_7:
        add rdi, 8
        jmp pyt_LBB72_8
pyt_LBB72_10:
        mov rax, qword[rdi + 16]
        mov esi, dword[rdi + 24]
        mov rdi, rax
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp tp_lua_hash
pyt_LBB72_11:
        mov r13, qword[rdi + 8]
        mov ebx, dword[r13 + 16]
        xor r15d, r15d
        xor r12d, r12d
        mov r14d, ebx
pyt_LBB72_12:
        movsxd rax, ebx
        cmp r12, rax
        jge pyt_LBB72_9
        mov rax, qword[r13 + 8]
        movups xmm0, dqword[rax + r15]
        movups xmm1, dqword[rax + r15 + 16]
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 64], xmm1
        cmp dword[rbp - 80], 4
        jne pyt_LBB72_14
        lea rdi, [rbp - 72]
        push 8
        pop rsi
        call tp_lua_hash
        jmp pyt_LBB72_16
pyt_LBB72_14:
        add rax, r15
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        call tp_hash
        mov ebx, dword[r13 + 16]
pyt_LBB72_16:
        add r14d, eax
        inc r12
        add r15, 32
        jmp pyt_LBB72_12
pyt_LBB72_17:
        add rdi, 16
pyt_LBB72_8:
        push 8
        pop rsi
        call tp_lua_hash
        mov r14d, eax
pyt_LBB72_9:
        mov eax, r14d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB72_18:
        lea r14, [pyt_L_str_8]
        mov rdi, r14
        call strlen
        mov qword[rbp - 80], 2
        and qword[rbp - 72], 0
        mov qword[rbp - 64], r14
        mov dword[rbp - 56], eax
        and dword[rbp - 52], 0
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        call _tp_raise
_tp_dict_hash_set:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rdi
        lea rax, [rbp + 48]
        lea rcx, [rbp + 16]
        mov edi, dword[rsi + 28]
        mov r8d, edi
        and r8d, edx
        mov r10d, dword[rsi + 20]
        add r10d, r8d
pyt_LBB73_1:
        cmp r8d, r10d
        jge pyt_LBB73_6
        mov r9d, edi
        and r9d, r8d
        mov r11, qword[rsi + 8]
        movsxd r9, r9d
        imul r14, r9, 72
        lea r9, [r11 + r14]
        inc r8d
        cmp dword[r11 + r14], 0
        jg pyt_LBB73_1
        jne pyt_LBB73_5
        inc dword[rsi + 32]
pyt_LBB73_5:
        mov dword[r9], 1
        mov dword[r9 + 4], edx
        movups xmm0, dqword[rcx]
        movups xmm1, dqword[rcx + 16]
        movups dqword[r9 + 24], xmm1
        movups dqword[r9 + 8], xmm0
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[r9 + 40], xmm0
        movups dqword[r9 + 56], xmm1
        inc dword[rsi + 16]
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB73_6:
        lea r14, [pyt_L_str_9]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
_tp_dict_tp_realloc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, rsi
        mov r15, rdi
        mov r14, qword[rsi + 8]
        mov r13d, dword[rsi + 20]
        cmp edx, 9
        push 8
        pop r12
        cmovge r12d, edx
        imul rdi, r12, 72
        call calloc
        mov qword[rbx + 8], rax
        mov dword[rbx + 20], r12d
        dec r12d
        mov dword[rbx + 28], r12d
        and dword[rbx + 16], 0
        and dword[rbx + 32], 0
        xor r12d, r12d
        test r13d, r13d
        cmovg r12d, r13d
        lea r13, [r14 + 40]
pyt_LBB74_1:
        sub r12, 1
        jb pyt_LBB74_5
        cmp dword[r13 - 40], 1
        jne pyt_LBB74_4
        mov edx, dword[r13 - 36]
        movups xmm0, dqword[r13 - 32]
        movups xmm1, dqword[r13 - 16]
        movups xmm2, dqword[r13]
        movups xmm3, dqword[r13 + 16]
        movups dqword[rsp + 48], xmm3
        movups dqword[rsp + 32], xmm2
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r15
        mov rsi, rbx
        call _tp_dict_hash_set
pyt_LBB74_4:
        add r13, 72
        jmp pyt_LBB74_1
pyt_LBB74_5:
        mov rdi, r14
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp free
_tp_dict_hash_find:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov ebx, edx
        mov r14, rsi
        mov qword[rbp - 48], rdi
        mov r15d, dword[rsi + 28]
        and r15d, edx
        mov r13d, r15d
pyt_LBB75_1:
        mov eax, dword[r14 + 20]
        add eax, r15d
        cmp r13d, eax
        jge pyt_LBB75_2
        mov r12d, dword[r14 + 28]
        and r12d, r13d
        movsxd rax, r12d
        mov rcx, qword[r14 + 8]
        imul rdx, rax, 72
        lea rax, [rcx + rdx]
        cmp dword[rcx + rdx], 0
        je pyt_LBB75_2
        js pyt_LBB75_8
        cmp dword[rax + 4], ebx
        jne pyt_LBB75_8
        lea rcx, [rbp + 16]
        movups xmm0, dqword[rcx]
        movups xmm1, dqword[rcx + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rax + 8]
        movups xmm1, dqword[rax + 24]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        call tp_cmp
        test eax, eax
        je pyt_LBB75_3
pyt_LBB75_8:
        inc r13d
        jmp pyt_LBB75_1
pyt_LBB75_2:
        push -1
        pop r12
pyt_LBB75_3:
        mov eax, r12d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_tp_dict_find:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rbx, rsi
        mov r14, rdi
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        call tp_hash
        mov rdi, r14
        mov rsi, rbx
        mov edx, eax
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        jmp _tp_dict_hash_find
_tp_dict_setx:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov rbx, rsi
        mov r14, rdi
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        call tp_hash
        mov r15d, eax
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        mov rsi, rbx
        mov edx, eax
        call _tp_dict_hash_find
        cmp eax, -1
        je pyt_LBB77_1
        lea rcx, [rbp + 48]
        mov rdx, qword[rbx + 8]
        cdqe
        imul rax, rax, 72
        movups xmm0, dqword[rcx]
        movups xmm1, dqword[rcx + 16]
        movups dqword[rdx + rax + 56], xmm1
        movups dqword[rdx + rax + 40], xmm0
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB77_1:
        mov esi, dword[rbx + 16]
        mov ecx, dword[rbx + 20]
        push 2
        pop rdi
        mov eax, ecx
        cdq
        idiv edi
        cmp esi, eax
        jge pyt_LBB77_2
        mov esi, dword[rbx + 32]
        lea eax, [rcx + 2*rcx]
        push 4
        pop rdi
        cdq
        idiv edi
        cmp esi, eax
        jge pyt_LBB77_4
        jmp pyt_LBB77_5
pyt_LBB77_2:
        add ecx, ecx
pyt_LBB77_4:
        mov rdi, r14
        mov rsi, rbx
        mov edx, ecx
        call _tp_dict_tp_realloc
pyt_LBB77_5:
        mov rdi, r14
        mov rsi, rbx
        mov edx, r15d
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _tp_dict_hash_set
_tp_dict_set:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 72
        mov rbx, rdi
        movaps xmm0, dqword[rbp + 48]
        movaps xmm1, dqword[rbp + 64]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        call _tp_dict_setx
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        movaps xmm0, dqword[rbp + 48]
        movaps xmm1, dqword[rbp + 64]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        add rsp, 72
        pop rbx
        pop rbp
        ret
_tp_dict_get:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 168
        mov r15, rdx
        mov rbx, rsi
        mov r14, rdi
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rsi
        mov rsi, rdx
        call _tp_dict_find
        test eax, eax
        js pyt_LBB79_2
        mov rcx, qword[r15 + 8]
        mov eax, eax
        imul rax, rax, 72
        movups xmm0, dqword[rcx + rax + 40]
        movups xmm1, dqword[rcx + rax + 56]
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        mov rax, r14
        add rsp, 168
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB79_2:
        lea r15, [rbp + 16]
        lea r14, [pyt_L_str_10]
        mov rdi, r14
        call strlen
        mov qword[rbp - 56], 2
        and qword[rbp - 48], 0
        mov qword[rbp - 40], r14
        mov dword[rbp - 32], eax
        and dword[rbp - 28], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r14, [rbp - 88]
        mov rdi, r14
        mov rsi, rbx
        call tp_str
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 56]
        movups xmm1, dqword[rbp - 40]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r14, [rbp - 120]
        mov rdi, r14
        mov rsi, rbx
        call tp_add
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_add:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov r14, rsi
        mov rbx, rdi
        lea r15, [rbp + 48]
        lea r13, [rbp + 16]
        mov ecx, dword[r13]
        mov edx, ecx
        xor edx, 1
        mov eax, dword[r15]
        mov esi, eax
        xor esi, 1
        or esi, edx
        jne pyt_LBB80_2
        movsd xmm0, qword[r13 + 8]
        addsd xmm0, qword[r15 + 8]
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rbx], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rbx + 16], xmm1
        movsd qword[rbx + 8], xmm0
        jmp pyt_LBB80_7
pyt_LBB80_2:
        mov edx, ecx
        xor edx, 2
        mov esi, eax
        xor esi, 2
        or esi, edx
        jne pyt_LBB80_4
        movsxd r12, dword[r13 + 24]
        movsxd rax, dword[r15 + 24]
        mov qword[rbp - 88], rax
        lea edx, [rax + r12]
        lea rdi, [rbp - 120]
        call tp_string_t
        mov qword[rbp - 80], r14
        lea rax, [rbp - 120]
        mov r14, qword[rax + 8]
        lea rdi, [r14 + 8]
        mov rsi, qword[r13 + 16]
        mov rdx, r12
        call memcpy
        lea rdi, [r14 + r12]
        add rdi, 8
        mov rsi, qword[r15 + 16]
        mov rdx, qword[rbp - 88]
        call memcpy
        mov r15, qword[rbp - 80]
        mov rdi, r15
        call tp_gcinc
        lea r14, [rbp - 120]
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r15
        call tp_grey
        movupd xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rbx + 16], xmm1
        movupd dqword[rbx], xmm0
        jmp pyt_LBB80_7
pyt_LBB80_4:
        cmp ecx, 4
        jne pyt_LBB80_8
        cmp eax, 4
        jne pyt_LBB80_8
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 72]
        push 1
        pop rdx
        mov rsi, r14
        xor eax, eax
        call tp_params_v
        mov rdi, rbx
        mov rsi, r14
        call tp_copy
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movupd xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movupd dqword[rsp], xmm0
        lea rdi, [rbp - 72]
        push 2
        pop rdx
        mov rsi, r14
        xor eax, eax
        call tp_params_v
        lea rdi, [rbp - 72]
        mov rsi, r14
        call tp_extend
pyt_LBB80_7:
        mov rax, rbx
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB80_8:
        lea rbx, [pyt_L_str_66]
        mov rdi, rbx
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], rbx
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call _tp_raise
        align 16
pyt_LCPI81_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 8
pyt_LCPI81_1:
        dq 0x43e0000000000000
pyt_LCPI81_2:
        dq 0x4024000000000000
pyt_LCPI81_3:
        dq 0x412e848000000000
pyt_LCPI81_4:
        dq 0x3fe0000000000000
tp_str:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov ecx, dword[rbp + 16]
        test ecx, ecx
        je pyt_LBB81_27
        lea rax, [rbp + 16]
        cmp ecx, 1
        je pyt_LBB81_9
        cmp ecx, 6
        je pyt_LBB81_28
        cmp ecx, 3
        je pyt_LBB81_24
        cmp ecx, 4
        je pyt_LBB81_26
        cmp ecx, 5
        je pyt_LBB81_29
        cmp ecx, 2
        jne pyt_LBB81_30
        movupd xmm0, dqword[rax]
        movupd xmm1, dqword[rax + 16]
        movupd dqword[rbx + 16], xmm1
        movupd dqword[rbx], xmm0
        jmp pyt_LBB81_8
pyt_LBB81_24:
        mov rcx, qword[rax + 8]
        lea rdx, [pyt_L_str_40]
        jmp pyt_LBB81_25
pyt_LBB81_29:
        mov rcx, qword[rax + 8]
        lea rdx, [pyt_L_str_44]
        jmp pyt_LBB81_25
pyt_LBB81_26:
        mov rcx, qword[rax + 8]
        lea rdx, [pyt_L_str_41]
        jmp pyt_LBB81_25
pyt_LBB81_27:
        lea rsi, [pyt_L_str_42]
        jmp pyt_LBB81_11
pyt_LBB81_30:
        lea rsi, [pyt_L_str_45]
        jmp pyt_LBB81_11
pyt_LBB81_28:
        mov rcx, qword[rax + 16]
        lea rdx, [pyt_L_str_43]
pyt_LBB81_25:
        mov rdi, rbx
        xor eax, eax
        call tp_printf
        jmp pyt_LBB81_8
pyt_LBB81_9:
        movsd xmm0, qword[rax + 8]
        ucomisd xmm0, xmm0
        jp pyt_LBB81_10
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jne pyt_LBB81_14
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        lea rax, [pyt_L_str_189]
        lea rsi, [pyt_L_str_190]
        cmova rsi, rax
pyt_LBB81_11:
        mov rdi, rbx
        call tp_string
pyt_LBB81_8:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
pyt_LBB81_14:
        movapd xmm1, dqword[pyt_LCPI81_0]
        andpd xmm1, xmm0
        xor eax, eax
        ucomisd xmm1, qword[pyt_LCPI81_1]
        jb pyt_LBB81_18
        ucomisd xmm1, qword[pyt_LCPI81_2]
        jb pyt_LBB81_18
        xor eax, eax
        movsd xmm2, qword[pyt_LCPI81_2]
pyt_LBB81_17:
        divsd xmm1, xmm2
        inc eax
        ucomisd xmm1, xmm2
        jae pyt_LBB81_17
pyt_LBB81_18:
        cvttsd2si rcx, xmm1
        cvtsi2sd xmm2, rcx
        subsd xmm1, xmm2
        mulsd xmm1, qword[pyt_LCPI81_3]
        addsd xmm1, qword[pyt_LCPI81_4]
        cvttsd2si rdx, xmm1
        xor r9d, r9d
        xor r8d, r8d
        cmp rdx, 1000000
        sete r8b
        cmovne r9, rdx
        add r8, rcx
        test eax, eax
        je pyt_LBB81_20
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        lea rdx, [pyt_L_str_192]
        lea rcx, [pyt_L_str_15]
        cmova rcx, rdx
        mov dword[rsp], eax
        lea rdx, [pyt_L_str_191]
        jmp pyt_LBB81_23
pyt_LBB81_20:
        test r9, r9
        je pyt_LBB81_21
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        lea rax, [pyt_L_str_192]
        lea rcx, [pyt_L_str_15]
        cmova rcx, rax
        lea rdx, [pyt_L_str_194]
pyt_LBB81_23:
        mov rdi, rbx
        xor eax, eax
        call tp_printf
        jmp pyt_LBB81_8
pyt_LBB81_21:
        test r8, r8
        lea rcx, [pyt_L_str_192]
        lea rax, [pyt_L_str_15]
        cmove rcx, rax
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        cmovbe rcx, rax
        lea rdx, [pyt_L_str_193]
        mov rdi, rbx
        xor eax, eax
        call tp_printf
        jmp pyt_LBB81_8
pyt_LBB81_10:
        lea rsi, [pyt_L_str_188]
        jmp pyt_LBB81_11
_tp_dict_del:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 168
        mov r14, rsi
        mov rbx, rdi
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        call _tp_dict_find
        test eax, eax
        js pyt_LBB82_2
        mov rcx, qword[r14 + 8]
        mov eax, eax
        imul rax, rax, 72
        or dword[rcx + rax], -1
        dec dword[r14 + 16]
        add rsp, 168
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB82_2:
        lea r15, [rbp + 16]
        lea r14, [pyt_L_str_11]
        mov rdi, r14
        call strlen
        mov qword[rbp - 56], 2
        and qword[rbp - 48], 0
        mov qword[rbp - 40], r14
        mov dword[rbp - 32], eax
        and dword[rbp - 28], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r14, [rbp - 88]
        mov rdi, r14
        mov rsi, rbx
        call tp_str
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 56]
        movups xmm1, dqword[rbp - 40]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r14, [rbp - 120]
        mov rdi, r14
        mov rsi, rbx
        call tp_add
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
_tp_dict_new:
        push rbp
        mov rbp, rsp
        push 72
        pop rdi
        pop rbp
        jmp calloc
_tp_dict_copy:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 64
        mov r14, rsi
        mov rbx, rdi
        mov r15, qword[rbp + 24]
        call _tp_dict_new
        mov r12, rax
        push 72
        pop rcx
        mov rdi, rax
        mov rsi, r15
        rep movsb
        and dword[rax], 0
        movsxd rax, dword[r15 + 20]
        imul rdi, rax, 72
        call calloc
        mov qword[r12 + 8], rax
        mov rsi, qword[r15 + 8]
        movsxd rcx, dword[r15 + 20]
        imul rdx, rcx, 72
        mov rdi, rax
        call memcpy
        mov qword[rbp - 64], 3
        mov qword[rbp - 56], r12
        mov dword[rbp - 48], 1
        and qword[rbp - 44], 0
        and dword[rbp - 36], 0
        mov rdi, r14
        call tp_gcinc
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_grey
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 64
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_tp_dict_next:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        cmp dword[rsi + 16], 0
        je pyt_LBB85_4
        movsxd rcx, dword[rsi + 28]
        mov rdx, qword[rsi + 8]
        mov eax, dword[rsi + 24]
pyt_LBB85_2:
        inc eax
        cdqe
        and rax, rcx
        mov dword[rsi + 24], eax
        imul rdi, rax, 72
        cmp dword[rdx + rdi], 0
        jle pyt_LBB85_2
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB85_4:
        mov rbx, rdi
        lea r14, [pyt_L_str_12]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_merge:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 88]
        call tp_get
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 56]
        mov rsi, r14
        call tp_get
        xor r15d, r15d
pyt_LBB86_1:
        mov rsi, qword[rbp - 48]
        cmp r15d, dword[rsi + 16]
        jge pyt_LBB86_3
        mov rdi, r14
        call _tp_dict_next
        mov rsi, qword[rbp - 80]
        mov rcx, qword[rbp - 48]
        mov rcx, qword[rcx + 8]
        cdqe
        imul rax, rax, 72
        movups xmm0, dqword[rcx + rax + 8]
        movups xmm1, dqword[rcx + rax + 24]
        movups xmm2, dqword[rcx + rax + 40]
        movups xmm3, dqword[rcx + rax + 56]
        movups dqword[rsp + 48], xmm3
        movups dqword[rsp + 32], xmm2
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call _tp_dict_set
        inc r15d
        jmp pyt_LBB86_1
pyt_LBB86_3:
        movups xmm0, dqword[tp_None+16]
        movups dqword[rbx + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_dict:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov r14, rsi
        mov rbx, rdi
        call _tp_dict_new
        test r14, r14
        je pyt_LBB87_2
        mov qword[rbp - 48], 3
        mov qword[rbp - 40], rax
        mov dword[rbp - 32], 1
        and qword[rbp - 28], 0
        and dword[rbp - 20], 0
        mov rdi, r14
        call tp_gcinc
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_grey
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        jmp pyt_LBB87_3
pyt_LBB87_2:
        mov qword[rbx], 3
        mov qword[rbx + 8], rax
        mov dword[rbx + 16], 1
        and qword[rbx + 20], 0
        and dword[rbx + 28], 0
pyt_LBB87_3:
        mov rax, rbx
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
tp_dict_n:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov rbx, rcx
        mov r14d, edx
        mov r12, rsi
        mov r15, rdi
        call tp_dict
        xor r13d, r13d
        test r14d, r14d
        cmovle r14d, r13d
        add r14d, r14d
pyt_LBB88_1:
        cmp r14, r13
        je pyt_LBB88_3
        movsxd rax, r13d
        shl rax, 5
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        movups xmm0, dqword[rbx + rax]
        movups xmm1, dqword[rbx + rax + 16]
        movups xmm2, dqword[rbx + rax + 32]
        movups xmm3, dqword[rbx + rax + 48]
        movups dqword[rsp + 80], xmm3
        movups dqword[rsp + 64], xmm2
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        mov rdi, r12
        call tp_set
        add r13, 2
        jmp pyt_LBB88_1
pyt_LBB88_3:
        mov rax, r15
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_set:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov rbx, rdi
        lea r15, [rbp + 80]
        lea r13, [rbp + 48]
        lea r12, [rbp + 16]
        mov eax, dword[r12]
        cmp eax, 4
        je pyt_LBB89_5
        cmp eax, 3
        jne pyt_LBB89_14
        cmp dword[r12 + 16], 2
        jne pyt_LBB89_15
        lea r14, [pyt_L_str_63]
        mov rdi, r14
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r14
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rsi, [rbp - 104]
        push 8
        pop rdx
        mov rdi, rbx
        call _tp_lookup_
        test eax, eax
        je pyt_LBB89_15
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r14, [rbp - 72]
        push 2
        pop rdx
        mov rdi, r14
        mov rsi, rbx
        xor eax, eax
        call tp_params_v
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 104]
        movups xmm1, dqword[rbp - 88]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 136]
        mov rsi, rbx
        call tp_call
        jmp pyt_LBB89_16
pyt_LBB89_5:
        mov eax, dword[r13]
        test eax, eax
        je pyt_LBB89_11
        cmp eax, 2
        je pyt_LBB89_12
        cmp eax, 1
        jne pyt_LBB89_14
        cvttsd2si edx, qword[r13 + 8]
        mov rsi, qword[r12 + 8]
        test edx, edx
        jns pyt_LBB89_10
        add edx, dword[rsi + 16]
pyt_LBB89_10:
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_list_set
        jmp pyt_LBB89_16
pyt_LBB89_15:
        mov rsi, qword[r12 + 8]
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_dict_set
        jmp pyt_LBB89_16
pyt_LBB89_12:
        lea r14, [pyt_L_str_56]
        mov rdi, r14
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r14
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_cmp
        test eax, eax
        jne pyt_LBB89_14
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 72]
        push 2
        pop rdx
        mov rsi, rbx
        xor eax, eax
        call tp_params_v
        lea rdi, [rbp - 72]
        mov rsi, rbx
        call tp_extend
        jmp pyt_LBB89_16
pyt_LBB89_11:
        mov rsi, qword[r12 + 8]
        mov edx, dword[rsi + 16]
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_list_insert
pyt_LBB89_16:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB89_14:
        lea r14, [pyt_L_str_65]
        mov rdi, r14
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r14
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
_tp_dcall:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call rdx
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_tp_tcall:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov r14, rsi
        mov rbx, rdi
        lea r15, [rbp + 16]
        test byte[r15 + 16], 2
        je pyt_LBB91_2
        mov rsi, qword[r14 + 51304]
        mov rax, qword[r15 + 8]
        movups xmm0, dqword[rax + 8]
        movups xmm1, dqword[rax + 24]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        xor edx, edx
        call _tp_list_insert
pyt_LBB91_2:
        mov rdi, rbx
        mov rsi, r14
        call qword[r15 + 24]
        mov rax, rbx
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_fnc_new:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 64
        mov r15, rcx
        mov r12d, edx
        mov r14, rsi
        mov rbx, rdi
        push 104
        pop rdi
        call calloc
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rax + 88], xmm1
        movups dqword[rax + 72], xmm0
        movaps xmm0, dqword[rbp + 48]
        movaps xmm1, dqword[rbp + 64]
        movups dqword[rax + 8], xmm0
        movups dqword[rax + 24], xmm1
        movaps xmm0, dqword[rbp + 80]
        movaps xmm1, dqword[rbp + 96]
        movups dqword[rax + 40], xmm0
        movups dqword[rax + 56], xmm1
        mov qword[rbp - 64], 5
        mov qword[rbp - 56], rax
        mov dword[rbp - 48], r12d
        and dword[rbp - 44], 0
        mov qword[rbp - 40], r15
        mov rdi, r14
        call tp_gcinc
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_grey
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 64
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tp_def:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 96
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movaps dqword[rbp - 64], xmm0
        movups xmm0, dqword[tp_None]
        movaps dqword[rbp - 80], xmm0
        push 104
        pop rdi
        call calloc
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rax + 88], xmm1
        movups dqword[rax + 72], xmm0
        movaps xmm0, dqword[rbp - 80]
        movaps xmm1, dqword[rbp - 64]
        movups dqword[rax + 8], xmm0
        movups dqword[rax + 24], xmm1
        movaps xmm0, dqword[rbp + 48]
        movaps xmm1, dqword[rbp + 64]
        movups dqword[rax + 40], xmm0
        movups dqword[rax + 56], xmm1
        mov qword[rbp - 48], 5
        mov qword[rbp - 40], rax
        mov qword[rbp - 32], 1
        and qword[rbp - 24], 0
        mov rdi, r14
        call tp_gcinc
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_grey
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 96
        pop rbx
        pop r14
        pop rbp
        ret
tp_fnc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 168
        mov r15, rdx
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movaps dqword[rbp - 144], xmm0
        movups xmm1, dqword[tp_None]
        movaps dqword[rbp - 160], xmm1
        movaps dqword[rbp - 128], xmm1
        movaps dqword[rbp - 112], xmm0
        movaps dqword[rbp - 96], xmm1
        movaps dqword[rbp - 80], xmm0
        push 104
        pop rdi
        call calloc
        movaps xmm0, dqword[rbp - 96]
        movaps xmm1, dqword[rbp - 80]
        movups dqword[rax + 88], xmm1
        movups dqword[rax + 72], xmm0
        movaps xmm0, dqword[rbp - 128]
        movaps xmm1, dqword[rbp - 112]
        movups dqword[rax + 8], xmm0
        movups dqword[rax + 24], xmm1
        movaps xmm0, dqword[rbp - 160]
        movaps xmm1, dqword[rbp - 144]
        movups dqword[rax + 40], xmm0
        movups dqword[rax + 56], xmm1
        mov qword[rbp - 56], 5
        mov qword[rbp - 48], rax
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r15
        mov rdi, r14
        call tp_gcinc
        movups xmm0, dqword[rbp - 56]
        movups xmm1, dqword[rbp - 40]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_grey
        movups xmm0, dqword[rbp - 56]
        movups xmm1, dqword[rbp - 40]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 168
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_method:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov r15, rdx
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movaps dqword[rbp - 112], xmm0
        movups xmm1, dqword[tp_None]
        movaps dqword[rbp - 128], xmm1
        movaps dqword[rbp - 96], xmm1
        movaps dqword[rbp - 80], xmm0
        push 104
        pop rdi
        call calloc
        movaps xmm0, dqword[rbp - 96]
        movaps xmm1, dqword[rbp - 80]
        movups dqword[rax + 88], xmm1
        movups dqword[rax + 72], xmm0
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rax + 8], xmm0
        movups dqword[rax + 24], xmm1
        movaps xmm0, dqword[rbp - 128]
        movaps xmm1, dqword[rbp - 112]
        movups dqword[rax + 40], xmm0
        movups dqword[rax + 56], xmm1
        mov qword[rbp - 56], 5
        mov qword[rbp - 48], rax
        mov qword[rbp - 40], 2
        mov qword[rbp - 32], r15
        mov rdi, r14
        call tp_gcinc
        movups xmm0, dqword[rbp - 56]
        movups xmm1, dqword[rbp - 40]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_grey
        movups xmm0, dqword[rbp - 56]
        movups xmm1, dqword[rbp - 40]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_data:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 64
        mov r14, rcx
        mov r15d, edx
        mov r12, rsi
        mov rbx, rdi
        push 16
        pop rdi
        call calloc
        mov qword[rbp - 64], 6
        mov qword[rbp - 56], rax
        mov qword[rbp - 48], r14
        mov dword[rbp - 40], r15d
        and dword[rbp - 36], 0
        mov rdi, r12
        call tp_gcinc
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r12
        call tp_grey
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 64
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tp_params:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov rcx, qword[rsi + 51272]
        mov rdx, qword[rcx + 8]
        movsxd rdi, dword[rsi + 51992]
        shl rdi, 5
        movups xmm0, dqword[rdx + rdi]
        movups xmm1, dqword[rdx + rdi + 16]
        movups dqword[rsi + 51296], xmm0
        movups dqword[rsi + 51312], xmm1
        mov rcx, qword[rcx + 8]
        movups xmm0, dqword[rcx + rdi]
        movups xmm1, dqword[rcx + rdi + 16]
        movups dqword[rax], xmm0
        movups dqword[rax + 16], xmm1
        mov rcx, qword[rax + 8]
        and dword[rcx + 16], 0
        pop rbp
        ret
tp_params_n:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rcx
        mov r13d, edx
        mov r15, rsi
        mov r14, rdi
        call tp_params
        mov qword[rbp - 48], r14
        mov r12, qword[r14 + 8]
        xor r14d, r14d
        test r13d, r13d
        cmovg r14d, r13d
pyt_LBB98_1:
        sub r14, 1
        jb pyt_LBB98_3
        mov edx, dword[r12 + 16]
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r15
        mov rsi, r12
        call _tp_list_insert
        add rbx, 32
        jmp pyt_LBB98_1
pyt_LBB98_3:
        mov rax, qword[rbp - 48]
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_params_v:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        mov r12d, edx
        mov r14, rsi
        mov rbx, rdi
        lea r15, [rbp - 240]
        mov qword[r15 + 24], rcx
        mov qword[r15 + 32], r8
        mov qword[r15 + 40], r9
        test al, al
        je pyt_LBB99_5
        movaps dqword[rbp - 192], xmm0
        movaps dqword[rbp - 176], xmm1
        movaps dqword[rbp - 160], xmm2
        movaps dqword[rbp - 144], xmm3
        movaps dqword[rbp - 128], xmm4
        movaps dqword[rbp - 112], xmm5
        movaps dqword[rbp - 96], xmm6
        movaps dqword[rbp - 80], xmm7
pyt_LBB99_5:
        call tp_params
        mov qword[rbp - 48], r15
        lea rax, [rbp + 16]
        mov qword[rbp - 56], rax
        mov rax, 206158430232
        mov qword[rbp - 64], rax
        mov r15, qword[rbx + 8]
        xor r13d, r13d
        test r12d, r12d
        cmovg r13d, r12d
pyt_LBB99_1:
        sub r13d, 1
        jb pyt_LBB99_3
        mov rax, qword[rbp - 56]
        lea rcx, [rax + 32]
        mov qword[rbp - 56], rcx
        mov edx, dword[r15 + 16]
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        mov rsi, r15
        call _tp_list_insert
        jmp pyt_LBB99_1
pyt_LBB99_3:
        mov rax, rbx
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_string_t:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov qword[rdi], 2
        mov dword[rdi + 24], edx
        and dword[rdi + 28], 0
        movsxd r14, edx
        lea rdi, [r14 + 12]
        call calloc
        mov qword[rbx + 8], rax
        mov dword[rax + 4], r14d
        add rax, 8
        mov qword[rbx + 16], rax
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
tp_string_copy:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r12d, ecx
        mov r13, rdx
        mov r14, rsi
        mov rbx, rdi
        lea r15, [rbp - 72]
        mov rdi, r15
        mov edx, ecx
        call tp_string_t
        mov rdi, qword[r15 + 8]
        add rdi, 8
        movsxd rdx, r12d
        mov rsi, r13
        call memcpy
        mov rdi, r14
        call tp_gcinc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_grey
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_string_sub:
        push rbp
        mov rbp, rsp
        mov eax, dword[rbp + 40]
        mov esi, edx
        sar esi, 31
        and esi, eax
        add esi, edx
        xor edx, edx
        test esi, esi
        cmovg edx, esi
        cmp edx, eax
        cmovge edx, eax
        mov esi, ecx
        sar esi, 31
        and esi, eax
        add esi, ecx
        cmp eax, esi
        cmovl esi, eax
        mov rax, rdi
        cmp edx, esi
        cmovg esi, edx
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rdi + 16], xmm1
        movups dqword[rdi], xmm0
        movsxd rcx, edx
        add qword[rdi + 16], rcx
        sub esi, ecx
        mov dword[rdi + 24], esi
        pop rbp
        ret
tp_printf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 328
        mov qword[rbp - 56], rdx
        mov qword[rbp - 64], rsi
        mov qword[rbp - 72], rdi
        lea r15, [rbp - 336]
        mov qword[r15 + 24], rcx
        mov qword[r15 + 32], r8
        mov qword[r15 + 40], r9
        test al, al
        je pyt_LBB103_2
        movaps dqword[rbp - 288], xmm0
        movaps dqword[rbp - 272], xmm1
        movaps dqword[rbp - 256], xmm2
        movaps dqword[rbp - 240], xmm3
        movaps dqword[rbp - 224], xmm4
        movaps dqword[rbp - 208], xmm5
        movaps dqword[rbp - 192], xmm6
        movaps dqword[rbp - 176], xmm7
pyt_LBB103_2:
        lea r12, [rbp - 128]
        mov qword[r12 + 16], r15
        lea rax, [rbp + 16]
        mov qword[r12 + 8], rax
        mov rax, 206158430232
        mov qword[r12], rax
        xor edi, edi
        xor esi, esi
        mov rcx, r12
        call vsnprintf
        mov r13d, eax
        lea r14, [rbp - 160]
        mov rdi, r14
        mov edx, eax
        call tp_string_t
        mov rax, qword[r14]
        mov qword[rbp - 48], rax
        mov rbx, qword[r14 + 8]
        movups xmm0, dqword[r14 + 16]
        movups dqword[rbp - 88], xmm0
        lea rdi, [rbx + 8]
        mov rax, 206158430232
        mov qword[r12], rax
        lea rax, [rbp + 16]
        mov qword[r12 + 8], rax
        mov qword[r12 + 16], r15
        inc r13d
        movsxd rsi, r13d
        mov rdx, qword[rbp - 56]
        mov rcx, r12
        call vsnprintf
        mov rax, qword[rbp - 48]
        mov qword[rbp - 104], rax
        mov qword[rbp - 96], rbx
        mov rbx, qword[rbp - 64]
        mov rdi, rbx
        call tp_gcinc
        movups xmm0, dqword[rbp - 104]
        movups xmm1, dqword[rbp - 88]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        movups xmm0, dqword[rbp - 104]
        movups xmm1, dqword[rbp - 88]
        mov rax, qword[rbp - 72]
        movups dqword[rax + 16], xmm1
        movups dqword[rax], xmm0
        add rsp, 328
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_tp_str_index:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, dword[rbp + 40]
        movsxd r14, dword[rbp + 72]
        mov r13, qword[rbp + 32]
        mov r15, qword[rbp + 64]
        xor ebx, ebx
pyt_LBB104_1:
        cmp r12d, r14d
        jl pyt_LBB104_2
        movsxd rdi, ebx
        add rdi, r13
        mov rsi, r15
        mov rdx, r14
        call memcmp
        test eax, eax
        je pyt_LBB104_4
        inc ebx
        dec r12d
        jmp pyt_LBB104_1
pyt_LBB104_2:
        push -1
        pop rax
        jmp pyt_LBB104_5
pyt_LBB104_4:
        mov eax, ebx
pyt_LBB104_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_join:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov rbx, rsi
        mov qword[rbp - 104], rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 136]
        call tp_get
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx + 51296]
        movups xmm1, dqword[rbx + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 192]
        mov qword[rbp - 48], rbx
        mov rsi, rbx
        call tp_get
        xor ebx, ebx
        lea r15, [rbp - 80]
        xor r14d, r14d
        xor edx, edx
pyt_LBB105_1:
        mov rax, qword[rbp - 184]
        movsxd rcx, dword[rax + 16]
        cmp r14, rcx
        jge pyt_LBB105_5
        xor r12d, r12d
        test rbx, rbx
        je pyt_LBB105_4
        mov r12d, dword[rbp - 112]
pyt_LBB105_4:
        add r12d, edx
        mov rax, qword[rax + 8]
        movups xmm0, dqword[rax + rbx]
        movups xmm1, dqword[rax + rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r15
        mov rsi, qword[rbp - 48]
        call tp_str
        add r12d, dword[rbp - 56]
        inc r14
        add rbx, 32
        mov edx, r12d
        jmp pyt_LBB105_1
pyt_LBB105_5:
        lea rbx, [rbp - 80]
        mov rdi, rbx
        call tp_string_t
        mov rax, qword[rbx]
        mov qword[rbp - 96], rax
        mov rax, qword[rbx + 8]
        movups xmm0, dqword[rbx + 16]
        movaps dqword[rbp - 160], xmm0
        mov qword[rbp - 88], rax
        lea r13, [rax + 8]
        xor ebx, ebx
        xor r15d, r15d
        xor r14d, r14d
pyt_LBB105_6:
        mov rax, qword[rbp - 184]
        movsxd rcx, dword[rax + 16]
        cmp r15, rcx
        jge pyt_LBB105_10
        test rbx, rbx
        je pyt_LBB105_9
        movsxd r14, r14d
        lea rdi, [r14 + r13]
        mov rsi, qword[rbp - 120]
        movsxd rdx, dword[rbp - 112]
        call memcpy
        add r14d, dword[rbp - 112]
        mov rax, qword[rbp - 184]
pyt_LBB105_9:
        mov rax, qword[rax + 8]
        movups xmm0, dqword[rax + rbx]
        movups xmm1, dqword[rax + rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 80]
        mov rsi, qword[rbp - 48]
        call tp_str
        mov rsi, qword[rbp - 64]
        movsxd r12, dword[rbp - 56]
        movsxd r14, r14d
        lea rdi, [r14 + r13]
        mov rdx, r12
        call memcpy
        add r14d, r12d
        inc r15
        add rbx, 32
        jmp pyt_LBB105_6
pyt_LBB105_10:
        mov rax, qword[rbp - 96]
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 88]
        mov qword[rbp - 72], rax
        movaps xmm0, dqword[rbp - 160]
        movups dqword[rbp - 64], xmm0
        mov rbx, qword[rbp - 48]
        mov rdi, rbx
        call tp_gcinc
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        mov rax, qword[rbp - 104]
        movups dqword[rax + 16], xmm1
        movups dqword[rax], xmm0
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_split:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 136]
        mov rdi, r12
        call tp_get
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r13, [rbp - 176]
        mov rdi, r13
        mov rsi, r14
        call tp_get
        mov rdi, rbx
        mov qword[rbp - 96], r14
        mov rsi, r14
        call tp_list
        mov qword[rbp - 144], rbx
        mov rax, qword[rbx + 8]
        mov qword[rbp - 88], rax
        mov ecx, dword[r12 + 24]
        mov r14d, dword[r13 + 24]
        mov rax, qword[r12 + 16]
        mov qword[rbp - 48], rax
pyt_LBB106_1:
        mov r12, qword[rbp - 160]
        movsxd r13, r14d
        xor r15d, r15d
        mov qword[rbp - 104], rcx
        mov ebx, ecx
pyt_LBB106_2:
        cmp ebx, r14d
        jl pyt_LBB106_7
        movsxd rdi, r15d
        add rdi, qword[rbp - 48]
        mov rsi, r12
        mov rdx, r13
        call memcmp
        test eax, eax
        je pyt_LBB106_5
        inc r15d
        dec ebx
        jmp pyt_LBB106_2
pyt_LBB106_5:
        cmp r15d, -1
        je pyt_LBB106_7
        movups xmm0, dqword[rbp - 136]
        mov rdx, qword[rbp - 104]
        mov eax, edx
        sar eax, 31
        and eax, edx
        mov ecx, r15d
        sar ecx, 31
        and ecx, edx
        add ecx, r15d
        cmp edx, ecx
        cmovl ecx, edx
        movaps dqword[rbp - 80], xmm0
        cmp eax, ecx
        cmovg ecx, eax
        mov edx, dword[rbp - 108]
        cdqe
        mov rsi, qword[rbp - 48]
        add rsi, rax
        sub ecx, eax
        mov qword[rbp - 64], rsi
        mov dword[rbp - 56], ecx
        mov dword[rbp - 52], edx
        mov rsi, qword[rbp - 88]
        mov edx, dword[rsi + 16]
        movaps xmm0, dqword[rbp - 80]
        movaps xmm1, dqword[rbp - 64]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 96]
        call _tp_list_insert
        mov r14d, dword[rbp - 152]
        lea eax, [r14 + r15]
        cdqe
        add rax, qword[rbp - 120]
        mov qword[rbp - 48], rax
        mov qword[rbp - 120], rax
        mov ecx, dword[rbp - 112]
        sub ecx, r14d
        sub ecx, r15d
        mov dword[rbp - 112], ecx
        jmp pyt_LBB106_1
pyt_LBB106_7:
        movups xmm0, dqword[rbp - 136]
        mov rdx, qword[rbp - 104]
        mov eax, edx
        sar eax, 31
        and eax, edx
        lea ecx, [rax + rdx]
        cmp edx, ecx
        cmovl ecx, edx
        movaps dqword[rbp - 80], xmm0
        cmp eax, ecx
        cmovg ecx, eax
        mov edx, dword[rbp - 108]
        cdqe
        mov rsi, qword[rbp - 48]
        add rsi, rax
        sub ecx, eax
        mov qword[rbp - 64], rsi
        mov dword[rbp - 56], ecx
        mov dword[rbp - 52], edx
        mov rsi, qword[rbp - 88]
        mov edx, dword[rsi + 16]
        movaps xmm0, dqword[rbp - 80]
        movaps xmm1, dqword[rbp - 64]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 96]
        call _tp_list_insert
        mov rax, qword[rbp - 144]
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_find:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov r14, rsi
        mov qword[rbp - 48], rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 112]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 80]
        mov rdi, r12
        mov rsi, r14
        call tp_get
        mov r13d, dword[r15 + 24]
        movsxd r14, dword[r12 + 24]
        mov rbx, qword[r15 + 16]
        mov r15, qword[r12 + 16]
        xor r12d, r12d
pyt_LBB107_1:
        cmp r13d, r14d
        jl pyt_LBB107_2
        movsxd rdi, r12d
        add rdi, rbx
        mov rsi, r15
        mov rdx, r14
        call memcmp
        test eax, eax
        je pyt_LBB107_3
        inc r12d
        dec r13d
        jmp pyt_LBB107_1
pyt_LBB107_2:
        push -1
        pop r12
pyt_LBB107_3:
        cvtsi2sd xmm0, r12d
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        mov rax, qword[rbp - 48]
        movups dqword[rax], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rax + 16], xmm1
        movsd qword[rax + 8], xmm0
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_str_index:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov rbx, rsi
        mov qword[rbp - 56], rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 152]
        mov rdi, r12
        call tp_get
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx + 51296]
        movups xmm1, dqword[rbx + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r13, [rbp - 120]
        mov rdi, r13
        mov qword[rbp - 48], rbx
        mov rsi, rbx
        call tp_get
        mov r14d, dword[r12 + 24]
        movsxd r15, dword[r13 + 24]
        mov rbx, qword[r12 + 16]
        mov r12, qword[r13 + 16]
        xor r13d, r13d
pyt_LBB108_1:
        cmp r14d, r15d
        jl pyt_LBB108_6
        movsxd rdi, r13d
        add rdi, rbx
        mov rsi, r12
        mov rdx, r15
        call memcmp
        test eax, eax
        je pyt_LBB108_4
        inc r13d
        dec r14d
        jmp pyt_LBB108_1
pyt_LBB108_4:
        test r13d, r13d
        js pyt_LBB108_6
        cvtsi2sd xmm0, r13d
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        mov rax, qword[rbp - 56]
        movups dqword[rax], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rax + 16], xmm1
        movsd qword[rax + 8], xmm0
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB108_6:
        lea r14, [pyt_L_str_13]
        mov rdi, r14
        call strlen
        mov qword[rbp - 88], 2
        and qword[rbp - 80], 0
        mov qword[rbp - 72], r14
        mov dword[rbp - 64], eax
        and dword[rbp - 60], 0
        movups xmm0, dqword[rbp - 88]
        movups xmm1, dqword[rbp - 72]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        call _tp_raise
tp_str2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 104
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        mov rsi, rbx
        call tp_str
        mov rax, r14
        add rsp, 104
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_chr:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 88]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, r14
        call tp_type
        cvttsd2si eax, qword[r15 + 8]
        movzx eax, al
        mov qword[rbx], 2
        and qword[rbx + 8], 0
        lea rax, [r14 + 2*rax]
        add rax, 51480
        mov qword[rbx + 16], rax
        mov qword[rbx + 24], 1
        mov rax, rbx
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_ord:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 88]
        push 2
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        cmp dword[r15 + 24], 1
        jne pyt_LBB111_2
        mov rax, qword[rbp - 72]
        movzx eax, byte[rax]
        cvtsi2sd xmm0, eax
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movsd qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB111_2:
        lea r14, [pyt_L_str_14]
        mov rdi, r14
        call strlen
        mov qword[rbp - 56], 2
        and qword[rbp - 48], 0
        mov qword[rbp - 40], r14
        mov dword[rbp - 32], eax
        and dword[rbp - 28], 0
        movups xmm0, dqword[rbp - 56]
        movups xmm1, dqword[rbp - 40]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_strip:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov r13, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 160]
        push 2
        pop rdx
        mov rdi, r12
        mov rsi, r13
        call tp_type
        mov r15, qword[r12 + 16]
        mov ebx, dword[r12 + 24]
        xor eax, eax
        test ebx, ebx
        mov ecx, 0
        cmovg ecx, ebx
        mov rdx, 4294977024
        xor r12d, r12d
pyt_LBB112_1:
        cmp rcx, rax
        je pyt_LBB112_6
        movzx esi, byte[r15 + rax]
        cmp rsi, 32
        ja pyt_LBB112_4
        bt rdx, rsi
        jb pyt_LBB112_5
pyt_LBB112_4:
        cmp ebx, eax
        cmovge ebx, eax
        lea esi, [rax + 1]
        cmp r12d, esi
        cmovle r12d, esi
pyt_LBB112_5:
        inc rax
        jmp pyt_LBB112_1
pyt_LBB112_6:
        sub r12d, ebx
        js pyt_LBB112_7
        mov qword[rbp - 56], r13
        lea r13, [rbp - 128]
        mov rdi, r13
        mov edx, r12d
        call tp_string_t
        mov rax, qword[r13]
        mov qword[rbp - 48], rax
        mov qword[rbp - 64], r14
        mov r14, qword[r13 + 8]
        movups xmm0, dqword[r13 + 16]
        movups dqword[rbp - 80], xmm0
        lea rdi, [r14 + 8]
        movsxd rax, ebx
        add r15, rax
        mov edx, r12d
        mov rsi, r15
        call memcpy
        mov rax, qword[rbp - 48]
        mov qword[rbp - 96], rax
        mov qword[rbp - 88], r14
        mov r14, qword[rbp - 64]
        mov rbx, qword[rbp - 56]
        mov rdi, rbx
        call tp_gcinc
        movups xmm0, dqword[rbp - 96]
        movups xmm1, dqword[rbp - 80]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        movups xmm0, dqword[rbp - 96]
        movups xmm1, dqword[rbp - 80]
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        jmp pyt_LBB112_9
pyt_LBB112_7:
        lea rsi, [pyt_L_str_15]
        mov rdi, r14
        call tp_string
pyt_LBB112_9:
        mov rax, r14
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_replace:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov r14, rsi
        mov qword[rbp - 96], rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 192]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rbx, [rbp - 240]
        mov rdi, rbx
        mov rsi, r14
        call tp_get
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 160]
        mov qword[rbp - 88], r14
        mov rsi, r14
        call tp_get
        mov r13, qword[r15 + 16]
        mov eax, dword[r15 + 24]
        movsxd r15, dword[rbx + 24]
        mov r12, qword[rbx + 16]
        mov ecx, r15d
        neg ecx
        mov dword[rbp - 64], ecx
        mov dword[rbp - 48], 0
        mov dword[rbp - 56], eax
        mov ebx, eax
pyt_LBB113_1:
        mov dword[rbp - 72], ebx
        xor r14d, r14d
pyt_LBB113_2:
        cmp ebx, r15d
        jl pyt_LBB113_7
        movsxd rdi, r14d
        add rdi, r13
        mov rsi, r12
        mov rdx, r15
        call memcmp
        test eax, eax
        je pyt_LBB113_5
        inc r14d
        dec ebx
        jmp pyt_LBB113_2
pyt_LBB113_5:
        cmp r14d, -1
        je pyt_LBB113_7
        inc dword[rbp - 48]
        lea eax, [r15 + r14]
        cdqe
        add r13, rax
        mov ebx, dword[rbp - 72]
        add ebx, dword[rbp - 64]
        sub ebx, r14d
        jmp pyt_LBB113_1
pyt_LBB113_7:
        mov edx, dword[rbp - 136]
        sub edx, r15d
        imul edx, dword[rbp - 48]
        add edx, dword[rbp - 56]
        lea rbx, [rbp - 128]
        mov rdi, rbx
        call tp_string_t
        mov rax, qword[rbx]
        mov qword[rbp - 64], rax
        mov rax, qword[rbx + 8]
        movups xmm0, dqword[rbx + 16]
        movaps dqword[rbp - 208], xmm0
        mov qword[rbp - 80], rax
        add rax, 8
        mov qword[rbp - 56], rax
        mov rax, qword[rbp - 176]
        mov qword[rbp - 48], rax
        mov r12d, dword[rbp - 168]
pyt_LBB113_8:
        movsxd rbx, dword[rbp - 216]
        mov rax, qword[rbp - 224]
        mov qword[rbp - 72], rax
        xor r14d, r14d
pyt_LBB113_9:
        cmp r12d, ebx
        jl pyt_LBB113_14
        movsxd r15, r14d
        mov rax, qword[rbp - 48]
        lea r13, [rax + r15]
        mov rdi, r13
        mov rsi, qword[rbp - 72]
        mov rdx, rbx
        call memcmp
        test eax, eax
        je pyt_LBB113_12
        inc r14d
        dec r12d
        jmp pyt_LBB113_9
pyt_LBB113_12:
        cmp r14d, -1
        je pyt_LBB113_14
        mov rbx, qword[rbp - 56]
        mov rdi, rbx
        mov rsi, qword[rbp - 48]
        mov rdx, r15
        call memcpy
        add rbx, r15
        movsxd rax, dword[rbp - 216]
        add r13, rax
        sub r12d, eax
        mov rsi, qword[rbp - 144]
        movsxd rdx, dword[rbp - 136]
        mov rdi, rbx
        call memcpy
        movsxd rax, dword[rbp - 136]
        add rbx, rax
        mov qword[rbp - 56], rbx
        mov qword[rbp - 48], r13
        jmp pyt_LBB113_8
pyt_LBB113_14:
        movsxd rdx, dword[rbp - 168]
        add rdx, qword[rbp - 176]
        mov rsi, qword[rbp - 48]
        sub rdx, rsi
        mov rdi, qword[rbp - 56]
        call memcpy
        mov rax, qword[rbp - 64]
        mov qword[rbp - 128], rax
        mov rax, qword[rbp - 80]
        mov qword[rbp - 120], rax
        movaps xmm0, dqword[rbp - 208]
        movups dqword[rbp - 112], xmm0
        mov rbx, qword[rbp - 88]
        mov rdi, rbx
        call tp_gcinc
        movups xmm0, dqword[rbp - 128]
        movups xmm1, dqword[rbp - 112]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        movups xmm0, dqword[rbp - 128]
        movups xmm1, dqword[rbp - 112]
        mov rax, qword[rbp - 96]
        movups dqword[rax + 16], xmm1
        movups dqword[rax], xmm0
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_print:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r14, rsi
        mov rax, qword[rsi + 51304]
        mov ebx, dword[rax + 16]
        xor eax, eax
        test ebx, ebx
        cmovle ebx, eax
        mov qword[rbp - 48], rdi
        lea r15, [rbp - 80]
        lea r12, [pyt_L_str_17]
        xor r13d, r13d
pyt_LBB114_1:
        cmp ebx, r13d
        je pyt_LBB114_5
        mov rdx, qword[r14 + 51304]
        mov rdi, r15
        mov rsi, r14
        mov ecx, r13d
        call _tp_list_get
        test r13d, r13d
        je pyt_LBB114_4
        mov rdi, r12
        xor eax, eax
        call printf
pyt_LBB114_4:
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_echo
        inc r13d
        jmp pyt_LBB114_1
pyt_LBB114_5:
        lea rdi, [pyt_L_str_18]
        xor eax, eax
        call printf
        movups xmm0, dqword[tp_None]
        mov rax, qword[rbp - 48]
        movups dqword[rax], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rax + 16], xmm0
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_echo:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 72
        mov rsi, rdi
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rbx, [rbp - 40]
        mov rdi, rbx
        call tp_str
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movaps dqword[rbp + 32], xmm1
        movaps dqword[rbp + 16], xmm0
        mov rdi, qword[rbp + 32]
        movsxd rsi, dword[rbp + 40]
        add rsp, 72
        pop rbx
        pop rbp
        jmp output
tp_bind:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        mov r14, rsi
        mov qword[rbp - 56], rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 256]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 224]
        push 5
        pop rdx
        mov rdi, r12
        mov rsi, r14
        call tp_type
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r13, [rbp - 192]
        mov rdi, r13
        mov rsi, r14
        call tp_get
        mov ebx, dword[r12 + 16]
        or ebx, 2
        mov rax, qword[r12 + 24]
        mov qword[rbp - 48], rax
        mov rax, qword[r12 + 8]
        movups xmm0, dqword[rax + 40]
        movups xmm1, dqword[rax + 56]
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 160], xmm0
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movaps dqword[rbp - 128], xmm0
        movaps dqword[rbp - 112], xmm1
        movups xmm0, dqword[rax + 72]
        movups xmm1, dqword[rax + 88]
        movaps dqword[rbp - 96], xmm0
        movaps dqword[rbp - 80], xmm1
        push 104
        pop rdi
        call calloc
        movaps xmm0, dqword[rbp - 96]
        movaps xmm1, dqword[rbp - 80]
        movups dqword[rax + 88], xmm1
        movups dqword[rax + 72], xmm0
        movaps xmm0, dqword[rbp - 128]
        movaps xmm1, dqword[rbp - 112]
        movups dqword[rax + 8], xmm0
        movups dqword[rax + 24], xmm1
        movaps xmm0, dqword[rbp - 160]
        movaps xmm1, dqword[rbp - 144]
        movups dqword[rax + 40], xmm0
        movups dqword[rax + 56], xmm1
        mov qword[r15], 5
        mov qword[r15 + 8], rax
        mov dword[r15 + 16], ebx
        and dword[r15 + 20], 0
        mov rax, qword[rbp - 48]
        mov qword[r15 + 24], rax
        mov rdi, r14
        call tp_gcinc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_grey
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        mov rax, qword[rbp - 56]
        movups dqword[rax + 16], xmm1
        movups dqword[rax], xmm0
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_min:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        call tp_get
        mov rax, qword[r14 + 51304]
        mov r13d, dword[rax + 16]
        xor r15d, r15d
        test r13d, r13d
        cmovle r13d, r15d
        lea r12, [rbp - 72]
pyt_LBB117_1:
        cmp r13d, r15d
        je pyt_LBB117_5
        mov rdx, qword[r14 + 51304]
        mov rdi, r12
        mov rsi, r14
        mov ecx, r15d
        call _tp_list_get
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_cmp
        test eax, eax
        jle pyt_LBB117_4
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
pyt_LBB117_4:
        inc r15d
        jmp pyt_LBB117_1
pyt_LBB117_5:
        mov rax, rbx
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_max:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        call tp_get
        mov rax, qword[r14 + 51304]
        mov r13d, dword[rax + 16]
        xor r15d, r15d
        test r13d, r13d
        cmovle r13d, r15d
        lea r12, [rbp - 72]
pyt_LBB118_1:
        cmp r13d, r15d
        je pyt_LBB118_5
        mov rdx, qword[r14 + 51304]
        mov rdi, r12
        mov rsi, r14
        mov ecx, r15d
        call _tp_list_get
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_cmp
        test eax, eax
        jns pyt_LBB118_4
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
pyt_LBB118_4:
        inc r15d
        jmp pyt_LBB118_1
pyt_LBB118_5:
        mov rax, rbx
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_copy:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 88]
        mov rdi, r15
        call tp_get
        mov eax, dword[r15]
        cmp eax, 3
        je pyt_LBB119_4
        cmp eax, 4
        jne pyt_LBB119_3
        movups xmm0, dqword[rbp - 88]
        movups xmm1, dqword[rbp - 72]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        mov rsi, rbx
        call _tp_list_copy
        jmp pyt_LBB119_5
pyt_LBB119_4:
        movups xmm0, dqword[rbp - 88]
        movups xmm1, dqword[rbp - 72]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        mov rsi, rbx
        call _tp_dict_copy
pyt_LBB119_5:
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB119_3:
        lea r14, [pyt_L_str_19]
        mov rdi, r14
        call strlen
        mov qword[rbp - 56], 2
        and qword[rbp - 48], 0
        mov qword[rbp - 40], r14
        mov dword[rbp - 32], eax
        and dword[rbp - 28], 0
        movups xmm0, dqword[rbp - 56]
        movups xmm1, dqword[rbp - 40]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_len_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 104
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        mov rsi, rbx
        call tp_len
        mov rax, r14
        add rsp, 104
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_len:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        lea rax, [rbp + 16]
        mov ecx, dword[rax]
        cmp ecx, 4
        je pyt_LBB121_5
        cmp ecx, 3
        je pyt_LBB121_5
        cmp ecx, 2
        jne pyt_LBB121_4
        add rax, 24
        jmp pyt_LBB121_6
pyt_LBB121_5:
        mov rax, qword[rax + 8]
        add rax, 16
pyt_LBB121_6:
        cvtsi2sd xmm0, dword[rax]
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rdi], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rdi + 16], xmm1
        movsd qword[rdi + 8], xmm0
        mov rax, rdi
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB121_4:
        mov rbx, rsi
        lea r14, [pyt_L_str_68]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_assert:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 88]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        cvttsd2si eax, qword[r15 + 8]
        test eax, eax
        je pyt_LBB122_2
        movups xmm0, dqword[tp_None+16]
        movups dqword[r14 + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[r14], xmm0
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB122_2:
        lea r14, [pyt_L_str_20]
        mov rdi, r14
        call strlen
        mov qword[rbp - 56], 2
        and qword[rbp - 48], 0
        mov qword[rbp - 40], r14
        mov dword[rbp - 32], eax
        and dword[rbp - 28], 0
        movups xmm0, dqword[rbp - 56]
        movups xmm1, dqword[rbp - 40]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_range:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov r12, rsi
        mov qword[rbp - 48], rdi
        call tp_list
        lea rbx, [r12 + 51296]
        mov rax, qword[r12 + 51304]
        mov eax, dword[rax + 16]
        lea ecx, [rax - 2]
        cmp ecx, 2
        jae pyt_LBB123_1
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 120]
        mov rdi, r15
        mov rsi, r12
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r14, [rbp - 80]
        push 1
        pop r15
        mov rdi, r14
        mov rsi, r12
        mov edx, r15d
        call tp_type
        cvttsd2si r13d, qword[r14 + 8]
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r14, [rbp - 120]
        mov rdi, r14
        mov rsi, r12
        call tp_get
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r14, [rbp - 80]
        mov rdi, r14
        mov rsi, r12
        mov edx, r15d
        call tp_type
        movsd xmm0, qword[r14 + 8]
        mov rax, qword[r12 + 51304]
        cmp dword[rax + 16], 0
        je pyt_LBB123_4
        movsd qword[rbp - 88], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 80]
        mov rdi, r15
        mov r14, r12
        mov rsi, r12
        call tp_get
        movsd xmm0, qword[rbp - 88]
        cvttsd2si r15d, qword[r15 + 8]
        test r15d, r15d
        jne pyt_LBB123_6
        jmp pyt_LBB123_9
pyt_LBB123_1:
        cmp eax, 1
        jne pyt_LBB123_9
        mov r14, r12
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 120]
        mov rdi, r15
        mov rsi, r14
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 80]
        push 1
        pop r15
        mov rdi, r12
        mov rsi, r14
        mov edx, r15d
        call tp_type
        movsd xmm0, qword[r12 + 8]
        xor r13d, r13d
        jmp pyt_LBB123_6
pyt_LBB123_4:
        mov r14, r12
pyt_LBB123_6:
        cvttsd2si ebx, xmm0
        mov rax, qword[rbp - 48]
        mov r12, qword[rax + 8]
pyt_LBB123_7:
        xor eax, eax
        xor ecx, ecx
        cmp r13d, ebx
        setl al
        setg cl
        test r15d, r15d
        cmovg ecx, eax
        cmp cl, 1
        jne pyt_LBB123_9
        cvtsi2sd xmm0, r13d
        mov qword[rbp - 80], 1
        movsd qword[rbp - 72], xmm0
        lea rax, [rbp - 64]
        xorpd xmm0, xmm0
        movupd dqword[rax], xmm0
        mov edx, dword[r12 + 16]
        movupd xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[rsp + 16], xmm1
        movupd dqword[rsp], xmm0
        mov rdi, r14
        mov rsi, r12
        call _tp_list_insert
        add r13d, r15d
        jmp pyt_LBB123_7
pyt_LBB123_9:
        mov rax, qword[rbp - 48]
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_load:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 4224
        mov rbx, rsi
        mov r14, rdi
        lea r15, [rbp - 4224]
        mov rdi, rsi
        mov rsi, r15
        call path_arg
        lea rsi, [rbp - 96]
        mov rdi, r15
        call stat
        test eax, eax
        js pyt_LBB124_2
        test byte[rbp - 87], 64
        jne pyt_LBB124_2
        mov r15, qword[rbp - 96]
        cmp r15, 1048577
        jae pyt_LBB124_6
        lea r12, [rbp - 64]
        mov rdi, r12
        mov edx, r15d
        call tp_string_t
        mov r12, qword[r12 + 8]
        lea rsi, [r12 + 8]
        lea rdi, [rbp - 4224]
        mov rdx, r15
        call load_bounded
        cmp rax, r15
        jne pyt_LBB124_8
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        mov rdi, rbx
        call tp_gcinc
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        mov rax, r14
        add rsp, 4224
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB124_2:
        lea rdx, [pyt_L_str_21]
        lea r14, [rbp - 64]
        jmp pyt_LBB124_3
pyt_LBB124_6:
        lea r14, [pyt_L_str_22]
        mov rdi, r14
        call strlen
        mov qword[rbp - 64], 2
        and qword[rbp - 56], 0
        mov qword[rbp - 48], r14
        mov dword[rbp - 40], eax
        and dword[rbp - 36], 0
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        jmp pyt_LBB124_4
pyt_LBB124_8:
        mov rdi, r12
        call free
        lea rdx, [pyt_L_str_23]
        lea r14, [rbp - 128]
pyt_LBB124_3:
        lea rcx, [rbp - 4224]
        mov rdi, r14
        mov rsi, rbx
        xor eax, eax
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
pyt_LBB124_4:
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
path_arg:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rdi + 51296]
        movups xmm1, dqword[rdi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        mov rdi, r15
        mov rsi, rbx
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 88]
        push 2
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        mov r15d, dword[r15 + 24]
        mov eax, -4096
        lea ecx, [r15 + rax]
        cmp ecx, eax
        jbe pyt_LBB125_1
        mov rsi, qword[rbp - 72]
        mov rdi, r14
        mov rdx, r15
        call memcpy
        mov byte[r14 + r15], 0
        mov rdi, r14
        call strlen
        cmp rax, r15
        jne pyt_LBB125_4
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB125_1:
        lea r14, [pyt_L_str_186]
        jmp pyt_LBB125_2
pyt_LBB125_4:
        lea r14, [pyt_L_str_187]
pyt_LBB125_2:
        mov rdi, r14
        call strlen
        mov qword[rbp - 56], 2
        and qword[rbp - 48], 0
        mov qword[rbp - 40], r14
        mov dword[rbp - 32], eax
        and dword[rbp - 28], 0
        movups xmm0, dqword[rbp - 56]
        movups xmm1, dqword[rbp - 40]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_save:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4248
        mov rbx, rsi
        mov qword[rbp - 56], rdi
        lea r12, [rbp - 4224]
        mov rdi, rsi
        mov rsi, r12
        call path_arg
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx + 51296]
        movups xmm1, dqword[rbx + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 88]
        mov rdi, r15
        mov rsi, rbx
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r13, [rbp - 120]
        push 2
        pop rdx
        mov rdi, r13
        mov qword[rbp - 48], rbx
        mov rsi, rbx
        call tp_type
        mov r15, qword[r13 + 16]
        mov ebx, dword[r13 + 24]
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne pyt_LBB126_5
        push 11
        pop r12
        push 7
        pop r13
pyt_LBB126_2:
        test ebx, ebx
        je pyt_LBB126_7
        mov eax, 16384
        cmp ebx, eax
        cmovl eax, ebx
        movsxd r14, eax
        mov rdi, r12
        mov rsi, r13
        mov rdx, r15
        mov rcx, r14
        xor r8d, r8d
        call native_call
        sub ebx, r14d
        add r15, r14
        test rax, rax
        je pyt_LBB126_2
pyt_LBB126_4:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdx, [pyt_L_str_25]
pyt_LBB126_6:
        lea r14, [rbp - 88]
        lea rcx, [rbp - 4224]
        mov rdi, r14
        mov rbx, qword[rbp - 48]
        mov rsi, rbx
        xor eax, eax
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
pyt_LBB126_7:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne pyt_LBB126_4
        movups xmm0, dqword[tp_None+16]
        mov rax, qword[rbp - 56]
        movups dqword[rax + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rax], xmm0
        add rsp, 4248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB126_5:
        lea rdx, [pyt_L_str_24]
        jmp pyt_LBB126_6
        align 8
pyt_LCPI127_0:
        dq 0x3ff0000000000000
tp_exists:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 4128
        mov rbx, rdi
        lea r14, [rbp - 4144]
        mov rdi, rsi
        mov rsi, r14
        call path_arg
        lea rsi, [rbp - 48]
        mov rdi, r14
        call stat
        test eax, eax
        je pyt_LBB127_1
        xorps xmm0, xmm0
        jmp pyt_LBB127_3
pyt_LBB127_1:
        movsd xmm0, qword[pyt_LCPI127_0]
pyt_LBB127_3:
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rbx], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rbx + 16], xmm1
        movsd qword[rbx + 8], xmm0
        mov rax, rbx
        add rsp, 4128
        pop rbx
        pop r14
        pop rbp
        ret
tp_mtime:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 4232
        mov rbx, rsi
        mov r14, rdi
        lea r15, [rbp - 4224]
        mov rdi, rsi
        mov rsi, r15
        call path_arg
        push 11
        pop rdi
        push 38
        pop rsi
        lea rcx, [rbp - 96]
        mov rdx, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        js pyt_LBB128_2
        mov eax, dword[rbp - 80]
        cvtsi2sd xmm0, rax
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movsd qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 4232
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB128_2:
        lea rdx, [pyt_L_str_26]
        lea r14, [rbp - 128]
        lea rcx, [rbp - 4224]
        mov rdi, r14
        mov rsi, rbx
        xor eax, eax
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_istype:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 136]
        call tp_get
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 72]
        mov rdi, r15
        mov rsi, r14
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 104]
        push 2
        pop rdx
        mov rdi, r12
        mov rsi, r14
        call tp_type
        lea r13, [pyt_L_str_27]
        mov rdi, r13
        call strlen
        mov qword[r15], 2
        and qword[r15 + 8], 0
        mov qword[r15 + 16], r13
        mov dword[r15 + 24], eax
        and dword[r15 + 28], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_cmp
        test eax, eax
        je pyt_LBB129_7
        lea r15, [pyt_L_str_28]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 104]
        movups xmm1, dqword[rbp - 88]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_cmp
        test eax, eax
        je pyt_LBB129_8
        lea r15, [pyt_L_str_29]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 104]
        movups xmm1, dqword[rbp - 88]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_cmp
        test eax, eax
        je pyt_LBB129_9
        lea r15, [pyt_L_str_30]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 104]
        movups xmm1, dqword[rbp - 88]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_cmp
        test eax, eax
        je pyt_LBB129_10
        lea r15, [pyt_L_str_31]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 104]
        movups xmm1, dqword[rbp - 88]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_cmp
        test eax, eax
        je pyt_LBB129_11
        lea r15, [pyt_L_str_32]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 104]
        movups xmm1, dqword[rbp - 88]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_cmp
        test eax, eax
        jne pyt_LBB129_14
        mov eax, dword[rbp - 120]
        cmp dword[rbp - 136], 5
        sete cl
        and eax, 2
        shr eax, 1
        and al, cl
        jmp pyt_LBB129_13
pyt_LBB129_7:
        cmp dword[rbp - 136], 2
        jmp pyt_LBB129_12
pyt_LBB129_8:
        cmp dword[rbp - 136], 4
        jmp pyt_LBB129_12
pyt_LBB129_9:
        cmp dword[rbp - 136], 3
        jmp pyt_LBB129_12
pyt_LBB129_10:
        cmp dword[rbp - 136], 1
        jmp pyt_LBB129_12
pyt_LBB129_11:
        mov eax, dword[rbp - 136]
        mov ecx, dword[rbp - 120]
        xor eax, 5
        and ecx, 2
        or ecx, eax
pyt_LBB129_12:
        sete al
pyt_LBB129_13:
        movzx eax, al
        cvtsi2sd xmm0, eax
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rbx], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rbx + 16], xmm1
        movsd qword[rbx + 8], xmm0
        mov rax, rbx
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB129_14:
        lea rbx, [pyt_L_str_33]
        mov rdi, rbx
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], rbx
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call _tp_raise
        align 16
pyt_LCPI130_0:
        dd 1127219200
        dd 1160773632
        dd 0
        dd 0
pyt_LCPI130_1:
        dq 0x4330000000000000
        dq 0x4530000000000000
pyt_LCPI130_2:
        dq 0x8000000000000000
        dq 0x8000000000000000
tp_float:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movupd xmm0, dqword[rsi + 51296]
        movupd xmm1, dqword[rsi + 51312]
        movupd dqword[rsp + 16], xmm1
        movupd dqword[rsp], xmm0
        lea rdi, [rbp - 96]
        call tp_get
        mov rax, qword[r14 + 51304]
        cmp dword[rax + 16], 0
        je pyt_LBB130_1
        lea rax, [r14 + 51296]
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movupd xmm0, dqword[rax]
        movupd xmm1, dqword[rax + 16]
        movupd dqword[rsp + 16], xmm1
        movupd dqword[rsp], xmm0
        lea r15, [rbp - 64]
        mov rdi, r15
        mov rsi, r14
        call tp_get
        cvttsd2si r15d, qword[r15 + 8]
        jmp pyt_LBB130_3
pyt_LBB130_1:
        xor r15d, r15d
pyt_LBB130_3:
        mov eax, dword[rbp - 96]
        cmp eax, 1
        jne pyt_LBB130_5
        movupd xmm0, dqword[rbp - 96]
        movups xmm1, dqword[rbp - 80]
        movups dqword[rbx + 16], xmm1
        movupd dqword[rbx], xmm0
        jmp pyt_LBB130_13
pyt_LBB130_5:
        cmp eax, 2
        jne pyt_LBB130_14
        mov eax, dword[rbp - 72]
        cmp eax, 31
        jg pyt_LBB130_14
        movsxd rdx, eax
        inc rdx
        lea r14, [rbp - 64]
        mov rdi, r14
        xor esi, esi
        call memset
        mov rsi, qword[rbp - 80]
        movsxd rdx, dword[rbp - 72]
        mov rdi, r14
        call memcpy
        push 46
        pop rsi
        mov rdi, r14
        call strchr
        test rax, rax
        je pyt_LBB130_9
        lea rdi, [rbp - 64]
        xor esi, esi
        call strtod
        jmp pyt_LBB130_12
pyt_LBB130_9:
        cmp byte[rbp - 64], 45
        jne pyt_LBB130_11
        lea rdi, [rbp - 63]
        xor esi, esi
        mov edx, r15d
        call strtoul
        movq xmm1, rax
        punpckldq xmm1, dqword[pyt_LCPI130_0]
        subpd xmm1, dqword[pyt_LCPI130_1]
        movapd xmm0, xmm1
        unpckhpd xmm0, xmm1
        addsd xmm0, xmm1
        xorpd xmm0, dqword[pyt_LCPI130_2]
        jmp pyt_LBB130_12
pyt_LBB130_11:
        lea rdi, [rbp - 64]
        xor esi, esi
        mov edx, r15d
        call strtoul
        movq xmm1, rax
        punpckldq xmm1, dqword[pyt_LCPI130_0]
        subpd xmm1, dqword[pyt_LCPI130_1]
        movapd xmm0, xmm1
        unpckhpd xmm0, xmm1
        addsd xmm0, xmm1
pyt_LBB130_12:
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rbx], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rbx + 16], xmm1
        movsd qword[rbx + 8], xmm0
pyt_LBB130_13:
        mov rax, rbx
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB130_14:
        lea rbx, [pyt_L_str_34]
        mov rdi, rbx
        call strlen
        mov qword[rbp - 64], 2
        and qword[rbp - 56], 0
        mov qword[rbp - 48], rbx
        mov dword[rbp - 40], eax
        and dword[rbp - 36], 0
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call _tp_raise
tp_fpack:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 72]
        mov rdi, r12
        call tp_get
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 104]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, r14
        call tp_type
        movsd xmm0, qword[r15 + 8]
        movsd qword[r12], xmm0
        push 20
        pop rdi
        call calloc
        mov r12, rax
        mov dword[rax + 4], 8
        lea r13, [rax + 8]
        lea rsi, [rbp - 72]
        push 8
        pop rdx
        mov rdi, r13
        call memcpy
        mov qword[r15], 2
        mov qword[r15 + 8], r12
        mov qword[r15 + 16], r13
        mov qword[r15 + 24], 8
        mov rdi, r14
        call tp_gcinc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_grey
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_abs:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rbx, rdi
        lea r14, [rbp - 48]
        mov rdi, r14
        call tp_float
        movups xmm0, dqword[pyt_L__const_tp_number_val]
        mov rax, 9223372036854775807
        and rax, qword[r14 + 8]
        movups dqword[rbx], xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rbx + 16], xmm0
        mov qword[rbx + 8], rax
        mov rax, rbx
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
tp_int:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rbx, rdi
        lea r14, [rbp - 48]
        mov rdi, r14
        call tp_float
        cvttsd2si rax, qword[r14 + 8]
        cvtsi2sd xmm0, rax
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rbx], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rbx + 16], xmm1
        movsd qword[rbx + 8], xmm0
        mov rax, rbx
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
pyt_LCPI134_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
pyt_LCPI134_3:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
pyt_LCPI134_1:
        dq 0x3ff0000000000000
pyt_LCPI134_2:
        dq 0x3fe0000000000000
_roundf:
        push rbp
        mov rbp, rsp
        movapd xmm1, dqword[pyt_LCPI134_0]
        andpd xmm1, xmm0
        cvttsd2si rax, xmm1
        cvtsi2sd xmm2, rax
        subsd xmm1, xmm2
        movsd xmm3, qword[pyt_LCPI134_1]
        addsd xmm3, xmm2
        cmpltsd xmm1, qword[pyt_LCPI134_2]
        andpd xmm2, xmm1
        andnpd xmm1, xmm3
        orpd xmm1, xmm2
        movapd xmm2, dqword[pyt_LCPI134_3]
        xorpd xmm2, xmm1
        xorpd xmm3, xmm3
        cmpltsd xmm0, xmm3
        movapd xmm3, xmm0
        andnpd xmm3, xmm1
        andpd xmm0, xmm2
        orpd xmm0, xmm3
        pop rbp
        ret
tp_round:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rbx, rdi
        lea r14, [rbp - 48]
        mov rdi, r14
        call tp_float
        movsd xmm0, qword[r14 + 8]
        call _roundf
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rbx], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rbx + 16], xmm1
        movsd qword[rbx + 8], xmm0
        mov rax, rbx
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
_tp_lookup_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r12d, edx
        mov r14, rsi
        mov rbx, rdi
        mov r13, qword[rbp + 24]
        movaps xmm0, dqword[rbp + 48]
        movaps xmm1, dqword[rbp + 64]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rsi, r13
        call _tp_dict_find
        cmp eax, -1
        je pyt_LBB136_2
        mov rcx, qword[r13 + 8]
        cdqe
        imul rax, rax, 72
        movups xmm0, dqword[rcx + rax + 40]
        movups xmm1, dqword[rcx + rax + 56]
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        push 1
        pop r15
pyt_LBB136_9:
        mov eax, r15d
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB136_2:
        dec r12d
        je pyt_LBB136_10
        lea rax, [rbp + 16]
        mov eax, dword[rax + 16]
        xor r15d, r15d
        test eax, eax
        je pyt_LBB136_9
        cmp dword[r13 + 40], 3
        jne pyt_LBB136_9
        mov dword[rbp - 44], eax
        lea rax, [rbp + 48]
        add r13, 40
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        mov rsi, r14
        mov edx, r12d
        call _tp_lookup_
        test eax, eax
        je pyt_LBB136_9
        push 1
        pop r15
        cmp dword[rbp - 44], 2
        jne pyt_LBB136_9
        cmp dword[r14], 5
        jne pyt_LBB136_9
        mov r12d, dword[r14 + 16]
        or r12d, 2
        mov r13, qword[r14 + 24]
        mov rax, qword[r14 + 8]
        movups xmm0, dqword[rax + 40]
        movups xmm1, dqword[rax + 56]
        movaps dqword[rbp - 64], xmm1
        movaps dqword[rbp - 80], xmm0
        movups xmm0, dqword[rax + 72]
        movups xmm1, dqword[rax + 88]
        movaps dqword[rbp - 144], xmm0
        movaps dqword[rbp - 128], xmm1
        push 104
        pop rdi
        call calloc
        movaps xmm0, dqword[rbp - 144]
        movaps xmm1, dqword[rbp - 128]
        movups dqword[rax + 88], xmm1
        movups dqword[rax + 72], xmm0
        lea rcx, [rbp + 16]
        movups xmm0, dqword[rcx]
        movups xmm1, dqword[rcx + 16]
        movups dqword[rax + 24], xmm1
        movups dqword[rax + 8], xmm0
        movaps xmm0, dqword[rbp - 80]
        movaps xmm1, dqword[rbp - 64]
        movups dqword[rax + 56], xmm1
        movups dqword[rax + 40], xmm0
        mov qword[rbp - 112], 5
        mov qword[rbp - 104], rax
        mov dword[rbp - 96], r12d
        and dword[rbp - 92], 0
        mov qword[rbp - 88], r13
        mov rdi, rbx
        call tp_gcinc
        movups xmm0, dqword[rbp - 112]
        movups xmm1, dqword[rbp - 96]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        movups xmm0, dqword[rbp - 112]
        movups xmm1, dqword[rbp - 96]
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        jmp pyt_LBB136_9
pyt_LBB136_10:
        lea r14, [pyt_L_str_35]
        mov rdi, r14
        call strlen
        mov qword[rbp - 80], 2
        and qword[rbp - 72], 0
        mov qword[rbp - 64], r14
        mov dword[rbp - 56], eax
        and dword[rbp - 52], 0
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
_tp_lookup:
        push rbp
        mov rbp, rsp
        push 8
        pop rdx
        pop rbp
        jmp _tp_lookup_
tp_setmeta:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 72]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 136]
        push 3
        pop r12
        mov rdi, r15
        mov rsi, r14
        mov edx, r12d
        call tp_type
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r13, [rbp - 104]
        mov rdi, r13
        mov rsi, r14
        call tp_get
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r13, [rbp - 72]
        mov rdi, r13
        mov rsi, r14
        mov edx, r12d
        call tp_type
        mov rax, qword[r15 + 8]
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rax + 56], xmm1
        movups dqword[rax + 40], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rbx + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_getmeta:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 88]
        push 3
        pop rdx
        mov rdi, r15
        mov rsi, r14
        call tp_type
        mov rax, qword[r15 + 8]
        movups xmm0, dqword[rax + 40]
        movups xmm1, dqword[rax + 56]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_object:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call tp_dict
        mov dword[rbx + 16], 2
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
tp_object_new:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 168
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 120]
        push 3
        pop rdx
        mov rdi, r15
        mov rsi, r14
        call tp_type
        mov rdi, rbx
        mov rsi, r14
        call tp_object
        mov rax, qword[rbx + 8]
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rax + 56], xmm1
        movups dqword[rax + 40], xmm0
        cmp dword[rbx + 16], 2
        jne pyt_LBB141_3
        lea r15, [pyt_L_str_36]
        mov rdi, r15
        call strlen
        mov qword[rbp - 56], 2
        and qword[rbp - 48], 0
        mov qword[rbp - 40], r15
        mov dword[rbp - 32], eax
        and dword[rbp - 28], 0
        movups xmm0, dqword[rbp - 56]
        movups xmm1, dqword[rbp - 40]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rsi, [rbp - 88]
        push 8
        pop rdx
        mov rdi, r14
        call _tp_lookup_
        test eax, eax
        je pyt_LBB141_3
        lea rax, [r14 + 51296]
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 88]
        movups xmm1, dqword[rbp - 72]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 56]
        mov rsi, r14
        call tp_call
pyt_LBB141_3:
        mov rax, rbx
        add rsp, 168
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_call:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov qword[rbp - 88], rdi
        lea r13, [rbp + 48]
        lea r14, [rbp + 16]
        mov qword[rbp - 48], rsi
        lea r12, [rsi + 51296]
        mov rax, qword[r13 + 8]
        mov qword[rbp - 96], rax
        lea r15, [rbp - 128]
pyt_LBB142_1:
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[r12 + 16], xmm1
        movups dqword[r12], xmm0
        mov eax, dword[r14]
        cmp eax, 3
        jne pyt_LBB142_2
        mov eax, dword[r14 + 16]
        cmp eax, 2
        je pyt_LBB142_9
        cmp eax, 1
        jne pyt_LBB142_15
        lea rbx, [pyt_L_str_93]
        mov rdi, rbx
        call strlen
        mov qword[rbp - 80], 2
        and qword[rbp - 72], 0
        mov qword[rbp - 64], rbx
        mov dword[rbp - 56], eax
        and dword[rbp - 52], 0
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        mov rsi, r15
        push 8
        pop rdx
        call _tp_lookup_
        test eax, eax
        je pyt_LBB142_15
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 96]
        xor edx, edx
        call _tp_list_insert
        jmp pyt_LBB142_10
pyt_LBB142_9:
        mov rbx, r15
        lea r15, [pyt_L_str_94]
        mov rdi, r15
        call strlen
        mov qword[rbp - 80], 2
        and qword[rbp - 72], 0
        mov qword[rbp - 64], r15
        mov r15, rbx
        mov rdi, qword[rbp - 48]
        lea r14, [rbp + 16]
        mov dword[rbp - 56], eax
        and dword[rbp - 52], 0
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rsi, rbx
        push 8
        pop rdx
        call _tp_lookup_
        test eax, eax
        je pyt_LBB142_15
pyt_LBB142_10:
        movups xmm0, dqword[rbp - 128]
        movups xmm1, dqword[rbp - 112]
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        jmp pyt_LBB142_1
pyt_LBB142_2:
        cmp eax, 5
        jne pyt_LBB142_15
        mov r15d, dword[r14 + 16]
        test r15b, 1
        jne pyt_LBB142_11
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov r14, qword[rbp - 88]
        mov rdi, r14
        mov rbx, qword[rbp - 48]
        mov rsi, rbx
        call _tp_tcall
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        mov rax, r14
        jmp pyt_LBB142_14
pyt_LBB142_11:
        movups xmm0, dqword[tp_None+16]
        mov r12, qword[rbp - 88]
        movups dqword[r12 + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[r12], xmm0
        mov r14, qword[r14 + 8]
        movups xmm0, dqword[r14 + 40]
        movups xmm1, dqword[r14 + 56]
        movups xmm2, dqword[r14 + 72]
        movups xmm3, dqword[r14 + 88]
        movups dqword[rsp + 48], xmm3
        movups dqword[rsp + 32], xmm2
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rbx, qword[rbp - 48]
        mov rdi, rbx
        mov rsi, r12
        call tp_frame
        movsxd rax, dword[rbx + 51992]
        imul rax, rax, 200
        mov rax, qword[rbx + rax + 112]
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rax + 16], xmm1
        movups dqword[rax], xmm0
        test r15b, 2
        je pyt_LBB142_13
        mov rsi, qword[r13 + 8]
        movups xmm0, dqword[r14 + 8]
        movups xmm1, dqword[r14 + 24]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        xor edx, edx
        call _tp_list_insert
pyt_LBB142_13:
        mov rdi, qword[rbp - 48]
        mov esi, dword[rdi + 51992]
        call tp_run
        mov rax, r12
pyt_LBB142_14:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB142_15:
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 80]
        push 1
        pop rdx
        mov rbx, qword[rbp - 48]
        mov rsi, rbx
        xor eax, eax
        call tp_params_v
        lea r14, [rbp - 80]
        mov rdi, r14
        mov rsi, rbx
        call tp_print
        lea r15, [pyt_L_str_95]
        mov rdi, r15
        call strlen
        mov qword[r14], 2
        and qword[r14 + 8], 0
        mov qword[r14 + 16], r15
        mov dword[r14 + 24], eax
        and dword[r14 + 28], 0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_object_call:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 104
        mov r14, rsi
        mov rbx, rdi
        mov rax, qword[rsi + 51304]
        cmp dword[rax + 16], 0
        je pyt_LBB143_2
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        mov rdi, r15
        mov rsi, r14
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        push 3
        pop rdx
        mov rdi, rbx
        mov rsi, r14
        call tp_type
        mov dword[rbx + 16], 2
        jmp pyt_LBB143_3
pyt_LBB143_2:
        mov rdi, rbx
        mov rsi, r14
        call tp_object
pyt_LBB143_3:
        mov rax, rbx
        add rsp, 104
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_getraw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 104
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        push 3
        pop rdx
        mov rdi, rbx
        mov rsi, r14
        call tp_type
        and dword[rbx + 16], 0
        mov rax, rbx
        add rsp, 104
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_class:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 128
        mov r14, rsi
        mov rbx, rdi
        call tp_dict
        mov r12, qword[rbx + 8]
        lea r15, [pyt_L_str_37]
        mov rdi, r15
        call strlen
        mov qword[rbp - 64], 2
        and qword[rbp - 56], 0
        mov qword[rbp - 48], r15
        mov dword[rbp - 40], eax
        and dword[rbp - 36], 0
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        mov rsi, r14
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[r12 + 56], xmm1
        movups dqword[r12 + 40], xmm0
        mov rax, rbx
        add rsp, 128
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tp_builtins_bool:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 96
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r14, [rbp - 48]
        mov rdi, r14
        call tp_get
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        call tp_bool
        cvtsi2sd xmm0, eax
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rbx], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rbx + 16], xmm1
        movsd qword[rbx + 8], xmm0
        mov rax, rbx
        add rsp, 96
        pop rbx
        pop r14
        pop rbp
        ret
tp_bool:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rbp + 16]
        test ecx, ecx
        je pyt_LBB147_10
        lea rax, [rbp + 16]
        cmp ecx, 4
        je pyt_LBB147_6
        cmp ecx, 2
        je pyt_LBB147_7
        cmp ecx, 3
        je pyt_LBB147_6
        cmp ecx, 1
        jne pyt_LBB147_9
        xorpd xmm0, xmm0
        cmpneqsd xmm0, qword[rax + 8]
        movq rax, xmm0
        and eax, 1
        jmp pyt_LBB147_11
pyt_LBB147_6:
        mov rax, qword[rax + 8]
        cmp dword[rax + 16], 0
        jmp pyt_LBB147_8
pyt_LBB147_7:
        cmp dword[rax + 24], 0
pyt_LBB147_8:
        setne al
        jmp pyt_LBB147_11
pyt_LBB147_9:
        mov al, 1
        jmp pyt_LBB147_11
pyt_LBB147_10:
        xor eax, eax
pyt_LBB147_11:
        movzx eax, al
        pop rbp
        ret
tp_follow:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov rbx, rdi
        lea rax, [rbp + 16]
        mov ecx, dword[rax]
        cmp ecx, 3
        je pyt_LBB148_6
        cmp ecx, 5
        je pyt_LBB148_10
        cmp ecx, 4
        jne pyt_LBB148_12
        mov r14, qword[rax + 8]
        xor r15d, r15d
        xor r12d, r12d
pyt_LBB148_4:
        movsxd rax, dword[r14 + 16]
        cmp r12, rax
        jge pyt_LBB148_12
        mov rax, qword[r14 + 8]
        movups xmm0, dqword[rax + r15]
        movups xmm1, dqword[rax + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        inc r12
        add r15, 32
        jmp pyt_LBB148_4
pyt_LBB148_10:
        mov r14, qword[rax + 8]
        movups xmm0, dqword[r14 + 8]
        movups xmm1, dqword[r14 + 24]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        movups xmm0, dqword[r14 + 40]
        movups xmm1, dqword[r14 + 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        add r14, 72
        jmp pyt_LBB148_11
pyt_LBB148_6:
        mov r14, qword[rax + 8]
        xor r15d, r15d
pyt_LBB148_7:
        cmp r15d, dword[r14 + 16]
        jge pyt_LBB148_9
        mov rdi, rbx
        mov rsi, r14
        call _tp_dict_next
        mov rcx, qword[r14 + 8]
        cdqe
        imul r12, rax, 72
        movups xmm0, dqword[rcx + r12 + 8]
        movups xmm1, dqword[rcx + r12 + 24]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        mov rax, qword[r14 + 8]
        movups xmm0, dqword[rax + r12 + 40]
        movups xmm1, dqword[rax + r12 + 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        inc r15d
        jmp pyt_LBB148_7
pyt_LBB148_9:
        add r14, 40
pyt_LBB148_11:
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
pyt_LBB148_12:
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tp_reset:
        push rbp
        mov rbp, rsp
        push 8
        pop rax
        xor ecx, ecx
pyt_LBB149_1:
        mov rdx, qword[rdi + 52016]
        movsxd rsi, dword[rdx + 16]
        cmp rcx, rsi
        jge pyt_LBB149_3
        mov rdx, qword[rdx + 8]
        mov rdx, qword[rdx + rax]
        and dword[rdx], 0
        inc rcx
        add rax, 32
        jmp pyt_LBB149_1
pyt_LBB149_3:
        mov rax, qword[rdi + 52000]
        mov qword[rdi + 52000], rdx
        mov qword[rdi + 52016], rax
        pop rbp
        ret
tp_gc_init:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _tp_list_new
        mov qword[rbx + 52000], rax
        call _tp_list_new
        mov qword[rbx + 52008], rax
        call _tp_list_new
        mov qword[rbx + 52016], rax
        and dword[rbx + 52024], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
tp_gc_deinit:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rsi, qword[rdi + 52000]
        call _tp_list_free
        mov rsi, qword[rbx + 52008]
        call _tp_list_free
        mov rsi, qword[rbx + 52016]
        add rsp, 8
        pop rbx
        pop rbp
        jmp _tp_list_free
tp_delete:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        lea rax, [rbp + 16]
        mov ecx, dword[rax]
        cmp ecx, 2
        je pyt_LBB152_11
        cmp ecx, 3
        je pyt_LBB152_6
        mov rbx, rdi
        cmp ecx, 6
        je pyt_LBB152_7
        cmp ecx, 5
        je pyt_LBB152_11
        cmp ecx, 4
        jne pyt_LBB152_12
        mov rsi, qword[rax + 8]
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        jmp _tp_list_free
pyt_LBB152_11:
        mov rdi, qword[rax + 8]
        jmp pyt_LBB152_10
pyt_LBB152_6:
        mov rsi, qword[rax + 8]
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        jmp _tp_dict_free
pyt_LBB152_7:
        mov r14, qword[rax + 8]
        mov rcx, qword[r14 + 8]
        test rcx, rcx
        je pyt_LBB152_9
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call rcx
pyt_LBB152_9:
        mov rdi, r14
pyt_LBB152_10:
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        jmp free
pyt_LBB152_12:
        lea r14, [pyt_L_str_38]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_collect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov rbx, rdi
        xor r14d, r14d
        xor r15d, r15d
pyt_LBB153_1:
        mov rax, qword[rbx + 52000]
        movsxd rcx, dword[rax + 16]
        cmp r15, rcx
        jge pyt_LBB153_5
        mov rax, qword[rax + 8]
        mov rcx, qword[rax + r14 + 8]
        cmp dword[rcx], 0
        jne pyt_LBB153_4
        add rax, r14
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_delete
pyt_LBB153_4:
        inc r15
        add r14, 32
        jmp pyt_LBB153_1
pyt_LBB153_5:
        and dword[rax + 16], 0
        mov rdi, rbx
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp tp_reset
_tp_gcinc:
        mov rdx, qword[rdi + 52008]
        mov ecx, dword[rdx + 16]
        test ecx, ecx
        je pyt_LBB154_2
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rdi
        dec ecx
        lea r14, [rbp - 48]
        mov rdi, r14
        mov rsi, rbx
        call _tp_list_pop
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_follow
        mov rsi, qword[rbx + 52016]
        mov edx, dword[rsi + 16]
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        call _tp_list_insertx
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
pyt_LBB154_2:
        ret
tp_full:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        mov rbx, rdi
pyt_LBB155_1:
        mov rax, qword[rbx + 52008]
        cmp dword[rax + 16], 0
        je pyt_LBB155_3
        mov rdi, rbx
        call _tp_gcinc
        jmp pyt_LBB155_1
pyt_LBB155_3:
        mov rdi, rbx
        call tp_collect
        movups xmm0, dqword[rbx + 51368]
        movups xmm1, dqword[rbx + 51384]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_follow
        add rsp, 40
        pop rbx
        pop rbp
        ret
tp_gcinc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 52024]
        inc eax
        mov dword[rdi + 52024], eax
        cmp eax, 4096
        jl pyt_LBB156_2
        mov rax, qword[rbx + 52008]
        cmp dword[rax + 16], 0
        jle pyt_LBB156_3
pyt_LBB156_2:
        mov rdi, rbx
        call _tp_gcinc
        mov rdi, rbx
        call _tp_gcinc
        cmp dword[rbx + 52024], 4096
        jl pyt_LBB156_4
pyt_LBB156_3:
        mov rax, qword[rbx + 52008]
        cmp dword[rax + 16], 0
        jle pyt_LBB156_5
pyt_LBB156_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
pyt_LBB156_5:
        and dword[rbx + 52024], 0
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp tp_full
        align 8
pyt_LCPI157_0:
        dq 0x3ff0000000000000
tp_has:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 96
        mov r14, rsi
        mov rbx, rdi
        lea rax, [rbp + 48]
        lea rcx, [rbp + 16]
        mov edx, dword[rcx]
        cmp edx, 3
        jne pyt_LBB157_3
        mov rsi, qword[rcx + 8]
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call _tp_dict_find
        movups xmm0, dqword[pyt_L__const_tp_number_val]
        movups dqword[rbx], xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rbx + 16], xmm0
        cmp eax, -1
        je pyt_LBB157_13
        mov rax, 4607182418800017408
        mov qword[rbx + 8], rax
        jmp pyt_LBB157_14
pyt_LBB157_3:
        cmp edx, 2
        jne pyt_LBB157_10
        cmp dword[rax], 2
        jne pyt_LBB157_10
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rcx]
        movups xmm1, dqword[rcx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        call _tp_str_index
        jmp pyt_LBB157_6
pyt_LBB157_10:
        cmp edx, 4
        jne pyt_LBB157_12
        mov rsi, qword[rcx + 8]
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call _tp_list_find
pyt_LBB157_6:
        cmp eax, -1
        jne pyt_LBB157_7
        xorps xmm0, xmm0
        jmp pyt_LBB157_9
pyt_LBB157_7:
        movsd xmm0, qword[pyt_LCPI157_0]
pyt_LBB157_9:
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rbx], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rbx + 16], xmm1
        movsd qword[rbx + 8], xmm0
        jmp pyt_LBB157_14
pyt_LBB157_13:
        and qword[rbx + 8], 0
pyt_LBB157_14:
        mov rax, rbx
        add rsp, 96
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB157_12:
        lea rbx, [pyt_L_str_46]
        mov rdi, rbx
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], rbx
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call _tp_raise
tp_del:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rdi
        cmp dword[rbp + 16], 3
        jne pyt_LBB158_2
        lea rax, [rbp + 48]
        lea rcx, [rbp + 16]
        mov rsi, qword[rcx + 8]
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_dict_del
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB158_2:
        lea r14, [pyt_L_str_48]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_iter:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 104
        mov rbx, rsi
        mov r14, rdi
        lea rcx, [rbp + 48]
        lea rax, [rbp + 16]
        mov edx, dword[rax]
        cmp edx, 4
        je pyt_LBB159_2
        cmp edx, 2
        jne pyt_LBB159_3
pyt_LBB159_2:
        movups xmm0, dqword[rcx]
        movups xmm1, dqword[rcx + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        mov rsi, rbx
        call tp_get
        jmp pyt_LBB159_6
pyt_LBB159_3:
        cmp edx, 3
        jne pyt_LBB159_7
        cmp dword[rcx], 1
        jne pyt_LBB159_7
        mov rsi, qword[rax + 8]
        mov r15, qword[rsi + 8]
        mov rdi, rbx
        call _tp_dict_next
        cdqe
        imul rax, rax, 72
        movups xmm0, dqword[r15 + rax + 8]
        movups xmm1, dqword[r15 + rax + 24]
        movups dqword[r14], xmm0
        movups dqword[r14 + 16], xmm1
pyt_LBB159_6:
        mov rax, r14
        add rsp, 104
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB159_7:
        lea r14, [pyt_L_str_49]
        mov rdi, r14
        call strlen
        mov qword[rbp - 56], 2
        and qword[rbp - 48], 0
        mov qword[rbp - 40], r14
        mov dword[rbp - 32], eax
        and dword[rbp - 28], 0
        movups xmm0, dqword[rbp - 56]
        movups xmm1, dqword[rbp - 40]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_iget:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 104
        mov r14, rsi
        mov rbx, rdi
        lea rcx, [rbp + 48]
        lea rax, [rbp + 16]
        mov edx, dword[rax]
        cmp edx, 4
        je pyt_LBB160_5
        cmp edx, 3
        jne pyt_LBB160_6
        mov r15, qword[rax + 8]
        movups xmm0, dqword[rcx]
        movups xmm1, dqword[rcx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        mov rsi, r15
        call _tp_dict_find
        cmp eax, -1
        je pyt_LBB160_3
        mov rcx, qword[r15 + 8]
        cdqe
        imul rax, rax, 72
        movups xmm0, dqword[rcx + rax + 40]
        movups xmm1, dqword[rcx + rax + 56]
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        movups xmm0, dqword[rcx + rax + 40]
        movups xmm1, dqword[rcx + rax + 56]
        jmp pyt_LBB160_7
pyt_LBB160_5:
        mov rdx, qword[rax + 8]
        cmp dword[rdx + 16], 0
        je pyt_LBB160_3
pyt_LBB160_6:
        movups xmm0, dqword[rcx]
        movups xmm1, dqword[rcx + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        mov rdi, r15
        mov rsi, rbx
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
pyt_LBB160_7:
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        push 1
        pop rax
        jmp pyt_LBB160_8
pyt_LBB160_3:
        xor eax, eax
pyt_LBB160_8:
        add rsp, 104
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_mul:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov r15, rsi
        mov rbx, rdi
        lea rax, [rbp + 48]
        lea r12, [rbp + 16]
        mov edx, dword[r12]
        mov edi, edx
        xor edi, 1
        mov ecx, dword[rax]
        mov esi, ecx
        xor esi, 1
        or edi, esi
        jne pyt_LBB161_2
        movsd xmm0, qword[r12 + 8]
        mulsd xmm0, qword[rax + 8]
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rbx], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rbx + 16], xmm1
        movsd qword[rbx + 8], xmm0
        jmp pyt_LBB161_15
pyt_LBB161_2:
        mov edi, edx
        xor edi, 2
        or edi, esi
        je pyt_LBB161_6
        cmp edx, 1
        jne pyt_LBB161_17
        cmp ecx, 2
        jne pyt_LBB161_17
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movaps dqword[rbp - 64], xmm1
        movaps dqword[rbp - 80], xmm0
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[r12 + 16], xmm1
        movups dqword[r12], xmm0
        movaps xmm0, dqword[rbp - 80]
        movaps xmm1, dqword[rbp - 64]
        movups dqword[rax + 16], xmm1
        movups dqword[rax], xmm0
pyt_LBB161_6:
        cvttsd2si r14d, qword[rax + 8]
        test r14d, r14d
        jle pyt_LBB161_7
        mov qword[rbp - 88], r15
        mov qword[rbp - 96], rbx
        movsxd r15, dword[r12 + 24]
        test r15d, r15d
        je pyt_LBB161_10
        mov eax, 2147483647
        xor edx, edx
        idiv r15d
        cmp eax, r14d
        jl pyt_LBB161_16
pyt_LBB161_10:
        mov edx, r15d
        imul edx, r14d
        lea r13, [rbp - 128]
        mov rdi, r13
        call tp_string_t
        mov r13, qword[r13 + 8]
        add r13, 8
        mov r12, qword[r12 + 16]
        mov r14d, r14d
        xor ebx, ebx
pyt_LBB161_11:
        sub r14, 1
        jb pyt_LBB161_13
        movsxd rbx, ebx
        lea rdi, [rbx + r13]
        mov rsi, r12
        mov rdx, r15
        call memcpy
        add ebx, r15d
        jmp pyt_LBB161_11
pyt_LBB161_13:
        mov rbx, qword[rbp - 88]
        mov rdi, rbx
        call tp_gcinc
        movups xmm0, dqword[rbp - 128]
        movups xmm1, dqword[rbp - 112]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        movupd xmm0, dqword[rbp - 128]
        movups xmm1, dqword[rbp - 112]
        mov rbx, qword[rbp - 96]
        jmp pyt_LBB161_14
pyt_LBB161_7:
        push 12
        pop rdi
        call calloc
        and dword[rax + 4], 0
        mov qword[rbp - 80], 2
        mov qword[rbp - 72], rax
        add rax, 8
        mov qword[rbp - 64], rax
        and qword[rbp - 56], 0
        mov rdi, r15
        call tp_gcinc
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r15
        call tp_grey
        movupd xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
pyt_LBB161_14:
        movups dqword[rbx + 16], xmm1
        movupd dqword[rbx], xmm0
pyt_LBB161_15:
        mov rax, rbx
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB161_17:
        lea rbx, [pyt_L_str_67]
        mov rdi, rbx
        call strlen
        mov qword[rbp - 80], 2
        and qword[rbp - 72], 0
        mov qword[rbp - 64], rbx
        mov dword[rbp - 56], eax
        and dword[rbp - 52], 0
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r15
        call _tp_raise
pyt_LBB161_16:
        call memory_error
memory_error:
        push rbp
        mov rbp, rsp
        lea rdi, [pyt_L_str_195]
        xor eax, eax
        call printf
        push 1
        pop rdi
        call kexit
tp_bitwise_and:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        cmp dword[rbp + 16], 1
        jne pyt_LBB163_3
        cmp dword[rbp + 48], 1
        jne pyt_LBB163_3
        lea rax, [rbp + 48]
        lea rcx, [rbp + 16]
        cvttsd2si rcx, qword[rcx + 8]
        cvttsd2si rax, qword[rax + 8]
        and rax, rcx
        cvtsi2sd xmm0, rax
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rdi], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rdi + 16], xmm1
        movsd qword[rdi + 8], xmm0
        mov rax, rdi
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB163_3:
        lea r14, [pyt_L_str_70]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_bitwise_or:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        cmp dword[rbp + 16], 1
        jne pyt_LBB164_3
        cmp dword[rbp + 48], 1
        jne pyt_LBB164_3
        lea rax, [rbp + 48]
        lea rcx, [rbp + 16]
        cvttsd2si rcx, qword[rcx + 8]
        cvttsd2si rax, qword[rax + 8]
        or rax, rcx
        cvtsi2sd xmm0, rax
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rdi], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rdi + 16], xmm1
        movsd qword[rdi + 8], xmm0
        mov rax, rdi
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB164_3:
        lea r14, [pyt_L_str_71]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_bitwise_xor:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        cmp dword[rbp + 16], 1
        jne pyt_LBB165_3
        cmp dword[rbp + 48], 1
        jne pyt_LBB165_3
        lea rax, [rbp + 48]
        lea rcx, [rbp + 16]
        cvttsd2si rcx, qword[rcx + 8]
        cvttsd2si rax, qword[rax + 8]
        xor rax, rcx
        cvtsi2sd xmm0, rax
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rdi], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rdi + 16], xmm1
        movsd qword[rdi + 8], xmm0
        mov rax, rdi
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB165_3:
        lea r14, [pyt_L_str_72]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_mod:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        cmp dword[rbp + 16], 1
        jne pyt_LBB166_8
        cmp dword[rbp + 48], 1
        jne pyt_LBB166_8
        lea rax, [rbp + 48]
        cvttsd2si rcx, qword[rax + 8]
        xorpd xmm0, xmm0
        cmp rcx, -1
        je pyt_LBB166_7
        test rcx, rcx
        je pyt_LBB166_4
        lea rax, [rbp + 16]
        cvttsd2si rax, qword[rax + 8]
        cqo
        idiv rcx
        cvtsi2sd xmm0, rdx
pyt_LBB166_7:
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rdi], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rdi + 16], xmm1
        movsd qword[rdi + 8], xmm0
        mov rax, rdi
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB166_8:
        lea r14, [pyt_L_str_73]
        jmp pyt_LBB166_5
pyt_LBB166_4:
        lea r14, [pyt_L_str_196]
pyt_LBB166_5:
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_lsh:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        cmp dword[rbp + 16], 1
        jne pyt_LBB167_3
        cmp dword[rbp + 48], 1
        jne pyt_LBB167_3
        lea rax, [rbp + 16]
        cvttsd2si rax, qword[rax + 8]
        lea rcx, [rbp + 48]
        cvttsd2si rcx, qword[rcx + 8]
        shl rax, cl
        cvtsi2sd xmm0, rax
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rdi], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rdi + 16], xmm1
        movsd qword[rdi + 8], xmm0
        mov rax, rdi
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB167_3:
        lea r14, [pyt_L_str_74]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_rsh:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        cmp dword[rbp + 16], 1
        jne pyt_LBB168_3
        cmp dword[rbp + 48], 1
        jne pyt_LBB168_3
        lea rax, [rbp + 16]
        cvttsd2si rax, qword[rax + 8]
        lea rcx, [rbp + 48]
        cvttsd2si rcx, qword[rcx + 8]
        sar rax, cl
        cvtsi2sd xmm0, rax
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rdi], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rdi + 16], xmm1
        movsd qword[rdi + 8], xmm0
        mov rax, rdi
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB168_3:
        lea r14, [pyt_L_str_75]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_sub:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        cmp dword[rbp + 16], 1
        jne pyt_LBB169_3
        cmp dword[rbp + 48], 1
        jne pyt_LBB169_3
        lea rax, [rbp + 48]
        lea rcx, [rbp + 16]
        movsd xmm0, qword[rcx + 8]
        subsd xmm0, qword[rax + 8]
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rdi], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rdi + 16], xmm1
        movsd qword[rdi + 8], xmm0
        mov rax, rdi
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB169_3:
        lea r14, [pyt_L_str_76]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_div:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        cmp dword[rbp + 16], 1
        jne pyt_LBB170_6
        cmp dword[rbp + 48], 1
        jne pyt_LBB170_6
        lea rax, [rbp + 48]
        movsd xmm0, qword[rax + 8]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne pyt_LBB170_5
        jnp pyt_LBB170_3
pyt_LBB170_5:
        lea rax, [rbp + 16]
        movsd xmm1, qword[rax + 8]
        divsd xmm1, xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val]
        movups dqword[rdi], xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rdi + 16], xmm0
        movsd qword[rdi + 8], xmm1
        mov rax, rdi
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB170_6:
        lea r14, [pyt_L_str_77]
        jmp pyt_LBB170_4
pyt_LBB170_3:
        lea r14, [pyt_L_str_196]
pyt_LBB170_4:
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_pow:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        cmp dword[rbp + 16], 1
        jne pyt_LBB171_3
        cmp dword[rbp + 48], 1
        jne pyt_LBB171_3
        mov r14, rdi
        lea rax, [rbp + 48]
        lea rcx, [rbp + 16]
        movsd xmm0, qword[rcx + 8]
        movsd xmm1, qword[rax + 8]
        call pow
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movsd qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB171_3:
        lea r14, [pyt_L_str_78]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 8
pyt_LCPI172_0:
        dq 0x3ff0000000000000
pyt_LCPI172_1:
        dq 0x7ff0000000000000
pyt_LCPI172_2:
        dq 0x43e0000000000000
pyt_LCPI172_3:
        dq 0x7ff8000000000000
pyt_LCPI172_4:
        dq 0xc3e0000000000000
        align 16
pyt_LCPI172_5:
        dq 0x8000000000000000
        dq 0x8000000000000000
pow:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        movapd xmm2, xmm0
        xorpd xmm0, xmm0
        ucomisd xmm1, xmm0
        jne pyt_LBB172_2
        jnp pyt_LBB172_1
pyt_LBB172_2:
        ucomisd xmm2, xmm0
        jne pyt_LBB172_4
        jnp pyt_LBB172_3
pyt_LBB172_4:
        ucomisd xmm2, xmm0
        jbe pyt_LBB172_5
        movapd xmm0, xmm2
        add rsp, 8
        pop rbx
        pop rbp
        jmp positive_power
pyt_LBB172_1:
        movsd xmm0, qword[pyt_LCPI172_0]
        jmp pyt_LBB172_10
pyt_LBB172_3:
        cmpltsd xmm1, xmm0
        movsd xmm0, qword[pyt_LCPI172_1]
        andpd xmm0, xmm1
        jmp pyt_LBB172_10
pyt_LBB172_5:
        ucomisd xmm1, qword[pyt_LCPI172_2]
        movsd xmm0, qword[pyt_LCPI172_3]
        jae pyt_LBB172_10
        movsd xmm3, qword[pyt_LCPI172_4]
        ucomisd xmm3, xmm1
        ja pyt_LBB172_10
        cvttsd2si rbx, xmm1
        cvtsi2sd xmm3, rbx
        ucomisd xmm1, xmm3
        jne pyt_LBB172_10
        jp pyt_LBB172_10
        xorpd xmm2, dqword[pyt_LCPI172_5]
        movapd xmm0, xmm2
        call positive_power
        test bl, 1
        je pyt_LBB172_10
        xorpd xmm0, dqword[pyt_LCPI172_5]
pyt_LBB172_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
tp_bitwise_not:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        cmp dword[rbp + 16], 1
        jne pyt_LBB173_2
        lea rax, [rbp + 16]
        cvttsd2si rax, qword[rax + 8]
        not rax
        cvtsi2sd xmm0, rax
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[rdi], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[rdi + 16], xmm1
        movsd qword[rdi + 8], xmm0
        mov rax, rdi
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB173_2:
        mov rbx, rsi
        lea r14, [pyt_L_str_79]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
_tp_init:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov edi, 52080
        call calloc
        mov r14, rax
        mov rbx, rax
        and qword[rax + 52048], 0
        call clock
        mov qword[r14 + 52032], rax
        and qword[r14 + 52040], 0
        and qword[r14 + 52056], 0
        and dword[r14 + 52072], 0
        mov qword[r14 + 52064], 52080
        and dword[r14 + 51992], 0
        and dword[r14 + 51440], 0
        movups xmm0, dqword[tp_None]
        movups dqword[r14 + 51448], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[r14 + 51464], xmm0
        lea rax, [r14 + 51368]
        mov qword[rbp - 80], rax
        call _tp_list_new
        mov qword[r14 + 51368], 4
        mov qword[r14 + 51376], rax
        xorps xmm0, xmm0
        movups dqword[r14 + 51384], xmm0
        xor eax, eax
pyt_LBB174_1:
        cmp rax, 256
        je pyt_LBB174_3
        mov byte[rbx + 2*rax + 51480], al
        inc rax
        jmp pyt_LBB174_1
pyt_LBB174_3:
        mov rdi, rbx
        call tp_gc_init
        lea r13, [r14 + 51328]
        lea r15, [rbp - 152]
        mov rdi, r15
        mov rsi, rbx
        call tp_list
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rbx + 51344], xmm1
        movups dqword[rbx + 51328], xmm0
        mov r15d, 16384
pyt_LBB174_4:
        sub r15d, 1
        jb pyt_LBB174_6
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 80], xmm0
        movups xmm1, dqword[tp_None]
        movups dqword[rsp + 64], xmm1
        movups dqword[rsp + 48], xmm0
        movups dqword[rsp + 32], xmm1
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        jmp pyt_LBB174_4
pyt_LBB174_6:
        lea r15, [rbp - 152]
        mov rdi, r15
        mov rsi, rbx
        call tp_dict
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        lea rax, [r14 + 32]
        mov qword[rbp - 88], rax
        lea r12, [rbp - 152]
        mov rdi, r12
        mov rsi, rbx
        call tp_dict
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rbx + 48], xmm1
        movups dqword[rbx + 32], xmm0
        add r14, 51264
        mov rdi, r12
        mov rsi, rbx
        call tp_list
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rbx + 51280], xmm1
        movups dqword[rbx + 51264], xmm0
        mov r12d, 256
pyt_LBB174_7:
        sub r12d, 1
        jb pyt_LBB174_9
        mov rdi, r15
        mov rsi, rbx
        call tp_list
        movups xmm0, dqword[rbp - 152]
        movups xmm1, dqword[rbp - 136]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        jmp pyt_LBB174_7
pyt_LBB174_9:
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        mov r15, qword[rbp - 80]
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        mov r12, qword[rbp - 88]
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_80]
        mov rdi, r15
        call strlen
        push 2
        pop rcx
        lea r14, [rbp - 152]
        mov qword[r14], rcx
        and qword[r14 + 8], 0
        mov qword[r14 + 16], r15
        mov dword[r14 + 24], eax
        and dword[r14 + 28], 0
        mov r13, r12
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_81]
        mov rdi, r15
        call strlen
        mov r12, rax
        push 2
        pop rax
        mov qword[r14], rax
        and qword[r14 + 8], 0
        mov qword[r14 + 16], r15
        mov dword[r14 + 24], r12d
        and dword[r14 + 28], 0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        push 2
        pop rax
        mov qword[r14], rax
        and qword[r14 + 8], 0
        mov qword[r14 + 16], r15
        mov dword[r14 + 24], r12d
        and dword[r14 + 28], 0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm2, dqword[r14]
        movups xmm3, dqword[r14 + 16]
        movups dqword[rsp + 48], xmm3
        movups dqword[rsp + 32], xmm2
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        mov rdi, r14
        mov rsi, rbx
        call tp_dict
        lea r15, [pyt_L_str_82]
        mov rdi, r15
        call strlen
        push 2
        pop r12
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea r15, [pyt_L_str_83]
        mov rdi, r15
        call strlen
        mov qword[rbp - 120], r12
        and qword[rbp - 112], 0
        mov qword[rbp - 104], r15
        mov dword[rbp - 96], eax
        and dword[rbp - 92], 0
        movups xmm0, dqword[rbp - 120]
        movups xmm1, dqword[rbp - 104]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_84]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        mov rax, qword[rbx + 51336]
        mov rax, qword[rax + 8]
        mov qword[rbx + 51360], rax
        mov rdi, rbx
        call tp_full
        mov rax, rbx
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clock:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
tp_deinit:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rdi
        lea r14, [rbp - 48]
pyt_LBB176_1:
        mov rdx, qword[rbx + 51376]
        cmp dword[rdx + 16], 0
        je pyt_LBB176_3
        mov rdi, r14
        mov rsi, rbx
        xor ecx, ecx
        call _tp_list_pop
        jmp pyt_LBB176_1
pyt_LBB176_3:
        mov rdi, rbx
        call tp_full
        mov rdi, rbx
        call tp_full
        movups xmm0, dqword[rbx + 51368]
        movups xmm1, dqword[rbx + 51384]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_delete
        mov rdi, rbx
        call tp_gc_deinit
        add qword[rbx + 52064], -52080
        mov rdi, rbx
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        jmp free
tp_frame:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov qword[rbp - 56], rsi
        mov rbx, rdi
        lea rdx, [rbp + 48]
        lea rcx, [rbp + 16]
        mov r14, qword[rdx + 16]
        mov r15, qword[rdx + 24]
        movsxd rax, dword[rdi + 51992]
        test rax, rax
        jle pyt_LBB177_1
        imul rax, rax, 200
        movsxd r12, dword[rbx + rax + 260]
        shl r12, 5
        add r12, qword[rbx + rax + 112]
        jmp pyt_LBB177_3
pyt_LBB177_1:
        mov r12, qword[rbx + 51360]
pyt_LBB177_3:
        movups xmm0, dqword[rcx]
        movups xmm1, dqword[rcx + 16]
        movups dqword[r12 + 16], xmm1
        movups dqword[r12], xmm0
        movups xmm0, dqword[rdx]
        movups dqword[r12 + 32], xmm0
        mov qword[r12 + 48], r14
        mov qword[r12 + 56], r15
        lea rdi, [pyt_L_str_15]
        call strlen
        mov qword[rbp - 48], rax
        lea r13, [pyt_L_str_86]
        mov rdi, r13
        call strlen
        lea rcx, [r12 + 8320]
        mov edx, 524288
        add rdx, qword[rbx + 51360]
        cmp rcx, rdx
        jae pyt_LBB177_6
        movsxd rcx, dword[rbx + 51992]
        cmp rcx, 255
        jge pyt_LBB177_6
        lea edx, [rcx + 1]
        mov dword[rbx + 51992], edx
        lea rdx, [rbp + 48]
        movups xmm0, dqword[rdx]
        imul rcx, rcx, 200
        movups dqword[rcx + rbx + 264], xmm0
        mov qword[rcx + rbx + 280], r14
        mov qword[rcx + rbx + 288], r15
        mov qword[rcx + rbx + 296], r14
        and qword[rcx + rbx + 304], 0
        add r12, 64
        mov qword[rcx + rbx + 312], r12
        mov rdx, qword[rbp - 56]
        mov qword[rcx + rbx + 320], rdx
        mov qword[rcx + rbx + 328], 2
        and qword[rcx + rbx + 336], 0
        mov qword[rcx + rbx + 344], r13
        mov dword[rcx + rbx + 352], eax
        mov rdx, 8589934592
        mov qword[rcx + rbx + 356], rdx
        and dword[rcx + rbx + 364], 0
        and qword[rcx + rbx + 368], 0
        mov qword[rcx + rbx + 376], r13
        mov dword[rcx + rbx + 384], eax
        mov qword[rcx + rbx + 388], rdx
        and dword[rcx + rbx + 396], 0
        and qword[rcx + rbx + 400], 0
        lea rax, [pyt_L_str_15]
        mov qword[rcx + rbx + 408], rax
        mov rax, qword[rbp - 48]
        mov dword[rcx + rbx + 416], eax
        and dword[rcx + rbx + 420], 0
        lea rax, [rbp + 16]
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rcx + rbx + 440], xmm1
        movups dqword[rcx + rbx + 424], xmm0
        and qword[rcx + rbx + 456], 0
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB177_6:
        lea r14, [pyt_L_str_87]
        mov rdi, r14
        call strlen
        mov qword[rbp - 88], 2
        and qword[rbp - 80], 0
        mov qword[rbp - 72], r14
        mov dword[rbp - 64], eax
        and dword[rbp - 60], 0
        movups xmm0, dqword[rbp - 88]
        movups xmm1, dqword[rbp - 72]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tp_print_stack:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        lea rdi, [pyt_L_str_18]
        xor eax, eax
        call printf
        lea r15, [rbx + 64]
        lea r14, [pyt_L_str_92]
        xor r12d, r12d
pyt_LBB178_1:
        cmp r12d, dword[rbx + 51992]
        jg pyt_LBB178_5
        movsxd rax, r12d
        imul r13, rax, 200
        cmp dword[r15 + r13 + 192], 0
        je pyt_LBB178_4
        add r13, r15
        lea rdi, [pyt_L_str_89]
        xor eax, eax
        call printf
        movups xmm0, dqword[r13 + 64]
        movups xmm1, dqword[r13 + 80]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_echo
        lea rdi, [pyt_L_str_90]
        xor eax, eax
        call printf
        mov esi, dword[r13 + 192]
        lea rdi, [pyt_L_str_91]
        xor eax, eax
        call printf
        movups xmm0, dqword[r13 + 96]
        movups xmm1, dqword[r13 + 112]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_echo
        mov rdi, r14
        xor eax, eax
        call printf
        movups xmm0, dqword[r13 + 128]
        movups xmm1, dqword[r13 + 144]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_echo
        lea rdi, [pyt_L_str_18]
        xor eax, eax
        call printf
pyt_LBB178_4:
        inc r12d
        jmp pyt_LBB178_1
pyt_LBB178_5:
        lea rdi, [pyt_L_str_88]
        xor eax, eax
        call printf
        movups xmm0, dqword[rbx + 51448]
        movups xmm1, dqword[rbx + 51464]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_echo
        lea rdi, [pyt_L_str_18]
        xor eax, eax
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp printf
tp_handle:
        mov eax, dword[rdi + 51992]
pyt_LBB179_1:
        test eax, eax
        js pyt_LBB179_5
        mov ecx, eax
        imul rcx, rcx, 200
        mov rdx, qword[rdi + rcx + 104]
        test rdx, rdx
        jne pyt_LBB179_4
        dec eax
        jmp pyt_LBB179_1
pyt_LBB179_4:
        mov dword[rdi + 51992], eax
        mov qword[rdi + rcx + 96], rdx
        and qword[rdi + rcx + 104], 0
        ret
pyt_LBB179_5:
        push rbp
        mov rbp, rsp
        call tp_print_stack
        push 1
        pop rdi
        call kexit
tp_run:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, esi
        mov r14, rdi
        lea r15, [rdi + 51400]
        lea r12, [rbp - 80]
        push 40
        pop r13
        mov rdi, r12
        mov rsi, r15
        mov rdx, r13
        call memcpy
        mov rdi, r14
        mov esi, ebx
        call _tp_run
        mov rdi, r15
        mov rsi, r12
        mov rdx, r13
        call memcpy
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_return:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rbx, rdi
        lea r14, [rdi + 64]
        movsxd rax, dword[rdi + 51992]
        imul rcx, rax, 200
        mov rcx, qword[rdi + rcx + 120]
        test rcx, rcx
        je pyt_LBB181_2
        lea rax, [rbp + 16]
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rcx + 16], xmm1
        movups dqword[rcx], xmm0
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
        movsxd rax, dword[rbx + 51992]
pyt_LBB181_2:
        imul rax, rax, 200
        mov rdi, qword[r14 + rax + 48]
        add rdi, -64
        mov eax, dword[r14 + rax + 196]
        add eax, 2
        movsxd rdx, eax
        shl rdx, 5
        xor esi, esi
        call memset
        dec dword[rbx + 51992]
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
        align 8
pyt_LCPI182_0:
        dq 0x3ff0000000000000
tp_step:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        movsxd rax, dword[rdi + 51992]
        imul rax, rax, 200
        mov qword[rbp - 48], rdi
        add rax, rdi
        add rax, 64
        mov rbx, qword[rax + 32]
        mov qword[rbp - 88], rax
        mov r14, qword[rax + 48]
pyt_LBB182_1:
        movzx eax, byte[rbx]
        movzx r13d, byte[rbx + 1]
        movzx r15d, byte[rbx + 2]
        movzx r12d, byte[rbx + 3]
        cmp eax, 1
        je pyt_LBB182_96
        cmp eax, 2
        lea r10, [rbp - 80]
        je pyt_LBB182_97
        cmp eax, 3
        je pyt_LBB182_70
        cmp eax, 4
        je pyt_LBB182_89
        cmp eax, 5
        je pyt_LBB182_93
        cmp eax, 6
        je pyt_LBB182_77
        cmp eax, 7
        je pyt_LBB182_95
        cmp eax, 8
        je pyt_LBB182_74
        cmp eax, 9
        je pyt_LBB182_50
        cmp eax, 10
        je pyt_LBB182_48
        cmp eax, 11
        je pyt_LBB182_94
        cmp eax, 12
        je pyt_LBB182_47
        cmp eax, 13
        je pyt_LBB182_54
        cmp eax, 14
        je pyt_LBB182_52
        cmp eax, 15
        je pyt_LBB182_68
        cmp eax, 16
        je pyt_LBB182_81
        cmp eax, 17
        je pyt_LBB182_101
        cmp eax, 18
        je pyt_LBB182_51
        cmp eax, 21
        je pyt_LBB182_88
        cmp eax, 22
        je pyt_LBB182_49
        cmp eax, 23
        je pyt_LBB182_84
        cmp eax, 24
        je pyt_LBB182_78
        cmp eax, 25
        je pyt_LBB182_90
        cmp eax, 26
        je pyt_LBB182_82
        cmp eax, 27
        je pyt_LBB182_87
        cmp eax, 28
        je pyt_LBB182_58
        cmp eax, 29
        je pyt_LBB182_72
        cmp eax, 30
        je pyt_LBB182_76
        cmp eax, 31
        je pyt_LBB182_86
        cmp eax, 32
        je pyt_LBB182_83
        cmp eax, 33
        je pyt_LBB182_59
        cmp eax, 34
        je pyt_LBB182_57
        cmp eax, 35
        je pyt_LBB182_65
        cmp eax, 36
        je pyt_LBB182_85
        cmp eax, 38
        je pyt_LBB182_73
        cmp eax, 39
        je pyt_LBB182_79
        cmp eax, 40
        je pyt_LBB182_64
        cmp eax, 41
        je pyt_LBB182_61
        cmp eax, 42
        je pyt_LBB182_62
        cmp eax, 43
        je pyt_LBB182_80
        cmp eax, 44
        je pyt_LBB182_60
        cmp eax, 45
        je pyt_LBB182_75
        cmp eax, 46
        je pyt_LBB182_69
        cmp eax, 47
        je pyt_LBB182_71
        cmp eax, 48
        jne pyt_LBB182_102
        shl r13d, 5
        shl r15d, 5
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_bitwise_not
        jmp pyt_LBB182_98
pyt_LBB182_47:
        lea rdx, [rbx + 4]
        mov r10, qword[rbp - 88]
        mov rax, qword[r10 + 16]
        sub edx, eax
        shl r13d, 5
        shl r15d, 8
        lea ecx, [r12 + r15]
        lea esi, [rcx + rdx]
        mov edi, dword[r10 + 24]
        mov r8d, edx
        sar r8d, 31
        and r8d, edi
        add r8d, edx
        test r8d, r8d
        mov edx, 0
        cmovle r8d, edx
        mov edx, dword[r10 + 28]
        cmp r8d, edi
        cmovge r8d, edi
        mov r9d, esi
        sar r9d, 31
        and r9d, edi
        add r9d, esi
        cmp edi, r9d
        cmovl r9d, edi
        cmp r8d, r9d
        cmovg r9d, r8d
        movsxd rsi, r8d
        add rax, rsi
        sub r9d, esi
        movupd xmm0, dqword[r10]
        movupd dqword[r14 + r13], xmm0
        mov qword[r14 + r13 + 16], rax
        mov dword[r14 + r13 + 24], r9d
        mov dword[r14 + r13 + 28], edx
        and ecx, -4
        add rbx, rcx
        add rbx, 4
        jmp pyt_LBB182_101
pyt_LBB182_48:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movupd xmm0, dqword[r14 + r13]
        movups xmm1, dqword[r14 + r13 + 16]
        movups dqword[rsp + 16], xmm1
        movupd dqword[rsp], xmm0
        jmp pyt_LBB182_53
pyt_LBB182_49:
        lea r15, [pyt_L_str_96]
        mov rdi, r15
        mov r12, r10
        call strlen
        mov qword[rbp - 80], 2
        and qword[rbp - 72], 0
        mov qword[rbp - 64], r15
        mov dword[rbp - 56], eax
        and dword[rbp - 52], 0
        cvtsi2sd xmm0, r13d
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movaps dqword[rbp - 128], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movaps dqword[rbp - 112], xmm1
        movsd qword[rbp - 120], xmm0
        shl r13d, 5
        movups xmm0, dqword[r14 + r13]
        movups xmm1, dqword[r14 + r13 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movaps xmm0, dqword[rbp - 128]
        movaps xmm1, dqword[rbp - 112]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movupd xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[rsp + 16], xmm1
        movupd dqword[rsp], xmm0
        lea rdi, [rbp - 168]
        mov r15, qword[rbp - 48]
        mov rsi, r15
        push 3
        pop rdx
        xor eax, eax
        call tp_params_v
        mov rdi, r12
        mov rsi, r15
        call tp_print
        jmp pyt_LBB182_101
pyt_LBB182_50:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov r15, qword[rbp - 48]
        mov rsi, r15
        call tp_get
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[r14 + r13 + 16], xmm1
        movups dqword[r14 + r13], xmm0
        movupd xmm0, dqword[r14 + r13]
        movups xmm1, dqword[r14 + r13 + 16]
        movups dqword[rsp + 16], xmm1
        movupd dqword[rsp], xmm0
        mov rdi, r15
        jmp pyt_LBB182_56
pyt_LBB182_51:
        shl r15d, 8
        lea eax, [r12 + r15]
        movsx rax, ax
        lea rbx, [rbx + 4*rax]
        jmp pyt_LBB182_1
pyt_LBB182_52:
        shl r13d, 5
        shl r15d, 5
        mov rax, qword[rbp - 88]
        movups xmm0, dqword[rax + 160]
        movups xmm1, dqword[rax + 176]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movupd xmm0, dqword[r14 + r13]
        movups xmm1, dqword[r14 + r13 + 16]
        movups dqword[rsp + 48], xmm1
        movupd dqword[rsp + 32], xmm0
pyt_LBB182_53:
        mov rdi, qword[rbp - 48]
        call tp_set
        jmp pyt_LBB182_101
pyt_LBB182_54:
        shl r13d, 5
        add r13, r14
        shl r15d, 5
        mov rax, qword[rbp - 88]
        movups xmm0, dqword[rax + 160]
        movups xmm1, dqword[rax + 176]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        movupd xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 48], xmm1
        movupd dqword[rsp + 32], xmm0
        mov r12, qword[rbp - 48]
        mov rdi, r12
        mov rsi, r13
        call tp_iget
        test eax, eax
        jne pyt_LBB182_101
        add r15, r14
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 80]
        mov rsi, r12
        call tp_get
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[r13 + 16], xmm1
        movups dqword[r13], xmm0
        movupd xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[rsp + 16], xmm1
        movupd dqword[rsp], xmm0
        mov rdi, r12
pyt_LBB182_56:
        call tp_grey
        jmp pyt_LBB182_101
pyt_LBB182_57:
        shl r13d, 5
        movupd xmm0, dqword[r14 + r13]
        movups xmm1, dqword[r14 + r13 + 16]
        mov rax, qword[rbp - 88]
        movups dqword[rax + 112], xmm1
        movupd dqword[rax + 96], xmm0
        jmp pyt_LBB182_101
pyt_LBB182_58:
        shl r13d, 5
        movups xmm0, dqword[tp_None+16]
        movups dqword[r14 + r13 + 16], xmm0
        movupd xmm0, dqword[tp_None]
        jmp pyt_LBB182_100
pyt_LBB182_59:
        shl r13d, 5
        movupd xmm0, dqword[r14 + r13]
        movups xmm1, dqword[r14 + r13 + 16]
        mov rax, qword[rbp - 88]
        movups dqword[rax + 80], xmm1
        movupd dqword[rax + 64], xmm0
        jmp pyt_LBB182_101
pyt_LBB182_60:
        mov rax, qword[rbp - 88]
        mov dword[rax + 196], r13d
        jmp pyt_LBB182_101
pyt_LBB182_61:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_rsh
        jmp pyt_LBB182_98
pyt_LBB182_62:
        shl r12d, 5
        movsd xmm0, qword[r14 + r12 + 8]
        movsd qword[rbp - 136], xmm0
        shl r15d, 5
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_len
        movsd xmm0, qword[rbp - 72]
        ucomisd xmm0, qword[rbp - 136]
        jbe pyt_LBB182_101
        add r12, r14
        add r15, r14
        shl r13d, 5
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 80]
        mov r15, qword[rbp - 48]
        mov rsi, r15
        call tp_iter
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[r14 + r13 + 16], xmm1
        movups dqword[r14 + r13], xmm0
        movups xmm0, dqword[r14 + r13]
        movups xmm1, dqword[r14 + r13 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r15
        call tp_grey
        movsd xmm0, qword[r12 + 8]
        addsd xmm0, qword[pyt_LCPI182_0]
        movsd qword[r12 + 8], xmm0
        add rbx, 4
        jmp pyt_LBB182_101
pyt_LBB182_64:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_lsh
        jmp pyt_LBB182_98
pyt_LBB182_65:
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        call tp_cmp
        movsd xmm0, qword[pyt_LCPI182_0]
        test eax, eax
        jne pyt_LBB182_67
pyt_LBB182_66:
        xorpd xmm0, xmm0
pyt_LBB182_67:
        shl r13d, 5
        jmp pyt_LBB182_92
pyt_LBB182_68:
        shl r13d, 5
        shl r15d, 5
        movupd xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        jmp pyt_LBB182_99
pyt_LBB182_69:
        shl r13d, 5
        movupd xmm0, dqword[r14 + r13]
        movups xmm1, dqword[r14 + r13 + 16]
        movups dqword[rsp + 16], xmm1
        movupd dqword[rsp], xmm0
        call tp_bool
        xor ecx, ecx
        test eax, eax
        sete cl
        lea rbx, [rbx + 4*rcx]
        jmp pyt_LBB182_101
pyt_LBB182_70:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_mul
        jmp pyt_LBB182_98
pyt_LBB182_71:
        shl r13d, 5
        shl r15d, 5
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        call tp_bool
        xor eax, 1
        jmp pyt_LBB182_91
pyt_LBB182_72:
        shl r13d, 5
        shl r15d, 5
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_len
        jmp pyt_LBB182_98
pyt_LBB182_73:
        shl r15d, 8
        lea eax, [r12 + r15]
        test ax, ax
        movsx rax, ax
        lea rax, [rbx + 4*rax]
        mov ecx, 0
        cmovne rcx, rax
        mov rax, qword[rbp - 88]
        mov qword[rax + 40], rcx
        jmp pyt_LBB182_101
pyt_LBB182_74:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        call tp_cmp
        jmp pyt_LBB182_91
pyt_LBB182_75:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_bitwise_xor
        jmp pyt_LBB182_98
pyt_LBB182_76:
        mov r9, qword[rbp - 88]
        mov rax, qword[r9 + 16]
        mov ecx, ebx
        sub ecx, eax
        mov edx, ecx
        add edx, 4
        lea esi, [rcx + 4*r13]
        add esi, 4
        lea edi, [rcx + 4*r13]
        add edi, 3
        mov r8d, dword[r9 + 24]
        sar edx, 31
        and edx, r8d
        add ecx, edx
        add ecx, 4
        test ecx, ecx
        mov edx, 0
        cmovle ecx, edx
        cmp ecx, r8d
        cmovge ecx, r8d
        sar edi, 31
        and edi, r8d
        lea edx, [rdi + rsi]
        dec edx
        cmp r8d, edx
        cmovl edx, r8d
        mov esi, dword[r9 + 28]
        cmp ecx, edx
        cmovg edx, ecx
        movsxd rcx, ecx
        add rax, rcx
        sub edx, ecx
        movupd xmm0, dqword[r9]
        movupd dqword[r9 + 128], xmm0
        mov qword[r9 + 144], rax
        mov dword[r9 + 152], edx
        mov dword[r9 + 156], esi
        lea rbx, [rbx + 4*r13]
        shl r15d, 8
        lea eax, [r12 + r15]
        mov dword[r9 + 192], eax
        jmp pyt_LBB182_101
pyt_LBB182_77:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_bitwise_and
        jmp pyt_LBB182_98
pyt_LBB182_78:
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        call tp_cmp
        movsd xmm0, qword[pyt_LCPI182_0]
        test eax, eax
        jg pyt_LBB182_66
        jmp pyt_LBB182_67
pyt_LBB182_79:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_mod
        jmp pyt_LBB182_98
pyt_LBB182_80:
        shl r13d, 5
        shl r15d, 5
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movupd xmm0, dqword[r14 + r13]
        movups xmm1, dqword[r14 + r13 + 16]
        movups dqword[rsp + 16], xmm1
        movupd dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        call tp_del
        jmp pyt_LBB182_101
pyt_LBB182_81:
        mov r9, qword[rbp - 88]
        mov ecx, dword[r9 + 16]
        mov eax, ebx
        sub eax, ecx
        shl r13d, 5
        shl r15d, 8
        add r15d, r12d
        movsx edx, r15w
        mov esi, eax
        add esi, 4
        lea edi, [rax + 4*rdx]
        add edi, 4
        mov rcx, qword[r9 + 16]
        mov qword[rbp - 112], rcx
        movups xmm0, dqword[r9]
        movaps dqword[rbp - 128], xmm0
        mov r8d, dword[r9 + 24]
        sar esi, 31
        and esi, r8d
        add esi, eax
        add esi, 4
        test esi, esi
        mov r11d, 0
        cmovle esi, r11d
        lea eax, [rax + 4*rdx]
        cmp esi, r8d
        cmovge esi, r8d
        mov edx, dword[r9 + 28]
        sar eax, 31
        and eax, r8d
        add eax, edi
        add eax, -4
        cmp r8d, eax
        cmovl eax, r8d
        cmp esi, eax
        cmovg eax, esi
        mov dword[rbp - 100], edx
        movsxd rdx, esi
        add rcx, rdx
        mov qword[rbp - 112], rcx
        sub eax, edx
        mov dword[rbp - 104], eax
        movups xmm0, dqword[r9 + 160]
        movups xmm1, dqword[r9 + 176]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movaps xmm0, dqword[rbp - 128]
        movaps xmm1, dqword[rbp - 112]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_def
        movupd xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[r14 + r13 + 16], xmm1
        movupd dqword[r14 + r13], xmm0
        movsx rax, r15w
        lea rbx, [rbx + 4*rax]
        jmp pyt_LBB182_1
pyt_LBB182_82:
        shl r13d, 5
        shr r12b, 1
        movzx edx, r12b
        shl r15d, 5
        add r15, r14
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        mov rcx, r15
        call tp_dict_n
        jmp pyt_LBB182_98
pyt_LBB182_83:
        shl r13d, 5
        add r13, r14
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movupd xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movupd dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        call tp_iget
        jmp pyt_LBB182_101
pyt_LBB182_84:
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        call tp_cmp
        movsd xmm0, qword[pyt_LCPI182_0]
        test eax, eax
        jne pyt_LBB182_66
        jmp pyt_LBB182_67
pyt_LBB182_85:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_has
        jmp pyt_LBB182_98
pyt_LBB182_86:
        shl r13d, 5
        shl r15d, 5
        add r15, r14
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        mov edx, r12d
        mov rcx, r15
        call tp_params_n
        jmp pyt_LBB182_98
pyt_LBB182_87:
        shl r13d, 5
        shl r15d, 5
        add r15, r14
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        mov edx, r12d
        mov rcx, r15
        call tp_list_n
        jmp pyt_LBB182_98
pyt_LBB182_88:
        shl r13d, 5
        movupd xmm0, dqword[r14 + r13]
        movups xmm1, dqword[r14 + r13 + 16]
        movups dqword[rsp + 16], xmm1
        movupd dqword[rsp], xmm0
        call tp_bool
        mov eax, eax
        lea rbx, [rbx + 4*rax]
        jmp pyt_LBB182_101
pyt_LBB182_89:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_div
        jmp pyt_LBB182_98
pyt_LBB182_90:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        call tp_cmp
        shr eax, 31
pyt_LBB182_91:
        cvtsi2sd xmm0, eax
pyt_LBB182_92:
        mov qword[r14 + r13], 1
        movsd qword[r14 + r13 + 8], xmm0
        xorpd xmm0, xmm0
        movupd dqword[r14 + r13 + 16], xmm0
        jmp pyt_LBB182_101
pyt_LBB182_93:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_pow
        jmp pyt_LBB182_98
pyt_LBB182_94:
        lea rsi, [rbx + 4]
        mov rdi, r10
        push 8
        pop rdx
        call memcpy
        shl r13d, 5
        movsd xmm0, qword[rbp - 80]
        mov qword[r14 + r13], 1
        movsd qword[r14 + r13 + 8], xmm0
        xorpd xmm0, xmm0
        movupd dqword[r14 + r13 + 16], xmm0
        add rbx, 12
        jmp pyt_LBB182_1
pyt_LBB182_95:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_bitwise_or
        jmp pyt_LBB182_98
pyt_LBB182_96:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 80]
        mov rsi, qword[rbp - 48]
        call tp_add
        jmp pyt_LBB182_98
pyt_LBB182_97:
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r10
        mov rsi, qword[rbp - 48]
        call tp_sub
pyt_LBB182_98:
        movupd xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
pyt_LBB182_99:
        movups dqword[r14 + r13 + 16], xmm1
pyt_LBB182_100:
        movupd dqword[r14 + r13], xmm0
pyt_LBB182_101:
        add rbx, 4
        jmp pyt_LBB182_1
pyt_LBB182_102:
        test eax, eax
        je pyt_LBB182_106
        cmp eax, 19
        je pyt_LBB182_108
        cmp eax, 20
        jne pyt_LBB182_110
        shl r13d, 5
        movups xmm0, dqword[r14 + r13]
        movups xmm1, dqword[r14 + r13 + 16]
        movups dqword[rsp + 16], xmm1
        jmp pyt_LBB182_107
pyt_LBB182_106:
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 16], xmm0
        movups xmm0, dqword[tp_None]
pyt_LBB182_107:
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        call tp_return
        mov rax, qword[rbp - 88]
        mov qword[rax + 32], rbx
        jmp pyt_LBB182_109
pyt_LBB182_108:
        add rbx, 4
        mov rax, qword[rbp - 88]
        mov qword[rax + 32], rbx
        shl r13d, 5
        shl r15d, 5
        shl r12d, 5
        movups xmm0, dqword[r14 + r12]
        movups xmm1, dqword[r14 + r12 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + r15]
        movups xmm1, dqword[r14 + r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 80]
        mov rdi, r15
        mov rbx, qword[rbp - 48]
        mov rsi, rbx
        call tp_call
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[r14 + r13 + 16], xmm1
        movups dqword[r14 + r13], xmm0
        movups xmm0, dqword[r14 + r13]
        movups xmm1, dqword[r14 + r13 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_grey
pyt_LBB182_109:
        xor eax, eax
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB182_110:
        cmp eax, 37
        jne pyt_LBB182_112
        shl r13d, 5
        movups xmm0, dqword[r14 + r13]
        movups xmm1, dqword[r14 + r13 + 16]
        jmp pyt_LBB182_113
pyt_LBB182_112:
        lea r14, [pyt_L_str_97]
        mov rdi, r14
        call strlen
        mov qword[rbp - 80], 2
        and qword[rbp - 72], 0
        mov qword[rbp - 64], r14
        mov dword[rbp - 56], eax
        and dword[rbp - 52], 0
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
pyt_LBB182_113:
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 48]
        call _tp_raise
_tp_run:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 44], esi
        inc dword[rdi + 51440]
        mov qword[rdi + 51400], rbp
        mov qword[rdi + 51416], rsp
        lea rax, [pyt_LBB183_7]
        mov qword[rbp - 56], rdi
        mov qword[rdi + 51408], rax
        xor eax, eax
        jmp pyt_LBB183_2
pyt_LBB183_7:
        mov eax, 1
pyt_LBB183_2:
        test eax, eax
        mov rbx, qword[rbp - 56]
        mov r14d, dword[rbp - 44]
        je pyt_LBB183_4
        mov rdi, rbx
        call tp_handle
        jmp pyt_LBB183_4
pyt_LBB183_5:
        mov rdi, rbx
        call tp_step
pyt_LBB183_4:
        cmp dword[rbx + 51992], r14d
        jge pyt_LBB183_5
        dec dword[rbx + 51440]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_ez_call:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r12, rcx
        mov r13, rdx
        mov r14, rsi
        mov rbx, rdi
        mov rdi, rdx
        call strlen
        push 2
        pop rcx
        lea r15, [rbp - 144]
        mov qword[r15], rcx
        and qword[r15 + 8], 0
        mov qword[r15 + 16], r13
        mov dword[r15 + 24], eax
        and dword[r15 + 28], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 32]
        movups xmm1, dqword[r14 + 48]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r13, [rbp - 112]
        mov rdi, r13
        mov rsi, r14
        call tp_get
        mov rdi, r12
        call strlen
        push 2
        pop rcx
        mov qword[rbp - 72], rcx
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r12
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movaps xmm0, dqword[r13]
        movaps xmm1, dqword[r13 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r15
        mov rsi, r14
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movaps dqword[r13], xmm0
        movaps dqword[r13 + 16], xmm1
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movaps xmm0, dqword[r13]
        movaps xmm1, dqword[r13 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        mov rsi, r14
        call tp_call
        mov rax, rbx
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_tp_import:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r14, rsi
        mov rbx, rdi
        lea r13, [rbp + 80]
        lea r15, [rbp + 16]
        cmp dword[r15], 0
        je pyt_LBB185_7
        lea r12, [pyt_L_str_98]
        mov rdi, r12
        call strlen
        mov qword[rbp - 104], 2
        and qword[rbp - 96], 0
        mov qword[rbp - 88], r12
        mov dword[rbp - 80], eax
        and dword[rbp - 76], 0
        movups xmm0, dqword[rbp - 104]
        movups xmm1, dqword[rbp - 88]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        call _tp_str_index
        not eax
        mov ecx, dword[r13]
        or eax, ecx
        je pyt_LBB185_8
        test ecx, ecx
        jne pyt_LBB185_4
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 104]
        push 1
        pop rdx
        mov rsi, r14
        xor eax, eax
        call tp_params_v
        mov rdi, r13
        mov rsi, r14
        call tp_load
        jmp pyt_LBB185_4
pyt_LBB185_7:
        cmp dword[r13], 0
        je pyt_LBB185_8
pyt_LBB185_4:
        mov qword[rbp - 112], rbx
        mov r15, r13
        lea r12, [rbp - 104]
        mov rdi, r12
        mov rsi, r14
        call tp_dict
        lea rbx, [rbp + 48]
        lea r13, [pyt_L_str_101]
        mov rdi, r13
        call strlen
        push 2
        pop rcx
        mov qword[rbp - 72], rcx
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r13
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_set
        lea r13, [pyt_L_str_102]
        mov rdi, r13
        call strlen
        push 2
        pop rbx
        mov qword[rbp - 72], rbx
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r13
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_set
        lea r13, [pyt_L_str_103]
        mov rdi, r13
        call strlen
        mov qword[rbp - 72], rbx
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r13
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm2, dqword[rbp - 72]
        movups xmm3, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm3
        movups dqword[rsp + 32], xmm2
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_set
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        xor r15d, r15d
        mov rdi, r14
        xor esi, esi
        call tp_frame
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        lea rax, [rbp + 48]
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 32]
        movups xmm1, dqword[r14 + 48]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_set
        cmp dword[r14 + 51440], r15d
        jne pyt_LBB185_6
        mov esi, dword[r14 + 51992]
        mov rdi, r14
        call tp_run
pyt_LBB185_6:
        movups xmm0, dqword[rbp - 104]
        movups xmm1, dqword[rbp - 88]
        mov rbx, qword[rbp - 112]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        jmp pyt_LBB185_9
pyt_LBB185_8:
        lea rax, [rbp + 48]
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 104]
        push 2
        pop rdx
        mov rdi, r15
        mov rsi, r14
        xor eax, eax
        call tp_params_v
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [pyt_L_str_99]
        lea rcx, [pyt_L_str_100]
        mov rdi, rbx
        mov rsi, r14
        call tp_ez_call
pyt_LBB185_9:
        mov rax, rbx
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_import:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov r12d, r9d
        mov r13, r8
        mov r15, rcx
        mov qword[rbp - 120], rsi
        mov rbx, rdi
        test rdx, rdx
        je pyt_LBB186_2
        mov r14, rdx
        mov rdi, rdx
        call strlen
        mov qword[rbp - 112], 2
        and qword[rbp - 104], 0
        mov qword[rbp - 96], r14
        mov dword[rbp - 88], eax
        and dword[rbp - 84], 0
        jmp pyt_LBB186_3
pyt_LBB186_2:
        movups xmm0, dqword[tp_None+16]
        movaps dqword[rbp - 96], xmm0
        movups xmm0, dqword[tp_None]
        movaps dqword[rbp - 112], xmm0
pyt_LBB186_3:
        test r13, r13
        je pyt_LBB186_5
        mov qword[rbp - 80], 2
        and qword[rbp - 72], 0
        mov qword[rbp - 64], r13
        mov dword[rbp - 56], r12d
        and dword[rbp - 52], 0
        jmp pyt_LBB186_6
pyt_LBB186_5:
        movups xmm0, dqword[tp_None+16]
        movaps dqword[rbp - 64], xmm0
        movups xmm0, dqword[tp_None]
        movaps dqword[rbp - 80], xmm0
pyt_LBB186_6:
        mov rdi, r15
        call strlen
        mov qword[rbp - 152], 2
        and qword[rbp - 144], 0
        mov qword[rbp - 136], r15
        mov dword[rbp - 128], eax
        and dword[rbp - 124], 0
        movaps xmm0, dqword[rbp - 80]
        movaps xmm1, dqword[rbp - 64]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 152]
        movups xmm1, dqword[rbp - 136]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movaps xmm0, dqword[rbp - 112]
        movaps xmm1, dqword[rbp - 96]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        mov rsi, qword[rbp - 120]
        call _tp_import
        mov rax, rbx
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_exec_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 160
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 64]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 128]
        push 2
        pop rdx
        mov rdi, r15
        mov rsi, r14
        call tp_type
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 96]
        mov rdi, r12
        mov rsi, r14
        call tp_get
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 64]
        push 3
        pop rdx
        mov rdi, r12
        mov rsi, r14
        call tp_type
        movups xmm0, dqword[tp_None+16]
        movups dqword[rbx + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rbx], xmm0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        mov rsi, rbx
        call tp_frame
        mov esi, dword[r14 + 51992]
        mov rdi, r14
        call tp_run
        mov rax, rbx
        add rsp, 160
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tp_import_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 192
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 64]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 32]
        movupd xmm1, dqword[r14 + 48]
        movupd dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        mov rsi, r14
        call tp_has
        movsd xmm0, qword[r15 + 8]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne pyt_LBB188_1
        jnp pyt_LBB188_2
pyt_LBB188_1:
        lea rax, [r14 + 32]
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        mov rsi, r14
        call tp_get
        jmp pyt_LBB188_3
pyt_LBB188_2:
        lea r12, [pyt_L_str_98]
        mov rdi, r12
        call strlen
        mov qword[r15], 2
        and qword[r15 + 8], 0
        mov qword[r15 + 16], r12
        mov dword[r15 + 24], eax
        and dword[r15 + 28], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 128]
        mov rdi, r12
        mov rsi, r14
        call tp_add
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 80], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r15
        mov rsi, r14
        call _tp_import
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
pyt_LBB188_3:
        mov rax, rbx
        add rsp, 192
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tp_builtins:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov rbx, rdi
        push 8
        pop r13
        lea r14, [pyt_L__const_tp_builtins_b]
pyt_LBB189_1:
        cmp r13d, 488
        je pyt_LBB189_3
        mov r15, qword[r13 + r14 - 8]
        mov r12, qword[r13 + r14]
        mov rdi, r15
        call strlen
        mov qword[rbp - 104], 2
        and qword[rbp - 96], 0
        mov qword[rbp - 88], r15
        mov dword[rbp - 80], eax
        and dword[rbp - 76], 0
        lea rdi, [rbp - 72]
        mov rsi, rbx
        mov rdx, r12
        call tp_fnc
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 104]
        movups xmm1, dqword[rbp - 88]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        add r13, 16
        jmp pyt_LBB189_1
pyt_LBB189_3:
        lea r14, [rbp - 104]
        mov rdi, r14
        mov rsi, rbx
        call tp_object
        lea r15, [pyt_L_str_94]
        mov rdi, r15
        call strlen
        push 2
        pop r12
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [tp_object_call]
        lea r15, [rbp - 136]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_93]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [tp_object_new]
        lea r15, [rbp - 136]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_37]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
read_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2136
        mov r14, rsi
        mov qword[rbp - 56], rdi
        mov rax, qword[rsi + 51304]
        cmp dword[rax + 16], 0
        je pyt_LBB190_2
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rbx, [rbp - 2112]
        mov rdi, rbx
        mov rsi, r14
        call tp_get
        movups xmm0, dqword[rbx]
        movups xmm1, dqword[rbx + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_echo
pyt_LBB190_2:
        xor r15d, r15d
        push 14
        pop r12
        lea r13, [rbp - 41]
        push 1
        pop rbx
pyt_LBB190_3:
        cmp r15, 2048
        je pyt_LBB190_4
        mov rdi, r12
        xor esi, esi
        mov rdx, r13
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne pyt_LBB190_5
        mov al, byte[rbp - 41]
        movzx ecx, al
        cmp ecx, 13
        je pyt_LBB190_5
        cmp ecx, 10
        je pyt_LBB190_5
        mov byte[rbp + r15 - 2112], al
        inc r15
        jmp pyt_LBB190_3
pyt_LBB190_4:
        mov r15d, 2048
pyt_LBB190_5:
        lea rdx, [rbp - 2112]
        mov rbx, qword[rbp - 56]
        mov rdi, rbx
        mov rsi, r14
        mov ecx, r15d
        call tp_string_copy
        mov rax, rbx
        add rsp, 2136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_args:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r14, rdx
        mov r12d, esi
        mov rsi, rdi
        lea r15, [rbp - 112]
        mov rdi, r15
        mov qword[rbp - 80], rsi
        call tp_list
        mov r15, qword[r15 + 8]
        movsxd r13, r12d
        push 1
        pop rbx
pyt_LBB191_1:
        cmp rbx, r13
        jge pyt_LBB191_3
        mov r12, qword[r14 + 8*rbx]
        mov rdi, r12
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r12
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        mov edx, dword[r15 + 16]
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, qword[rbp - 80]
        mov rsi, r15
        call _tp_list_insert
        inc rbx
        jmp pyt_LBB191_1
pyt_LBB191_3:
        lea r14, [pyt_L_str_133]
        mov rdi, r14
        call strlen
        mov qword[rbp - 72], 2
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r14
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 112]
        movups xmm1, dqword[rbp - 96]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        mov rdi, qword[rbp - 80]
        movups xmm0, dqword[rdi]
        movups xmm1, dqword[rdi + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        call tp_set
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_main:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov r9d, r8d
        mov r8, rcx
        mov rbx, rdi
        lea rcx, [pyt_L_str_134]
        call tp_import
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
tp_compile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 104
        mov r14, rsi
        mov rbx, rdi
        movaps xmm0, dqword[rbp + 48]
        movaps xmm1, dqword[rbp + 64]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        push 2
        pop rdx
        mov rdi, r15
        xor eax, eax
        call tp_params_v
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [pyt_L_str_81]
        lea rcx, [pyt_L_str_135]
        mov rdi, rbx
        mov rsi, r14
        call tp_ez_call
        mov rax, rbx
        add rsp, 104
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_exec:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rdi + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rdi], xmm0
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movaps xmm0, dqword[rbp + 48]
        movaps xmm1, dqword[rbp + 64]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rsi
        mov rsi, r14
        call tp_frame
        mov esi, dword[rbx + 51992]
        mov rdi, rbx
        call tp_run
        mov rax, r14
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
tp_eval:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov r15, rdx
        mov r14, rsi
        mov rbx, rdi
        mov rdi, rdx
        call strlen
        mov r12, rax
        lea r13, [pyt_L_str_136]
        mov rdi, r13
        call strlen
        push 2
        pop rcx
        mov qword[rbp - 104], rcx
        and qword[rbp - 96], 0
        mov qword[rbp - 88], r13
        mov dword[rbp - 80], eax
        and dword[rbp - 76], 0
        mov qword[rbp - 72], rcx
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], r12d
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 104]
        movups xmm1, dqword[rbp - 88]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 168]
        push 2
        pop rdx
        mov rdi, r15
        mov rsi, r14
        xor eax, eax
        call tp_params_v
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [pyt_L_str_81]
        lea rcx, [pyt_L_str_135]
        lea r15, [rbp - 136]
        mov rdi, r15
        mov rsi, r14
        call tp_ez_call
        movups xmm0, dqword[tp_None+16]
        movups dqword[rbx + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rbx], xmm0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movaps xmm0, dqword[rbp + 16]
        movaps xmm1, dqword[rbp + 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        mov rsi, rbx
        call tp_frame
        mov esi, dword[r14 + 51992]
        mov rdi, r14
        call tp_run
        mov rax, rbx
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_init:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14d, edi
        call _tp_init
        mov r15, rax
        mov rdi, rax
        call tp_builtins
        mov rdi, r15
        mov esi, r14d
        mov rdx, rbx
        call tp_args
        mov rdi, r15
        call tp_compiler
        mov rax, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tp_compiler:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rdi
        lea rcx, [pyt_L_str_138]
        lea r8, [tp_tokenize]
        lea rdi, [rbp - 48]
        mov rsi, rbx
        xor edx, edx
        mov r9d, 14004
        call tp_import
        lea rcx, [pyt_L_str_139]
        lea r8, [tp_parse]
        lea rdi, [rbp - 48]
        mov rsi, rbx
        xor edx, edx
        mov r9d, 33048
        call tp_import
        lea rcx, [pyt_L_str_140]
        lea r8, [tp_encode]
        lea rdi, [rbp - 48]
        mov rsi, rbx
        xor edx, edx
        mov r9d, 56476
        call tp_import
        lea r14, [pyt_L_str_99]
        lea r8, [tp_py2bc]
        lea rdi, [rbp - 48]
        mov rsi, rbx
        xor edx, edx
        mov rcx, r14
        mov r9d, 4612
        call tp_import
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp], xmm0
        lea rcx, [pyt_L_str_141]
        lea rdi, [rbp - 48]
        mov rsi, rbx
        mov rdx, r14
        call tp_ez_call
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
tp_sandbox:
        push rbp
        mov rbp, rsp
        movsd qword[rdi + 52048], xmm0
        mov qword[rdi + 52056], rsi
        pop rbp
        ret
tp_mem_update:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        cmp dword[rdi + 52072], 0
        jne pyt_LBB199_2
        mov rbx, rdi
        mov rax, qword[rdi + 52056]
        cmp qword[rdi + 52064], rax
        setbe cl
        test rax, rax
        sete al
        or al, cl
        je pyt_LBB199_3
pyt_LBB199_2:
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB199_3:
        mov dword[rbx + 52072], 1
        lea r14, [pyt_L_str_142]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 8
pyt_LCPI200_0:
        dq 0x4059000000000000
pyt_LCPI200_1:
        dq 0x408f400000000000
tp_time_update:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        movsd xmm0, qword[rdi + 52048]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne pyt_LBB200_1
        jnp pyt_LBB200_2
pyt_LBB200_1:
        mov rbx, rdi
        mov r14, qword[rdi + 52032]
        call clock
        mov qword[rbx + 52032], rax
        sub rax, r14
        cvtsi2sd xmm0, rax
        divsd xmm0, qword[pyt_LCPI200_0]
        mulsd xmm0, qword[pyt_LCPI200_1]
        addsd xmm0, qword[rbx + 52040]
        movsd qword[rbx + 52040], xmm0
        ucomisd xmm0, qword[rbx + 52048]
        jae pyt_LBB200_3
pyt_LBB200_2:
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB200_3:
        lea r14, [pyt_L_str_143]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 8
pyt_LCPI201_0:
        dq 0x43e0000000000000
tp_sandbox_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov r14, rsi
        mov rbx, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 80]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 112]
        push 1
        pop r12
        mov rdi, r15
        mov rsi, r14
        mov edx, r12d
        call tp_type
        movsd xmm0, qword[r15 + 8]
        movsd qword[rbp - 48], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14 + 51296]
        movups xmm1, dqword[r14 + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 80]
        mov rdi, r15
        mov rsi, r14
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 112]
        mov rdi, r15
        mov rsi, r14
        mov edx, r12d
        call tp_type
        movsd xmm0, qword[r15 + 8]
        cvttsd2si rax, xmm0
        mov rcx, rax
        sar rcx, 63
        subsd xmm0, qword[pyt_LCPI201_0]
        cvttsd2si rdx, xmm0
        and rdx, rcx
        or rdx, rax
        movsd xmm0, qword[rbp - 48]
        movsd qword[r14 + 52048], xmm0
        mov qword[r14 + 52056], rdx
        lea r12, [pyt_L_str_144]
        mov rdi, r12
        call strlen
        push 2
        pop r13
        mov qword[r15], r13
        and qword[r15 + 8], 0
        mov qword[r15 + 16], r12
        mov dword[r15 + 24], eax
        and dword[r15 + 28], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_del
        lea r12, [pyt_L_str_125]
        mov rdi, r12
        call strlen
        mov qword[r15], r13
        and qword[r15 + 8], 0
        mov qword[r15 + 16], r12
        mov dword[r15 + 24], eax
        and dword[r15 + 28], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_del
        lea r12, [pyt_L_str_119]
        mov rdi, r12
        call strlen
        mov qword[r15], r13
        and qword[r15 + 8], 0
        mov qword[r15 + 16], r12
        mov dword[r15 + 24], eax
        and dword[r15 + 28], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_del
        lea r12, [pyt_L_str_118]
        mov rdi, r12
        call strlen
        mov qword[r15], r13
        and qword[r15 + 8], 0
        mov qword[r15 + 16], r12
        mov dword[r15 + 24], eax
        and dword[r15 + 28], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_del
        lea r12, [pyt_L_str_145]
        mov rdi, r12
        call strlen
        mov qword[r15], r13
        and qword[r15 + 8], 0
        mov qword[r15 + 16], r12
        mov dword[r15 + 24], eax
        and dword[r15 + 28], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, r14
        call tp_del
        movups xmm0, dqword[tp_None+16]
        movups dqword[rbx + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rbx], xmm0
        mov rax, rbx
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tp_bounds:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rdi
        movsxd rax, edx
        lea rax, [rsi + 4*rax]
        movsxd rcx, dword[rdi + 51992]
        imul rdx, rcx, 200
        mov rcx, qword[rdi + rdx + 80]
        cmp rax, rcx
        jb pyt_LBB202_3
        add rdx, rbx
        add rdx, 64
        movsxd rdx, dword[rdx + 24]
        add rcx, rdx
        cmp rax, rcx
        ja pyt_LBB202_3
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
pyt_LBB202_3:
        lea r14, [pyt_L_str_146]
        mov rdi, r14
        call strlen
        mov qword[rbp - 48], 2
        and qword[rbp - 40], 0
        mov qword[rbp - 32], r14
        mov dword[rbp - 24], eax
        and dword[rbp - 20], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_init:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov rbx, rdi
        lea r14, [rbp - 136]
        mov rdi, r14
        mov rsi, rbx
        call tp_dict
        push 1
        pop rax
        mov qword[math_pi], rax
        mov rcx, 4614256656552045848
        mov qword[math_pi+8], rcx
        xorps xmm0, xmm0
        movups dqword[math_pi+16], xmm0
        mov qword[math_e], rax
        mov rax, 4613303445314885481
        mov qword[math_e+8], rax
        movups dqword[math_e+16], xmm0
        lea r15, [pyt_L_str_147]
        mov rdi, r15
        call strlen
        push 2
        pop r12
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[math_pi+16]
        movups dqword[rsp + 80], xmm0
        movups xmm0, dqword[math_pi]
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_148]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[math_e+16]
        movups dqword[rsp + 80], xmm0
        movups xmm0, dqword[math_e]
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_149]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_acos]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_150]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_asin]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_151]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_atan]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_152]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_atan2]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_153]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_ceil]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_154]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_cos]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_155]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_cosh]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_156]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_degrees]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_157]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_exp]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_158]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_fabs]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_159]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_floor]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_160]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_fmod]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_161]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_frexp]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_162]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_hypot]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_163]
        mov rdi, r15
        call strlen
        mov qword[rbp - 72], r12
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_ldexp]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_164]
        mov rdi, r15
        call strlen
        push 2
        pop r13
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_log]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_165]
        mov rdi, r15
        call strlen
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_log10]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_166]
        mov rdi, r15
        call strlen
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_modf]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_167]
        mov rdi, r15
        call strlen
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_pow]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_168]
        mov rdi, r15
        call strlen
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_radians]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_169]
        mov rdi, r15
        call strlen
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_sin]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_170]
        mov rdi, r15
        call strlen
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_sinh]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_171]
        mov rdi, r15
        call strlen
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_sqrt]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_172]
        mov rdi, r15
        call strlen
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_tan]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r15, [pyt_L_str_173]
        mov rdi, r15
        call strlen
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r15
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea rdx, [math_tanh]
        lea r15, [rbp - 104]
        mov rdi, r15
        mov rsi, rbx
        call tp_fnc
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r12, [pyt_L_str_174]
        mov rdi, r12
        call strlen
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r12
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea r12, [pyt_L_str_175]
        mov rdi, r12
        call strlen
        mov dword[r15], r13d
        and dword[r15 + 4], 0
        and qword[r15 + 8], 0
        mov qword[r15 + 16], r12
        mov dword[r15 + 24], eax
        and dword[r15 + 28], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r12, [pyt_L_str_101]
        mov rdi, r12
        call strlen
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r12
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea r12, [pyt_L_str_176]
        mov rdi, r12
        call strlen
        mov r14, rax
        mov dword[r15], r13d
        and dword[r15 + 4], 0
        and qword[r15 + 8], 0
        mov qword[r15 + 16], r12
        mov dword[r15 + 24], r14d
        and dword[r15 + 28], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        lea rax, [rbp - 136]
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r12, [pyt_L_str_177]
        mov rdi, r12
        call strlen
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r12
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        lea r12, [pyt_L_str_178]
        mov rdi, r12
        call strlen
        mov dword[r15], r13d
        and dword[r15 + 4], 0
        and qword[r15 + 8], 0
        mov qword[r15 + 16], r12
        mov dword[r15 + 24], eax
        and dword[r15 + 28], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        lea r15, [rbp - 136]
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        mov dword[rbp - 72], r13d
        and dword[rbp - 68], 0
        and qword[rbp - 64], 0
        lea rax, [pyt_L_str_176]
        mov qword[rbp - 56], rax
        mov dword[rbp - 48], r14d
        and dword[rbp - 44], 0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx + 32]
        movups xmm1, dqword[rbx + 48]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
pyt_LCPI204_0:
        dq 0x3ff0000000000000
math_acos:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 64]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movsd xmm2, qword[r15 + 8]
        movsd qword[rbp - 32], xmm2
        movsd xmm0, qword[pyt_LCPI204_0]
        movapd xmm1, xmm2
        addsd xmm1, xmm0
        subsd xmm0, xmm2
        mulsd xmm0, xmm1
        call sqrt
        movsd xmm1, qword[rbp - 32]
        call atan2
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB204_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movsd qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB204_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_acos]
        lea r14, [rbp - 64]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 32]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 8
pyt_LCPI205_0:
        dq 0x3ff0000000000000
math_asin:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 64]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movsd xmm2, qword[r15 + 8]
        movsd qword[rbp - 32], xmm2
        movsd xmm0, qword[pyt_LCPI205_0]
        movapd xmm1, xmm2
        addsd xmm1, xmm0
        subsd xmm0, xmm2
        mulsd xmm0, xmm1
        call sqrt
        movapd xmm1, xmm0
        movq xmm0, qword[rbp - 32]
        call atan2
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB205_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB205_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_asin]
        lea r14, [rbp - 64]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 32]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 8
pyt_LCPI206_0:
        dq 0x3ff0000000000000
math_atan:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 64]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movq xmm0, qword[r15 + 8]
        movsd xmm1, qword[pyt_LCPI206_0]
        movq qword[rbp - 32], xmm0
        call atan2
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB206_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB206_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_atan]
        lea r14, [rbp - 64]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 32]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_atan2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 144
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 112]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 80]
        push 1
        pop r15
        mov rdi, r12
        mov rsi, rbx
        mov edx, r15d
        call tp_type
        movsd xmm0, qword[r12 + 8]
        movsd qword[rbp - 40], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx + 51296]
        movups xmm1, dqword[rbx + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 112]
        mov rdi, r12
        mov rsi, rbx
        call tp_get
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 80]
        mov rdi, r12
        mov rsi, rbx
        mov edx, r15d
        call tp_type
        movsd xmm1, qword[r12 + 8]
        movq xmm0, qword[rbp - 40]
        movsd qword[rbp - 48], xmm1
        call atan2
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB207_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 144
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB207_2:
        lea rdx, [pyt_L_str_198]
        lea rcx, [pyt_L__func___math_atan2]
        lea r14, [rbp - 80]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 40]
        movsd xmm1, qword[rbp - 48]
        mov al, 2
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_ceil:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 64]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movq xmm0, qword[r15 + 8]
        movq qword[rbp - 32], xmm0
        call ceil
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB208_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB208_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_ceil]
        lea r14, [rbp - 64]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 32]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_cos:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 64]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movq xmm0, qword[r15 + 8]
        movq qword[rbp - 32], xmm0
        call cos
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB209_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB209_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_cos]
        lea r14, [rbp - 64]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 32]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 16
pyt_LCPI210_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
pyt_LCPI210_1:
        dq 0x3fe0000000000000
math_cosh:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 152
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 112]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 80]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movsd xmm0, qword[r15 + 8]
        movaps dqword[rbp - 48], xmm0
        call exp
        movsd qword[rbp - 32], xmm0
        movapd xmm0, dqword[pyt_LCPI210_0]
        xorpd xmm0, dqword[rbp - 48]
        call exp
        addsd xmm0, qword[rbp - 32]
        mulsd xmm0, qword[pyt_LCPI210_1]
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB210_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movsd qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 152
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB210_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_cosh]
        lea r14, [rbp - 80]
        mov rdi, r14
        mov rsi, rbx
        movaps xmm0, dqword[rbp - 48]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 8
pyt_LCPI211_0:
        dq 0x3f91df46a2529d39
math_degrees:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 88]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movsd xmm0, qword[r15 + 8]
        movapd xmm1, xmm0
        divsd xmm1, qword[pyt_LCPI211_0]
        movq rax, xmm1
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB211_2
        movups xmm0, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm0
        movsd qword[r14 + 8], xmm1
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB211_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_degrees]
        lea r14, [rbp - 56]
        mov rdi, r14
        mov rsi, rbx
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_exp:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 64]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movq xmm0, qword[r15 + 8]
        movq qword[rbp - 32], xmm0
        call exp
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB212_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB212_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_exp]
        lea r14, [rbp - 64]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 32]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 16
pyt_LCPI213_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
math_fabs:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 88]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movq xmm0, qword[r15 + 8]
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB213_2
        pand xmm0, dqword[pyt_LCPI213_0]
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB213_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_fabs]
        lea r14, [rbp - 56]
        mov rdi, r14
        mov rsi, rbx
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_floor:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 64]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movq xmm0, qword[r15 + 8]
        movq qword[rbp - 32], xmm0
        call floor
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB214_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB214_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_floor]
        lea r14, [rbp - 64]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 32]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_fmod:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 144
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 112]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 80]
        push 1
        pop r15
        mov rdi, r12
        mov rsi, rbx
        mov edx, r15d
        call tp_type
        movsd xmm0, qword[r12 + 8]
        movsd qword[rbp - 40], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx + 51296]
        movups xmm1, dqword[rbx + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 112]
        mov rdi, r12
        mov rsi, rbx
        call tp_get
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 80]
        mov rdi, r12
        mov rsi, rbx
        mov edx, r15d
        call tp_type
        movsd xmm1, qword[r12 + 8]
        movq xmm0, qword[rbp - 40]
        movsd qword[rbp - 48], xmm1
        call fmod
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB215_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 144
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB215_2:
        lea rdx, [pyt_L_str_198]
        lea rcx, [pyt_L__func___math_fmod]
        lea r14, [rbp - 80]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 40]
        movsd xmm1, qword[rbp - 48]
        mov al, 2
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 16
pyt_LCPI216_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 8
pyt_LCPI216_1:
        dq 0x3fe0000000000000
pyt_LCPI216_2:
        dq 0x3ff0000000000000
pyt_LCPI216_3:
        dq 0x7ff0000000000000
math_frexp:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 160
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 128]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 72]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movq xmm0, qword[r15 + 8]
        movdqa dqword[rbp - 96], xmm0
        movq r15, xmm0
        lea rdi, [rbp - 128]
        mov rsi, rbx
        call tp_list
        btr r15, 63
        mov rax, 9218868437227405312
        cmp r15, rax
        setg al
        sete cl
        test r15, r15
        sete dl
        or dl, cl
        or dl, al
        je pyt_LBB216_1
        movapd xmm3, dqword[pyt_LCPI216_0]
        movapd xmm1, dqword[rbp - 96]
        andpd xmm3, xmm1
        pxor xmm0, xmm0
        movq qword[rbp - 40], xmm0
        movapd xmm5, xmm1
        movapd xmm0, xmm1
        jmp pyt_LBB216_7
pyt_LBB216_1:
        xor eax, eax
        movapd xmm1, dqword[pyt_LCPI216_0]
        movsd xmm2, qword[pyt_LCPI216_1]
        movapd xmm0, dqword[rbp - 96]
        movapd xmm5, xmm0
pyt_LBB216_2:
        movapd xmm3, xmm5
        andpd xmm3, xmm1
        ucomisd xmm2, xmm3
        jbe pyt_LBB216_3
        addsd xmm5, xmm5
        dec eax
        jmp pyt_LBB216_2
pyt_LBB216_3:
        movsd xmm4, qword[pyt_LCPI216_2]
pyt_LBB216_4:
        movapd xmm3, xmm5
        andpd xmm3, xmm1
        ucomisd xmm3, xmm4
        jb pyt_LBB216_6
        mulsd xmm5, xmm2
        inc eax
        jmp pyt_LBB216_4
pyt_LBB216_6:
        cvtsi2sd xmm1, eax
        movsd qword[rbp - 40], xmm1
pyt_LBB216_7:
        ucomisd xmm3, qword[pyt_LCPI216_3]
        je pyt_LBB216_11
        mov r15, qword[rbp - 120]
        push 1
        pop r12
        mov qword[rbp - 72], r12
        movsd qword[rbp - 64], xmm5
        xorpd xmm0, xmm0
        movupd dqword[rbp - 56], xmm0
        mov edx, dword[r15 + 16]
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        mov rsi, r15
        call _tp_list_insert
        mov qword[rbp - 72], r12
        movsd xmm0, qword[rbp - 40]
        movsd qword[rbp - 64], xmm0
        xorps xmm0, xmm0
        movups dqword[rbp - 56], xmm0
        mov edx, dword[r15 + 16]
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        mov rsi, r15
        call _tp_list_insert
        movups xmm0, dqword[rbp - 128]
        movups xmm1, dqword[rbp - 112]
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        mov rax, r14
        add rsp, 160
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB216_11:
        lea rdx, [pyt_L_str_199]
        lea rcx, [pyt_L__func___math_frexp]
        lea r14, [rbp - 72]
        mov rdi, r14
        mov rsi, rbx
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 16
pyt_LCPI217_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 8
pyt_LCPI217_1:
        dq 0x3ff0000000000000
math_hypot:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 176
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 144]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 112]
        push 1
        pop r15
        mov rdi, r12
        mov rsi, rbx
        mov edx, r15d
        call tp_type
        movsd xmm0, qword[r12 + 8]
        movaps dqword[rbp - 48], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx + 51296]
        movups xmm1, dqword[rbx + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 144]
        mov rdi, r12
        mov rsi, rbx
        call tp_get
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 112]
        mov rdi, r12
        mov rsi, rbx
        mov edx, r15d
        call tp_type
        movsd xmm0, qword[r12 + 8]
        movapd xmm2, dqword[pyt_LCPI217_0]
        movapd xmm1, dqword[rbp - 48]
        andpd xmm1, xmm2
        movapd dqword[rbp - 64], xmm0
        andpd xmm2, xmm0
        movapd xmm3, xmm2
        maxsd xmm3, xmm1
        xorpd xmm0, xmm0
        ucomisd xmm3, xmm0
        jne pyt_LBB217_1
        jnp pyt_LBB217_2
pyt_LBB217_1:
        minsd xmm1, xmm2
        divsd xmm1, xmm3
        mulsd xmm1, xmm1
        addsd xmm1, qword[pyt_LCPI217_1]
        movapd xmm0, xmm1
        movapd dqword[rbp - 80], xmm3
        call sqrt
        mulsd xmm0, qword[rbp - 80]
pyt_LBB217_2:
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB217_4
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movsd qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 176
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB217_4:
        lea rdx, [pyt_L_str_198]
        lea rcx, [pyt_L__func___math_hypot]
        lea r14, [rbp - 112]
        mov rdi, r14
        mov rsi, rbx
        movaps xmm0, dqword[rbp - 48]
        movaps xmm1, dqword[rbp - 64]
        mov al, 2
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_ldexp:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 144
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 112]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 80]
        push 1
        pop r15
        mov rdi, r12
        mov rsi, rbx
        mov edx, r15d
        call tp_type
        movsd xmm0, qword[r12 + 8]
        movsd qword[rbp - 40], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx + 51296]
        movups xmm1, dqword[rbx + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 112]
        mov rdi, r12
        mov rsi, rbx
        call tp_get
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 80]
        mov rdi, r12
        mov rsi, rbx
        mov edx, r15d
        call tp_type
        movsd xmm0, qword[r12 + 8]
        movsd qword[rbp - 48], xmm0
        cvttsd2si edi, xmm0
        movq xmm0, qword[rbp - 40]
        call ldexp
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB218_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 144
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB218_2:
        lea rdx, [pyt_L_str_198]
        lea rcx, [pyt_L__func___math_ldexp]
        lea r14, [rbp - 80]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 40]
        movsd xmm1, qword[rbp - 48]
        mov al, 2
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 8
pyt_LCPI219_0:
        dq 0x4005bf0a8b145769
math_log:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 152
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 112]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 80]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movsd xmm0, qword[r15 + 8]
        movsd qword[rbp - 40], xmm0
        mov rax, qword[rbx + 51304]
        cmp dword[rax + 16], 0
        je pyt_LBB219_2
        lea rax, [rbx + 51296]
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 80]
        mov rsi, rbx
        call tp_get
        jmp pyt_LBB219_3
pyt_LBB219_2:
        movups xmm0, dqword[tp_None+16]
        movaps dqword[rbp - 64], xmm0
        movups xmm0, dqword[tp_None]
        movaps dqword[rbp - 80], xmm0
pyt_LBB219_3:
        mov eax, dword[rbp - 80]
        test eax, eax
        je pyt_LBB219_4
        cmp eax, 1
        jne pyt_LBB219_10
        movsd xmm0, qword[rbp - 72]
        jmp pyt_LBB219_7
pyt_LBB219_4:
        movsd xmm0, qword[pyt_LCPI219_0]
pyt_LBB219_7:
        movsd qword[rbp - 32], xmm0
        movq xmm0, qword[rbp - 40]
        call log10
        movq qword[rbp - 48], xmm0
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405311
        cmp rax, rcx
        jg pyt_LBB219_12
        movq xmm0, qword[rbp - 32]
        call log10
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        setg cl
        sete dl
        test rax, rax
        sete al
        or al, dl
        or al, cl
        jne pyt_LBB219_12
        movsd xmm1, qword[rbp - 48]
        divsd xmm1, xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm0
        movsd qword[r14 + 8], xmm1
        mov rax, r14
        add rsp, 152
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB219_12:
        lea rdx, [pyt_L_str_198]
        lea rcx, [pyt_L__func___math_log]
        lea r14, [rbp - 112]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 40]
        movsd xmm1, qword[rbp - 32]
        mov al, 2
        call tp_printf
        jmp pyt_LBB219_11
pyt_LBB219_10:
        lea rdx, [pyt_L_str_200]
        lea rcx, [pyt_L__func___math_log]
        lea r14, [rbp - 112]
        mov rdi, r14
        mov rsi, rbx
        xor eax, eax
        call tp_printf
pyt_LBB219_11:
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_log10:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 64]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movq xmm0, qword[r15 + 8]
        movq qword[rbp - 32], xmm0
        call log10
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB220_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB220_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_log10]
        lea r14, [rbp - 64]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 32]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_modf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 144
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 112]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movupd xmm1, dqword[r15 + 16]
        movupd dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 72]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movsd xmm0, qword[r15 + 8]
        movsd qword[rbp - 40], xmm0
        lea rdi, [rbp - 112]
        mov rsi, rbx
        call tp_list
        movsd xmm0, qword[rbp - 40]
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe pyt_LBB221_2
        call ceil
        jmp pyt_LBB221_3
pyt_LBB221_2:
        call floor
pyt_LBB221_3:
        movapd xmm2, xmm0
        movsd xmm0, qword[rbp - 40]
        movapd xmm1, xmm0
        movsd qword[rbp - 80], xmm2
        subsd xmm1, xmm2
        movq rax, xmm1
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB221_5
        mov r15, qword[rbp - 104]
        push 1
        pop r12
        mov qword[rbp - 72], r12
        movsd qword[rbp - 64], xmm1
        xorpd xmm0, xmm0
        movupd dqword[rbp - 56], xmm0
        mov edx, dword[r15 + 16]
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        mov rsi, r15
        call _tp_list_insert
        mov qword[rbp - 72], r12
        movsd xmm0, qword[rbp - 80]
        movsd qword[rbp - 64], xmm0
        xorps xmm0, xmm0
        movups dqword[rbp - 56], xmm0
        mov edx, dword[r15 + 16]
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        mov rsi, r15
        call _tp_list_insert
        movups xmm0, dqword[rbp - 112]
        movups xmm1, dqword[rbp - 96]
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        mov rax, r14
        add rsp, 144
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB221_5:
        lea rdx, [pyt_L_str_199]
        lea rcx, [pyt_L__func___math_modf]
        lea r14, [rbp - 72]
        mov rdi, r14
        mov rsi, rbx
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_pow:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 144
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 112]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 80]
        push 1
        pop r15
        mov rdi, r12
        mov rsi, rbx
        mov edx, r15d
        call tp_type
        movsd xmm0, qword[r12 + 8]
        movsd qword[rbp - 40], xmm0
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx + 51296]
        movups xmm1, dqword[rbx + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 112]
        mov rdi, r12
        mov rsi, rbx
        call tp_get
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r12, [rbp - 80]
        mov rdi, r12
        mov rsi, rbx
        mov edx, r15d
        call tp_type
        movsd xmm1, qword[r12 + 8]
        movq xmm0, qword[rbp - 40]
        movsd qword[rbp - 48], xmm1
        call pow
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB222_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 144
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB222_2:
        lea rdx, [pyt_L_str_198]
        lea rcx, [pyt_L__func___math_pow]
        lea r14, [rbp - 80]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 40]
        movsd xmm1, qword[rbp - 48]
        mov al, 2
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 8
pyt_LCPI223_0:
        dq 0x3f91df46a2529d39
math_radians:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 88]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 56]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movsd xmm0, qword[r15 + 8]
        movsd xmm1, qword[pyt_LCPI223_0]
        mulsd xmm1, xmm0
        movq rax, xmm1
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB223_2
        movups xmm0, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm0
        movsd qword[r14 + 8], xmm1
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB223_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_radians]
        lea r14, [rbp - 56]
        mov rdi, r14
        mov rsi, rbx
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_sin:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 64]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movq xmm0, qword[r15 + 8]
        movq qword[rbp - 32], xmm0
        call sin
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB224_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB224_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_sin]
        lea r14, [rbp - 64]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 32]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 16
pyt_LCPI225_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
pyt_LCPI225_1:
        dq 0x3fe0000000000000
math_sinh:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 152
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 112]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 80]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movsd xmm0, qword[r15 + 8]
        movaps dqword[rbp - 48], xmm0
        call exp
        movsd qword[rbp - 32], xmm0
        movapd xmm0, dqword[pyt_LCPI225_0]
        xorpd xmm0, dqword[rbp - 48]
        call exp
        movsd xmm1, qword[rbp - 32]
        subsd xmm1, xmm0
        mulsd xmm1, qword[pyt_LCPI225_1]
        movq rax, xmm1
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB225_2
        movups xmm0, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm0
        movsd qword[r14 + 8], xmm1
        mov rax, r14
        add rsp, 152
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB225_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_sinh]
        lea r14, [rbp - 80]
        mov rdi, r14
        mov rsi, rbx
        movaps xmm0, dqword[rbp - 48]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_sqrt:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 96]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 64]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movq xmm0, qword[r15 + 8]
        movq qword[rbp - 32], xmm0
        call sqrt
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB226_2
        movups xmm1, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm1
        movups xmm1, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm1
        movq qword[r14 + 8], xmm0
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB226_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_sqrt]
        lea r14, [rbp - 64]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 32]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
math_tan:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 152
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 104]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 72]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movsd xmm0, qword[r15 + 8]
        movsd qword[rbp - 32], xmm0
        call sin
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[rbp - 32]
        call cos
        movsd xmm1, qword[rbp - 40]
        divsd xmm1, xmm0
        movq rax, xmm1
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB227_2
        movups xmm0, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm0
        movsd qword[r14 + 8], xmm1
        mov rax, r14
        add rsp, 152
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB227_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_tan]
        lea r14, [rbp - 72]
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 32]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
        align 16
pyt_LCPI228_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
pyt_LCPI228_3:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
pyt_LCPI228_1:
        dq 0xc000000000000000
pyt_LCPI228_2:
        dq 0x3ff0000000000000
math_tanh:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 152
        mov rbx, rsi
        mov r14, rdi
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 48], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rsi + 51296]
        movups xmm1, dqword[rsi + 51312]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 112]
        mov rdi, r15
        call tp_get
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r15, [rbp - 80]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call tp_type
        movsd xmm1, qword[r15 + 8]
        movapd xmm0, dqword[pyt_LCPI228_0]
        movapd dqword[rbp - 48], xmm1
        andpd xmm0, xmm1
        mulsd xmm0, qword[pyt_LCPI228_1]
        call exp
        movsd xmm2, qword[pyt_LCPI228_2]
        movapd xmm1, xmm2
        subsd xmm1, xmm0
        addsd xmm0, xmm2
        divsd xmm1, xmm0
        movq rax, xmm1
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jge pyt_LBB228_2
        movapd xmm0, dqword[pyt_LCPI228_3]
        xorpd xmm0, xmm1
        xorpd xmm2, xmm2
        movapd xmm3, dqword[rbp - 48]
        cmpltsd xmm3, xmm2
        andpd xmm0, xmm3
        andnpd xmm3, xmm1
        orpd xmm3, xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val]
        movups dqword[r14], xmm0
        movups xmm0, dqword[pyt_L__const_tp_number_val+16]
        movups dqword[r14 + 16], xmm0
        movlpd qword[r14 + 8], xmm3
        mov rax, r14
        add rsp, 152
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB228_2:
        lea rdx, [pyt_L_str_197]
        lea rcx, [pyt_L__func___math_tanh]
        lea r14, [rbp - 80]
        mov rdi, r14
        mov rsi, rbx
        movaps xmm0, dqword[rbp - 48]
        mov al, 1
        call tp_printf
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call _tp_raise
tinypy_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 712
        mov r15, rdi
        lea rsi, [pyt_L__const_tinypy_main_argv]
        lea rdi, [rbp - 656]
        mov ecx, 520
        rep movsb
        test r15, r15
        je pyt_LBB229_2
        mov r12b, byte[r15]
        test r12b, r12b
        je pyt_LBB229_2
        mov rdi, r15
        call strlen
        push 1
        pop rbx
        cmp rax, 4095
        ja pyt_LBB229_29
        lea rax, [tinypy_main.cmd]
        mov cl, 1
        push 1
        pop r14
pyt_LBB229_6:
        test cl, cl
        je pyt_LBB229_25
pyt_LBB229_7:
        cmp r12b, 9
        je pyt_LBB229_30
        movzx ecx, r12b
        cmp ecx, 32
        jne pyt_LBB229_9
pyt_LBB229_30:
        mov r12b, byte[r15 + 1]
        inc r15
        jmp pyt_LBB229_7
pyt_LBB229_9:
        test ecx, ecx
        je pyt_LBB229_25
        cmp r14, 64
        je pyt_LBB229_11
        mov qword[rbp + 8*r14 - 656], rax
        inc r14
        xor ecx, ecx
pyt_LBB229_14:
        movzx edx, byte[r15]
        test edx, edx
        je pyt_LBB229_23
        test ecx, ecx
        je pyt_LBB229_16
        cmp dl, 34
        jne pyt_LBB229_19
        jmp pyt_LBB229_21
pyt_LBB229_16:
        cmp edx, 34
        je pyt_LBB229_21
        cmp edx, 9
        je pyt_LBB229_5
        cmp edx, 32
        je pyt_LBB229_5
pyt_LBB229_19:
        mov byte[rax], dl
        inc rax
        jmp pyt_LBB229_22
pyt_LBB229_21:
        xor ecx, 1
pyt_LBB229_22:
        inc r15
        jmp pyt_LBB229_14
pyt_LBB229_23:
        test ecx, ecx
        jne pyt_LBB229_24
pyt_LBB229_5:
        mov byte[rax], 0
        inc rax
        mov r12b, byte[r15]
        mov ecx, r12d
        jmp pyt_LBB229_6
pyt_LBB229_2:
        lea rdi, [pyt_L_str_180]
        xor ebx, ebx
pyt_LBB229_12:
        xor eax, eax
        call printf
pyt_LBB229_29:
        mov eax, ebx
        add rsp, 712
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pyt_LBB229_25:
        cmp r14d, 1
        je pyt_LBB229_29
        movsxd rax, r14d
        and qword[rbp + 8*rax - 656], 0
        mov rbx, qword[rbp - 648]
        push 47
        pop rsi
        mov rdi, rbx
        call strrchr
        test rax, rax
        je pyt_LBB229_28
        sub rax, rbx
        inc rax
        lea rdi, [tinypy_main.directory]
        mov rsi, rbx
        mov rdx, rax
        call memcpy
pyt_LBB229_28:
        lea rsi, [rbp - 656]
        mov edi, r14d
        call tp_init
        mov rbx, rax
        mov rdi, rax
        call math_init
        lea r14, [rbp - 136]
        mov rdi, r14
        mov rsi, rbx
        call tp_dict
        lea r12, [pyt_L_str_183]
        mov rdi, r12
        call strlen
        push 2
        pop r13
        lea r15, [rbp - 104]
        mov qword[r15], r13
        and qword[r15 + 8], 0
        mov qword[r15 + 16], r12
        mov dword[r15 + 24], eax
        and dword[r15 + 28], 0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[rbx + 32]
        movups xmm1, dqword[rbx + 48]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        lea r12, [pyt_L_str_184]
        mov rdi, r12
        call strlen
        mov qword[r15], r13
        and qword[r15 + 8], 0
        mov qword[r15 + 16], r12
        mov dword[r15 + 24], eax
        and dword[r15 + 28], 0
        lea r12, [tinypy_main.directory]
        mov rdi, r12
        call strlen
        mov qword[rbp - 72], r13
        and qword[rbp - 64], 0
        mov qword[rbp - 56], r12
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 80], xmm1
        movups dqword[rsp + 64], xmm0
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[rsp + 48], xmm1
        movups dqword[rsp + 32], xmm0
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov rdi, rbx
        call tp_set
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdx, [bootstrap]
        mov rdi, r15
        mov rsi, rbx
        call tp_eval
        movups xmm0, dqword[tp_None+16]
        movups dqword[rsp + 16], xmm0
        movups xmm0, dqword[tp_None]
        movups dqword[rsp], xmm0
        lea rdx, [pyt_L_str_99]
        lea rcx, [pyt_L_str_179]
        lea rdi, [rbp - 104]
        mov rsi, rbx
        call tp_ez_call
        mov rdi, rbx
        call tp_deinit
        xor ebx, ebx
        jmp pyt_LBB229_29
pyt_LBB229_11:
        lea rdi, [pyt_L_str_181]
        jmp pyt_LBB229_12
pyt_LBB229_24:
        lea rdi, [pyt_L_str_182]
        jmp pyt_LBB229_12
        align 16
pyt_LCPI230_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
ceil:
        push rbp
        mov rbp, rsp
        xorps xmm0, dqword[pyt_LCPI230_0]
        call floor
        xorps xmm0, dqword[pyt_LCPI230_0]
        pop rbp
        ret
        align 16
pyt_LCPI231_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 8
pyt_LCPI231_1:
        dq 0x4330000000000000
floor:
        ucomisd xmm0, xmm0
        jp pyt_LBB231_4
        push rbp
        mov rbp, rsp
        movapd xmm1, dqword[pyt_LCPI231_0]
        andpd xmm1, xmm0
        ucomisd xmm1, qword[pyt_LCPI231_1]
        jae pyt_LBB231_3
        cvttsd2si rax, xmm0
        cvtsi2sd xmm1, rax
        xor ecx, ecx
        ucomisd xmm1, xmm0
        seta cl
        sub rax, rcx
        cvtsi2sd xmm0, rax
pyt_LBB231_3:
        pop rbp
pyt_LBB231_4:
        ret
        align 8
pyt_LCPI232_0:
        dq 0x4005bf0a8b145769
exp:
        push rbp
        mov rbp, rsp
        movaps xmm1, xmm0
        movsd xmm0, qword[pyt_LCPI232_0]
        pop rbp
        jmp positive_power
pyt_L_str:
        db 116,99,99,58,32,105,110,116,101,114,110,97,108,32,99,111,109,112,105,108,101,114,32,101,114,114,111,114,10,0
pyt_L_str_1:
        db 40,110,117,108,108,41,0
pyt_L_str_2:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
pyt_L_str_3:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
pyt_L_str_4:
        db 116,99,99,58,32,114,101,97,100,32,102,97,105,108,101,100,10,0
pyt_L_str_5:
        db 40,95,116,112,95,108,105,115,116,95,115,101,116,41,32,75,101,121,69,114,114,111,114,0
pyt_L_str_6:
        db 40,116,112,95,105,110,100,101,120,41,32,86,97,108,117,101,69,114,114,111,114,58,32,108,105,115,116,46,105,110,100,101,120,40,120,41,58,32,120,32,110,111,116,32,105,110,32,108,105,115,116,0
pyt_L_str_7:
        db 112,111,112,0
        align 8
pyt_L__const_tp_list_r:
        dd 4
        db 28 dup 0
pyt_L_str_8:
        db 40,116,112,95,104,97,115,104,41,32,84,121,112,101,69,114,114,111,114,58,32,118,97,108,117,101,32,117,110,104,97,115,104,97,98,108,101,0
pyt_L_str_9:
        db 40,95,116,112,95,100,105,99,116,95,104,97,115,104,95,115,101,116,41,32,82,117,110,116,105,109,101,69,114,114,111,114,58,32,63,0
pyt_L_str_10:
        db 40,95,116,112,95,100,105,99,116,95,103,101,116,41,32,75,101,121,69,114,114,111,114,58,32,0
pyt_L_str_11:
        db 40,95,116,112,95,100,105,99,116,95,100,101,108,41,32,75,101,121,69,114,114,111,114,58,32,0
pyt_L_str_12:
        db 40,95,116,112,95,100,105,99,116,95,110,101,120,116,41,32,82,117,110,116,105,109,101,69,114,114,111,114,0
        align 8
pyt_L__const_tp_dict_r:
        dd 3
        db 28 dup 0
pyt_L_str_13:
        db 40,116,112,95,115,116,114,95,105,110,100,101,120,41,32,86,97,108,117,101,69,114,114,111,114,58,32,115,117,98,115,116,114,105,110,103,32,110,111,116,32,102,111,117,110,100,0
pyt_L_str_14:
        db 40,116,112,95,111,114,100,41,32,84,121,112,101,69,114,114,111,114,58,32,111,114,100,40,41,32,101,120,112,101,99,116,101,100,32,97,32,99,104,97,114,97,99,116,101,114,0
pyt_L_str_15:
        db 1 dup 0
pyt_L_str_17:
        db 32,0
pyt_L_str_18:
        db 10,0
pyt_L_str_19:
        db 40,116,112,95,99,111,112,121,41,32,84,121,112,101,69,114,114,111,114,58,32,63,0
pyt_L_str_20:
        db 40,116,112,95,97,115,115,101,114,116,41,32,65,115,115,101,114,116,105,111,110,69,114,114,111,114,0
pyt_L_str_21:
        db 73,79,69,114,114,111,114,58,32,99,97,110,110,111,116,32,111,112,101,110,32,37,115,0
pyt_L_str_22:
        db 73,79,69,114,114,111,114,58,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,0
pyt_L_str_23:
        db 73,79,69,114,114,111,114,58,32,99,97,110,110,111,116,32,114,101,97,100,32,37,115,0
pyt_L_str_24:
        db 73,79,69,114,114,111,114,58,32,99,97,110,110,111,116,32,99,114,101,97,116,101,32,37,115,0
pyt_L_str_25:
        db 73,79,69,114,114,111,114,58,32,99,97,110,110,111,116,32,119,114,105,116,101,32,37,115,0
pyt_L_str_26:
        db 73,79,69,114,114,111,114,58,32,99,97,110,110,111,116,32,115,116,97,116,32,37,115,0
pyt_L_str_27:
        db 115,116,114,105,110,103,0
pyt_L_str_28:
        db 108,105,115,116,0
pyt_L_str_29:
        db 100,105,99,116,0
pyt_L_str_30:
        db 110,117,109,98,101,114,0
pyt_L_str_31:
        db 102,110,99,0
pyt_L_str_32:
        db 109,101,116,104,111,100,0
pyt_L_str_33:
        db 40,105,115,95,116,121,112,101,41,32,84,121,112,101,69,114,114,111,114,58,32,63,0
pyt_L_str_34:
        db 40,116,112,95,102,108,111,97,116,41,32,84,121,112,101,69,114,114,111,114,58,32,63,0
pyt_L_str_35:
        db 40,116,112,95,108,111,111,107,117,112,41,32,82,117,110,116,105,109,101,69,114,114,111,114,58,32,109,97,120,105,109,117,109,32,108,111,111,107,117,112,32,100,101,112,116,104,32,101,120,99,101,101,100,101,100,0
pyt_L_str_36:
        db 95,95,105,110,105,116,95,95,0
pyt_L_str_37:
        db 111,98,106,101,99,116,0
pyt_L_str_38:
        db 40,116,112,95,100,101,108,101,116,101,41,32,84,121,112,101,69,114,114,111,114,58,32,63,0
pyt_L_str_40:
        db 60,100,105,99,116,32,48,120,37,112,62,0
pyt_L_str_41:
        db 60,108,105,115,116,32,48,120,37,112,62,0
pyt_L_str_42:
        db 78,111,110,101,0
pyt_L_str_43:
        db 60,100,97,116,97,32,48,120,37,112,62,0
pyt_L_str_44:
        db 60,102,110,99,32,48,120,37,112,62,0
pyt_L_str_45:
        db 60,63,62,0
pyt_L_str_46:
        db 40,116,112,95,104,97,115,41,32,84,121,112,101,69,114,114,111,114,58,32,105,116,101,114,97,98,108,101,32,97,114,103,117,109,101,110,116,32,114,101,113,117,105,114,101,100,0
pyt_L_str_48:
        db 40,116,112,95,100,101,108,41,32,84,121,112,101,69,114,114,111,114,58,32,111,98,106,101,99,116,32,100,111,101,115,32,110,111,116,32,115,117,112,112,111,114,116,32,105,116,101,109,32,100,101,108,101,116,105,111,110,0
pyt_L_str_49:
        db 40,116,112,95,105,116,101,114,41,32,84,121,112,101,69,114,114,111,114,58,32,105,116,101,114,97,116,105,111,110,32,111,118,101,114,32,110,111,110,45,115,101,113,117,101,110,99,101,0
pyt_L_str_50:
        db 95,95,103,101,116,95,95,0
pyt_L_str_52:
        db 97,112,112,101,110,100,0
pyt_L_str_53:
        db 105,110,100,101,120,0
pyt_L_str_54:
        db 115,111,114,116,0
pyt_L_str_55:
        db 101,120,116,101,110,100,0
pyt_L_str_56:
        db 42,0
pyt_L_str_57:
        db 106,111,105,110,0
pyt_L_str_58:
        db 115,112,108,105,116,0
pyt_L_str_59:
        db 115,116,114,105,112,0
pyt_L_str_60:
        db 114,101,112,108,97,99,101,0
pyt_L_str_61:
        db 40,116,112,95,103,101,116,41,32,84,121,112,101,69,114,114,111,114,58,32,105,110,100,105,99,101,115,32,109,117,115,116,32,98,101,32,110,117,109,98,101,114,115,0
pyt_L_str_62:
        db 40,116,112,95,103,101,116,41,32,84,121,112,101,69,114,114,111,114,58,32,63,0
pyt_L_str_63:
        db 95,95,115,101,116,95,95,0
pyt_L_str_65:
        db 40,116,112,95,115,101,116,41,32,84,121,112,101,69,114,114,111,114,58,32,111,98,106,101,99,116,32,100,111,101,115,32,110,111,116,32,115,117,112,112,111,114,116,32,105,116,101,109,32,97,115,115,105,103,110,109,101,110,116,0
pyt_L_str_66:
        db 40,116,112,95,97,100,100,41,32,84,121,112,101,69,114,114,111,114,58,32,63,0
pyt_L_str_67:
        db 40,116,112,95,109,117,108,41,32,84,121,112,101,69,114,114,111,114,58,32,63,0
pyt_L_str_68:
        db 40,116,112,95,108,101,110,41,32,84,121,112,101,69,114,114,111,114,58,32,108,101,110,40,41,32,111,102,32,117,110,115,105,122,101,100,32,111,98,106,101,99,116,0
pyt_L_str_69:
        db 40,116,112,95,99,109,112,41,32,84,121,112,101,69,114,114,111,114,58,32,63,0
pyt_L_str_70:
        db 40,116,112,95,98,105,116,119,105,115,101,95,97,110,100,41,32,84,121,112,101,69,114,114,111,114,58,32,117,110,115,117,112,112,111,114,116,101,100,32,111,112,101,114,97,110,100,32,116,121,112,101,40,115,41,0
pyt_L_str_71:
        db 40,116,112,95,98,105,116,119,105,115,101,95,111,114,41,32,84,121,112,101,69,114,114,111,114,58,32,117,110,115,117,112,112,111,114,116,101,100,32,111,112,101,114,97,110,100,32,116,121,112,101,40,115,41,0
pyt_L_str_72:
        db 40,116,112,95,98,105,116,119,105,115,101,95,120,111,114,41,32,84,121,112,101,69,114,114,111,114,58,32,117,110,115,117,112,112,111,114,116,101,100,32,111,112,101,114,97,110,100,32,116,121,112,101,40,115,41,0
pyt_L_str_73:
        db 40,116,112,95,109,111,100,41,32,84,121,112,101,69,114,114,111,114,58,32,117,110,115,117,112,112,111,114,116,101,100,32,111,112,101,114,97,110,100,32,116,121,112,101,40,115,41,0
pyt_L_str_74:
        db 40,116,112,95,108,115,104,41,32,84,121,112,101,69,114,114,111,114,58,32,117,110,115,117,112,112,111,114,116,101,100,32,111,112,101,114,97,110,100,32,116,121,112,101,40,115,41,0
pyt_L_str_75:
        db 40,116,112,95,114,115,104,41,32,84,121,112,101,69,114,114,111,114,58,32,117,110,115,117,112,112,111,114,116,101,100,32,111,112,101,114,97,110,100,32,116,121,112,101,40,115,41,0
pyt_L_str_76:
        db 40,116,112,95,115,117,98,41,32,84,121,112,101,69,114,114,111,114,58,32,117,110,115,117,112,112,111,114,116,101,100,32,111,112,101,114,97,110,100,32,116,121,112,101,40,115,41,0
pyt_L_str_77:
        db 40,116,112,95,100,105,118,41,32,84,121,112,101,69,114,114,111,114,58,32,117,110,115,117,112,112,111,114,116,101,100,32,111,112,101,114,97,110,100,32,116,121,112,101,40,115,41,0
pyt_L_str_78:
        db 40,116,112,95,112,111,119,41,32,84,121,112,101,69,114,114,111,114,58,32,117,110,115,117,112,112,111,114,116,101,100,32,111,112,101,114,97,110,100,32,116,121,112,101,40,115,41,0
pyt_L_str_79:
        db 40,116,112,95,98,105,116,119,105,115,101,95,110,111,116,41,32,84,121,112,101,69,114,114,111,114,58,32,117,110,115,117,112,112,111,114,116,101,100,32,111,112,101,114,97,110,100,32,116,121,112,101,0
pyt_L_str_80:
        db 77,79,68,85,76,69,83,0
pyt_L_str_81:
        db 66,85,73,76,84,73,78,83,0
pyt_L_str_82:
        db 118,101,114,115,105,111,110,0
pyt_L_str_83:
        db 116,105,110,121,112,121,32,49,46,50,43,83,86,78,0
pyt_L_str_84:
        db 115,121,115,0
pyt_L_str_86:
        db 63,0
pyt_L_str_87:
        db 40,116,112,95,102,114,97,109,101,41,32,82,117,110,116,105,109,101,69,114,114,111,114,58,32,115,116,97,99,107,32,111,118,101,114,102,108,111,119,0
pyt_L_str_88:
        db 10,69,120,99,101,112,116,105,111,110,58,10,0
pyt_L_str_89:
        db 70,105,108,101,32,34,0
pyt_L_str_90:
        db 34,44,32,0
pyt_L_str_91:
        db 108,105,110,101,32,37,100,44,32,105,110,32,0
pyt_L_str_92:
        db 10,32,0
pyt_L_str_93:
        db 95,95,110,101,119,95,95,0
pyt_L_str_94:
        db 95,95,99,97,108,108,95,95,0
pyt_L_str_95:
        db 40,116,112,95,99,97,108,108,41,32,84,121,112,101,69,114,114,111,114,58,32,111,98,106,101,99,116,32,105,115,32,110,111,116,32,99,97,108,108,97,98,108,101,0
pyt_L_str_96:
        db 68,69,66,85,71,58,0
pyt_L_str_97:
        db 40,116,112,95,115,116,101,112,41,32,82,117,110,116,105,109,101,69,114,114,111,114,58,32,105,110,118,97,108,105,100,32,105,110,115,116,114,117,99,116,105,111,110,0
pyt_L_str_98:
        db 46,116,112,99,0
pyt_L_str_99:
        db 112,121,50,98,99,0
pyt_L_str_100:
        db 105,109,112,111,114,116,95,102,110,97,109,101,0
pyt_L_str_101:
        db 95,95,110,97,109,101,95,95,0
pyt_L_str_102:
        db 95,95,99,111,100,101,95,95,0
pyt_L_str_103:
        db 95,95,100,105,99,116,95,95,0
pyt_L_str_104:
        db 112,114,105,110,116,0
pyt_L_str_105:
        db 114,97,110,103,101,0
pyt_L_str_106:
        db 109,105,110,0
pyt_L_str_107:
        db 109,97,120,0
pyt_L_str_108:
        db 98,105,110,100,0
pyt_L_str_109:
        db 99,111,112,121,0
pyt_L_str_110:
        db 105,109,112,111,114,116,0
pyt_L_str_111:
        db 108,101,110,0
pyt_L_str_112:
        db 97,115,115,101,114,116,0
pyt_L_str_113:
        db 115,116,114,0
pyt_L_str_114:
        db 102,108,111,97,116,0
pyt_L_str_115:
        db 114,97,119,95,105,110,112,117,116,0
pyt_L_str_116:
        db 105,115,116,121,112,101,0
pyt_L_str_117:
        db 99,104,114,0
pyt_L_str_118:
        db 115,97,118,101,0
pyt_L_str_119:
        db 108,111,97,100,0
pyt_L_str_120:
        db 102,112,97,99,107,0
pyt_L_str_121:
        db 97,98,115,0
pyt_L_str_122:
        db 105,110,116,0
pyt_L_str_123:
        db 101,120,101,99,0
pyt_L_str_124:
        db 101,120,105,115,116,115,0
pyt_L_str_125:
        db 109,116,105,109,101,0
pyt_L_str_126:
        db 114,111,117,110,100,0
pyt_L_str_127:
        db 111,114,100,0
pyt_L_str_128:
        db 109,101,114,103,101,0
pyt_L_str_129:
        db 103,101,116,114,97,119,0
pyt_L_str_130:
        db 115,101,116,109,101,116,97,0
pyt_L_str_131:
        db 103,101,116,109,101,116,97,0
pyt_L_str_132:
        db 98,111,111,108,0
        align 16
pyt_L__const_tp_builtins_b:
        dq pyt_L_str_104
        dq tp_print
        dq pyt_L_str_105
        dq tp_range
        dq pyt_L_str_106
        dq tp_min
        dq pyt_L_str_107
        dq tp_max
        dq pyt_L_str_108
        dq tp_bind
        dq pyt_L_str_109
        dq tp_copy
        dq pyt_L_str_110
        dq tp_import_
        dq pyt_L_str_111
        dq tp_len_
        dq pyt_L_str_112
        dq tp_assert
        dq pyt_L_str_113
        dq tp_str2
        dq pyt_L_str_114
        dq tp_float
        dq pyt_L_str_115
        dq read_line
        dq pyt_L_str_116
        dq tp_istype
        dq pyt_L_str_117
        dq tp_chr
        dq pyt_L_str_118
        dq tp_save
        dq pyt_L_str_119
        dq tp_load
        dq pyt_L_str_120
        dq tp_fpack
        dq pyt_L_str_121
        dq tp_abs
        dq pyt_L_str_122
        dq tp_int
        dq pyt_L_str_123
        dq tp_exec_
        dq pyt_L_str_124
        dq tp_exists
        dq pyt_L_str_125
        dq tp_mtime
        dq pyt_L_str_30
        dq tp_float
        dq pyt_L_str_126
        dq tp_round
        dq pyt_L_str_127
        dq tp_ord
        dq pyt_L_str_128
        dq tp_merge
        dq pyt_L_str_129
        dq tp_getraw
        dq pyt_L_str_130
        dq tp_setmeta
        dq pyt_L_str_131
        dq tp_getmeta
        dq pyt_L_str_132
        dq tp_builtins_bool
        db 16 dup 0
pyt_L_str_133:
        db 65,82,71,86,0
pyt_L_str_134:
        db 95,95,109,97,105,110,95,95,0
pyt_L_str_135:
        db 99,111,109,112,105,108,101,0
pyt_L_str_136:
        db 60,101,118,97,108,62,0
pyt_L_str_138:
        db 116,111,107,101,110,105,122,101,0
pyt_L_str_139:
        db 112,97,114,115,101,0
pyt_L_str_140:
        db 101,110,99,111,100,101,0
pyt_L_str_141:
        db 95,105,110,105,116,0
pyt_L_str_142:
        db 40,116,112,95,109,101,109,95,117,112,100,97,116,101,41,32,83,97,110,100,98,111,120,69,114,114,111,114,58,32,109,101,109,111,114,121,32,108,105,109,105,116,32,101,120,99,101,101,100,101,100,0
pyt_L_str_143:
        db 40,116,112,95,116,105,109,101,95,117,112,100,97,116,101,41,32,83,97,110,100,98,111,120,69,114,114,111,114,58,32,116,105,109,101,32,108,105,109,105,116,32,101,120,99,101,101,100,101,100,0
pyt_L_str_144:
        db 115,97,110,100,98,111,120,0
pyt_L_str_145:
        db 115,121,115,116,101,109,0
pyt_L_str_146:
        db 40,116,112,95,98,111,117,110,100,115,41,32,83,97,110,100,98,111,120,69,114,114,111,114,58,32,98,121,116,101,99,111,100,101,32,98,111,117,110,100,115,32,114,101,97,99,104,101,100,0
pyt_L_str_147:
        db 112,105,0
pyt_L_str_148:
        db 101,0
pyt_L_str_149:
        db 97,99,111,115,0
pyt_L_str_150:
        db 97,115,105,110,0
pyt_L_str_151:
        db 97,116,97,110,0
pyt_L_str_152:
        db 97,116,97,110,50,0
pyt_L_str_153:
        db 99,101,105,108,0
pyt_L_str_154:
        db 99,111,115,0
pyt_L_str_155:
        db 99,111,115,104,0
pyt_L_str_156:
        db 100,101,103,114,101,101,115,0
pyt_L_str_157:
        db 101,120,112,0
pyt_L_str_158:
        db 102,97,98,115,0
pyt_L_str_159:
        db 102,108,111,111,114,0
pyt_L_str_160:
        db 102,109,111,100,0
pyt_L_str_161:
        db 102,114,101,120,112,0
pyt_L_str_162:
        db 104,121,112,111,116,0
pyt_L_str_163:
        db 108,100,101,120,112,0
pyt_L_str_164:
        db 108,111,103,0
pyt_L_str_165:
        db 108,111,103,49,48,0
pyt_L_str_166:
        db 109,111,100,102,0
pyt_L_str_167:
        db 112,111,119,0
pyt_L_str_168:
        db 114,97,100,105,97,110,115,0
pyt_L_str_169:
        db 115,105,110,0
pyt_L_str_170:
        db 115,105,110,104,0
pyt_L_str_171:
        db 115,113,114,116,0
pyt_L_str_172:
        db 116,97,110,0
pyt_L_str_173:
        db 116,97,110,104,0
pyt_L_str_174:
        db 95,95,100,111,99,95,95,0
pyt_L_str_175:
        db 84,104,105,115,32,109,111,100,117,108,101,32,105,115,32,97,108,119,97,121,115,32,97,118,97,105,108,97,98,108,101,46,32,32,73,116,32,112,114,111,118,105,100,101,115,32,97,99,99,101,115,115,32,116,111,32,116,104,101,10,109,97,116,104,101,109,97,116,105,99,97,108,32,102,117,110,99,116,105,111,110,115,32,100,101,102,105,110,101,100,32,98,121,32,116,104,101,32,67,32,115,116,97,110,100,97,114,100,46,0
pyt_L_str_176:
        db 109,97,116,104,0
pyt_L_str_177:
        db 95,95,102,105,108,101,95,95,0
pyt_L_str_178:
        db 46,47,109,111,100,117,108,101,115,46,104,0
pyt_L_str_179:
        db 116,105,110,121,112,121,0
        align 16
pyt_L__const_tinypy_main_argv:
        dq pyt_L_str_179
        db 512 dup 0
pyt_L_str_180:
        db 84,105,110,121,80,121,32,49,46,50,32,102,111,114,32,75,111,108,105,98,114,105,79,83,54,52,10,85,115,97,103,101,58,32,116,105,110,121,112,121,32,115,99,114,105,112,116,46,112,121,32,91,97,114,103,117,109,101,110,116,115,93,10,0
pyt_L_str_181:
        db 84,111,111,32,109,97,110,121,32,97,114,103,117,109,101,110,116,115,10,0
pyt_L_str_182:
        db 85,110,99,108,111,115,101,100,32,113,117,111,116,101,10,0
pyt_L_str_183:
        db 107,54,52,0
pyt_L_str_184:
        db 115,99,114,105,112,116,95,100,105,114,0
        align 16
bootstrap:
        db 35,32,84,105,110,121,80,121,32,105,116,115,101,108,102,32,99,111,109,112,105,108,101,115,32,116,104,105,115,32,109,111,100,117,108,101,46,32,75,101,101,112,32,109,111,100,117,108,101,115,32,105,110,32,116,104,101,32,86,77,32,99,97,99,104,101,46,32,78,101,118,101,114,10,35,32,97,115,115,117,109,101,32,116,104,97,116,32,97,32,115,111,117,114,99,101,32,100,105,114,101,99,116,111,114,121,32,105,115,32,119,114,105,116,97,98,108,101,32,111,114,32,114,101,117,115,101,32,115,116,97,108,101,32,46,116,112,99,32,102,105,108,101,115,46,10,105,109,112,111,114,116,32,112,121,50,98,99,10,100,101,102,32,105,109,112,111,114,116,95,115,111,117,114,99,101,40,110,97,109,101,41,58,10,32,32,32,32,105,102,32,110,97,109,101,32,105,110,32,77,79,68,85,76,69,83,58,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,77,79,68,85,76,69,83,91,110,97,109,101,93,10,32,32,32,32,112,97,116,104,32,61,32,115,99,114,105,112,116,95,100,105,114,32,43,32,110,97,109,101,32,43,32,39,46,112,121,39,10,32,32,32,32,105,102,32,110,111,116,32,101,120,105,115,116,115,40,112,97,116,104,41,58,10,32,32,32,32,32,32,32,32,112,97,116,104,32,61,32,110,97,109,101,32,43,32,39,46,112,121,39,10,32,32,32,32,114,101,116,117,114,110,32,112,121,50,98,99,46,105,109,112,111,114,116,95,102,110,97,109,101,40,112,97,116,104,44,32,110,97,109,101,41,10,10,66,85,73,76,84,73,78,83,91,39,105,109,112,111,114,116,39,93,32,61,32,105,109,112,111,114,116,95,115,111,117,114,99,101,10,10,35,32,84,104,101,32,111,114,105,103,105,110,97,108,32,115,116,100,95,109,111,100,117,108,101,115,47,102,105,108,101,47,102,115,46,99,32,105,115,115,117,101,115,32,105,110,116,32,48,120,52,48,46,32,82,101,99,114,101,97,116,101,32,105,116,115,32,102,105,108,101,10,35,32,111,98,106,101,99,116,115,32,111,118,101,114,32,116,104,101,32,86,77,39,115,32,110,97,116,105,118,101,32,108,111,97,100,47,115,97,118,101,32,98,117,105,108,116,105,110,115,32,119,105,116,104,32,98,105,110,97,114,121,45,115,97,102,101,32,115,116,114,105,110,103,115,46,10,99,108,97,115,115,32,70,105,108,101,58,10,32,32,32,32,100,101,102,32,95,95,105,110,105,116,95,95,40,115,101,108,102,44,32,110,97,109,101,44,32,109,111,100,101,41,58,10,32,32,32,32,32,32,32,32,115,101,108,102,46,110,97,109,101,32,61,32,110,97,109,101,10,32,32,32,32,32,32,32,32,115,101,108,102,46,109,111,100,101,32,61,32,109,111,100,101,10,32,32,32,32,32,32,32,32,115,101,108,102,46,112,111,115,32,61,32,48,10,32,32,32,32,32,32,32,32,115,101,108,102,46,99,108,111,115,101,100,32,61,32,48,10,32,32,32,32,32,32,32,32,105,102,32,109,111,100,101,32,61,61,32,39,119,39,32,111,114,32,109,111,100,101,32,61,61,32,39,119,98,39,58,10,32,32,32,32,32,32,32,32,32,32,32,32,115,97,118,101,40,110,97,109,101,44,32,39,39,41,10,32,32,32,32,32,32,32,32,101,108,105,102,32,109,111,100,101,32,61,61,32,39,97,39,32,111,114,32,109,111,100,101,32,61,61,32,39,97,98,39,58,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,110,111,116,32,101,120,105,115,116,115,40,110,97,109,101,41,58,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,115,97,118,101,40,110,97,109,101,44,32,39,39,41,10,32,32,32,32,32,32,32,32,32,32,32,32,115,101,108,102,46,112,111,115,32,61,32,108,101,110,40,108,111,97,100,40,110,97,109,101,41,41,10,32,32,32,32,32,32,32,32,101,108,105,102,32,109,111,100,101,32,33,61,32,39,114,39,32,97,110,100,32,109,111,100,101,32,33,61,32,39,114,98,39,58,10,32,32,32,32,32,32,32,32,32,32,32,32,114,97,105,115,101,32,39,73,79,69,114,114,111,114,58,32,105,110,118,97,108,105,100,32,102,105,108,101,32,109,111,100,101,39,10,32,32,32,32,32,32,32,32,115,101,108,102,46,115,105,122,101,32,61,32,108,101,110,40,108,111,97,100,40,110,97,109,101,41,41,10,32,32,32,32,100,101,102,32,99,108,111,115,101,40,115,101,108,102,41,58,10,32,32,32,32,32,32,32,32,115,101,108,102,46,99,108,111,115,101,100,32,61,32,49,10,32,32,32,32,100,101,102,32,114,101,97,100,40,115,101,108,102,44,32,110,61,45,49,41,58,10,32,32,32,32,32,32,32,32,105,102,32,115,101,108,102,46,99,108,111,115,101,100,32,111,114,32,115,101,108,102,46,109,111,100,101,91,48,93,32,33,61,32,39,114,39,58,10,32,32,32,32,32,32,32,32,32,32,32,32,114,97,105,115,101,32,39,73,79,69,114,114,111,114,58,32,102,105,108,101,32,110,111,116,32,111,112,101,110,32,102,111,114,32,114,101,97,100,105,110,103,39,10,32,32,32,32,32,32,32,32,116,101,120,116,32,61,32,108,111,97,100,40,115,101,108,102,46,110,97,109,101,41,10,32,32,32,32,32,32,32,32,105,102,32,110,32,60,32,48,58,10,32,32,32,32,32,32,32,32,32,32,32,32,110,32,61,32,108,101,110,40,116,101,120,116,41,10,32,32,32,32,32,32,32,32,112,97,114,116,32,61,32,116,101,120,116,91,115,101,108,102,46,112,111,115,58,115,101,108,102,46,112,111,115,43,110,93,10,32,32,32,32,32,32,32,32,115,101,108,102,46,112,111,115,32,43,61,32,108,101,110,40,112,97,114,116,41,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,112,97,114,116,10,32,32,32,32,100,101,102,32,119,114,105,116,101,40,115,101,108,102,44,32,116,101,120,116,41,58,10,32,32,32,32,32,32,32,32,105,102,32,115,101,108,102,46,99,108,111,115,101,100,32,111,114,32,115,101,108,102,46,109,111,100,101,91,48,93,32,61,61,32,39,114,39,58,10,32,32,32,32,32,32,32,32,32,32,32,32,114,97,105,115,101,32,39,73,79,69,114,114,111,114,58,32,102,105,108,101,32,110,111,116,32,111,112,101,110,32,102,111,114,32,119,114,105,116,105,110,103,39,10,32,32,32,32,32,32,32,32,100,97,116,97,32,61,32,108,111,97,100,40,115,101,108,102,46,110,97,109,101,41,10,32,32,32,32,32,32,32,32,115,97,118,101,40,115,101,108,102,46,110,97,109,101,44,32,100,97,116,97,32,43,32,116,101,120,116,41,10,32,32,32,32,32,32,32,32,115,101,108,102,46,115,105,122,101,32,61,32,108,101,110,40,100,97,116,97,41,32,43,32,108,101,110,40,116,101,120,116,41,10,32,32,32,32,32,32,32,32,115,101,108,102,46,112,111,115,32,61,32,115,101,108,102,46,115,105,122,101,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,108,101,110,40,116,101,120,116,41,10,10,100,101,102,32,111,112,101,110,95,102,105,108,101,40,110,97,109,101,44,32,109,111,100,101,61,39,114,39,41,58,10,32,32,32,32,114,101,116,117,114,110,32,70,105,108,101,40,110,97,109,101,44,32,109,111,100,101,41,10,77,79,68,85,76,69,83,91,39,102,105,108,101,39,93,32,61,32,123,39,111,112,101,110,39,58,111,112,101,110,95,102,105,108,101,125,10,10,35,32,80,117,98,108,105,99,32,98,105,116,119,105,115,101,32,65,80,73,32,117,115,101,115,32,117,110,115,105,103,110,101,100,32,51,50,45,98,105,116,32,118,97,108,117,101,115,32,101,118,101,110,32,111,110,32,97,32,54,52,45,98,105,116,32,104,111,115,116,46,10,100,101,102,32,98,105,116,95,97,100,100,40,120,44,32,121,41,58,10,32,32,32,32,114,101,116,117,114,110,32,40,120,32,124,32,121,41,32,38,32,52,50,57,52,57,54,55,50,57,53,10,10,100,101,102,32,98,105,116,95,109,117,108,40,120,44,32,121,41,58,10,32,32,32,32,114,101,116,117,114,110,32,40,120,32,38,32,121,41,32,38,32,52,50,57,52,57,54,55,50,57,53,10,10,77,79,68,85,76,69,83,91,39,98,105,116,119,105,115,101,39,93,32,61,32,123,39,95,95,110,97,109,101,95,95,39,58,39,98,105,116,119,105,115,101,39,44,32,39,97,100,100,39,58,98,105,116,95,97,100,100,44,32,39,109,117,108,39,58,98,105,116,95,109,117,108,125,10,0
        align 8
pyt_L__const_tp_number_val:
        dd 1
        db 28 dup 0
pyt_L_str_185:
        db 40,116,112,95,116,121,112,101,41,32,84,121,112,101,69,114,114,111,114,58,32,117,110,101,120,112,101,99,116,101,100,32,116,121,112,101,0
pyt_L_str_186:
        db 73,79,69,114,114,111,114,58,32,105,110,118,97,108,105,100,32,112,97,116,104,0
pyt_L_str_187:
        db 73,79,69,114,114,111,114,58,32,112,97,116,104,32,99,111,110,116,97,105,110,115,32,78,85,76,0
pyt_L_str_188:
        db 110,97,110,0
pyt_L_str_189:
        db 45,105,110,102,0
pyt_L_str_190:
        db 105,110,102,0
pyt_L_str_191:
        db 37,115,37,108,100,46,37,48,54,108,100,101,43,37,100,0
pyt_L_str_192:
        db 45,0
pyt_L_str_193:
        db 37,115,37,108,100,0
pyt_L_str_194:
        db 37,115,37,108,100,46,37,48,54,108,100,0
pyt_L_str_195:
        db 84,105,110,121,80,121,58,32,111,117,116,32,111,102,32,109,101,109,111,114,121,10,0
pyt_L_str_196:
        db 90,101,114,111,68,105,118,105,115,105,111,110,69,114,114,111,114,0
pyt_L_str_197:
        db 37,115,40,120,41,58,32,111,117,116,32,111,102,32,114,97,110,103,101,0
pyt_L__func___math_acos:
        db 109,97,116,104,95,97,99,111,115,0
pyt_L__func___math_asin:
        db 109,97,116,104,95,97,115,105,110,0
pyt_L__func___math_atan:
        db 109,97,116,104,95,97,116,97,110,0
pyt_L_str_198:
        db 37,115,40,120,44,32,121,41,58,32,111,117,116,32,111,102,32,114,97,110,103,101,0
pyt_L__func___math_atan2:
        db 109,97,116,104,95,97,116,97,110,50,0
pyt_L__func___math_ceil:
        db 109,97,116,104,95,99,101,105,108,0
pyt_L__func___math_cos:
        db 109,97,116,104,95,99,111,115,0
pyt_L__func___math_cosh:
        db 109,97,116,104,95,99,111,115,104,0
pyt_L__func___math_degrees:
        db 109,97,116,104,95,100,101,103,114,101,101,115,0
pyt_L__func___math_exp:
        db 109,97,116,104,95,101,120,112,0
pyt_L__func___math_fabs:
        db 109,97,116,104,95,102,97,98,115,0
pyt_L__func___math_floor:
        db 109,97,116,104,95,102,108,111,111,114,0
pyt_L__func___math_fmod:
        db 109,97,116,104,95,102,109,111,100,0
pyt_L_str_199:
        db 37,115,40,120,41,58,32,120,61,37,102,44,32,111,117,116,32,111,102,32,114,97,110,103,101,0
pyt_L__func___math_frexp:
        db 109,97,116,104,95,102,114,101,120,112,0
pyt_L__func___math_hypot:
        db 109,97,116,104,95,104,121,112,111,116,0
pyt_L__func___math_ldexp:
        db 109,97,116,104,95,108,100,101,120,112,0
pyt_L_str_200:
        db 37,115,40,120,44,32,91,98,97,115,101,93,41,58,32,98,97,115,101,32,105,110,118,97,108,105,100,0
pyt_L__func___math_log:
        db 109,97,116,104,95,108,111,103,0
pyt_L__func___math_log10:
        db 109,97,116,104,95,108,111,103,49,48,0
pyt_L__func___math_modf:
        db 109,97,116,104,95,109,111,100,102,0
pyt_L__func___math_pow:
        db 109,97,116,104,95,112,111,119,0
pyt_L__func___math_radians:
        db 109,97,116,104,95,114,97,100,105,97,110,115,0
pyt_L__func___math_sin:
        db 109,97,116,104,95,115,105,110,0
pyt_L__func___math_sinh:
        db 109,97,116,104,95,115,105,110,104,0
pyt_L__func___math_sqrt:
        db 109,97,116,104,95,115,113,114,116,0
pyt_L__func___math_tan:
        db 109,97,116,104,95,116,97,110,0
pyt_L__func___math_tanh:
        db 109,97,116,104,95,116,97,110,104,0
align 16
pyt_initial:
pyt_initial_end:
align 8
pyt_constructors:
pyt_constructors_end:
virtual at tool_bss
        align 16
bins:
        rb 192
        align 4
localtime.tm:
        rb 24
        align 8
tp_None:
        rb 32
        align 8
math_pi:
        rb 32
        align 8
math_e:
        rb 32
        align 16
tinypy_main.cmd:
        rb 4096
        align 16
tinypy_main.directory:
        rb 4096
align 16
pyt_rw:
        rb pyt_initial_end - pyt_initial
end virtual
align 8
tp_tokenize:
        db 44,67,0,0,30,4,0,1,99,108,97,115,115,32,84,111,107,101,110,58,0,0,0,0,12,0,0,16,99,111,114,101
        db 47,116,111,107,101,110,105,122,101,46,112,121,0,0,0,0,33,0,0,0,12,0,0,1,63,0,0,0,34,0,0,0
        db 26,0,0,0,12,1,0,5,84,111,107,101,110,0,0,0,14,1,0,0,12,3,0,7,115,101,116,109,101,116,97,0
        db 13,2,3,0,15,3,0,0,12,5,0,6,111,98,106,101,99,116,0,0,13,4,5,0,31,1,3,2,19,1,2,1
        db 16,1,0,91,44,11,0,0,30,17,0,2,32,32,32,32,100,101,102,32,95,95,105,110,105,116,95,95,40,115,101,108
        db 102,44,112,111,115,61,40,48,44,48,41,44,116,121,112,101,61,39,115,121,109,98,111,108,39,44,118,97,108,61,78,111
        db 110,101,44,105,116,101,109,115,61,78,111,110,101,41,58,0,12,1,0,16,99,111,114,101,47,116,111,107,101,110,105,122
        db 101,46,112,121,0,0,0,0,33,1,0,0,12,1,0,8,95,95,105,110,105,116,95,95,0,0,0,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,11,3,0,0,0,0,0,0,0,0,0,0,11,4,0,0,0,0,0,0,0,0,0,0
        db 27,2,3,2,28,3,0,0,32,2,0,3,12,3,0,6,115,121,109,98,111,108,0,0,28,4,0,0,32,3,0,4
        db 28,4,0,0,28,5,0,0,32,4,0,5,28,5,0,0,28,6,0,0,32,5,0,6,30,17,0,3,32,32,32,32
        db 32,32,32,32,115,101,108,102,46,112,111,115,44,115,101,108,102,46,116,121,112,101,44,115,101,108,102,46,118,97,108,44
        db 115,101,108,102,46,105,116,101,109,115,61,112,111,115,44,116,121,112,101,44,118,97,108,44,105,116,101,109,115,0,0,0
        db 15,6,2,0,15,7,3,0,15,8,4,0,15,9,5,0,12,10,0,3,112,111,115,0,10,1,10,6,12,6,0,4
        db 116,121,112,101,0,0,0,0,10,1,6,7,12,6,0,3,118,97,108,0,10,1,6,8,12,6,0,5,105,116,101,109
        db 115,0,0,0,10,1,6,9,0,0,0,0,12,2,0,8,95,95,105,110,105,116,95,95,0,0,0,0,10,0,2,1
        db 30,6,0,5,100,101,102,32,117,95,101,114,114,111,114,40,99,116,120,44,115,44,105,41,58,0,0,0,16,0,0,177
        db 44,12,0,0,30,6,0,5,100,101,102,32,117,95,101,114,114,111,114,40,99,116,120,44,115,44,105,41,58,0,0,0
        db 12,1,0,16,99,111,114,101,47,116,111,107,101,110,105,122,101,46,112,121,0,0,0,0,33,1,0,0,12,1,0,7
        db 117,95,101,114,114,111,114,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,28,4,0,0
        db 9,3,0,4,30,3,0,6,32,32,32,32,121,44,120,32,61,32,105,0,11,6,0,0,0,0,0,0,0,0,0,0
        db 9,5,3,6,15,4,5,0,11,7,0,0,0,0,0,0,0,0,240,63,9,6,3,7,15,5,6,0,30,8,0,7
        db 32,32,32,32,108,105,110,101,32,61,32,115,46,115,112,108,105,116,40,39,92,110,39,41,91,121,45,49,93,0,0,0
        db 12,8,0,5,115,112,108,105,116,0,0,0,9,7,2,8,12,8,0,1,10,0,0,0,31,6,8,1,19,6,7,6
        db 11,8,0,0,0,0,0,0,0,0,240,63,2,7,4,8,9,6,6,7,15,3,6,0,30,3,0,8,32,32,32,32
        db 112,32,61,32,39,39,0,0,12,7,0,0,0,0,0,0,15,6,7,0,30,6,0,9,32,32,32,32,105,102,32,121
        db 32,60,32,49,48,58,32,112,32,43,61,32,39,32,39,0,11,8,0,0,0,0,0,0,0,0,36,64,25,7,4,8
        db 21,7,0,0,18,0,0,6,12,8,0,1,32,0,0,0,1,7,6,8,15,6,7,0,18,0,0,1,30,7,0,10
        db 32,32,32,32,105,102,32,121,32,60,32,49,48,48,58,32,112,32,43,61,32,39,32,32,39,0,0,0,11,8,0,0
        db 0,0,0,0,0,0,89,64,25,7,4,8,21,7,0,0,18,0,0,6,12,8,0,2,32,32,0,0,1,7,6,8
        db 15,6,7,0,18,0,0,1,30,10,0,11,32,32,32,32,114,32,61,32,112,32,43,32,115,116,114,40,121,41,32,43
        db 32,34,58,32,34,32,43,32,108,105,110,101,32,43,32,34,92,110,34,0,12,11,0,3,115,116,114,0,13,10,11,0
        db 15,11,4,0,31,9,11,1,19,9,10,9,1,8,6,9,12,9,0,2,58,32,0,0,1,8,8,9,1,8,8,3
        db 12,9,0,1,10,0,0,0,1,8,8,9,15,7,8,0,30,9,0,12,32,32,32,32,114,32,43,61,32,34,32,32
        db 32,32,32,34,43,34,32,34,42,120,43,34,94,34,32,43,39,92,110,39,0,0,0,0,12,9,0,5,32,32,32,32
        db 32,0,0,0,12,10,0,1,32,0,0,0,3,10,10,5,1,9,9,10,12,10,0,1,94,0,0,0,1,9,9,10
        db 12,10,0,1,10,0,0,0,1,9,9,10,1,8,7,9,15,7,8,0,30,8,0,13,32,32,32,32,114,97,105,115
        db 101,32,39,101,114,114,111,114,58,32,39,43,99,116,120,43,39,92,110,39,43,114,0,0,12,8,0,7,101,114,114,111
        db 114,58,32,0,1,8,8,1,12,9,0,1,10,0,0,0,1,8,8,9,1,8,8,7,37,8,0,0,0,0,0,0
        db 12,2,0,7,117,95,101,114,114,111,114,0,14,2,0,0,30,11,0,15,73,83,89,77,66,79,76,83,32,61,32,39
        db 96,45,61,91,93,59,44,46,47,126,33,64,36,37,94,38,42,40,41,43,123,125,58,60,62,63,124,39,0,0,0,0
        db 12,2,0,8,73,83,89,77,66,79,76,83,0,0,0,0,12,3,0,27,96,45,61,91,93,59,44,46,47,126,33,64
        db 36,37,94,38,42,40,41,43,123,125,58,60,62,63,124,0,14,2,3,0,30,3,0,16,83,89,77,66,79,76,83,32
        db 61,32,91,0,12,2,0,7,83,89,77,66,79,76,83,0,30,19,0,17,32,32,32,32,39,100,101,102,39,44,39,99
        db 108,97,115,115,39,44,39,121,105,101,108,100,39,44,39,114,101,116,117,114,110,39,44,39,112,97,115,115,39,44,39,97
        db 110,100,39,44,39,111,114,39,44,39,110,111,116,39,44,39,105,110,39,44,39,105,109,112,111,114,116,39,44,0,0,0
        db 12,4,0,3,100,101,102,0,12,5,0,5,99,108,97,115,115,0,0,0,12,6,0,5,121,105,101,108,100,0,0,0
        db 12,7,0,6,114,101,116,117,114,110,0,0,12,8,0,4,112,97,115,115,0,0,0,0,12,9,0,3,97,110,100,0
        db 12,10,0,2,111,114,0,0,12,11,0,3,110,111,116,0,12,12,0,2,105,110,0,0,12,13,0,6,105,109,112,111
        db 114,116,0,0,30,17,0,18,32,32,32,32,39,105,115,39,44,39,119,104,105,108,101,39,44,39,98,114,101,97,107,39
        db 44,39,102,111,114,39,44,39,99,111,110,116,105,110,117,101,39,44,39,105,102,39,44,39,101,108,115,101,39,44,39,101
        db 108,105,102,39,44,39,116,114,121,39,44,0,12,14,0,2,105,115,0,0,12,15,0,5,119,104,105,108,101,0,0,0
        db 12,16,0,5,98,114,101,97,107,0,0,0,12,17,0,3,102,111,114,0,12,18,0,8,99,111,110,116,105,110,117,101
        db 0,0,0,0,12,19,0,2,105,102,0,0,12,20,0,4,101,108,115,101,0,0,0,0,12,21,0,4,101,108,105,102
        db 0,0,0,0,12,22,0,3,116,114,121,0,30,17,0,19,32,32,32,32,39,101,120,99,101,112,116,39,44,39,114,97
        db 105,115,101,39,44,39,84,114,117,101,39,44,39,70,97,108,115,101,39,44,39,78,111,110,101,39,44,39,103,108,111,98
        db 97,108,39,44,39,100,101,108,39,44,39,102,114,111,109,39,44,0,0,0,12,23,0,6,101,120,99,101,112,116,0,0
        db 12,24,0,5,114,97,105,115,101,0,0,0,12,25,0,4,84,114,117,101,0,0,0,0,12,26,0,5,70,97,108,115
        db 101,0,0,0,12,27,0,4,78,111,110,101,0,0,0,0,12,28,0,6,103,108,111,98,97,108,0,0,12,29,0,3
        db 100,101,108,0,12,30,0,4,102,114,111,109,0,0,0,0,30,10,0,20,32,32,32,32,39,45,39,44,39,43,39,44
        db 39,42,39,44,39,42,42,39,44,39,47,39,44,39,37,39,44,39,60,60,39,44,39,62,62,39,44,0,12,31,0,1
        db 45,0,0,0,12,32,0,1,43,0,0,0,12,33,0,1,42,0,0,0,12,34,0,2,42,42,0,0,12,35,0,1
        db 47,0,0,0,12,36,0,1,37,0,0,0,12,37,0,2,60,60,0,0,12,38,0,2,62,62,0,0,30,17,0,21
        db 32,32,32,32,39,45,61,39,44,39,43,61,39,44,39,42,61,39,44,39,47,61,39,44,39,61,39,44,39,61,61,39
        db 44,39,33,61,39,44,39,60,39,44,39,62,39,44,32,39,124,61,39,44,32,39,38,61,39,44,32,39,94,61,39,44
        db 0,0,0,0,12,39,0,2,45,61,0,0,12,40,0,2,43,61,0,0,12,41,0,2,42,61,0,0,12,42,0,2
        db 47,61,0,0,12,43,0,1,61,0,0,0,12,44,0,2,61,61,0,0,12,45,0,2,33,61,0,0,12,46,0,1
        db 60,0,0,0,12,47,0,1,62,0,0,0,12,48,0,2,124,61,0,0,12,49,0,2,38,61,0,0,12,50,0,2
        db 94,61,0,0,30,18,0,22,32,32,32,32,39,60,61,39,44,39,62,61,39,44,39,91,39,44,39,93,39,44,39,123
        db 39,44,39,125,39,44,39,40,39,44,39,41,39,44,39,46,39,44,39,58,39,44,39,44,39,44,39,59,39,44,39,38
        db 39,44,39,124,39,44,39,33,39,44,32,39,94,39,0,0,12,51,0,2,60,61,0,0,12,52,0,2,62,61,0,0
        db 12,53,0,1,91,0,0,0,12,54,0,1,93,0,0,0,12,55,0,1,123,0,0,0,12,56,0,1,125,0,0,0
        db 12,57,0,1,40,0,0,0,12,58,0,1,41,0,0,0,12,59,0,1,46,0,0,0,12,60,0,1,58,0,0,0
        db 12,61,0,1,44,0,0,0,12,62,0,1,59,0,0,0,12,63,0,1,38,0,0,0,12,64,0,1,124,0,0,0
        db 12,65,0,1,33,0,0,0,12,66,0,1,94,0,0,0,27,3,4,63,14,2,3,0,30,11,0,24,66,95,66,69
        db 71,73,78,44,66,95,69,78,68,32,61,32,91,39,91,39,44,39,40,39,44,39,123,39,93,44,91,39,93,39,44,39
        db 41,39,44,39,125,39,93,0,12,4,0,1,91,0,0,0,12,5,0,1,40,0,0,0,12,6,0,1,123,0,0,0
        db 27,3,4,3,15,2,3,0,12,5,0,1,93,0,0,0,12,6,0,1,41,0,0,0,12,7,0,1,125,0,0,0
        db 27,4,5,3,15,3,4,0,12,4,0,7,66,95,66,69,71,73,78,0,14,4,2,0,12,2,0,5,66,95,69,78
        db 68,0,0,0,14,2,3,0,30,4,0,26,99,108,97,115,115,32,84,68,97,116,97,58,0,0,0,0,26,2,0,0
        db 12,3,0,5,84,68,97,116,97,0,0,0,14,3,2,0,12,5,0,7,115,101,116,109,101,116,97,0,13,4,5,0
        db 15,5,2,0,12,7,0,6,111,98,106,101,99,116,0,0,13,6,7,0,31,3,5,2,19,3,4,3,16,3,0,93
        db 44,6,0,0,30,6,0,27,32,32,32,32,100,101,102,32,95,95,105,110,105,116,95,95,40,115,101,108,102,41,58,0
        db 12,1,0,16,99,111,114,101,47,116,111,107,101,110,105,122,101,46,112,121,0,0,0,0,33,1,0,0,12,1,0,8
        db 95,95,105,110,105,116,95,95,0,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,11,0,28,32,32,32,32
        db 32,32,32,32,115,101,108,102,46,121,44,115,101,108,102,46,121,105,44,115,101,108,102,46,110,108,32,61,32,49,44,48
        db 44,84,114,117,101,0,0,0,11,3,0,0,0,0,0,0,0,0,240,63,15,2,3,0,11,4,0,0,0,0,0,0
        db 0,0,0,0,15,3,4,0,11,5,0,0,0,0,0,0,0,0,240,63,15,4,5,0,12,5,0,1,121,0,0,0
        db 10,1,5,2,12,2,0,2,121,105,0,0,10,1,2,3,12,2,0,2,110,108,0,0,10,1,2,4,30,13,0,29
        db 32,32,32,32,32,32,32,32,115,101,108,102,46,114,101,115,44,115,101,108,102,46,105,110,100,101,110,116,44,115,101,108
        db 102,46,98,114,97,99,101,115,32,61,32,91,93,44,91,48,93,44,48,0,27,3,0,0,15,2,3,0,11,5,0,0
        db 0,0,0,0,0,0,0,0,27,4,5,1,15,3,4,0,11,5,0,0,0,0,0,0,0,0,0,0,15,4,5,0
        db 12,5,0,3,114,101,115,0,10,1,5,2,12,2,0,6,105,110,100,101,110,116,0,0,10,1,2,3,12,2,0,6
        db 98,114,97,99,101,115,0,0,10,1,2,4,0,0,0,0,12,4,0,8,95,95,105,110,105,116,95,95,0,0,0,0
        db 10,2,4,3,16,4,0,55,44,12,0,0,30,15,0,30,32,32,32,32,100,101,102,32,97,100,100,40,115,101,108,102
        db 44,116,44,118,41,58,32,115,101,108,102,46,114,101,115,46,97,112,112,101,110,100,40,84,111,107,101,110,40,115,101,108
        db 102,46,102,44,116,44,118,41,41,0,0,0,12,1,0,16,99,111,114,101,47,116,111,107,101,110,105,122,101,46,112,121
        db 0,0,0,0,33,1,0,0,12,1,0,3,97,100,100,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0
        db 9,2,0,3,28,4,0,0,9,3,0,4,12,6,0,3,114,101,115,0,9,5,1,6,12,6,0,6,97,112,112,101
        db 110,100,0,0,9,5,5,6,12,8,0,5,84,111,107,101,110,0,0,0,13,7,8,0,12,11,0,1,102,0,0,0
        db 9,8,1,11,15,9,2,0,15,10,3,0,31,6,8,3,19,6,7,6,31,4,6,1,19,4,5,4,0,0,0,0
        db 12,5,0,3,97,100,100,0,10,2,5,4,30,4,0,32,100,101,102,32,99,108,101,97,110,40,115,41,58,0,0,0
        db 16,2,0,67,44,6,0,0,30,4,0,32,100,101,102,32,99,108,101,97,110,40,115,41,58,0,0,0,12,1,0,16
        db 99,111,114,101,47,116,111,107,101,110,105,122,101,46,112,121,0,0,0,0,33,1,0,0,12,1,0,5,99,108,101,97
        db 110,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,8,0,33,32,32,32,32,115,32,61,32,115,46,114,101
        db 112,108,97,99,101,40,39,92,114,92,110,39,44,39,92,110,39,41,0,0,12,4,0,7,114,101,112,108,97,99,101,0
        db 9,3,1,4,12,4,0,2,13,10,0,0,12,5,0,1,10,0,0,0,31,2,4,2,19,2,3,2,15,1,2,0
        db 30,8,0,34,32,32,32,32,115,32,61,32,115,46,114,101,112,108,97,99,101,40,39,92,114,39,44,39,92,110,39,41
        db 0,0,0,0,12,4,0,7,114,101,112,108,97,99,101,0,9,3,1,4,12,4,0,1,13,0,0,0,12,5,0,1
        db 10,0,0,0,31,2,4,2,19,2,3,2,15,1,2,0,30,4,0,35,32,32,32,32,114,101,116,117,114,110,32,115
        db 0,0,0,0,20,1,0,0,0,0,0,0,12,5,0,5,99,108,101,97,110,0,0,0,14,5,2,0,30,5,0,37
        db 100,101,102,32,116,111,107,101,110,105,122,101,40,115,41,58,0,0,0,0,16,5,0,126,44,10,0,0,30,5,0,37
        db 100,101,102,32,116,111,107,101,110,105,122,101,40,115,41,58,0,0,0,0,12,1,0,16,99,111,114,101,47,116,111,107
        db 101,110,105,122,101,46,112,121,0,0,0,0,33,1,0,0,12,1,0,8,116,111,107,101,110,105,122,101,0,0,0,0
        db 34,1,0,0,28,2,0,0,9,1,0,2,30,4,0,38,32,32,32,32,103,108,111,98,97,108,32,84,0,0,0,0
        db 30,5,0,39,32,32,32,32,115,32,61,32,99,108,101,97,110,40,115,41,0,0,0,0,12,4,0,5,99,108,101,97
        db 110,0,0,0,13,3,4,0,15,4,1,0,31,2,4,1,19,2,3,2,15,1,2,0,30,8,0,40,32,32,32,32
        db 84,44,105,44,108,32,61,32,84,68,97,116,97,40,41,44,48,44,108,101,110,40,115,41,0,0,0,0,12,5,0,5
        db 84,68,97,116,97,0,0,0,13,4,5,0,31,3,0,0,19,3,4,3,15,2,3,0,11,4,0,0,0,0,0,0
        db 0,0,0,0,15,3,4,0,12,7,0,3,108,101,110,0,13,6,7,0,15,7,1,0,31,5,7,1,19,5,6,5
        db 15,4,5,0,12,5,0,1,84,0,0,0,14,5,2,0,15,2,3,0,15,3,4,0,30,9,0,41,32,32,32,32
        db 116,114,121,58,32,114,101,116,117,114,110,32,100,111,95,116,111,107,101,110,105,122,101,40,115,44,105,44,108,41,0,0
        db 38,0,0,14,12,6,0,11,100,111,95,116,111,107,101,110,105,122,101,0,13,5,6,0,15,6,1,0,15,7,2,0
        db 15,8,3,0,31,4,6,3,19,4,5,4,20,4,0,0,38,0,0,0,18,0,0,29,30,10,0,42,32,32,32,32
        db 101,120,99,101,112,116,58,32,117,95,101,114,114,111,114,40,39,116,111,107,101,110,105,122,101,39,44,115,44,84,46,102
        db 41,0,0,0,12,6,0,7,117,95,101,114,114,111,114,0,13,5,6,0,12,6,0,8,116,111,107,101,110,105,122,101
        db 0,0,0,0,15,7,1,0,12,9,0,1,84,0,0,0,13,8,9,0,12,9,0,1,102,0,0,0,9,8,8,9
        db 31,4,6,3,19,4,5,4,0,0,0,0,12,6,0,8,116,111,107,101,110,105,122,101,0,0,0,0,14,6,5,0
        db 30,6,0,44,100,101,102,32,100,111,95,116,111,107,101,110,105,122,101,40,115,44,105,44,108,41,58,0,16,6,2,57
        db 44,11,0,0,30,6,0,44,100,101,102,32,100,111,95,116,111,107,101,110,105,122,101,40,115,44,105,44,108,41,58,0
        db 12,1,0,16,99,111,114,101,47,116,111,107,101,110,105,122,101,46,112,121,0,0,0,0,33,1,0,0,12,1,0,11
        db 100,111,95,116,111,107,101,110,105,122,101,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3
        db 28,4,0,0,9,3,0,4,30,4,0,45,32,32,32,32,103,108,111,98,97,108,32,84,0,0,0,0,30,7,0,46
        db 32,32,32,32,84,46,102,32,61,32,40,84,46,121,44,105,45,84,46,121,105,43,49,41,0,0,0,0,12,5,0,1
        db 84,0,0,0,13,4,5,0,12,8,0,1,84,0,0,0,13,6,8,0,12,8,0,1,121,0,0,0,9,6,6,8
        db 12,9,0,1,84,0,0,0,13,8,9,0,12,9,0,2,121,105,0,0,9,8,8,9,2,7,2,8,11,8,0,0
        db 0,0,0,0,0,0,240,63,1,7,7,8,27,5,6,2,12,6,0,1,102,0,0,0,10,4,6,5,30,5,0,47
        db 32,32,32,32,119,104,105,108,101,32,105,32,60,32,108,58,0,0,0,0,25,4,2,3,21,4,0,0,18,0,1,202
        db 30,10,0,48,32,32,32,32,32,32,32,32,99,32,61,32,115,91,105,93,59,32,84,46,102,32,61,32,40,84,46,121
        db 44,105,45,84,46,121,105,43,49,41,0,0,9,5,1,2,15,4,5,0,12,6,0,1,84,0,0,0,13,5,6,0
        db 12,9,0,1,84,0,0,0,13,7,9,0,12,9,0,1,121,0,0,0,9,7,7,9,12,10,0,1,84,0,0,0
        db 13,9,10,0,12,10,0,2,121,105,0,0,9,9,9,10,2,8,2,9,11,9,0,0,0,0,0,0,0,0,240,63
        db 1,8,8,9,27,6,7,2,12,7,0,1,102,0,0,0,10,5,7,6,30,13,0,49,32,32,32,32,32,32,32,32
        db 105,102,32,84,46,110,108,58,32,84,46,110,108,32,61,32,70,97,108,115,101,59,32,105,32,61,32,100,111,95,105,110
        db 100,101,110,116,40,115,44,105,44,108,41,0,12,6,0,1,84,0,0,0,13,5,6,0,12,6,0,2,110,108,0,0
        db 9,5,5,6,21,5,0,0,18,0,0,22,12,6,0,1,84,0,0,0,13,5,6,0,11,6,0,0,0,0,0,0
        db 0,0,0,0,12,7,0,2,110,108,0,0,10,5,7,6,12,7,0,9,100,111,95,105,110,100,101,110,116,0,0,0
        db 13,6,7,0,15,7,1,0,15,8,2,0,15,9,3,0,31,5,7,3,19,5,6,5,15,2,5,0,18,0,1,121
        db 30,11,0,50,32,32,32,32,32,32,32,32,101,108,105,102,32,99,32,61,61,32,39,92,110,39,58,32,105,32,61,32
        db 100,111,95,110,108,40,115,44,105,44,108,41,0,0,0,0,12,6,0,1,10,0,0,0,23,5,4,6,21,5,0,0
        db 18,0,0,12,12,7,0,5,100,111,95,110,108,0,0,0,13,6,7,0,15,7,1,0,15,8,2,0,15,9,3,0
        db 31,5,7,3,19,5,6,5,15,2,5,0,18,0,1,93,30,13,0,51,32,32,32,32,32,32,32,32,101,108,105,102
        db 32,99,32,105,110,32,73,83,89,77,66,79,76,83,58,32,105,32,61,32,100,111,95,115,121,109,98,111,108,40,115,44
        db 105,44,108,41,0,0,0,0,12,6,0,8,73,83,89,77,66,79,76,83,0,0,0,0,13,5,6,0,36,5,5,4
        db 21,5,0,0,18,0,0,13,12,7,0,9,100,111,95,115,121,109,98,111,108,0,0,0,13,6,7,0,15,7,1,0
        db 15,8,2,0,15,9,3,0,31,5,7,3,19,5,6,5,15,2,5,0,18,0,1,59,30,15,0,52,32,32,32,32
        db 32,32,32,32,101,108,105,102,32,99,32,62,61,32,39,48,39,32,97,110,100,32,99,32,60,61,32,39,57,39,58,32
        db 105,32,61,32,100,111,95,110,117,109,98,101,114,40,115,44,105,44,108,41,0,0,0,0,12,5,0,1,48,0,0,0
        db 24,5,5,4,21,5,0,0,18,0,0,4,12,6,0,1,57,0,0,0,24,5,4,6,21,5,0,0,18,0,0,13
        db 12,7,0,9,100,111,95,110,117,109,98,101,114,0,0,0,13,6,7,0,15,7,1,0,15,8,2,0,15,9,3,0
        db 31,5,7,3,19,5,6,5,15,2,5,0,18,0,1,21,30,18,0,54,32,32,32,32,32,32,32,32,32,32,32,32
        db 40,99,32,62,61,32,39,65,39,32,97,110,100,32,99,32,60,61,32,39,90,39,41,32,111,114,32,99,32,61,61,32
        db 39,95,39,58,32,32,105,32,61,32,100,111,95,110,97,109,101,40,115,44,105,44,108,41,0,0,0,0,30,11,0,53
        db 32,32,32,32,32,32,32,32,101,108,105,102,32,40,99,32,62,61,32,39,97,39,32,97,110,100,32,99,32,60,61,32
        db 39,122,39,41,32,111,114,32,92,0,0,0,12,5,0,1,97,0,0,0,24,5,5,4,21,5,0,0,18,0,0,4
        db 12,6,0,1,122,0,0,0,24,5,4,6,46,5,0,0,18,0,0,28,30,18,0,54,32,32,32,32,32,32,32,32
        db 32,32,32,32,40,99,32,62,61,32,39,65,39,32,97,110,100,32,99,32,60,61,32,39,90,39,41,32,111,114,32,99
        db 32,61,61,32,39,95,39,58,32,32,105,32,61,32,100,111,95,110,97,109,101,40,115,44,105,44,108,41,0,0,0,0
        db 12,5,0,1,65,0,0,0,24,5,5,4,21,5,0,0,18,0,0,4,12,6,0,1,90,0,0,0,24,5,4,6
        db 46,5,0,0,18,0,0,4,12,6,0,1,95,0,0,0,23,5,4,6,21,5,0,0,18,0,0,12,12,7,0,7
        db 100,111,95,110,97,109,101,0,13,6,7,0,15,7,1,0,15,8,2,0,15,9,3,0,31,5,7,3,19,5,6,5
        db 15,2,5,0,18,0,0,191,30,13,0,55,32,32,32,32,32,32,32,32,101,108,105,102,32,99,61,61,39,34,39,32
        db 111,114,32,99,61,61,34,39,34,58,32,105,32,61,32,100,111,95,115,116,114,105,110,103,40,115,44,105,44,108,41,0
        db 12,6,0,1,34,0,0,0,23,5,4,6,46,5,0,0,18,0,0,4,12,6,0,1,39,0,0,0,23,5,4,6
        db 21,5,0,0,18,0,0,13,12,7,0,9,100,111,95,115,116,114,105,110,103,0,0,0,13,6,7,0,15,7,1,0
        db 15,8,2,0,15,9,3,0,31,5,7,3,19,5,6,5,15,2,5,0,18,0,0,155,30,11,0,56,32,32,32,32
        db 32,32,32,32,101,108,105,102,32,99,61,61,39,35,39,58,32,105,32,61,32,100,111,95,99,111,109,109,101,110,116,40
        db 115,44,105,44,108,41,0,0,12,6,0,1,35,0,0,0,23,5,4,6,21,5,0,0,18,0,0,13,12,7,0,10
        db 100,111,95,99,111,109,109,101,110,116,0,0,13,6,7,0,15,7,1,0,15,8,2,0,15,9,3,0,31,5,7,3
        db 19,5,6,5,15,2,5,0,18,0,0,126,30,11,0,57,32,32,32,32,32,32,32,32,101,108,105,102,32,99,32,61
        db 61,32,39,92,92,39,32,97,110,100,32,115,91,105,43,49,93,32,61,61,32,39,92,110,39,58,0,0,12,6,0,1
        db 92,0,0,0,23,5,4,6,21,5,0,0,18,0,0,9,11,7,0,0,0,0,0,0,0,0,240,63,1,6,2,7
        db 9,5,1,6,12,6,0,1,10,0,0,0,23,5,5,6,21,5,0,0,18,0,0,42,30,10,0,58,32,32,32,32
        db 32,32,32,32,32,32,32,32,105,32,43,61,32,50,59,32,84,46,121,44,84,46,121,105,32,61,32,84,46,121,43,49
        db 44,105,0,0,11,6,0,0,0,0,0,0,0,0,0,64,1,5,2,6,15,2,5,0,12,7,0,1,84,0,0,0
        db 13,6,7,0,12,7,0,1,121,0,0,0,9,6,6,7,11,7,0,0,0,0,0,0,0,0,240,63,1,6,6,7
        db 15,5,6,0,15,6,2,0,12,8,0,1,84,0,0,0,13,7,8,0,12,8,0,1,121,0,0,0,10,7,8,5
        db 12,7,0,1,84,0,0,0,13,5,7,0,12,7,0,2,121,105,0,0,10,5,7,6,18,0,0,58,30,11,0,59
        db 32,32,32,32,32,32,32,32,101,108,105,102,32,99,32,61,61,32,39,32,39,32,111,114,32,99,32,61,61,32,39,92
        db 116,39,58,32,105,32,43,61,32,49,0,0,12,6,0,1,32,0,0,0,23,5,4,6,46,5,0,0,18,0,0,4
        db 12,6,0,1,9,0,0,0,23,5,4,6,21,5,0,0,18,0,0,7,11,6,0,0,0,0,0,0,0,0,240,63
        db 1,5,2,6,15,2,5,0,18,0,0,30,30,10,0,60,32,32,32,32,32,32,32,32,101,108,115,101,58,32,117,95
        db 101,114,114,111,114,40,39,116,111,107,101,110,105,122,101,39,44,115,44,84,46,102,41,0,12,7,0,7,117,95,101,114
        db 114,111,114,0,13,6,7,0,12,7,0,8,116,111,107,101,110,105,122,101,0,0,0,0,15,8,1,0,12,10,0,1
        db 84,0,0,0,13,9,10,0,12,10,0,1,102,0,0,0,9,9,9,10,31,5,7,3,19,5,6,5,18,0,0,1
        db 18,0,254,53,30,4,0,61,32,32,32,32,105,110,100,101,110,116,40,48,41,0,0,0,12,7,0,6,105,110,100,101
        db 110,116,0,0,13,6,7,0,11,7,0,0,0,0,0,0,0,0,0,0,31,5,7,1,19,5,6,5,30,6,0,62
        db 32,32,32,32,114,32,61,32,84,46,114,101,115,59,32,84,32,61,32,78,111,110,101,0,12,7,0,1,84,0,0,0
        db 13,6,7,0,12,7,0,3,114,101,115,0,9,6,6,7,15,5,6,0,12,6,0,1,84,0,0,0,28,7,0,0
        db 14,6,7,0,30,4,0,65,32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0,20,5,0,0,0,0,0,0
        db 12,7,0,11,100,111,95,116,111,107,101,110,105,122,101,0,14,7,6,0,30,5,0,67,100,101,102,32,100,111,95,110
        db 108,40,115,44,105,44,108,41,58,0,0,0,16,7,0,123,44,8,0,0,30,5,0,67,100,101,102,32,100,111,95,110
        db 108,40,115,44,105,44,108,41,58,0,0,0,12,1,0,16,99,111,114,101,47,116,111,107,101,110,105,122,101,46,112,121
        db 0,0,0,0,33,1,0,0,12,1,0,5,100,111,95,110,108,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2
        db 28,3,0,0,9,2,0,3,28,4,0,0,9,3,0,4,30,6,0,68,32,32,32,32,105,102,32,110,111,116,32,84
        db 46,98,114,97,99,101,115,58,0,0,0,0,12,6,0,1,84,0,0,0,13,5,6,0,12,6,0,6,98,114,97,99
        db 101,115,0,0,9,5,5,6,47,4,5,0,21,4,0,0,18,0,0,21,30,7,0,69,32,32,32,32,32,32,32,32
        db 84,46,97,100,100,40,39,110,108,39,44,78,111,110,101,41,0,0,0,0,12,6,0,1,84,0,0,0,13,5,6,0
        db 12,6,0,3,97,100,100,0,9,5,5,6,12,6,0,2,110,108,0,0,28,7,0,0,31,4,6,2,19,4,5,4
        db 18,0,0,1,30,6,0,70,32,32,32,32,105,44,84,46,110,108,32,61,32,105,43,49,44,84,114,117,101,0,0,0
        db 11,6,0,0,0,0,0,0,0,0,240,63,1,5,2,6,15,4,5,0,11,6,0,0,0,0,0,0,0,0,240,63
        db 15,5,6,0,15,2,4,0,12,6,0,1,84,0,0,0,13,4,6,0,12,6,0,2,110,108,0,0,10,4,6,5
        db 30,6,0,71,32,32,32,32,84,46,121,44,84,46,121,105,32,61,32,84,46,121,43,49,44,105,0,0,12,6,0,1
        db 84,0,0,0,13,5,6,0,12,6,0,1,121,0,0,0,9,5,5,6,11,6,0,0,0,0,0,0,0,0,240,63
        db 1,5,5,6,15,4,5,0,15,5,2,0,12,7,0,1,84,0,0,0,13,6,7,0,12,7,0,1,121,0,0,0
        db 10,6,7,4,12,6,0,1,84,0,0,0,13,4,6,0,12,6,0,2,121,105,0,0,10,4,6,5,30,4,0,72
        db 32,32,32,32,114,101,116,117,114,110,32,105,0,0,0,0,20,2,0,0,0,0,0,0,12,8,0,5,100,111,95,110
        db 108,0,0,0,14,8,7,0,30,6,0,74,100,101,102,32,100,111,95,105,110,100,101,110,116,40,115,44,105,44,108,41
        db 58,0,0,0,16,8,0,146,44,10,0,0,30,6,0,74,100,101,102,32,100,111,95,105,110,100,101,110,116,40,115,44
        db 105,44,108,41,58,0,0,0,12,1,0,16,99,111,114,101,47,116,111,107,101,110,105,122,101,46,112,121,0,0,0,0
        db 33,1,0,0,12,1,0,9,100,111,95,105,110,100,101,110,116,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2
        db 28,3,0,0,9,2,0,3,28,4,0,0,9,3,0,4,30,3,0,75,32,32,32,32,118,32,61,32,48,0,0,0
        db 11,5,0,0,0,0,0,0,0,0,0,0,15,4,5,0,30,4,0,76,32,32,32,32,119,104,105,108,101,32,105,60
        db 108,58,0,0,25,5,2,3,21,5,0,0,18,0,0,53,30,5,0,77,32,32,32,32,32,32,32,32,99,32,61,32
        db 115,91,105,93,0,0,0,0,9,6,1,2,15,5,6,0,30,11,0,78,32,32,32,32,32,32,32,32,105,102,32,99
        db 32,33,61,32,39,32,39,32,97,110,100,32,99,32,33,61,32,39,92,116,39,58,32,98,114,101,97,107,0,0,0,0
        db 12,7,0,1,32,0,0,0,35,6,5,7,21,6,0,0,18,0,0,4,12,7,0,1,9,0,0,0,35,6,5,7
        db 21,6,0,0,18,0,0,3,18,0,0,22,18,0,0,1,30,6,0,79,32,32,32,32,32,32,32,32,105,44,118,32
        db 61,32,105,43,49,44,118,43,49,0,0,0,11,8,0,0,0,0,0,0,0,0,240,63,1,7,2,8,15,6,7,0
        db 11,9,0,0,0,0,0,0,0,0,240,63,1,8,4,9,15,7,8,0,15,2,6,0,15,4,7,0,18,0,255,202
        db 30,15,0,80,32,32,32,32,105,102,32,99,32,33,61,32,39,92,110,39,32,97,110,100,32,99,32,33,61,32,39,35
        db 39,32,97,110,100,32,110,111,116,32,84,46,98,114,97,99,101,115,58,32,105,110,100,101,110,116,40,118,41,0,0,0
        db 12,7,0,1,10,0,0,0,35,6,5,7,21,6,0,0,18,0,0,4,12,7,0,1,35,0,0,0,35,6,5,7
        db 21,6,0,0,18,0,0,9,12,8,0,1,84,0,0,0,13,7,8,0,12,8,0,6,98,114,97,99,101,115,0,0
        db 9,7,7,8,47,6,7,0,21,6,0,0,18,0,0,9,12,8,0,6,105,110,100,101,110,116,0,0,13,7,8,0
        db 15,8,4,0,31,6,8,1,19,6,7,6,18,0,0,1,30,4,0,81,32,32,32,32,114,101,116,117,114,110,32,105
        db 0,0,0,0,20,2,0,0,0,0,0,0,12,9,0,9,100,111,95,105,110,100,101,110,116,0,0,0,14,9,8,0
        db 30,4,0,83,100,101,102,32,105,110,100,101,110,116,40,118,41,58,0,0,16,9,0,231,44,8,0,0,30,4,0,83
        db 100,101,102,32,105,110,100,101,110,116,40,118,41,58,0,0,12,1,0,16,99,111,114,101,47,116,111,107,101,110,105,122
        db 101,46,112,121,0,0,0,0,33,1,0,0,12,1,0,6,105,110,100,101,110,116,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,30,8,0,84,32,32,32,32,105,102,32,118,32,61,61,32,84,46,105,110,100,101,110,116,91,45,49,93
        db 58,32,112,97,115,115,0,0,12,4,0,1,84,0,0,0,13,3,4,0,12,4,0,6,105,110,100,101,110,116,0,0
        db 9,3,3,4,11,4,0,0,0,0,0,0,0,0,240,191,9,3,3,4,23,2,1,3,21,2,0,0,18,0,0,3
        db 17,0,0,0,18,0,0,186,30,7,0,85,32,32,32,32,101,108,105,102,32,118,32,62,32,84,46,105,110,100,101,110
        db 116,91,45,49,93,58,0,0,12,3,0,1,84,0,0,0,13,2,3,0,12,3,0,6,105,110,100,101,110,116,0,0
        db 9,2,2,3,11,3,0,0,0,0,0,0,0,0,240,191,9,2,2,3,25,2,2,1,21,2,0,0,18,0,0,44
        db 30,7,0,86,32,32,32,32,32,32,32,32,84,46,105,110,100,101,110,116,46,97,112,112,101,110,100,40,118,41,0,0
        db 12,4,0,1,84,0,0,0,13,3,4,0,12,4,0,6,105,110,100,101,110,116,0,0,9,3,3,4,12,4,0,6
        db 97,112,112,101,110,100,0,0,9,3,3,4,15,4,1,0,31,2,4,1,19,2,3,2,30,7,0,87,32,32,32,32
        db 32,32,32,32,84,46,97,100,100,40,39,105,110,100,101,110,116,39,44,118,41,0,0,0,12,4,0,1,84,0,0,0
        db 13,3,4,0,12,4,0,3,97,100,100,0,9,3,3,4,12,4,0,6,105,110,100,101,110,116,0,0,15,5,1,0
        db 31,2,4,2,19,2,3,2,18,0,0,121,30,7,0,88,32,32,32,32,101,108,105,102,32,118,32,60,32,84,46,105
        db 110,100,101,110,116,91,45,49,93,58,0,0,12,4,0,1,84,0,0,0,13,3,4,0,12,4,0,6,105,110,100,101
        db 110,116,0,0,9,3,3,4,11,4,0,0,0,0,0,0,0,0,240,191,9,3,3,4,25,2,1,3,21,2,0,0
        db 18,0,0,99,30,8,0,89,32,32,32,32,32,32,32,32,110,32,61,32,84,46,105,110,100,101,110,116,46,105,110,100
        db 101,120,40,118,41,0,0,0,12,5,0,1,84,0,0,0,13,4,5,0,12,5,0,6,105,110,100,101,110,116,0,0
        db 9,4,4,5,12,5,0,5,105,110,100,101,120,0,0,0,9,4,4,5,15,5,1,0,31,3,5,1,19,3,4,3
        db 15,2,3,0,30,9,0,90,32,32,32,32,32,32,32,32,119,104,105,108,101,32,108,101,110,40,84,46,105,110,100,101
        db 110,116,41,32,62,32,110,43,49,58,0,0,11,4,0,0,0,0,0,0,0,0,240,63,1,3,2,4,12,6,0,3
        db 108,101,110,0,13,5,6,0,12,7,0,1,84,0,0,0,13,6,7,0,12,7,0,6,105,110,100,101,110,116,0,0
        db 9,6,6,7,31,4,6,1,19,4,5,4,25,3,3,4,21,3,0,0,18,0,0,45,30,8,0,91,32,32,32,32
        db 32,32,32,32,32,32,32,32,118,32,61,32,84,46,105,110,100,101,110,116,46,112,111,112,40,41,0,0,12,5,0,1
        db 84,0,0,0,13,4,5,0,12,5,0,6,105,110,100,101,110,116,0,0,9,4,4,5,12,5,0,3,112,111,112,0
        db 9,4,4,5,31,3,0,0,19,3,4,3,15,1,3,0,30,8,0,92,32,32,32,32,32,32,32,32,32,32,32,32
        db 84,46,97,100,100,40,39,100,101,100,101,110,116,39,44,118,41,0,0,0,12,5,0,1,84,0,0,0,13,4,5,0
        db 12,5,0,3,97,100,100,0,9,4,4,5,12,5,0,6,100,101,100,101,110,116,0,0,15,6,1,0,31,3,5,2
        db 19,3,4,3,18,0,255,194,18,0,0,1,0,0,0,0,12,10,0,6,105,110,100,101,110,116,0,0,14,10,9,0
        db 30,6,0,94,100,101,102,32,100,111,95,115,121,109,98,111,108,40,115,44,105,44,108,41,58,0,0,0,16,10,1,29
        db 44,13,0,0,30,6,0,94,100,101,102,32,100,111,95,115,121,109,98,111,108,40,115,44,105,44,108,41,58,0,0,0
        db 12,1,0,16,99,111,114,101,47,116,111,107,101,110,105,122,101,46,112,121,0,0,0,0,33,1,0,0,12,1,0,9
        db 100,111,95,115,121,109,98,111,108,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3
        db 28,4,0,0,9,3,0,4,30,5,0,95,32,32,32,32,115,121,109,98,111,108,115,32,61,32,91,93,0,0,0,0
        db 27,5,0,0,15,4,5,0,30,6,0,96,32,32,32,32,118,44,102,44,105,32,61,32,115,91,105,93,44,105,44,105
        db 43,49,0,0,9,6,1,2,15,5,6,0,15,6,2,0,11,9,0,0,0,0,0,0,0,0,240,63,1,8,2,9
        db 15,7,8,0,15,8,5,0,15,5,6,0,15,2,7,0,30,10,0,97,32,32,32,32,105,102,32,118,32,105,110,32
        db 83,89,77,66,79,76,83,58,32,115,121,109,98,111,108,115,46,97,112,112,101,110,100,40,118,41,0,0,12,7,0,7
        db 83,89,77,66,79,76,83,0,13,6,7,0,36,6,6,8,21,6,0,0,18,0,0,9,12,9,0,6,97,112,112,101
        db 110,100,0,0,9,7,4,9,15,9,8,0,31,6,9,1,19,6,7,6,18,0,0,1,30,4,0,98,32,32,32,32
        db 119,104,105,108,101,32,105,60,108,58,0,0,25,6,2,3,21,6,0,0,18,0,0,74,30,5,0,99,32,32,32,32
        db 32,32,32,32,99,32,61,32,115,91,105,93,0,0,0,0,9,7,1,2,15,6,7,0,30,9,0,100,32,32,32,32
        db 32,32,32,32,105,102,32,110,111,116,32,99,32,105,110,32,73,83,89,77,66,79,76,83,58,32,98,114,101,97,107,0
        db 12,10,0,8,73,83,89,77,66,79,76,83,0,0,0,0,13,9,10,0,36,9,9,6,47,7,9,0,21,7,0,0
        db 18,0,0,3,18,0,0,46,18,0,0,1,30,6,0,101,32,32,32,32,32,32,32,32,118,44,105,32,61,32,118,43
        db 99,44,105,43,49,0,0,0,1,9,8,6,15,7,9,0,11,11,0,0,0,0,0,0,0,0,240,63,1,10,2,11
        db 15,9,10,0,15,8,7,0,15,2,9,0,30,11,0,102,32,32,32,32,32,32,32,32,105,102,32,118,32,105,110,32
        db 83,89,77,66,79,76,83,58,32,115,121,109,98,111,108,115,46,97,112,112,101,110,100,40,118,41,0,0,12,9,0,7
        db 83,89,77,66,79,76,83,0,13,7,9,0,36,7,7,8,21,7,0,0,18,0,0,9,12,10,0,6,97,112,112,101
        db 110,100,0,0,9,9,4,10,15,10,8,0,31,7,10,1,19,7,9,7,18,0,0,1,18,0,255,181,30,11,0,103
        db 32,32,32,32,118,32,61,32,115,121,109,98,111,108,115,46,112,111,112,40,41,59,32,110,32,61,32,108,101,110,40,118
        db 41,59,32,105,32,61,32,102,43,110,0,0,12,10,0,3,112,111,112,0,9,9,4,10,31,7,0,0,19,7,9,7
        db 15,8,7,0,12,11,0,3,108,101,110,0,13,10,11,0,15,11,8,0,31,9,11,1,19,9,10,9,15,7,9,0
        db 1,9,5,7,15,2,9,0,30,6,0,104,32,32,32,32,84,46,97,100,100,40,39,115,121,109,98,111,108,39,44,118
        db 41,0,0,0,12,11,0,1,84,0,0,0,13,10,11,0,12,11,0,3,97,100,100,0,9,10,10,11,12,11,0,6
        db 115,121,109,98,111,108,0,0,15,12,8,0,31,9,11,2,19,9,10,9,30,9,0,105,32,32,32,32,105,102,32,118
        db 32,105,110,32,66,95,66,69,71,73,78,58,32,84,46,98,114,97,99,101,115,32,43,61,32,49,0,0,12,10,0,7
        db 66,95,66,69,71,73,78,0,13,9,10,0,36,9,9,8,21,9,0,0,18,0,0,20,12,10,0,1,84,0,0,0
        db 13,9,10,0,12,11,0,1,84,0,0,0,13,10,11,0,12,11,0,6,98,114,97,99,101,115,0,0,9,10,10,11
        db 11,11,0,0,0,0,0,0,0,0,240,63,1,10,10,11,12,11,0,6,98,114,97,99,101,115,0,0,10,9,11,10
        db 18,0,0,1,30,9,0,106,32,32,32,32,105,102,32,118,32,105,110,32,66,95,69,78,68,58,32,84,46,98,114,97
        db 99,101,115,32,45,61,32,49,0,0,0,0,12,10,0,5,66,95,69,78,68,0,0,0,13,9,10,0,36,9,9,8
        db 21,9,0,0,18,0,0,20,12,10,0,1,84,0,0,0,13,9,10,0,12,11,0,1,84,0,0,0,13,10,11,0
        db 12,11,0,6,98,114,97,99,101,115,0,0,9,10,10,11,11,11,0,0,0,0,0,0,0,0,240,63,2,10,10,11
        db 12,11,0,6,98,114,97,99,101,115,0,0,10,9,11,10,18,0,0,1,30,4,0,107,32,32,32,32,114,101,116,117
        db 114,110,32,105,0,0,0,0,20,2,0,0,0,0,0,0,12,11,0,9,100,111,95,115,121,109,98,111,108,0,0,0
        db 14,11,10,0,30,6,0,109,100,101,102,32,100,111,95,110,117,109,98,101,114,40,115,44,105,44,108,41,58,0,0,0
        db 16,11,0,242,44,10,0,0,30,6,0,109,100,101,102,32,100,111,95,110,117,109,98,101,114,40,115,44,105,44,108,41
        db 58,0,0,0,12,1,0,16,99,111,114,101,47,116,111,107,101,110,105,122,101,46,112,121,0,0,0,0,33,1,0,0
        db 12,1,0,9,100,111,95,110,117,109,98,101,114,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0
        db 9,2,0,3,28,4,0,0,9,3,0,4,30,7,0,110,32,32,32,32,118,44,105,44,99,32,61,115,91,105,93,44
        db 105,43,49,44,115,91,105,93,0,0,0,0,9,5,1,2,15,4,5,0,11,7,0,0,0,0,0,0,0,0,240,63
        db 1,6,2,7,15,5,6,0,9,7,1,2,15,6,7,0,15,7,4,0,15,2,5,0,15,4,6,0,30,4,0,111
        db 32,32,32,32,119,104,105,108,101,32,105,60,108,58,0,0,25,5,2,3,21,5,0,0,18,0,0,74,30,5,0,112
        db 32,32,32,32,32,32,32,32,99,32,61,32,115,91,105,93,0,0,0,0,9,5,1,2,15,4,5,0,30,20,0,113
        db 32,32,32,32,32,32,32,32,105,102,32,40,99,32,60,32,39,48,39,32,111,114,32,99,32,62,32,39,57,39,41,32
        db 97,110,100,32,40,99,32,60,32,39,97,39,32,111,114,32,99,32,62,32,39,102,39,41,32,97,110,100,32,99,32,33
        db 61,32,39,120,39,58,32,98,114,101,97,107,0,0,0,0,12,6,0,1,48,0,0,0,25,5,4,6,46,5,0,0
        db 18,0,0,4,12,5,0,1,57,0,0,0,25,5,5,4,21,5,0,0,18,0,0,9,12,6,0,1,97,0,0,0
        db 25,5,4,6,46,5,0,0,18,0,0,4,12,5,0,1,102,0,0,0,25,5,5,4,21,5,0,0,18,0,0,4
        db 12,6,0,1,120,0,0,0,35,5,4,6,21,5,0,0,18,0,0,3,18,0,0,19,18,0,0,1,30,6,0,114
        db 32,32,32,32,32,32,32,32,118,44,105,32,61,32,118,43,99,44,105,43,49,0,0,0,1,6,7,4,15,5,6,0
        db 11,9,0,0,0,0,0,0,0,0,240,63,1,8,2,9,15,6,8,0,15,7,5,0,15,2,6,0,18,0,255,181
        db 30,5,0,115,32,32,32,32,105,102,32,99,32,61,61,32,39,46,39,58,0,0,0,0,12,6,0,1,46,0,0,0
        db 23,5,4,6,21,5,0,0,18,0,0,78,30,6,0,116,32,32,32,32,32,32,32,32,118,44,105,32,61,32,118,43
        db 99,44,105,43,49,0,0,0,1,6,7,4,15,5,6,0,11,9,0,0,0,0,0,0,0,0,240,63,1,8,2,9
        db 15,6,8,0,15,7,5,0,15,2,6,0,30,5,0,117,32,32,32,32,32,32,32,32,119,104,105,108,101,32,105,60
        db 108,58,0,0,25,5,2,3,21,5,0,0,18,0,0,52,30,6,0,118,32,32,32,32,32,32,32,32,32,32,32,32
        db 99,32,61,32,115,91,105,93,0,0,0,0,9,5,1,2,15,4,5,0,30,11,0,119,32,32,32,32,32,32,32,32
        db 32,32,32,32,105,102,32,99,32,60,32,39,48,39,32,111,114,32,99,32,62,32,39,57,39,58,32,98,114,101,97,107
        db 0,0,0,0,12,6,0,1,48,0,0,0,25,5,4,6,46,5,0,0,18,0,0,4,12,5,0,1,57,0,0,0
        db 25,5,5,4,21,5,0,0,18,0,0,3,18,0,0,20,18,0,0,1,30,7,0,120,32,32,32,32,32,32,32,32
        db 32,32,32,32,118,44,105,32,61,32,118,43,99,44,105,43,49,0,0,0,1,6,7,4,15,5,6,0,11,9,0,0
        db 0,0,0,0,0,0,240,63,1,8,2,9,15,6,8,0,15,7,5,0,15,2,6,0,18,0,255,203,18,0,0,1
        db 30,6,0,121,32,32,32,32,84,46,97,100,100,40,39,110,117,109,98,101,114,39,44,118,41,0,0,0,12,8,0,1
        db 84,0,0,0,13,6,8,0,12,8,0,3,97,100,100,0,9,6,6,8,12,8,0,6,110,117,109,98,101,114,0,0
        db 15,9,7,0,31,5,8,2,19,5,6,5,30,4,0,122,32,32,32,32,114,101,116,117,114,110,32,105,0,0,0,0
        db 20,2,0,0,0,0,0,0,12,12,0,9,100,111,95,110,117,109,98,101,114,0,0,0,14,12,11,0,30,5,0,124
        db 100,101,102,32,100,111,95,110,97,109,101,40,115,44,105,44,108,41,58,0,16,12,0,196,44,10,0,0,30,5,0,124
        db 100,101,102,32,100,111,95,110,97,109,101,40,115,44,105,44,108,41,58,0,12,1,0,16,99,111,114,101,47,116,111,107
        db 101,110,105,122,101,46,112,121,0,0,0,0,33,1,0,0,12,1,0,7,100,111,95,110,97,109,101,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,28,4,0,0,9,3,0,4,30,5,0,125,32,32,32,32
        db 118,44,105,32,61,115,91,105,93,44,105,43,49,0,0,0,9,5,1,2,15,4,5,0,11,7,0,0,0,0,0,0
        db 0,0,240,63,1,6,2,7,15,5,6,0,15,6,4,0,15,2,5,0,30,4,0,126,32,32,32,32,119,104,105,108
        db 101,32,105,60,108,58,0,0,25,4,2,3,21,4,0,0,18,0,0,90,30,5,0,127,32,32,32,32,32,32,32,32
        db 99,32,61,32,115,91,105,93,0,0,0,0,9,5,1,2,15,4,5,0,30,26,0,128,32,32,32,32,32,32,32,32
        db 105,102,32,40,99,32,60,32,39,97,39,32,111,114,32,99,32,62,32,39,122,39,41,32,97,110,100,32,40,99,32,60
        db 32,39,65,39,32,111,114,32,99,32,62,32,39,90,39,41,32,97,110,100,32,40,99,32,60,32,39,48,39,32,111,114
        db 32,99,32,62,32,39,57,39,41,32,97,110,100,32,99,32,33,61,32,39,95,39,58,32,98,114,101,97,107,0,0,0
        db 12,7,0,1,97,0,0,0,25,5,4,7,46,5,0,0,18,0,0,4,12,5,0,1,122,0,0,0,25,5,5,4
        db 21,5,0,0,18,0,0,9,12,7,0,1,65,0,0,0,25,5,4,7,46,5,0,0,18,0,0,4,12,5,0,1
        db 90,0,0,0,25,5,5,4,21,5,0,0,18,0,0,9,12,7,0,1,48,0,0,0,25,5,4,7,46,5,0,0
        db 18,0,0,4,12,5,0,1,57,0,0,0,25,5,5,4,21,5,0,0,18,0,0,4,12,7,0,1,95,0,0,0
        db 35,5,4,7,21,5,0,0,18,0,0,3,18,0,0,19,18,0,0,1,30,6,0,129,32,32,32,32,32,32,32,32
        db 118,44,105,32,61,32,118,43,99,44,105,43,49,0,0,0,1,7,6,4,15,5,7,0,11,9,0,0,0,0,0,0
        db 0,0,240,63,1,8,2,9,15,7,8,0,15,6,5,0,15,2,7,0,18,0,255,165,30,10,0,130,32,32,32,32
        db 105,102,32,118,32,105,110,32,83,89,77,66,79,76,83,58,32,84,46,97,100,100,40,39,115,121,109,98,111,108,39,44
        db 118,41,0,0,12,7,0,7,83,89,77,66,79,76,83,0,13,5,7,0,36,5,5,6,21,5,0,0,18,0,0,14
        db 12,8,0,1,84,0,0,0,13,7,8,0,12,8,0,3,97,100,100,0,9,7,7,8,12,8,0,6,115,121,109,98
        db 111,108,0,0,15,9,6,0,31,5,8,2,19,5,7,5,18,0,0,22,30,7,0,131,32,32,32,32,101,108,115,101
        db 58,32,84,46,97,100,100,40,39,110,97,109,101,39,44,118,41,0,0,0,12,8,0,1,84,0,0,0,13,7,8,0
        db 12,8,0,3,97,100,100,0,9,7,7,8,12,8,0,4,110,97,109,101,0,0,0,0,15,9,6,0,31,5,8,2
        db 19,5,7,5,18,0,0,1,30,4,0,132,32,32,32,32,114,101,116,117,114,110,32,105,0,0,0,0,20,2,0,0
        db 0,0,0,0,12,13,0,7,100,111,95,110,97,109,101,0,14,13,12,0,30,6,0,134,100,101,102,32,100,111,95,115
        db 116,114,105,110,103,40,115,44,105,44,108,41,58,0,0,0,16,13,1,242,44,11,0,0,30,6,0,134,100,101,102,32
        db 100,111,95,115,116,114,105,110,103,40,115,44,105,44,108,41,58,0,0,0,12,1,0,16,99,111,114,101,47,116,111,107
        db 101,110,105,122,101,46,112,121,0,0,0,0,33,1,0,0,12,1,0,9,100,111,95,115,116,114,105,110,103,0,0,0
        db 34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,28,4,0,0,9,3,0,4,30,6,0,135
        db 32,32,32,32,118,44,113,44,105,32,61,32,39,39,44,115,91,105,93,44,105,43,49,0,12,5,0,0,0,0,0,0
        db 15,4,5,0,9,6,1,2,15,5,6,0,11,8,0,0,0,0,0,0,0,0,240,63,1,7,2,8,15,6,7,0
        db 15,7,4,0,15,4,5,0,15,2,6,0,30,14,0,136,32,32,32,32,105,102,32,40,108,45,105,41,32,62,61,32
        db 53,32,97,110,100,32,115,91,105,93,32,61,61,32,113,32,97,110,100,32,115,91,105,43,49,93,32,61,61,32,113,58
        db 32,35,32,34,34,34,0,0,11,5,0,0,0,0,0,0,0,0,20,64,2,6,3,2,24,5,5,6,21,5,0,0
        db 18,0,0,3,9,5,1,2,23,5,5,4,21,5,0,0,18,0,0,7,11,8,0,0,0,0,0,0,0,0,240,63
        db 1,6,2,8,9,5,1,6,23,5,5,4,21,5,0,0,18,0,0,182,30,4,0,137,32,32,32,32,32,32,32,32
        db 105,32,43,61,32,50,0,0,11,6,0,0,0,0,0,0,0,0,0,64,1,5,2,6,15,2,5,0,30,6,0,138
        db 32,32,32,32,32,32,32,32,119,104,105,108,101,32,105,60,108,45,50,58,0,0,0,0,11,8,0,0,0,0,0,0
        db 0,0,0,64,2,6,3,8,25,5,2,6,21,5,0,0,18,0,0,157,30,6,0,139,32,32,32,32,32,32,32,32
        db 32,32,32,32,99,32,61,32,115,91,105,93,0,0,0,0,9,6,1,2,15,5,6,0,30,14,0,140,32,32,32,32
        db 32,32,32,32,32,32,32,32,105,102,32,99,32,61,61,32,113,32,97,110,100,32,115,91,105,43,49,93,32,61,61,32
        db 113,32,97,110,100,32,115,91,105,43,50,93,32,61,61,32,113,58,0,0,23,6,5,4,21,6,0,0,18,0,0,7
        db 11,9,0,0,0,0,0,0,0,0,240,63,1,8,2,9,9,6,1,8,23,6,6,4,21,6,0,0,18,0,0,7
        db 11,9,0,0,0,0,0,0,0,0,0,64,1,8,2,9,9,6,1,8,23,6,6,4,21,6,0,0,18,0,0,44
        db 30,6,0,141,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,32,43,61,32,51,0,0,11,8,0,0
        db 0,0,0,0,0,0,8,64,1,6,2,8,15,2,6,0,30,9,0,142,32,32,32,32,32,32,32,32,32,32,32,32
        db 32,32,32,32,84,46,97,100,100,40,39,115,116,114,105,110,103,39,44,118,41,0,0,0,12,9,0,1,84,0,0,0
        db 13,8,9,0,12,9,0,3,97,100,100,0,9,8,8,9,12,9,0,6,115,116,114,105,110,103,0,0,15,10,7,0
        db 31,6,9,2,19,6,8,6,30,6,0,143,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,98,114,101,97
        db 107,0,0,0,18,0,0,72,18,0,0,70,30,5,0,144,32,32,32,32,32,32,32,32,32,32,32,32,101,108,115,101
        db 58,0,0,0,30,8,0,145,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,118,44,105,32,61,32,118,43
        db 99,44,105,43,49,0,0,0,1,8,7,5,15,6,8,0,11,10,0,0,0,0,0,0,0,0,240,63,1,9,2,10
        db 15,8,9,0,15,7,6,0,15,2,8,0,30,13,0,146,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32
        db 105,102,32,99,32,61,61,32,39,92,110,39,58,32,84,46,121,44,84,46,121,105,32,61,32,84,46,121,43,49,44,105
        db 0,0,0,0,12,8,0,1,10,0,0,0,23,6,5,8,21,6,0,0,18,0,0,26,12,9,0,1,84,0,0,0
        db 13,8,9,0,12,9,0,1,121,0,0,0,9,8,8,9,11,9,0,0,0,0,0,0,0,0,240,63,1,8,8,9
        db 15,6,8,0,15,8,2,0,12,10,0,1,84,0,0,0,13,9,10,0,12,10,0,1,121,0,0,0,10,9,10,6
        db 12,9,0,1,84,0,0,0,13,6,9,0,12,9,0,2,121,105,0,0,10,6,9,8,18,0,0,1,18,0,0,1
        db 18,0,255,94,18,0,0,230,30,5,0,148,32,32,32,32,32,32,32,32,119,104,105,108,101,32,105,60,108,58,0,0
        db 25,6,2,3,21,6,0,0,18,0,0,220,30,6,0,149,32,32,32,32,32,32,32,32,32,32,32,32,99,32,61,32
        db 115,91,105,93,0,0,0,0,9,6,1,2,15,5,6,0,30,7,0,150,32,32,32,32,32,32,32,32,32,32,32,32
        db 105,102,32,99,32,61,61,32,34,92,92,34,58,0,0,0,12,8,0,1,92,0,0,0,23,6,5,8,21,6,0,0
        db 18,0,0,124,30,9,0,151,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,32,61,32,105,43,49,59
        db 32,99,32,61,32,115,91,105,93,0,0,0,11,8,0,0,0,0,0,0,0,0,240,63,1,6,2,8,15,2,6,0
        db 9,6,1,2,15,5,6,0,30,10,0,152,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,99
        db 32,61,61,32,34,110,34,58,32,99,32,61,32,39,92,110,39,0,0,0,12,8,0,1,110,0,0,0,23,6,5,8
        db 21,6,0,0,18,0,0,5,12,6,0,1,10,0,0,0,15,5,6,0,18,0,0,1,30,11,0,153,32,32,32,32
        db 32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,99,32,61,61,32,34,114,34,58,32,99,32,61,32,99,104,114
        db 40,49,51,41,0,0,0,0,12,8,0,1,114,0,0,0,23,6,5,8,21,6,0,0,18,0,0,11,12,9,0,3
        db 99,104,114,0,13,8,9,0,11,9,0,0,0,0,0,0,0,0,42,64,31,6,9,1,19,6,8,6,15,5,6,0
        db 18,0,0,1,30,10,0,154,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,99,32,61,61,32
        db 34,116,34,58,32,99,32,61,32,34,92,116,34,0,0,0,12,8,0,1,116,0,0,0,23,6,5,8,21,6,0,0
        db 18,0,0,5,12,6,0,1,9,0,0,0,15,5,6,0,18,0,0,1,30,10,0,155,32,32,32,32,32,32,32,32
        db 32,32,32,32,32,32,32,32,105,102,32,99,32,61,61,32,34,48,34,58,32,99,32,61,32,34,92,48,34,0,0,0
        db 12,8,0,1,48,0,0,0,23,6,5,8,21,6,0,0,18,0,0,5,12,6,0,1,0,0,0,0,15,5,6,0
        db 18,0,0,1,30,8,0,156,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,118,44,105,32,61,32,118,43
        db 99,44,105,43,49,0,0,0,1,8,7,5,15,6,8,0,11,10,0,0,0,0,0,0,0,0,240,63,1,9,2,10
        db 15,8,9,0,15,7,6,0,15,2,8,0,18,0,0,74,30,7,0,157,32,32,32,32,32,32,32,32,32,32,32,32
        db 101,108,105,102,32,99,32,61,61,32,113,58,0,0,0,0,23,6,5,4,21,6,0,0,18,0,0,44,30,6,0,158
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,32,43,61,32,49,0,0,11,8,0,0,0,0,0,0
        db 0,0,240,63,1,6,2,8,15,2,6,0,30,9,0,159,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32
        db 84,46,97,100,100,40,39,115,116,114,105,110,103,39,44,118,41,0,0,0,12,9,0,1,84,0,0,0,13,8,9,0
        db 12,9,0,3,97,100,100,0,9,8,8,9,12,9,0,6,115,116,114,105,110,103,0,0,15,10,7,0,31,6,9,2
        db 19,6,8,6,30,6,0,160,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,98,114,101,97,107,0,0,0
        db 18,0,0,22,18,0,0,20,30,8,0,162,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,118,44,105,32
        db 61,32,118,43,99,44,105,43,49,0,0,0,1,8,7,5,15,6,8,0,11,10,0,0,0,0,0,0,0,0,240,63
        db 1,9,2,10,15,8,9,0,15,7,6,0,15,2,8,0,18,0,0,1,18,0,255,35,18,0,0,1,30,4,0,163
        db 32,32,32,32,114,101,116,117,114,110,32,105,0,0,0,0,20,2,0,0,0,0,0,0,12,14,0,9,100,111,95,115
        db 116,114,105,110,103,0,0,0,14,14,13,0,30,6,0,165,100,101,102,32,100,111,95,99,111,109,109,101,110,116,40,115
        db 44,105,44,108,41,58,0,0,16,14,0,85,44,7,0,0,30,6,0,165,100,101,102,32,100,111,95,99,111,109,109,101
        db 110,116,40,115,44,105,44,108,41,58,0,0,12,1,0,16,99,111,114,101,47,116,111,107,101,110,105,122,101,46,112,121
        db 0,0,0,0,33,1,0,0,12,1,0,10,100,111,95,99,111,109,109,101,110,116,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,28,3,0,0,9,2,0,3,28,4,0,0,9,3,0,4,30,3,0,166,32,32,32,32,105,32,43,61
        db 32,49,0,0,11,5,0,0,0,0,0,0,0,0,240,63,1,4,2,5,15,2,4,0,30,4,0,167,32,32,32,32
        db 119,104,105,108,101,32,105,60,108,58,0,0,25,4,2,3,21,4,0,0,18,0,0,35,30,5,0,168,32,32,32,32
        db 32,32,32,32,99,32,61,32,115,91,105,93,0,0,0,0,9,5,1,2,15,4,5,0,30,7,0,169,32,32,32,32
        db 32,32,32,32,105,102,32,99,32,61,61,32,39,92,110,39,58,32,98,114,101,97,107,0,12,6,0,1,10,0,0,0
        db 23,5,4,6,21,5,0,0,18,0,0,3,18,0,0,13,18,0,0,1,30,4,0,170,32,32,32,32,32,32,32,32
        db 105,32,43,61,32,49,0,0,11,6,0,0,0,0,0,0,0,0,240,63,1,5,2,6,15,2,5,0,18,0,255,220
        db 30,4,0,171,32,32,32,32,114,101,116,117,114,110,32,105,0,0,0,0,20,2,0,0,0,0,0,0,12,15,0,10
        db 100,111,95,99,111,109,109,101,110,116,0,0,14,15,14,0,0,0,0,0
align 8
tp_parse:
        db 44,114,0,0,30,6,0,1,105,109,112,111,114,116,32,116,111,107,101,110,105,122,101,44,32,115,121,115,0,0,0,0
        db 12,0,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,0,0,0,12,0,0,1,63,0,0,0
        db 34,0,0,0,12,2,0,6,105,109,112,111,114,116,0,0,13,1,2,0,12,2,0,8,116,111,107,101,110,105,122,101
        db 0,0,0,0,31,0,2,1,19,0,1,0,12,1,0,8,116,111,107,101,110,105,122,101,0,0,0,0,14,1,0,0
        db 12,2,0,6,105,109,112,111,114,116,0,0,13,1,2,0,12,2,0,3,115,121,115,0,31,0,2,1,19,0,1,0
        db 12,1,0,3,115,121,115,0,14,1,0,0,30,7,0,2,102,114,111,109,32,116,111,107,101,110,105,122,101,32,105,109
        db 112,111,114,116,32,84,111,107,101,110,0,0,12,2,0,6,105,109,112,111,114,116,0,0,13,1,2,0,12,2,0,8
        db 116,111,107,101,110,105,122,101,0,0,0,0,31,0,2,1,19,0,1,0,12,2,0,8,95,95,100,105,99,116,95,95
        db 0,0,0,0,13,1,2,0,12,3,0,5,84,111,107,101,110,0,0,0,9,2,0,3,12,0,0,5,84,111,107,101
        db 110,0,0,0,10,1,0,2,30,8,0,3,105,102,32,110,111,116,32,34,116,105,110,121,112,121,34,32,105,110,32,115
        db 121,115,46,118,101,114,115,105,111,110,58,0,12,2,0,3,115,121,115,0,13,1,2,0,12,2,0,7,118,101,114,115
        db 105,111,110,0,9,1,1,2,12,2,0,6,116,105,110,121,112,121,0,0,36,1,1,2,47,0,1,0,21,0,0,0
        db 18,0,0,30,30,6,0,4,32,32,32,32,102,114,111,109,32,98,111,111,116,32,105,109,112,111,114,116,32,42,0,0
        db 12,2,0,6,105,109,112,111,114,116,0,0,13,1,2,0,12,2,0,4,98,111,111,116,0,0,0,0,31,0,2,1
        db 19,0,1,0,12,3,0,5,109,101,114,103,101,0,0,0,13,2,3,0,12,5,0,8,95,95,100,105,99,116,95,95
        db 0,0,0,0,13,3,5,0,15,4,0,0,31,1,3,2,19,1,2,1,18,0,0,1,30,5,0,6,100,101,102,32
        db 99,104,101,99,107,40,116,44,42,118,115,41,58,0,0,0,16,0,0,115,44,6,0,0,30,5,0,6,100,101,102,32
        db 99,104,101,99,107,40,116,44,42,118,115,41,58,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112
        db 121,0,0,0,33,1,0,0,12,1,0,5,99,104,101,99,107,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2
        db 12,3,0,1,42,0,0,0,9,2,0,3,30,9,0,7,32,32,32,32,105,102,32,118,115,91,48,93,32,61,61,32
        db 78,111,110,101,58,32,114,101,116,117,114,110,32,84,114,117,101,0,0,0,11,4,0,0,0,0,0,0,0,0,0,0
        db 9,3,2,4,28,4,0,0,23,3,3,4,21,3,0,0,18,0,0,6,11,3,0,0,0,0,0,0,0,0,240,63
        db 20,3,0,0,18,0,0,1,30,9,0,8,32,32,32,32,105,102,32,116,46,116,121,112,101,32,105,110,32,118,115,58
        db 32,114,101,116,117,114,110,32,84,114,117,101,0,0,0,0,12,5,0,4,116,121,112,101,0,0,0,0,9,4,1,5
        db 36,3,2,4,21,3,0,0,18,0,0,6,11,3,0,0,0,0,0,0,0,0,240,63,20,3,0,0,18,0,0,1
        db 30,14,0,9,32,32,32,32,105,102,32,116,46,116,121,112,101,32,61,61,32,39,115,121,109,98,111,108,39,32,97,110
        db 100,32,116,46,118,97,108,32,105,110,32,118,115,58,32,114,101,116,117,114,110,32,84,114,117,101,0,0,12,4,0,4
        db 116,121,112,101,0,0,0,0,9,3,1,4,12,4,0,6,115,121,109,98,111,108,0,0,23,3,3,4,21,3,0,0
        db 18,0,0,5,12,5,0,3,118,97,108,0,9,4,1,5,36,3,2,4,21,3,0,0,18,0,0,6,11,3,0,0
        db 0,0,0,0,0,0,240,63,20,3,0,0,18,0,0,1,30,5,0,10,32,32,32,32,114,101,116,117,114,110,32,70
        db 97,108,115,101,0,0,0,0,11,3,0,0,0,0,0,0,0,0,0,0,20,3,0,0,0,0,0,0,12,1,0,5
        db 99,104,101,99,107,0,0,0,14,1,0,0,30,4,0,12,100,101,102,32,116,119,101,97,107,40,107,44,118,41,58,0
        db 16,1,0,102,44,10,0,0,30,4,0,12,100,101,102,32,116,119,101,97,107,40,107,44,118,41,58,0,12,1,0,13
        db 99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,5,116,119,101,97,107,0,0,0
        db 34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,30,8,0,13,32,32,32,32,80,46,115,116
        db 97,99,107,46,97,112,112,101,110,100,40,40,107,44,100,109,97,112,91,107,93,41,41,0,12,5,0,1,80,0,0,0
        db 13,4,5,0,12,5,0,5,115,116,97,99,107,0,0,0,9,4,4,5,12,5,0,6,97,112,112,101,110,100,0,0
        db 9,4,4,5,15,6,1,0,12,8,0,4,100,109,97,112,0,0,0,0,13,7,8,0,9,7,7,1,27,5,6,2
        db 31,3,5,1,19,3,4,3,30,7,0,14,32,32,32,32,105,102,32,118,58,32,100,109,97,112,91,107,93,32,61,32
        db 111,109,97,112,91,107,93,0,21,2,0,0,18,0,0,12,12,4,0,4,100,109,97,112,0,0,0,0,13,3,4,0
        db 12,5,0,4,111,109,97,112,0,0,0,0,13,4,5,0,9,4,4,1,10,3,1,4,18,0,0,31,30,11,0,15
        db 32,32,32,32,101,108,115,101,58,32,100,109,97,112,91,107,93,32,61,32,123,39,108,98,112,39,58,48,44,39,110,117
        db 100,39,58,105,116,115,101,108,102,125,0,0,12,4,0,4,100,109,97,112,0,0,0,0,13,3,4,0,12,5,0,3
        db 108,98,112,0,11,6,0,0,0,0,0,0,0,0,0,0,12,7,0,3,110,117,100,0,12,9,0,6,105,116,115,101
        db 108,102,0,0,13,8,9,0,26,4,5,4,10,3,1,4,18,0,0,1,0,0,0,0,12,2,0,5,116,119,101,97
        db 107,0,0,0,14,2,1,0,30,4,0,16,100,101,102,32,114,101,115,116,111,114,101,40,41,58,0,0,16,2,0,57
        db 44,6,0,0,30,4,0,16,100,101,102,32,114,101,115,116,111,114,101,40,41,58,0,0,12,1,0,13,99,111,114,101
        db 47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,7,114,101,115,116,111,114,101,0,34,1,0,0
        db 30,6,0,17,32,32,32,32,107,44,118,32,61,32,80,46,115,116,97,99,107,46,112,111,112,40,41,0,12,3,0,1
        db 80,0,0,0,13,2,3,0,12,3,0,5,115,116,97,99,107,0,0,0,9,2,2,3,12,3,0,3,112,111,112,0
        db 9,2,2,3,31,1,0,0,19,1,2,1,11,4,0,0,0,0,0,0,0,0,0,0,9,3,1,4,15,2,3,0
        db 11,5,0,0,0,0,0,0,0,0,240,63,9,4,1,5,15,3,4,0,30,4,0,18,32,32,32,32,100,109,97,112
        db 91,107,93,32,61,32,118,0,12,4,0,4,100,109,97,112,0,0,0,0,13,1,4,0,10,1,2,3,0,0,0,0
        db 12,3,0,7,114,101,115,116,111,114,101,0,14,3,2,0,30,3,0,20,100,101,102,32,99,112,121,40,100,41,58,0
        db 16,3,0,46,44,6,0,0,30,3,0,20,100,101,102,32,99,112,121,40,100,41,58,0,12,1,0,13,99,111,114,101
        db 47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,3,99,112,121,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,30,3,0,21,32,32,32,32,114,32,61,32,123,125,0,0,26,3,0,0,15,2,3,0,30,7,0,22
        db 32,32,32,32,102,111,114,32,107,32,105,110,32,100,58,32,114,91,107,93,32,61,32,100,91,107,93,0,11,4,0,0
        db 0,0,0,0,0,0,0,0,42,3,1,4,18,0,0,4,9,5,1,3,10,2,3,5,18,0,255,252,30,4,0,23
        db 32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0,20,2,0,0,0,0,0,0,12,4,0,3,99,112,121,0
        db 14,4,3,0,30,4,0,25,99,108,97,115,115,32,80,68,97,116,97,58,0,0,0,0,26,4,0,0,12,5,0,5
        db 80,68,97,116,97,0,0,0,14,5,4,0,12,7,0,7,115,101,116,109,101,116,97,0,13,6,7,0,15,7,4,0
        db 12,9,0,6,111,98,106,101,99,116,0,0,13,8,9,0,31,5,7,2,19,5,6,5,16,5,0,106,44,6,0,0
        db 30,9,0,26,32,32,32,32,100,101,102,32,95,95,105,110,105,116,95,95,40,115,101,108,102,44,115,44,116,111,107,101
        db 110,115,41,58,0,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0
        db 12,1,0,8,95,95,105,110,105,116,95,95,0,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0
        db 9,2,0,3,28,4,0,0,9,3,0,4,30,5,0,27,32,32,32,32,32,32,32,32,115,101,108,102,46,115,32,61
        db 32,115,0,0,12,4,0,1,115,0,0,0,10,1,4,2,30,8,0,28,32,32,32,32,32,32,32,32,115,101,108,102
        db 46,116,111,107,101,110,115,32,61,32,116,111,107,101,110,115,0,0,0,0,12,4,0,6,116,111,107,101,110,115,0,0
        db 10,1,4,3,30,6,0,29,32,32,32,32,32,32,32,32,115,101,108,102,46,112,111,115,32,61,32,48,0,0,0,0
        db 11,4,0,0,0,0,0,0,0,0,0,0,12,5,0,3,112,111,115,0,10,1,5,4,30,7,0,30,32,32,32,32
        db 32,32,32,32,115,101,108,102,46,116,111,107,101,110,32,61,32,78,111,110,101,0,0,0,28,4,0,0,12,5,0,5
        db 116,111,107,101,110,0,0,0,10,1,5,4,30,6,0,31,32,32,32,32,32,32,32,32,115,101,108,102,46,115,116,97
        db 99,107,32,61,32,91,93,0,27,4,0,0,12,5,0,5,115,116,97,99,107,0,0,0,10,1,5,4,30,7,0,32
        db 32,32,32,32,32,32,32,32,115,101,108,102,46,95,116,101,114,109,105,110,97,108,32,61,32,48,0,0,11,4,0,0
        db 0,0,0,0,0,0,0,0,12,5,0,9,95,116,101,114,109,105,110,97,108,0,0,0,10,1,5,4,0,0,0,0
        db 12,6,0,8,95,95,105,110,105,116,95,95,0,0,0,0,10,4,6,5,16,6,0,88,44,7,0,0,30,5,0,33
        db 32,32,32,32,100,101,102,32,105,110,105,116,40,115,101,108,102,41,58,0,12,1,0,13,99,111,114,101,47,112,97,114
        db 115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,4,105,110,105,116,0,0,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,30,7,0,34,32,32,32,32,32,32,32,32,103,108,111,98,97,108,32,111,109,97,112,44,100,109,97,112
        db 0,0,0,0,30,8,0,35,32,32,32,32,32,32,32,32,111,109,97,112,32,61,32,99,112,121,40,98,97,115,101,95
        db 100,109,97,112,41,0,0,0,12,2,0,4,111,109,97,112,0,0,0,0,12,5,0,3,99,112,121,0,13,4,5,0
        db 12,6,0,9,98,97,115,101,95,100,109,97,112,0,0,0,13,5,6,0,31,3,5,1,19,3,4,3,14,2,3,0
        db 30,8,0,36,32,32,32,32,32,32,32,32,100,109,97,112,32,61,32,99,112,121,40,98,97,115,101,95,100,109,97,112
        db 41,0,0,0,12,2,0,4,100,109,97,112,0,0,0,0,12,5,0,3,99,112,121,0,13,4,5,0,12,6,0,9
        db 98,97,115,101,95,100,109,97,112,0,0,0,13,5,6,0,31,3,5,1,19,3,4,3,14,2,3,0,30,6,0,37
        db 32,32,32,32,32,32,32,32,115,101,108,102,46,97,100,118,97,110,99,101,40,41,0,0,12,4,0,7,97,100,118,97
        db 110,99,101,0,9,3,1,4,31,2,0,0,19,2,3,2,0,0,0,0,12,7,0,4,105,110,105,116,0,0,0,0
        db 10,4,7,6,16,7,1,22,44,12,0,0,30,8,0,38,32,32,32,32,100,101,102,32,97,100,118,97,110,99,101,40
        db 115,101,108,102,44,118,97,108,61,78,111,110,101,41,58,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112
        db 121,0,0,0,33,1,0,0,12,1,0,7,97,100,118,97,110,99,101,0,34,1,0,0,28,2,0,0,9,1,0,2
        db 28,2,0,0,28,3,0,0,32,2,0,3,30,10,0,39,32,32,32,32,32,32,32,32,105,102,32,110,111,116,32,99
        db 104,101,99,107,40,115,101,108,102,46,116,111,107,101,110,44,118,97,108,41,58,0,0,0,12,6,0,5,99,104,101,99
        db 107,0,0,0,13,5,6,0,12,8,0,5,116,111,107,101,110,0,0,0,9,6,1,8,15,7,2,0,31,4,6,2
        db 19,4,5,4,47,3,4,0,21,3,0,0,18,0,0,30,30,12,0,40,32,32,32,32,32,32,32,32,32,32,32,32
        db 101,114,114,111,114,40,39,101,120,112,101,99,116,101,100,32,39,43,118,97,108,44,115,101,108,102,46,116,111,107,101,110
        db 41,0,0,0,12,5,0,5,101,114,114,111,114,0,0,0,13,4,5,0,12,5,0,9,101,120,112,101,99,116,101,100
        db 32,0,0,0,1,5,5,2,12,7,0,5,116,111,107,101,110,0,0,0,9,6,1,7,31,3,5,2,19,3,4,3
        db 18,0,0,1,30,10,0,41,32,32,32,32,32,32,32,32,105,102,32,115,101,108,102,46,112,111,115,32,60,32,108,101
        db 110,40,115,101,108,102,46,116,111,107,101,110,115,41,58,0,12,4,0,3,112,111,115,0,9,3,1,4,12,6,0,3
        db 108,101,110,0,13,5,6,0,12,7,0,6,116,111,107,101,110,115,0,0,9,6,1,7,31,4,6,1,19,4,5,4
        db 25,3,3,4,21,3,0,0,18,0,0,40,30,10,0,42,32,32,32,32,32,32,32,32,32,32,32,32,116,32,61,32
        db 115,101,108,102,46,116,111,107,101,110,115,91,115,101,108,102,46,112,111,115,93,0,0,0,12,5,0,6,116,111,107,101
        db 110,115,0,0,9,4,1,5,12,6,0,3,112,111,115,0,9,5,1,6,9,4,4,5,15,3,4,0,30,7,0,43
        db 32,32,32,32,32,32,32,32,32,32,32,32,115,101,108,102,46,112,111,115,32,43,61,32,49,0,0,0,12,5,0,3
        db 112,111,115,0,9,4,1,5,11,5,0,0,0,0,0,0,0,0,240,63,1,4,4,5,12,5,0,3,112,111,115,0
        db 10,1,5,4,18,0,0,32,30,11,0,45,32,32,32,32,32,32,32,32,32,32,32,32,116,32,61,32,84,111,107,101
        db 110,40,40,48,44,48,41,44,39,101,111,102,39,44,39,101,111,102,39,41,0,0,0,0,12,6,0,5,84,111,107,101
        db 110,0,0,0,13,5,6,0,11,9,0,0,0,0,0,0,0,0,0,0,11,10,0,0,0,0,0,0,0,0,0,0
        db 27,6,9,2,12,7,0,3,101,111,102,0,12,8,0,3,101,111,102,0,31,4,6,3,19,4,5,4,15,3,4,0
        db 18,0,0,1,30,7,0,46,32,32,32,32,32,32,32,32,115,101,108,102,46,116,111,107,101,110,32,61,32,100,111,40
        db 116,41,0,0,12,6,0,2,100,111,0,0,13,5,6,0,15,6,3,0,31,4,6,1,19,4,5,4,12,5,0,5
        db 116,111,107,101,110,0,0,0,10,1,5,4,30,7,0,48,32,32,32,32,32,32,32,32,115,101,108,102,46,95,116,101
        db 114,109,105,110,97,108,32,43,61,32,49,0,12,5,0,9,95,116,101,114,109,105,110,97,108,0,0,0,9,4,1,5
        db 11,5,0,0,0,0,0,0,0,0,240,63,1,4,4,5,12,5,0,9,95,116,101,114,109,105,110,97,108,0,0,0
        db 10,1,5,4,30,14,0,49,32,32,32,32,32,32,32,32,105,102,32,99,104,101,99,107,40,115,101,108,102,46,116,111
        db 107,101,110,44,39,110,108,39,44,39,101,111,102,39,44,39,59,39,44,39,100,101,100,101,110,116,39,41,58,0,0,0
        db 12,6,0,5,99,104,101,99,107,0,0,0,13,5,6,0,12,11,0,5,116,111,107,101,110,0,0,0,9,6,1,11
        db 12,7,0,2,110,108,0,0,12,8,0,3,101,111,102,0,12,9,0,1,59,0,0,0,12,10,0,6,100,101,100,101
        db 110,116,0,0,31,4,6,5,19,4,5,4,21,4,0,0,18,0,0,19,30,8,0,50,32,32,32,32,32,32,32,32
        db 32,32,32,32,115,101,108,102,46,95,116,101,114,109,105,110,97,108,32,61,32,48,0,0,11,4,0,0,0,0,0,0
        db 0,0,0,0,12,5,0,9,95,116,101,114,109,105,110,97,108,0,0,0,10,1,5,4,18,0,0,1,30,5,0,51
        db 32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0,20,3,0,0,0,0,0,0,12,8,0,7
        db 97,100,118,97,110,99,101,0,10,4,8,7,16,8,0,74,44,7,0,0,30,6,0,53,32,32,32,32,100,101,102,32
        db 116,101,114,109,105,110,97,108,40,115,101,108,102,41,58,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112
        db 121,0,0,0,33,1,0,0,12,1,0,8,116,101,114,109,105,110,97,108,0,0,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,30,8,0,54,32,32,32,32,32,32,32,32,105,102,32,115,101,108,102,46,95,116,101,114,109,105,110,97
        db 108,32,62,32,49,58,0,0,11,2,0,0,0,0,0,0,0,0,240,63,12,4,0,9,95,116,101,114,109,105,110,97
        db 108,0,0,0,9,3,1,4,25,2,2,3,21,2,0,0,18,0,0,32,30,13,0,55,32,32,32,32,32,32,32,32
        db 32,32,32,32,101,114,114,111,114,40,39,105,110,118,97,108,105,100,32,115,116,97,116,101,109,101,110,116,39,44,115,101
        db 108,102,46,116,111,107,101,110,41,0,0,0,12,4,0,5,101,114,114,111,114,0,0,0,13,3,4,0,12,4,0,17
        db 105,110,118,97,108,105,100,32,115,116,97,116,101,109,101,110,116,0,0,0,12,6,0,5,116,111,107,101,110,0,0,0
        db 9,5,1,6,31,2,4,2,19,2,3,2,18,0,0,1,0,0,0,0,12,9,0,8,116,101,114,109,105,110,97,108
        db 0,0,0,0,10,4,9,8,30,5,0,57,100,101,102,32,101,114,114,111,114,40,99,116,120,44,116,41,58,0,0,0
        db 16,4,0,54,44,9,0,0,30,5,0,57,100,101,102,32,101,114,114,111,114,40,99,116,120,44,116,41,58,0,0,0
        db 12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,5,101,114,114,111
        db 114,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,30,9,0,58,32,32,32,32
        db 116,111,107,101,110,105,122,101,46,117,95,101,114,114,111,114,40,99,116,120,44,80,46,115,44,116,46,112,111,115,41,0
        db 12,5,0,8,116,111,107,101,110,105,122,101,0,0,0,0,13,4,5,0,12,5,0,7,117,95,101,114,114,111,114,0
        db 9,4,4,5,15,5,1,0,12,8,0,1,80,0,0,0,13,6,8,0,12,8,0,1,115,0,0,0,9,6,6,8
        db 12,8,0,3,112,111,115,0,9,7,2,8,31,3,5,3,19,3,4,3,0,0,0,0,12,9,0,5,101,114,114,111
        db 114,0,0,0,14,9,4,0,30,3,0,60,100,101,102,32,110,117,100,40,116,41,58,0,16,9,0,31,44,5,0,0
        db 30,3,0,60,100,101,102,32,110,117,100,40,116,41,58,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112
        db 121,0,0,0,33,1,0,0,12,1,0,3,110,117,100,0,34,1,0,0,28,2,0,0,9,1,0,2,30,5,0,63
        db 32,32,32,32,114,101,116,117,114,110,32,116,46,110,117,100,40,116,41,0,12,4,0,3,110,117,100,0,9,3,1,4
        db 15,4,1,0,31,2,4,1,19,2,3,2,20,2,0,0,0,0,0,0,12,10,0,3,110,117,100,0,14,10,9,0
        db 30,5,0,64,100,101,102,32,108,101,100,40,116,44,108,101,102,116,41,58,0,0,0,0,16,10,0,38,44,7,0,0
        db 30,5,0,64,100,101,102,32,108,101,100,40,116,44,108,101,102,116,41,58,0,0,0,0,12,1,0,13,99,111,114,101
        db 47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,3,108,101,100,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,28,3,0,0,9,2,0,3,30,7,0,67,32,32,32,32,114,101,116,117,114,110,32,116,46,108,101,100
        db 40,116,44,108,101,102,116,41,0,0,0,0,12,5,0,3,108,101,100,0,9,4,1,5,15,5,1,0,15,6,2,0
        db 31,3,5,2,19,3,4,3,20,3,0,0,0,0,0,0,12,11,0,3,108,101,100,0,14,11,10,0,30,4,0,68
        db 100,101,102,32,103,101,116,95,108,98,112,40,116,41,58,0,16,11,0,30,44,4,0,0,30,4,0,68,100,101,102,32
        db 103,101,116,95,108,98,112,40,116,41,58,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0
        db 33,1,0,0,12,1,0,7,103,101,116,95,108,98,112,0,34,1,0,0,28,2,0,0,9,1,0,2,30,5,0,71
        db 32,32,32,32,114,101,116,117,114,110,32,116,46,108,98,112,0,0,0,0,12,3,0,3,108,98,112,0,9,2,1,3
        db 20,2,0,0,0,0,0,0,12,12,0,7,103,101,116,95,108,98,112,0,14,12,11,0,30,5,0,72,100,101,102,32
        db 103,101,116,95,105,116,101,109,115,40,116,41,58,0,0,0,16,12,0,33,44,4,0,0,30,5,0,72,100,101,102,32
        db 103,101,116,95,105,116,101,109,115,40,116,41,58,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112
        db 121,0,0,0,33,1,0,0,12,1,0,9,103,101,116,95,105,116,101,109,115,0,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,30,5,0,75,32,32,32,32,114,101,116,117,114,110,32,116,46,105,116,101,109,115,0,0,12,3,0,5
        db 105,116,101,109,115,0,0,0,9,2,1,3,20,2,0,0,0,0,0,0,12,13,0,9,103,101,116,95,105,116,101,109
        db 115,0,0,0,14,13,12,0,30,6,0,77,100,101,102,32,101,120,112,114,101,115,115,105,111,110,40,114,98,112,41,58
        db 0,0,0,0,16,13,0,135,44,9,0,0,30,6,0,77,100,101,102,32,101,120,112,114,101,115,115,105,111,110,40,114
        db 98,112,41,58,0,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0
        db 12,1,0,10,101,120,112,114,101,115,115,105,111,110,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,4,0,78
        db 32,32,32,32,116,32,61,32,80,46,116,111,107,101,110,0,12,4,0,1,80,0,0,0,13,3,4,0,12,4,0,5
        db 116,111,107,101,110,0,0,0,9,3,3,4,15,2,3,0,30,4,0,79,32,32,32,32,97,100,118,97,110,99,101,40
        db 41,0,0,0,12,5,0,7,97,100,118,97,110,99,101,0,13,4,5,0,31,3,0,0,19,3,4,3,30,5,0,80
        db 32,32,32,32,108,101,102,116,32,61,32,110,117,100,40,116,41,0,0,0,12,6,0,3,110,117,100,0,13,5,6,0
        db 15,6,2,0,31,4,6,1,19,4,5,4,15,3,4,0,30,9,0,81,32,32,32,32,119,104,105,108,101,32,114,98
        db 112,32,60,32,103,101,116,95,108,98,112,40,80,46,116,111,107,101,110,41,58,0,0,0,12,7,0,7,103,101,116,95
        db 108,98,112,0,13,6,7,0,12,8,0,1,80,0,0,0,13,7,8,0,12,8,0,5,116,111,107,101,110,0,0,0
        db 9,7,7,8,31,5,7,1,19,5,6,5,25,4,1,5,21,4,0,0,18,0,0,44,30,5,0,82,32,32,32,32
        db 32,32,32,32,116,32,61,32,80,46,116,111,107,101,110,0,12,5,0,1,80,0,0,0,13,4,5,0,12,5,0,5
        db 116,111,107,101,110,0,0,0,9,4,4,5,15,2,4,0,30,5,0,83,32,32,32,32,32,32,32,32,97,100,118,97
        db 110,99,101,40,41,0,0,0,12,6,0,7,97,100,118,97,110,99,101,0,13,5,6,0,31,4,0,0,19,4,5,4
        db 30,7,0,84,32,32,32,32,32,32,32,32,108,101,102,116,32,61,32,108,101,100,40,116,44,108,101,102,116,41,0,0
        db 12,6,0,3,108,101,100,0,13,5,6,0,15,6,2,0,15,7,3,0,31,4,6,2,19,4,5,4,15,3,4,0
        db 18,0,255,198,30,4,0,85,32,32,32,32,114,101,116,117,114,110,32,108,101,102,116,0,20,3,0,0,0,0,0,0
        db 12,14,0,10,101,120,112,114,101,115,115,105,111,110,0,0,14,14,13,0,30,6,0,87,100,101,102,32,105,110,102,105
        db 120,95,108,101,100,40,116,44,108,101,102,116,41,58,0,0,16,14,0,58,44,9,0,0,30,6,0,87,100,101,102,32
        db 105,110,102,105,120,95,108,101,100,40,116,44,108,101,102,116,41,58,0,0,12,1,0,13,99,111,114,101,47,112,97,114
        db 115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,9,105,110,102,105,120,95,108,101,100,0,0,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,30,10,0,88,32,32,32,32,116,46,105,116,101,109,115,32
        db 61,32,91,108,101,102,116,44,101,120,112,114,101,115,115,105,111,110,40,116,46,98,112,41,93,0,0,0,15,4,2,0
        db 12,7,0,10,101,120,112,114,101,115,115,105,111,110,0,0,13,6,7,0,12,8,0,2,98,112,0,0,9,7,1,8
        db 31,5,7,1,19,5,6,5,27,3,4,2,12,4,0,5,105,116,101,109,115,0,0,0,10,1,4,3,30,4,0,89
        db 32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0,12,15,0,9,105,110,102,105
        db 120,95,108,101,100,0,0,0,14,15,14,0,30,6,0,90,100,101,102,32,105,110,102,105,120,95,105,115,40,116,44,108
        db 101,102,116,41,58,0,0,0,16,15,0,113,44,9,0,0,30,6,0,90,100,101,102,32,105,110,102,105,120,95,105,115
        db 40,116,44,108,101,102,116,41,58,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0
        db 33,1,0,0,12,1,0,8,105,110,102,105,120,95,105,115,0,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2
        db 28,3,0,0,9,2,0,3,30,8,0,91,32,32,32,32,105,102,32,99,104,101,99,107,40,80,46,116,111,107,101,110
        db 44,39,110,111,116,39,41,58,0,0,0,0,12,5,0,5,99,104,101,99,107,0,0,0,13,4,5,0,12,7,0,1
        db 80,0,0,0,13,5,7,0,12,7,0,5,116,111,107,101,110,0,0,0,9,5,5,7,12,6,0,3,110,111,116,0
        db 31,3,5,2,19,3,4,3,21,3,0,0,18,0,0,30,30,6,0,92,32,32,32,32,32,32,32,32,116,46,118,97
        db 108,32,61,32,39,105,115,110,111,116,39,0,12,3,0,5,105,115,110,111,116,0,0,0,12,4,0,3,118,97,108,0
        db 10,1,4,3,30,6,0,93,32,32,32,32,32,32,32,32,97,100,118,97,110,99,101,40,39,110,111,116,39,41,0,0
        db 12,5,0,7,97,100,118,97,110,99,101,0,13,4,5,0,12,5,0,3,110,111,116,0,31,3,5,1,19,3,4,3
        db 18,0,0,1,30,10,0,94,32,32,32,32,116,46,105,116,101,109,115,32,61,32,91,108,101,102,116,44,101,120,112,114
        db 101,115,115,105,111,110,40,116,46,98,112,41,93,0,0,0,15,4,2,0,12,7,0,10,101,120,112,114,101,115,115,105
        db 111,110,0,0,13,6,7,0,12,8,0,2,98,112,0,0,9,7,1,8,31,5,7,1,19,5,6,5,27,3,4,2
        db 12,4,0,5,105,116,101,109,115,0,0,0,10,1,4,3,30,4,0,95,32,32,32,32,114,101,116,117,114,110,32,116
        db 0,0,0,0,20,1,0,0,0,0,0,0,12,16,0,8,105,110,102,105,120,95,105,115,0,0,0,0,14,16,15,0
        db 30,6,0,96,100,101,102,32,105,110,102,105,120,95,110,111,116,40,116,44,108,101,102,116,41,58,0,0,16,16,0,84
        db 44,9,0,0,30,6,0,96,100,101,102,32,105,110,102,105,120,95,110,111,116,40,116,44,108,101,102,116,41,58,0,0
        db 12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,9,105,110,102,105
        db 120,95,110,111,116,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,30,5,0,97
        db 32,32,32,32,97,100,118,97,110,99,101,40,39,105,110,39,41,0,0,0,12,5,0,7,97,100,118,97,110,99,101,0
        db 13,4,5,0,12,5,0,2,105,110,0,0,31,3,5,1,19,3,4,3,30,5,0,98,32,32,32,32,116,46,118,97
        db 108,32,61,32,39,110,111,116,105,110,39,0,12,3,0,5,110,111,116,105,110,0,0,0,12,4,0,3,118,97,108,0
        db 10,1,4,3,30,10,0,99,32,32,32,32,116,46,105,116,101,109,115,32,61,32,91,108,101,102,116,44,101,120,112,114
        db 101,115,115,105,111,110,40,116,46,98,112,41,93,0,0,0,15,4,2,0,12,7,0,10,101,120,112,114,101,115,115,105
        db 111,110,0,0,13,6,7,0,12,8,0,2,98,112,0,0,9,7,1,8,31,5,7,1,19,5,6,5,27,3,4,2
        db 12,4,0,5,105,116,101,109,115,0,0,0,10,1,4,3,30,4,0,100,32,32,32,32,114,101,116,117,114,110,32,116
        db 0,0,0,0,20,1,0,0,0,0,0,0,12,17,0,9,105,110,102,105,120,95,110,111,116,0,0,0,14,17,16,0
        db 30,7,0,101,100,101,102,32,105,110,102,105,120,95,116,117,112,108,101,40,116,44,108,101,102,116,41,58,0,0,0,0
        db 16,17,0,122,44,8,0,0,30,7,0,101,100,101,102,32,105,110,102,105,120,95,116,117,112,108,101,40,116,44,108,101
        db 102,116,41,58,0,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0
        db 12,1,0,11,105,110,102,105,120,95,116,117,112,108,101,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0
        db 9,2,0,3,30,7,0,102,32,32,32,32,114,32,61,32,101,120,112,114,101,115,115,105,111,110,40,116,46,98,112,41
        db 0,0,0,0,12,6,0,10,101,120,112,114,101,115,115,105,111,110,0,0,13,5,6,0,12,7,0,2,98,112,0,0
        db 9,6,1,7,31,4,6,1,19,4,5,4,15,3,4,0,30,6,0,103,32,32,32,32,105,102,32,108,101,102,116,46
        db 118,97,108,32,61,61,32,39,44,39,58,0,12,5,0,3,118,97,108,0,9,4,2,5,12,5,0,1,44,0,0,0
        db 23,4,4,5,21,4,0,0,18,0,0,29,30,8,0,104,32,32,32,32,32,32,32,32,108,101,102,116,46,105,116,101
        db 109,115,46,97,112,112,101,110,100,40,114,41,0,0,0,0,12,6,0,5,105,116,101,109,115,0,0,0,9,5,2,6
        db 12,6,0,6,97,112,112,101,110,100,0,0,9,5,5,6,15,6,3,0,31,4,6,1,19,4,5,4,30,5,0,105
        db 32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,108,101,102,116,0,20,2,0,0,18,0,0,1,30,6,0,106
        db 32,32,32,32,116,46,105,116,101,109,115,32,61,32,91,108,101,102,116,44,114,93,0,0,15,5,2,0,15,6,3,0
        db 27,4,5,2,12,5,0,5,105,116,101,109,115,0,0,0,10,1,5,4,30,6,0,107,32,32,32,32,116,46,116,121
        db 112,101,32,61,32,39,116,117,112,108,101,39,0,0,0,0,12,4,0,5,116,117,112,108,101,0,0,0,12,5,0,4
        db 116,121,112,101,0,0,0,0,10,1,5,4,30,4,0,108,32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0
        db 20,1,0,0,0,0,0,0,12,18,0,11,105,110,102,105,120,95,116,117,112,108,101,0,14,18,17,0,30,3,0,109
        db 100,101,102,32,108,115,116,40,116,41,58,0,16,18,0,89,44,8,0,0,30,3,0,109,100,101,102,32,108,115,116,40
        db 116,41,58,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,3
        db 108,115,116,0,34,1,0,0,28,2,0,0,9,1,0,2,30,7,0,110,32,32,32,32,105,102,32,116,32,61,61,32
        db 78,111,110,101,58,32,114,101,116,117,114,110,32,91,93,0,28,3,0,0,23,2,1,3,21,2,0,0,18,0,0,4
        db 27,2,0,0,20,2,0,0,18,0,0,1,30,11,0,111,32,32,32,32,105,102,32,99,104,101,99,107,40,116,44,39
        db 44,39,44,39,116,117,112,108,101,39,44,39,115,116,97,116,101,109,101,110,116,115,39,41,58,0,0,0,12,4,0,5
        db 99,104,101,99,107,0,0,0,13,3,4,0,15,4,1,0,12,5,0,1,44,0,0,0,12,6,0,5,116,117,112,108
        db 101,0,0,0,12,7,0,10,115,116,97,116,101,109,101,110,116,115,0,0,31,2,4,4,19,2,3,2,21,2,0,0
        db 18,0,0,19,30,7,0,112,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,103,101,116,95,105,116,101,109,115
        db 40,116,41,0,12,4,0,9,103,101,116,95,105,116,101,109,115,0,0,0,13,3,4,0,15,4,1,0,31,2,4,1
        db 19,2,3,2,20,2,0,0,18,0,0,1,30,4,0,113,32,32,32,32,114,101,116,117,114,110,32,91,116,93,0,0
        db 15,3,1,0,27,2,3,1,20,2,0,0,0,0,0,0,12,19,0,3,108,115,116,0,14,19,18,0,30,5,0,114
        db 100,101,102,32,105,108,115,116,40,116,121,112,44,116,41,58,0,0,0,0,16,19,0,52,44,11,0,0,30,5,0,114
        db 100,101,102,32,105,108,115,116,40,116,121,112,44,116,41,58,0,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114
        db 115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,4,105,108,115,116,0,0,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,28,3,0,0,9,2,0,3,30,10,0,115,32,32,32,32,114,101,116,117,114,110,32,84,111,107,101,110
        db 40,116,46,112,111,115,44,116,121,112,44,116,121,112,44,108,115,116,40,116,41,41,0,0,12,5,0,5,84,111,107,101
        db 110,0,0,0,13,4,5,0,12,9,0,3,112,111,115,0,9,5,2,9,15,6,1,0,15,7,1,0,12,10,0,3
        db 108,115,116,0,13,9,10,0,15,10,2,0,31,8,10,1,19,8,9,8,31,3,5,4,19,3,4,3,20,3,0,0
        db 0,0,0,0,12,20,0,4,105,108,115,116,0,0,0,0,14,20,19,0,30,6,0,117,100,101,102,32,99,97,108,108
        db 95,108,101,100,40,116,44,108,101,102,116,41,58,0,0,0,16,20,0,199,44,11,0,0,30,6,0,117,100,101,102,32
        db 99,97,108,108,95,108,101,100,40,116,44,108,101,102,116,41,58,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114
        db 115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,8,99,97,108,108,95,108,101,100,0,0,0,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,30,10,0,118,32,32,32,32,114,32,61,32,84,111,107,101
        db 110,40,116,46,112,111,115,44,39,99,97,108,108,39,44,39,36,39,44,91,108,101,102,116,93,41,0,0,12,6,0,5
        db 84,111,107,101,110,0,0,0,13,5,6,0,12,10,0,3,112,111,115,0,9,6,1,10,12,7,0,4,99,97,108,108
        db 0,0,0,0,12,8,0,1,36,0,0,0,15,10,2,0,27,9,10,1,31,4,6,4,19,4,5,4,15,3,4,0
        db 30,9,0,119,32,32,32,32,119,104,105,108,101,32,110,111,116,32,99,104,101,99,107,40,80,46,116,111,107,101,110,44
        db 39,41,39,41,58,0,0,0,12,7,0,5,99,104,101,99,107,0,0,0,13,6,7,0,12,9,0,1,80,0,0,0
        db 13,7,9,0,12,9,0,5,116,111,107,101,110,0,0,0,9,7,7,9,12,8,0,1,41,0,0,0,31,5,7,2
        db 19,5,6,5,47,4,5,0,21,4,0,0,18,0,0,99,30,6,0,120,32,32,32,32,32,32,32,32,116,119,101,97
        db 107,40,39,44,39,44,48,41,0,0,0,0,12,6,0,5,116,119,101,97,107,0,0,0,13,5,6,0,12,6,0,1
        db 44,0,0,0,11,7,0,0,0,0,0,0,0,0,0,0,31,4,6,2,19,4,5,4,30,10,0,121,32,32,32,32
        db 32,32,32,32,114,46,105,116,101,109,115,46,97,112,112,101,110,100,40,101,120,112,114,101,115,115,105,111,110,40,48,41
        db 41,0,0,0,12,6,0,5,105,116,101,109,115,0,0,0,9,5,3,6,12,6,0,6,97,112,112,101,110,100,0,0
        db 9,5,5,6,12,8,0,10,101,120,112,114,101,115,115,105,111,110,0,0,13,7,8,0,11,8,0,0,0,0,0,0
        db 0,0,0,0,31,6,8,1,19,6,7,6,31,4,6,1,19,4,5,4,30,11,0,122,32,32,32,32,32,32,32,32
        db 105,102,32,80,46,116,111,107,101,110,46,118,97,108,32,61,61,32,39,44,39,58,32,97,100,118,97,110,99,101,40,39
        db 44,39,41,0,12,5,0,1,80,0,0,0,13,4,5,0,12,5,0,5,116,111,107,101,110,0,0,0,9,4,4,5
        db 12,5,0,3,118,97,108,0,9,4,4,5,12,5,0,1,44,0,0,0,23,4,4,5,21,4,0,0,18,0,0,10
        db 12,6,0,7,97,100,118,97,110,99,101,0,13,5,6,0,12,6,0,1,44,0,0,0,31,4,6,1,19,4,5,4
        db 18,0,0,1,30,5,0,123,32,32,32,32,32,32,32,32,114,101,115,116,111,114,101,40,41,0,0,0,12,6,0,7
        db 114,101,115,116,111,114,101,0,13,5,6,0,31,4,0,0,19,4,5,4,18,0,255,141,30,5,0,124,32,32,32,32
        db 97,100,118,97,110,99,101,40,34,41,34,41,0,0,0,0,12,6,0,7,97,100,118,97,110,99,101,0,13,5,6,0
        db 12,6,0,1,41,0,0,0,31,4,6,1,19,4,5,4,30,4,0,125,32,32,32,32,114,101,116,117,114,110,32,114
        db 0,0,0,0,20,3,0,0,0,0,0,0,12,21,0,8,99,97,108,108,95,108,101,100,0,0,0,0,14,21,20,0
        db 30,6,0,126,100,101,102,32,103,101,116,95,108,101,100,40,116,44,108,101,102,116,41,58,0,0,0,0,16,21,1,149
        db 44,17,0,0,30,6,0,126,100,101,102,32,103,101,116,95,108,101,100,40,116,44,108,101,102,116,41,58,0,0,0,0
        db 12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,7,103,101,116,95
        db 108,101,100,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,30,10,0,127,32,32,32,32
        db 114,32,61,32,84,111,107,101,110,40,116,46,112,111,115,44,39,103,101,116,39,44,39,46,39,44,91,108,101,102,116,93
        db 41,0,0,0,12,6,0,5,84,111,107,101,110,0,0,0,13,5,6,0,12,10,0,3,112,111,115,0,9,6,1,10
        db 12,7,0,3,103,101,116,0,12,8,0,1,46,0,0,0,15,10,2,0,27,9,10,1,31,4,6,4,19,4,5,4
        db 15,3,4,0,30,5,0,128,32,32,32,32,105,116,101,109,115,32,61,32,32,91,108,101,102,116,93,0,15,6,2,0
        db 27,5,6,1,15,4,5,0,30,5,0,129,32,32,32,32,109,111,114,101,32,61,32,70,97,108,115,101,0,0,0,0
        db 11,6,0,0,0,0,0,0,0,0,0,0,15,5,6,0,30,9,0,130,32,32,32,32,119,104,105,108,101,32,110,111
        db 116,32,99,104,101,99,107,40,80,46,116,111,107,101,110,44,39,93,39,41,58,0,0,0,12,9,0,5,99,104,101,99
        db 107,0,0,0,13,8,9,0,12,11,0,1,80,0,0,0,13,9,11,0,12,11,0,5,116,111,107,101,110,0,0,0
        db 9,9,9,11,12,10,0,1,93,0,0,0,31,7,9,2,19,7,8,7,47,6,7,0,21,6,0,0,18,0,0,167
        db 30,6,0,131,32,32,32,32,32,32,32,32,109,111,114,101,32,61,32,70,97,108,115,101,0,0,0,0,11,6,0,0
        db 0,0,0,0,0,0,0,0,15,5,6,0,30,8,0,132,32,32,32,32,32,32,32,32,105,102,32,99,104,101,99,107
        db 40,80,46,116,111,107,101,110,44,39,58,39,41,58,0,0,12,8,0,5,99,104,101,99,107,0,0,0,13,7,8,0
        db 12,10,0,1,80,0,0,0,13,8,10,0,12,10,0,5,116,111,107,101,110,0,0,0,9,8,8,10,12,9,0,1
        db 58,0,0,0,31,6,8,2,19,6,7,6,21,6,0,0,18,0,0,47,30,16,0,133,32,32,32,32,32,32,32,32
        db 32,32,32,32,105,116,101,109,115,46,97,112,112,101,110,100,40,84,111,107,101,110,40,80,46,116,111,107,101,110,46,112
        db 111,115,44,39,115,121,109,98,111,108,39,44,39,78,111,110,101,39,41,41,0,0,0,0,12,8,0,6,97,112,112,101
        db 110,100,0,0,9,7,4,8,12,10,0,5,84,111,107,101,110,0,0,0,13,9,10,0,12,13,0,1,80,0,0,0
        db 13,10,13,0,12,13,0,5,116,111,107,101,110,0,0,0,9,10,10,13,12,13,0,3,112,111,115,0,9,10,10,13
        db 12,11,0,6,115,121,109,98,111,108,0,0,12,12,0,4,78,111,110,101,0,0,0,0,31,8,10,3,19,8,9,8
        db 31,6,8,1,19,6,7,6,18,0,0,29,30,10,0,135,32,32,32,32,32,32,32,32,32,32,32,32,105,116,101,109
        db 115,46,97,112,112,101,110,100,40,101,120,112,114,101,115,115,105,111,110,40,48,41,41,0,12,8,0,6,97,112,112,101
        db 110,100,0,0,9,7,4,8,12,10,0,10,101,120,112,114,101,115,115,105,111,110,0,0,13,9,10,0,11,10,0,0
        db 0,0,0,0,0,0,0,0,31,8,10,1,19,8,9,8,31,6,8,1,19,6,7,6,18,0,0,1,30,8,0,136
        db 32,32,32,32,32,32,32,32,105,102,32,99,104,101,99,107,40,80,46,116,111,107,101,110,44,39,58,39,41,58,0,0
        db 12,8,0,5,99,104,101,99,107,0,0,0,13,7,8,0,12,10,0,1,80,0,0,0,13,8,10,0,12,10,0,5
        db 116,111,107,101,110,0,0,0,9,8,8,10,12,9,0,1,58,0,0,0,31,6,8,2,19,6,7,6,21,6,0,0
        db 18,0,0,29,30,7,0,137,32,32,32,32,32,32,32,32,32,32,32,32,97,100,118,97,110,99,101,40,39,58,39,41
        db 0,0,0,0,12,8,0,7,97,100,118,97,110,99,101,0,13,7,8,0,12,8,0,1,58,0,0,0,31,6,8,1
        db 19,6,7,6,30,6,0,138,32,32,32,32,32,32,32,32,32,32,32,32,109,111,114,101,32,61,32,84,114,117,101,0
        db 11,6,0,0,0,0,0,0,0,0,240,63,15,5,6,0,18,0,0,1,18,0,255,73,30,4,0,139,32,32,32,32
        db 105,102,32,109,111,114,101,58,0,0,0,0,21,5,0,0,18,0,0,46,30,15,0,140,32,32,32,32,32,32,32,32
        db 105,116,101,109,115,46,97,112,112,101,110,100,40,84,111,107,101,110,40,80,46,116,111,107,101,110,46,112,111,115,44,39
        db 115,121,109,98,111,108,39,44,39,78,111,110,101,39,41,41,0,0,0,0,12,8,0,6,97,112,112,101,110,100,0,0
        db 9,7,4,8,12,10,0,5,84,111,107,101,110,0,0,0,13,9,10,0,12,13,0,1,80,0,0,0,13,10,13,0
        db 12,13,0,5,116,111,107,101,110,0,0,0,9,10,10,13,12,13,0,3,112,111,115,0,9,10,10,13,12,11,0,6
        db 115,121,109,98,111,108,0,0,12,12,0,4,78,111,110,101,0,0,0,0,31,8,10,3,19,8,9,8,31,6,8,1
        db 19,6,7,6,18,0,0,1,30,6,0,141,32,32,32,32,105,102,32,108,101,110,40,105,116,101,109,115,41,32,62,32
        db 50,58,0,0,11,6,0,0,0,0,0,0,0,0,0,64,12,9,0,3,108,101,110,0,13,8,9,0,15,9,4,0
        db 31,7,9,1,19,7,8,7,25,6,6,7,21,6,0,0,18,0,0,41,30,15,0,142,32,32,32,32,32,32,32,32
        db 105,116,101,109,115,32,61,32,91,108,101,102,116,44,84,111,107,101,110,40,116,46,112,111,115,44,39,115,108,105,99,101
        db 39,44,39,58,39,44,105,116,101,109,115,91,49,58,93,41,93,0,0,0,15,7,2,0,12,10,0,5,84,111,107,101
        db 110,0,0,0,13,9,10,0,12,14,0,3,112,111,115,0,9,10,1,14,12,11,0,5,115,108,105,99,101,0,0,0
        db 12,12,0,1,58,0,0,0,11,15,0,0,0,0,0,0,0,0,240,63,28,16,0,0,27,14,15,2,9,13,4,14
        db 31,8,10,4,19,8,9,8,27,6,7,2,15,4,6,0,18,0,0,1,30,5,0,143,32,32,32,32,114,46,105,116
        db 101,109,115,32,61,32,105,116,101,109,115,0,12,6,0,5,105,116,101,109,115,0,0,0,10,3,6,4,30,5,0,144
        db 32,32,32,32,97,100,118,97,110,99,101,40,34,93,34,41,0,0,0,0,12,8,0,7,97,100,118,97,110,99,101,0
        db 13,7,8,0,12,8,0,1,93,0,0,0,31,6,8,1,19,6,7,6,30,4,0,145,32,32,32,32,114,101,116,117
        db 114,110,32,114,0,0,0,0,20,3,0,0,0,0,0,0,12,22,0,7,103,101,116,95,108,101,100,0,14,22,21,0
        db 30,6,0,146,100,101,102,32,100,111,116,95,108,101,100,40,116,44,108,101,102,116,41,58,0,0,0,0,16,22,0,77
        db 44,8,0,0,30,6,0,146,100,101,102,32,100,111,116,95,108,101,100,40,116,44,108,101,102,116,41,58,0,0,0,0
        db 12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,7,100,111,116,95
        db 108,101,100,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,30,7,0,147,32,32,32,32
        db 114,32,61,32,101,120,112,114,101,115,115,105,111,110,40,116,46,98,112,41,0,0,0,0,12,6,0,10,101,120,112,114
        db 101,115,115,105,111,110,0,0,13,5,6,0,12,7,0,2,98,112,0,0,9,6,1,7,31,4,6,1,19,4,5,4
        db 15,3,4,0,30,6,0,148,32,32,32,32,114,46,116,121,112,101,32,61,32,39,115,116,114,105,110,103,39,0,0,0
        db 12,4,0,6,115,116,114,105,110,103,0,0,12,5,0,4,116,121,112,101,0,0,0,0,10,3,5,4,30,6,0,149
        db 32,32,32,32,116,46,105,116,101,109,115,32,61,32,91,108,101,102,116,44,114,93,0,0,15,5,2,0,15,6,3,0
        db 27,4,5,2,12,5,0,5,105,116,101,109,115,0,0,0,10,1,5,4,30,4,0,150,32,32,32,32,114,101,116,117
        db 114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0,12,23,0,7,100,111,116,95,108,101,100,0,14,23,22,0
        db 30,4,0,152,100,101,102,32,105,116,115,101,108,102,40,116,41,58,0,0,16,23,0,26,44,3,0,0,30,4,0,152
        db 100,101,102,32,105,116,115,101,108,102,40,116,41,58,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112
        db 121,0,0,0,33,1,0,0,12,1,0,6,105,116,115,101,108,102,0,0,34,1,0,0,28,2,0,0,9,1,0,2
        db 30,4,0,153,32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0,12,24,0,6
        db 105,116,115,101,108,102,0,0,14,24,23,0,30,5,0,154,100,101,102,32,112,97,114,101,110,95,110,117,100,40,116,41
        db 58,0,0,0,16,24,0,88,44,6,0,0,30,5,0,154,100,101,102,32,112,97,114,101,110,95,110,117,100,40,116,41
        db 58,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,9
        db 112,97,114,101,110,95,110,117,100,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,5,0,155,32,32,32,32
        db 116,119,101,97,107,40,39,44,39,44,49,41,0,0,0,0,12,4,0,5,116,119,101,97,107,0,0,0,13,3,4,0
        db 12,4,0,1,44,0,0,0,11,5,0,0,0,0,0,0,0,0,240,63,31,2,4,2,19,2,3,2,30,6,0,156
        db 32,32,32,32,114,32,61,32,101,120,112,114,101,115,115,105,111,110,40,48,41,0,0,0,12,5,0,10,101,120,112,114
        db 101,115,115,105,111,110,0,0,13,4,5,0,11,5,0,0,0,0,0,0,0,0,0,0,31,3,5,1,19,3,4,3
        db 15,2,3,0,30,4,0,157,32,32,32,32,114,101,115,116,111,114,101,40,41,0,0,0,12,5,0,7,114,101,115,116
        db 111,114,101,0,13,4,5,0,31,3,0,0,19,3,4,3,30,5,0,158,32,32,32,32,97,100,118,97,110,99,101,40
        db 39,41,39,41,0,0,0,0,12,5,0,7,97,100,118,97,110,99,101,0,13,4,5,0,12,5,0,1,41,0,0,0
        db 31,3,5,1,19,3,4,3,30,4,0,159,32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0,20,2,0,0
        db 0,0,0,0,12,25,0,9,112,97,114,101,110,95,110,117,100,0,0,0,14,25,24,0,30,5,0,160,100,101,102,32
        db 108,105,115,116,95,110,117,100,40,116,41,58,0,0,0,0,16,25,1,132,44,10,0,0,30,5,0,160,100,101,102,32
        db 108,105,115,116,95,110,117,100,40,116,41,58,0,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112
        db 121,0,0,0,33,1,0,0,12,1,0,8,108,105,115,116,95,110,117,100,0,0,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,30,5,0,161,32,32,32,32,116,46,116,121,112,101,32,61,32,39,108,105,115,116,39,0,12,2,0,4
        db 108,105,115,116,0,0,0,0,12,3,0,4,116,121,112,101,0,0,0,0,10,1,3,2,30,5,0,162,32,32,32,32
        db 116,46,118,97,108,32,61,32,39,91,93,39,0,0,0,0,12,2,0,2,91,93,0,0,12,3,0,3,118,97,108,0
        db 10,1,3,2,30,5,0,163,32,32,32,32,116,46,105,116,101,109,115,32,61,32,91,93,0,0,0,0,27,2,0,0
        db 12,3,0,5,105,116,101,109,115,0,0,0,10,1,3,2,30,5,0,164,32,32,32,32,110,101,120,116,32,61,32,80
        db 46,116,111,107,101,110,0,0,12,4,0,1,80,0,0,0,13,3,4,0,12,4,0,5,116,111,107,101,110,0,0,0
        db 9,3,3,4,15,2,3,0,30,5,0,165,32,32,32,32,116,119,101,97,107,40,39,44,39,44,48,41,0,0,0,0
        db 12,5,0,5,116,119,101,97,107,0,0,0,13,4,5,0,12,5,0,1,44,0,0,0,11,6,0,0,0,0,0,0
        db 0,0,0,0,31,3,5,2,19,3,4,3,30,10,0,166,32,32,32,32,119,104,105,108,101,32,110,111,116,32,99,104
        db 101,99,107,40,80,46,116,111,107,101,110,44,39,102,111,114,39,44,39,93,39,41,58,0,12,6,0,5,99,104,101,99
        db 107,0,0,0,13,5,6,0,12,9,0,1,80,0,0,0,13,6,9,0,12,9,0,5,116,111,107,101,110,0,0,0
        db 9,6,6,9,12,7,0,3,102,111,114,0,12,8,0,1,93,0,0,0,31,4,6,3,19,4,5,4,47,3,4,0
        db 21,3,0,0,18,0,0,76,30,7,0,167,32,32,32,32,32,32,32,32,114,32,61,32,101,120,112,114,101,115,115,105
        db 111,110,40,48,41,0,0,0,12,6,0,10,101,120,112,114,101,115,115,105,111,110,0,0,13,5,6,0,11,6,0,0
        db 0,0,0,0,0,0,0,0,31,4,6,1,19,4,5,4,15,3,4,0,30,7,0,168,32,32,32,32,32,32,32,32
        db 116,46,105,116,101,109,115,46,97,112,112,101,110,100,40,114,41,0,0,0,12,6,0,5,105,116,101,109,115,0,0,0
        db 9,5,1,6,12,6,0,6,97,112,112,101,110,100,0,0,9,5,5,6,15,6,3,0,31,4,6,1,19,4,5,4
        db 30,11,0,169,32,32,32,32,32,32,32,32,105,102,32,80,46,116,111,107,101,110,46,118,97,108,32,61,61,32,39,44
        db 39,58,32,97,100,118,97,110,99,101,40,39,44,39,41,0,12,5,0,1,80,0,0,0,13,4,5,0,12,5,0,5
        db 116,111,107,101,110,0,0,0,9,4,4,5,12,5,0,3,118,97,108,0,9,4,4,5,12,5,0,1,44,0,0,0
        db 23,4,4,5,21,4,0,0,18,0,0,10,12,6,0,7,97,100,118,97,110,99,101,0,13,5,6,0,12,6,0,1
        db 44,0,0,0,31,4,6,1,19,4,5,4,18,0,0,1,18,0,255,162,30,8,0,170,32,32,32,32,105,102,32,99
        db 104,101,99,107,40,80,46,116,111,107,101,110,44,39,102,111,114,39,41,58,0,0,0,0,12,6,0,5,99,104,101,99
        db 107,0,0,0,13,5,6,0,12,8,0,1,80,0,0,0,13,6,8,0,12,8,0,5,116,111,107,101,110,0,0,0
        db 9,6,6,8,12,7,0,3,102,111,114,0,31,4,6,2,19,4,5,4,21,4,0,0,18,0,0,138,30,6,0,171
        db 32,32,32,32,32,32,32,32,116,46,116,121,112,101,32,61,32,39,99,111,109,112,39,0,12,4,0,4,99,111,109,112
        db 0,0,0,0,12,5,0,4,116,121,112,101,0,0,0,0,10,1,5,4,30,6,0,172,32,32,32,32,32,32,32,32
        db 97,100,118,97,110,99,101,40,39,102,111,114,39,41,0,0,12,6,0,7,97,100,118,97,110,99,101,0,13,5,6,0
        db 12,6,0,3,102,111,114,0,31,4,6,1,19,4,5,4,30,6,0,173,32,32,32,32,32,32,32,32,116,119,101,97
        db 107,40,39,105,110,39,44,48,41,0,0,0,12,6,0,5,116,119,101,97,107,0,0,0,13,5,6,0,12,6,0,2
        db 105,110,0,0,11,7,0,0,0,0,0,0,0,0,0,0,31,4,6,2,19,4,5,4,30,10,0,174,32,32,32,32
        db 32,32,32,32,116,46,105,116,101,109,115,46,97,112,112,101,110,100,40,101,120,112,114,101,115,115,105,111,110,40,48,41
        db 41,0,0,0,12,6,0,5,105,116,101,109,115,0,0,0,9,5,1,6,12,6,0,6,97,112,112,101,110,100,0,0
        db 9,5,5,6,12,8,0,10,101,120,112,114,101,115,115,105,111,110,0,0,13,7,8,0,11,8,0,0,0,0,0,0
        db 0,0,0,0,31,6,8,1,19,6,7,6,31,4,6,1,19,4,5,4,30,6,0,175,32,32,32,32,32,32,32,32
        db 97,100,118,97,110,99,101,40,39,105,110,39,41,0,0,0,12,6,0,7,97,100,118,97,110,99,101,0,13,5,6,0
        db 12,6,0,2,105,110,0,0,31,4,6,1,19,4,5,4,30,10,0,176,32,32,32,32,32,32,32,32,116,46,105,116
        db 101,109,115,46,97,112,112,101,110,100,40,101,120,112,114,101,115,115,105,111,110,40,48,41,41,0,0,0,12,6,0,5
        db 105,116,101,109,115,0,0,0,9,5,1,6,12,6,0,6,97,112,112,101,110,100,0,0,9,5,5,6,12,8,0,10
        db 101,120,112,114,101,115,115,105,111,110,0,0,13,7,8,0,11,8,0,0,0,0,0,0,0,0,0,0,31,6,8,1
        db 19,6,7,6,31,4,6,1,19,4,5,4,30,5,0,177,32,32,32,32,32,32,32,32,114,101,115,116,111,114,101,40
        db 41,0,0,0,12,6,0,7,114,101,115,116,111,114,101,0,13,5,6,0,31,4,0,0,19,4,5,4,18,0,0,1
        db 30,4,0,178,32,32,32,32,114,101,115,116,111,114,101,40,41,0,0,0,12,6,0,7,114,101,115,116,111,114,101,0
        db 13,5,6,0,31,4,0,0,19,4,5,4,30,5,0,179,32,32,32,32,97,100,118,97,110,99,101,40,39,93,39,41
        db 0,0,0,0,12,6,0,7,97,100,118,97,110,99,101,0,13,5,6,0,12,6,0,1,93,0,0,0,31,4,6,1
        db 19,4,5,4,30,4,0,180,32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0
        db 12,26,0,8,108,105,115,116,95,110,117,100,0,0,0,0,14,26,25,0,30,5,0,181,100,101,102,32,100,105,99,116
        db 95,110,117,100,40,116,41,58,0,0,0,0,16,26,0,204,44,8,0,0,30,5,0,181,100,101,102,32,100,105,99,116
        db 95,110,117,100,40,116,41,58,0,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0
        db 33,1,0,0,12,1,0,8,100,105,99,116,95,110,117,100,0,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2
        db 30,5,0,182,32,32,32,32,116,46,116,121,112,101,61,39,100,105,99,116,39,0,0,0,12,2,0,4,100,105,99,116
        db 0,0,0,0,12,3,0,4,116,121,112,101,0,0,0,0,10,1,3,2,30,5,0,183,32,32,32,32,116,46,118,97
        db 108,32,61,32,39,123,125,39,0,0,0,0,12,2,0,2,123,125,0,0,12,3,0,3,118,97,108,0,10,1,3,2
        db 30,5,0,184,32,32,32,32,116,46,105,116,101,109,115,32,61,32,91,93,0,0,0,0,27,2,0,0,12,3,0,5
        db 105,116,101,109,115,0,0,0,10,1,3,2,30,5,0,185,32,32,32,32,116,119,101,97,107,40,39,44,39,44,48,41
        db 0,0,0,0,12,4,0,5,116,119,101,97,107,0,0,0,13,3,4,0,12,4,0,1,44,0,0,0,11,5,0,0
        db 0,0,0,0,0,0,0,0,31,2,4,2,19,2,3,2,30,9,0,186,32,32,32,32,119,104,105,108,101,32,110,111
        db 116,32,99,104,101,99,107,40,80,46,116,111,107,101,110,44,39,125,39,41,58,0,0,0,12,5,0,5,99,104,101,99
        db 107,0,0,0,13,4,5,0,12,7,0,1,80,0,0,0,13,5,7,0,12,7,0,5,116,111,107,101,110,0,0,0
        db 9,5,5,7,12,6,0,1,125,0,0,0,31,3,5,2,19,3,4,3,47,2,3,0,21,2,0,0,18,0,0,72
        db 30,10,0,187,32,32,32,32,32,32,32,32,116,46,105,116,101,109,115,46,97,112,112,101,110,100,40,101,120,112,114,101
        db 115,115,105,111,110,40,48,41,41,0,0,0,12,4,0,5,105,116,101,109,115,0,0,0,9,3,1,4,12,4,0,6
        db 97,112,112,101,110,100,0,0,9,3,3,4,12,6,0,10,101,120,112,114,101,115,115,105,111,110,0,0,13,5,6,0
        db 11,6,0,0,0,0,0,0,0,0,0,0,31,4,6,1,19,4,5,4,31,2,4,1,19,2,3,2,30,12,0,188
        db 32,32,32,32,32,32,32,32,105,102,32,99,104,101,99,107,40,80,46,116,111,107,101,110,44,39,58,39,44,39,44,39
        db 41,58,32,97,100,118,97,110,99,101,40,41,0,0,0,0,12,4,0,5,99,104,101,99,107,0,0,0,13,3,4,0
        db 12,7,0,1,80,0,0,0,13,4,7,0,12,7,0,5,116,111,107,101,110,0,0,0,9,4,4,7,12,5,0,1
        db 58,0,0,0,12,6,0,1,44,0,0,0,31,2,4,3,19,2,3,2,21,2,0,0,18,0,0,8,12,4,0,7
        db 97,100,118,97,110,99,101,0,13,3,4,0,31,2,0,0,19,2,3,2,18,0,0,1,18,0,255,168,30,4,0,189
        db 32,32,32,32,114,101,115,116,111,114,101,40,41,0,0,0,12,4,0,7,114,101,115,116,111,114,101,0,13,3,4,0
        db 31,2,0,0,19,2,3,2,30,5,0,190,32,32,32,32,97,100,118,97,110,99,101,40,39,125,39,41,0,0,0,0
        db 12,4,0,7,97,100,118,97,110,99,101,0,13,3,4,0,12,4,0,1,125,0,0,0,31,2,4,1,19,2,3,2
        db 30,4,0,191,32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0,12,27,0,8
        db 100,105,99,116,95,110,117,100,0,0,0,0,14,27,26,0,30,6,0,193,100,101,102,32,97,100,118,97,110,99,101,40
        db 116,61,78,111,110,101,41,58,0,0,0,0,16,27,0,41,44,5,0,0,30,6,0,193,100,101,102,32,97,100,118,97
        db 110,99,101,40,116,61,78,111,110,101,41,58,0,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112
        db 121,0,0,0,33,1,0,0,12,1,0,7,97,100,118,97,110,99,101,0,34,1,0,0,28,1,0,0,28,2,0,0
        db 32,1,0,2,30,6,0,194,32,32,32,32,114,101,116,117,114,110,32,80,46,97,100,118,97,110,99,101,40,116,41,0
        db 12,4,0,1,80,0,0,0,13,3,4,0,12,4,0,7,97,100,118,97,110,99,101,0,9,3,3,4,15,4,1,0
        db 31,2,4,1,19,2,3,2,20,2,0,0,0,0,0,0,12,28,0,7,97,100,118,97,110,99,101,0,14,28,27,0
        db 30,5,0,196,100,101,102,32,105,98,108,111,99,107,40,105,116,101,109,115,41,58,0,0,16,28,0,189,44,8,0,0
        db 30,5,0,196,100,101,102,32,105,98,108,111,99,107,40,105,116,101,109,115,41,58,0,0,12,1,0,13,99,111,114,101
        db 47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,6,105,98,108,111,99,107,0,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,30,12,0,197,32,32,32,32,119,104,105,108,101,32,99,104,101,99,107,40,80,46,116,111
        db 107,101,110,44,39,110,108,39,44,39,59,39,41,58,32,97,100,118,97,110,99,101,40,41,0,0,0,0,12,4,0,5
        db 99,104,101,99,107,0,0,0,13,3,4,0,12,7,0,1,80,0,0,0,13,4,7,0,12,7,0,5,116,111,107,101
        db 110,0,0,0,9,4,4,7,12,5,0,2,110,108,0,0,12,6,0,1,59,0,0,0,31,2,4,3,19,2,3,2
        db 21,2,0,0,18,0,0,8,12,4,0,7,97,100,118,97,110,99,101,0,13,3,4,0,31,2,0,0,19,2,3,2
        db 18,0,255,231,30,4,0,198,32,32,32,32,119,104,105,108,101,32,84,114,117,101,58,0,11,2,0,0,0,0,0,0
        db 0,0,240,63,21,2,0,0,18,0,0,120,30,9,0,199,32,32,32,32,32,32,32,32,105,116,101,109,115,46,97,112
        db 112,101,110,100,40,101,120,112,114,101,115,115,105,111,110,40,48,41,41,0,12,4,0,6,97,112,112,101,110,100,0,0
        db 9,3,1,4,12,6,0,10,101,120,112,114,101,115,115,105,111,110,0,0,13,5,6,0,11,6,0,0,0,0,0,0
        db 0,0,0,0,31,4,6,1,19,4,5,4,31,2,4,1,19,2,3,2,30,6,0,200,32,32,32,32,32,32,32,32
        db 80,46,116,101,114,109,105,110,97,108,40,41,0,0,0,0,12,4,0,1,80,0,0,0,13,3,4,0,12,4,0,8
        db 116,101,114,109,105,110,97,108,0,0,0,0,9,3,3,4,31,2,0,0,19,2,3,2,30,13,0,201,32,32,32,32
        db 32,32,32,32,119,104,105,108,101,32,99,104,101,99,107,40,80,46,116,111,107,101,110,44,39,110,108,39,44,39,59,39
        db 41,58,32,97,100,118,97,110,99,101,40,41,0,0,0,0,12,4,0,5,99,104,101,99,107,0,0,0,13,3,4,0
        db 12,7,0,1,80,0,0,0,13,4,7,0,12,7,0,5,116,111,107,101,110,0,0,0,9,4,4,7,12,5,0,2
        db 110,108,0,0,12,6,0,1,59,0,0,0,31,2,4,3,19,2,3,2,21,2,0,0,18,0,0,8,12,4,0,7
        db 97,100,118,97,110,99,101,0,13,3,4,0,31,2,0,0,19,2,3,2,18,0,255,231,30,12,0,202,32,32,32,32
        db 32,32,32,32,105,102,32,99,104,101,99,107,40,80,46,116,111,107,101,110,44,39,100,101,100,101,110,116,39,44,39,101
        db 111,102,39,41,58,32,98,114,101,97,107,0,12,4,0,5,99,104,101,99,107,0,0,0,13,3,4,0,12,7,0,1
        db 80,0,0,0,13,4,7,0,12,7,0,5,116,111,107,101,110,0,0,0,9,4,4,7,12,5,0,6,100,101,100,101
        db 110,116,0,0,12,6,0,3,101,111,102,0,31,2,4,3,19,2,3,2,21,2,0,0,18,0,0,3,18,0,0,3
        db 18,0,0,1,18,0,255,133,0,0,0,0,12,29,0,6,105,98,108,111,99,107,0,0,14,29,28,0,30,4,0,204
        db 100,101,102,32,98,108,111,99,107,40,41,58,0,0,0,0,16,29,1,114,44,10,0,0,30,4,0,204,100,101,102,32
        db 98,108,111,99,107,40,41,58,0,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0
        db 33,1,0,0,12,1,0,5,98,108,111,99,107,0,0,0,34,1,0,0,30,4,0,205,32,32,32,32,105,116,101,109
        db 115,32,61,32,91,93,0,0,27,2,0,0,15,1,2,0,30,5,0,206,32,32,32,32,116,111,107,32,61,32,80,46
        db 116,111,107,101,110,0,0,0,12,4,0,1,80,0,0,0,13,3,4,0,12,4,0,5,116,111,107,101,110,0,0,0
        db 9,3,3,4,15,2,3,0,30,7,0,208,32,32,32,32,105,102,32,99,104,101,99,107,40,80,46,116,111,107,101,110
        db 44,39,110,108,39,41,58,0,12,5,0,5,99,104,101,99,107,0,0,0,13,4,5,0,12,7,0,1,80,0,0,0
        db 13,5,7,0,12,7,0,5,116,111,107,101,110,0,0,0,9,5,5,7,12,6,0,2,110,108,0,0,31,3,5,2
        db 19,3,4,3,21,3,0,0,18,0,0,87,30,12,0,209,32,32,32,32,32,32,32,32,119,104,105,108,101,32,99,104
        db 101,99,107,40,80,46,116,111,107,101,110,44,39,110,108,39,41,58,32,97,100,118,97,110,99,101,40,41,0,0,0,0
        db 12,5,0,5,99,104,101,99,107,0,0,0,13,4,5,0,12,7,0,1,80,0,0,0,13,5,7,0,12,7,0,5
        db 116,111,107,101,110,0,0,0,9,5,5,7,12,6,0,2,110,108,0,0,31,3,5,2,19,3,4,3,21,3,0,0
        db 18,0,0,8,12,5,0,7,97,100,118,97,110,99,101,0,13,4,5,0,31,3,0,0,19,3,4,3,18,0,255,233
        db 30,7,0,210,32,32,32,32,32,32,32,32,97,100,118,97,110,99,101,40,39,105,110,100,101,110,116,39,41,0,0,0
        db 12,5,0,7,97,100,118,97,110,99,101,0,13,4,5,0,12,5,0,6,105,110,100,101,110,116,0,0,31,3,5,1
        db 19,3,4,3,30,6,0,211,32,32,32,32,32,32,32,32,105,98,108,111,99,107,40,105,116,101,109,115,41,0,0,0
        db 12,5,0,6,105,98,108,111,99,107,0,0,13,4,5,0,15,5,1,0,31,3,5,1,19,3,4,3,30,7,0,212
        db 32,32,32,32,32,32,32,32,97,100,118,97,110,99,101,40,39,100,101,100,101,110,116,39,41,0,0,0,12,5,0,7
        db 97,100,118,97,110,99,101,0,13,4,5,0,12,5,0,6,100,101,100,101,110,116,0,0,31,3,5,1,19,3,4,3
        db 18,0,0,120,30,3,0,213,32,32,32,32,101,108,115,101,58,0,0,0,30,9,0,214,32,32,32,32,32,32,32,32
        db 105,116,101,109,115,46,97,112,112,101,110,100,40,101,120,112,114,101,115,115,105,111,110,40,48,41,41,0,12,5,0,6
        db 97,112,112,101,110,100,0,0,9,4,1,5,12,7,0,10,101,120,112,114,101,115,115,105,111,110,0,0,13,6,7,0
        db 11,7,0,0,0,0,0,0,0,0,0,0,31,5,7,1,19,5,6,5,31,3,5,1,19,3,4,3,30,9,0,215
        db 32,32,32,32,32,32,32,32,119,104,105,108,101,32,99,104,101,99,107,40,80,46,116,111,107,101,110,44,39,59,39,41
        db 58,0,0,0,12,5,0,5,99,104,101,99,107,0,0,0,13,4,5,0,12,7,0,1,80,0,0,0,13,5,7,0
        db 12,7,0,5,116,111,107,101,110,0,0,0,9,5,5,7,12,6,0,1,59,0,0,0,31,3,5,2,19,3,4,3
        db 21,3,0,0,18,0,0,45,30,7,0,216,32,32,32,32,32,32,32,32,32,32,32,32,97,100,118,97,110,99,101,40
        db 39,59,39,41,0,0,0,0,12,5,0,7,97,100,118,97,110,99,101,0,13,4,5,0,12,5,0,1,59,0,0,0
        db 31,3,5,1,19,3,4,3,30,10,0,217,32,32,32,32,32,32,32,32,32,32,32,32,105,116,101,109,115,46,97,112
        db 112,101,110,100,40,101,120,112,114,101,115,115,105,111,110,40,48,41,41,0,12,5,0,6,97,112,112,101,110,100,0,0
        db 9,4,1,5,12,7,0,10,101,120,112,114,101,115,115,105,111,110,0,0,13,6,7,0,11,7,0,0,0,0,0,0
        db 0,0,0,0,31,5,7,1,19,5,6,5,31,3,5,1,19,3,4,3,18,0,255,196,30,6,0,218,32,32,32,32
        db 32,32,32,32,80,46,116,101,114,109,105,110,97,108,40,41,0,0,0,0,12,5,0,1,80,0,0,0,13,4,5,0
        db 12,5,0,8,116,101,114,109,105,110,97,108,0,0,0,0,9,4,4,5,31,3,0,0,19,3,4,3,18,0,0,1
        db 30,11,0,219,32,32,32,32,119,104,105,108,101,32,99,104,101,99,107,40,80,46,116,111,107,101,110,44,39,110,108,39
        db 41,58,32,97,100,118,97,110,99,101,40,41,0,0,0,0,12,5,0,5,99,104,101,99,107,0,0,0,13,4,5,0
        db 12,7,0,1,80,0,0,0,13,5,7,0,12,7,0,5,116,111,107,101,110,0,0,0,9,5,5,7,12,6,0,2
        db 110,108,0,0,31,3,5,2,19,3,4,3,21,3,0,0,18,0,0,8,12,5,0,7,97,100,118,97,110,99,101,0
        db 13,4,5,0,31,3,0,0,19,3,4,3,18,0,255,233,30,6,0,221,32,32,32,32,105,102,32,108,101,110,40,105
        db 116,101,109,115,41,32,62,32,49,58,0,0,11,3,0,0,0,0,0,0,0,0,240,63,12,6,0,3,108,101,110,0
        db 13,5,6,0,15,6,1,0,31,4,6,1,19,4,5,4,25,3,3,4,21,3,0,0,18,0,0,34,30,14,0,222
        db 32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,84,111,107,101,110,40,116,111,107,46,112,111,115,44,39,115,116
        db 97,116,101,109,101,110,116,115,39,44,39,59,39,44,105,116,101,109,115,41,0,0,0,0,12,5,0,5,84,111,107,101
        db 110,0,0,0,13,4,5,0,12,9,0,3,112,111,115,0,9,5,2,9,12,6,0,10,115,116,97,116,101,109,101,110
        db 116,115,0,0,12,7,0,1,59,0,0,0,15,8,1,0,31,3,5,4,19,3,4,3,20,3,0,0,18,0,0,1
        db 30,6,0,223,32,32,32,32,114,101,116,117,114,110,32,105,116,101,109,115,46,112,111,112,40,41,0,0,12,5,0,3
        db 112,111,112,0,9,4,1,5,31,3,0,0,19,3,4,3,20,3,0,0,0,0,0,0,12,30,0,5,98,108,111,99
        db 107,0,0,0,14,30,29,0,30,4,0,225,100,101,102,32,100,101,102,95,110,117,100,40,116,41,58,0,16,30,1,44
        db 44,11,0,0,30,4,0,225,100,101,102,32,100,101,102,95,110,117,100,40,116,41,58,0,12,1,0,13,99,111,114,101
        db 47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,7,100,101,102,95,110,117,100,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,30,7,0,226,32,32,32,32,105,116,101,109,115,32,61,32,116,46,105,116,101,109,115,32
        db 61,32,91,93,0,0,0,0,27,3,0,0,12,4,0,5,105,116,101,109,115,0,0,0,10,1,4,3,15,2,3,0
        db 30,10,0,227,32,32,32,32,105,116,101,109,115,46,97,112,112,101,110,100,40,80,46,116,111,107,101,110,41,59,32,97
        db 100,118,97,110,99,101,40,41,0,0,0,0,12,5,0,6,97,112,112,101,110,100,0,0,9,4,2,5,12,6,0,1
        db 80,0,0,0,13,5,6,0,12,6,0,5,116,111,107,101,110,0,0,0,9,5,5,6,31,3,5,1,19,3,4,3
        db 12,5,0,7,97,100,118,97,110,99,101,0,13,4,5,0,31,3,0,0,19,3,4,3,30,5,0,228,32,32,32,32
        db 97,100,118,97,110,99,101,40,39,40,39,41,0,0,0,0,12,5,0,7,97,100,118,97,110,99,101,0,13,4,5,0
        db 12,5,0,1,40,0,0,0,31,3,5,1,19,3,4,3,30,10,0,229,32,32,32,32,114,32,61,32,84,111,107,101
        db 110,40,116,46,112,111,115,44,39,115,121,109,98,111,108,39,44,39,40,41,58,39,44,91,93,41,0,0,12,6,0,5
        db 84,111,107,101,110,0,0,0,13,5,6,0,12,10,0,3,112,111,115,0,9,6,1,10,12,7,0,6,115,121,109,98
        db 111,108,0,0,12,8,0,3,40,41,58,0,27,9,0,0,31,4,6,4,19,4,5,4,15,3,4,0,30,5,0,230
        db 32,32,32,32,105,116,101,109,115,46,97,112,112,101,110,100,40,114,41,0,12,6,0,6,97,112,112,101,110,100,0,0
        db 9,5,2,6,15,6,3,0,31,4,6,1,19,4,5,4,30,9,0,231,32,32,32,32,119,104,105,108,101,32,110,111
        db 116,32,99,104,101,99,107,40,80,46,116,111,107,101,110,44,39,41,39,41,58,0,0,0,12,7,0,5,99,104,101,99
        db 107,0,0,0,13,6,7,0,12,9,0,1,80,0,0,0,13,7,9,0,12,9,0,5,116,111,107,101,110,0,0,0
        db 9,7,7,9,12,8,0,1,41,0,0,0,31,5,7,2,19,5,6,5,47,4,5,0,21,4,0,0,18,0,0,101
        db 30,6,0,232,32,32,32,32,32,32,32,32,116,119,101,97,107,40,39,44,39,44,48,41,0,0,0,0,12,6,0,5
        db 116,119,101,97,107,0,0,0,13,5,6,0,12,6,0,1,44,0,0,0,11,7,0,0,0,0,0,0,0,0,0,0
        db 31,4,6,2,19,4,5,4,30,10,0,233,32,32,32,32,32,32,32,32,114,46,105,116,101,109,115,46,97,112,112,101
        db 110,100,40,101,120,112,114,101,115,115,105,111,110,40,48,41,41,0,0,0,12,6,0,5,105,116,101,109,115,0,0,0
        db 9,5,3,6,12,6,0,6,97,112,112,101,110,100,0,0,9,5,5,6,12,8,0,10,101,120,112,114,101,115,115,105
        db 111,110,0,0,13,7,8,0,11,8,0,0,0,0,0,0,0,0,0,0,31,6,8,1,19,6,7,6,31,4,6,1
        db 19,4,5,4,30,11,0,234,32,32,32,32,32,32,32,32,105,102,32,99,104,101,99,107,40,80,46,116,111,107,101,110
        db 44,39,44,39,41,58,32,97,100,118,97,110,99,101,40,39,44,39,41,0,12,6,0,5,99,104,101,99,107,0,0,0
        db 13,5,6,0,12,8,0,1,80,0,0,0,13,6,8,0,12,8,0,5,116,111,107,101,110,0,0,0,9,6,6,8
        db 12,7,0,1,44,0,0,0,31,4,6,2,19,4,5,4,21,4,0,0,18,0,0,10,12,6,0,7,97,100,118,97
        db 110,99,101,0,13,5,6,0,12,6,0,1,44,0,0,0,31,4,6,1,19,4,5,4,18,0,0,1,30,5,0,235
        db 32,32,32,32,32,32,32,32,114,101,115,116,111,114,101,40,41,0,0,0,12,6,0,7,114,101,115,116,111,114,101,0
        db 13,5,6,0,31,4,0,0,19,4,5,4,18,0,255,139,30,5,0,236,32,32,32,32,97,100,118,97,110,99,101,40
        db 39,41,39,41,0,0,0,0,12,6,0,7,97,100,118,97,110,99,101,0,13,5,6,0,12,6,0,1,41,0,0,0
        db 31,4,6,1,19,4,5,4,30,5,0,237,32,32,32,32,97,100,118,97,110,99,101,40,39,58,39,41,0,0,0,0
        db 12,6,0,7,97,100,118,97,110,99,101,0,13,5,6,0,12,6,0,1,58,0,0,0,31,4,6,1,19,4,5,4
        db 30,7,0,238,32,32,32,32,105,116,101,109,115,46,97,112,112,101,110,100,40,98,108,111,99,107,40,41,41,0,0,0
        db 12,6,0,6,97,112,112,101,110,100,0,0,9,5,2,6,12,8,0,5,98,108,111,99,107,0,0,0,13,7,8,0
        db 31,6,0,0,19,6,7,6,31,4,6,1,19,4,5,4,30,4,0,239,32,32,32,32,114,101,116,117,114,110,32,116
        db 0,0,0,0,20,1,0,0,0,0,0,0,12,31,0,7,100,101,102,95,110,117,100,0,14,31,30,0,30,5,0,242
        db 100,101,102,32,119,104,105,108,101,95,110,117,100,40,116,41,58,0,0,0,16,31,0,101,44,8,0,0,30,5,0,242
        db 100,101,102,32,119,104,105,108,101,95,110,117,100,40,116,41,58,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114
        db 115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,9,119,104,105,108,101,95,110,117,100,0,0,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,30,7,0,243,32,32,32,32,105,116,101,109,115,32,61,32,116,46,105,116,101,109,115,32
        db 61,32,91,93,0,0,0,0,27,3,0,0,12,4,0,5,105,116,101,109,115,0,0,0,10,1,4,3,15,2,3,0
        db 30,8,0,244,32,32,32,32,105,116,101,109,115,46,97,112,112,101,110,100,40,101,120,112,114,101,115,115,105,111,110,40
        db 48,41,41,0,12,5,0,6,97,112,112,101,110,100,0,0,9,4,2,5,12,7,0,10,101,120,112,114,101,115,115,105
        db 111,110,0,0,13,6,7,0,11,7,0,0,0,0,0,0,0,0,0,0,31,5,7,1,19,5,6,5,31,3,5,1
        db 19,3,4,3,30,5,0,245,32,32,32,32,97,100,118,97,110,99,101,40,39,58,39,41,0,0,0,0,12,5,0,7
        db 97,100,118,97,110,99,101,0,13,4,5,0,12,5,0,1,58,0,0,0,31,3,5,1,19,3,4,3,30,7,0,246
        db 32,32,32,32,105,116,101,109,115,46,97,112,112,101,110,100,40,98,108,111,99,107,40,41,41,0,0,0,12,5,0,6
        db 97,112,112,101,110,100,0,0,9,4,2,5,12,7,0,5,98,108,111,99,107,0,0,0,13,6,7,0,31,5,0,0
        db 19,5,6,5,31,3,5,1,19,3,4,3,30,4,0,247,32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0
        db 20,1,0,0,0,0,0,0,12,32,0,9,119,104,105,108,101,95,110,117,100,0,0,0,14,32,31,0,30,5,0,248
        db 100,101,102,32,99,108,97,115,115,95,110,117,100,40,116,41,58,0,0,0,16,32,0,114,44,11,0,0,30,5,0,248
        db 100,101,102,32,99,108,97,115,115,95,110,117,100,40,116,41,58,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114
        db 115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,9,99,108,97,115,115,95,110,117,100,0,0,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,30,7,0,249,32,32,32,32,105,116,101,109,115,32,61,32,116,46,105,116,101,109,115,32
        db 61,32,91,93,0,0,0,0,27,3,0,0,12,4,0,5,105,116,101,109,115,0,0,0,10,1,4,3,15,2,3,0
        db 30,8,0,250,32,32,32,32,105,116,101,109,115,46,97,112,112,101,110,100,40,101,120,112,114,101,115,115,105,111,110,40
        db 48,41,41,0,12,5,0,6,97,112,112,101,110,100,0,0,9,4,2,5,12,7,0,10,101,120,112,114,101,115,115,105
        db 111,110,0,0,13,6,7,0,11,7,0,0,0,0,0,0,0,0,0,0,31,5,7,1,19,5,6,5,31,3,5,1
        db 19,3,4,3,30,5,0,251,32,32,32,32,97,100,118,97,110,99,101,40,39,58,39,41,0,0,0,0,12,5,0,7
        db 97,100,118,97,110,99,101,0,13,4,5,0,12,5,0,1,58,0,0,0,31,3,5,1,19,3,4,3,30,11,0,252
        db 32,32,32,32,105,116,101,109,115,46,97,112,112,101,110,100,40,105,108,115,116,40,39,109,101,116,104,111,100,115,39,44
        db 98,108,111,99,107,40,41,41,41,0,0,0,12,5,0,6,97,112,112,101,110,100,0,0,9,4,2,5,12,7,0,4
        db 105,108,115,116,0,0,0,0,13,6,7,0,12,7,0,7,109,101,116,104,111,100,115,0,12,10,0,5,98,108,111,99
        db 107,0,0,0,13,9,10,0,31,8,0,0,19,8,9,8,31,5,7,2,19,5,6,5,31,3,5,1,19,3,4,3
        db 30,4,0,253,32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0,12,33,0,9
        db 99,108,97,115,115,95,110,117,100,0,0,0,14,33,32,0,30,5,0,255,100,101,102,32,102,114,111,109,95,110,117,100
        db 40,116,41,58,0,0,0,0,16,33,0,108,44,8,0,0,30,5,0,255,100,101,102,32,102,114,111,109,95,110,117,100
        db 40,116,41,58,0,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0
        db 12,1,0,8,102,114,111,109,95,110,117,100,0,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,7,1,0
        db 32,32,32,32,105,116,101,109,115,32,61,32,116,46,105,116,101,109,115,32,61,32,91,93,0,0,0,0,27,3,0,0
        db 12,4,0,5,105,116,101,109,115,0,0,0,10,1,4,3,15,2,3,0,30,8,1,1,32,32,32,32,105,116,101,109
        db 115,46,97,112,112,101,110,100,40,101,120,112,114,101,115,115,105,111,110,40,48,41,41,0,12,5,0,6,97,112,112,101
        db 110,100,0,0,9,4,2,5,12,7,0,10,101,120,112,114,101,115,115,105,111,110,0,0,13,6,7,0,11,7,0,0
        db 0,0,0,0,0,0,0,0,31,5,7,1,19,5,6,5,31,3,5,1,19,3,4,3,30,6,1,2,32,32,32,32
        db 97,100,118,97,110,99,101,40,39,105,109,112,111,114,116,39,41,0,0,0,12,5,0,7,97,100,118,97,110,99,101,0
        db 13,4,5,0,12,5,0,6,105,109,112,111,114,116,0,0,31,3,5,1,19,3,4,3,30,8,1,3,32,32,32,32
        db 105,116,101,109,115,46,97,112,112,101,110,100,40,101,120,112,114,101,115,115,105,111,110,40,48,41,41,0,12,5,0,6
        db 97,112,112,101,110,100,0,0,9,4,2,5,12,7,0,10,101,120,112,114,101,115,115,105,111,110,0,0,13,6,7,0
        db 11,7,0,0,0,0,0,0,0,0,0,0,31,5,7,1,19,5,6,5,31,3,5,1,19,3,4,3,30,4,1,4
        db 32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0,12,34,0,8,102,114,111,109
        db 95,110,117,100,0,0,0,0,14,34,33,0,30,4,1,6,100,101,102,32,102,111,114,95,110,117,100,40,116,41,58,0
        db 16,34,0,166,44,8,0,0,30,4,1,6,100,101,102,32,102,111,114,95,110,117,100,40,116,41,58,0,12,1,0,13
        db 99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,7,102,111,114,95,110,117,100,0
        db 34,1,0,0,28,2,0,0,9,1,0,2,30,7,1,7,32,32,32,32,105,116,101,109,115,32,61,32,116,46,105,116
        db 101,109,115,32,61,32,91,93,0,0,0,0,27,3,0,0,12,4,0,5,105,116,101,109,115,0,0,0,10,1,4,3
        db 15,2,3,0,30,5,1,8,32,32,32,32,116,119,101,97,107,40,39,105,110,39,44,48,41,0,0,0,12,5,0,5
        db 116,119,101,97,107,0,0,0,13,4,5,0,12,5,0,2,105,110,0,0,11,6,0,0,0,0,0,0,0,0,0,0
        db 31,3,5,2,19,3,4,3,30,8,1,9,32,32,32,32,105,116,101,109,115,46,97,112,112,101,110,100,40,101,120,112
        db 114,101,115,115,105,111,110,40,48,41,41,0,12,5,0,6,97,112,112,101,110,100,0,0,9,4,2,5,12,7,0,10
        db 101,120,112,114,101,115,115,105,111,110,0,0,13,6,7,0,11,7,0,0,0,0,0,0,0,0,0,0,31,5,7,1
        db 19,5,6,5,31,3,5,1,19,3,4,3,30,5,1,10,32,32,32,32,97,100,118,97,110,99,101,40,39,105,110,39
        db 41,0,0,0,12,5,0,7,97,100,118,97,110,99,101,0,13,4,5,0,12,5,0,2,105,110,0,0,31,3,5,1
        db 19,3,4,3,30,8,1,11,32,32,32,32,105,116,101,109,115,46,97,112,112,101,110,100,40,101,120,112,114,101,115,115
        db 105,111,110,40,48,41,41,0,12,5,0,6,97,112,112,101,110,100,0,0,9,4,2,5,12,7,0,10,101,120,112,114
        db 101,115,115,105,111,110,0,0,13,6,7,0,11,7,0,0,0,0,0,0,0,0,0,0,31,5,7,1,19,5,6,5
        db 31,3,5,1,19,3,4,3,30,4,1,12,32,32,32,32,114,101,115,116,111,114,101,40,41,0,0,0,12,5,0,7
        db 114,101,115,116,111,114,101,0,13,4,5,0,31,3,0,0,19,3,4,3,30,5,1,13,32,32,32,32,97,100,118,97
        db 110,99,101,40,39,58,39,41,0,0,0,0,12,5,0,7,97,100,118,97,110,99,101,0,13,4,5,0,12,5,0,1
        db 58,0,0,0,31,3,5,1,19,3,4,3,30,7,1,14,32,32,32,32,105,116,101,109,115,46,97,112,112,101,110,100
        db 40,98,108,111,99,107,40,41,41,0,0,0,12,5,0,6,97,112,112,101,110,100,0,0,9,4,2,5,12,7,0,5
        db 98,108,111,99,107,0,0,0,13,6,7,0,31,5,0,0,19,5,6,5,31,3,5,1,19,3,4,3,30,4,1,15
        db 32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0,12,35,0,7,102,111,114,95
        db 110,117,100,0,14,35,34,0,30,4,1,16,100,101,102,32,105,102,95,110,117,100,40,116,41,58,0,0,16,35,1,138
        db 44,16,0,0,30,4,1,16,100,101,102,32,105,102,95,110,117,100,40,116,41,58,0,0,12,1,0,13,99,111,114,101
        db 47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,6,105,102,95,110,117,100,0,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,30,7,1,17,32,32,32,32,105,116,101,109,115,32,61,32,116,46,105,116,101,109,115,32
        db 61,32,91,93,0,0,0,0,27,3,0,0,12,4,0,5,105,116,101,109,115,0,0,0,10,1,4,3,15,2,3,0
        db 30,6,1,18,32,32,32,32,97,32,61,32,101,120,112,114,101,115,115,105,111,110,40,48,41,0,0,0,12,6,0,10
        db 101,120,112,114,101,115,115,105,111,110,0,0,13,5,6,0,11,6,0,0,0,0,0,0,0,0,0,0,31,4,6,1
        db 19,4,5,4,15,3,4,0,30,5,1,19,32,32,32,32,97,100,118,97,110,99,101,40,39,58,39,41,0,0,0,0
        db 12,6,0,7,97,100,118,97,110,99,101,0,13,5,6,0,12,6,0,1,58,0,0,0,31,4,6,1,19,4,5,4
        db 30,4,1,20,32,32,32,32,98,32,61,32,98,108,111,99,107,40,41,0,12,7,0,5,98,108,111,99,107,0,0,0
        db 13,6,7,0,31,5,0,0,19,5,6,5,15,4,5,0,30,13,1,21,32,32,32,32,105,116,101,109,115,46,97,112
        db 112,101,110,100,40,84,111,107,101,110,40,116,46,112,111,115,44,39,101,108,105,102,39,44,39,101,108,105,102,39,44,91
        db 97,44,98,93,41,41,0,0,12,7,0,6,97,112,112,101,110,100,0,0,9,6,2,7,12,9,0,5,84,111,107,101
        db 110,0,0,0,13,8,9,0,12,13,0,3,112,111,115,0,9,9,1,13,12,10,0,4,101,108,105,102,0,0,0,0
        db 12,11,0,4,101,108,105,102,0,0,0,0,15,13,3,0,15,14,4,0,27,12,13,2,31,7,9,4,19,7,8,7
        db 31,5,7,1,19,5,6,5,30,9,1,22,32,32,32,32,119,104,105,108,101,32,99,104,101,99,107,40,80,46,116,111
        db 107,101,110,44,39,101,108,105,102,39,41,58,0,0,0,0,12,7,0,5,99,104,101,99,107,0,0,0,13,6,7,0
        db 12,9,0,1,80,0,0,0,13,7,9,0,12,9,0,5,116,111,107,101,110,0,0,0,9,7,7,9,12,8,0,4
        db 101,108,105,102,0,0,0,0,31,5,7,2,19,5,6,5,21,5,0,0,18,0,0,120,30,6,1,23,32,32,32,32
        db 32,32,32,32,116,111,107,32,61,32,80,46,116,111,107,101,110,0,0,0,12,7,0,1,80,0,0,0,13,6,7,0
        db 12,7,0,5,116,111,107,101,110,0,0,0,9,6,6,7,15,5,6,0,30,6,1,24,32,32,32,32,32,32,32,32
        db 97,100,118,97,110,99,101,40,39,101,108,105,102,39,41,0,12,8,0,7,97,100,118,97,110,99,101,0,13,7,8,0
        db 12,8,0,4,101,108,105,102,0,0,0,0,31,6,8,1,19,6,7,6,30,7,1,25,32,32,32,32,32,32,32,32
        db 97,32,61,32,101,120,112,114,101,115,115,105,111,110,40,48,41,0,0,0,12,8,0,10,101,120,112,114,101,115,115,105
        db 111,110,0,0,13,7,8,0,11,8,0,0,0,0,0,0,0,0,0,0,31,6,8,1,19,6,7,6,15,3,6,0
        db 30,6,1,26,32,32,32,32,32,32,32,32,97,100,118,97,110,99,101,40,39,58,39,41,0,0,0,0,12,8,0,7
        db 97,100,118,97,110,99,101,0,13,7,8,0,12,8,0,1,58,0,0,0,31,6,8,1,19,6,7,6,30,5,1,27
        db 32,32,32,32,32,32,32,32,98,32,61,32,98,108,111,99,107,40,41,0,12,8,0,5,98,108,111,99,107,0,0,0
        db 13,7,8,0,31,6,0,0,19,6,7,6,15,4,6,0,30,15,1,28,32,32,32,32,32,32,32,32,105,116,101,109
        db 115,46,97,112,112,101,110,100,40,84,111,107,101,110,40,116,111,107,46,112,111,115,44,39,101,108,105,102,39,44,39,101
        db 108,105,102,39,44,91,97,44,98,93,41,41,0,0,0,0,12,8,0,6,97,112,112,101,110,100,0,0,9,7,2,8
        db 12,10,0,5,84,111,107,101,110,0,0,0,13,9,10,0,12,14,0,3,112,111,115,0,9,10,5,14,12,11,0,4
        db 101,108,105,102,0,0,0,0,12,12,0,4,101,108,105,102,0,0,0,0,15,14,3,0,15,15,4,0,27,13,14,2
        db 31,8,10,4,19,8,9,8,31,6,8,1,19,6,7,6,18,0,255,120,30,8,1,29,32,32,32,32,105,102,32,99
        db 104,101,99,107,40,80,46,116,111,107,101,110,44,39,101,108,115,101,39,41,58,0,0,0,12,8,0,5,99,104,101,99
        db 107,0,0,0,13,7,8,0,12,10,0,1,80,0,0,0,13,8,10,0,12,10,0,5,116,111,107,101,110,0,0,0
        db 9,8,8,10,12,9,0,4,101,108,115,101,0,0,0,0,31,6,8,2,19,6,7,6,21,6,0,0,18,0,0,99
        db 30,6,1,30,32,32,32,32,32,32,32,32,116,111,107,32,61,32,80,46,116,111,107,101,110,0,0,0,12,7,0,1
        db 80,0,0,0,13,6,7,0,12,7,0,5,116,111,107,101,110,0,0,0,9,6,6,7,15,5,6,0,30,6,1,31
        db 32,32,32,32,32,32,32,32,97,100,118,97,110,99,101,40,39,101,108,115,101,39,41,0,12,8,0,7,97,100,118,97
        db 110,99,101,0,13,7,8,0,12,8,0,4,101,108,115,101,0,0,0,0,31,6,8,1,19,6,7,6,30,6,1,32
        db 32,32,32,32,32,32,32,32,97,100,118,97,110,99,101,40,39,58,39,41,0,0,0,0,12,8,0,7,97,100,118,97
        db 110,99,101,0,13,7,8,0,12,8,0,1,58,0,0,0,31,6,8,1,19,6,7,6,30,5,1,33,32,32,32,32
        db 32,32,32,32,98,32,61,32,98,108,111,99,107,40,41,0,12,8,0,5,98,108,111,99,107,0,0,0,13,7,8,0
        db 31,6,0,0,19,6,7,6,15,4,6,0,30,14,1,34,32,32,32,32,32,32,32,32,105,116,101,109,115,46,97,112
        db 112,101,110,100,40,84,111,107,101,110,40,116,111,107,46,112,111,115,44,39,101,108,115,101,39,44,39,101,108,115,101,39
        db 44,91,98,93,41,41,0,0,12,8,0,6,97,112,112,101,110,100,0,0,9,7,2,8,12,10,0,5,84,111,107,101
        db 110,0,0,0,13,9,10,0,12,14,0,3,112,111,115,0,9,10,5,14,12,11,0,4,101,108,115,101,0,0,0,0
        db 12,12,0,4,101,108,115,101,0,0,0,0,15,14,4,0,27,13,14,1,31,8,10,4,19,8,9,8,31,6,8,1
        db 19,6,7,6,18,0,0,1,30,4,1,35,32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0,20,1,0,0
        db 0,0,0,0,12,36,0,6,105,102,95,110,117,100,0,0,14,36,35,0,30,4,1,36,100,101,102,32,116,114,121,95
        db 110,117,100,40,116,41,58,0,16,36,1,29,44,16,0,0,30,4,1,36,100,101,102,32,116,114,121,95,110,117,100,40
        db 116,41,58,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,7
        db 116,114,121,95,110,117,100,0,34,1,0,0,28,2,0,0,9,1,0,2,30,7,1,37,32,32,32,32,105,116,101,109
        db 115,32,61,32,116,46,105,116,101,109,115,32,61,32,91,93,0,0,0,0,27,3,0,0,12,4,0,5,105,116,101,109
        db 115,0,0,0,10,1,4,3,15,2,3,0,30,5,1,38,32,32,32,32,97,100,118,97,110,99,101,40,39,58,39,41
        db 0,0,0,0,12,5,0,7,97,100,118,97,110,99,101,0,13,4,5,0,12,5,0,1,58,0,0,0,31,3,5,1
        db 19,3,4,3,30,4,1,39,32,32,32,32,98,32,61,32,98,108,111,99,107,40,41,0,12,6,0,5,98,108,111,99
        db 107,0,0,0,13,5,6,0,31,4,0,0,19,4,5,4,15,3,4,0,30,5,1,40,32,32,32,32,105,116,101,109
        db 115,46,97,112,112,101,110,100,40,98,41,0,12,6,0,6,97,112,112,101,110,100,0,0,9,5,2,6,15,6,3,0
        db 31,4,6,1,19,4,5,4,30,9,1,41,32,32,32,32,119,104,105,108,101,32,99,104,101,99,107,40,80,46,116,111
        db 107,101,110,44,39,101,120,99,101,112,116,39,41,58,0,0,12,6,0,5,99,104,101,99,107,0,0,0,13,5,6,0
        db 12,8,0,1,80,0,0,0,13,6,8,0,12,8,0,5,116,111,107,101,110,0,0,0,9,6,6,8,12,7,0,6
        db 101,120,99,101,112,116,0,0,31,4,6,2,19,4,5,4,21,4,0,0,18,0,0,179,30,6,1,42,32,32,32,32
        db 32,32,32,32,116,111,107,32,61,32,80,46,116,111,107,101,110,0,0,0,12,6,0,1,80,0,0,0,13,5,6,0
        db 12,6,0,5,116,111,107,101,110,0,0,0,9,5,5,6,15,4,5,0,30,7,1,43,32,32,32,32,32,32,32,32
        db 97,100,118,97,110,99,101,40,39,101,120,99,101,112,116,39,41,0,0,0,12,7,0,7,97,100,118,97,110,99,101,0
        db 13,6,7,0,12,7,0,6,101,120,99,101,112,116,0,0,31,5,7,1,19,5,6,5,30,14,1,44,32,32,32,32
        db 32,32,32,32,105,102,32,110,111,116,32,99,104,101,99,107,40,80,46,116,111,107,101,110,44,39,58,39,41,58,32,97
        db 32,61,32,101,120,112,114,101,115,115,105,111,110,40,48,41,0,0,0,0,12,8,0,5,99,104,101,99,107,0,0,0
        db 13,7,8,0,12,10,0,1,80,0,0,0,13,8,10,0,12,10,0,5,116,111,107,101,110,0,0,0,9,8,8,10
        db 12,9,0,1,58,0,0,0,31,6,8,2,19,6,7,6,47,5,6,0,21,5,0,0,18,0,0,13,12,8,0,10
        db 101,120,112,114,101,115,115,105,111,110,0,0,13,7,8,0,11,8,0,0,0,0,0,0,0,0,0,0,31,6,8,1
        db 19,6,7,6,15,5,6,0,18,0,0,32,30,13,1,45,32,32,32,32,32,32,32,32,101,108,115,101,58,32,97,32
        db 61,32,84,111,107,101,110,40,116,111,107,46,112,111,115,44,39,115,121,109,98,111,108,39,44,39,78,111,110,101,39,41
        db 0,0,0,0,12,8,0,5,84,111,107,101,110,0,0,0,13,7,8,0,12,11,0,3,112,111,115,0,9,8,4,11
        db 12,9,0,6,115,121,109,98,111,108,0,0,12,10,0,4,78,111,110,101,0,0,0,0,31,6,8,3,19,6,7,6
        db 15,5,6,0,18,0,0,1,30,6,1,46,32,32,32,32,32,32,32,32,97,100,118,97,110,99,101,40,39,58,39,41
        db 0,0,0,0,12,8,0,7,97,100,118,97,110,99,101,0,13,7,8,0,12,8,0,1,58,0,0,0,31,6,8,1
        db 19,6,7,6,30,5,1,47,32,32,32,32,32,32,32,32,98,32,61,32,98,108,111,99,107,40,41,0,12,8,0,5
        db 98,108,111,99,107,0,0,0,13,7,8,0,31,6,0,0,19,6,7,6,15,3,6,0,30,16,1,48,32,32,32,32
        db 32,32,32,32,105,116,101,109,115,46,97,112,112,101,110,100,40,84,111,107,101,110,40,116,111,107,46,112,111,115,44,39
        db 101,120,99,101,112,116,39,44,39,101,120,99,101,112,116,39,44,91,97,44,98,93,41,41,0,0,0,0,12,8,0,6
        db 97,112,112,101,110,100,0,0,9,7,2,8,12,10,0,5,84,111,107,101,110,0,0,0,13,9,10,0,12,14,0,3
        db 112,111,115,0,9,10,4,14,12,11,0,6,101,120,99,101,112,116,0,0,12,12,0,6,101,120,99,101,112,116,0,0
        db 15,14,5,0,15,15,3,0,27,13,14,2,31,8,10,4,19,8,9,8,31,6,8,1,19,6,7,6,18,0,255,61
        db 30,4,1,56,32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0,12,37,0,7
        db 116,114,121,95,110,117,100,0,14,37,36,0,30,5,1,57,100,101,102,32,112,114,101,102,105,120,95,110,117,100,40,116
        db 41,58,0,0,16,37,0,59,44,7,0,0,30,5,1,57,100,101,102,32,112,114,101,102,105,120,95,110,117,100,40,116
        db 41,58,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,10
        db 112,114,101,102,105,120,95,110,117,100,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,4,1,60,32,32,32,32
        db 98,112,32,61,32,116,46,98,112,0,0,0,12,4,0,2,98,112,0,0,9,3,1,4,15,2,3,0,30,8,1,61
        db 32,32,32,32,116,46,105,116,101,109,115,32,61,32,91,101,120,112,114,101,115,115,105,111,110,40,98,112,41,93,0,0
        db 12,6,0,10,101,120,112,114,101,115,115,105,111,110,0,0,13,5,6,0,15,6,2,0,31,4,6,1,19,4,5,4
        db 27,3,4,1,12,4,0,5,105,116,101,109,115,0,0,0,10,1,4,3,30,4,1,62,32,32,32,32,114,101,116,117
        db 114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0,12,38,0,10,112,114,101,102,105,120,95,110,117,100,0,0
        db 14,38,37,0,30,5,1,63,100,101,102,32,112,114,101,102,105,120,95,110,117,100,48,40,116,41,58,0,16,38,0,80
        db 44,10,0,0,30,5,1,63,100,101,102,32,112,114,101,102,105,120,95,110,117,100,48,40,116,41,58,0,12,1,0,13
        db 99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,11,112,114,101,102,105,120,95,110
        db 117,100,48,0,34,1,0,0,28,2,0,0,9,1,0,2,30,14,1,64,32,32,32,32,105,102,32,99,104,101,99,107
        db 40,80,46,116,111,107,101,110,44,39,110,108,39,44,39,59,39,44,39,101,111,102,39,44,39,100,101,100,101,110,116,39
        db 41,58,32,114,101,116,117,114,110,32,116,0,12,4,0,5,99,104,101,99,107,0,0,0,13,3,4,0,12,9,0,1
        db 80,0,0,0,13,4,9,0,12,9,0,5,116,111,107,101,110,0,0,0,9,4,4,9,12,5,0,2,110,108,0,0
        db 12,6,0,1,59,0,0,0,12,7,0,3,101,111,102,0,12,8,0,6,100,101,100,101,110,116,0,0,31,2,4,5
        db 19,2,3,2,21,2,0,0,18,0,0,3,20,1,0,0,18,0,0,1,30,7,1,65,32,32,32,32,114,101,116,117
        db 114,110,32,112,114,101,102,105,120,95,110,117,100,40,116,41,0,0,0,0,12,4,0,10,112,114,101,102,105,120,95,110
        db 117,100,0,0,13,3,4,0,15,4,1,0,31,2,4,1,19,2,3,2,20,2,0,0,0,0,0,0,12,39,0,11
        db 112,114,101,102,105,120,95,110,117,100,48,0,14,39,38,0,30,5,1,66,100,101,102,32,112,114,101,102,105,120,95,110
        db 117,100,115,40,116,41,58,0,16,39,0,60,44,8,0,0,30,5,1,66,100,101,102,32,112,114,101,102,105,120,95,110
        db 117,100,115,40,116,41,58,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0
        db 12,1,0,11,112,114,101,102,105,120,95,110,117,100,115,0,34,1,0,0,28,2,0,0,9,1,0,2,30,6,1,67
        db 32,32,32,32,114,32,61,32,101,120,112,114,101,115,115,105,111,110,40,48,41,0,0,0,12,5,0,10,101,120,112,114
        db 101,115,115,105,111,110,0,0,13,4,5,0,11,5,0,0,0,0,0,0,0,0,0,0,31,3,5,1,19,3,4,3
        db 15,2,3,0,30,7,1,68,32,32,32,32,114,101,116,117,114,110,32,105,108,115,116,40,116,46,116,121,112,101,44,114
        db 41,0,0,0,12,5,0,4,105,108,115,116,0,0,0,0,13,4,5,0,12,7,0,4,116,121,112,101,0,0,0,0
        db 9,5,1,7,15,6,2,0,31,3,5,2,19,3,4,3,20,3,0,0,0,0,0,0,12,40,0,11,112,114,101,102
        db 105,120,95,110,117,100,115,0,14,40,39,0,30,5,1,70,100,101,102,32,112,114,101,102,105,120,95,110,101,103,40,116
        db 41,58,0,0,16,40,0,135,44,11,0,0,30,5,1,70,100,101,102,32,112,114,101,102,105,120,95,110,101,103,40,116
        db 41,58,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,10
        db 112,114,101,102,105,120,95,110,101,103,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,6,1,71,32,32,32,32
        db 114,32,61,32,101,120,112,114,101,115,115,105,111,110,40,53,48,41,0,0,12,5,0,10,101,120,112,114,101,115,115,105
        db 111,110,0,0,13,4,5,0,11,5,0,0,0,0,0,0,0,0,73,64,31,3,5,1,19,3,4,3,15,2,3,0
        db 30,7,1,72,32,32,32,32,105,102,32,114,46,116,121,112,101,32,61,61,32,39,110,117,109,98,101,114,39,58,0,0
        db 12,4,0,4,116,121,112,101,0,0,0,0,9,3,2,4,12,4,0,6,110,117,109,98,101,114,0,0,23,3,3,4
        db 21,3,0,0,18,0,0,40,30,9,1,73,32,32,32,32,32,32,32,32,114,46,118,97,108,32,61,32,115,116,114,40
        db 45,102,108,111,97,116,40,114,46,118,97,108,41,41,0,0,12,5,0,3,115,116,114,0,13,4,5,0,11,5,0,0
        db 0,0,0,0,0,0,0,0,12,8,0,5,102,108,111,97,116,0,0,0,13,7,8,0,12,9,0,3,118,97,108,0
        db 9,8,2,9,31,6,8,1,19,6,7,6,2,5,5,6,31,3,5,1,19,3,4,3,12,4,0,3,118,97,108,0
        db 10,2,4,3,30,5,1,74,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0,20,2,0,0
        db 18,0,0,1,30,11,1,75,32,32,32,32,116,46,105,116,101,109,115,32,61,32,91,84,111,107,101,110,40,116,46,112
        db 111,115,44,39,110,117,109,98,101,114,39,44,39,48,39,41,44,114,93,0,12,7,0,5,84,111,107,101,110,0,0,0
        db 13,6,7,0,12,10,0,3,112,111,115,0,9,7,1,10,12,8,0,6,110,117,109,98,101,114,0,0,12,9,0,1
        db 48,0,0,0,31,4,7,3,19,4,6,4,15,5,2,0,27,3,4,2,12,4,0,5,105,116,101,109,115,0,0,0
        db 10,1,4,3,30,4,1,76,32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0
        db 12,41,0,10,112,114,101,102,105,120,95,110,101,103,0,0,14,41,40,0,30,5,1,77,100,101,102,32,118,97,114,103
        db 115,95,110,117,100,40,116,41,58,0,0,0,16,41,0,67,44,6,0,0,30,5,1,77,100,101,102,32,118,97,114,103
        db 115,95,110,117,100,40,116,41,58,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0
        db 33,1,0,0,12,1,0,9,118,97,114,103,115,95,110,117,100,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2
        db 30,6,1,78,32,32,32,32,114,32,61,32,112,114,101,102,105,120,95,110,117,100,40,116,41,0,0,0,12,5,0,10
        db 112,114,101,102,105,120,95,110,117,100,0,0,13,4,5,0,15,5,1,0,31,3,5,1,19,3,4,3,15,2,3,0
        db 30,5,1,79,32,32,32,32,116,46,116,121,112,101,32,61,32,39,97,114,103,115,39,0,12,3,0,4,97,114,103,115
        db 0,0,0,0,12,4,0,4,116,121,112,101,0,0,0,0,10,1,4,3,30,4,1,80,32,32,32,32,116,46,118,97
        db 108,32,61,32,39,42,39,0,12,3,0,1,42,0,0,0,12,4,0,3,118,97,108,0,10,1,4,3,30,4,1,81
        db 32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0,12,42,0,9,118,97,114,103
        db 115,95,110,117,100,0,0,0,14,42,41,0,30,5,1,82,100,101,102,32,110,97,114,103,115,95,110,117,100,40,116,41
        db 58,0,0,0,16,42,0,69,44,6,0,0,30,5,1,82,100,101,102,32,110,97,114,103,115,95,110,117,100,40,116,41
        db 58,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,9
        db 110,97,114,103,115,95,110,117,100,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,6,1,83,32,32,32,32
        db 114,32,61,32,112,114,101,102,105,120,95,110,117,100,40,116,41,0,0,0,12,5,0,10,112,114,101,102,105,120,95,110
        db 117,100,0,0,13,4,5,0,15,5,1,0,31,3,5,1,19,3,4,3,15,2,3,0,30,6,1,84,32,32,32,32
        db 116,46,116,121,112,101,32,61,32,39,110,97,114,103,115,39,0,0,0,0,12,3,0,5,110,97,114,103,115,0,0,0
        db 12,4,0,4,116,121,112,101,0,0,0,0,10,1,4,3,30,5,1,85,32,32,32,32,116,46,118,97,108,32,61,32
        db 39,42,42,39,0,0,0,0,12,3,0,2,42,42,0,0,12,4,0,3,118,97,108,0,10,1,4,3,30,4,1,86
        db 32,32,32,32,114,101,116,117,114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0,12,43,0,9,110,97,114,103
        db 115,95,110,117,100,0,0,0,14,43,42,0,30,4,1,89,98,97,115,101,95,100,109,97,112,32,61,32,123,0,0,0
        db 12,43,0,9,98,97,115,101,95,100,109,97,112,0,0,0,30,12,1,90,32,32,32,32,39,44,39,58,123,39,108,98
        db 112,39,58,50,48,44,39,98,112,39,58,50,48,44,39,108,101,100,39,58,105,110,102,105,120,95,116,117,112,108,101,125
        db 44,0,0,0,12,45,0,1,44,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,52,64
        db 12,105,0,2,98,112,0,0,11,106,0,0,0,0,0,0,0,0,52,64,12,107,0,3,108,101,100,0,12,109,0,11
        db 105,110,102,105,120,95,116,117,112,108,101,0,13,108,109,0,26,46,103,6,30,11,1,91,32,32,32,32,39,43,39,58
        db 123,39,108,98,112,39,58,53,48,44,39,98,112,39,58,53,48,44,39,108,101,100,39,58,105,110,102,105,120,95,108,101
        db 100,125,44,0,12,47,0,1,43,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,73,64
        db 12,105,0,2,98,112,0,0,11,106,0,0,0,0,0,0,0,0,73,64,12,107,0,3,108,101,100,0,12,109,0,9
        db 105,110,102,105,120,95,108,101,100,0,0,0,13,108,109,0,26,48,103,6,30,9,1,92,32,32,32,32,39,45,39,58
        db 123,39,108,98,112,39,58,53,48,44,39,110,117,100,39,58,112,114,101,102,105,120,95,110,101,103,44,0,12,49,0,1
        db 45,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,73,64,12,105,0,3,110,117,100,0
        db 12,111,0,10,112,114,101,102,105,120,95,110,101,103,0,0,13,106,111,0,30,9,1,93,32,32,32,32,32,32,32,32
        db 39,98,112,39,58,53,48,44,39,108,101,100,39,58,105,110,102,105,120,95,108,101,100,125,44,0,0,0,12,107,0,2
        db 98,112,0,0,11,108,0,0,0,0,0,0,0,0,73,64,12,109,0,3,108,101,100,0,12,111,0,9,105,110,102,105
        db 120,95,108,101,100,0,0,0,13,110,111,0,26,50,103,8,30,12,1,94,32,32,32,32,39,110,111,116,39,58,123,39
        db 108,98,112,39,58,51,53,44,39,110,117,100,39,58,112,114,101,102,105,120,95,110,117,100,44,39,98,112,39,58,51,53
        db 44,0,0,0,12,51,0,3,110,111,116,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,128,65,64
        db 12,105,0,3,110,117,100,0,12,113,0,10,112,114,101,102,105,120,95,110,117,100,0,0,13,106,113,0,12,107,0,2
        db 98,112,0,0,11,108,0,0,0,0,0,0,0,128,65,64,30,9,1,95,32,32,32,32,32,32,32,32,39,98,112,39
        db 58,51,53,44,39,108,101,100,39,58,105,110,102,105,120,95,110,111,116,32,125,44,0,0,12,109,0,2,98,112,0,0
        db 11,110,0,0,0,0,0,0,0,128,65,64,12,111,0,3,108,101,100,0,12,113,0,9,105,110,102,105,120,95,110,111
        db 116,0,0,0,13,112,113,0,26,52,103,10,30,11,1,96,32,32,32,32,39,37,39,58,123,39,108,98,112,39,58,54
        db 48,44,39,98,112,39,58,54,48,44,39,108,101,100,39,58,105,110,102,105,120,95,108,101,100,125,44,0,12,53,0,1
        db 37,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,78,64,12,105,0,2,98,112,0,0
        db 11,106,0,0,0,0,0,0,0,0,78,64,12,107,0,3,108,101,100,0,12,109,0,9,105,110,102,105,120,95,108,101
        db 100,0,0,0,13,108,109,0,26,54,103,6,30,9,1,97,32,32,32,32,39,42,39,58,123,39,108,98,112,39,58,54
        db 48,44,39,110,117,100,39,58,118,97,114,103,115,95,110,117,100,44,0,0,12,55,0,1,42,0,0,0,12,103,0,3
        db 108,98,112,0,11,104,0,0,0,0,0,0,0,0,78,64,12,105,0,3,110,117,100,0,12,111,0,9,118,97,114,103
        db 115,95,110,117,100,0,0,0,13,106,111,0,30,9,1,98,32,32,32,32,32,32,32,32,39,98,112,39,58,54,48,44
        db 39,108,101,100,39,58,105,110,102,105,120,95,108,101,100,44,125,44,0,0,12,107,0,2,98,112,0,0,11,108,0,0
        db 0,0,0,0,0,0,78,64,12,109,0,3,108,101,100,0,12,111,0,9,105,110,102,105,120,95,108,101,100,0,0,0
        db 13,110,111,0,26,56,103,8,30,10,1,99,32,32,32,32,39,42,42,39,58,32,123,39,108,98,112,39,58,54,53,44
        db 39,110,117,100,39,58,110,97,114,103,115,95,110,117,100,44,0,0,0,0,12,57,0,2,42,42,0,0,12,103,0,3
        db 108,98,112,0,11,104,0,0,0,0,0,0,0,64,80,64,12,105,0,3,110,117,100,0,12,111,0,9,110,97,114,103
        db 115,95,110,117,100,0,0,0,13,106,111,0,30,9,1,100,32,32,32,32,32,32,32,32,39,98,112,39,58,54,53,44
        db 39,108,101,100,39,58,105,110,102,105,120,95,108,101,100,44,125,44,0,0,12,107,0,2,98,112,0,0,11,108,0,0
        db 0,0,0,0,0,64,80,64,12,109,0,3,108,101,100,0,12,111,0,9,105,110,102,105,120,95,108,101,100,0,0,0
        db 13,110,111,0,26,58,103,8,30,11,1,101,32,32,32,32,39,47,39,58,123,39,108,98,112,39,58,54,48,44,39,98
        db 112,39,58,54,48,44,39,108,101,100,39,58,105,110,102,105,120,95,108,101,100,125,44,0,12,59,0,1,47,0,0,0
        db 12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,78,64,12,105,0,2,98,112,0,0,11,106,0,0
        db 0,0,0,0,0,0,78,64,12,107,0,3,108,101,100,0,12,109,0,9,105,110,102,105,120,95,108,101,100,0,0,0
        db 13,108,109,0,26,60,103,6,30,9,1,102,32,32,32,32,39,40,39,58,123,39,108,98,112,39,58,55,48,44,39,110
        db 117,100,39,58,112,97,114,101,110,95,110,117,100,44,0,0,12,61,0,1,40,0,0,0,12,103,0,3,108,98,112,0
        db 11,104,0,0,0,0,0,0,0,128,81,64,12,105,0,3,110,117,100,0,12,111,0,9,112,97,114,101,110,95,110,117
        db 100,0,0,0,13,106,111,0,30,9,1,103,32,32,32,32,32,32,32,32,39,98,112,39,58,56,48,44,39,108,101,100
        db 39,58,99,97,108,108,95,108,101,100,44,125,44,0,0,0,12,107,0,2,98,112,0,0,11,108,0,0,0,0,0,0
        db 0,0,84,64,12,109,0,3,108,101,100,0,12,111,0,8,99,97,108,108,95,108,101,100,0,0,0,0,13,110,111,0
        db 26,62,103,8,30,9,1,104,32,32,32,32,39,91,39,58,123,39,108,98,112,39,58,55,48,44,39,110,117,100,39,58
        db 108,105,115,116,95,110,117,100,44,0,0,0,12,63,0,1,91,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0
        db 0,0,0,0,0,128,81,64,12,105,0,3,110,117,100,0,12,111,0,8,108,105,115,116,95,110,117,100,0,0,0,0
        db 13,106,111,0,30,9,1,105,32,32,32,32,32,32,32,32,39,98,112,39,58,56,48,44,39,108,101,100,39,58,103,101
        db 116,95,108,101,100,44,125,44,0,0,0,0,12,107,0,2,98,112,0,0,11,108,0,0,0,0,0,0,0,0,84,64
        db 12,109,0,3,108,101,100,0,12,111,0,7,103,101,116,95,108,101,100,0,13,110,111,0,26,64,103,8,30,9,1,106
        db 32,32,32,32,39,123,39,58,123,39,108,98,112,39,58,48,44,39,110,117,100,39,58,100,105,99,116,95,110,117,100,44
        db 125,44,0,0,12,65,0,1,123,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,0,0
        db 12,105,0,3,110,117,100,0,12,107,0,8,100,105,99,116,95,110,117,100,0,0,0,0,13,106,107,0,26,66,103,4
        db 30,14,1,107,32,32,32,32,39,46,39,58,123,39,108,98,112,39,58,56,48,44,39,98,112,39,58,56,48,44,39,108
        db 101,100,39,58,100,111,116,95,108,101,100,44,39,116,121,112,101,39,58,39,103,101,116,39,44,125,44,0,12,67,0,1
        db 46,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,84,64,12,105,0,2,98,112,0,0
        db 11,106,0,0,0,0,0,0,0,0,84,64,12,107,0,3,108,101,100,0,12,111,0,7,100,111,116,95,108,101,100,0
        db 13,108,111,0,12,109,0,4,116,121,112,101,0,0,0,0,12,110,0,3,103,101,116,0,26,68,103,8,30,13,1,108
        db 32,32,32,32,39,98,114,101,97,107,39,58,123,39,108,98,112,39,58,48,44,39,110,117,100,39,58,105,116,115,101,108
        db 102,44,39,116,121,112,101,39,58,39,98,114,101,97,107,39,125,44,0,0,12,69,0,5,98,114,101,97,107,0,0,0
        db 12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,0,0,12,105,0,3,110,117,100,0,12,109,0,6
        db 105,116,115,101,108,102,0,0,13,106,109,0,12,107,0,4,116,121,112,101,0,0,0,0,12,108,0,5,98,114,101,97
        db 107,0,0,0,26,70,103,6,30,13,1,109,32,32,32,32,39,112,97,115,115,39,58,123,39,108,98,112,39,58,48,44
        db 39,110,117,100,39,58,105,116,115,101,108,102,44,39,116,121,112,101,39,58,39,112,97,115,115,39,125,44,0,0,0,0
        db 12,71,0,4,112,97,115,115,0,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,0,0
        db 12,105,0,3,110,117,100,0,12,109,0,6,105,116,115,101,108,102,0,0,13,106,109,0,12,107,0,4,116,121,112,101
        db 0,0,0,0,12,108,0,4,112,97,115,115,0,0,0,0,26,72,103,6,30,15,1,110,32,32,32,32,39,99,111,110
        db 116,105,110,117,101,39,58,123,39,108,98,112,39,58,48,44,39,110,117,100,39,58,105,116,115,101,108,102,44,39,116,121
        db 112,101,39,58,39,99,111,110,116,105,110,117,101,39,125,44,0,0,0,0,12,73,0,8,99,111,110,116,105,110,117,101
        db 0,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,0,0,12,105,0,3,110,117,100,0
        db 12,109,0,6,105,116,115,101,108,102,0,0,13,106,109,0,12,107,0,4,116,121,112,101,0,0,0,0,12,108,0,8
        db 99,111,110,116,105,110,117,101,0,0,0,0,26,74,103,6,30,12,1,111,32,32,32,32,39,101,111,102,39,58,123,39
        db 108,98,112,39,58,48,44,39,116,121,112,101,39,58,39,101,111,102,39,44,39,118,97,108,39,58,39,101,111,102,39,125
        db 44,0,0,0,12,75,0,3,101,111,102,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,0,0
        db 12,105,0,4,116,121,112,101,0,0,0,0,12,106,0,3,101,111,102,0,12,107,0,3,118,97,108,0,12,108,0,3
        db 101,111,102,0,26,76,103,6,30,13,1,112,32,32,32,32,39,100,101,102,39,58,123,39,108,98,112,39,58,48,44,39
        db 110,117,100,39,58,100,101,102,95,110,117,100,44,39,116,121,112,101,39,58,39,100,101,102,39,44,125,44,0,0,0,0
        db 12,77,0,3,100,101,102,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,0,0,12,105,0,3
        db 110,117,100,0,12,109,0,7,100,101,102,95,110,117,100,0,13,106,109,0,12,107,0,4,116,121,112,101,0,0,0,0
        db 12,108,0,3,100,101,102,0,26,78,103,6,30,14,1,113,32,32,32,32,39,119,104,105,108,101,39,58,123,39,108,98
        db 112,39,58,48,44,39,110,117,100,39,58,119,104,105,108,101,95,110,117,100,44,39,116,121,112,101,39,58,39,119,104,105
        db 108,101,39,44,125,44,0,0,12,79,0,5,119,104,105,108,101,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0
        db 0,0,0,0,0,0,0,0,12,105,0,3,110,117,100,0,12,109,0,9,119,104,105,108,101,95,110,117,100,0,0,0
        db 13,106,109,0,12,107,0,4,116,121,112,101,0,0,0,0,12,108,0,5,119,104,105,108,101,0,0,0,26,80,103,6
        db 30,13,1,114,32,32,32,32,39,102,111,114,39,58,123,39,108,98,112,39,58,48,44,39,110,117,100,39,58,102,111,114
        db 95,110,117,100,44,39,116,121,112,101,39,58,39,102,111,114,39,44,125,44,0,0,0,0,12,81,0,3,102,111,114,0
        db 12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,0,0,12,105,0,3,110,117,100,0,12,109,0,7
        db 102,111,114,95,110,117,100,0,13,106,109,0,12,107,0,4,116,121,112,101,0,0,0,0,12,108,0,3,102,111,114,0
        db 26,82,103,6,30,13,1,115,32,32,32,32,39,116,114,121,39,58,123,39,108,98,112,39,58,48,44,39,110,117,100,39
        db 58,116,114,121,95,110,117,100,44,39,116,121,112,101,39,58,39,116,114,121,39,44,125,44,0,0,0,0,12,83,0,3
        db 116,114,121,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,0,0,12,105,0,3,110,117,100,0
        db 12,109,0,7,116,114,121,95,110,117,100,0,13,106,109,0,12,107,0,4,116,121,112,101,0,0,0,0,12,108,0,3
        db 116,114,121,0,26,84,103,6,30,12,1,116,32,32,32,32,39,105,102,39,58,123,39,108,98,112,39,58,48,44,39,110
        db 117,100,39,58,105,102,95,110,117,100,44,39,116,121,112,101,39,58,39,105,102,39,44,125,44,0,0,0,12,85,0,2
        db 105,102,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,0,0,12,105,0,3,110,117,100,0
        db 12,109,0,6,105,102,95,110,117,100,0,0,13,106,109,0,12,107,0,4,116,121,112,101,0,0,0,0,12,108,0,2
        db 105,102,0,0,26,86,103,6,30,14,1,117,32,32,32,32,39,99,108,97,115,115,39,58,123,39,108,98,112,39,58,48
        db 44,39,110,117,100,39,58,99,108,97,115,115,95,110,117,100,44,39,116,121,112,101,39,58,39,99,108,97,115,115,39,44
        db 125,44,0,0,12,87,0,5,99,108,97,115,115,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0
        db 0,0,0,0,12,105,0,3,110,117,100,0,12,109,0,9,99,108,97,115,115,95,110,117,100,0,0,0,13,106,109,0
        db 12,107,0,4,116,121,112,101,0,0,0,0,12,108,0,5,99,108,97,115,115,0,0,0,26,88,103,6,30,17,1,118
        db 32,32,32,32,39,114,97,105,115,101,39,58,123,39,108,98,112,39,58,48,44,39,110,117,100,39,58,112,114,101,102,105
        db 120,95,110,117,100,48,44,39,116,121,112,101,39,58,39,114,97,105,115,101,39,44,39,98,112,39,58,50,48,44,125,44
        db 0,0,0,0,12,89,0,5,114,97,105,115,101,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0
        db 0,0,0,0,12,105,0,3,110,117,100,0,12,111,0,11,112,114,101,102,105,120,95,110,117,100,48,0,13,106,111,0
        db 12,107,0,4,116,121,112,101,0,0,0,0,12,108,0,5,114,97,105,115,101,0,0,0,12,109,0,2,98,112,0,0
        db 11,110,0,0,0,0,0,0,0,0,52,64,26,90,103,8,30,17,1,119,32,32,32,32,39,114,101,116,117,114,110,39
        db 58,123,39,108,98,112,39,58,48,44,39,110,117,100,39,58,112,114,101,102,105,120,95,110,117,100,48,44,39,116,121,112
        db 101,39,58,39,114,101,116,117,114,110,39,44,39,98,112,39,58,49,48,44,125,44,0,0,12,91,0,6,114,101,116,117
        db 114,110,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,0,0,12,105,0,3,110,117,100,0
        db 12,111,0,11,112,114,101,102,105,120,95,110,117,100,48,0,13,106,111,0,12,107,0,4,116,121,112,101,0,0,0,0
        db 12,108,0,6,114,101,116,117,114,110,0,0,12,109,0,2,98,112,0,0,11,110,0,0,0,0,0,0,0,0,36,64
        db 26,92,103,8,30,17,1,120,32,32,32,32,39,105,109,112,111,114,116,39,58,123,39,108,98,112,39,58,48,44,39,110
        db 117,100,39,58,112,114,101,102,105,120,95,110,117,100,115,44,39,116,121,112,101,39,58,39,105,109,112,111,114,116,39,44
        db 39,98,112,39,58,50,48,44,125,44,0,0,12,93,0,6,105,109,112,111,114,116,0,0,12,103,0,3,108,98,112,0
        db 11,104,0,0,0,0,0,0,0,0,0,0,12,105,0,3,110,117,100,0,12,111,0,11,112,114,101,102,105,120,95,110
        db 117,100,115,0,13,106,111,0,12,107,0,4,116,121,112,101,0,0,0,0,12,108,0,6,105,109,112,111,114,116,0,0
        db 12,109,0,2,98,112,0,0,11,110,0,0,0,0,0,0,0,0,52,64,26,94,103,8,30,15,1,121,32,32,32,32
        db 39,102,114,111,109,39,58,123,39,108,98,112,39,58,48,44,39,110,117,100,39,58,102,114,111,109,95,110,117,100,44,39
        db 116,121,112,101,39,58,39,102,114,111,109,39,44,39,98,112,39,58,50,48,44,125,44,0,12,95,0,4,102,114,111,109
        db 0,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,0,0,12,105,0,3,110,117,100,0
        db 12,111,0,8,102,114,111,109,95,110,117,100,0,0,0,0,13,106,111,0,12,107,0,4,116,121,112,101,0,0,0,0
        db 12,108,0,4,102,114,111,109,0,0,0,0,12,109,0,2,98,112,0,0,11,110,0,0,0,0,0,0,0,0,52,64
        db 26,96,103,8,30,16,1,122,32,32,32,32,39,100,101,108,39,58,123,39,108,98,112,39,58,48,44,39,110,117,100,39
        db 58,112,114,101,102,105,120,95,110,117,100,115,44,39,116,121,112,101,39,58,39,100,101,108,39,44,39,98,112,39,58,49
        db 48,44,125,44,0,0,0,0,12,97,0,3,100,101,108,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0
        db 0,0,0,0,12,105,0,3,110,117,100,0,12,111,0,11,112,114,101,102,105,120,95,110,117,100,115,0,13,106,111,0
        db 12,107,0,4,116,121,112,101,0,0,0,0,12,108,0,3,100,101,108,0,12,109,0,2,98,112,0,0,11,110,0,0
        db 0,0,0,0,0,0,36,64,26,98,103,8,30,17,1,123,32,32,32,32,39,103,108,111,98,97,108,39,58,123,39,108
        db 98,112,39,58,48,44,39,110,117,100,39,58,112,114,101,102,105,120,95,110,117,100,115,44,39,116,121,112,101,39,58,39
        db 103,108,111,98,97,108,115,39,44,39,98,112,39,58,50,48,44,125,44,0,12,99,0,6,103,108,111,98,97,108,0,0
        db 12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,0,0,12,105,0,3,110,117,100,0,12,111,0,11
        db 112,114,101,102,105,120,95,110,117,100,115,0,13,106,111,0,12,107,0,4,116,121,112,101,0,0,0,0,12,108,0,7
        db 103,108,111,98,97,108,115,0,12,109,0,2,98,112,0,0,11,110,0,0,0,0,0,0,0,0,52,64,26,100,103,8
        db 30,3,1,125,32,32,32,32,39,61,39,58,123,0,0,0,12,101,0,1,61,0,0,0,30,11,1,126,32,32,32,32
        db 32,32,32,32,39,108,98,112,39,58,49,48,44,39,98,112,39,58,57,44,39,108,101,100,39,58,105,110,102,105,120,95
        db 108,101,100,44,0,0,0,0,12,103,0,3,108,98,112,0,11,104,0,0,0,0,0,0,0,0,36,64,12,105,0,2
        db 98,112,0,0,11,106,0,0,0,0,0,0,0,0,34,64,12,107,0,3,108,101,100,0,12,109,0,9,105,110,102,105
        db 120,95,108,101,100,0,0,0,13,108,109,0,26,102,103,6,26,44,45,58,14,43,44,0,30,7,1,130,100,101,102,32
        db 105,95,105,110,102,105,120,40,98,112,44,108,101,100,44,42,118,115,41,58,0,0,0,0,16,43,0,67,44,14,0,0
        db 30,7,1,130,100,101,102,32,105,95,105,110,102,105,120,40,98,112,44,108,101,100,44,42,118,115,41,58,0,0,0,0
        db 12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,7,105,95,105,110
        db 102,105,120,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,12,4,0,1,42,0,0,0
        db 9,3,0,4,30,16,1,131,32,32,32,32,102,111,114,32,118,32,105,110,32,118,115,58,32,98,97,115,101,95,100,109
        db 97,112,91,118,93,32,61,32,123,39,108,98,112,39,58,98,112,44,39,98,112,39,58,98,112,44,39,108,101,100,39,58
        db 108,101,100,125,0,0,0,0,11,5,0,0,0,0,0,0,0,0,0,0,42,4,3,5,18,0,0,18,12,7,0,9
        db 98,97,115,101,95,100,109,97,112,0,0,0,13,6,7,0,12,8,0,3,108,98,112,0,15,9,1,0,12,10,0,2
        db 98,112,0,0,15,11,1,0,12,12,0,3,108,101,100,0,15,13,2,0,26,7,8,6,10,6,4,7,18,0,255,238
        db 0,0,0,0,12,44,0,7,105,95,105,110,102,105,120,0,14,44,43,0,30,13,1,132,105,95,105,110,102,105,120,40
        db 52,48,44,105,110,102,105,120,95,108,101,100,44,39,60,39,44,39,62,39,44,39,60,61,39,44,39,62,61,39,44,39
        db 33,61,39,44,39,61,61,39,41,0,0,0,12,46,0,7,105,95,105,110,102,105,120,0,13,45,46,0,11,46,0,0
        db 0,0,0,0,0,0,68,64,12,54,0,9,105,110,102,105,120,95,108,101,100,0,0,0,13,47,54,0,12,48,0,1
        db 60,0,0,0,12,49,0,1,62,0,0,0,12,50,0,2,60,61,0,0,12,51,0,2,62,61,0,0,12,52,0,2
        db 33,61,0,0,12,53,0,2,61,61,0,0,31,44,46,8,19,44,45,44,30,8,1,133,105,95,105,110,102,105,120,40
        db 52,48,44,105,110,102,105,120,95,105,115,44,39,105,115,39,44,39,105,110,39,41,0,0,12,46,0,7,105,95,105,110
        db 102,105,120,0,13,45,46,0,11,46,0,0,0,0,0,0,0,0,68,64,12,50,0,8,105,110,102,105,120,95,105,115
        db 0,0,0,0,13,47,50,0,12,48,0,2,105,115,0,0,12,49,0,2,105,110,0,0,31,44,46,4,19,44,45,44
        db 30,15,1,134,105,95,105,110,102,105,120,40,49,48,44,105,110,102,105,120,95,108,101,100,44,39,43,61,39,44,39,45
        db 61,39,44,39,42,61,39,44,39,47,61,39,44,32,39,38,61,39,44,32,39,124,61,39,44,32,39,94,61,39,41,0
        db 12,46,0,7,105,95,105,110,102,105,120,0,13,45,46,0,11,46,0,0,0,0,0,0,0,0,36,64,12,55,0,9
        db 105,110,102,105,120,95,108,101,100,0,0,0,13,47,55,0,12,48,0,2,43,61,0,0,12,49,0,2,45,61,0,0
        db 12,50,0,2,42,61,0,0,12,51,0,2,47,61,0,0,12,52,0,2,38,61,0,0,12,53,0,2,124,61,0,0
        db 12,54,0,2,94,61,0,0,31,44,46,9,19,44,45,44,30,8,1,135,105,95,105,110,102,105,120,40,51,50,44,105
        db 110,102,105,120,95,108,101,100,44,39,97,110,100,39,44,39,38,39,41,0,12,46,0,7,105,95,105,110,102,105,120,0
        db 13,45,46,0,11,46,0,0,0,0,0,0,0,0,64,64,12,50,0,9,105,110,102,105,120,95,108,101,100,0,0,0
        db 13,47,50,0,12,48,0,3,97,110,100,0,12,49,0,1,38,0,0,0,31,44,46,4,19,44,45,44,30,7,1,136
        db 105,95,105,110,102,105,120,40,51,49,44,105,110,102,105,120,95,108,101,100,44,39,94,39,41,0,0,0,12,46,0,7
        db 105,95,105,110,102,105,120,0,13,45,46,0,11,46,0,0,0,0,0,0,0,0,63,64,12,49,0,9,105,110,102,105
        db 120,95,108,101,100,0,0,0,13,47,49,0,12,48,0,1,94,0,0,0,31,44,46,3,19,44,45,44,30,8,1,137
        db 105,95,105,110,102,105,120,40,51,48,44,105,110,102,105,120,95,108,101,100,44,39,111,114,39,44,39,124,39,41,0,0
        db 12,46,0,7,105,95,105,110,102,105,120,0,13,45,46,0,11,46,0,0,0,0,0,0,0,0,62,64,12,50,0,9
        db 105,110,102,105,120,95,108,101,100,0,0,0,13,47,50,0,12,48,0,2,111,114,0,0,12,49,0,1,124,0,0,0
        db 31,44,46,4,19,44,45,44,30,8,1,138,105,95,105,110,102,105,120,40,51,54,44,105,110,102,105,120,95,108,101,100
        db 44,39,60,60,39,44,39,62,62,39,41,0,12,46,0,7,105,95,105,110,102,105,120,0,13,45,46,0,11,46,0,0
        db 0,0,0,0,0,0,66,64,12,50,0,9,105,110,102,105,120,95,108,101,100,0,0,0,13,47,50,0,12,48,0,2
        db 60,60,0,0,12,49,0,2,62,62,0,0,31,44,46,4,19,44,45,44,30,5,1,139,100,101,102,32,105,95,116,101
        db 114,109,115,40,42,118,115,41,58,0,0,0,16,44,0,61,44,11,0,0,30,5,1,139,100,101,102,32,105,95,116,101
        db 114,109,115,40,42,118,115,41,58,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0
        db 33,1,0,0,12,1,0,7,105,95,116,101,114,109,115,0,34,1,0,0,12,2,0,1,42,0,0,0,9,1,0,2
        db 30,14,1,140,32,32,32,32,102,111,114,32,118,32,105,110,32,118,115,58,32,98,97,115,101,95,100,109,97,112,91,118
        db 93,32,61,32,123,39,108,98,112,39,58,48,44,39,110,117,100,39,58,105,116,115,101,108,102,125,0,0,11,3,0,0
        db 0,0,0,0,0,0,0,0,42,2,1,3,18,0,0,20,12,5,0,9,98,97,115,101,95,100,109,97,112,0,0,0
        db 13,4,5,0,12,6,0,3,108,98,112,0,11,7,0,0,0,0,0,0,0,0,0,0,12,8,0,3,110,117,100,0
        db 12,10,0,6,105,116,115,101,108,102,0,0,13,9,10,0,26,5,6,4,10,4,2,5,18,0,255,236,0,0,0,0
        db 12,45,0,7,105,95,116,101,114,109,115,0,14,45,44,0,30,31,1,141,105,95,116,101,114,109,115,40,39,41,39,44
        db 39,125,39,44,39,93,39,44,39,59,39,44,39,58,39,44,39,110,108,39,44,39,101,108,105,102,39,44,39,101,108,115
        db 101,39,44,39,84,114,117,101,39,44,39,70,97,108,115,101,39,44,39,78,111,110,101,39,44,39,110,97,109,101,39,44
        db 39,115,116,114,105,110,103,39,44,39,110,117,109,98,101,114,39,44,39,105,110,100,101,110,116,39,44,39,100,101,100,101
        db 110,116,39,44,39,101,120,99,101,112,116,39,41,0,0,0,12,47,0,7,105,95,116,101,114,109,115,0,13,46,47,0
        db 12,47,0,1,41,0,0,0,12,48,0,1,125,0,0,0,12,49,0,1,93,0,0,0,12,50,0,1,59,0,0,0
        db 12,51,0,1,58,0,0,0,12,52,0,2,110,108,0,0,12,53,0,4,101,108,105,102,0,0,0,0,12,54,0,4
        db 101,108,115,101,0,0,0,0,12,55,0,4,84,114,117,101,0,0,0,0,12,56,0,5,70,97,108,115,101,0,0,0
        db 12,57,0,4,78,111,110,101,0,0,0,0,12,58,0,4,110,97,109,101,0,0,0,0,12,59,0,6,115,116,114,105
        db 110,103,0,0,12,60,0,6,110,117,109,98,101,114,0,0,12,61,0,6,105,110,100,101,110,116,0,0,12,62,0,6
        db 100,101,100,101,110,116,0,0,12,63,0,6,101,120,99,101,112,116,0,0,31,45,47,17,19,45,46,45,30,8,1,142
        db 98,97,115,101,95,100,109,97,112,91,39,110,108,39,93,91,39,118,97,108,39,93,32,61,32,39,110,108,39,0,0,0
        db 12,46,0,9,98,97,115,101,95,100,109,97,112,0,0,0,13,45,46,0,12,46,0,2,110,108,0,0,9,45,45,46
        db 12,46,0,2,110,108,0,0,12,47,0,3,118,97,108,0,10,45,47,46,30,4,1,144,100,101,102,32,103,109,97,112
        db 40,116,44,118,41,58,0,0,16,45,0,76,44,7,0,0,30,4,1,144,100,101,102,32,103,109,97,112,40,116,44,118
        db 41,58,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,4
        db 103,109,97,112,0,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,30,6,1,145
        db 32,32,32,32,105,102,32,118,32,110,111,116,32,105,110,32,100,109,97,112,58,0,0,0,12,4,0,4,100,109,97,112
        db 0,0,0,0,13,3,4,0,36,3,3,2,11,4,0,0,0,0,0,0,0,0,0,0,23,3,3,4,21,3,0,0
        db 18,0,0,25,30,9,1,146,32,32,32,32,32,32,32,32,101,114,114,111,114,40,39,117,110,107,110,111,119,110,32,34
        db 37,115,34,39,37,118,44,116,41,0,0,0,12,5,0,5,101,114,114,111,114,0,0,0,13,4,5,0,12,5,0,12
        db 117,110,107,110,111,119,110,32,34,37,115,34,0,0,0,0,39,5,5,2,15,6,1,0,31,3,5,2,19,3,4,3
        db 18,0,0,1,30,5,1,147,32,32,32,32,114,101,116,117,114,110,32,100,109,97,112,91,118,93,0,0,12,4,0,4
        db 100,109,97,112,0,0,0,0,13,3,4,0,9,3,3,2,20,3,0,0,0,0,0,0,12,46,0,4,103,109,97,112
        db 0,0,0,0,14,46,45,0,30,3,1,149,100,101,102,32,100,111,40,116,41,58,0,0,16,46,0,94,44,8,0,0
        db 30,3,1,149,100,101,102,32,100,111,40,116,41,58,0,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112
        db 121,0,0,0,33,1,0,0,12,1,0,2,100,111,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,12,1,150
        db 32,32,32,32,105,102,32,116,46,116,121,112,101,32,61,61,32,39,115,121,109,98,111,108,39,58,32,114,32,61,32,103
        db 109,97,112,40,116,44,116,46,118,97,108,41,0,0,0,0,12,3,0,4,116,121,112,101,0,0,0,0,9,2,1,3
        db 12,3,0,6,115,121,109,98,111,108,0,0,23,2,2,3,21,2,0,0,18,0,0,13,12,5,0,4,103,109,97,112
        db 0,0,0,0,13,4,5,0,15,5,1,0,12,7,0,3,118,97,108,0,9,6,1,7,31,3,5,2,19,3,4,3
        db 15,2,3,0,18,0,0,23,30,8,1,151,32,32,32,32,101,108,115,101,58,32,114,32,61,32,103,109,97,112,40,116
        db 44,116,46,116,121,112,101,41,0,0,0,0,12,5,0,4,103,109,97,112,0,0,0,0,13,4,5,0,15,5,1,0
        db 12,7,0,4,116,121,112,101,0,0,0,0,9,6,1,7,31,3,5,2,19,3,4,3,15,2,3,0,18,0,0,1
        db 30,4,1,152,32,32,32,32,109,101,114,103,101,40,116,44,114,41,0,0,12,5,0,5,109,101,114,103,101,0,0,0
        db 13,4,5,0,15,5,1,0,15,6,2,0,31,3,5,2,19,3,4,3,30,4,1,153,32,32,32,32,114,101,116,117
        db 114,110,32,116,0,0,0,0,20,1,0,0,0,0,0,0,12,47,0,2,100,111,0,0,14,47,46,0,30,5,1,154
        db 100,101,102,32,100,111,95,109,111,100,117,108,101,40,41,58,0,0,0,0,16,47,0,133,44,10,0,0,30,5,1,154
        db 100,101,102,32,100,111,95,109,111,100,117,108,101,40,41,58,0,0,0,0,12,1,0,13,99,111,114,101,47,112,97,114
        db 115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,9,100,111,95,109,111,100,117,108,101,0,0,0,34,1,0,0
        db 30,5,1,155,32,32,32,32,116,111,107,32,61,32,80,46,116,111,107,101,110,0,0,0,12,3,0,1,80,0,0,0
        db 13,2,3,0,12,3,0,5,116,111,107,101,110,0,0,0,9,2,2,3,15,1,2,0,30,4,1,156,32,32,32,32
        db 105,116,101,109,115,32,61,32,91,93,0,0,27,3,0,0,15,2,3,0,30,5,1,157,32,32,32,32,105,98,108,111
        db 99,107,40,105,116,101,109,115,41,0,0,0,12,5,0,6,105,98,108,111,99,107,0,0,13,4,5,0,15,5,2,0
        db 31,3,5,1,19,3,4,3,30,5,1,158,32,32,32,32,97,100,118,97,110,99,101,40,39,101,111,102,39,41,0,0
        db 12,5,0,7,97,100,118,97,110,99,101,0,13,4,5,0,12,5,0,3,101,111,102,0,31,3,5,1,19,3,4,3
        db 30,6,1,159,32,32,32,32,105,102,32,108,101,110,40,105,116,101,109,115,41,32,62,32,49,58,0,0,11,3,0,0
        db 0,0,0,0,0,0,240,63,12,6,0,3,108,101,110,0,13,5,6,0,15,6,2,0,31,4,6,1,19,4,5,4
        db 25,3,3,4,21,3,0,0,18,0,0,34,30,14,1,160,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,84
        db 111,107,101,110,40,116,111,107,46,112,111,115,44,39,115,116,97,116,101,109,101,110,116,115,39,44,39,59,39,44,105,116
        db 101,109,115,41,0,0,0,0,12,5,0,5,84,111,107,101,110,0,0,0,13,4,5,0,12,9,0,3,112,111,115,0
        db 9,5,1,9,12,6,0,10,115,116,97,116,101,109,101,110,116,115,0,0,12,7,0,1,59,0,0,0,15,8,2,0
        db 31,3,5,4,19,3,4,3,20,3,0,0,18,0,0,1,30,6,1,161,32,32,32,32,114,101,116,117,114,110,32,105
        db 116,101,109,115,46,112,111,112,40,41,0,0,12,5,0,3,112,111,112,0,9,4,2,5,31,3,0,0,19,3,4,3
        db 20,3,0,0,0,0,0,0,12,48,0,9,100,111,95,109,111,100,117,108,101,0,0,0,14,48,47,0,30,7,1,163
        db 100,101,102,32,112,97,114,115,101,40,115,44,116,111,107,101,110,115,44,119,114,97,112,61,48,41,58,0,16,48,0,114
        db 44,9,0,0,30,7,1,163,100,101,102,32,112,97,114,115,101,40,115,44,116,111,107,101,110,115,44,119,114,97,112,61
        db 48,41,58,0,12,1,0,13,99,111,114,101,47,112,97,114,115,101,46,112,121,0,0,0,33,1,0,0,12,1,0,5
        db 112,97,114,115,101,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,11,3,0,0
        db 0,0,0,0,0,0,0,0,28,4,0,0,32,3,0,4,30,4,1,164,32,32,32,32,103,108,111,98,97,108,32,80
        db 0,0,0,0,30,7,1,165,32,32,32,32,115,32,61,32,116,111,107,101,110,105,122,101,46,99,108,101,97,110,40,115
        db 41,0,0,0,12,6,0,8,116,111,107,101,110,105,122,101,0,0,0,0,13,5,6,0,12,6,0,5,99,108,101,97
        db 110,0,0,0,9,5,5,6,15,6,1,0,31,4,6,1,19,4,5,4,15,1,4,0,30,8,1,166,32,32,32,32
        db 80,61,80,68,97,116,97,40,115,44,116,111,107,101,110,115,41,59,32,80,46,105,110,105,116,40,41,0,12,4,0,1
        db 80,0,0,0,12,7,0,5,80,68,97,116,97,0,0,0,13,6,7,0,15,7,1,0,15,8,2,0,31,5,7,2
        db 19,5,6,5,14,4,5,0,12,6,0,1,80,0,0,0,13,5,6,0,12,6,0,4,105,110,105,116,0,0,0,0
        db 9,5,5,6,31,4,0,0,19,4,5,4,30,5,1,167,32,32,32,32,114,32,61,32,100,111,95,109,111,100,117,108
        db 101,40,41,0,12,7,0,9,100,111,95,109,111,100,117,108,101,0,0,0,13,6,7,0,31,5,0,0,19,5,6,5
        db 15,4,5,0,30,4,1,168,32,32,32,32,80,32,61,32,78,111,110,101,0,0,0,0,12,5,0,1,80,0,0,0
        db 28,6,0,0,14,5,6,0,30,4,1,169,32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0,20,4,0,0
        db 0,0,0,0,12,49,0,5,112,97,114,115,101,0,0,0,14,49,48,0,0,0,0,0
align 8
tp_encode:
        db 44,104,0,0,30,6,0,1,105,109,112,111,114,116,32,116,111,107,101,110,105,122,101,44,32,115,121,115,0,0,0,0
        db 12,0,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,0,0,0,12,0,0,1,63,0,0,0
        db 34,0,0,0,12,2,0,6,105,109,112,111,114,116,0,0,13,1,2,0,12,2,0,8,116,111,107,101,110,105,122,101
        db 0,0,0,0,31,0,2,1,19,0,1,0,12,1,0,8,116,111,107,101,110,105,122,101,0,0,0,0,14,1,0,0
        db 12,2,0,6,105,109,112,111,114,116,0,0,13,1,2,0,12,2,0,3,115,121,115,0,31,0,2,1,19,0,1,0
        db 12,1,0,3,115,121,115,0,14,1,0,0,30,7,0,2,102,114,111,109,32,116,111,107,101,110,105,122,101,32,105,109
        db 112,111,114,116,32,84,111,107,101,110,0,0,12,2,0,6,105,109,112,111,114,116,0,0,13,1,2,0,12,2,0,8
        db 116,111,107,101,110,105,122,101,0,0,0,0,31,0,2,1,19,0,1,0,12,2,0,8,95,95,100,105,99,116,95,95
        db 0,0,0,0,13,1,2,0,12,3,0,5,84,111,107,101,110,0,0,0,9,2,0,3,12,0,0,5,84,111,107,101
        db 110,0,0,0,10,1,0,2,30,8,0,3,105,102,32,110,111,116,32,34,116,105,110,121,112,121,34,32,105,110,32,115
        db 121,115,46,118,101,114,115,105,111,110,58,0,12,2,0,3,115,121,115,0,13,1,2,0,12,2,0,7,118,101,114,115
        db 105,111,110,0,9,1,1,2,12,2,0,6,116,105,110,121,112,121,0,0,36,1,1,2,47,0,1,0,21,0,0,0
        db 18,0,0,30,30,6,0,4,32,32,32,32,102,114,111,109,32,98,111,111,116,32,105,109,112,111,114,116,32,42,0,0
        db 12,2,0,6,105,109,112,111,114,116,0,0,13,1,2,0,12,2,0,4,98,111,111,116,0,0,0,0,31,0,2,1
        db 19,0,1,0,12,3,0,5,109,101,114,103,101,0,0,0,13,2,3,0,12,5,0,8,95,95,100,105,99,116,95,95
        db 0,0,0,0,13,3,5,0,15,4,0,0,31,1,3,2,19,1,2,1,18,0,0,1,30,94,0,6,69,79,70,44
        db 65,68,68,44,83,85,66,44,77,85,76,44,68,73,86,44,80,79,87,44,66,73,84,65,78,68,44,66,73,84,79,82
        db 44,67,77,80,44,71,69,84,44,83,69,84,44,78,85,77,66,69,82,44,83,84,82,73,78,71,44,71,71,69,84,44
        db 71,83,69,84,44,77,79,86,69,44,68,69,70,44,80,65,83,83,44,74,85,77,80,44,67,65,76,76,44,82,69,84
        db 85,82,78,44,73,70,44,68,69,66,85,71,44,69,81,44,76,69,44,76,84,44,68,73,67,84,44,76,73,83,84,44
        db 78,79,78,69,44,76,69,78,44,80,79,83,44,80,65,82,65,77,83,44,73,71,69,84,44,70,73,76,69,44,78,65
        db 77,69,44,78,69,44,72,65,83,44,82,65,73,83,69,44,83,69,84,74,77,80,44,77,79,68,44,76,83,72,44,82
        db 83,72,44,73,84,69,82,44,68,69,76,44,82,69,71,83,44,66,73,84,88,79,82,44,73,70,78,44,78,79,84,44
        db 66,73,84,78,79,84,32,61,32,48,44,49,44,50,44,51,44,52,44,53,44,54,44,55,44,56,44,57,44,49,48,44
        db 49,49,44,49,50,44,49,51,44,49,52,44,49,53,44,49,54,44,49,55,44,49,56,44,49,57,44,50,48,44,50,49
        db 44,50,50,44,50,51,44,50,52,44,50,53,44,50,54,44,50,55,44,50,56,44,50,57,44,51,48,44,51,49,44,51
        db 50,44,51,51,44,51,52,44,51,53,44,51,54,44,51,55,44,51,56,44,51,57,44,52,48,44,52,49,44,52,50,44
        db 52,51,44,52,52,44,52,53,44,52,54,44,52,55,44,52,56,0,0,0,11,1,0,0,0,0,0,0,0,0,0,0
        db 15,0,1,0,11,2,0,0,0,0,0,0,0,0,240,63,15,1,2,0,11,3,0,0,0,0,0,0,0,0,0,64
        db 15,2,3,0,11,4,0,0,0,0,0,0,0,0,8,64,15,3,4,0,11,5,0,0,0,0,0,0,0,0,16,64
        db 15,4,5,0,11,6,0,0,0,0,0,0,0,0,20,64,15,5,6,0,11,7,0,0,0,0,0,0,0,0,24,64
        db 15,6,7,0,11,8,0,0,0,0,0,0,0,0,28,64,15,7,8,0,11,9,0,0,0,0,0,0,0,0,32,64
        db 15,8,9,0,11,10,0,0,0,0,0,0,0,0,34,64,15,9,10,0,11,11,0,0,0,0,0,0,0,0,36,64
        db 15,10,11,0,11,12,0,0,0,0,0,0,0,0,38,64,15,11,12,0,11,13,0,0,0,0,0,0,0,0,40,64
        db 15,12,13,0,11,14,0,0,0,0,0,0,0,0,42,64,15,13,14,0,11,15,0,0,0,0,0,0,0,0,44,64
        db 15,14,15,0,11,16,0,0,0,0,0,0,0,0,46,64,15,15,16,0,11,17,0,0,0,0,0,0,0,0,48,64
        db 15,16,17,0,11,18,0,0,0,0,0,0,0,0,49,64,15,17,18,0,11,19,0,0,0,0,0,0,0,0,50,64
        db 15,18,19,0,11,20,0,0,0,0,0,0,0,0,51,64,15,19,20,0,11,21,0,0,0,0,0,0,0,0,52,64
        db 15,20,21,0,11,22,0,0,0,0,0,0,0,0,53,64,15,21,22,0,11,23,0,0,0,0,0,0,0,0,54,64
        db 15,22,23,0,11,24,0,0,0,0,0,0,0,0,55,64,15,23,24,0,11,25,0,0,0,0,0,0,0,0,56,64
        db 15,24,25,0,11,26,0,0,0,0,0,0,0,0,57,64,15,25,26,0,11,27,0,0,0,0,0,0,0,0,58,64
        db 15,26,27,0,11,28,0,0,0,0,0,0,0,0,59,64,15,27,28,0,11,29,0,0,0,0,0,0,0,0,60,64
        db 15,28,29,0,11,30,0,0,0,0,0,0,0,0,61,64,15,29,30,0,11,31,0,0,0,0,0,0,0,0,62,64
        db 15,30,31,0,11,32,0,0,0,0,0,0,0,0,63,64,15,31,32,0,11,33,0,0,0,0,0,0,0,0,64,64
        db 15,32,33,0,11,34,0,0,0,0,0,0,0,128,64,64,15,33,34,0,11,35,0,0,0,0,0,0,0,0,65,64
        db 15,34,35,0,11,36,0,0,0,0,0,0,0,128,65,64,15,35,36,0,11,37,0,0,0,0,0,0,0,0,66,64
        db 15,36,37,0,11,38,0,0,0,0,0,0,0,128,66,64,15,37,38,0,11,39,0,0,0,0,0,0,0,0,67,64
        db 15,38,39,0,11,40,0,0,0,0,0,0,0,128,67,64,15,39,40,0,11,41,0,0,0,0,0,0,0,0,68,64
        db 15,40,41,0,11,42,0,0,0,0,0,0,0,128,68,64,15,41,42,0,11,43,0,0,0,0,0,0,0,0,69,64
        db 15,42,43,0,11,44,0,0,0,0,0,0,0,128,69,64,15,43,44,0,11,45,0,0,0,0,0,0,0,0,70,64
        db 15,44,45,0,11,46,0,0,0,0,0,0,0,128,70,64,15,45,46,0,11,47,0,0,0,0,0,0,0,0,71,64
        db 15,46,47,0,11,48,0,0,0,0,0,0,0,128,71,64,15,47,48,0,11,49,0,0,0,0,0,0,0,0,72,64
        db 15,48,49,0,12,49,0,3,69,79,70,0,14,49,0,0,12,0,0,3,65,68,68,0,14,0,1,0,12,0,0,3
        db 83,85,66,0,14,0,2,0,12,0,0,3,77,85,76,0,14,0,3,0,12,0,0,3,68,73,86,0,14,0,4,0
        db 12,0,0,3,80,79,87,0,14,0,5,0,12,0,0,6,66,73,84,65,78,68,0,0,14,0,6,0,12,0,0,5
        db 66,73,84,79,82,0,0,0,14,0,7,0,12,0,0,3,67,77,80,0,14,0,8,0,12,0,0,3,71,69,84,0
        db 14,0,9,0,12,0,0,3,83,69,84,0,14,0,10,0,12,0,0,6,78,85,77,66,69,82,0,0,14,0,11,0
        db 12,0,0,6,83,84,82,73,78,71,0,0,14,0,12,0,12,0,0,4,71,71,69,84,0,0,0,0,14,0,13,0
        db 12,0,0,4,71,83,69,84,0,0,0,0,14,0,14,0,12,0,0,4,77,79,86,69,0,0,0,0,14,0,15,0
        db 12,0,0,3,68,69,70,0,14,0,16,0,12,0,0,4,80,65,83,83,0,0,0,0,14,0,17,0,12,0,0,4
        db 74,85,77,80,0,0,0,0,14,0,18,0,12,0,0,4,67,65,76,76,0,0,0,0,14,0,19,0,12,0,0,6
        db 82,69,84,85,82,78,0,0,14,0,20,0,12,0,0,2,73,70,0,0,14,0,21,0,12,0,0,5,68,69,66,85
        db 71,0,0,0,14,0,22,0,12,0,0,2,69,81,0,0,14,0,23,0,12,0,0,2,76,69,0,0,14,0,24,0
        db 12,0,0,2,76,84,0,0,14,0,25,0,12,0,0,4,68,73,67,84,0,0,0,0,14,0,26,0,12,0,0,4
        db 76,73,83,84,0,0,0,0,14,0,27,0,12,0,0,4,78,79,78,69,0,0,0,0,14,0,28,0,12,0,0,3
        db 76,69,78,0,14,0,29,0,12,0,0,3,80,79,83,0,14,0,30,0,12,0,0,6,80,65,82,65,77,83,0,0
        db 14,0,31,0,12,0,0,4,73,71,69,84,0,0,0,0,14,0,32,0,12,0,0,4,70,73,76,69,0,0,0,0
        db 14,0,33,0,12,0,0,4,78,65,77,69,0,0,0,0,14,0,34,0,12,0,0,2,78,69,0,0,14,0,35,0
        db 12,0,0,3,72,65,83,0,14,0,36,0,12,0,0,5,82,65,73,83,69,0,0,0,14,0,37,0,12,0,0,6
        db 83,69,84,74,77,80,0,0,14,0,38,0,12,0,0,3,77,79,68,0,14,0,39,0,12,0,0,3,76,83,72,0
        db 14,0,40,0,12,0,0,3,82,83,72,0,14,0,41,0,12,0,0,4,73,84,69,82,0,0,0,0,14,0,42,0
        db 12,0,0,3,68,69,76,0,14,0,43,0,12,0,0,4,82,69,71,83,0,0,0,0,14,0,44,0,12,0,0,6
        db 66,73,84,88,79,82,0,0,14,0,45,0,12,0,0,3,73,70,78,0,14,0,46,0,12,0,0,3,78,79,84,0
        db 14,0,47,0,12,0,0,6,66,73,84,78,79,84,0,0,14,0,48,0,30,4,0,8,99,108,97,115,115,32,68,83
        db 116,97,116,101,58,0,0,0,26,0,0,0,12,1,0,6,68,83,116,97,116,101,0,0,14,1,0,0,12,3,0,7
        db 115,101,116,109,101,116,97,0,13,2,3,0,15,3,0,0,12,5,0,6,111,98,106,101,99,116,0,0,13,4,5,0
        db 31,1,3,2,19,1,2,1,16,1,0,167,44,11,0,0,30,9,0,9,32,32,32,32,100,101,102,32,95,95,105,110
        db 105,116,95,95,40,115,101,108,102,44,99,111,100,101,44,102,110,97,109,101,41,58,0,0,12,1,0,14,99,111,114,101
        db 47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,8,95,95,105,110,105,116,95,95,0,0,0,0
        db 34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,28,4,0,0,9,3,0,4,30,11,0,10
        db 32,32,32,32,32,32,32,32,115,101,108,102,46,99,111,100,101,44,32,115,101,108,102,46,102,110,97,109,101,32,61,32
        db 99,111,100,101,44,102,110,97,109,101,0,0,15,4,2,0,15,5,3,0,12,6,0,4,99,111,100,101,0,0,0,0
        db 10,1,6,4,12,4,0,5,102,110,97,109,101,0,0,0,10,1,4,5,30,11,0,11,32,32,32,32,32,32,32,32
        db 115,101,108,102,46,108,105,110,101,115,32,61,32,115,101,108,102,46,99,111,100,101,46,115,112,108,105,116,40,39,92,110
        db 39,41,0,0,12,6,0,4,99,111,100,101,0,0,0,0,9,5,1,6,12,6,0,5,115,112,108,105,116,0,0,0
        db 9,5,5,6,12,6,0,1,10,0,0,0,31,4,6,1,19,4,5,4,12,5,0,5,108,105,110,101,115,0,0,0
        db 10,1,5,4,30,27,0,13,32,32,32,32,32,32,32,32,115,101,108,102,46,115,116,97,99,107,44,115,101,108,102,46
        db 111,117,116,44,115,101,108,102,46,95,115,99,111,112,101,105,44,115,101,108,102,46,116,115,116,97,99,107,44,115,101,108
        db 102,46,95,116,97,103,105,44,115,101,108,102,46,100,97,116,97,32,61,32,91,93,44,91,40,39,116,97,103,39,44,39
        db 69,79,70,39,41,93,44,48,44,91,93,44,48,44,123,125,0,0,0,0,27,5,0,0,15,4,5,0,12,8,0,3
        db 116,97,103,0,12,9,0,3,69,79,70,0,27,7,8,2,27,6,7,1,15,5,6,0,11,7,0,0,0,0,0,0
        db 0,0,0,0,15,6,7,0,27,8,0,0,15,7,8,0,11,9,0,0,0,0,0,0,0,0,0,0,15,8,9,0
        db 26,10,0,0,15,9,10,0,12,10,0,5,115,116,97,99,107,0,0,0,10,1,10,4,12,4,0,3,111,117,116,0
        db 10,1,4,5,12,4,0,7,95,115,99,111,112,101,105,0,10,1,4,6,12,4,0,6,116,115,116,97,99,107,0,0
        db 10,1,4,7,12,4,0,5,95,116,97,103,105,0,0,0,10,1,4,8,12,4,0,4,100,97,116,97,0,0,0,0
        db 10,1,4,9,30,7,0,14,32,32,32,32,32,32,32,32,115,101,108,102,46,101,114,114,111,114,32,61,32,70,97,108
        db 115,101,0,0,11,4,0,0,0,0,0,0,0,0,0,0,12,5,0,5,101,114,114,111,114,0,0,0,10,1,5,4
        db 0,0,0,0,12,2,0,8,95,95,105,110,105,116,95,95,0,0,0,0,10,0,2,1,16,2,1,93,44,19,0,0
        db 30,8,0,15,32,32,32,32,100,101,102,32,98,101,103,105,110,40,115,101,108,102,44,103,98,108,61,70,97,108,115,101
        db 41,58,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,5
        db 98,101,103,105,110,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,11,2,0,0,0,0,0,0,0,0,0,0
        db 28,3,0,0,32,2,0,3,30,46,0,16,32,32,32,32,32,32,32,32,105,102,32,108,101,110,40,115,101,108,102,46
        db 115,116,97,99,107,41,58,32,115,101,108,102,46,115,116,97,99,107,46,97,112,112,101,110,100,40,40,115,101,108,102,46
        db 118,97,114,115,44,115,101,108,102,46,114,50,110,44,115,101,108,102,46,110,50,114,44,115,101,108,102,46,95,116,109,112
        db 105,44,115,101,108,102,46,109,114,101,103,44,115,101,108,102,46,115,110,117,109,44,115,101,108,102,46,95,103,108,111,98
        db 97,108,115,44,115,101,108,102,46,108,105,110,101,110,111,44,115,101,108,102,46,103,108,111,98,97,108,115,44,115,101,108
        db 102,46,114,103,108,111,98,97,108,115,44,115,101,108,102,46,99,114,101,103,115,44,115,101,108,102,46,116,109,112,99,41
        db 41,0,0,0,12,5,0,3,108,101,110,0,13,4,5,0,12,6,0,5,115,116,97,99,107,0,0,0,9,5,1,6
        db 31,3,5,1,19,3,4,3,21,3,0,0,18,0,0,61,12,5,0,5,115,116,97,99,107,0,0,0,9,4,1,5
        db 12,5,0,6,97,112,112,101,110,100,0,0,9,4,4,5,12,18,0,4,118,97,114,115,0,0,0,0,9,6,1,18
        db 12,18,0,3,114,50,110,0,9,7,1,18,12,18,0,3,110,50,114,0,9,8,1,18,12,18,0,5,95,116,109,112
        db 105,0,0,0,9,9,1,18,12,18,0,4,109,114,101,103,0,0,0,0,9,10,1,18,12,18,0,4,115,110,117,109
        db 0,0,0,0,9,11,1,18,12,18,0,8,95,103,108,111,98,97,108,115,0,0,0,0,9,12,1,18,12,18,0,6
        db 108,105,110,101,110,111,0,0,9,13,1,18,12,18,0,7,103,108,111,98,97,108,115,0,9,14,1,18,12,18,0,8
        db 114,103,108,111,98,97,108,115,0,0,0,0,9,15,1,18,12,18,0,5,99,114,101,103,115,0,0,0,9,16,1,18
        db 12,18,0,4,116,109,112,99,0,0,0,0,9,17,1,18,27,5,6,12,31,3,5,1,19,3,4,3,18,0,0,24
        db 30,10,0,17,32,32,32,32,32,32,32,32,101,108,115,101,58,32,115,101,108,102,46,115,116,97,99,107,46,97,112,112
        db 101,110,100,40,78,111,110,101,41,0,0,0,12,5,0,5,115,116,97,99,107,0,0,0,9,4,1,5,12,5,0,6
        db 97,112,112,101,110,100,0,0,9,4,4,5,28,5,0,0,31,3,5,1,19,3,4,3,18,0,0,1,30,50,0,18
        db 32,32,32,32,32,32,32,32,115,101,108,102,46,118,97,114,115,44,115,101,108,102,46,114,50,110,44,115,101,108,102,46
        db 110,50,114,44,115,101,108,102,46,95,116,109,112,105,44,115,101,108,102,46,109,114,101,103,44,115,101,108,102,46,115,110
        db 117,109,44,115,101,108,102,46,95,103,108,111,98,97,108,115,44,115,101,108,102,46,108,105,110,101,110,111,44,115,101,108
        db 102,46,103,108,111,98,97,108,115,44,115,101,108,102,46,114,103,108,111,98,97,108,115,44,115,101,108,102,46,99,114,101
        db 103,115,44,115,101,108,102,46,116,109,112,99,32,61,32,91,93,44,123,125,44,123,125,44,48,44,48,44,115,116,114,40
        db 115,101,108,102,46,95,115,99,111,112,101,105,41,44,103,98,108,44,45,49,44,91,93,44,91,93,44,91,39,114,101,103
        db 115,39,93,44,48,0,0,0,27,4,0,0,15,3,4,0,26,5,0,0,15,4,5,0,26,6,0,0,15,5,6,0
        db 11,7,0,0,0,0,0,0,0,0,0,0,15,6,7,0,11,8,0,0,0,0,0,0,0,0,0,0,15,7,8,0
        db 12,11,0,3,115,116,114,0,13,10,11,0,12,12,0,7,95,115,99,111,112,101,105,0,9,11,1,12,31,9,11,1
        db 19,9,10,9,15,8,9,0,15,9,2,0,11,11,0,0,0,0,0,0,0,0,240,191,15,10,11,0,27,12,0,0
        db 15,11,12,0,27,13,0,0,15,12,13,0,12,15,0,4,114,101,103,115,0,0,0,0,27,14,15,1,15,13,14,0
        db 11,15,0,0,0,0,0,0,0,0,0,0,15,14,15,0,12,15,0,4,118,97,114,115,0,0,0,0,10,1,15,3
        db 12,3,0,3,114,50,110,0,10,1,3,4,12,3,0,3,110,50,114,0,10,1,3,5,12,3,0,5,95,116,109,112
        db 105,0,0,0,10,1,3,6,12,3,0,4,109,114,101,103,0,0,0,0,10,1,3,7,12,3,0,4,115,110,117,109
        db 0,0,0,0,10,1,3,8,12,3,0,8,95,103,108,111,98,97,108,115,0,0,0,0,10,1,3,9,12,3,0,6
        db 108,105,110,101,110,111,0,0,10,1,3,10,12,3,0,7,103,108,111,98,97,108,115,0,10,1,3,11,12,3,0,8
        db 114,103,108,111,98,97,108,115,0,0,0,0,10,1,3,12,12,3,0,5,99,114,101,103,115,0,0,0,10,1,3,13
        db 12,3,0,4,116,109,112,99,0,0,0,0,10,1,3,14,30,7,0,19,32,32,32,32,32,32,32,32,115,101,108,102
        db 46,95,115,99,111,112,101,105,32,43,61,32,49,0,0,0,12,4,0,7,95,115,99,111,112,101,105,0,9,3,1,4
        db 11,4,0,0,0,0,0,0,0,0,240,63,1,3,3,4,12,4,0,7,95,115,99,111,112,101,105,0,10,1,4,3
        db 30,7,0,20,32,32,32,32,32,32,32,32,105,110,115,101,114,116,40,115,101,108,102,46,99,114,101,103,115,41,0,0
        db 12,5,0,6,105,110,115,101,114,116,0,0,13,4,5,0,12,6,0,5,99,114,101,103,115,0,0,0,9,5,1,6
        db 31,3,5,1,19,3,4,3,0,0,0,0,12,3,0,5,98,101,103,105,110,0,0,0,10,0,3,2,16,3,1,51
        db 44,7,0,0,30,5,0,21,32,32,32,32,100,101,102,32,101,110,100,40,115,101,108,102,41,58,0,0,12,1,0,14
        db 99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,3,101,110,100,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,30,10,0,22,32,32,32,32,32,32,32,32,115,101,108,102,46,99,114,101,103,115,46,97
        db 112,112,101,110,100,40,115,101,108,102,46,109,114,101,103,41,0,0,0,0,12,4,0,5,99,114,101,103,115,0,0,0
        db 9,3,1,4,12,4,0,6,97,112,112,101,110,100,0,0,9,3,3,4,12,5,0,4,109,114,101,103,0,0,0,0
        db 9,4,1,5,31,2,4,1,19,2,3,2,30,5,0,23,32,32,32,32,32,32,32,32,99,111,100,101,40,69,79,70
        db 41,0,0,0,12,4,0,4,99,111,100,101,0,0,0,0,13,3,4,0,12,5,0,3,69,79,70,0,13,4,5,0
        db 31,2,4,1,19,2,3,2,30,7,0,29,32,32,32,32,32,32,32,32,105,102,32,115,101,108,102,46,116,109,112,99
        db 32,33,61,32,48,58,0,0,12,3,0,4,116,109,112,99,0,0,0,0,9,2,1,3,11,3,0,0,0,0,0,0
        db 0,0,0,0,35,2,2,3,21,2,0,0,18,0,0,39,30,17,0,30,32,32,32,32,32,32,32,32,32,32,32,32
        db 112,114,105,110,116,40,34,87,97,114,110,105,110,103,58,92,110,101,110,99,111,100,101,46,112,121,32,99,111,110,116,97
        db 105,110,115,32,97,32,114,101,103,105,115,116,101,114,32,108,101,97,107,92,110,34,41,0,12,4,0,5,112,114,105,110
        db 116,0,0,0,13,3,4,0,12,4,0,44,87,97,114,110,105,110,103,58,10,101,110,99,111,100,101,46,112,121,32,99
        db 111,110,116,97,105,110,115,32,97,32,114,101,103,105,115,116,101,114,32,108,101,97,107,10,0,0,0,0,31,2,4,1
        db 19,2,3,2,18,0,0,1,30,8,0,32,32,32,32,32,32,32,32,32,105,102,32,108,101,110,40,115,101,108,102,46
        db 115,116,97,99,107,41,32,62,32,49,58,0,11,2,0,0,0,0,0,0,0,0,240,63,12,5,0,3,108,101,110,0
        db 13,4,5,0,12,6,0,5,115,116,97,99,107,0,0,0,9,5,1,6,31,3,5,1,19,3,4,3,25,2,2,3
        db 21,2,0,0,18,0,0,149,30,41,0,33,32,32,32,32,32,32,32,32,32,32,32,32,115,101,108,102,46,118,97,114
        db 115,44,115,101,108,102,46,114,50,110,44,115,101,108,102,46,110,50,114,44,115,101,108,102,46,95,116,109,112,105,44,115
        db 101,108,102,46,109,114,101,103,44,115,101,108,102,46,115,110,117,109,44,115,101,108,102,46,95,103,108,111,98,97,108,115
        db 44,115,101,108,102,46,108,105,110,101,110,111,44,115,101,108,102,46,103,108,111,98,97,108,115,44,115,101,108,102,46,114
        db 103,108,111,98,97,108,115,44,115,101,108,102,46,99,114,101,103,115,44,115,101,108,102,46,116,109,112,99,32,61,32,115
        db 101,108,102,46,115,116,97,99,107,46,112,111,112,40,41,0,12,4,0,5,115,116,97,99,107,0,0,0,9,3,1,4
        db 12,4,0,3,112,111,112,0,9,3,3,4,31,2,0,0,19,2,3,2,11,4,0,0,0,0,0,0,0,0,0,0
        db 9,3,2,4,12,4,0,4,118,97,114,115,0,0,0,0,10,1,4,3,11,4,0,0,0,0,0,0,0,0,240,63
        db 9,3,2,4,12,4,0,3,114,50,110,0,10,1,4,3,11,4,0,0,0,0,0,0,0,0,0,64,9,3,2,4
        db 12,4,0,3,110,50,114,0,10,1,4,3,11,4,0,0,0,0,0,0,0,0,8,64,9,3,2,4,12,4,0,5
        db 95,116,109,112,105,0,0,0,10,1,4,3,11,4,0,0,0,0,0,0,0,0,16,64,9,3,2,4,12,4,0,4
        db 109,114,101,103,0,0,0,0,10,1,4,3,11,4,0,0,0,0,0,0,0,0,20,64,9,3,2,4,12,4,0,4
        db 115,110,117,109,0,0,0,0,10,1,4,3,11,4,0,0,0,0,0,0,0,0,24,64,9,3,2,4,12,4,0,8
        db 95,103,108,111,98,97,108,115,0,0,0,0,10,1,4,3,11,4,0,0,0,0,0,0,0,0,28,64,9,3,2,4
        db 12,4,0,6,108,105,110,101,110,111,0,0,10,1,4,3,11,4,0,0,0,0,0,0,0,0,32,64,9,3,2,4
        db 12,4,0,7,103,108,111,98,97,108,115,0,10,1,4,3,11,4,0,0,0,0,0,0,0,0,34,64,9,3,2,4
        db 12,4,0,8,114,103,108,111,98,97,108,115,0,0,0,0,10,1,4,3,11,4,0,0,0,0,0,0,0,0,36,64
        db 9,3,2,4,12,4,0,5,99,114,101,103,115,0,0,0,10,1,4,3,11,4,0,0,0,0,0,0,0,0,38,64
        db 9,3,2,4,12,4,0,4,116,109,112,99,0,0,0,0,10,1,4,3,18,0,0,20,30,8,0,34,32,32,32,32
        db 32,32,32,32,101,108,115,101,58,32,115,101,108,102,46,115,116,97,99,107,46,112,111,112,40,41,0,0,12,4,0,5
        db 115,116,97,99,107,0,0,0,9,3,1,4,12,4,0,3,112,111,112,0,9,3,3,4,31,2,0,0,19,2,3,2
        db 18,0,0,1,0,0,0,0,12,4,0,3,101,110,100,0,10,0,4,3,30,8,0,37,100,101,102,32,105,110,115,101
        db 114,116,40,118,41,58,32,68,46,111,117,116,46,97,112,112,101,110,100,40,118,41,0,0,16,0,0,37,44,5,0,0
        db 30,8,0,37,100,101,102,32,105,110,115,101,114,116,40,118,41,58,32,68,46,111,117,116,46,97,112,112,101,110,100,40
        db 118,41,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,6
        db 105,110,115,101,114,116,0,0,34,1,0,0,28,2,0,0,9,1,0,2,12,4,0,1,68,0,0,0,13,3,4,0
        db 12,4,0,3,111,117,116,0,9,3,3,4,12,4,0,6,97,112,112,101,110,100,0,0,9,3,3,4,15,4,1,0
        db 31,2,4,1,19,2,3,2,0,0,0,0,12,4,0,6,105,110,115,101,114,116,0,0,14,4,0,0,30,4,0,38
        db 100,101,102,32,119,114,105,116,101,40,118,41,58,0,0,0,16,4,0,121,44,14,0,0,30,4,0,38,100,101,102,32
        db 119,114,105,116,101,40,118,41,58,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0
        db 33,1,0,0,12,1,0,5,119,114,105,116,101,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,7,0,39
        db 32,32,32,32,105,102,32,105,115,116,121,112,101,40,118,44,39,108,105,115,116,39,41,58,0,0,0,0,12,4,0,6
        db 105,115,116,121,112,101,0,0,13,3,4,0,15,4,1,0,12,5,0,4,108,105,115,116,0,0,0,0,31,2,4,2
        db 19,2,3,2,21,2,0,0,18,0,0,22,30,5,0,40,32,32,32,32,32,32,32,32,105,110,115,101,114,116,40,118
        db 41,0,0,0,12,4,0,6,105,110,115,101,114,116,0,0,13,3,4,0,15,4,1,0,31,2,4,1,19,2,3,2
        db 30,4,0,41,32,32,32,32,32,32,32,32,114,101,116,117,114,110,0,0,28,2,0,0,20,2,0,0,18,0,0,1
        db 30,8,0,42,32,32,32,32,102,111,114,32,110,32,105,110,32,114,97,110,103,101,40,48,44,108,101,110,40,118,41,44
        db 52,41,58,0,12,5,0,5,114,97,110,103,101,0,0,0,13,4,5,0,11,5,0,0,0,0,0,0,0,0,0,0
        db 12,9,0,3,108,101,110,0,13,8,9,0,15,9,1,0,31,6,9,1,19,6,8,6,11,7,0,0,0,0,0,0
        db 0,0,16,64,31,3,5,3,19,3,4,3,11,4,0,0,0,0,0,0,0,0,0,0,42,2,3,4,18,0,0,29
        db 30,9,0,43,32,32,32,32,32,32,32,32,105,110,115,101,114,116,40,40,39,100,97,116,97,39,44,118,91,110,58,110
        db 43,52,93,41,41,0,0,0,12,7,0,6,105,110,115,101,114,116,0,0,13,6,7,0,12,8,0,4,100,97,116,97
        db 0,0,0,0,15,11,2,0,11,13,0,0,0,0,0,0,0,0,16,64,1,12,2,13,27,10,11,2,9,9,1,10
        db 27,7,8,2,31,5,7,1,19,5,6,5,18,0,255,227,0,0,0,0,12,5,0,5,119,114,105,116,101,0,0,0
        db 14,5,4,0,30,4,0,44,100,101,102,32,115,101,116,112,111,115,40,118,41,58,0,0,16,5,0,185,44,12,0,0
        db 30,4,0,44,100,101,102,32,115,101,116,112,111,115,40,118,41,58,0,0,12,1,0,14,99,111,114,101,47,101,110,99
        db 111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,6,115,101,116,112,111,115,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,30,8,0,45,32,32,32,32,105,102,32,39,45,110,111,112,111,115,39,32,105,110,32,65,82,71,86,58
        db 32,114,101,116,117,114,110,0,12,3,0,4,65,82,71,86,0,0,0,0,13,2,3,0,12,3,0,6,45,110,111,112
        db 111,115,0,0,36,2,2,3,21,2,0,0,18,0,0,4,28,2,0,0,20,2,0,0,18,0,0,1,30,4,0,46
        db 32,32,32,32,108,105,110,101,44,120,32,61,32,118,0,0,11,4,0,0,0,0,0,0,0,0,0,0,9,3,1,4
        db 15,2,3,0,11,5,0,0,0,0,0,0,0,0,240,63,9,4,1,5,15,3,4,0,30,8,0,47,32,32,32,32
        db 105,102,32,108,105,110,101,32,61,61,32,68,46,108,105,110,101,110,111,58,32,114,101,116,117,114,110,0,12,5,0,1
        db 68,0,0,0,13,4,5,0,12,5,0,6,108,105,110,101,110,111,0,0,9,4,4,5,23,1,2,4,21,1,0,0
        db 18,0,0,4,28,1,0,0,20,1,0,0,18,0,0,1,30,7,0,48,32,32,32,32,116,101,120,116,32,61,32,68
        db 46,108,105,110,101,115,91,108,105,110,101,45,49,93,0,0,12,5,0,1,68,0,0,0,13,4,5,0,12,5,0,5
        db 108,105,110,101,115,0,0,0,9,4,4,5,11,6,0,0,0,0,0,0,0,0,240,63,2,5,2,6,9,4,4,5
        db 15,1,4,0,30,5,0,49,32,32,32,32,68,46,108,105,110,101,110,111,32,61,32,108,105,110,101,0,12,5,0,1
        db 68,0,0,0,13,4,5,0,12,5,0,6,108,105,110,101,110,111,0,0,10,4,5,2,30,10,0,50,32,32,32,32
        db 118,97,108,32,61,32,116,101,120,116,32,43,32,34,92,48,34,42,40,52,45,108,101,110,40,116,101,120,116,41,37,52
        db 41,0,0,0,12,6,0,1,0,0,0,0,11,7,0,0,0,0,0,0,0,0,16,64,12,10,0,3,108,101,110,0
        db 13,9,10,0,15,10,1,0,31,8,10,1,19,8,9,8,11,9,0,0,0,0,0,0,0,0,16,64,39,8,8,9
        db 2,7,7,8,3,6,6,7,1,5,1,6,15,4,5,0,30,9,0,51,32,32,32,32,99,111,100,101,95,49,54,40
        db 80,79,83,44,108,101,110,40,118,97,108,41,47,52,44,108,105,110,101,41,0,0,0,0,12,7,0,7,99,111,100,101
        db 95,49,54,0,13,6,7,0,12,10,0,3,80,79,83,0,13,7,10,0,12,11,0,3,108,101,110,0,13,10,11,0
        db 15,11,4,0,31,8,11,1,19,8,10,8,11,10,0,0,0,0,0,0,0,0,16,64,4,8,8,10,15,9,2,0
        db 31,5,7,3,19,5,6,5,30,4,0,52,32,32,32,32,119,114,105,116,101,40,118,97,108,41,0,0,12,7,0,5
        db 119,114,105,116,101,0,0,0,13,6,7,0,15,7,4,0,31,5,7,1,19,5,6,5,0,0,0,0,12,6,0,6
        db 115,101,116,112,111,115,0,0,14,6,5,0,30,7,0,53,100,101,102,32,99,111,100,101,40,105,44,97,61,48,44,98
        db 61,48,44,99,61,48,41,58,0,0,0,0,16,6,0,168,44,13,0,0,30,7,0,53,100,101,102,32,99,111,100,101
        db 40,105,44,97,61,48,44,98,61,48,44,99,61,48,41,58,0,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99
        db 111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,4,99,111,100,101,0,0,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,11,2,0,0,0,0,0,0,0,0,0,0,28,3,0,0,32,2,0,3,11,3,0,0,0,0,0,0
        db 0,0,0,0,28,4,0,0,32,3,0,4,11,4,0,0,0,0,0,0,0,0,0,0,28,5,0,0,32,4,0,5
        db 30,10,0,54,32,32,32,32,105,102,32,110,111,116,32,105,115,116,121,112,101,40,105,44,39,110,117,109,98,101,114,39
        db 41,58,32,114,97,105,115,101,0,0,0,0,12,8,0,6,105,115,116,121,112,101,0,0,13,7,8,0,15,8,1,0
        db 12,9,0,6,110,117,109,98,101,114,0,0,31,6,8,2,19,6,7,6,47,5,6,0,21,5,0,0,18,0,0,4
        db 28,5,0,0,37,5,0,0,18,0,0,1,30,10,0,55,32,32,32,32,105,102,32,110,111,116,32,105,115,116,121,112
        db 101,40,97,44,39,110,117,109,98,101,114,39,41,58,32,114,97,105,115,101,0,0,0,0,12,8,0,6,105,115,116,121
        db 112,101,0,0,13,7,8,0,15,8,2,0,12,9,0,6,110,117,109,98,101,114,0,0,31,6,8,2,19,6,7,6
        db 47,5,6,0,21,5,0,0,18,0,0,4,28,5,0,0,37,5,0,0,18,0,0,1,30,10,0,56,32,32,32,32
        db 105,102,32,110,111,116,32,105,115,116,121,112,101,40,98,44,39,110,117,109,98,101,114,39,41,58,32,114,97,105,115,101
        db 0,0,0,0,12,8,0,6,105,115,116,121,112,101,0,0,13,7,8,0,15,8,3,0,12,9,0,6,110,117,109,98
        db 101,114,0,0,31,6,8,2,19,6,7,6,47,5,6,0,21,5,0,0,18,0,0,4,28,5,0,0,37,5,0,0
        db 18,0,0,1,30,10,0,57,32,32,32,32,105,102,32,110,111,116,32,105,115,116,121,112,101,40,99,44,39,110,117,109
        db 98,101,114,39,41,58,32,114,97,105,115,101,0,0,0,0,12,8,0,6,105,115,116,121,112,101,0,0,13,7,8,0
        db 15,8,4,0,12,9,0,6,110,117,109,98,101,114,0,0,31,6,8,2,19,6,7,6,47,5,6,0,21,5,0,0
        db 18,0,0,4,28,5,0,0,37,5,0,0,18,0,0,1,30,7,0,58,32,32,32,32,119,114,105,116,101,40,40,39
        db 99,111,100,101,39,44,105,44,97,44,98,44,99,41,41,0,12,7,0,5,119,114,105,116,101,0,0,0,13,6,7,0
        db 12,8,0,4,99,111,100,101,0,0,0,0,15,9,1,0,15,10,2,0,15,11,3,0,15,12,4,0,27,7,8,5
        db 31,5,7,1,19,5,6,5,0,0,0,0,12,7,0,4,99,111,100,101,0,0,0,0,14,7,6,0,30,5,0,59
        db 100,101,102,32,99,111,100,101,95,49,54,40,105,44,97,44,98,41,58,0,16,7,0,80,44,11,0,0,30,5,0,59
        db 100,101,102,32,99,111,100,101,95,49,54,40,105,44,97,44,98,41,58,0,12,1,0,14,99,111,114,101,47,101,110,99
        db 111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,7,99,111,100,101,95,49,54,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,28,3,0,0,9,2,0,3,28,4,0,0,9,3,0,4,30,7,0,60,32,32,32,32,105,102,32,98
        db 32,60,32,48,58,32,98,32,43,61,32,48,120,56,48,48,48,0,0,0,11,5,0,0,0,0,0,0,0,0,0,0
        db 25,4,3,5,21,4,0,0,18,0,0,7,11,5,0,0,0,0,0,0,0,0,224,64,1,4,3,5,15,3,4,0
        db 18,0,0,1,30,10,0,61,32,32,32,32,99,111,100,101,40,105,44,97,44,40,98,38,48,120,102,102,48,48,41,62
        db 62,56,44,40,98,38,48,120,102,102,41,62,62,48,41,0,12,6,0,4,99,111,100,101,0,0,0,0,13,5,6,0
        db 15,6,1,0,15,7,2,0,11,10,0,0,0,0,0,0,0,224,239,64,6,8,3,10,11,10,0,0,0,0,0,0
        db 0,0,32,64,41,8,8,10,11,10,0,0,0,0,0,0,0,224,111,64,6,9,3,10,11,10,0,0,0,0,0,0
        db 0,0,0,0,41,9,9,10,31,4,6,4,19,4,5,4,0,0,0,0,12,8,0,7,99,111,100,101,95,49,54,0
        db 14,8,7,0,30,6,0,62,100,101,102,32,103,101,116,95,99,111,100,101,49,54,40,105,44,97,44,98,41,58,0,0
        db 16,8,0,64,44,11,0,0,30,6,0,62,100,101,102,32,103,101,116,95,99,111,100,101,49,54,40,105,44,97,44,98
        db 41,58,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,10
        db 103,101,116,95,99,111,100,101,49,54,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3
        db 28,4,0,0,9,3,0,4,30,13,0,63,32,32,32,32,114,101,116,117,114,110,32,40,39,99,111,100,101,39,44,105
        db 44,97,44,40,98,38,48,120,102,102,48,48,41,62,62,56,44,40,98,38,48,120,102,102,41,62,62,48,41,0,0,0
        db 12,5,0,4,99,111,100,101,0,0,0,0,15,6,1,0,15,7,2,0,11,10,0,0,0,0,0,0,0,224,239,64
        db 6,8,3,10,11,10,0,0,0,0,0,0,0,0,32,64,41,8,8,10,11,10,0,0,0,0,0,0,0,224,111,64
        db 6,9,3,10,11,10,0,0,0,0,0,0,0,0,0,0,41,9,9,10,27,4,5,5,20,4,0,0,0,0,0,0
        db 12,9,0,10,103,101,116,95,99,111,100,101,49,54,0,0,14,9,8,0,30,7,0,65,100,101,102,32,95,100,111,95
        db 115,116,114,105,110,103,40,118,44,114,61,78,111,110,101,41,58,0,0,0,16,9,0,113,44,11,0,0,30,7,0,65
        db 100,101,102,32,95,100,111,95,115,116,114,105,110,103,40,118,44,114,61,78,111,110,101,41,58,0,0,0,12,1,0,14
        db 99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,10,95,100,111,95,115,116,114,105
        db 110,103,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,2,0,0,28,3,0,0,32,2,0,3,30,5,0,66
        db 32,32,32,32,114,32,61,32,103,101,116,95,116,109,112,40,114,41,0,0,12,5,0,7,103,101,116,95,116,109,112,0
        db 13,4,5,0,15,5,2,0,31,3,5,1,19,3,4,3,15,2,3,0,30,8,0,67,32,32,32,32,118,97,108,32
        db 61,32,118,32,43,32,34,92,48,34,42,40,52,45,108,101,110,40,118,41,37,52,41,0,12,5,0,1,0,0,0,0
        db 11,6,0,0,0,0,0,0,0,0,16,64,12,9,0,3,108,101,110,0,13,8,9,0,15,9,1,0,31,7,9,1
        db 19,7,8,7,11,8,0,0,0,0,0,0,0,0,16,64,39,7,7,8,2,6,6,7,3,5,5,6,1,4,1,5
        db 15,3,4,0,30,8,0,68,32,32,32,32,99,111,100,101,95,49,54,40,83,84,82,73,78,71,44,114,44,108,101,110
        db 40,118,41,41,0,0,0,0,12,6,0,7,99,111,100,101,95,49,54,0,13,5,6,0,12,9,0,6,83,84,82,73
        db 78,71,0,0,13,6,9,0,15,7,2,0,12,10,0,3,108,101,110,0,13,9,10,0,15,10,1,0,31,8,10,1
        db 19,8,9,8,31,4,6,3,19,4,5,4,30,4,0,69,32,32,32,32,119,114,105,116,101,40,118,97,108,41,0,0
        db 12,6,0,5,119,114,105,116,101,0,0,0,13,5,6,0,15,6,3,0,31,4,6,1,19,4,5,4,30,4,0,70
        db 32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0,20,2,0,0,0,0,0,0,12,10,0,10,95,100,111,95
        db 115,116,114,105,110,103,0,0,14,10,9,0,30,7,0,71,100,101,102,32,100,111,95,115,116,114,105,110,103,40,116,44
        db 114,61,78,111,110,101,41,58,0,0,0,0,16,10,0,48,44,8,0,0,30,7,0,71,100,101,102,32,100,111,95,115
        db 116,114,105,110,103,40,116,44,114,61,78,111,110,101,41,58,0,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99
        db 111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,9,100,111,95,115,116,114,105,110,103,0,0,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,28,2,0,0,28,3,0,0,32,2,0,3,30,8,0,72,32,32,32,32,114,101,116,117
        db 114,110,32,95,100,111,95,115,116,114,105,110,103,40,116,46,118,97,108,44,114,41,0,0,12,5,0,10,95,100,111,95
        db 115,116,114,105,110,103,0,0,13,4,5,0,12,7,0,3,118,97,108,0,9,5,1,7,15,6,2,0,31,3,5,2
        db 19,3,4,3,20,3,0,0,0,0,0,0,12,11,0,9,100,111,95,115,116,114,105,110,103,0,0,0,14,11,10,0
        db 30,7,0,74,100,101,102,32,95,100,111,95,110,117,109,98,101,114,40,118,44,114,61,78,111,110,101,41,58,0,0,0
        db 16,11,0,98,44,10,0,0,30,7,0,74,100,101,102,32,95,100,111,95,110,117,109,98,101,114,40,118,44,114,61,78
        db 111,110,101,41,58,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0
        db 12,1,0,10,95,100,111,95,110,117,109,98,101,114,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,2,0,0
        db 28,3,0,0,32,2,0,3,30,5,0,75,32,32,32,32,114,32,61,32,103,101,116,95,116,109,112,40,114,41,0,0
        db 12,5,0,7,103,101,116,95,116,109,112,0,13,4,5,0,15,5,2,0,31,3,5,1,19,3,4,3,15,2,3,0
        db 30,6,0,76,32,32,32,32,99,111,100,101,40,78,85,77,66,69,82,44,114,44,48,44,48,41,0,0,12,5,0,4
        db 99,111,100,101,0,0,0,0,13,4,5,0,12,9,0,6,78,85,77,66,69,82,0,0,13,5,9,0,15,6,2,0
        db 11,7,0,0,0,0,0,0,0,0,0,0,11,8,0,0,0,0,0,0,0,0,0,0,31,3,5,4,19,3,4,3
        db 30,7,0,77,32,32,32,32,119,114,105,116,101,40,102,112,97,99,107,40,110,117,109,98,101,114,40,118,41,41,41,0
        db 12,5,0,5,119,114,105,116,101,0,0,0,13,4,5,0,12,7,0,5,102,112,97,99,107,0,0,0,13,6,7,0
        db 12,9,0,6,110,117,109,98,101,114,0,0,13,8,9,0,15,9,1,0,31,7,9,1,19,7,8,7,31,5,7,1
        db 19,5,6,5,31,3,5,1,19,3,4,3,30,4,0,78,32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0
        db 20,2,0,0,0,0,0,0,12,12,0,10,95,100,111,95,110,117,109,98,101,114,0,0,14,12,11,0,30,7,0,79
        db 100,101,102,32,100,111,95,110,117,109,98,101,114,40,116,44,114,61,78,111,110,101,41,58,0,0,0,0,16,12,0,48
        db 44,8,0,0,30,7,0,79,100,101,102,32,100,111,95,110,117,109,98,101,114,40,116,44,114,61,78,111,110,101,41,58
        db 0,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,9
        db 100,111,95,110,117,109,98,101,114,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,2,0,0,28,3,0,0
        db 32,2,0,3,30,8,0,80,32,32,32,32,114,101,116,117,114,110,32,95,100,111,95,110,117,109,98,101,114,40,116,46
        db 118,97,108,44,114,41,0,0,12,5,0,10,95,100,111,95,110,117,109,98,101,114,0,0,13,4,5,0,12,7,0,3
        db 118,97,108,0,9,5,1,7,15,6,2,0,31,3,5,2,19,3,4,3,20,3,0,0,0,0,0,0,12,13,0,9
        db 100,111,95,110,117,109,98,101,114,0,0,0,14,13,12,0,30,4,0,82,100,101,102,32,103,101,116,95,116,97,103,40
        db 41,58,0,0,16,13,0,68,44,6,0,0,30,4,0,82,100,101,102,32,103,101,116,95,116,97,103,40,41,58,0,0
        db 12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,7,103,101,116,95
        db 116,97,103,0,34,1,0,0,30,6,0,83,32,32,32,32,107,32,61,32,115,116,114,40,68,46,95,116,97,103,105,41
        db 0,0,0,0,12,4,0,3,115,116,114,0,13,3,4,0,12,5,0,1,68,0,0,0,13,4,5,0,12,5,0,5
        db 95,116,97,103,105,0,0,0,9,4,4,5,31,2,4,1,19,2,3,2,15,1,2,0,30,5,0,84,32,32,32,32
        db 68,46,95,116,97,103,105,32,43,61,32,49,0,0,0,0,12,3,0,1,68,0,0,0,13,2,3,0,12,4,0,1
        db 68,0,0,0,13,3,4,0,12,4,0,5,95,116,97,103,105,0,0,0,9,3,3,4,11,4,0,0,0,0,0,0
        db 0,0,240,63,1,3,3,4,12,4,0,5,95,116,97,103,105,0,0,0,10,2,4,3,30,4,0,85,32,32,32,32
        db 114,101,116,117,114,110,32,107,0,0,0,0,20,1,0,0,0,0,0,0,12,14,0,7,103,101,116,95,116,97,103,0
        db 14,14,13,0,30,5,0,86,100,101,102,32,115,116,97,99,107,95,116,97,103,40,41,58,0,0,0,0,16,14,0,60
        db 44,5,0,0,30,5,0,86,100,101,102,32,115,116,97,99,107,95,116,97,103,40,41,58,0,0,0,0,12,1,0,14
        db 99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,9,115,116,97,99,107,95,116,97
        db 103,0,0,0,34,1,0,0,30,5,0,87,32,32,32,32,107,32,61,32,103,101,116,95,116,97,103,40,41,0,0,0
        db 12,4,0,7,103,101,116,95,116,97,103,0,13,3,4,0,31,2,0,0,19,2,3,2,15,1,2,0,30,6,0,88
        db 32,32,32,32,68,46,116,115,116,97,99,107,46,97,112,112,101,110,100,40,107,41,0,0,12,4,0,1,68,0,0,0
        db 13,3,4,0,12,4,0,6,116,115,116,97,99,107,0,0,9,3,3,4,12,4,0,6,97,112,112,101,110,100,0,0
        db 9,3,3,4,15,4,1,0,31,2,4,1,19,2,3,2,30,4,0,89,32,32,32,32,114,101,116,117,114,110,32,107
        db 0,0,0,0,20,1,0,0,0,0,0,0,12,15,0,9,115,116,97,99,107,95,116,97,103,0,0,0,14,15,14,0
        db 30,4,0,90,100,101,102,32,112,111,112,95,116,97,103,40,41,58,0,0,16,15,0,36,44,4,0,0,30,4,0,90
        db 100,101,102,32,112,111,112,95,116,97,103,40,41,58,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46
        db 112,121,0,0,33,1,0,0,12,1,0,7,112,111,112,95,116,97,103,0,34,1,0,0,30,5,0,91,32,32,32,32
        db 68,46,116,115,116,97,99,107,46,112,111,112,40,41,0,0,12,3,0,1,68,0,0,0,13,2,3,0,12,3,0,6
        db 116,115,116,97,99,107,0,0,9,2,2,3,12,3,0,3,112,111,112,0,9,2,2,3,31,1,0,0,19,1,2,1
        db 0,0,0,0,12,16,0,7,112,111,112,95,116,97,103,0,14,16,15,0,30,4,0,93,100,101,102,32,116,97,103,40
        db 42,116,41,58,0,0,0,0,16,16,0,87,44,12,0,0,30,4,0,93,100,101,102,32,116,97,103,40,42,116,41,58
        db 0,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,3
        db 116,97,103,0,34,1,0,0,12,2,0,1,42,0,0,0,9,1,0,2,30,13,0,94,32,32,32,32,116,32,61,32
        db 68,46,115,110,117,109,43,39,58,39,43,39,58,39,46,106,111,105,110,40,91,115,116,114,40,118,41,32,102,111,114,32
        db 118,32,105,110,32,116,93,41,0,0,0,0,12,3,0,1,68,0,0,0,13,2,3,0,12,3,0,4,115,110,117,109
        db 0,0,0,0,9,2,2,3,12,3,0,1,58,0,0,0,1,2,2,3,12,4,0,1,58,0,0,0,12,5,0,4
        db 106,111,105,110,0,0,0,0,9,4,4,5,27,6,0,0,11,8,0,0,0,0,0,0,0,0,0,0,42,7,1,8
        db 18,0,0,10,12,11,0,3,115,116,114,0,13,10,11,0,15,11,7,0,31,9,11,1,19,9,10,9,28,10,0,0
        db 10,6,10,9,18,0,255,246,15,5,6,0,31,3,5,1,19,3,4,3,1,2,2,3,15,1,2,0,30,6,0,95
        db 32,32,32,32,105,110,115,101,114,116,40,40,39,116,97,103,39,44,116,41,41,0,0,0,12,4,0,6,105,110,115,101
        db 114,116,0,0,13,3,4,0,12,8,0,3,116,97,103,0,15,9,1,0,27,4,8,2,31,2,4,1,19,2,3,2
        db 0,0,0,0,12,17,0,3,116,97,103,0,14,17,16,0,30,4,0,96,100,101,102,32,106,117,109,112,40,42,116,41
        db 58,0,0,0,16,17,0,89,44,12,0,0,30,4,0,96,100,101,102,32,106,117,109,112,40,42,116,41,58,0,0,0
        db 12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,4,106,117,109,112
        db 0,0,0,0,34,1,0,0,12,2,0,1,42,0,0,0,9,1,0,2,30,13,0,97,32,32,32,32,116,32,61,32
        db 68,46,115,110,117,109,43,39,58,39,43,39,58,39,46,106,111,105,110,40,91,115,116,114,40,118,41,32,102,111,114,32
        db 118,32,105,110,32,116,93,41,0,0,0,0,12,3,0,1,68,0,0,0,13,2,3,0,12,3,0,4,115,110,117,109
        db 0,0,0,0,9,2,2,3,12,3,0,1,58,0,0,0,1,2,2,3,12,4,0,1,58,0,0,0,12,5,0,4
        db 106,111,105,110,0,0,0,0,9,4,4,5,27,6,0,0,11,8,0,0,0,0,0,0,0,0,0,0,42,7,1,8
        db 18,0,0,10,12,11,0,3,115,116,114,0,13,10,11,0,15,11,7,0,31,9,11,1,19,9,10,9,28,10,0,0
        db 10,6,10,9,18,0,255,246,15,5,6,0,31,3,5,1,19,3,4,3,1,2,2,3,15,1,2,0,30,6,0,98
        db 32,32,32,32,105,110,115,101,114,116,40,40,39,106,117,109,112,39,44,116,41,41,0,0,12,4,0,6,105,110,115,101
        db 114,116,0,0,13,3,4,0,12,8,0,4,106,117,109,112,0,0,0,0,15,9,1,0,27,4,8,2,31,2,4,1
        db 19,2,3,2,0,0,0,0,12,18,0,4,106,117,109,112,0,0,0,0,14,18,17,0,30,4,0,99,100,101,102,32
        db 115,101,116,106,109,112,40,42,116,41,58,0,16,18,0,90,44,12,0,0,30,4,0,99,100,101,102,32,115,101,116,106
        db 109,112,40,42,116,41,58,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0
        db 12,1,0,6,115,101,116,106,109,112,0,0,34,1,0,0,12,2,0,1,42,0,0,0,9,1,0,2,30,13,0,100
        db 32,32,32,32,116,32,61,32,68,46,115,110,117,109,43,39,58,39,43,39,58,39,46,106,111,105,110,40,91,115,116,114
        db 40,118,41,32,102,111,114,32,118,32,105,110,32,116,93,41,0,0,0,0,12,3,0,1,68,0,0,0,13,2,3,0
        db 12,3,0,4,115,110,117,109,0,0,0,0,9,2,2,3,12,3,0,1,58,0,0,0,1,2,2,3,12,4,0,1
        db 58,0,0,0,12,5,0,4,106,111,105,110,0,0,0,0,9,4,4,5,27,6,0,0,11,8,0,0,0,0,0,0
        db 0,0,0,0,42,7,1,8,18,0,0,10,12,11,0,3,115,116,114,0,13,10,11,0,15,11,7,0,31,9,11,1
        db 19,9,10,9,28,10,0,0,10,6,10,9,18,0,255,246,15,5,6,0,31,3,5,1,19,3,4,3,1,2,2,3
        db 15,1,2,0,30,7,0,101,32,32,32,32,105,110,115,101,114,116,40,40,39,115,101,116,106,109,112,39,44,116,41,41
        db 0,0,0,0,12,4,0,6,105,110,115,101,114,116,0,0,13,3,4,0,12,8,0,6,115,101,116,106,109,112,0,0
        db 15,9,1,0,27,4,8,2,31,2,4,1,19,2,3,2,0,0,0,0,12,19,0,6,115,101,116,106,109,112,0,0
        db 14,19,18,0,30,4,0,102,100,101,102,32,102,110,99,40,42,116,41,58,0,0,0,0,16,19,0,108,44,12,0,0
        db 30,4,0,102,100,101,102,32,102,110,99,40,42,116,41,58,0,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99
        db 111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,3,102,110,99,0,34,1,0,0,12,2,0,1,42,0,0,0
        db 9,1,0,2,30,13,0,103,32,32,32,32,116,32,61,32,68,46,115,110,117,109,43,39,58,39,43,39,58,39,46,106
        db 111,105,110,40,91,115,116,114,40,118,41,32,102,111,114,32,118,32,105,110,32,116,93,41,0,0,0,0,12,3,0,1
        db 68,0,0,0,13,2,3,0,12,3,0,4,115,110,117,109,0,0,0,0,9,2,2,3,12,3,0,1,58,0,0,0
        db 1,2,2,3,12,4,0,1,58,0,0,0,12,5,0,4,106,111,105,110,0,0,0,0,9,4,4,5,27,6,0,0
        db 11,8,0,0,0,0,0,0,0,0,0,0,42,7,1,8,18,0,0,10,12,11,0,3,115,116,114,0,13,10,11,0
        db 15,11,7,0,31,9,11,1,19,9,10,9,28,10,0,0,10,6,10,9,18,0,255,246,15,5,6,0,31,3,5,1
        db 19,3,4,3,1,2,2,3,15,1,2,0,30,5,0,104,32,32,32,32,114,32,61,32,103,101,116,95,114,101,103,40
        db 116,41,0,0,12,5,0,7,103,101,116,95,114,101,103,0,13,4,5,0,15,5,1,0,31,3,5,1,19,3,4,3
        db 15,2,3,0,30,6,0,105,32,32,32,32,105,110,115,101,114,116,40,40,39,102,110,99,39,44,114,44,116,41,41,0
        db 12,5,0,6,105,110,115,101,114,116,0,0,13,4,5,0,12,8,0,3,102,110,99,0,15,9,2,0,15,10,1,0
        db 27,5,8,3,31,3,5,1,19,3,4,3,30,4,0,106,32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0
        db 20,2,0,0,0,0,0,0,12,20,0,3,102,110,99,0,14,20,19,0,30,4,0,108,100,101,102,32,109,97,112,95
        db 116,97,103,115,40,41,58,0,16,20,2,176,44,17,0,0,30,4,0,108,100,101,102,32,109,97,112,95,116,97,103,115
        db 40,41,58,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,8
        db 109,97,112,95,116,97,103,115,0,0,0,0,34,1,0,0,30,4,0,109,32,32,32,32,116,97,103,115,32,61,32,123
        db 125,0,0,0,26,2,0,0,15,1,2,0,30,4,0,110,32,32,32,32,111,117,116,32,61,32,91,93,0,0,0,0
        db 27,3,0,0,15,2,3,0,30,3,0,111,32,32,32,32,110,32,61,32,48,0,0,0,11,4,0,0,0,0,0,0
        db 0,0,0,0,15,3,4,0,30,6,0,112,32,32,32,32,102,111,114,32,105,116,101,109,32,105,110,32,68,46,111,117
        db 116,58,0,0,12,6,0,1,68,0,0,0,13,5,6,0,12,6,0,3,111,117,116,0,9,5,5,6,11,6,0,0
        db 0,0,0,0,0,0,0,0,42,4,5,6,18,0,0,145,30,8,0,113,32,32,32,32,32,32,32,32,105,102,32,105
        db 116,101,109,91,48,93,32,61,61,32,39,116,97,103,39,58,0,0,0,0,11,8,0,0,0,0,0,0,0,0,0,0
        db 9,7,4,8,12,8,0,3,116,97,103,0,23,7,7,8,21,7,0,0,18,0,0,24,30,8,0,114,32,32,32,32
        db 32,32,32,32,32,32,32,32,116,97,103,115,91,105,116,101,109,91,49,93,93,32,61,32,110,0,0,0,11,8,0,0
        db 0,0,0,0,0,0,240,63,9,7,4,8,10,1,7,3,30,6,0,115,32,32,32,32,32,32,32,32,32,32,32,32
        db 99,111,110,116,105,110,117,101,0,0,0,0,18,0,255,215,18,0,0,1,30,8,0,116,32,32,32,32,32,32,32,32
        db 105,102,32,105,116,101,109,91,48,93,32,61,61,32,39,114,101,103,115,39,58,0,0,0,11,8,0,0,0,0,0,0
        db 0,0,0,0,9,7,4,8,12,8,0,4,114,101,103,115,0,0,0,0,23,7,7,8,21,7,0,0,18,0,0,59
        db 30,13,0,117,32,32,32,32,32,32,32,32,32,32,32,32,111,117,116,46,97,112,112,101,110,100,40,103,101,116,95,99
        db 111,100,101,49,54,40,82,69,71,83,44,105,116,101,109,91,49,93,44,48,41,41,0,0,12,9,0,6,97,112,112,101
        db 110,100,0,0,9,8,2,9,12,11,0,10,103,101,116,95,99,111,100,101,49,54,0,0,13,10,11,0,12,14,0,4
        db 82,69,71,83,0,0,0,0,13,11,14,0,11,14,0,0,0,0,0,0,0,0,240,63,9,12,4,14,11,13,0,0
        db 0,0,0,0,0,0,0,0,31,9,11,3,19,9,10,9,31,7,9,1,19,7,8,7,30,5,0,118,32,32,32,32
        db 32,32,32,32,32,32,32,32,110,32,43,61,32,49,0,0,11,8,0,0,0,0,0,0,0,0,240,63,1,7,3,8
        db 15,3,7,0,30,6,0,119,32,32,32,32,32,32,32,32,32,32,32,32,99,111,110,116,105,110,117,101,0,0,0,0
        db 18,0,255,138,18,0,0,1,30,7,0,120,32,32,32,32,32,32,32,32,111,117,116,46,97,112,112,101,110,100,40,105
        db 116,101,109,41,0,0,0,0,12,9,0,6,97,112,112,101,110,100,0,0,9,8,2,9,15,9,4,0,31,7,9,1
        db 19,7,8,7,30,4,0,121,32,32,32,32,32,32,32,32,110,32,43,61,32,49,0,0,11,8,0,0,0,0,0,0
        db 0,0,240,63,1,7,3,8,15,3,7,0,18,0,255,111,30,8,0,122,32,32,32,32,102,111,114,32,110,32,105,110
        db 32,114,97,110,103,101,40,48,44,108,101,110,40,111,117,116,41,41,58,0,12,7,0,5,114,97,110,103,101,0,0,0
        db 13,6,7,0,11,7,0,0,0,0,0,0,0,0,0,0,12,10,0,3,108,101,110,0,13,9,10,0,15,10,2,0
        db 31,8,10,1,19,8,9,8,31,5,7,2,19,5,6,5,11,6,0,0,0,0,0,0,0,0,0,0,42,3,5,6
        db 18,0,0,182,30,6,0,123,32,32,32,32,32,32,32,32,105,116,101,109,32,61,32,111,117,116,91,110,93,0,0,0
        db 9,7,2,3,15,4,7,0,30,8,0,124,32,32,32,32,32,32,32,32,105,102,32,105,116,101,109,91,48,93,32,61
        db 61,32,39,106,117,109,112,39,58,0,0,0,11,8,0,0,0,0,0,0,0,0,0,0,9,7,4,8,12,8,0,4
        db 106,117,109,112,0,0,0,0,23,7,7,8,21,7,0,0,18,0,0,38,30,14,0,125,32,32,32,32,32,32,32,32
        db 32,32,32,32,111,117,116,91,110,93,32,61,32,103,101,116,95,99,111,100,101,49,54,40,74,85,77,80,44,48,44,116
        db 97,103,115,91,105,116,101,109,91,49,93,93,45,110,41,0,12,9,0,10,103,101,116,95,99,111,100,101,49,54,0,0
        db 13,8,9,0,12,12,0,4,74,85,77,80,0,0,0,0,13,9,12,0,11,10,0,0,0,0,0,0,0,0,0,0
        db 11,13,0,0,0,0,0,0,0,0,240,63,9,12,4,13,9,11,1,12,2,11,11,3,31,7,9,3,19,7,8,7
        db 10,2,3,7,18,0,0,116,30,9,0,126,32,32,32,32,32,32,32,32,101,108,105,102,32,105,116,101,109,91,48,93
        db 32,61,61,32,39,115,101,116,106,109,112,39,58,0,0,0,11,8,0,0,0,0,0,0,0,0,0,0,9,7,4,8
        db 12,8,0,6,115,101,116,106,109,112,0,0,23,7,7,8,21,7,0,0,18,0,0,39,30,15,0,127,32,32,32,32
        db 32,32,32,32,32,32,32,32,111,117,116,91,110,93,32,61,32,103,101,116,95,99,111,100,101,49,54,40,83,69,84,74
        db 77,80,44,48,44,116,97,103,115,91,105,116,101,109,91,49,93,93,45,110,41,0,0,0,12,9,0,10,103,101,116,95
        db 99,111,100,101,49,54,0,0,13,8,9,0,12,12,0,6,83,69,84,74,77,80,0,0,13,9,12,0,11,10,0,0
        db 0,0,0,0,0,0,0,0,11,13,0,0,0,0,0,0,0,0,240,63,9,12,4,13,9,11,1,12,2,11,11,3
        db 31,7,9,3,19,7,8,7,10,2,3,7,18,0,0,58,30,8,0,128,32,32,32,32,32,32,32,32,101,108,105,102
        db 32,105,116,101,109,91,48,93,32,61,61,32,39,102,110,99,39,58,0,0,11,8,0,0,0,0,0,0,0,0,0,0
        db 9,7,4,8,12,8,0,3,102,110,99,0,23,7,7,8,21,7,0,0,18,0,0,40,30,16,0,129,32,32,32,32
        db 32,32,32,32,32,32,32,32,111,117,116,91,110,93,32,61,32,103,101,116,95,99,111,100,101,49,54,40,68,69,70,44
        db 105,116,101,109,91,49,93,44,116,97,103,115,91,105,116,101,109,91,50,93,93,45,110,41,0,0,0,0,12,9,0,10
        db 103,101,116,95,99,111,100,101,49,54,0,0,13,8,9,0,12,12,0,3,68,69,70,0,13,9,12,0,11,12,0,0
        db 0,0,0,0,0,0,240,63,9,10,4,12,11,13,0,0,0,0,0,0,0,0,0,64,9,12,4,13,9,11,1,12
        db 2,11,11,3,31,7,9,3,19,7,8,7,10,2,3,7,18,0,0,1,18,0,255,74,30,8,0,130,32,32,32,32
        db 102,111,114,32,110,32,105,110,32,114,97,110,103,101,40,48,44,108,101,110,40,111,117,116,41,41,58,0,12,7,0,5
        db 114,97,110,103,101,0,0,0,13,6,7,0,11,7,0,0,0,0,0,0,0,0,0,0,12,10,0,3,108,101,110,0
        db 13,9,10,0,15,10,2,0,31,8,10,1,19,8,9,8,31,5,7,2,19,5,6,5,11,6,0,0,0,0,0,0
        db 0,0,0,0,42,3,5,6,18,0,0,236,30,6,0,131,32,32,32,32,32,32,32,32,105,116,101,109,32,61,32,111
        db 117,116,91,110,93,0,0,0,9,7,2,3,15,4,7,0,30,8,0,132,32,32,32,32,32,32,32,32,105,102,32,105
        db 116,101,109,91,48,93,32,61,61,32,39,100,97,116,97,39,58,0,0,0,11,8,0,0,0,0,0,0,0,0,0,0
        db 9,7,4,8,12,8,0,4,100,97,116,97,0,0,0,0,23,7,7,8,21,7,0,0,18,0,0,16,30,8,0,133
        db 32,32,32,32,32,32,32,32,32,32,32,32,111,117,116,91,110,93,32,61,32,105,116,101,109,91,49,93,0,0,0,0
        db 11,8,0,0,0,0,0,0,0,0,240,63,9,7,4,8,10,2,3,7,18,0,0,121,30,8,0,134,32,32,32,32
        db 32,32,32,32,101,108,105,102,32,105,116,101,109,91,48,93,32,61,61,32,39,99,111,100,101,39,58,0,11,8,0,0
        db 0,0,0,0,0,0,0,0,9,7,4,8,12,8,0,4,99,111,100,101,0,0,0,0,23,7,7,8,21,7,0,0
        db 18,0,0,79,30,8,0,135,32,32,32,32,32,32,32,32,32,32,32,32,105,44,97,44,98,44,99,32,61,32,105,116
        db 101,109,91,49,58,93,0,0,11,9,0,0,0,0,0,0,0,0,240,63,28,10,0,0,27,8,9,2,9,7,4,8
        db 11,10,0,0,0,0,0,0,0,0,0,0,9,9,7,10,15,8,9,0,11,11,0,0,0,0,0,0,0,0,240,63
        db 9,10,7,11,15,9,10,0,11,12,0,0,0,0,0,0,0,0,0,64,9,11,7,12,15,10,11,0,11,13,0,0
        db 0,0,0,0,0,0,8,64,9,12,7,13,15,11,12,0,30,13,0,136,32,32,32,32,32,32,32,32,32,32,32,32
        db 111,117,116,91,110,93,32,61,32,99,104,114,40,105,41,43,99,104,114,40,97,41,43,99,104,114,40,98,41,43,99,104
        db 114,40,99,41,0,0,0,0,12,13,0,3,99,104,114,0,13,12,13,0,15,13,8,0,31,7,13,1,19,7,12,7
        db 12,14,0,3,99,104,114,0,13,13,14,0,15,14,9,0,31,12,14,1,19,12,13,12,1,7,7,12,12,14,0,3
        db 99,104,114,0,13,13,14,0,15,14,10,0,31,12,14,1,19,12,13,12,1,7,7,12,12,14,0,3,99,104,114,0
        db 13,13,14,0,15,14,11,0,31,12,14,1,19,12,13,12,1,7,7,12,10,2,3,7,18,0,0,24,30,10,0,138
        db 32,32,32,32,32,32,32,32,32,32,32,32,114,97,105,115,101,32,115,116,114,40,40,39,104,117,104,63,39,44,105,116
        db 101,109,41,41,0,0,0,0,12,13,0,3,115,116,114,0,13,12,13,0,12,14,0,4,104,117,104,63,0,0,0,0
        db 15,15,4,0,27,13,14,2,31,7,13,1,19,7,12,7,37,7,0,0,18,0,0,1,30,8,0,139,32,32,32,32
        db 32,32,32,32,105,102,32,108,101,110,40,111,117,116,91,110,93,41,32,33,61,32,52,58,0,0,0,0,12,13,0,3
        db 108,101,110,0,13,12,13,0,9,13,2,3,31,7,13,1,19,7,12,7,11,12,0,0,0,0,0,0,0,0,16,64
        db 35,7,7,12,21,7,0,0,18,0,0,51,30,18,0,140,32,32,32,32,32,32,32,32,32,32,32,32,114,97,105,115
        db 101,32,40,39,99,111,100,101,32,39,43,115,116,114,40,110,41,43,39,32,105,115,32,119,114,111,110,103,32,108,101,110
        db 103,116,104,32,39,43,115,116,114,40,108,101,110,40,111,117,116,91,110,93,41,41,41,0,12,7,0,5,99,111,100,101
        db 32,0,0,0,12,14,0,3,115,116,114,0,13,13,14,0,15,14,3,0,31,12,14,1,19,12,13,12,1,7,7,12
        db 12,12,0,17,32,105,115,32,119,114,111,110,103,32,108,101,110,103,116,104,32,0,0,0,1,7,7,12,12,14,0,3
        db 115,116,114,0,13,13,14,0,12,16,0,3,108,101,110,0,13,15,16,0,9,16,2,3,31,14,16,1,19,14,15,14
        db 31,12,14,1,19,12,13,12,1,7,7,12,37,7,0,0,18,0,0,1,18,0,255,20,30,4,0,141,32,32,32,32
        db 68,46,111,117,116,32,61,32,111,117,116,0,12,6,0,1,68,0,0,0,13,5,6,0,12,6,0,3,111,117,116,0
        db 10,5,6,2,0,0,0,0,12,21,0,8,109,97,112,95,116,97,103,115,0,0,0,0,14,21,20,0,30,6,0,143
        db 100,101,102,32,103,101,116,95,116,109,112,40,114,61,78,111,110,101,41,58,0,0,0,0,16,21,0,60,44,5,0,0
        db 30,6,0,143,100,101,102,32,103,101,116,95,116,109,112,40,114,61,78,111,110,101,41,58,0,0,0,0,12,1,0,14
        db 99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,7,103,101,116,95,116,109,112,0
        db 34,1,0,0,28,1,0,0,28,2,0,0,32,1,0,2,30,7,0,144,32,32,32,32,105,102,32,114,32,33,61,32
        db 78,111,110,101,58,32,114,101,116,117,114,110,32,114,0,0,28,3,0,0,35,2,1,3,21,2,0,0,18,0,0,3
        db 20,1,0,0,18,0,0,1,30,7,0,145,32,32,32,32,114,101,116,117,114,110,32,103,101,116,95,116,109,112,115,40
        db 49,41,91,48,93,0,0,0,12,4,0,8,103,101,116,95,116,109,112,115,0,0,0,0,13,3,4,0,11,4,0,0
        db 0,0,0,0,0,0,240,63,31,2,4,1,19,2,3,2,11,3,0,0,0,0,0,0,0,0,0,0,9,2,2,3
        db 20,2,0,0,0,0,0,0,12,22,0,7,103,101,116,95,116,109,112,0,14,22,21,0,30,5,0,146,100,101,102,32
        db 103,101,116,95,116,109,112,115,40,116,41,58,0,0,0,0,16,22,0,150,44,14,0,0,30,5,0,146,100,101,102,32
        db 103,101,116,95,116,109,112,115,40,116,41,58,0,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46
        db 112,121,0,0,33,1,0,0,12,1,0,8,103,101,116,95,116,109,112,115,0,0,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,30,5,0,147,32,32,32,32,114,115,32,61,32,97,108,108,111,99,40,116,41,0,0,0,12,5,0,5
        db 97,108,108,111,99,0,0,0,13,4,5,0,15,5,1,0,31,3,5,1,19,3,4,3,15,2,3,0,30,7,0,148
        db 32,32,32,32,114,101,103,115,32,61,32,114,97,110,103,101,40,114,115,44,114,115,43,116,41,0,0,0,12,6,0,5
        db 114,97,110,103,101,0,0,0,13,5,6,0,15,6,2,0,1,7,2,1,31,4,6,2,19,4,5,4,15,3,4,0
        db 30,5,0,149,32,32,32,32,102,111,114,32,114,32,105,110,32,114,101,103,115,58,0,0,11,5,0,0,0,0,0,0
        db 0,0,0,0,42,4,3,5,18,0,0,59,30,9,0,150,32,32,32,32,32,32,32,32,115,101,116,95,114,101,103,40
        db 114,44,34,36,34,43,115,116,114,40,68,46,95,116,109,112,105,41,41,0,12,8,0,7,115,101,116,95,114,101,103,0
        db 13,7,8,0,15,8,4,0,12,9,0,1,36,0,0,0,12,12,0,3,115,116,114,0,13,11,12,0,12,13,0,1
        db 68,0,0,0,13,12,13,0,12,13,0,5,95,116,109,112,105,0,0,0,9,12,12,13,31,10,12,1,19,10,11,10
        db 1,9,9,10,31,6,8,2,19,6,7,6,30,6,0,151,32,32,32,32,32,32,32,32,68,46,95,116,109,112,105,32
        db 43,61,32,49,0,0,0,0,12,7,0,1,68,0,0,0,13,6,7,0,12,8,0,1,68,0,0,0,13,7,8,0
        db 12,8,0,5,95,116,109,112,105,0,0,0,9,7,7,8,11,8,0,0,0,0,0,0,0,0,240,63,1,7,7,8
        db 12,8,0,5,95,116,109,112,105,0,0,0,10,6,8,7,18,0,255,197,30,6,0,152,32,32,32,32,68,46,116,109
        db 112,99,32,43,61,32,116,32,35,82,69,71,0,0,0,0,12,6,0,1,68,0,0,0,13,5,6,0,12,7,0,1
        db 68,0,0,0,13,6,7,0,12,7,0,4,116,109,112,99,0,0,0,0,9,6,6,7,1,6,6,1,12,7,0,4
        db 116,109,112,99,0,0,0,0,10,5,7,6,30,4,0,153,32,32,32,32,114,101,116,117,114,110,32,114,101,103,115,0
        db 20,3,0,0,0,0,0,0,12,23,0,8,103,101,116,95,116,109,112,115,0,0,0,0,14,23,22,0,30,4,0,154
        db 100,101,102,32,97,108,108,111,99,40,116,41,58,0,0,0,16,23,0,111,44,16,0,0,30,4,0,154,100,101,102,32
        db 97,108,108,111,99,40,116,41,58,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0
        db 33,1,0,0,12,1,0,5,97,108,108,111,99,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,18,0,155
        db 32,32,32,32,115,32,61,32,39,39,46,106,111,105,110,40,91,34,48,49,34,91,114,32,105,110,32,68,46,114,50,110
        db 93,32,102,111,114,32,114,32,105,110,32,114,97,110,103,101,40,48,44,109,105,110,40,50,53,54,44,68,46,109,114,101
        db 103,43,116,41,41,93,41,0,12,4,0,0,0,0,0,0,12,5,0,4,106,111,105,110,0,0,0,0,9,4,4,5
        db 27,6,0,0,12,10,0,5,114,97,110,103,101,0,0,0,13,9,10,0,11,10,0,0,0,0,0,0,0,0,0,0
        db 12,13,0,3,109,105,110,0,13,12,13,0,11,13,0,0,0,0,0,0,0,0,112,64,12,15,0,1,68,0,0,0
        db 13,14,15,0,12,15,0,4,109,114,101,103,0,0,0,0,9,14,14,15,1,14,14,1,31,11,13,2,19,11,12,11
        db 31,8,10,2,19,8,9,8,11,9,0,0,0,0,0,0,0,0,0,0,42,7,8,9,18,0,0,14,12,10,0,2
        db 48,49,0,0,12,12,0,1,68,0,0,0,13,11,12,0,12,12,0,3,114,50,110,0,9,11,11,12,36,11,11,7
        db 9,10,10,11,28,11,0,0,10,6,11,10,18,0,255,242,15,5,6,0,31,3,5,1,19,3,4,3,15,2,3,0
        db 30,7,0,156,32,32,32,32,114,101,116,117,114,110,32,115,46,105,110,100,101,120,40,39,48,39,42,116,41,0,0,0
        db 12,5,0,5,105,110,100,101,120,0,0,0,9,4,2,5,12,5,0,1,48,0,0,0,3,5,5,1,31,3,5,1
        db 19,3,4,3,20,3,0,0,0,0,0,0,12,24,0,5,97,108,108,111,99,0,0,0,14,24,23,0,30,4,0,157
        db 100,101,102,32,105,115,95,116,109,112,40,114,41,58,0,0,16,24,0,62,44,4,0,0,30,4,0,157,100,101,102,32
        db 105,115,95,116,109,112,40,114,41,58,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0
        db 33,1,0,0,12,1,0,6,105,115,95,116,109,112,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,8,0,158
        db 32,32,32,32,105,102,32,114,32,105,115,32,78,111,110,101,58,32,114,101,116,117,114,110,32,70,97,108,115,101,0,0
        db 28,3,0,0,23,2,1,3,21,2,0,0,18,0,0,6,11,2,0,0,0,0,0,0,0,0,0,0,20,2,0,0
        db 18,0,0,1,30,8,0,159,32,32,32,32,114,101,116,117,114,110,32,40,68,46,114,50,110,91,114,93,91,48,93,32
        db 61,61,32,39,36,39,41,0,12,3,0,1,68,0,0,0,13,2,3,0,12,3,0,3,114,50,110,0,9,2,2,3
        db 9,2,2,1,11,3,0,0,0,0,0,0,0,0,0,0,9,2,2,3,12,3,0,1,36,0,0,0,23,2,2,3
        db 20,2,0,0,0,0,0,0,12,25,0,6,105,115,95,116,109,112,0,0,14,25,24,0,30,4,0,160,100,101,102,32
        db 117,110,95,116,109,112,40,114,41,58,0,0,16,25,0,64,44,7,0,0,30,4,0,160,100,101,102,32,117,110,95,116
        db 109,112,40,114,41,58,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0
        db 12,1,0,6,117,110,95,116,109,112,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,5,0,161,32,32,32,32
        db 110,32,61,32,68,46,114,50,110,91,114,93,0,0,0,0,12,4,0,1,68,0,0,0,13,3,4,0,12,4,0,3
        db 114,50,110,0,9,3,3,4,9,3,3,1,15,2,3,0,30,4,0,162,32,32,32,32,102,114,101,101,95,114,101,103
        db 40,114,41,0,12,5,0,8,102,114,101,101,95,114,101,103,0,0,0,0,13,4,5,0,15,5,1,0,31,3,5,1
        db 19,3,4,3,30,6,0,163,32,32,32,32,115,101,116,95,114,101,103,40,114,44,39,42,39,43,110,41,0,0,0,0
        db 12,5,0,7,115,101,116,95,114,101,103,0,13,4,5,0,15,5,1,0,12,6,0,1,42,0,0,0,1,6,6,2
        db 31,3,5,2,19,3,4,3,0,0,0,0,12,26,0,6,117,110,95,116,109,112,0,0,14,26,25,0,30,5,0,164
        db 100,101,102,32,102,114,101,101,95,116,109,112,40,114,41,58,0,0,0,0,16,26,0,55,44,5,0,0,30,5,0,164
        db 100,101,102,32,102,114,101,101,95,116,109,112,40,114,41,58,0,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99
        db 111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,8,102,114,101,101,95,116,109,112,0,0,0,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,30,8,0,165,32,32,32,32,105,102,32,105,115,95,116,109,112,40,114,41,58,32,102,114
        db 101,101,95,114,101,103,40,114,41,0,0,0,12,4,0,6,105,115,95,116,109,112,0,0,13,3,4,0,15,4,1,0
        db 31,2,4,1,19,2,3,2,21,2,0,0,18,0,0,10,12,4,0,8,102,114,101,101,95,114,101,103,0,0,0,0
        db 13,3,4,0,15,4,1,0,31,2,4,1,19,2,3,2,18,0,0,1,30,4,0,166,32,32,32,32,114,101,116,117
        db 114,110,32,114,0,0,0,0,20,1,0,0,0,0,0,0,12,27,0,8,102,114,101,101,95,116,109,112,0,0,0,0
        db 14,27,26,0,30,5,0,167,100,101,102,32,102,114,101,101,95,116,109,112,115,40,114,41,58,0,0,0,16,27,0,44
        db 44,7,0,0,30,5,0,167,100,101,102,32,102,114,101,101,95,116,109,112,115,40,114,41,58,0,0,0,12,1,0,14
        db 99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,9,102,114,101,101,95,116,109,112
        db 115,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,7,0,168,32,32,32,32,102,111,114,32,107,32,105,110
        db 32,114,58,32,102,114,101,101,95,116,109,112,40,107,41,0,11,3,0,0,0,0,0,0,0,0,0,0,42,2,1,3
        db 18,0,0,10,12,6,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,5,6,0,15,6,2,0,31,4,6,1
        db 19,4,5,4,18,0,255,246,0,0,0,0,12,28,0,9,102,114,101,101,95,116,109,112,115,0,0,0,14,28,27,0
        db 30,4,0,169,100,101,102,32,103,101,116,95,114,101,103,40,110,41,58,0,16,28,0,79,44,8,0,0,30,4,0,169
        db 100,101,102,32,103,101,116,95,114,101,103,40,110,41,58,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46
        db 112,121,0,0,33,1,0,0,12,1,0,7,103,101,116,95,114,101,103,0,34,1,0,0,28,2,0,0,9,1,0,2
        db 30,6,0,170,32,32,32,32,105,102,32,110,32,110,111,116,32,105,110,32,68,46,110,50,114,58,0,0,12,3,0,1
        db 68,0,0,0,13,2,3,0,12,3,0,3,110,50,114,0,9,2,2,3,36,2,2,1,11,3,0,0,0,0,0,0
        db 0,0,0,0,23,2,2,3,21,2,0,0,18,0,0,26,30,7,0,171,32,32,32,32,32,32,32,32,115,101,116,95
        db 114,101,103,40,97,108,108,111,99,40,49,41,44,110,41,0,12,4,0,7,115,101,116,95,114,101,103,0,13,3,4,0
        db 12,7,0,5,97,108,108,111,99,0,0,0,13,6,7,0,11,7,0,0,0,0,0,0,0,0,240,63,31,4,7,1
        db 19,4,6,4,15,5,1,0,31,2,4,2,19,2,3,2,18,0,0,1,30,5,0,172,32,32,32,32,114,101,116,117
        db 114,110,32,68,46,110,50,114,91,110,93,0,12,3,0,1,68,0,0,0,13,2,3,0,12,3,0,3,110,50,114,0
        db 9,2,2,3,9,2,2,1,20,2,0,0,0,0,0,0,12,29,0,7,103,101,116,95,114,101,103,0,14,29,28,0
        db 30,5,0,177,100,101,102,32,115,101,116,95,114,101,103,40,114,44,110,41,58,0,0,0,16,29,0,78,44,9,0,0
        db 30,5,0,177,100,101,102,32,115,101,116,95,114,101,103,40,114,44,110,41,58,0,0,0,12,1,0,14,99,111,114,101
        db 47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,7,115,101,116,95,114,101,103,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,30,8,0,178,32,32,32,32,68,46,110,50,114,91,110,93
        db 32,61,32,114,59,32,68,46,114,50,110,91,114,93,32,61,32,110,0,0,12,4,0,1,68,0,0,0,13,3,4,0
        db 12,4,0,3,110,50,114,0,9,3,3,4,10,3,2,1,12,4,0,1,68,0,0,0,13,3,4,0,12,4,0,3
        db 114,50,110,0,9,3,3,4,10,3,1,2,30,8,0,179,32,32,32,32,68,46,109,114,101,103,32,61,32,109,97,120
        db 40,68,46,109,114,101,103,44,114,43,49,41,0,0,0,0,12,4,0,1,68,0,0,0,13,3,4,0,12,6,0,3
        db 109,97,120,0,13,5,6,0,12,8,0,1,68,0,0,0,13,6,8,0,12,8,0,4,109,114,101,103,0,0,0,0
        db 9,6,6,8,11,8,0,0,0,0,0,0,0,0,240,63,1,7,1,8,31,4,6,2,19,4,5,4,12,5,0,4
        db 109,114,101,103,0,0,0,0,10,3,5,4,0,0,0,0,12,30,0,7,115,101,116,95,114,101,103,0,14,30,29,0
        db 30,5,0,180,100,101,102,32,102,114,101,101,95,114,101,103,40,114,41,58,0,0,0,0,16,30,0,94,44,5,0,0
        db 30,5,0,180,100,101,102,32,102,114,101,101,95,114,101,103,40,114,41,58,0,0,0,0,12,1,0,14,99,111,114,101
        db 47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,8,102,114,101,101,95,114,101,103,0,0,0,0
        db 34,1,0,0,28,2,0,0,9,1,0,2,30,8,0,181,32,32,32,32,105,102,32,105,115,95,116,109,112,40,114,41
        db 58,32,68,46,116,109,112,99,32,45,61,32,49,0,0,0,12,4,0,6,105,115,95,116,109,112,0,0,13,3,4,0
        db 15,4,1,0,31,2,4,1,19,2,3,2,21,2,0,0,18,0,0,20,12,3,0,1,68,0,0,0,13,2,3,0
        db 12,4,0,1,68,0,0,0,13,3,4,0,12,4,0,4,116,109,112,99,0,0,0,0,9,3,3,4,11,4,0,0
        db 0,0,0,0,0,0,240,63,2,3,3,4,12,4,0,4,116,109,112,99,0,0,0,0,10,2,4,3,18,0,0,1
        db 30,12,0,182,32,32,32,32,110,32,61,32,68,46,114,50,110,91,114,93,59,32,100,101,108,32,68,46,114,50,110,91
        db 114,93,59,32,100,101,108,32,68,46,110,50,114,91,110,93,0,0,0,0,12,4,0,1,68,0,0,0,13,3,4,0
        db 12,4,0,3,114,50,110,0,9,3,3,4,9,3,3,1,15,2,3,0,12,4,0,1,68,0,0,0,13,3,4,0
        db 12,4,0,3,114,50,110,0,9,3,3,4,43,3,1,0,12,4,0,1,68,0,0,0,13,3,4,0,12,4,0,3
        db 110,50,114,0,9,3,3,4,43,3,2,0,0,0,0,0,12,31,0,8,102,114,101,101,95,114,101,103,0,0,0,0
        db 14,31,30,0,30,6,0,184,100,101,102,32,105,109,97,110,97,103,101,40,111,114,105,103,44,102,110,99,41,58,0,0
        db 16,31,0,103,44,14,0,0,30,6,0,184,100,101,102,32,105,109,97,110,97,103,101,40,111,114,105,103,44,102,110,99
        db 41,58,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,7
        db 105,109,97,110,97,103,101,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,30,6,0,185
        db 32,32,32,32,105,116,101,109,115,32,61,32,111,114,105,103,46,105,116,101,109,115,0,0,12,5,0,5,105,116,101,109
        db 115,0,0,0,9,4,1,5,15,3,4,0,30,8,0,186,32,32,32,32,111,114,105,103,46,118,97,108,32,61,32,111
        db 114,105,103,46,118,97,108,91,58,45,49,93,0,0,0,0,12,5,0,3,118,97,108,0,9,4,1,5,28,6,0,0
        db 11,7,0,0,0,0,0,0,0,0,240,191,27,5,6,2,9,4,4,5,12,5,0,3,118,97,108,0,10,1,5,4
        db 30,14,0,187,32,32,32,32,116,32,61,32,84,111,107,101,110,40,111,114,105,103,46,112,111,115,44,39,115,121,109,98
        db 111,108,39,44,39,61,39,44,91,105,116,101,109,115,91,48,93,44,111,114,105,103,93,41,0,0,0,0,12,7,0,5
        db 84,111,107,101,110,0,0,0,13,6,7,0,12,11,0,3,112,111,115,0,9,7,1,11,12,8,0,6,115,121,109,98
        db 111,108,0,0,12,9,0,1,61,0,0,0,11,13,0,0,0,0,0,0,0,0,0,0,9,11,3,13,15,12,1,0
        db 27,10,11,2,31,5,7,4,19,5,6,5,15,4,5,0,30,5,0,188,32,32,32,32,114,101,116,117,114,110,32,102
        db 110,99,40,116,41,0,0,0,15,6,4,0,31,5,6,1,19,5,2,5,20,5,0,0,0,0,0,0,12,32,0,7
        db 105,109,97,110,97,103,101,0,14,32,31,0,30,6,0,190,100,101,102,32,117,110,97,114,121,40,105,44,116,98,44,114
        db 61,78,111,110,101,41,58,0,16,32,0,93,44,10,0,0,30,6,0,190,100,101,102,32,117,110,97,114,121,40,105,44
        db 116,98,44,114,61,78,111,110,101,41,58,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0
        db 33,1,0,0,12,1,0,5,117,110,97,114,121,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0
        db 9,2,0,3,28,3,0,0,28,4,0,0,32,3,0,4,30,5,0,191,32,32,32,32,114,32,61,32,103,101,116,95
        db 116,109,112,40,114,41,0,0,12,6,0,7,103,101,116,95,116,109,112,0,13,5,6,0,15,6,3,0,31,4,6,1
        db 19,4,5,4,15,3,4,0,30,4,0,192,32,32,32,32,98,32,61,32,100,111,40,116,98,41,0,0,12,7,0,2
        db 100,111,0,0,13,6,7,0,15,7,2,0,31,5,7,1,19,5,6,5,15,4,5,0,30,4,0,193,32,32,32,32
        db 99,111,100,101,40,105,44,114,44,98,41,0,12,7,0,4,99,111,100,101,0,0,0,0,13,6,7,0,15,7,1,0
        db 15,8,3,0,15,9,4,0,31,5,7,3,19,5,6,5,30,7,0,194,32,32,32,32,105,102,32,114,32,33,61,32
        db 98,58,32,102,114,101,101,95,116,109,112,40,98,41,0,0,35,5,3,4,21,5,0,0,18,0,0,10,12,7,0,8
        db 102,114,101,101,95,116,109,112,0,0,0,0,13,6,7,0,15,7,4,0,31,5,7,1,19,5,6,5,18,0,0,1
        db 30,4,0,195,32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0,20,3,0,0,0,0,0,0,12,33,0,5
        db 117,110,97,114,121,0,0,0,14,33,32,0,30,7,0,196,100,101,102,32,105,110,102,105,120,40,105,44,116,98,44,116
        db 99,44,114,61,78,111,110,101,41,58,0,0,16,33,0,124,44,13,0,0,30,7,0,196,100,101,102,32,105,110,102,105
        db 120,40,105,44,116,98,44,116,99,44,114,61,78,111,110,101,41,58,0,0,12,1,0,14,99,111,114,101,47,101,110,99
        db 111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,5,105,110,102,105,120,0,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,28,3,0,0,9,2,0,3,28,4,0,0,9,3,0,4,28,4,0,0,28,5,0,0,32,4,0,5
        db 30,5,0,197,32,32,32,32,114,32,61,32,103,101,116,95,116,109,112,40,114,41,0,0,12,7,0,7,103,101,116,95
        db 116,109,112,0,13,6,7,0,15,7,4,0,31,5,7,1,19,5,6,5,15,4,5,0,30,7,0,198,32,32,32,32
        db 98,44,99,32,61,32,100,111,40,116,98,44,114,41,44,100,111,40,116,99,41,0,0,0,12,8,0,2,100,111,0,0
        db 13,7,8,0,15,8,2,0,15,9,4,0,31,6,8,2,19,6,7,6,15,5,6,0,12,9,0,2,100,111,0,0
        db 13,8,9,0,15,9,3,0,31,7,9,1,19,7,8,7,15,6,7,0,15,7,5,0,15,5,6,0,30,5,0,199
        db 32,32,32,32,99,111,100,101,40,105,44,114,44,98,44,99,41,0,0,0,12,9,0,4,99,111,100,101,0,0,0,0
        db 13,8,9,0,15,9,1,0,15,10,4,0,15,11,7,0,15,12,5,0,31,6,9,4,19,6,8,6,30,7,0,200
        db 32,32,32,32,105,102,32,114,32,33,61,32,98,58,32,102,114,101,101,95,116,109,112,40,98,41,0,0,35,6,4,7
        db 21,6,0,0,18,0,0,10,12,9,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,8,9,0,15,9,7,0
        db 31,6,9,1,19,6,8,6,18,0,0,1,30,4,0,201,32,32,32,32,102,114,101,101,95,116,109,112,40,99,41,0
        db 12,9,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,8,9,0,15,9,5,0,31,6,9,1,19,6,8,6
        db 30,4,0,202,32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0,20,4,0,0,0,0,0,0,12,34,0,5
        db 105,110,102,105,120,0,0,0,14,34,33,0,30,10,0,203,100,101,102,32,108,111,103,105,99,95,105,110,102,105,120,40
        db 111,112,44,32,116,98,44,32,116,99,44,32,95,114,61,78,111,110,101,41,58,0,0,0,16,34,0,211,44,12,0,0
        db 30,10,0,203,100,101,102,32,108,111,103,105,99,95,105,110,102,105,120,40,111,112,44,32,116,98,44,32,116,99,44,32
        db 95,114,61,78,111,110,101,41,58,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0
        db 33,1,0,0,12,1,0,11,108,111,103,105,99,95,105,110,102,105,120,0,34,1,0,0,28,2,0,0,9,1,0,2
        db 28,3,0,0,9,2,0,3,28,4,0,0,9,3,0,4,28,4,0,0,28,5,0,0,32,4,0,5,30,5,0,204
        db 32,32,32,32,116,32,61,32,103,101,116,95,116,97,103,40,41,32,0,0,12,8,0,7,103,101,116,95,116,97,103,0
        db 13,7,8,0,31,6,0,0,19,6,7,6,15,5,6,0,30,5,0,205,32,32,32,32,114,32,61,32,100,111,40,116
        db 98,44,32,95,114,41,0,0,12,9,0,2,100,111,0,0,13,8,9,0,15,9,2,0,15,10,4,0,31,7,9,2
        db 19,7,8,7,15,6,7,0,30,9,0,206,32,32,32,32,105,102,32,95,114,32,33,61,32,114,58,32,102,114,101,101
        db 95,116,109,112,40,95,114,41,32,35,82,69,71,0,0,0,35,7,4,6,21,7,0,0,18,0,0,10,12,9,0,8
        db 102,114,101,101,95,116,109,112,0,0,0,0,13,8,9,0,15,9,4,0,31,7,9,1,19,7,8,7,18,0,0,1
        db 30,9,0,207,32,32,32,32,105,102,32,111,112,32,61,61,32,39,97,110,100,39,58,32,32,32,99,111,100,101,40,73
        db 70,44,32,114,41,0,0,0,12,8,0,3,97,110,100,0,23,7,1,8,21,7,0,0,18,0,0,12,12,9,0,4
        db 99,111,100,101,0,0,0,0,13,8,9,0,12,11,0,2,73,70,0,0,13,9,11,0,15,10,6,0,31,7,9,2
        db 19,7,8,7,18,0,0,27,30,9,0,208,32,32,32,32,101,108,105,102,32,111,112,32,61,61,32,39,111,114,39,58
        db 32,32,99,111,100,101,40,73,70,78,44,32,114,41,0,0,12,8,0,2,111,114,0,0,23,7,1,8,21,7,0,0
        db 18,0,0,12,12,9,0,4,99,111,100,101,0,0,0,0,13,8,9,0,12,11,0,3,73,70,78,0,13,9,11,0
        db 15,10,6,0,31,7,9,2,19,7,8,7,18,0,0,1,30,5,0,209,32,32,32,32,106,117,109,112,40,116,44,32
        db 39,101,110,100,39,41,0,0,12,9,0,4,106,117,109,112,0,0,0,0,13,8,9,0,15,9,5,0,12,10,0,3
        db 101,110,100,0,31,7,9,2,19,7,8,7,30,3,0,210,32,32,32,32,95,114,32,61,32,114,0,0,15,4,6,0
        db 30,5,0,211,32,32,32,32,114,32,61,32,100,111,40,116,99,44,32,95,114,41,0,0,12,9,0,2,100,111,0,0
        db 13,8,9,0,15,9,3,0,15,10,4,0,31,7,9,2,19,7,8,7,15,6,7,0,30,9,0,212,32,32,32,32
        db 105,102,32,95,114,32,33,61,32,114,58,32,102,114,101,101,95,116,109,112,40,95,114,41,32,35,82,69,71,0,0,0
        db 35,7,4,6,21,7,0,0,18,0,0,10,12,9,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,8,9,0
        db 15,9,4,0,31,7,9,1,19,7,8,7,18,0,0,1,30,5,0,213,32,32,32,32,116,97,103,40,116,44,32,39
        db 101,110,100,39,41,0,0,0,12,9,0,3,116,97,103,0,13,8,9,0,15,9,5,0,12,10,0,3,101,110,100,0
        db 31,7,9,2,19,7,8,7,30,4,0,214,32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0,20,6,0,0
        db 0,0,0,0,12,35,0,11,108,111,103,105,99,95,105,110,102,105,120,0,14,35,34,0,30,6,0,216,100,101,102,32
        db 95,100,111,95,110,111,110,101,40,114,61,78,111,110,101,41,58,0,0,0,16,35,0,61,44,7,0,0,30,6,0,216
        db 100,101,102,32,95,100,111,95,110,111,110,101,40,114,61,78,111,110,101,41,58,0,0,0,12,1,0,14,99,111,114,101
        db 47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,8,95,100,111,95,110,111,110,101,0,0,0,0
        db 34,1,0,0,28,1,0,0,28,2,0,0,32,1,0,2,30,5,0,217,32,32,32,32,114,32,61,32,103,101,116,95
        db 116,109,112,40,114,41,0,0,12,4,0,7,103,101,116,95,116,109,112,0,13,3,4,0,15,4,1,0,31,2,4,1
        db 19,2,3,2,15,1,2,0,30,5,0,218,32,32,32,32,99,111,100,101,40,78,79,78,69,44,114,41,0,0,0,0
        db 12,4,0,4,99,111,100,101,0,0,0,0,13,3,4,0,12,6,0,4,78,79,78,69,0,0,0,0,13,4,6,0
        db 15,5,1,0,31,2,4,2,19,2,3,2,30,4,0,219,32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0
        db 20,1,0,0,0,0,0,0,12,36,0,8,95,100,111,95,110,111,110,101,0,0,0,0,14,36,35,0,30,7,0,221
        db 100,101,102,32,100,111,95,115,121,109,98,111,108,40,116,44,114,61,78,111,110,101,41,58,0,0,0,0,16,36,3,192
        db 44,31,0,0,30,7,0,221,100,101,102,32,100,111,95,115,121,109,98,111,108,40,116,44,114,61,78,111,110,101,41,58
        db 0,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,9
        db 100,111,95,115,121,109,98,111,108,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,2,0,0,28,3,0,0
        db 32,2,0,3,30,5,0,222,32,32,32,32,115,101,116,115,32,61,32,91,39,61,39,93,0,0,0,0,12,5,0,1
        db 61,0,0,0,27,4,5,1,15,3,4,0,30,13,0,223,32,32,32,32,105,115,101,116,115,32,61,32,91,39,43,61
        db 39,44,39,45,61,39,44,39,42,61,39,44,39,47,61,39,44,32,39,124,61,39,44,32,39,38,61,39,44,32,39,94
        db 61,39,93,0,12,6,0,2,43,61,0,0,12,7,0,2,45,61,0,0,12,8,0,2,42,61,0,0,12,9,0,2
        db 47,61,0,0,12,10,0,2,124,61,0,0,12,11,0,2,38,61,0,0,12,12,0,2,94,61,0,0,27,5,6,7
        db 15,4,5,0,30,11,0,224,32,32,32,32,99,109,112,115,32,61,32,91,39,60,39,44,39,62,39,44,39,60,61,39
        db 44,39,62,61,39,44,39,61,61,39,44,39,33,61,39,93,0,0,0,0,12,7,0,1,60,0,0,0,12,8,0,1
        db 62,0,0,0,12,9,0,2,60,61,0,0,12,10,0,2,62,61,0,0,12,11,0,2,61,61,0,0,12,12,0,2
        db 33,61,0,0,27,6,7,6,15,5,6,0,30,4,0,225,32,32,32,32,109,101,116,97,115,32,61,32,123,0,0,0
        db 30,11,0,226,32,32,32,32,32,32,32,32,39,43,39,58,65,68,68,44,39,42,39,58,77,85,76,44,39,47,39,58
        db 68,73,86,44,39,42,42,39,58,80,79,87,44,0,0,0,12,8,0,1,43,0,0,0,12,30,0,3,65,68,68,0
        db 13,9,30,0,12,10,0,1,42,0,0,0,12,30,0,3,77,85,76,0,13,11,30,0,12,12,0,1,47,0,0,0
        db 12,30,0,3,68,73,86,0,13,13,30,0,12,14,0,2,42,42,0,0,12,30,0,3,80,79,87,0,13,15,30,0
        db 30,5,0,227,32,32,32,32,32,32,32,32,39,45,39,58,83,85,66,44,0,0,0,0,12,16,0,1,45,0,0,0
        db 12,30,0,3,83,85,66,0,13,17,30,0,30,9,0,228,32,32,32,32,32,32,32,32,39,37,39,58,77,79,68,44
        db 39,62,62,39,58,82,83,72,44,39,60,60,39,58,76,83,72,44,0,0,12,18,0,1,37,0,0,0,12,30,0,3
        db 77,79,68,0,13,19,30,0,12,20,0,2,62,62,0,0,12,30,0,3,82,83,72,0,13,21,30,0,12,22,0,2
        db 60,60,0,0,12,30,0,3,76,83,72,0,13,23,30,0,30,11,0,229,32,32,32,32,32,32,32,32,39,38,39,58
        db 66,73,84,65,78,68,44,39,124,39,58,66,73,84,79,82,44,39,94,39,58,66,73,84,88,79,82,44,0,0,0,0
        db 12,24,0,1,38,0,0,0,12,30,0,6,66,73,84,65,78,68,0,0,13,25,30,0,12,26,0,1,124,0,0,0
        db 12,30,0,5,66,73,84,79,82,0,0,0,13,27,30,0,12,28,0,1,94,0,0,0,12,30,0,6,66,73,84,88
        db 79,82,0,0,13,29,30,0,26,7,8,22,15,6,7,0,30,11,0,231,32,32,32,32,105,102,32,116,46,118,97,108
        db 32,61,61,32,39,78,111,110,101,39,58,32,114,101,116,117,114,110,32,95,100,111,95,110,111,110,101,40,114,41,0,0
        db 12,8,0,3,118,97,108,0,9,7,1,8,12,8,0,4,78,111,110,101,0,0,0,0,23,7,7,8,21,7,0,0
        db 18,0,0,11,12,9,0,8,95,100,111,95,110,111,110,101,0,0,0,0,13,8,9,0,15,9,2,0,31,7,9,1
        db 19,7,8,7,20,7,0,0,18,0,0,1,30,6,0,232,32,32,32,32,105,102,32,116,46,118,97,108,32,61,61,32
        db 39,84,114,117,101,39,58,0,12,8,0,3,118,97,108,0,9,7,1,8,12,8,0,4,84,114,117,101,0,0,0,0
        db 23,7,7,8,21,7,0,0,18,0,0,23,30,9,0,233,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,95
        db 100,111,95,110,117,109,98,101,114,40,39,49,39,44,114,41,0,0,0,0,12,9,0,10,95,100,111,95,110,117,109,98
        db 101,114,0,0,13,8,9,0,12,9,0,1,49,0,0,0,15,10,2,0,31,7,9,2,19,7,8,7,20,7,0,0
        db 18,0,0,1,30,7,0,234,32,32,32,32,105,102,32,116,46,118,97,108,32,61,61,32,39,70,97,108,115,101,39,58
        db 0,0,0,0,12,8,0,3,118,97,108,0,9,7,1,8,12,8,0,5,70,97,108,115,101,0,0,0,23,7,7,8
        db 21,7,0,0,18,0,0,23,30,9,0,235,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,95,100,111,95,110
        db 117,109,98,101,114,40,39,48,39,44,114,41,0,0,0,0,12,9,0,10,95,100,111,95,110,117,109,98,101,114,0,0
        db 13,8,9,0,12,9,0,1,48,0,0,0,15,10,2,0,31,7,9,2,19,7,8,7,20,7,0,0,18,0,0,1
        db 30,5,0,236,32,32,32,32,105,116,101,109,115,32,61,32,116,46,105,116,101,109,115,0,12,9,0,5,105,116,101,109
        db 115,0,0,0,9,8,1,9,15,7,8,0,30,8,0,238,32,32,32,32,105,102,32,116,46,118,97,108,32,105,110,32
        db 91,39,97,110,100,39,44,39,111,114,39,93,58,0,0,0,12,9,0,3,97,110,100,0,12,10,0,2,111,114,0,0
        db 27,8,9,2,12,10,0,3,118,97,108,0,9,9,1,10,36,8,8,9,21,8,0,0,18,0,0,38,30,15,0,239
        db 32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,108,111,103,105,99,95,105,110,102,105,120,40,116,46,118,97,108
        db 44,32,105,116,101,109,115,91,48,93,44,32,105,116,101,109,115,91,49,93,44,32,114,41,0,0,0,0,12,10,0,11
        db 108,111,103,105,99,95,105,110,102,105,120,0,13,9,10,0,12,14,0,3,118,97,108,0,9,10,1,14,11,14,0,0
        db 0,0,0,0,0,0,0,0,9,11,7,14,11,14,0,0,0,0,0,0,0,0,240,63,9,12,7,14,15,13,2,0
        db 31,8,10,4,19,8,9,8,20,8,0,0,18,0,0,1,30,6,0,240,32,32,32,32,105,102,32,116,46,118,97,108
        db 32,105,110,32,105,115,101,116,115,58,0,0,12,10,0,3,118,97,108,0,9,9,1,10,36,8,4,9,21,8,0,0
        db 18,0,0,25,30,9,0,241,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,105,109,97,110,97,103,101,40,116
        db 44,100,111,95,115,121,109,98,111,108,41,0,12,10,0,7,105,109,97,110,97,103,101,0,13,9,10,0,15,10,1,0
        db 12,12,0,9,100,111,95,115,121,109,98,111,108,0,0,0,13,11,12,0,31,8,10,2,19,8,9,8,20,8,0,0
        db 18,0,0,1,30,6,0,242,32,32,32,32,105,102,32,116,46,118,97,108,32,61,61,32,39,105,115,39,58,0,0,0
        db 12,9,0,3,118,97,108,0,9,8,1,9,12,9,0,2,105,115,0,0,23,8,8,9,21,8,0,0,18,0,0,34
        db 30,12,0,243,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,105,110,102,105,120,40,69,81,44,105,116,101,109
        db 115,91,48,93,44,105,116,101,109,115,91,49,93,44,114,41,0,0,0,0,12,10,0,5,105,110,102,105,120,0,0,0
        db 13,9,10,0,12,14,0,2,69,81,0,0,13,10,14,0,11,14,0,0,0,0,0,0,0,0,0,0,9,11,7,14
        db 11,14,0,0,0,0,0,0,0,0,240,63,9,12,7,14,15,13,2,0,31,8,10,4,19,8,9,8,20,8,0,0
        db 18,0,0,1,30,7,0,244,32,32,32,32,105,102,32,116,46,118,97,108,32,61,61,32,39,105,115,110,111,116,39,58
        db 0,0,0,0,12,9,0,3,118,97,108,0,9,8,1,9,12,9,0,5,105,115,110,111,116,0,0,0,23,8,8,9
        db 21,8,0,0,18,0,0,34,30,12,0,245,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,105,110,102,105,120
        db 40,67,77,80,44,105,116,101,109,115,91,48,93,44,105,116,101,109,115,91,49,93,44,114,41,0,0,0,12,10,0,5
        db 105,110,102,105,120,0,0,0,13,9,10,0,12,14,0,3,67,77,80,0,13,10,14,0,11,14,0,0,0,0,0,0
        db 0,0,0,0,9,11,7,14,11,14,0,0,0,0,0,0,0,0,240,63,9,12,7,14,15,13,2,0,31,8,10,4
        db 19,8,9,8,20,8,0,0,18,0,0,1,30,6,0,246,32,32,32,32,105,102,32,116,46,118,97,108,32,61,61,32
        db 39,110,111,116,39,58,0,0,12,9,0,3,118,97,108,0,9,8,1,9,12,9,0,3,110,111,116,0,23,8,8,9
        db 21,8,0,0,18,0,0,28,30,10,0,247,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,117,110,97,114,121
        db 40,78,79,84,44,32,105,116,101,109,115,91,48,93,44,32,114,41,0,0,12,10,0,5,117,110,97,114,121,0,0,0
        db 13,9,10,0,12,13,0,3,78,79,84,0,13,10,13,0,11,13,0,0,0,0,0,0,0,0,0,0,9,11,7,13
        db 15,12,2,0,31,8,10,3,19,8,9,8,20,8,0,0,18,0,0,1,30,6,0,248,32,32,32,32,105,102,32,116
        db 46,118,97,108,32,61,61,32,39,105,110,39,58,0,0,0,12,9,0,3,118,97,108,0,9,8,1,9,12,9,0,2
        db 105,110,0,0,23,8,8,9,21,8,0,0,18,0,0,34,30,12,0,249,32,32,32,32,32,32,32,32,114,101,116,117
        db 114,110,32,105,110,102,105,120,40,72,65,83,44,105,116,101,109,115,91,49,93,44,105,116,101,109,115,91,48,93,44,114
        db 41,0,0,0,12,10,0,5,105,110,102,105,120,0,0,0,13,9,10,0,12,14,0,3,72,65,83,0,13,10,14,0
        db 11,14,0,0,0,0,0,0,0,0,240,63,9,11,7,14,11,14,0,0,0,0,0,0,0,0,0,0,9,12,7,14
        db 15,13,2,0,31,8,10,4,19,8,9,8,20,8,0,0,18,0,0,1,30,7,0,250,32,32,32,32,105,102,32,116
        db 46,118,97,108,32,61,61,32,39,110,111,116,105,110,39,58,0,0,0,0,12,9,0,3,118,97,108,0,9,8,1,9
        db 12,9,0,5,110,111,116,105,110,0,0,0,23,8,8,9,21,8,0,0,18,0,0,88,30,11,0,251,32,32,32,32
        db 32,32,32,32,114,32,61,32,105,110,102,105,120,40,72,65,83,44,105,116,101,109,115,91,49,93,44,105,116,101,109,115
        db 91,48,93,44,114,41,0,0,12,10,0,5,105,110,102,105,120,0,0,0,13,9,10,0,12,14,0,3,72,65,83,0
        db 13,10,14,0,11,14,0,0,0,0,0,0,0,0,240,63,9,11,7,14,11,14,0,0,0,0,0,0,0,0,0,0
        db 9,12,7,14,15,13,2,0,31,8,10,4,19,8,9,8,15,2,8,0,30,8,0,252,32,32,32,32,32,32,32,32
        db 122,101,114,111,32,61,32,95,100,111,95,110,117,109,98,101,114,40,39,48,39,41,0,0,12,11,0,10,95,100,111,95
        db 110,117,109,98,101,114,0,0,13,10,11,0,12,11,0,1,48,0,0,0,31,9,11,1,19,9,10,9,15,8,9,0
        db 30,9,0,253,32,32,32,32,32,32,32,32,99,111,100,101,40,69,81,44,114,44,114,44,102,114,101,101,95,116,109,112
        db 40,122,101,114,111,41,41,0,12,11,0,4,99,111,100,101,0,0,0,0,13,10,11,0,12,15,0,2,69,81,0,0
        db 13,11,15,0,15,12,2,0,15,13,2,0,12,16,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,15,16,0
        db 15,16,8,0,31,14,16,1,19,14,15,14,31,9,11,4,19,9,10,9,30,5,0,254,32,32,32,32,32,32,32,32
        db 114,101,116,117,114,110,32,114,0,0,0,0,20,2,0,0,18,0,0,1,30,6,0,255,32,32,32,32,105,102,32,116
        db 46,118,97,108,32,105,110,32,115,101,116,115,58,0,0,0,12,11,0,3,118,97,108,0,9,10,1,11,36,9,3,10
        db 21,9,0,0,18,0,0,31,30,12,1,0,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,100,111,95,115,101
        db 116,95,99,116,120,40,105,116,101,109,115,91,48,93,44,105,116,101,109,115,91,49,93,41,59,0,0,0,12,11,0,10
        db 100,111,95,115,101,116,95,99,116,120,0,0,13,10,11,0,11,13,0,0,0,0,0,0,0,0,0,0,9,11,7,13
        db 11,13,0,0,0,0,0,0,0,0,240,63,9,12,7,13,31,9,11,2,19,9,10,9,20,9,0,0,18,0,0,215
        db 30,6,1,1,32,32,32,32,101,108,105,102,32,116,46,118,97,108,32,105,110,32,99,109,112,115,58,0,12,11,0,3
        db 118,97,108,0,9,10,1,11,36,9,5,10,21,9,0,0,18,0,0,166,30,8,1,2,32,32,32,32,32,32,32,32
        db 98,44,99,32,61,32,105,116,101,109,115,91,48,93,44,105,116,101,109,115,91,49,93,0,11,11,0,0,0,0,0,0
        db 0,0,0,0,9,10,7,11,15,9,10,0,11,12,0,0,0,0,0,0,0,0,240,63,9,11,7,12,15,10,11,0
        db 15,11,9,0,15,9,10,0,30,5,1,3,32,32,32,32,32,32,32,32,118,32,61,32,116,46,118,97,108,0,0,0
        db 12,13,0,3,118,97,108,0,9,12,1,13,15,10,12,0,30,8,1,4,32,32,32,32,32,32,32,32,105,102,32,118
        db 91,48,93,32,105,110,32,40,39,62,39,44,39,62,61,39,41,58,0,0,12,13,0,1,62,0,0,0,12,14,0,2
        db 62,61,0,0,27,12,13,2,11,14,0,0,0,0,0,0,0,0,0,0,9,13,10,14,36,12,12,13,21,12,0,0
        db 18,0,0,27,30,9,1,5,32,32,32,32,32,32,32,32,32,32,32,32,98,44,99,44,118,32,61,32,99,44,98,44
        db 39,60,39,43,118,91,49,58,93,0,0,0,15,12,9,0,15,13,11,0,12,15,0,1,60,0,0,0,11,18,0,0
        db 0,0,0,0,0,0,240,63,28,19,0,0,27,17,18,2,9,16,10,17,1,15,15,16,15,14,15,0,15,11,12,0
        db 15,9,13,0,15,10,14,0,18,0,0,1,30,4,1,6,32,32,32,32,32,32,32,32,99,100,32,61,32,69,81,0
        db 12,14,0,2,69,81,0,0,13,13,14,0,15,12,13,0,30,8,1,7,32,32,32,32,32,32,32,32,105,102,32,118
        db 32,61,61,32,39,60,39,58,32,99,100,32,61,32,76,84,0,0,0,0,12,14,0,1,60,0,0,0,23,13,10,14
        db 21,13,0,0,18,0,0,6,12,14,0,2,76,84,0,0,13,13,14,0,15,12,13,0,18,0,0,1,30,8,1,8
        db 32,32,32,32,32,32,32,32,105,102,32,118,32,61,61,32,39,60,61,39,58,32,99,100,32,61,32,76,69,0,0,0
        db 12,14,0,2,60,61,0,0,23,13,10,14,21,13,0,0,18,0,0,6,12,14,0,2,76,69,0,0,13,13,14,0
        db 15,12,13,0,18,0,0,1,30,8,1,9,32,32,32,32,32,32,32,32,105,102,32,118,32,61,61,32,39,33,61,39
        db 58,32,99,100,32,61,32,78,69,0,0,0,12,14,0,2,33,61,0,0,23,13,10,14,21,13,0,0,18,0,0,6
        db 12,14,0,2,78,69,0,0,13,13,14,0,15,12,13,0,18,0,0,1,30,8,1,10,32,32,32,32,32,32,32,32
        db 114,101,116,117,114,110,32,105,110,102,105,120,40,99,100,44,98,44,99,44,114,41,0,0,12,15,0,5,105,110,102,105
        db 120,0,0,0,13,14,15,0,15,15,12,0,15,16,11,0,15,17,9,0,15,18,2,0,31,13,15,4,19,13,14,13
        db 20,13,0,0,18,0,0,37,30,14,1,12,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,105,110,102,105,120
        db 40,109,101,116,97,115,91,116,46,118,97,108,93,44,105,116,101,109,115,91,48,93,44,105,116,101,109,115,91,49,93,44
        db 114,41,0,0,12,15,0,5,105,110,102,105,120,0,0,0,13,14,15,0,12,20,0,3,118,97,108,0,9,19,1,20
        db 9,15,6,19,11,19,0,0,0,0,0,0,0,0,0,0,9,16,7,19,11,19,0,0,0,0,0,0,0,0,240,63
        db 9,17,7,19,15,18,2,0,31,13,15,4,19,13,14,13,20,13,0,0,18,0,0,1,0,0,0,0,12,37,0,9
        db 100,111,95,115,121,109,98,111,108,0,0,0,14,37,36,0,30,6,1,14,100,101,102,32,100,111,95,115,101,116,95,99
        db 116,120,40,107,44,118,41,58,0,0,0,0,16,37,3,103,44,34,0,0,30,6,1,14,100,101,102,32,100,111,95,115
        db 101,116,95,99,116,120,40,107,44,118,41,58,0,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46
        db 112,121,0,0,33,1,0,0,12,1,0,10,100,111,95,115,101,116,95,99,116,120,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,28,3,0,0,9,2,0,3,30,7,1,15,32,32,32,32,105,102,32,107,46,116,121,112,101,32,61,61
        db 32,39,110,97,109,101,39,58,0,0,0,0,12,4,0,4,116,121,112,101,0,0,0,0,9,3,1,4,12,4,0,4
        db 110,97,109,101,0,0,0,0,23,3,3,4,21,3,0,0,18,0,0,222,30,19,1,16,32,32,32,32,32,32,32,32
        db 105,102,32,40,68,46,95,103,108,111,98,97,108,115,32,97,110,100,32,107,46,118,97,108,32,110,111,116,32,105,110,32
        db 68,46,118,97,114,115,41,32,111,114,32,40,107,46,118,97,108,32,105,110,32,68,46,103,108,111,98,97,108,115,41,58
        db 0,0,0,0,12,4,0,1,68,0,0,0,13,3,4,0,12,4,0,8,95,103,108,111,98,97,108,115,0,0,0,0
        db 9,3,3,4,21,3,0,0,18,0,0,16,12,4,0,1,68,0,0,0,13,3,4,0,12,4,0,4,118,97,114,115
        db 0,0,0,0,9,3,3,4,12,5,0,3,118,97,108,0,9,4,1,5,36,3,3,4,11,4,0,0,0,0,0,0
        db 0,0,0,0,23,3,3,4,46,3,0,0,18,0,0,12,12,4,0,1,68,0,0,0,13,3,4,0,12,4,0,7
        db 103,108,111,98,97,108,115,0,9,3,3,4,12,5,0,3,118,97,108,0,9,4,1,5,36,3,3,4,21,3,0,0
        db 18,0,0,92,30,8,1,17,32,32,32,32,32,32,32,32,32,32,32,32,99,32,61,32,100,111,95,115,116,114,105,110
        db 103,40,107,41,0,0,0,0,12,6,0,9,100,111,95,115,116,114,105,110,103,0,0,0,13,5,6,0,15,6,1,0
        db 31,4,6,1,19,4,5,4,15,3,4,0,30,6,1,18,32,32,32,32,32,32,32,32,32,32,32,32,98,32,61,32
        db 100,111,40,118,41,0,0,0,12,7,0,2,100,111,0,0,13,6,7,0,15,7,2,0,31,5,7,1,19,5,6,5
        db 15,4,5,0,30,7,1,19,32,32,32,32,32,32,32,32,32,32,32,32,99,111,100,101,40,71,83,69,84,44,99,44
        db 98,41,0,0,12,7,0,4,99,111,100,101,0,0,0,0,13,6,7,0,12,10,0,4,71,83,69,84,0,0,0,0
        db 13,7,10,0,15,8,3,0,15,9,4,0,31,5,7,3,19,5,6,5,30,6,1,20,32,32,32,32,32,32,32,32
        db 32,32,32,32,102,114,101,101,95,116,109,112,40,99,41,0,12,7,0,8,102,114,101,101,95,116,109,112,0,0,0,0
        db 13,6,7,0,15,7,3,0,31,5,7,1,19,5,6,5,30,6,1,21,32,32,32,32,32,32,32,32,32,32,32,32
        db 102,114,101,101,95,116,109,112,40,98,41,0,12,7,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,6,7,0
        db 15,7,4,0,31,5,7,1,19,5,6,5,30,5,1,22,32,32,32,32,32,32,32,32,32,32,32,32,114,101,116,117
        db 114,110,0,0,28,5,0,0,20,5,0,0,18,0,0,1,30,6,1,23,32,32,32,32,32,32,32,32,97,32,61,32
        db 100,111,95,108,111,99,97,108,40,107,41,0,12,8,0,8,100,111,95,108,111,99,97,108,0,0,0,0,13,7,8,0
        db 15,8,1,0,31,6,8,1,19,6,7,6,15,5,6,0,30,5,1,24,32,32,32,32,32,32,32,32,98,32,61,32
        db 100,111,40,118,41,0,0,0,12,8,0,2,100,111,0,0,13,7,8,0,15,8,2,0,31,6,8,1,19,6,7,6
        db 15,4,6,0,30,6,1,25,32,32,32,32,32,32,32,32,99,111,100,101,40,77,79,86,69,44,97,44,98,41,0,0
        db 12,8,0,4,99,111,100,101,0,0,0,0,13,7,8,0,12,11,0,4,77,79,86,69,0,0,0,0,13,8,11,0
        db 15,9,5,0,15,10,4,0,31,6,8,3,19,6,7,6,30,5,1,26,32,32,32,32,32,32,32,32,102,114,101,101
        db 95,116,109,112,40,98,41,0,12,8,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,7,8,0,15,8,4,0
        db 31,6,8,1,19,6,7,6,30,5,1,27,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,97,0,0,0,0
        db 20,5,0,0,18,0,1,242,30,10,1,28,32,32,32,32,101,108,105,102,32,107,46,116,121,112,101,32,105,110,32,40
        db 39,116,117,112,108,101,39,44,39,108,105,115,116,39,41,58,0,0,0,0,12,7,0,5,116,117,112,108,101,0,0,0
        db 12,8,0,4,108,105,115,116,0,0,0,0,27,6,7,2,12,8,0,4,116,121,112,101,0,0,0,0,9,7,1,8
        db 36,6,6,7,21,6,0,0,18,0,1,217,30,10,1,29,32,32,32,32,32,32,32,32,105,102,32,118,46,116,121,112
        db 101,32,105,110,32,40,39,116,117,112,108,101,39,44,39,108,105,115,116,39,41,58,0,0,12,7,0,5,116,117,112,108
        db 101,0,0,0,12,8,0,4,108,105,115,116,0,0,0,0,27,6,7,2,12,8,0,4,116,121,112,101,0,0,0,0
        db 9,7,2,8,36,6,6,7,21,6,0,0,18,0,1,12,30,7,1,30,32,32,32,32,32,32,32,32,32,32,32,32
        db 110,44,116,109,112,115,32,61,32,48,44,91,93,0,0,0,11,7,0,0,0,0,0,0,0,0,0,0,15,6,7,0
        db 27,8,0,0,15,7,8,0,15,8,6,0,15,6,7,0,30,8,1,31,32,32,32,32,32,32,32,32,32,32,32,32
        db 102,111,114,32,107,107,32,105,110,32,107,46,105,116,101,109,115,58,0,0,12,10,0,5,105,116,101,109,115,0,0,0
        db 9,9,1,10,11,10,0,0,0,0,0,0,0,0,0,0,42,7,9,10,18,0,0,112,30,8,1,32,32,32,32,32
        db 32,32,32,32,32,32,32,32,32,32,32,32,118,118,32,61,32,118,46,105,116,101,109,115,91,110,93,0,12,13,0,5
        db 105,116,101,109,115,0,0,0,9,12,2,13,9,12,12,8,15,11,12,0,30,13,1,33,32,32,32,32,32,32,32,32
        db 32,32,32,32,32,32,32,32,116,109,112,32,61,32,103,101,116,95,116,109,112,40,41,59,32,116,109,112,115,46,97,112
        db 112,101,110,100,40,116,109,112,41,0,0,0,12,15,0,7,103,101,116,95,116,109,112,0,13,14,15,0,31,13,0,0
        db 19,13,14,13,15,12,13,0,12,15,0,6,97,112,112,101,110,100,0,0,9,14,6,15,15,15,12,0,31,13,15,1
        db 19,13,14,13,30,7,1,34,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,114,32,61,32,100,111,40,118
        db 118,41,0,0,12,16,0,2,100,111,0,0,13,15,16,0,15,16,11,0,31,14,16,1,19,14,15,14,15,13,14,0
        db 30,9,1,35,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,111,100,101,40,77,79,86,69,44,116,109
        db 112,44,114,41,0,0,0,0,12,16,0,4,99,111,100,101,0,0,0,0,13,15,16,0,12,19,0,4,77,79,86,69
        db 0,0,0,0,13,16,19,0,15,17,12,0,15,18,13,0,31,14,16,3,19,14,15,14,30,9,1,36,32,32,32,32
        db 32,32,32,32,32,32,32,32,32,32,32,32,102,114,101,101,95,116,109,112,40,114,41,32,35,82,69,71,0,0,0,0
        db 12,16,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,15,16,0,15,16,13,0,31,14,16,1,19,14,15,14
        db 30,6,1,37,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,110,43,61,49,0,0,0,0,11,15,0,0
        db 0,0,0,0,0,0,240,63,1,14,8,15,15,8,14,0,18,0,255,144,30,5,1,38,32,32,32,32,32,32,32,32
        db 32,32,32,32,110,32,61,32,48,0,0,0,11,9,0,0,0,0,0,0,0,0,0,0,15,8,9,0,30,8,1,39
        db 32,32,32,32,32,32,32,32,32,32,32,32,102,111,114,32,107,107,32,105,110,32,107,46,105,116,101,109,115,58,0,0
        db 12,10,0,5,105,116,101,109,115,0,0,0,9,9,1,10,11,10,0,0,0,0,0,0,0,0,0,0,42,7,9,10
        db 18,0,0,86,30,8,1,40,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,118,118,32,61,32,118,46,105
        db 116,101,109,115,91,110,93,0,12,15,0,5,105,116,101,109,115,0,0,0,9,14,2,15,9,14,14,8,15,11,14,0
        db 30,8,1,41,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,116,109,112,32,61,32,116,109,112,115,91,110
        db 93,0,0,0,9,14,6,8,15,12,14,0,30,18,1,42,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32
        db 102,114,101,101,95,116,109,112,40,100,111,95,115,101,116,95,99,116,120,40,107,107,44,84,111,107,101,110,40,118,118,46
        db 112,111,115,44,39,114,101,103,39,44,116,109,112,41,41,41,32,35,82,69,71,0,0,0,12,16,0,8,102,114,101,101
        db 95,116,109,112,0,0,0,0,13,15,16,0,12,18,0,10,100,111,95,115,101,116,95,99,116,120,0,0,13,17,18,0
        db 15,18,7,0,12,21,0,5,84,111,107,101,110,0,0,0,13,20,21,0,12,24,0,3,112,111,115,0,9,21,11,24
        db 12,22,0,3,114,101,103,0,15,23,12,0,31,19,21,3,19,19,20,19,31,16,18,2,19,16,17,16,31,14,16,1
        db 19,14,15,14,30,6,1,43,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,110,32,43,61,32,49,0,0
        db 11,15,0,0,0,0,0,0,0,0,240,63,1,14,8,15,15,8,14,0,18,0,255,170,30,5,1,44,32,32,32,32
        db 32,32,32,32,32,32,32,32,114,101,116,117,114,110,0,0,28,9,0,0,20,9,0,0,18,0,0,1,30,8,1,46
        db 32,32,32,32,32,32,32,32,114,32,61,32,100,111,40,118,41,59,32,117,110,95,116,109,112,40,114,41,0,0,0,0
        db 12,14,0,2,100,111,0,0,13,10,14,0,15,14,2,0,31,9,14,1,19,9,10,9,15,13,9,0,12,14,0,6
        db 117,110,95,116,109,112,0,0,13,10,14,0,15,14,13,0,31,9,14,1,19,9,10,9,30,11,1,47,32,32,32,32
        db 32,32,32,32,110,44,32,116,109,112,32,61,32,48,44,32,84,111,107,101,110,40,118,46,112,111,115,44,39,114,101,103
        db 39,44,114,41,0,0,0,0,11,10,0,0,0,0,0,0,0,0,0,0,15,9,10,0,12,16,0,5,84,111,107,101
        db 110,0,0,0,13,15,16,0,12,19,0,3,112,111,115,0,9,16,2,19,12,17,0,3,114,101,103,0,15,18,13,0
        db 31,14,16,3,19,14,15,14,15,10,14,0,15,8,9,0,15,12,10,0,30,7,1,48,32,32,32,32,32,32,32,32
        db 102,111,114,32,116,116,32,105,110,32,107,46,105,116,101,109,115,58,0,0,12,14,0,5,105,116,101,109,115,0,0,0
        db 9,10,1,14,11,14,0,0,0,0,0,0,0,0,0,0,42,9,10,14,18,0,0,88,30,27,1,49,32,32,32,32
        db 32,32,32,32,32,32,32,32,102,114,101,101,95,116,109,112,40,100,111,95,115,101,116,95,99,116,120,40,116,116,44,84
        db 111,107,101,110,40,116,109,112,46,112,111,115,44,39,103,101,116,39,44,78,111,110,101,44,91,116,109,112,44,84,111,107
        db 101,110,40,116,109,112,46,112,111,115,44,39,110,117,109,98,101,114,39,44,115,116,114,40,110,41,41,93,41,41,41,32
        db 35,82,69,71,0,0,0,0,12,17,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,16,17,0,12,19,0,10
        db 100,111,95,115,101,116,95,99,116,120,0,0,13,18,19,0,15,19,9,0,12,22,0,5,84,111,107,101,110,0,0,0
        db 13,21,22,0,12,26,0,3,112,111,115,0,9,22,12,26,12,23,0,3,103,101,116,0,28,24,0,0,15,26,12,0
        db 12,29,0,5,84,111,107,101,110,0,0,0,13,28,29,0,12,32,0,3,112,111,115,0,9,29,12,32,12,30,0,6
        db 110,117,109,98,101,114,0,0,12,33,0,3,115,116,114,0,13,32,33,0,15,33,8,0,31,31,33,1,19,31,32,31
        db 31,27,29,3,19,27,28,27,27,25,26,2,31,20,22,4,19,20,21,20,31,17,19,2,19,17,18,17,31,15,17,1
        db 19,15,16,15,30,5,1,50,32,32,32,32,32,32,32,32,32,32,32,32,110,32,43,61,32,49,0,0,11,16,0,0
        db 0,0,0,0,0,0,240,63,1,15,8,16,15,8,15,0,18,0,255,168,30,5,1,51,32,32,32,32,32,32,32,32
        db 102,114,101,101,95,114,101,103,40,114,41,0,12,15,0,8,102,114,101,101,95,114,101,103,0,0,0,0,13,14,15,0
        db 15,15,13,0,31,10,15,1,19,10,14,10,30,4,1,52,32,32,32,32,32,32,32,32,114,101,116,117,114,110,0,0
        db 28,10,0,0,20,10,0,0,18,0,0,1,30,6,1,53,32,32,32,32,114,32,61,32,100,111,40,107,46,105,116,101
        db 109,115,91,48,93,41,0,0,12,15,0,2,100,111,0,0,13,14,15,0,12,16,0,5,105,116,101,109,115,0,0,0
        db 9,15,1,16,11,16,0,0,0,0,0,0,0,0,0,0,9,15,15,16,31,10,15,1,19,10,14,10,15,13,10,0
        db 30,4,1,54,32,32,32,32,114,114,32,61,32,100,111,40,118,41,0,0,12,16,0,2,100,111,0,0,13,15,16,0
        db 15,16,2,0,31,14,16,1,19,14,15,14,15,10,14,0,30,7,1,55,32,32,32,32,116,109,112,32,61,32,100,111
        db 40,107,46,105,116,101,109,115,91,49,93,41,0,0,0,0,12,16,0,2,100,111,0,0,13,15,16,0,12,17,0,5
        db 105,116,101,109,115,0,0,0,9,16,1,17,11,17,0,0,0,0,0,0,0,0,240,63,9,16,16,17,31,14,16,1
        db 19,14,15,14,15,12,14,0,30,6,1,56,32,32,32,32,99,111,100,101,40,83,69,84,44,114,44,116,109,112,44,114
        db 114,41,0,0,12,16,0,4,99,111,100,101,0,0,0,0,13,15,16,0,12,20,0,3,83,69,84,0,13,16,20,0
        db 15,17,13,0,15,18,12,0,15,19,10,0,31,14,16,4,19,14,15,14,30,6,1,57,32,32,32,32,102,114,101,101
        db 95,116,109,112,40,114,41,32,35,82,69,71,0,0,0,0,12,16,0,8,102,114,101,101,95,116,109,112,0,0,0,0
        db 13,15,16,0,15,16,13,0,31,14,16,1,19,14,15,14,30,6,1,58,32,32,32,32,102,114,101,101,95,116,109,112
        db 40,116,109,112,41,32,35,82,69,71,0,0,12,16,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,15,16,0
        db 15,16,12,0,31,14,16,1,19,14,15,14,30,4,1,59,32,32,32,32,114,101,116,117,114,110,32,114,114,0,0,0
        db 20,10,0,0,0,0,0,0,12,38,0,10,100,111,95,115,101,116,95,99,116,120,0,0,14,38,37,0,30,9,1,61
        db 100,101,102,32,109,97,110,97,103,101,95,115,101,113,40,105,44,97,44,105,116,101,109,115,44,115,97,118,61,48,41,58
        db 0,0,0,0,16,38,1,20,44,19,0,0,30,9,1,61,100,101,102,32,109,97,110,97,103,101,95,115,101,113,40,105
        db 44,97,44,105,116,101,109,115,44,115,97,118,61,48,41,58,0,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99
        db 111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,10,109,97,110,97,103,101,95,115,101,113,0,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,28,4,0,0,9,3,0,4,11,4,0,0,0,0,0,0
        db 0,0,0,0,28,5,0,0,32,4,0,5,30,7,1,62,32,32,32,32,108,32,61,32,109,97,120,40,115,97,118,44
        db 108,101,110,40,105,116,101,109,115,41,41,0,12,8,0,3,109,97,120,0,13,7,8,0,15,8,4,0,12,11,0,3
        db 108,101,110,0,13,10,11,0,15,11,3,0,31,9,11,1,19,9,10,9,31,6,8,2,19,6,7,6,15,5,6,0
        db 30,7,1,63,32,32,32,32,110,44,116,109,112,115,32,61,32,48,44,103,101,116,95,116,109,112,115,40,108,41,0,0
        db 11,7,0,0,0,0,0,0,0,0,0,0,15,6,7,0,12,10,0,8,103,101,116,95,116,109,112,115,0,0,0,0
        db 13,9,10,0,15,10,5,0,31,8,10,1,19,8,9,8,15,7,8,0,15,8,6,0,15,6,7,0,30,6,1,64
        db 32,32,32,32,102,111,114,32,116,116,32,105,110,32,105,116,101,109,115,58,0,0,0,0,11,9,0,0,0,0,0,0
        db 0,0,0,0,42,7,3,9,18,0,0,80,30,5,1,65,32,32,32,32,32,32,32,32,114,32,61,32,116,109,112,115
        db 91,110,93,0,9,11,6,8,15,10,11,0,30,6,1,66,32,32,32,32,32,32,32,32,98,32,61,32,100,111,40,116
        db 116,44,114,41,0,0,0,0,12,14,0,2,100,111,0,0,13,13,14,0,15,14,7,0,15,15,10,0,31,12,14,2
        db 19,12,13,12,15,11,12,0,30,5,1,67,32,32,32,32,32,32,32,32,105,102,32,114,32,33,61,32,98,58,0,0
        db 35,12,10,11,21,12,0,0,18,0,0,37,30,7,1,68,32,32,32,32,32,32,32,32,32,32,32,32,99,111,100,101
        db 40,77,79,86,69,44,114,44,98,41,0,0,12,14,0,4,99,111,100,101,0,0,0,0,13,13,14,0,12,17,0,4
        db 77,79,86,69,0,0,0,0,13,14,17,0,15,15,10,0,15,16,11,0,31,12,14,3,19,12,13,12,30,6,1,69
        db 32,32,32,32,32,32,32,32,32,32,32,32,102,114,101,101,95,116,109,112,40,98,41,0,12,14,0,8,102,114,101,101
        db 95,116,109,112,0,0,0,0,13,13,14,0,15,14,11,0,31,12,14,1,19,12,13,12,18,0,0,1,30,4,1,70
        db 32,32,32,32,32,32,32,32,110,32,43,61,49,0,0,0,11,13,0,0,0,0,0,0,0,0,240,63,1,12,8,13
        db 15,8,12,0,18,0,255,176,30,6,1,71,32,32,32,32,105,102,32,110,111,116,32,108,101,110,40,116,109,112,115,41
        db 58,0,0,0,12,14,0,3,108,101,110,0,13,13,14,0,15,14,6,0,31,12,14,1,19,12,13,12,47,9,12,0
        db 21,9,0,0,18,0,0,33,30,6,1,72,32,32,32,32,32,32,32,32,99,111,100,101,40,105,44,97,44,48,44,48
        db 41,0,0,0,12,13,0,4,99,111,100,101,0,0,0,0,13,12,13,0,15,13,1,0,15,14,2,0,11,15,0,0
        db 0,0,0,0,0,0,0,0,11,16,0,0,0,0,0,0,0,0,0,0,31,9,13,4,19,9,12,9,30,5,1,73
        db 32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,48,0,0,0,0,11,9,0,0,0,0,0,0,0,0,0,0
        db 20,9,0,0,18,0,0,1,30,9,1,74,32,32,32,32,99,111,100,101,40,105,44,97,44,116,109,112,115,91,48,93
        db 44,108,101,110,40,105,116,101,109,115,41,41,0,0,0,0,12,13,0,4,99,111,100,101,0,0,0,0,13,12,13,0
        db 15,13,1,0,15,14,2,0,11,17,0,0,0,0,0,0,0,0,0,0,9,15,6,17,12,18,0,3,108,101,110,0
        db 13,17,18,0,15,18,3,0,31,16,18,1,19,16,17,16,31,9,13,4,19,9,12,9,30,7,1,75,32,32,32,32
        db 102,114,101,101,95,116,109,112,115,40,116,109,112,115,91,115,97,118,58,93,41,0,0,0,12,13,0,9,102,114,101,101
        db 95,116,109,112,115,0,0,0,13,12,13,0,15,15,4,0,28,16,0,0,27,14,15,2,9,13,6,14,31,9,13,1
        db 19,9,12,9,30,5,1,76,32,32,32,32,114,101,116,117,114,110,32,116,109,112,115,91,48,93,0,0,11,12,0,0
        db 0,0,0,0,0,0,0,0,9,9,6,12,20,9,0,0,0,0,0,0,12,39,0,10,109,97,110,97,103,101,95,115
        db 101,113,0,0,14,39,38,0,30,6,1,78,100,101,102,32,112,95,102,105,108,116,101,114,40,105,116,101,109,115,41,58
        db 0,0,0,0,16,39,0,172,44,12,0,0,30,6,1,78,100,101,102,32,112,95,102,105,108,116,101,114,40,105,116,101
        db 109,115,41,58,0,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0
        db 12,1,0,8,112,95,102,105,108,116,101,114,0,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,8,1,79
        db 32,32,32,32,97,44,98,44,99,44,100,32,61,32,91,93,44,91,93,44,78,111,110,101,44,78,111,110,101,0,0,0
        db 27,3,0,0,15,2,3,0,27,4,0,0,15,3,4,0,28,5,0,0,15,4,5,0,28,6,0,0,15,5,6,0
        db 15,6,2,0,15,2,3,0,15,3,4,0,15,4,5,0,30,5,1,80,32,32,32,32,102,111,114,32,116,32,105,110
        db 32,105,116,101,109,115,58,0,11,7,0,0,0,0,0,0,0,0,0,0,42,5,1,7,18,0,0,106,30,15,1,81
        db 32,32,32,32,32,32,32,32,105,102,32,116,46,116,121,112,101,32,61,61,32,39,115,121,109,98,111,108,39,32,97,110
        db 100,32,116,46,118,97,108,32,61,61,32,39,61,39,58,32,98,46,97,112,112,101,110,100,40,116,41,0,12,9,0,4
        db 116,121,112,101,0,0,0,0,9,8,5,9,12,9,0,6,115,121,109,98,111,108,0,0,23,8,8,9,21,8,0,0
        db 18,0,0,7,12,9,0,3,118,97,108,0,9,8,5,9,12,9,0,1,61,0,0,0,23,8,8,9,21,8,0,0
        db 18,0,0,9,12,10,0,6,97,112,112,101,110,100,0,0,9,9,2,10,15,10,5,0,31,8,10,1,19,8,9,8
        db 18,0,0,63,30,10,1,82,32,32,32,32,32,32,32,32,101,108,105,102,32,116,46,116,121,112,101,32,61,61,32,39
        db 97,114,103,115,39,58,32,99,32,61,32,116,0,0,0,0,12,9,0,4,116,121,112,101,0,0,0,0,9,8,5,9
        db 12,9,0,4,97,114,103,115,0,0,0,0,23,8,8,9,21,8,0,0,18,0,0,3,15,3,5,0,18,0,0,40
        db 30,10,1,83,32,32,32,32,32,32,32,32,101,108,105,102,32,116,46,116,121,112,101,32,61,61,32,39,110,97,114,103
        db 115,39,58,32,100,32,61,32,116,0,0,0,12,9,0,4,116,121,112,101,0,0,0,0,9,8,5,9,12,9,0,5
        db 110,97,114,103,115,0,0,0,23,8,8,9,21,8,0,0,18,0,0,3,15,4,5,0,18,0,0,17,30,7,1,84
        db 32,32,32,32,32,32,32,32,101,108,115,101,58,32,97,46,97,112,112,101,110,100,40,116,41,0,0,0,12,10,0,6
        db 97,112,112,101,110,100,0,0,9,9,6,10,15,10,5,0,31,8,10,1,19,8,9,8,18,0,0,1,18,0,255,150
        db 30,5,1,85,32,32,32,32,114,101,116,117,114,110,32,97,44,98,44,99,44,100,0,0,15,8,6,0,15,9,2,0
        db 15,10,3,0,15,11,4,0,27,7,8,4,20,7,0,0,0,0,0,0,12,40,0,8,112,95,102,105,108,116,101,114
        db 0,0,0,0,14,40,39,0,30,5,1,87,100,101,102,32,100,111,95,105,109,112,111,114,116,40,116,41,58,0,0,0
        db 16,40,0,170,44,21,0,0,30,5,1,87,100,101,102,32,100,111,95,105,109,112,111,114,116,40,116,41,58,0,0,0
        db 12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,9,100,111,95,105
        db 109,112,111,114,116,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,6,1,88,32,32,32,32,102,111,114,32
        db 109,111,100,32,105,110,32,116,46,105,116,101,109,115,58,0,12,4,0,5,105,116,101,109,115,0,0,0,9,3,1,4
        db 11,4,0,0,0,0,0,0,0,0,0,0,42,2,3,4,18,0,0,133,30,7,1,89,32,32,32,32,32,32,32,32
        db 109,111,100,46,116,121,112,101,32,61,32,39,115,116,114,105,110,103,39,0,12,5,0,6,115,116,114,105,110,103,0,0
        db 12,6,0,4,116,121,112,101,0,0,0,0,10,2,6,5,30,12,1,90,32,32,32,32,32,32,32,32,118,32,61,32
        db 100,111,95,99,97,108,108,40,84,111,107,101,110,40,116,46,112,111,115,44,39,99,97,108,108,39,44,78,111,110,101,44
        db 91,0,0,0,12,8,0,7,100,111,95,99,97,108,108,0,13,7,8,0,12,10,0,5,84,111,107,101,110,0,0,0
        db 13,9,10,0,12,14,0,3,112,111,115,0,9,10,1,14,12,11,0,4,99,97,108,108,0,0,0,0,28,12,0,0
        db 30,11,1,91,32,32,32,32,32,32,32,32,32,32,32,32,84,111,107,101,110,40,116,46,112,111,115,44,39,110,97,109
        db 101,39,44,39,105,109,112,111,114,116,39,41,44,0,0,0,12,17,0,5,84,111,107,101,110,0,0,0,13,16,17,0
        db 12,20,0,3,112,111,115,0,9,17,1,20,12,18,0,4,110,97,109,101,0,0,0,0,12,19,0,6,105,109,112,111
        db 114,116,0,0,31,14,17,3,19,14,16,14,30,5,1,92,32,32,32,32,32,32,32,32,32,32,32,32,109,111,100,93
        db 41,41,0,0,15,15,2,0,27,13,14,2,31,8,10,4,19,8,9,8,31,6,8,1,19,6,7,6,15,5,6,0
        db 30,7,1,93,32,32,32,32,32,32,32,32,109,111,100,46,116,121,112,101,32,61,32,39,110,97,109,101,39,0,0,0
        db 12,6,0,4,110,97,109,101,0,0,0,0,12,7,0,4,116,121,112,101,0,0,0,0,10,2,7,6,30,12,1,94
        db 32,32,32,32,32,32,32,32,100,111,95,115,101,116,95,99,116,120,40,109,111,100,44,84,111,107,101,110,40,116,46,112
        db 111,115,44,39,114,101,103,39,44,118,41,41,0,0,0,0,12,8,0,10,100,111,95,115,101,116,95,99,116,120,0,0
        db 13,7,8,0,15,8,2,0,12,11,0,5,84,111,107,101,110,0,0,0,13,10,11,0,12,14,0,3,112,111,115,0
        db 9,11,1,14,12,12,0,3,114,101,103,0,15,13,5,0,31,9,11,3,19,9,10,9,31,6,8,2,19,6,7,6
        db 18,0,255,123,0,0,0,0,12,41,0,9,100,111,95,105,109,112,111,114,116,0,0,0,14,41,40,0,30,4,1,95
        db 100,101,102,32,100,111,95,102,114,111,109,40,116,41,58,0,16,41,1,145,44,23,0,0,30,4,1,95,100,101,102,32
        db 100,111,95,102,114,111,109,40,116,41,58,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0
        db 33,1,0,0,12,1,0,7,100,111,95,102,114,111,109,0,34,1,0,0,28,2,0,0,9,1,0,2,30,6,1,96
        db 32,32,32,32,109,111,100,32,61,32,116,46,105,116,101,109,115,91,48,93,0,0,0,0,12,4,0,5,105,116,101,109
        db 115,0,0,0,9,3,1,4,11,4,0,0,0,0,0,0,0,0,0,0,9,3,3,4,15,2,3,0,30,6,1,97
        db 32,32,32,32,109,111,100,46,116,121,112,101,32,61,32,39,115,116,114,105,110,103,39,0,12,3,0,6,115,116,114,105
        db 110,103,0,0,12,4,0,4,116,121,112,101,0,0,0,0,10,2,4,3,30,10,1,98,32,32,32,32,118,32,61,32
        db 100,111,40,84,111,107,101,110,40,116,46,112,111,115,44,39,99,97,108,108,39,44,78,111,110,101,44,91,0,0,0,0
        db 12,6,0,2,100,111,0,0,13,5,6,0,12,8,0,5,84,111,107,101,110,0,0,0,13,7,8,0,12,12,0,3
        db 112,111,115,0,9,8,1,12,12,9,0,4,99,97,108,108,0,0,0,0,28,10,0,0,30,10,1,99,32,32,32,32
        db 32,32,32,32,84,111,107,101,110,40,116,46,112,111,115,44,39,110,97,109,101,39,44,39,105,109,112,111,114,116,39,41
        db 44,0,0,0,12,15,0,5,84,111,107,101,110,0,0,0,13,14,15,0,12,18,0,3,112,111,115,0,9,15,1,18
        db 12,16,0,4,110,97,109,101,0,0,0,0,12,17,0,6,105,109,112,111,114,116,0,0,31,12,15,3,19,12,14,12
        db 30,4,1,100,32,32,32,32,32,32,32,32,109,111,100,93,41,41,0,0,15,13,2,0,27,11,12,2,31,6,8,4
        db 19,6,7,6,31,4,6,1,19,4,5,4,15,3,4,0,30,6,1,101,32,32,32,32,105,116,101,109,32,61,32,116
        db 46,105,116,101,109,115,91,49,93,0,0,0,12,6,0,5,105,116,101,109,115,0,0,0,9,5,1,6,11,6,0,0
        db 0,0,0,0,0,0,240,63,9,5,5,6,15,4,5,0,30,6,1,102,32,32,32,32,105,102,32,105,116,101,109,46
        db 118,97,108,32,61,61,32,39,42,39,58,0,12,6,0,3,118,97,108,0,9,5,4,6,12,6,0,1,42,0,0,0
        db 23,5,5,6,21,5,0,0,18,0,0,120,30,12,1,103,32,32,32,32,32,32,32,32,102,114,101,101,95,116,109,112
        db 40,100,111,40,84,111,107,101,110,40,116,46,112,111,115,44,39,99,97,108,108,39,44,78,111,110,101,44,91,0,0,0
        db 12,7,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,6,7,0,12,9,0,2,100,111,0,0,13,8,9,0
        db 12,11,0,5,84,111,107,101,110,0,0,0,13,10,11,0,12,15,0,3,112,111,115,0,9,11,1,15,12,12,0,4
        db 99,97,108,108,0,0,0,0,28,13,0,0,30,11,1,104,32,32,32,32,32,32,32,32,32,32,32,32,84,111,107,101
        db 110,40,116,46,112,111,115,44,39,110,97,109,101,39,44,39,109,101,114,103,101,39,41,44,0,0,0,0,12,19,0,5
        db 84,111,107,101,110,0,0,0,13,18,19,0,12,22,0,3,112,111,115,0,9,19,1,22,12,20,0,4,110,97,109,101
        db 0,0,0,0,12,21,0,5,109,101,114,103,101,0,0,0,31,15,19,3,19,15,18,15,30,11,1,105,32,32,32,32
        db 32,32,32,32,32,32,32,32,84,111,107,101,110,40,116,46,112,111,115,44,39,110,97,109,101,39,44,39,95,95,100,105
        db 99,116,95,95,39,41,44,0,12,19,0,5,84,111,107,101,110,0,0,0,13,18,19,0,12,22,0,3,112,111,115,0
        db 9,19,1,22,12,20,0,4,110,97,109,101,0,0,0,0,12,21,0,8,95,95,100,105,99,116,95,95,0,0,0,0
        db 31,16,19,3,19,16,18,16,30,11,1,106,32,32,32,32,32,32,32,32,32,32,32,32,84,111,107,101,110,40,116,46
        db 112,111,115,44,39,114,101,103,39,44,118,41,93,41,41,41,32,35,82,69,71,0,0,0,12,19,0,5,84,111,107,101
        db 110,0,0,0,13,18,19,0,12,22,0,3,112,111,115,0,9,19,1,22,12,20,0,3,114,101,103,0,15,21,3,0
        db 31,17,19,3,19,17,18,17,27,14,15,3,31,9,11,4,19,9,10,9,31,7,9,1,19,7,8,7,31,5,7,1
        db 19,5,6,5,18,0,0,139,30,3,1,107,32,32,32,32,101,108,115,101,58,0,0,0,30,8,1,108,32,32,32,32
        db 32,32,32,32,105,116,101,109,46,116,121,112,101,32,61,32,39,115,116,114,105,110,103,39,0,0,0,0,12,5,0,6
        db 115,116,114,105,110,103,0,0,12,6,0,4,116,121,112,101,0,0,0,0,10,4,6,5,30,8,1,109,32,32,32,32
        db 32,32,32,32,102,114,101,101,95,116,109,112,40,100,111,95,115,101,116,95,99,116,120,40,0,0,0,0,12,7,0,8
        db 102,114,101,101,95,116,109,112,0,0,0,0,13,6,7,0,12,9,0,10,100,111,95,115,101,116,95,99,116,120,0,0
        db 13,8,9,0,30,19,1,110,32,32,32,32,32,32,32,32,32,32,32,32,84,111,107,101,110,40,116,46,112,111,115,44
        db 39,103,101,116,39,44,78,111,110,101,44,91,32,84,111,107,101,110,40,116,46,112,111,115,44,39,110,97,109,101,39,44
        db 39,95,95,100,105,99,116,95,95,39,41,44,105,116,101,109,93,41,44,0,12,12,0,5,84,111,107,101,110,0,0,0
        db 13,11,12,0,12,16,0,3,112,111,115,0,9,12,1,16,12,13,0,3,103,101,116,0,28,14,0,0,12,19,0,5
        db 84,111,107,101,110,0,0,0,13,18,19,0,12,22,0,3,112,111,115,0,9,19,1,22,12,20,0,4,110,97,109,101
        db 0,0,0,0,12,21,0,8,95,95,100,105,99,116,95,95,0,0,0,0,31,16,19,3,19,16,18,16,15,17,4,0
        db 27,15,16,2,31,9,12,4,19,9,11,9,30,17,1,111,32,32,32,32,32,32,32,32,32,32,32,32,84,111,107,101
        db 110,40,116,46,112,111,115,44,39,103,101,116,39,44,78,111,110,101,44,91,32,84,111,107,101,110,40,116,46,112,111,115
        db 44,39,114,101,103,39,44,118,41,44,105,116,101,109,93,41,0,0,0,0,12,12,0,5,84,111,107,101,110,0,0,0
        db 13,11,12,0,12,16,0,3,112,111,115,0,9,12,1,16,12,13,0,3,103,101,116,0,28,14,0,0,12,19,0,5
        db 84,111,107,101,110,0,0,0,13,18,19,0,12,22,0,3,112,111,115,0,9,19,1,22,12,20,0,3,114,101,103,0
        db 15,21,3,0,31,16,19,3,19,16,18,16,15,17,4,0,27,15,16,2,31,10,12,4,19,10,11,10,31,7,9,2
        db 19,7,8,7,31,5,7,1,19,5,6,5,18,0,0,1,0,0,0,0,12,42,0,7,100,111,95,102,114,111,109,0
        db 14,42,41,0,30,5,1,115,100,101,102,32,100,111,95,103,108,111,98,97,108,115,40,116,41,58,0,0,16,42,0,93
        db 44,8,0,0,30,5,1,115,100,101,102,32,100,111,95,103,108,111,98,97,108,115,40,116,41,58,0,0,12,1,0,14
        db 99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,10,100,111,95,103,108,111,98,97
        db 108,115,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,6,1,116,32,32,32,32,102,111,114,32,116,32,105,110
        db 32,116,46,105,116,101,109,115,58,0,0,0,12,3,0,5,105,116,101,109,115,0,0,0,9,2,1,3,11,3,0,0
        db 0,0,0,0,0,0,0,0,42,1,2,3,18,0,0,56,30,9,1,117,32,32,32,32,32,32,32,32,105,102,32,116
        db 46,118,97,108,32,110,111,116,32,105,110,32,68,46,103,108,111,98,97,108,115,58,0,0,12,5,0,1,68,0,0,0
        db 13,4,5,0,12,5,0,7,103,108,111,98,97,108,115,0,9,4,4,5,12,6,0,3,118,97,108,0,9,5,1,6
        db 36,4,4,5,11,5,0,0,0,0,0,0,0,0,0,0,23,4,4,5,21,4,0,0,18,0,0,28,30,9,1,118
        db 32,32,32,32,32,32,32,32,32,32,32,32,68,46,103,108,111,98,97,108,115,46,97,112,112,101,110,100,40,116,46,118
        db 97,108,41,0,12,6,0,1,68,0,0,0,13,5,6,0,12,6,0,7,103,108,111,98,97,108,115,0,9,5,5,6
        db 12,6,0,6,97,112,112,101,110,100,0,0,9,5,5,6,12,7,0,3,118,97,108,0,9,6,1,7,31,4,6,1
        db 19,4,5,4,18,0,0,1,18,0,255,200,0,0,0,0,12,43,0,10,100,111,95,103,108,111,98,97,108,115,0,0
        db 14,43,42,0,30,4,1,119,100,101,102,32,100,111,95,100,101,108,40,116,116,41,58,0,16,43,0,126,44,13,0,0
        db 30,4,1,119,100,101,102,32,100,111,95,100,101,108,40,116,116,41,58,0,12,1,0,14,99,111,114,101,47,101,110,99
        db 111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,6,100,111,95,100,101,108,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,30,6,1,120,32,32,32,32,102,111,114,32,116,32,105,110,32,116,116,46,105,116,101,109,115,58,0,0
        db 12,4,0,5,105,116,101,109,115,0,0,0,9,3,1,4,11,4,0,0,0,0,0,0,0,0,0,0,42,2,3,4
        db 18,0,0,91,30,7,1,121,32,32,32,32,32,32,32,32,114,32,61,32,100,111,40,116,46,105,116,101,109,115,91,48
        db 93,41,0,0,12,8,0,2,100,111,0,0,13,7,8,0,12,9,0,5,105,116,101,109,115,0,0,0,9,8,2,9
        db 11,9,0,0,0,0,0,0,0,0,0,0,9,8,8,9,31,6,8,1,19,6,7,6,15,5,6,0,30,7,1,122
        db 32,32,32,32,32,32,32,32,114,50,32,61,32,100,111,40,116,46,105,116,101,109,115,91,49,93,41,0,12,9,0,2
        db 100,111,0,0,13,8,9,0,12,10,0,5,105,116,101,109,115,0,0,0,9,9,2,10,11,10,0,0,0,0,0,0
        db 0,0,240,63,9,9,9,10,31,7,9,1,19,7,8,7,15,6,7,0,30,6,1,123,32,32,32,32,32,32,32,32
        db 99,111,100,101,40,68,69,76,44,114,44,114,50,41,0,0,12,9,0,4,99,111,100,101,0,0,0,0,13,8,9,0
        db 12,12,0,3,68,69,76,0,13,9,12,0,15,10,5,0,15,11,6,0,31,7,9,3,19,7,8,7,30,10,1,124
        db 32,32,32,32,32,32,32,32,102,114,101,101,95,116,109,112,40,114,41,59,32,102,114,101,101,95,116,109,112,40,114,50
        db 41,32,35,82,69,71,0,0,12,9,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,8,9,0,15,9,5,0
        db 31,7,9,1,19,7,8,7,12,9,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,8,9,0,15,9,6,0
        db 31,7,9,1,19,7,8,7,18,0,255,165,0,0,0,0,12,44,0,6,100,111,95,100,101,108,0,0,14,44,43,0
        db 30,6,1,126,100,101,102,32,100,111,95,99,97,108,108,40,116,44,114,61,78,111,110,101,41,58,0,0,16,44,2,125
        db 44,31,0,0,30,6,1,126,100,101,102,32,100,111,95,99,97,108,108,40,116,44,114,61,78,111,110,101,41,58,0,0
        db 12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,7,100,111,95,99
        db 97,108,108,0,34,1,0,0,28,2,0,0,9,1,0,2,28,2,0,0,28,3,0,0,32,2,0,3,30,5,1,127
        db 32,32,32,32,114,32,61,32,103,101,116,95,116,109,112,40,114,41,0,0,12,5,0,7,103,101,116,95,116,109,112,0
        db 13,4,5,0,15,5,2,0,31,3,5,1,19,3,4,3,15,2,3,0,30,5,1,128,32,32,32,32,105,116,101,109
        db 115,32,61,32,116,46,105,116,101,109,115,0,12,5,0,5,105,116,101,109,115,0,0,0,9,4,1,5,15,3,4,0
        db 30,6,1,129,32,32,32,32,102,110,99,32,61,32,100,111,40,105,116,101,109,115,91,48,93,41,0,0,12,7,0,2
        db 100,111,0,0,13,6,7,0,11,8,0,0,0,0,0,0,0,0,0,0,9,7,3,8,31,5,7,1,19,5,6,5
        db 15,4,5,0,30,9,1,130,32,32,32,32,97,44,98,44,99,44,100,32,61,32,112,95,102,105,108,116,101,114,40,116
        db 46,105,116,101,109,115,91,49,58,93,41,0,12,7,0,8,112,95,102,105,108,116,101,114,0,0,0,0,13,6,7,0
        db 12,8,0,5,105,116,101,109,115,0,0,0,9,7,1,8,11,9,0,0,0,0,0,0,0,0,240,63,28,10,0,0
        db 27,8,9,2,9,7,7,8,31,5,7,1,19,5,6,5,11,8,0,0,0,0,0,0,0,0,0,0,9,7,5,8
        db 15,6,7,0,11,9,0,0,0,0,0,0,0,0,240,63,9,8,5,9,15,7,8,0,11,10,0,0,0,0,0,0
        db 0,0,0,64,9,9,5,10,15,8,9,0,11,11,0,0,0,0,0,0,0,0,8,64,9,10,5,11,15,9,10,0
        db 30,4,1,131,32,32,32,32,101,32,61,32,78,111,110,101,0,0,0,0,28,10,0,0,15,5,10,0,30,9,1,132
        db 32,32,32,32,105,102,32,108,101,110,40,98,41,32,33,61,32,48,32,111,114,32,100,32,33,61,32,78,111,110,101,58
        db 0,0,0,0,12,12,0,3,108,101,110,0,13,11,12,0,15,12,7,0,31,10,12,1,19,10,11,10,11,11,0,0
        db 0,0,0,0,0,0,0,0,35,10,10,11,46,10,0,0,18,0,0,3,28,11,0,0,35,10,9,11,21,10,0,0
        db 18,0,1,14,30,14,1,133,32,32,32,32,32,32,32,32,101,32,61,32,100,111,40,84,111,107,101,110,40,116,46,112
        db 111,115,44,39,100,105,99,116,39,44,78,111,110,101,44,91,93,41,41,59,32,117,110,95,116,109,112,40,101,41,59,0
        db 12,12,0,2,100,111,0,0,13,11,12,0,12,14,0,5,84,111,107,101,110,0,0,0,13,13,14,0,12,18,0,3
        db 112,111,115,0,9,14,1,18,12,15,0,4,100,105,99,116,0,0,0,0,28,16,0,0,27,17,0,0,31,12,14,4
        db 19,12,13,12,31,10,12,1,19,10,11,10,15,5,10,0,12,12,0,6,117,110,95,116,109,112,0,0,13,11,12,0
        db 15,12,5,0,31,10,12,1,19,10,11,10,30,5,1,134,32,32,32,32,32,32,32,32,102,111,114,32,112,32,105,110
        db 32,98,58,0,11,11,0,0,0,0,0,0,0,0,0,0,42,10,7,11,18,0,0,121,30,10,1,135,32,32,32,32
        db 32,32,32,32,32,32,32,32,112,46,105,116,101,109,115,91,48,93,46,116,121,112,101,32,61,32,39,115,116,114,105,110
        db 103,39,0,0,12,13,0,5,105,116,101,109,115,0,0,0,9,12,10,13,11,13,0,0,0,0,0,0,0,0,0,0
        db 9,12,12,13,12,13,0,6,115,116,114,105,110,103,0,0,12,14,0,4,116,121,112,101,0,0,0,0,10,12,14,13
        db 30,13,1,136,32,32,32,32,32,32,32,32,32,32,32,32,116,49,44,116,50,32,61,32,100,111,40,112,46,105,116,101
        db 109,115,91,48,93,41,44,100,111,40,112,46,105,116,101,109,115,91,49,93,41,0,0,0,12,15,0,2,100,111,0,0
        db 13,14,15,0,12,16,0,5,105,116,101,109,115,0,0,0,9,15,10,16,11,16,0,0,0,0,0,0,0,0,0,0
        db 9,15,15,16,31,13,15,1,19,13,14,13,15,12,13,0,12,16,0,2,100,111,0,0,13,15,16,0,12,17,0,5
        db 105,116,101,109,115,0,0,0,9,16,10,17,11,17,0,0,0,0,0,0,0,0,240,63,9,16,16,17,31,14,16,1
        db 19,14,15,14,15,13,14,0,15,14,12,0,15,12,13,0,30,8,1,137,32,32,32,32,32,32,32,32,32,32,32,32
        db 99,111,100,101,40,83,69,84,44,101,44,116,49,44,116,50,41,0,0,0,12,16,0,4,99,111,100,101,0,0,0,0
        db 13,15,16,0,12,20,0,3,83,69,84,0,13,16,20,0,15,17,5,0,15,18,14,0,15,19,12,0,31,13,16,4
        db 19,13,15,13,30,11,1,138,32,32,32,32,32,32,32,32,32,32,32,32,102,114,101,101,95,116,109,112,40,116,49,41
        db 59,32,102,114,101,101,95,116,109,112,40,116,50,41,32,35,82,69,71,0,12,16,0,8,102,114,101,101,95,116,109,112
        db 0,0,0,0,13,15,16,0,15,16,14,0,31,13,16,1,19,13,15,13,12,16,0,8,102,114,101,101,95,116,109,112
        db 0,0,0,0,13,15,16,0,15,16,12,0,31,13,16,1,19,13,15,13,18,0,255,135,30,30,1,139,32,32,32,32
        db 32,32,32,32,105,102,32,100,58,32,102,114,101,101,95,116,109,112,40,100,111,40,84,111,107,101,110,40,116,46,112,111
        db 115,44,39,99,97,108,108,39,44,78,111,110,101,44,91,84,111,107,101,110,40,116,46,112,111,115,44,39,110,97,109,101
        db 39,44,39,109,101,114,103,101,39,41,44,84,111,107,101,110,40,116,46,112,111,115,44,39,114,101,103,39,44,101,41,44
        db 100,46,105,116,101,109,115,91,48,93,93,41,41,41,32,35,82,69,71,0,21,9,0,0,18,0,0,63,12,15,0,8
        db 102,114,101,101,95,116,109,112,0,0,0,0,13,13,15,0,12,17,0,2,100,111,0,0,13,16,17,0,12,19,0,5
        db 84,111,107,101,110,0,0,0,13,18,19,0,12,23,0,3,112,111,115,0,9,19,1,23,12,20,0,4,99,97,108,108
        db 0,0,0,0,28,21,0,0,12,27,0,5,84,111,107,101,110,0,0,0,13,26,27,0,12,30,0,3,112,111,115,0
        db 9,27,1,30,12,28,0,4,110,97,109,101,0,0,0,0,12,29,0,5,109,101,114,103,101,0,0,0,31,23,27,3
        db 19,23,26,23,12,27,0,5,84,111,107,101,110,0,0,0,13,26,27,0,12,30,0,3,112,111,115,0,9,27,1,30
        db 12,28,0,3,114,101,103,0,15,29,5,0,31,24,27,3,19,24,26,24,12,26,0,5,105,116,101,109,115,0,0,0
        db 9,25,9,26,11,26,0,0,0,0,0,0,0,0,0,0,9,25,25,26,27,22,23,3,31,17,19,4,19,17,18,17
        db 31,15,17,1,19,15,16,15,31,11,15,1,19,11,13,11,18,0,0,1,18,0,0,1,30,7,1,140,32,32,32,32
        db 109,97,110,97,103,101,95,115,101,113,40,80,65,82,65,77,83,44,114,44,97,41,0,0,12,15,0,10,109,97,110,97
        db 103,101,95,115,101,113,0,0,13,13,15,0,12,18,0,6,80,65,82,65,77,83,0,0,13,15,18,0,15,16,2,0
        db 15,17,6,0,31,11,15,3,19,11,13,11,30,5,1,141,32,32,32,32,105,102,32,99,32,33,61,32,78,111,110,101
        db 58,0,0,0,28,13,0,0,35,11,8,13,21,11,0,0,18,0,0,88,30,12,1,142,32,32,32,32,32,32,32,32
        db 116,49,44,116,50,32,61,32,95,100,111,95,115,116,114,105,110,103,40,39,42,39,41,44,100,111,40,99,46,105,116,101
        db 109,115,91,48,93,41,0,0,12,16,0,10,95,100,111,95,115,116,114,105,110,103,0,0,13,15,16,0,12,16,0,1
        db 42,0,0,0,31,13,16,1,19,13,15,13,15,11,13,0,12,17,0,2,100,111,0,0,13,16,17,0,12,18,0,5
        db 105,116,101,109,115,0,0,0,9,17,8,18,11,18,0,0,0,0,0,0,0,0,0,0,9,17,17,18,31,15,17,1
        db 19,15,16,15,15,13,15,0,15,14,11,0,15,12,13,0,30,7,1,143,32,32,32,32,32,32,32,32,99,111,100,101
        db 40,83,69,84,44,114,44,116,49,44,116,50,41,0,0,0,12,15,0,4,99,111,100,101,0,0,0,0,13,13,15,0
        db 12,19,0,3,83,69,84,0,13,15,19,0,15,16,2,0,15,17,14,0,15,18,12,0,31,11,15,4,19,11,13,11
        db 30,10,1,144,32,32,32,32,32,32,32,32,102,114,101,101,95,116,109,112,40,116,49,41,59,32,102,114,101,101,95,116
        db 109,112,40,116,50,41,32,35,82,69,71,0,12,15,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,13,15,0
        db 15,15,14,0,31,11,15,1,19,11,13,11,12,15,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,13,15,0
        db 15,15,12,0,31,11,15,1,19,11,13,11,18,0,0,1,30,5,1,145,32,32,32,32,105,102,32,101,32,33,61,32
        db 78,111,110,101,58,0,0,0,28,13,0,0,35,11,5,13,21,11,0,0,18,0,0,53,30,6,1,146,32,32,32,32
        db 32,32,32,32,116,49,32,61,32,95,100,111,95,110,111,110,101,40,41,0,12,15,0,8,95,100,111,95,110,111,110,101
        db 0,0,0,0,13,13,15,0,31,11,0,0,19,11,13,11,15,14,11,0,30,7,1,147,32,32,32,32,32,32,32,32
        db 99,111,100,101,40,83,69,84,44,114,44,116,49,44,101,41,0,0,0,0,12,15,0,4,99,111,100,101,0,0,0,0
        db 13,13,15,0,12,19,0,3,83,69,84,0,13,15,19,0,15,16,2,0,15,17,14,0,15,18,5,0,31,11,15,4
        db 19,11,13,11,30,7,1,148,32,32,32,32,32,32,32,32,102,114,101,101,95,116,109,112,40,116,49,41,32,35,82,69
        db 71,0,0,0,12,15,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,13,15,0,15,15,14,0,31,11,15,1
        db 19,11,13,11,18,0,0,1,30,6,1,149,32,32,32,32,99,111,100,101,40,67,65,76,76,44,114,44,102,110,99,44
        db 114,41,0,0,12,15,0,4,99,111,100,101,0,0,0,0,13,13,15,0,12,19,0,4,67,65,76,76,0,0,0,0
        db 13,15,19,0,15,16,2,0,15,17,4,0,15,18,2,0,31,11,15,4,19,11,13,11,30,6,1,150,32,32,32,32
        db 102,114,101,101,95,116,109,112,40,102,110,99,41,32,35,82,69,71,0,0,12,15,0,8,102,114,101,101,95,116,109,112
        db 0,0,0,0,13,13,15,0,15,15,4,0,31,11,15,1,19,11,13,11,30,4,1,151,32,32,32,32,114,101,116,117
        db 114,110,32,114,0,0,0,0,20,2,0,0,0,0,0,0,12,45,0,7,100,111,95,99,97,108,108,0,14,45,44,0
        db 30,6,1,153,100,101,102,32,100,111,95,110,97,109,101,40,116,44,114,61,78,111,110,101,41,58,0,0,16,45,0,187
        db 44,10,0,0,30,6,1,153,100,101,102,32,100,111,95,110,97,109,101,40,116,44,114,61,78,111,110,101,41,58,0,0
        db 12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,7,100,111,95,110
        db 97,109,101,0,34,1,0,0,28,2,0,0,9,1,0,2,28,2,0,0,28,3,0,0,32,2,0,3,30,6,1,154
        db 32,32,32,32,105,102,32,116,46,118,97,108,32,105,110,32,68,46,118,97,114,115,58,0,12,4,0,1,68,0,0,0
        db 13,3,4,0,12,4,0,4,118,97,114,115,0,0,0,0,9,3,3,4,12,5,0,3,118,97,108,0,9,4,1,5
        db 36,3,3,4,21,3,0,0,18,0,0,21,30,8,1,155,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,100
        db 111,95,108,111,99,97,108,40,116,44,114,41,0,0,0,0,12,5,0,8,100,111,95,108,111,99,97,108,0,0,0,0
        db 13,4,5,0,15,5,1,0,15,6,2,0,31,3,5,2,19,3,4,3,20,3,0,0,18,0,0,1,30,8,1,156
        db 32,32,32,32,105,102,32,116,46,118,97,108,32,110,111,116,32,105,110,32,68,46,114,103,108,111,98,97,108,115,58,0
        db 12,4,0,1,68,0,0,0,13,3,4,0,12,4,0,8,114,103,108,111,98,97,108,115,0,0,0,0,9,3,3,4
        db 12,5,0,3,118,97,108,0,9,4,1,5,36,3,3,4,11,4,0,0,0,0,0,0,0,0,0,0,23,3,3,4
        db 21,3,0,0,18,0,0,29,30,9,1,157,32,32,32,32,32,32,32,32,68,46,114,103,108,111,98,97,108,115,46,97
        db 112,112,101,110,100,40,116,46,118,97,108,41,0,0,0,0,12,5,0,1,68,0,0,0,13,4,5,0,12,5,0,8
        db 114,103,108,111,98,97,108,115,0,0,0,0,9,4,4,5,12,5,0,6,97,112,112,101,110,100,0,0,9,4,4,5
        db 12,6,0,3,118,97,108,0,9,5,1,6,31,3,5,1,19,3,4,3,18,0,0,1,30,5,1,158,32,32,32,32
        db 114,32,61,32,103,101,116,95,116,109,112,40,114,41,0,0,12,5,0,7,103,101,116,95,116,109,112,0,13,4,5,0
        db 15,5,2,0,31,3,5,1,19,3,4,3,15,2,3,0,30,6,1,159,32,32,32,32,99,32,61,32,100,111,95,115
        db 116,114,105,110,103,40,116,41,0,0,0,0,12,6,0,9,100,111,95,115,116,114,105,110,103,0,0,0,13,5,6,0
        db 15,6,1,0,31,4,6,1,19,4,5,4,15,3,4,0,30,5,1,160,32,32,32,32,99,111,100,101,40,71,71,69
        db 84,44,114,44,99,41,0,0,12,6,0,4,99,111,100,101,0,0,0,0,13,5,6,0,12,9,0,4,71,71,69,84
        db 0,0,0,0,13,6,9,0,15,7,2,0,15,8,3,0,31,4,6,3,19,4,5,4,30,4,1,161,32,32,32,32
        db 102,114,101,101,95,116,109,112,40,99,41,0,12,6,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,5,6,0
        db 15,6,3,0,31,4,6,1,19,4,5,4,30,4,1,162,32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0
        db 20,2,0,0,0,0,0,0,12,46,0,7,100,111,95,110,97,109,101,0,14,46,45,0,30,6,1,164,100,101,102,32
        db 100,111,95,108,111,99,97,108,40,116,44,114,61,78,111,110,101,41,58,0,16,46,0,178,44,9,0,0,30,6,1,164
        db 100,101,102,32,100,111,95,108,111,99,97,108,40,116,44,114,61,78,111,110,101,41,58,0,12,1,0,14,99,111,114,101
        db 47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,8,100,111,95,108,111,99,97,108,0,0,0,0
        db 34,1,0,0,28,2,0,0,9,1,0,2,28,2,0,0,28,3,0,0,32,2,0,3,30,7,1,165,32,32,32,32
        db 105,102,32,116,46,118,97,108,32,105,110,32,68,46,114,103,108,111,98,97,108,115,58,0,12,4,0,1,68,0,0,0
        db 13,3,4,0,12,4,0,8,114,103,108,111,98,97,108,115,0,0,0,0,9,3,3,4,12,5,0,3,118,97,108,0
        db 9,4,1,5,36,3,3,4,21,3,0,0,18,0,0,62,30,6,1,166,32,32,32,32,32,32,32,32,68,46,101,114
        db 114,111,114,32,61,32,84,114,117,101,0,0,12,4,0,1,68,0,0,0,13,3,4,0,11,4,0,0,0,0,0,0
        db 0,0,240,63,12,5,0,5,101,114,114,111,114,0,0,0,10,3,5,4,30,15,1,167,32,32,32,32,32,32,32,32
        db 116,111,107,101,110,105,122,101,46,117,95,101,114,114,111,114,40,39,85,110,98,111,117,110,100,76,111,99,97,108,69,114
        db 114,111,114,39,44,68,46,99,111,100,101,44,116,46,112,111,115,41,0,0,12,5,0,8,116,111,107,101,110,105,122,101
        db 0,0,0,0,13,4,5,0,12,5,0,7,117,95,101,114,114,111,114,0,9,4,4,5,12,5,0,17,85,110,98,111
        db 117,110,100,76,111,99,97,108,69,114,114,111,114,0,0,0,12,8,0,1,68,0,0,0,13,6,8,0,12,8,0,4
        db 99,111,100,101,0,0,0,0,9,6,6,8,12,8,0,3,112,111,115,0,9,7,1,8,31,3,5,3,19,3,4,3
        db 18,0,0,1,30,7,1,168,32,32,32,32,105,102,32,116,46,118,97,108,32,110,111,116,32,105,110,32,68,46,118,97
        db 114,115,58,0,12,4,0,1,68,0,0,0,13,3,4,0,12,4,0,4,118,97,114,115,0,0,0,0,9,3,3,4
        db 12,5,0,3,118,97,108,0,9,4,1,5,36,3,3,4,11,4,0,0,0,0,0,0,0,0,0,0,23,3,3,4
        db 21,3,0,0,18,0,0,27,30,8,1,169,32,32,32,32,32,32,32,32,68,46,118,97,114,115,46,97,112,112,101,110
        db 100,40,116,46,118,97,108,41,0,0,0,0,12,5,0,1,68,0,0,0,13,4,5,0,12,5,0,4,118,97,114,115
        db 0,0,0,0,9,4,4,5,12,5,0,6,97,112,112,101,110,100,0,0,9,4,4,5,12,6,0,3,118,97,108,0
        db 9,5,1,6,31,3,5,1,19,3,4,3,18,0,0,1,30,7,1,170,32,32,32,32,114,101,116,117,114,110,32,103
        db 101,116,95,114,101,103,40,116,46,118,97,108,41,0,0,0,12,5,0,7,103,101,116,95,114,101,103,0,13,4,5,0
        db 12,6,0,3,118,97,108,0,9,5,1,6,31,3,5,1,19,3,4,3,20,3,0,0,0,0,0,0,12,47,0,8
        db 100,111,95,108,111,99,97,108,0,0,0,0,14,47,46,0,30,7,1,172,100,101,102,32,100,111,95,100,101,102,40,116
        db 111,107,44,107,108,115,61,78,111,110,101,41,58,0,0,0,16,47,3,65,44,25,0,0,30,7,1,172,100,101,102,32
        db 100,111,95,100,101,102,40,116,111,107,44,107,108,115,61,78,111,110,101,41,58,0,0,0,12,1,0,14,99,111,114,101
        db 47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,6,100,111,95,100,101,102,0,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,28,2,0,0,28,3,0,0,32,2,0,3,30,6,1,173,32,32,32,32,105,116,101,109
        db 115,32,61,32,116,111,107,46,105,116,101,109,115,0,0,0,12,5,0,5,105,116,101,109,115,0,0,0,9,4,1,5
        db 15,3,4,0,30,5,1,175,32,32,32,32,116,32,61,32,103,101,116,95,116,97,103,40,41,0,0,0,12,7,0,7
        db 103,101,116,95,116,97,103,0,13,6,7,0,31,5,0,0,19,5,6,5,15,4,5,0,30,6,1,176,32,32,32,32
        db 114,102,32,61,32,102,110,99,40,116,44,39,101,110,100,39,41,0,0,0,12,8,0,3,102,110,99,0,13,7,8,0
        db 15,8,4,0,12,9,0,3,101,110,100,0,31,6,8,2,19,6,7,6,15,5,6,0,30,4,1,178,32,32,32,32
        db 68,46,98,101,103,105,110,40,41,0,0,0,12,8,0,1,68,0,0,0,13,7,8,0,12,8,0,5,98,101,103,105
        db 110,0,0,0,9,7,7,8,31,6,0,0,19,6,7,6,30,5,1,179,32,32,32,32,115,101,116,112,111,115,40,116
        db 111,107,46,112,111,115,41,0,12,8,0,6,115,101,116,112,111,115,0,0,13,7,8,0,12,9,0,3,112,111,115,0
        db 9,8,1,9,31,6,8,1,19,6,7,6,30,13,1,180,32,32,32,32,114,32,61,32,100,111,95,108,111,99,97,108
        db 40,84,111,107,101,110,40,116,111,107,46,112,111,115,44,39,110,97,109,101,39,44,39,95,95,112,97,114,97,109,115,39
        db 41,41,0,0,12,9,0,8,100,111,95,108,111,99,97,108,0,0,0,0,13,8,9,0,12,11,0,5,84,111,107,101
        db 110,0,0,0,13,10,11,0,12,14,0,3,112,111,115,0,9,11,1,14,12,12,0,4,110,97,109,101,0,0,0,0
        db 12,13,0,8,95,95,112,97,114,97,109,115,0,0,0,0,31,9,11,3,19,9,10,9,31,7,9,1,19,7,8,7
        db 15,6,7,0,30,7,1,181,32,32,32,32,100,111,95,105,110,102,111,40,105,116,101,109,115,91,48,93,46,118,97,108
        db 41,0,0,0,12,9,0,7,100,111,95,105,110,102,111,0,13,8,9,0,11,10,0,0,0,0,0,0,0,0,0,0
        db 9,9,3,10,12,10,0,3,118,97,108,0,9,9,9,10,31,7,9,1,19,7,8,7,30,10,1,182,32,32,32,32
        db 97,44,98,44,99,44,100,32,61,32,112,95,102,105,108,116,101,114,40,105,116,101,109,115,91,49,93,46,105,116,101,109
        db 115,41,0,0,12,9,0,8,112,95,102,105,108,116,101,114,0,0,0,0,13,8,9,0,11,10,0,0,0,0,0,0
        db 0,0,240,63,9,9,3,10,12,10,0,5,105,116,101,109,115,0,0,0,9,9,9,10,31,7,9,1,19,7,8,7
        db 11,10,0,0,0,0,0,0,0,0,0,0,9,9,7,10,15,8,9,0,11,11,0,0,0,0,0,0,0,0,240,63
        db 9,10,7,11,15,9,10,0,11,12,0,0,0,0,0,0,0,0,0,64,9,11,7,12,15,10,11,0,11,13,0,0
        db 0,0,0,0,0,0,8,64,9,12,7,13,15,11,12,0,30,4,1,183,32,32,32,32,102,111,114,32,112,32,105,110
        db 32,97,58,0,11,12,0,0,0,0,0,0,0,0,0,0,42,7,8,12,18,0,0,70,30,6,1,184,32,32,32,32
        db 32,32,32,32,118,32,61,32,100,111,95,108,111,99,97,108,40,112,41,0,12,16,0,8,100,111,95,108,111,99,97,108
        db 0,0,0,0,13,15,16,0,15,16,7,0,31,14,16,1,19,14,15,14,15,13,14,0,30,7,1,185,32,32,32,32
        db 32,32,32,32,116,109,112,32,61,32,95,100,111,95,110,111,110,101,40,41,0,0,0,0,12,17,0,8,95,100,111,95
        db 110,111,110,101,0,0,0,0,13,16,17,0,31,15,0,0,19,15,16,15,15,14,15,0,30,7,1,186,32,32,32,32
        db 32,32,32,32,99,111,100,101,40,71,69,84,44,118,44,114,44,116,109,112,41,0,0,0,12,17,0,4,99,111,100,101
        db 0,0,0,0,13,16,17,0,12,21,0,3,71,69,84,0,13,17,21,0,15,18,13,0,15,19,6,0,15,20,14,0
        db 31,15,17,4,19,15,16,15,30,7,1,187,32,32,32,32,32,32,32,32,102,114,101,101,95,116,109,112,40,116,109,112
        db 41,32,35,82,69,71,0,0,12,17,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,16,17,0,15,17,14,0
        db 31,15,17,1,19,15,16,15,18,0,255,186,30,4,1,188,32,32,32,32,102,111,114,32,112,32,105,110,32,98,58,0
        db 11,12,0,0,0,0,0,0,0,0,0,0,42,7,9,12,18,0,0,103,30,9,1,189,32,32,32,32,32,32,32,32
        db 118,32,61,32,100,111,95,108,111,99,97,108,40,112,46,105,116,101,109,115,91,48,93,41,0,0,0,0,12,17,0,8
        db 100,111,95,108,111,99,97,108,0,0,0,0,13,16,17,0,12,18,0,5,105,116,101,109,115,0,0,0,9,17,7,18
        db 11,18,0,0,0,0,0,0,0,0,0,0,9,17,17,18,31,15,17,1,19,15,16,15,15,13,15,0,30,7,1,190
        db 32,32,32,32,32,32,32,32,100,111,40,112,46,105,116,101,109,115,91,49,93,44,118,41,0,0,0,0,12,17,0,2
        db 100,111,0,0,13,16,17,0,12,19,0,5,105,116,101,109,115,0,0,0,9,17,7,19,11,19,0,0,0,0,0,0
        db 0,0,240,63,9,17,17,19,15,18,13,0,31,15,17,2,19,15,16,15,30,7,1,191,32,32,32,32,32,32,32,32
        db 116,109,112,32,61,32,95,100,111,95,110,111,110,101,40,41,0,0,0,0,12,17,0,8,95,100,111,95,110,111,110,101
        db 0,0,0,0,13,16,17,0,31,15,0,0,19,15,16,15,15,14,15,0,30,7,1,192,32,32,32,32,32,32,32,32
        db 99,111,100,101,40,73,71,69,84,44,118,44,114,44,116,109,112,41,0,0,12,17,0,4,99,111,100,101,0,0,0,0
        db 13,16,17,0,12,21,0,4,73,71,69,84,0,0,0,0,13,17,21,0,15,18,13,0,15,19,6,0,15,20,14,0
        db 31,15,17,4,19,15,16,15,30,7,1,193,32,32,32,32,32,32,32,32,102,114,101,101,95,116,109,112,40,116,109,112
        db 41,32,35,82,69,71,0,0,12,17,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,16,17,0,15,17,14,0
        db 31,15,17,1,19,15,16,15,18,0,255,153,30,5,1,194,32,32,32,32,105,102,32,99,32,33,61,32,78,111,110,101
        db 58,0,0,0,28,15,0,0,35,12,10,15,21,12,0,0,18,0,0,83,30,9,1,195,32,32,32,32,32,32,32,32
        db 118,32,61,32,100,111,95,108,111,99,97,108,40,99,46,105,116,101,109,115,91,48,93,41,0,0,0,0,12,16,0,8
        db 100,111,95,108,111,99,97,108,0,0,0,0,13,15,16,0,12,17,0,5,105,116,101,109,115,0,0,0,9,16,10,17
        db 11,17,0,0,0,0,0,0,0,0,0,0,9,16,16,17,31,12,16,1,19,12,15,12,15,13,12,0,30,8,1,196
        db 32,32,32,32,32,32,32,32,116,109,112,32,61,32,95,100,111,95,115,116,114,105,110,103,40,39,42,39,41,0,0,0
        db 12,16,0,10,95,100,111,95,115,116,114,105,110,103,0,0,13,15,16,0,12,16,0,1,42,0,0,0,31,12,16,1
        db 19,12,15,12,15,14,12,0,30,7,1,197,32,32,32,32,32,32,32,32,99,111,100,101,40,71,69,84,44,118,44,114
        db 44,116,109,112,41,0,0,0,12,16,0,4,99,111,100,101,0,0,0,0,13,15,16,0,12,20,0,3,71,69,84,0
        db 13,16,20,0,15,17,13,0,15,18,6,0,15,19,14,0,31,12,16,4,19,12,15,12,30,7,1,198,32,32,32,32
        db 32,32,32,32,102,114,101,101,95,116,109,112,40,116,109,112,41,32,35,82,69,71,0,0,12,16,0,8,102,114,101,101
        db 95,116,109,112,0,0,0,0,13,15,16,0,15,16,14,0,31,12,16,1,19,12,15,12,18,0,0,1,30,5,1,199
        db 32,32,32,32,105,102,32,100,32,33,61,32,78,111,110,101,58,0,0,0,28,15,0,0,35,12,11,15,21,12,0,0
        db 18,0,0,106,30,9,1,200,32,32,32,32,32,32,32,32,101,32,61,32,100,111,95,108,111,99,97,108,40,100,46,105
        db 116,101,109,115,91,48,93,41,0,0,0,0,12,17,0,8,100,111,95,108,111,99,97,108,0,0,0,0,13,16,17,0
        db 12,18,0,5,105,116,101,109,115,0,0,0,9,17,11,18,11,18,0,0,0,0,0,0,0,0,0,0,9,17,17,18
        db 31,15,17,1,19,15,16,15,15,12,15,0,30,7,1,201,32,32,32,32,32,32,32,32,99,111,100,101,40,68,73,67
        db 84,44,101,44,48,44,48,41,0,0,0,0,12,17,0,4,99,111,100,101,0,0,0,0,13,16,17,0,12,21,0,4
        db 68,73,67,84,0,0,0,0,13,17,21,0,15,18,12,0,11,19,0,0,0,0,0,0,0,0,0,0,11,20,0,0
        db 0,0,0,0,0,0,0,0,31,15,17,4,19,15,16,15,30,7,1,202,32,32,32,32,32,32,32,32,116,109,112,32
        db 61,32,95,100,111,95,110,111,110,101,40,41,0,0,0,0,12,17,0,8,95,100,111,95,110,111,110,101,0,0,0,0
        db 13,16,17,0,31,15,0,0,19,15,16,15,15,14,15,0,30,7,1,203,32,32,32,32,32,32,32,32,99,111,100,101
        db 40,73,71,69,84,44,101,44,114,44,116,109,112,41,0,0,12,17,0,4,99,111,100,101,0,0,0,0,13,16,17,0
        db 12,21,0,4,73,71,69,84,0,0,0,0,13,17,21,0,15,18,12,0,15,19,6,0,15,20,14,0,31,15,17,4
        db 19,15,16,15,30,7,1,204,32,32,32,32,32,32,32,32,102,114,101,101,95,116,109,112,40,116,109,112,41,32,35,82
        db 69,71,0,0,12,17,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,16,17,0,15,17,14,0,31,15,17,1
        db 19,15,16,15,18,0,0,1,30,8,1,205,32,32,32,32,102,114,101,101,95,116,109,112,40,100,111,40,105,116,101,109
        db 115,91,50,93,41,41,32,35,82,69,71,0,12,17,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,16,17,0
        db 12,19,0,2,100,111,0,0,13,18,19,0,11,20,0,0,0,0,0,0,0,0,0,64,9,19,3,20,31,17,19,1
        db 19,17,18,17,31,15,17,1,19,15,16,15,30,3,1,206,32,32,32,32,68,46,101,110,100,40,41,0,12,17,0,1
        db 68,0,0,0,13,16,17,0,12,17,0,3,101,110,100,0,9,16,16,17,31,15,0,0,19,15,16,15,30,5,1,208
        db 32,32,32,32,116,97,103,40,116,44,39,101,110,100,39,41,0,0,0,0,12,17,0,3,116,97,103,0,13,16,17,0
        db 15,17,4,0,12,18,0,3,101,110,100,0,31,15,17,2,19,15,16,15,30,5,1,210,32,32,32,32,105,102,32,107
        db 108,115,32,61,61,32,78,111,110,101,58,0,28,16,0,0,23,15,2,16,21,15,0,0,18,0,0,98,30,17,1,211
        db 32,32,32,32,32,32,32,32,105,102,32,68,46,95,103,108,111,98,97,108,115,58,32,100,111,95,103,108,111,98,97,108
        db 115,40,84,111,107,101,110,40,116,111,107,46,112,111,115,44,48,44,48,44,91,105,116,101,109,115,91,48,93,93,41,41
        db 0,0,0,0,12,16,0,1,68,0,0,0,13,15,16,0,12,16,0,8,95,103,108,111,98,97,108,115,0,0,0,0
        db 9,15,15,16,21,15,0,0,18,0,0,29,12,17,0,10,100,111,95,103,108,111,98,97,108,115,0,0,13,16,17,0
        db 12,19,0,5,84,111,107,101,110,0,0,0,13,18,19,0,12,23,0,3,112,111,115,0,9,19,1,23,11,20,0,0
        db 0,0,0,0,0,0,0,0,11,21,0,0,0,0,0,0,0,0,0,0,11,24,0,0,0,0,0,0,0,0,0,0
        db 9,23,3,24,27,22,23,1,31,17,19,4,19,17,18,17,31,15,17,1,19,15,16,15,18,0,0,1,30,15,1,212
        db 32,32,32,32,32,32,32,32,114,32,61,32,100,111,95,115,101,116,95,99,116,120,40,105,116,101,109,115,91,48,93,44
        db 84,111,107,101,110,40,116,111,107,46,112,111,115,44,39,114,101,103,39,44,114,102,41,41,0,0,0,0,12,17,0,10
        db 100,111,95,115,101,116,95,99,116,120,0,0,13,16,17,0,11,19,0,0,0,0,0,0,0,0,0,0,9,17,3,19
        db 12,20,0,5,84,111,107,101,110,0,0,0,13,19,20,0,12,23,0,3,112,111,115,0,9,20,1,23,12,21,0,3
        db 114,101,103,0,15,22,5,0,31,18,20,3,19,18,19,18,31,15,17,2,19,15,16,15,15,6,15,0,18,0,0,63
        db 30,3,1,213,32,32,32,32,101,108,115,101,58,0,0,0,30,9,1,214,32,32,32,32,32,32,32,32,114,110,32,61
        db 32,100,111,95,115,116,114,105,110,103,40,105,116,101,109,115,91,48,93,41,0,0,0,0,12,18,0,9,100,111,95,115
        db 116,114,105,110,103,0,0,0,13,17,18,0,11,19,0,0,0,0,0,0,0,0,0,0,9,18,3,19,31,16,18,1
        db 19,16,17,16,15,15,16,0,30,7,1,215,32,32,32,32,32,32,32,32,99,111,100,101,40,83,69,84,44,107,108,115
        db 44,114,110,44,114,102,41,0,12,18,0,4,99,111,100,101,0,0,0,0,13,17,18,0,12,22,0,3,83,69,84,0
        db 13,18,22,0,15,19,2,0,15,20,15,0,15,21,5,0,31,16,18,4,19,16,17,16,30,6,1,216,32,32,32,32
        db 32,32,32,32,102,114,101,101,95,116,109,112,40,114,110,41,0,0,0,0,12,18,0,8,102,114,101,101,95,116,109,112
        db 0,0,0,0,13,17,18,0,15,18,15,0,31,16,18,1,19,16,17,16,18,0,0,1,30,5,1,218,32,32,32,32
        db 102,114,101,101,95,116,109,112,40,114,102,41,0,0,0,0,12,18,0,8,102,114,101,101,95,116,109,112,0,0,0,0
        db 13,17,18,0,15,18,5,0,31,16,18,1,19,16,17,16,0,0,0,0,12,48,0,6,100,111,95,100,101,102,0,0
        db 14,48,47,0,30,5,1,220,100,101,102,32,100,111,95,99,108,97,115,115,40,116,41,58,0,0,0,0,16,48,1,234
        db 44,26,0,0,30,5,1,220,100,101,102,32,100,111,95,99,108,97,115,115,40,116,41,58,0,0,0,0,12,1,0,14
        db 99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,8,100,111,95,99,108,97,115,115
        db 0,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,3,1,221,32,32,32,32,116,111,107,32,61,32,116,0
        db 15,2,1,0,30,5,1,222,32,32,32,32,105,116,101,109,115,32,61,32,116,46,105,116,101,109,115,0,12,5,0,5
        db 105,116,101,109,115,0,0,0,9,4,1,5,15,3,4,0,30,5,1,223,32,32,32,32,112,97,114,101,110,116,32,61
        db 32,78,111,110,101,0,0,0,28,5,0,0,15,4,5,0,30,8,1,224,32,32,32,32,105,102,32,105,116,101,109,115
        db 91,48,93,46,116,121,112,101,32,61,61,32,39,110,97,109,101,39,58,0,11,6,0,0,0,0,0,0,0,0,0,0
        db 9,5,3,6,12,6,0,4,116,121,112,101,0,0,0,0,9,5,5,6,12,6,0,4,110,97,109,101,0,0,0,0
        db 23,5,5,6,21,5,0,0,18,0,0,47,30,7,1,225,32,32,32,32,32,32,32,32,110,97,109,101,32,61,32,105
        db 116,101,109,115,91,48,93,46,118,97,108,0,11,7,0,0,0,0,0,0,0,0,0,0,9,6,3,7,12,7,0,3
        db 118,97,108,0,9,6,6,7,15,5,6,0,30,12,1,226,32,32,32,32,32,32,32,32,112,97,114,101,110,116,32,61
        db 32,84,111,107,101,110,40,116,111,107,46,112,111,115,44,39,110,97,109,101,39,44,39,111,98,106,101,99,116,39,41,0
        db 12,8,0,5,84,111,107,101,110,0,0,0,13,7,8,0,12,11,0,3,112,111,115,0,9,8,2,11,12,9,0,4
        db 110,97,109,101,0,0,0,0,12,10,0,6,111,98,106,101,99,116,0,0,31,6,8,3,19,6,7,6,15,4,6,0
        db 18,0,0,56,30,3,1,227,32,32,32,32,101,108,115,101,58,0,0,0,30,10,1,228,32,32,32,32,32,32,32,32
        db 110,97,109,101,32,61,32,105,116,101,109,115,91,48,93,46,105,116,101,109,115,91,48,93,46,118,97,108,0,0,0,0
        db 11,7,0,0,0,0,0,0,0,0,0,0,9,6,3,7,12,7,0,5,105,116,101,109,115,0,0,0,9,6,6,7
        db 11,7,0,0,0,0,0,0,0,0,0,0,9,6,6,7,12,7,0,3,118,97,108,0,9,6,6,7,15,5,6,0
        db 30,9,1,229,32,32,32,32,32,32,32,32,112,97,114,101,110,116,32,61,32,105,116,101,109,115,91,48,93,46,105,116
        db 101,109,115,91,49,93,0,0,11,7,0,0,0,0,0,0,0,0,0,0,9,6,3,7,12,7,0,5,105,116,101,109
        db 115,0,0,0,9,6,6,7,11,7,0,0,0,0,0,0,0,0,240,63,9,6,6,7,15,4,6,0,18,0,0,1
        db 30,10,1,231,32,32,32,32,107,108,115,32,61,32,100,111,40,84,111,107,101,110,40,116,46,112,111,115,44,39,100,105
        db 99,116,39,44,48,44,91,93,41,41,0,0,12,9,0,2,100,111,0,0,13,8,9,0,12,11,0,5,84,111,107,101
        db 110,0,0,0,13,10,11,0,12,15,0,3,112,111,115,0,9,11,1,15,12,12,0,4,100,105,99,116,0,0,0,0
        db 11,13,0,0,0,0,0,0,0,0,0,0,27,14,0,0,31,9,11,4,19,9,10,9,31,7,9,1,19,7,8,7
        db 15,6,7,0,30,4,1,232,32,32,32,32,117,110,95,116,109,112,40,107,108,115,41,0,12,9,0,6,117,110,95,116
        db 109,112,0,0,13,8,9,0,15,9,6,0,31,7,9,1,19,7,8,7,30,7,1,233,32,32,32,32,116,115,32,61
        db 32,95,100,111,95,115,116,114,105,110,103,40,110,97,109,101,41,0,0,0,12,10,0,10,95,100,111,95,115,116,114,105
        db 110,103,0,0,13,9,10,0,15,10,5,0,31,8,10,1,19,8,9,8,15,7,8,0,30,6,1,234,32,32,32,32
        db 99,111,100,101,40,71,83,69,84,44,116,115,44,107,108,115,41,0,0,0,12,10,0,4,99,111,100,101,0,0,0,0
        db 13,9,10,0,12,13,0,4,71,83,69,84,0,0,0,0,13,10,13,0,15,11,7,0,15,12,6,0,31,8,10,3
        db 19,8,9,8,30,6,1,235,32,32,32,32,102,114,101,101,95,116,109,112,40,116,115,41,32,35,82,69,71,0,0,0
        db 12,10,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,9,10,0,15,10,7,0,31,8,10,1,19,8,9,8
        db 30,11,1,237,32,32,32,32,102,114,101,101,95,116,109,112,40,100,111,40,84,111,107,101,110,40,116,111,107,46,112,111
        db 115,44,39,99,97,108,108,39,44,78,111,110,101,44,91,0,12,10,0,8,102,114,101,101,95,116,109,112,0,0,0,0
        db 13,9,10,0,12,12,0,2,100,111,0,0,13,11,12,0,12,14,0,5,84,111,107,101,110,0,0,0,13,13,14,0
        db 12,18,0,3,112,111,115,0,9,14,2,18,12,15,0,4,99,97,108,108,0,0,0,0,28,16,0,0,30,11,1,238
        db 32,32,32,32,32,32,32,32,84,111,107,101,110,40,116,111,107,46,112,111,115,44,39,110,97,109,101,39,44,39,115,101
        db 116,109,101,116,97,39,41,44,0,0,0,0,12,22,0,5,84,111,107,101,110,0,0,0,13,21,22,0,12,25,0,3
        db 112,111,115,0,9,22,2,25,12,23,0,4,110,97,109,101,0,0,0,0,12,24,0,7,115,101,116,109,101,116,97,0
        db 31,18,22,3,19,18,21,18,30,9,1,239,32,32,32,32,32,32,32,32,84,111,107,101,110,40,116,111,107,46,112,111
        db 115,44,39,114,101,103,39,44,107,108,115,41,44,0,0,0,12,22,0,5,84,111,107,101,110,0,0,0,13,21,22,0
        db 12,25,0,3,112,111,115,0,9,22,2,25,12,23,0,3,114,101,103,0,15,24,6,0,31,19,22,3,19,19,21,19
        db 30,5,1,240,32,32,32,32,32,32,32,32,112,97,114,101,110,116,93,41,41,41,0,0,15,20,4,0,27,17,18,3
        db 31,12,14,4,19,12,13,12,31,10,12,1,19,10,11,10,31,8,10,1,19,8,9,8,30,9,1,242,32,32,32,32
        db 102,111,114,32,109,101,109,98,101,114,32,105,110,32,105,116,101,109,115,91,49,93,46,105,116,101,109,115,58,0,0,0
        db 11,10,0,0,0,0,0,0,0,0,240,63,9,9,3,10,12,10,0,5,105,116,101,109,115,0,0,0,9,9,9,10
        db 11,10,0,0,0,0,0,0,0,0,0,0,42,8,9,10,18,0,0,93,30,13,1,243,32,32,32,32,32,32,32,32
        db 105,102,32,109,101,109,98,101,114,46,116,121,112,101,32,61,61,32,39,100,101,102,39,58,32,100,111,95,100,101,102,40
        db 109,101,109,98,101,114,44,107,108,115,41,0,12,12,0,4,116,121,112,101,0,0,0,0,9,11,8,12,12,12,0,3
        db 100,101,102,0,23,11,11,12,21,11,0,0,18,0,0,10,12,13,0,6,100,111,95,100,101,102,0,0,13,12,13,0
        db 15,13,8,0,15,14,6,0,31,11,13,2,19,11,12,11,18,0,0,60,30,21,1,244,32,32,32,32,32,32,32,32
        db 101,108,105,102,32,109,101,109,98,101,114,46,116,121,112,101,32,61,61,32,39,115,121,109,98,111,108,39,32,97,110,100
        db 32,109,101,109,98,101,114,46,118,97,108,32,61,61,32,39,61,39,58,32,100,111,95,99,108,97,115,115,118,97,114,40
        db 109,101,109,98,101,114,44,107,108,115,41,0,12,12,0,4,116,121,112,101,0,0,0,0,9,11,8,12,12,12,0,6
        db 115,121,109,98,111,108,0,0,23,11,11,12,21,11,0,0,18,0,0,7,12,12,0,3,118,97,108,0,9,11,8,12
        db 12,12,0,1,61,0,0,0,23,11,11,12,21,11,0,0,18,0,0,11,12,13,0,11,100,111,95,99,108,97,115,115
        db 118,97,114,0,13,12,13,0,15,13,8,0,15,14,6,0,31,11,13,2,19,11,12,11,18,0,0,10,30,6,1,245
        db 32,32,32,32,32,32,32,32,101,108,115,101,58,32,99,111,110,116,105,110,117,101,0,0,18,0,255,165,18,0,0,1
        db 18,0,255,163,30,6,1,247,32,32,32,32,102,114,101,101,95,114,101,103,40,107,108,115,41,32,35,82,69,71,0,0
        db 12,11,0,8,102,114,101,101,95,114,101,103,0,0,0,0,13,10,11,0,15,11,6,0,31,9,11,1,19,9,10,9
        db 0,0,0,0,12,49,0,8,100,111,95,99,108,97,115,115,0,0,0,0,14,49,48,0,30,6,1,249,100,101,102,32
        db 100,111,95,99,108,97,115,115,118,97,114,40,116,44,114,41,58,0,0,0,16,49,0,119,44,12,0,0,30,6,1,249
        db 100,101,102,32,100,111,95,99,108,97,115,115,118,97,114,40,116,44,114,41,58,0,0,0,12,1,0,14,99,111,114,101
        db 47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,11,100,111,95,99,108,97,115,115,118,97,114,0
        db 34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,30,8,1,250,32,32,32,32,118,97,114,32
        db 61,32,100,111,95,115,116,114,105,110,103,40,116,46,105,116,101,109,115,91,48,93,41,0,12,6,0,9,100,111,95,115
        db 116,114,105,110,103,0,0,0,13,5,6,0,12,7,0,5,105,116,101,109,115,0,0,0,9,6,1,7,11,7,0,0
        db 0,0,0,0,0,0,0,0,9,6,6,7,31,4,6,1,19,4,5,4,15,3,4,0,30,7,1,251,32,32,32,32
        db 118,97,108,32,61,32,100,111,40,116,46,105,116,101,109,115,91,49,93,41,0,0,0,0,12,7,0,2,100,111,0,0
        db 13,6,7,0,12,8,0,5,105,116,101,109,115,0,0,0,9,7,1,8,11,8,0,0,0,0,0,0,0,0,240,63
        db 9,7,7,8,31,5,7,1,19,5,6,5,15,4,5,0,30,6,1,252,32,32,32,32,99,111,100,101,40,83,69,84
        db 44,114,44,118,97,114,44,118,97,108,41,0,12,7,0,4,99,111,100,101,0,0,0,0,13,6,7,0,12,11,0,3
        db 83,69,84,0,13,7,11,0,15,8,2,0,15,9,3,0,15,10,4,0,31,5,7,4,19,5,6,5,30,5,1,253
        db 32,32,32,32,102,114,101,101,95,114,101,103,40,118,97,114,41,0,0,0,12,7,0,8,102,114,101,101,95,114,101,103
        db 0,0,0,0,13,6,7,0,15,7,3,0,31,5,7,1,19,5,6,5,30,5,1,254,32,32,32,32,102,114,101,101
        db 95,114,101,103,40,118,97,108,41,0,0,0,12,7,0,8,102,114,101,101,95,114,101,103,0,0,0,0,13,6,7,0
        db 15,7,4,0,31,5,7,1,19,5,6,5,0,0,0,0,12,50,0,11,100,111,95,99,108,97,115,115,118,97,114,0
        db 14,50,49,0,30,5,2,0,100,101,102,32,100,111,95,119,104,105,108,101,40,116,41,58,0,0,0,0,16,50,0,222
        db 44,10,0,0,30,5,2,0,100,101,102,32,100,111,95,119,104,105,108,101,40,116,41,58,0,0,0,0,12,1,0,14
        db 99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,8,100,111,95,119,104,105,108,101
        db 0,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,5,2,1,32,32,32,32,105,116,101,109,115,32,61,32
        db 116,46,105,116,101,109,115,0,12,4,0,5,105,116,101,109,115,0,0,0,9,3,1,4,15,2,3,0,30,5,2,2
        db 32,32,32,32,116,32,61,32,115,116,97,99,107,95,116,97,103,40,41,0,12,5,0,9,115,116,97,99,107,95,116,97
        db 103,0,0,0,13,4,5,0,31,3,0,0,19,3,4,3,15,1,3,0,30,5,2,3,32,32,32,32,116,97,103,40
        db 116,44,39,98,101,103,105,110,39,41,0,0,12,5,0,3,116,97,103,0,13,4,5,0,15,5,1,0,12,6,0,5
        db 98,101,103,105,110,0,0,0,31,3,5,2,19,3,4,3,30,6,2,4,32,32,32,32,116,97,103,40,116,44,39,99
        db 111,110,116,105,110,117,101,39,41,0,0,0,12,5,0,3,116,97,103,0,13,4,5,0,15,5,1,0,12,6,0,8
        db 99,111,110,116,105,110,117,101,0,0,0,0,31,3,5,2,19,3,4,3,30,6,2,5,32,32,32,32,114,32,61,32
        db 100,111,40,105,116,101,109,115,91,48,93,41,0,0,0,0,12,6,0,2,100,111,0,0,13,5,6,0,11,7,0,0
        db 0,0,0,0,0,0,0,0,9,6,2,7,31,4,6,1,19,4,5,4,15,3,4,0,30,4,2,6,32,32,32,32
        db 99,111,100,101,40,73,70,44,114,41,0,0,12,6,0,4,99,111,100,101,0,0,0,0,13,5,6,0,12,8,0,2
        db 73,70,0,0,13,6,8,0,15,7,3,0,31,4,6,2,19,4,5,4,30,6,2,7,32,32,32,32,102,114,101,101
        db 95,116,109,112,40,114,41,32,35,82,69,71,0,0,0,0,12,6,0,8,102,114,101,101,95,116,109,112,0,0,0,0
        db 13,5,6,0,15,6,3,0,31,4,6,1,19,4,5,4,30,5,2,8,32,32,32,32,106,117,109,112,40,116,44,39
        db 101,110,100,39,41,0,0,0,12,6,0,4,106,117,109,112,0,0,0,0,13,5,6,0,15,6,1,0,12,7,0,3
        db 101,110,100,0,31,4,6,2,19,4,5,4,30,8,2,9,32,32,32,32,102,114,101,101,95,116,109,112,40,100,111,40
        db 105,116,101,109,115,91,49,93,41,41,32,35,82,69,71,0,12,6,0,8,102,114,101,101,95,116,109,112,0,0,0,0
        db 13,5,6,0,12,8,0,2,100,111,0,0,13,7,8,0,11,9,0,0,0,0,0,0,0,0,240,63,9,8,2,9
        db 31,6,8,1,19,6,7,6,31,4,6,1,19,4,5,4,30,5,2,10,32,32,32,32,106,117,109,112,40,116,44,39
        db 98,101,103,105,110,39,41,0,12,6,0,4,106,117,109,112,0,0,0,0,13,5,6,0,15,6,1,0,12,7,0,5
        db 98,101,103,105,110,0,0,0,31,4,6,2,19,4,5,4,30,5,2,11,32,32,32,32,116,97,103,40,116,44,39,98
        db 114,101,97,107,39,41,0,0,12,6,0,3,116,97,103,0,13,5,6,0,15,6,1,0,12,7,0,5,98,114,101,97
        db 107,0,0,0,31,4,6,2,19,4,5,4,30,5,2,12,32,32,32,32,116,97,103,40,116,44,39,101,110,100,39,41
        db 0,0,0,0,12,6,0,3,116,97,103,0,13,5,6,0,15,6,1,0,12,7,0,3,101,110,100,0,31,4,6,2
        db 19,4,5,4,30,4,2,13,32,32,32,32,112,111,112,95,116,97,103,40,41,0,0,0,12,6,0,7,112,111,112,95
        db 116,97,103,0,13,5,6,0,31,4,0,0,19,4,5,4,0,0,0,0,12,51,0,8,100,111,95,119,104,105,108,101
        db 0,0,0,0,14,51,50,0,30,5,2,15,100,101,102,32,100,111,95,102,111,114,40,116,111,107,41,58,0,0,0,0
        db 16,51,1,11,44,14,0,0,30,5,2,15,100,101,102,32,100,111,95,102,111,114,40,116,111,107,41,58,0,0,0,0
        db 12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,6,100,111,95,102
        db 111,114,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,6,2,16,32,32,32,32,105,116,101,109,115,32,61,32
        db 116,111,107,46,105,116,101,109,115,0,0,0,12,4,0,5,105,116,101,109,115,0,0,0,9,3,1,4,15,2,3,0
        db 30,8,2,18,32,32,32,32,114,101,103,32,61,32,100,111,95,108,111,99,97,108,40,105,116,101,109,115,91,48,93,41
        db 0,0,0,0,12,6,0,8,100,111,95,108,111,99,97,108,0,0,0,0,13,5,6,0,11,7,0,0,0,0,0,0
        db 0,0,0,0,9,6,2,7,31,4,6,1,19,4,5,4,15,3,4,0,30,6,2,19,32,32,32,32,105,116,114,32
        db 61,32,100,111,40,105,116,101,109,115,91,49,93,41,0,0,12,7,0,2,100,111,0,0,13,6,7,0,11,8,0,0
        db 0,0,0,0,0,0,240,63,9,7,2,8,31,5,7,1,19,5,6,5,15,4,5,0,30,6,2,20,32,32,32,32
        db 105,32,61,32,95,100,111,95,110,117,109,98,101,114,40,39,48,39,41,0,12,8,0,10,95,100,111,95,110,117,109,98
        db 101,114,0,0,13,7,8,0,12,8,0,1,48,0,0,0,31,6,8,1,19,6,7,6,15,5,6,0,30,14,2,22
        db 32,32,32,32,116,32,61,32,115,116,97,99,107,95,116,97,103,40,41,59,32,116,97,103,40,116,44,39,108,111,111,112
        db 39,41,59,32,116,97,103,40,116,44,39,99,111,110,116,105,110,117,101,39,41,0,0,0,12,9,0,9,115,116,97,99
        db 107,95,116,97,103,0,0,0,13,8,9,0,31,7,0,0,19,7,8,7,15,6,7,0,12,9,0,3,116,97,103,0
        db 13,8,9,0,15,9,6,0,12,10,0,4,108,111,111,112,0,0,0,0,31,7,9,2,19,7,8,7,12,9,0,3
        db 116,97,103,0,13,8,9,0,15,9,6,0,12,10,0,8,99,111,110,116,105,110,117,101,0,0,0,0,31,7,9,2
        db 19,7,8,7,30,10,2,23,32,32,32,32,99,111,100,101,40,73,84,69,82,44,114,101,103,44,105,116,114,44,105,41
        db 59,32,106,117,109,112,40,116,44,39,101,110,100,39,41,0,12,9,0,4,99,111,100,101,0,0,0,0,13,8,9,0
        db 12,13,0,4,73,84,69,82,0,0,0,0,13,9,13,0,15,10,3,0,15,11,4,0,15,12,5,0,31,7,9,4
        db 19,7,8,7,12,9,0,4,106,117,109,112,0,0,0,0,13,8,9,0,15,9,6,0,12,10,0,3,101,110,100,0
        db 31,7,9,2,19,7,8,7,30,8,2,24,32,32,32,32,102,114,101,101,95,116,109,112,40,100,111,40,105,116,101,109
        db 115,91,50,93,41,41,32,35,82,69,71,0,12,9,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,8,9,0
        db 12,11,0,2,100,111,0,0,13,10,11,0,11,12,0,0,0,0,0,0,0,0,0,64,9,11,2,12,31,9,11,1
        db 19,9,10,9,31,7,9,1,19,7,8,7,30,5,2,25,32,32,32,32,106,117,109,112,40,116,44,39,108,111,111,112
        db 39,41,0,0,12,9,0,4,106,117,109,112,0,0,0,0,13,8,9,0,15,9,6,0,12,10,0,4,108,111,111,112
        db 0,0,0,0,31,7,9,2,19,7,8,7,30,11,2,26,32,32,32,32,116,97,103,40,116,44,39,98,114,101,97,107
        db 39,41,59,32,116,97,103,40,116,44,39,101,110,100,39,41,59,32,112,111,112,95,116,97,103,40,41,0,12,9,0,3
        db 116,97,103,0,13,8,9,0,15,9,6,0,12,10,0,5,98,114,101,97,107,0,0,0,31,7,9,2,19,7,8,7
        db 12,9,0,3,116,97,103,0,13,8,9,0,15,9,6,0,12,10,0,3,101,110,100,0,31,7,9,2,19,7,8,7
        db 12,9,0,7,112,111,112,95,116,97,103,0,13,8,9,0,31,7,0,0,19,7,8,7,30,6,2,28,32,32,32,32
        db 102,114,101,101,95,116,109,112,40,105,116,114,41,32,35,82,69,71,0,0,12,9,0,8,102,114,101,101,95,116,109,112
        db 0,0,0,0,13,8,9,0,15,9,4,0,31,7,9,1,19,7,8,7,30,4,2,29,32,32,32,32,102,114,101,101
        db 95,116,109,112,40,105,41,0,12,9,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,8,9,0,15,9,5,0
        db 31,7,9,1,19,7,8,7,0,0,0,0,12,52,0,6,100,111,95,102,111,114,0,0,14,52,51,0,30,6,2,31
        db 100,101,102,32,100,111,95,99,111,109,112,40,116,44,114,61,78,111,110,101,41,58,0,0,16,52,1,15,44,18,0,0
        db 30,6,2,31,100,101,102,32,100,111,95,99,111,109,112,40,116,44,114,61,78,111,110,101,41,58,0,0,12,1,0,14
        db 99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,7,100,111,95,99,111,109,112,0
        db 34,1,0,0,28,2,0,0,9,1,0,2,28,2,0,0,28,3,0,0,32,2,0,3,30,8,2,32,32,32,32,32
        db 110,97,109,101,32,61,32,39,99,111,109,112,58,39,43,103,101,116,95,116,97,103,40,41,0,0,0,0,12,4,0,5
        db 99,111,109,112,58,0,0,0,12,7,0,7,103,101,116,95,116,97,103,0,13,6,7,0,31,5,0,0,19,5,6,5
        db 1,4,4,5,15,3,4,0,30,11,2,33,32,32,32,32,114,32,61,32,100,111,95,108,111,99,97,108,40,84,111,107
        db 101,110,40,116,46,112,111,115,44,39,110,97,109,101,39,44,110,97,109,101,41,41,0,0,12,6,0,8,100,111,95,108
        db 111,99,97,108,0,0,0,0,13,5,6,0,12,8,0,5,84,111,107,101,110,0,0,0,13,7,8,0,12,11,0,3
        db 112,111,115,0,9,8,1,11,12,9,0,4,110,97,109,101,0,0,0,0,15,10,3,0,31,6,8,3,19,6,7,6
        db 31,4,6,1,19,4,5,4,15,2,4,0,30,6,2,34,32,32,32,32,99,111,100,101,40,76,73,83,84,44,114,44
        db 48,44,48,41,0,0,0,0,12,6,0,4,99,111,100,101,0,0,0,0,13,5,6,0,12,10,0,4,76,73,83,84
        db 0,0,0,0,13,6,10,0,15,7,2,0,11,8,0,0,0,0,0,0,0,0,0,0,11,9,0,0,0,0,0,0
        db 0,0,0,0,31,4,6,4,19,4,5,4,30,9,2,35,32,32,32,32,107,101,121,32,61,32,84,111,107,101,110,40
        db 116,46,112,111,115,44,39,103,101,116,39,44,78,111,110,101,44,91,0,0,12,7,0,5,84,111,107,101,110,0,0,0
        db 13,6,7,0,12,11,0,3,112,111,115,0,9,7,1,11,12,8,0,3,103,101,116,0,28,9,0,0,30,9,2,36
        db 32,32,32,32,32,32,32,32,32,32,32,32,84,111,107,101,110,40,116,46,112,111,115,44,39,114,101,103,39,44,114,41
        db 44,0,0,0,12,14,0,5,84,111,107,101,110,0,0,0,13,13,14,0,12,17,0,3,112,111,115,0,9,14,1,17
        db 12,15,0,3,114,101,103,0,15,16,2,0,31,11,14,3,19,11,13,11,30,11,2,37,32,32,32,32,32,32,32,32
        db 32,32,32,32,84,111,107,101,110,40,116,46,112,111,115,44,39,115,121,109,98,111,108,39,44,39,78,111,110,101,39,41
        db 93,41,0,0,12,14,0,5,84,111,107,101,110,0,0,0,13,13,14,0,12,17,0,3,112,111,115,0,9,14,1,17
        db 12,15,0,6,115,121,109,98,111,108,0,0,12,16,0,4,78,111,110,101,0,0,0,0,31,12,14,3,19,12,13,12
        db 27,10,11,2,31,5,7,4,19,5,6,5,15,4,5,0,30,13,2,38,32,32,32,32,97,112,32,61,32,84,111,107
        db 101,110,40,116,46,112,111,115,44,39,115,121,109,98,111,108,39,44,39,61,39,44,91,107,101,121,44,116,46,105,116,101
        db 109,115,91,48,93,93,41,0,12,8,0,5,84,111,107,101,110,0,0,0,13,7,8,0,12,12,0,3,112,111,115,0
        db 9,8,1,12,12,9,0,6,115,121,109,98,111,108,0,0,12,10,0,1,61,0,0,0,15,12,4,0,12,14,0,5
        db 105,116,101,109,115,0,0,0,9,13,1,14,11,14,0,0,0,0,0,0,0,0,0,0,9,13,13,14,27,11,12,2
        db 31,6,8,4,19,6,7,6,15,5,6,0,30,15,2,39,32,32,32,32,100,111,40,84,111,107,101,110,40,116,46,112
        db 111,115,44,39,102,111,114,39,44,78,111,110,101,44,91,116,46,105,116,101,109,115,91,49,93,44,116,46,105,116,101,109
        db 115,91,50,93,44,97,112,93,41,41,0,0,12,8,0,2,100,111,0,0,13,7,8,0,12,10,0,5,84,111,107,101
        db 110,0,0,0,13,9,10,0,12,14,0,3,112,111,115,0,9,10,1,14,12,11,0,3,102,111,114,0,28,12,0,0
        db 12,17,0,5,105,116,101,109,115,0,0,0,9,14,1,17,11,17,0,0,0,0,0,0,0,0,240,63,9,14,14,17
        db 12,17,0,5,105,116,101,109,115,0,0,0,9,15,1,17,11,17,0,0,0,0,0,0,0,0,0,64,9,15,15,17
        db 15,16,5,0,27,13,14,3,31,8,10,4,19,8,9,8,31,6,8,1,19,6,7,6,30,4,2,40,32,32,32,32
        db 114,101,116,117,114,110,32,114,0,0,0,0,20,2,0,0,0,0,0,0,12,53,0,7,100,111,95,99,111,109,112,0
        db 14,53,52,0,30,4,2,42,100,101,102,32,100,111,95,105,102,40,116,41,58,0,0,0,16,53,1,53,44,13,0,0
        db 30,4,2,42,100,101,102,32,100,111,95,105,102,40,116,41,58,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99
        db 111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,5,100,111,95,105,102,0,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,30,5,2,43,32,32,32,32,105,116,101,109,115,32,61,32,116,46,105,116,101,109,115,0,12,4,0,5
        db 105,116,101,109,115,0,0,0,9,3,1,4,15,2,3,0,30,5,2,44,32,32,32,32,116,32,61,32,103,101,116,95
        db 116,97,103,40,41,0,0,0,12,5,0,7,103,101,116,95,116,97,103,0,13,4,5,0,31,3,0,0,19,3,4,3
        db 15,1,3,0,30,3,2,45,32,32,32,32,110,32,61,32,48,0,0,0,11,4,0,0,0,0,0,0,0,0,0,0
        db 15,3,4,0,30,6,2,46,32,32,32,32,102,111,114,32,116,116,32,105,110,32,105,116,101,109,115,58,0,0,0,0
        db 11,5,0,0,0,0,0,0,0,0,0,0,42,4,2,5,18,0,0,220,30,5,2,47,32,32,32,32,32,32,32,32
        db 116,97,103,40,116,44,110,41,0,0,0,0,12,8,0,3,116,97,103,0,13,7,8,0,15,8,1,0,15,9,3,0
        db 31,6,8,2,19,6,7,6,30,8,2,48,32,32,32,32,32,32,32,32,105,102,32,116,116,46,116,121,112,101,32,61
        db 61,32,39,101,108,105,102,39,58,0,0,0,12,7,0,4,116,121,112,101,0,0,0,0,9,6,4,7,12,7,0,4
        db 101,108,105,102,0,0,0,0,23,6,6,7,21,6,0,0,18,0,0,100,30,15,2,49,32,32,32,32,32,32,32,32
        db 32,32,32,32,97,32,61,32,100,111,40,116,116,46,105,116,101,109,115,91,48,93,41,59,32,99,111,100,101,40,73,70
        db 44,97,41,59,32,102,114,101,101,95,116,109,112,40,97,41,59,0,0,0,12,9,0,2,100,111,0,0,13,8,9,0
        db 12,10,0,5,105,116,101,109,115,0,0,0,9,9,4,10,11,10,0,0,0,0,0,0,0,0,0,0,9,9,9,10
        db 31,7,9,1,19,7,8,7,15,6,7,0,12,9,0,4,99,111,100,101,0,0,0,0,13,8,9,0,12,11,0,2
        db 73,70,0,0,13,9,11,0,15,10,6,0,31,7,9,2,19,7,8,7,12,9,0,8,102,114,101,101,95,116,109,112
        db 0,0,0,0,13,8,9,0,15,9,6,0,31,7,9,1,19,7,8,7,30,6,2,50,32,32,32,32,32,32,32,32
        db 32,32,32,32,106,117,109,112,40,116,44,110,43,49,41,0,12,9,0,4,106,117,109,112,0,0,0,0,13,8,9,0
        db 15,9,1,0,11,11,0,0,0,0,0,0,0,0,240,63,1,10,3,11,31,7,9,2,19,7,8,7,30,11,2,51
        db 32,32,32,32,32,32,32,32,32,32,32,32,102,114,101,101,95,116,109,112,40,100,111,40,116,116,46,105,116,101,109,115
        db 91,49,93,41,41,32,35,82,69,71,0,0,12,9,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,8,9,0
        db 12,11,0,2,100,111,0,0,13,10,11,0,12,12,0,5,105,116,101,109,115,0,0,0,9,11,4,12,11,12,0,0
        db 0,0,0,0,0,0,240,63,9,11,11,12,31,9,11,1,19,9,10,9,31,7,9,1,19,7,8,7,18,0,0,62
        db 30,8,2,52,32,32,32,32,32,32,32,32,101,108,105,102,32,116,116,46,116,121,112,101,32,61,61,32,39,101,108,115
        db 101,39,58,0,12,8,0,4,116,121,112,101,0,0,0,0,9,7,4,8,12,8,0,4,101,108,115,101,0,0,0,0
        db 23,7,7,8,21,7,0,0,18,0,0,34,30,11,2,53,32,32,32,32,32,32,32,32,32,32,32,32,102,114,101,101
        db 95,116,109,112,40,100,111,40,116,116,46,105,116,101,109,115,91,48,93,41,41,32,35,82,69,71,0,0,12,9,0,8
        db 102,114,101,101,95,116,109,112,0,0,0,0,13,8,9,0,12,11,0,2,100,111,0,0,13,10,11,0,12,12,0,5
        db 105,116,101,109,115,0,0,0,9,11,4,12,11,12,0,0,0,0,0,0,0,0,0,0,9,11,11,12,31,9,11,1
        db 19,9,10,9,31,7,9,1,19,7,8,7,18,0,0,10,30,5,2,55,32,32,32,32,32,32,32,32,32,32,32,32
        db 114,97,105,115,101,0,0,0,28,7,0,0,37,7,0,0,18,0,0,1,30,6,2,56,32,32,32,32,32,32,32,32
        db 106,117,109,112,40,116,44,39,101,110,100,39,41,0,0,0,12,9,0,4,106,117,109,112,0,0,0,0,13,8,9,0
        db 15,9,1,0,12,10,0,3,101,110,100,0,31,7,9,2,19,7,8,7,30,4,2,57,32,32,32,32,32,32,32,32
        db 110,32,43,61,32,49,0,0,11,8,0,0,0,0,0,0,0,0,240,63,1,7,3,8,15,3,7,0,18,0,255,36
        db 30,4,2,58,32,32,32,32,116,97,103,40,116,44,110,41,0,0,0,0,12,8,0,3,116,97,103,0,13,7,8,0
        db 15,8,1,0,15,9,3,0,31,5,8,2,19,5,7,5,30,5,2,59,32,32,32,32,116,97,103,40,116,44,39,101
        db 110,100,39,41,0,0,0,0,12,8,0,3,116,97,103,0,13,7,8,0,15,8,1,0,12,9,0,3,101,110,100,0
        db 31,5,8,2,19,5,7,5,0,0,0,0,12,54,0,5,100,111,95,105,102,0,0,0,14,54,53,0,30,4,2,61
        db 100,101,102,32,100,111,95,116,114,121,40,116,41,58,0,0,16,54,0,185,44,9,0,0,30,4,2,61,100,101,102,32
        db 100,111,95,116,114,121,40,116,41,58,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0
        db 33,1,0,0,12,1,0,6,100,111,95,116,114,121,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,5,2,62
        db 32,32,32,32,105,116,101,109,115,32,61,32,116,46,105,116,101,109,115,0,12,4,0,5,105,116,101,109,115,0,0,0
        db 9,3,1,4,15,2,3,0,30,5,2,63,32,32,32,32,116,32,61,32,103,101,116,95,116,97,103,40,41,0,0,0
        db 12,5,0,7,103,101,116,95,116,97,103,0,13,4,5,0,31,3,0,0,19,3,4,3,15,1,3,0,30,6,2,64
        db 32,32,32,32,115,101,116,106,109,112,40,116,44,39,101,120,99,101,112,116,39,41,0,0,12,5,0,6,115,101,116,106
        db 109,112,0,0,13,4,5,0,15,5,1,0,12,6,0,6,101,120,99,101,112,116,0,0,31,3,5,2,19,3,4,3
        db 30,8,2,65,32,32,32,32,102,114,101,101,95,116,109,112,40,100,111,40,105,116,101,109,115,91,48,93,41,41,32,35
        db 82,69,71,0,12,5,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,4,5,0,12,7,0,2,100,111,0,0
        db 13,6,7,0,11,8,0,0,0,0,0,0,0,0,0,0,9,7,2,8,31,5,7,1,19,5,6,5,31,3,5,1
        db 19,3,4,3,30,5,2,66,32,32,32,32,99,111,100,101,40,83,69,84,74,77,80,44,48,41,0,0,12,5,0,4
        db 99,111,100,101,0,0,0,0,13,4,5,0,12,7,0,6,83,69,84,74,77,80,0,0,13,5,7,0,11,6,0,0
        db 0,0,0,0,0,0,0,0,31,3,5,2,19,3,4,3,30,5,2,67,32,32,32,32,106,117,109,112,40,116,44,39
        db 101,110,100,39,41,0,0,0,12,5,0,4,106,117,109,112,0,0,0,0,13,4,5,0,15,5,1,0,12,6,0,3
        db 101,110,100,0,31,3,5,2,19,3,4,3,30,5,2,68,32,32,32,32,116,97,103,40,116,44,39,101,120,99,101,112
        db 116,39,41,0,12,5,0,3,116,97,103,0,13,4,5,0,15,5,1,0,12,6,0,6,101,120,99,101,112,116,0,0
        db 31,3,5,2,19,3,4,3,30,11,2,69,32,32,32,32,102,114,101,101,95,116,109,112,40,100,111,40,105,116,101,109
        db 115,91,49,93,46,105,116,101,109,115,91,49,93,41,41,32,35,82,69,71,0,0,0,0,12,5,0,8,102,114,101,101
        db 95,116,109,112,0,0,0,0,13,4,5,0,12,7,0,2,100,111,0,0,13,6,7,0,11,8,0,0,0,0,0,0
        db 0,0,240,63,9,7,2,8,12,8,0,5,105,116,101,109,115,0,0,0,9,7,7,8,11,8,0,0,0,0,0,0
        db 0,0,240,63,9,7,7,8,31,5,7,1,19,5,6,5,31,3,5,1,19,3,4,3,30,5,2,70,32,32,32,32
        db 116,97,103,40,116,44,39,101,110,100,39,41,0,0,0,0,12,5,0,3,116,97,103,0,13,4,5,0,15,5,1,0
        db 12,6,0,3,101,110,100,0,31,3,5,2,19,3,4,3,0,0,0,0,12,55,0,6,100,111,95,116,114,121,0,0
        db 14,55,54,0,30,5,2,72,100,101,102,32,100,111,95,114,101,116,117,114,110,40,116,41,58,0,0,0,16,55,0,106
        db 44,8,0,0,30,5,2,72,100,101,102,32,100,111,95,114,101,116,117,114,110,40,116,41,58,0,0,0,12,1,0,14
        db 99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,9,100,111,95,114,101,116,117,114
        db 110,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,30,9,2,73,32,32,32,32,105,102,32,116,46,105,116,101
        db 109,115,58,32,114,32,61,32,100,111,40,116,46,105,116,101,109,115,91,48,93,41,0,0,12,3,0,5,105,116,101,109
        db 115,0,0,0,9,2,1,3,21,2,0,0,18,0,0,16,12,5,0,2,100,111,0,0,13,4,5,0,12,6,0,5
        db 105,116,101,109,115,0,0,0,9,5,1,6,11,6,0,0,0,0,0,0,0,0,0,0,9,5,5,6,31,3,5,1
        db 19,3,4,3,15,2,3,0,18,0,0,18,30,7,2,74,32,32,32,32,101,108,115,101,58,32,114,32,61,32,95,100
        db 111,95,110,111,110,101,40,41,0,0,0,0,12,5,0,8,95,100,111,95,110,111,110,101,0,0,0,0,13,4,5,0
        db 31,3,0,0,19,3,4,3,15,2,3,0,18,0,0,1,30,5,2,75,32,32,32,32,99,111,100,101,40,82,69,84
        db 85,82,78,44,114,41,0,0,12,5,0,4,99,111,100,101,0,0,0,0,13,4,5,0,12,7,0,6,82,69,84,85
        db 82,78,0,0,13,5,7,0,15,6,2,0,31,3,5,2,19,3,4,3,30,4,2,76,32,32,32,32,102,114,101,101
        db 95,116,109,112,40,114,41,0,12,5,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,4,5,0,15,5,2,0
        db 31,3,5,1,19,3,4,3,30,3,2,77,32,32,32,32,114,101,116,117,114,110,0,0,28,3,0,0,20,3,0,0
        db 0,0,0,0,12,56,0,9,100,111,95,114,101,116,117,114,110,0,0,0,14,56,55,0,30,5,2,78,100,101,102,32
        db 100,111,95,114,97,105,115,101,40,116,41,58,0,0,0,0,16,56,0,106,44,8,0,0,30,5,2,78,100,101,102,32
        db 100,111,95,114,97,105,115,101,40,116,41,58,0,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46
        db 112,121,0,0,33,1,0,0,12,1,0,8,100,111,95,114,97,105,115,101,0,0,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,30,9,2,79,32,32,32,32,105,102,32,116,46,105,116,101,109,115,58,32,114,32,61,32,100,111,40,116
        db 46,105,116,101,109,115,91,48,93,41,0,0,12,3,0,5,105,116,101,109,115,0,0,0,9,2,1,3,21,2,0,0
        db 18,0,0,16,12,5,0,2,100,111,0,0,13,4,5,0,12,6,0,5,105,116,101,109,115,0,0,0,9,5,1,6
        db 11,6,0,0,0,0,0,0,0,0,0,0,9,5,5,6,31,3,5,1,19,3,4,3,15,2,3,0,18,0,0,18
        db 30,7,2,80,32,32,32,32,101,108,115,101,58,32,114,32,61,32,95,100,111,95,110,111,110,101,40,41,0,0,0,0
        db 12,5,0,8,95,100,111,95,110,111,110,101,0,0,0,0,13,4,5,0,31,3,0,0,19,3,4,3,15,2,3,0
        db 18,0,0,1,30,5,2,81,32,32,32,32,99,111,100,101,40,82,65,73,83,69,44,114,41,0,0,0,12,5,0,4
        db 99,111,100,101,0,0,0,0,13,4,5,0,12,7,0,5,82,65,73,83,69,0,0,0,13,5,7,0,15,6,2,0
        db 31,3,5,2,19,3,4,3,30,4,2,82,32,32,32,32,102,114,101,101,95,116,109,112,40,114,41,0,12,5,0,8
        db 102,114,101,101,95,116,109,112,0,0,0,0,13,4,5,0,15,5,2,0,31,3,5,1,19,3,4,3,30,3,2,83
        db 32,32,32,32,114,101,116,117,114,110,0,0,28,3,0,0,20,3,0,0,0,0,0,0,12,57,0,8,100,111,95,114
        db 97,105,115,101,0,0,0,0,14,57,56,0,30,6,2,85,100,101,102,32,100,111,95,115,116,97,116,101,109,101,110,116
        db 115,40,116,41,58,0,0,0,16,57,0,58,44,10,0,0,30,6,2,85,100,101,102,32,100,111,95,115,116,97,116,101
        db 109,101,110,116,115,40,116,41,58,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0
        db 33,1,0,0,12,1,0,13,100,111,95,115,116,97,116,101,109,101,110,116,115,0,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,30,10,2,86,32,32,32,32,102,111,114,32,116,116,32,105,110,32,116,46,105,116,101,109,115,58,32,102
        db 114,101,101,95,116,109,112,40,100,111,40,116,116,41,41,0,12,4,0,5,105,116,101,109,115,0,0,0,9,3,1,4
        db 11,4,0,0,0,0,0,0,0,0,0,0,42,2,3,4,18,0,0,15,12,7,0,8,102,114,101,101,95,116,109,112
        db 0,0,0,0,13,6,7,0,12,9,0,2,100,111,0,0,13,8,9,0,15,9,2,0,31,7,9,1,19,7,8,7
        db 31,5,7,1,19,5,6,5,18,0,255,241,0,0,0,0,12,58,0,13,100,111,95,115,116,97,116,101,109,101,110,116
        db 115,0,0,0,14,58,57,0,30,6,2,88,100,101,102,32,100,111,95,108,105,115,116,40,116,44,114,61,78,111,110,101
        db 41,58,0,0,16,58,0,70,44,9,0,0,30,6,2,88,100,101,102,32,100,111,95,108,105,115,116,40,116,44,114,61
        db 78,111,110,101,41,58,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0
        db 12,1,0,7,100,111,95,108,105,115,116,0,34,1,0,0,28,2,0,0,9,1,0,2,28,2,0,0,28,3,0,0
        db 32,2,0,3,30,5,2,89,32,32,32,32,114,32,61,32,103,101,116,95,116,109,112,40,114,41,0,0,12,5,0,7
        db 103,101,116,95,116,109,112,0,13,4,5,0,15,5,2,0,31,3,5,1,19,3,4,3,15,2,3,0,30,8,2,90
        db 32,32,32,32,109,97,110,97,103,101,95,115,101,113,40,76,73,83,84,44,114,44,116,46,105,116,101,109,115,41,0,0
        db 12,5,0,10,109,97,110,97,103,101,95,115,101,113,0,0,13,4,5,0,12,8,0,4,76,73,83,84,0,0,0,0
        db 13,5,8,0,15,6,2,0,12,8,0,5,105,116,101,109,115,0,0,0,9,7,1,8,31,3,5,3,19,3,4,3
        db 30,4,2,91,32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0,20,2,0,0,0,0,0,0,12,59,0,7
        db 100,111,95,108,105,115,116,0,14,59,58,0,30,6,2,93,100,101,102,32,100,111,95,100,105,99,116,40,116,44,114,61
        db 78,111,110,101,41,58,0,0,16,59,0,70,44,9,0,0,30,6,2,93,100,101,102,32,100,111,95,100,105,99,116,40
        db 116,44,114,61,78,111,110,101,41,58,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0
        db 33,1,0,0,12,1,0,7,100,111,95,100,105,99,116,0,34,1,0,0,28,2,0,0,9,1,0,2,28,2,0,0
        db 28,3,0,0,32,2,0,3,30,5,2,94,32,32,32,32,114,32,61,32,103,101,116,95,116,109,112,40,114,41,0,0
        db 12,5,0,7,103,101,116,95,116,109,112,0,13,4,5,0,15,5,2,0,31,3,5,1,19,3,4,3,15,2,3,0
        db 30,8,2,95,32,32,32,32,109,97,110,97,103,101,95,115,101,113,40,68,73,67,84,44,114,44,116,46,105,116,101,109
        db 115,41,0,0,12,5,0,10,109,97,110,97,103,101,95,115,101,113,0,0,13,4,5,0,12,8,0,4,68,73,67,84
        db 0,0,0,0,13,5,8,0,15,6,2,0,12,8,0,5,105,116,101,109,115,0,0,0,9,7,1,8,31,3,5,3
        db 19,3,4,3,30,4,2,96,32,32,32,32,114,101,116,117,114,110,32,114,0,0,0,0,20,2,0,0,0,0,0,0
        db 12,60,0,7,100,111,95,100,105,99,116,0,14,60,59,0,30,6,2,98,100,101,102,32,100,111,95,103,101,116,40,116
        db 44,114,61,78,111,110,101,41,58,0,0,0,16,60,0,67,44,11,0,0,30,6,2,98,100,101,102,32,100,111,95,103
        db 101,116,40,116,44,114,61,78,111,110,101,41,58,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46
        db 112,121,0,0,33,1,0,0,12,1,0,6,100,111,95,103,101,116,0,0,34,1,0,0,28,2,0,0,9,1,0,2
        db 28,2,0,0,28,3,0,0,32,2,0,3,30,5,2,99,32,32,32,32,105,116,101,109,115,32,61,32,116,46,105,116
        db 101,109,115,0,12,5,0,5,105,116,101,109,115,0,0,0,9,4,1,5,15,3,4,0,30,11,2,100,32,32,32,32
        db 114,101,116,117,114,110,32,105,110,102,105,120,40,71,69,84,44,105,116,101,109,115,91,48,93,44,105,116,101,109,115,91
        db 49,93,44,114,41,0,0,0,12,6,0,5,105,110,102,105,120,0,0,0,13,5,6,0,12,10,0,3,71,69,84,0
        db 13,6,10,0,11,10,0,0,0,0,0,0,0,0,0,0,9,7,3,10,11,10,0,0,0,0,0,0,0,0,240,63
        db 9,8,3,10,15,9,2,0,31,4,6,4,19,4,5,4,20,4,0,0,0,0,0,0,12,61,0,6,100,111,95,103
        db 101,116,0,0,14,61,60,0,30,11,2,102,100,101,102,32,100,111,95,98,114,101,97,107,40,116,41,58,32,106,117,109
        db 112,40,68,46,116,115,116,97,99,107,91,45,49,93,44,39,98,114,101,97,107,39,41,0,16,61,0,48,44,7,0,0
        db 30,11,2,102,100,101,102,32,100,111,95,98,114,101,97,107,40,116,41,58,32,106,117,109,112,40,68,46,116,115,116,97
        db 99,107,91,45,49,93,44,39,98,114,101,97,107,39,41,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46
        db 112,121,0,0,33,1,0,0,12,1,0,8,100,111,95,98,114,101,97,107,0,0,0,0,34,1,0,0,28,2,0,0
        db 9,1,0,2,12,4,0,4,106,117,109,112,0,0,0,0,13,3,4,0,12,6,0,1,68,0,0,0,13,4,6,0
        db 12,6,0,6,116,115,116,97,99,107,0,0,9,4,4,6,11,6,0,0,0,0,0,0,0,0,240,191,9,4,4,6
        db 12,5,0,5,98,114,101,97,107,0,0,0,31,2,4,2,19,2,3,2,0,0,0,0,12,62,0,8,100,111,95,98
        db 114,101,97,107,0,0,0,0,14,62,61,0,30,13,2,103,100,101,102,32,100,111,95,99,111,110,116,105,110,117,101,40
        db 116,41,58,32,106,117,109,112,40,68,46,116,115,116,97,99,107,91,45,49,93,44,39,99,111,110,116,105,110,117,101,39
        db 41,0,0,0,16,62,0,51,44,7,0,0,30,13,2,103,100,101,102,32,100,111,95,99,111,110,116,105,110,117,101,40
        db 116,41,58,32,106,117,109,112,40,68,46,116,115,116,97,99,107,91,45,49,93,44,39,99,111,110,116,105,110,117,101,39
        db 41,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,11
        db 100,111,95,99,111,110,116,105,110,117,101,0,34,1,0,0,28,2,0,0,9,1,0,2,12,4,0,4,106,117,109,112
        db 0,0,0,0,13,3,4,0,12,6,0,1,68,0,0,0,13,4,6,0,12,6,0,6,116,115,116,97,99,107,0,0
        db 9,4,4,6,11,6,0,0,0,0,0,0,0,0,240,191,9,4,4,6,12,5,0,8,99,111,110,116,105,110,117,101
        db 0,0,0,0,31,2,4,2,19,2,3,2,0,0,0,0,12,63,0,11,100,111,95,99,111,110,116,105,110,117,101,0
        db 14,63,62,0,30,7,2,104,100,101,102,32,100,111,95,112,97,115,115,40,116,41,58,32,99,111,100,101,40,80,65,83
        db 83,41,0,0,16,63,0,33,44,6,0,0,30,7,2,104,100,101,102,32,100,111,95,112,97,115,115,40,116,41,58,32
        db 99,111,100,101,40,80,65,83,83,41,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0
        db 33,1,0,0,12,1,0,7,100,111,95,112,97,115,115,0,34,1,0,0,28,2,0,0,9,1,0,2,12,4,0,4
        db 99,111,100,101,0,0,0,0,13,3,4,0,12,5,0,4,80,65,83,83,0,0,0,0,13,4,5,0,31,2,4,1
        db 19,2,3,2,0,0,0,0,12,64,0,7,100,111,95,112,97,115,115,0,14,64,63,0,30,6,2,106,100,101,102,32
        db 100,111,95,105,110,102,111,40,110,97,109,101,61,39,63,39,41,58,0,0,16,64,0,127,44,11,0,0,30,6,2,106
        db 100,101,102,32,100,111,95,105,110,102,111,40,110,97,109,101,61,39,63,39,41,58,0,0,12,1,0,14,99,111,114,101
        db 47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,7,100,111,95,105,110,102,111,0,34,1,0,0
        db 12,1,0,1,63,0,0,0,28,2,0,0,32,1,0,2,30,8,2,107,32,32,32,32,105,102,32,39,45,110,111,112
        db 111,115,39,32,105,110,32,65,82,71,86,58,32,114,101,116,117,114,110,0,12,3,0,4,65,82,71,86,0,0,0,0
        db 13,2,3,0,12,3,0,6,45,110,111,112,111,115,0,0,36,2,2,3,21,2,0,0,18,0,0,4,28,2,0,0
        db 20,2,0,0,18,0,0,1,30,12,2,108,32,32,32,32,99,111,100,101,40,70,73,76,69,44,102,114,101,101,95,116
        db 109,112,40,95,100,111,95,115,116,114,105,110,103,40,68,46,102,110,97,109,101,41,41,41,0,0,0,0,12,4,0,4
        db 99,111,100,101,0,0,0,0,13,3,4,0,12,6,0,4,70,73,76,69,0,0,0,0,13,4,6,0,12,7,0,8
        db 102,114,101,101,95,116,109,112,0,0,0,0,13,6,7,0,12,9,0,10,95,100,111,95,115,116,114,105,110,103,0,0
        db 13,8,9,0,12,10,0,1,68,0,0,0,13,9,10,0,12,10,0,5,102,110,97,109,101,0,0,0,9,9,9,10
        db 31,7,9,1,19,7,8,7,31,5,7,1,19,5,6,5,31,2,4,2,19,2,3,2,30,11,2,109,32,32,32,32
        db 99,111,100,101,40,78,65,77,69,44,102,114,101,101,95,116,109,112,40,95,100,111,95,115,116,114,105,110,103,40,110,97
        db 109,101,41,41,41,0,0,0,12,4,0,4,99,111,100,101,0,0,0,0,13,3,4,0,12,6,0,4,78,65,77,69
        db 0,0,0,0,13,4,6,0,12,7,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,6,7,0,12,9,0,10
        db 95,100,111,95,115,116,114,105,110,103,0,0,13,8,9,0,15,9,1,0,31,7,9,1,19,7,8,7,31,5,7,1
        db 19,5,6,5,31,2,4,2,19,2,3,2,0,0,0,0,12,65,0,7,100,111,95,105,110,102,111,0,14,65,64,0
        db 30,5,2,110,100,101,102,32,100,111,95,109,111,100,117,108,101,40,116,41,58,0,0,0,16,65,0,63,44,8,0,0
        db 30,5,2,110,100,101,102,32,100,111,95,109,111,100,117,108,101,40,116,41,58,0,0,0,12,1,0,14,99,111,114,101
        db 47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,9,100,111,95,109,111,100,117,108,101,0,0,0
        db 34,1,0,0,28,2,0,0,9,1,0,2,30,4,2,111,32,32,32,32,100,111,95,105,110,102,111,40,41,0,0,0
        db 12,4,0,7,100,111,95,105,110,102,111,0,13,3,4,0,31,2,0,0,19,2,3,2,30,9,2,112,32,32,32,32
        db 102,114,101,101,95,116,109,112,40,100,111,40,116,46,105,116,101,109,115,91,48,93,41,41,32,35,82,69,71,0,0,0
        db 12,4,0,8,102,114,101,101,95,116,109,112,0,0,0,0,13,3,4,0,12,6,0,2,100,111,0,0,13,5,6,0
        db 12,7,0,5,105,116,101,109,115,0,0,0,9,6,1,7,11,7,0,0,0,0,0,0,0,0,0,0,9,6,6,7
        db 31,4,6,1,19,4,5,4,31,2,4,1,19,2,3,2,0,0,0,0,12,66,0,9,100,111,95,109,111,100,117,108
        db 101,0,0,0,14,66,65,0,30,9,2,113,100,101,102,32,100,111,95,114,101,103,40,116,44,114,61,78,111,110,101,41
        db 58,32,114,101,116,117,114,110,32,116,46,118,97,108,0,0,16,66,0,32,44,5,0,0,30,9,2,113,100,101,102,32
        db 100,111,95,114,101,103,40,116,44,114,61,78,111,110,101,41,58,32,114,101,116,117,114,110,32,116,46,118,97,108,0,0
        db 12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0,12,1,0,6,100,111,95,114
        db 101,103,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,2,0,0,28,3,0,0,32,2,0,3,12,4,0,3
        db 118,97,108,0,9,3,1,4,20,3,0,0,0,0,0,0,12,67,0,6,100,111,95,114,101,103,0,0,14,67,66,0
        db 30,3,2,115,102,109,97,112,32,61,32,123,0,0,0,0,12,67,0,4,102,109,97,112,0,0,0,0,30,16,2,116
        db 32,32,32,32,39,109,111,100,117,108,101,39,58,100,111,95,109,111,100,117,108,101,44,39,115,116,97,116,101,109,101,110
        db 116,115,39,58,100,111,95,115,116,97,116,101,109,101,110,116,115,44,39,100,101,102,39,58,100,111,95,100,101,102,44,0
        db 12,69,0,6,109,111,100,117,108,101,0,0,12,103,0,9,100,111,95,109,111,100,117,108,101,0,0,0,13,70,103,0
        db 12,71,0,10,115,116,97,116,101,109,101,110,116,115,0,0,12,103,0,13,100,111,95,115,116,97,116,101,109,101,110,116
        db 115,0,0,0,13,72,103,0,12,73,0,3,100,101,102,0,12,103,0,6,100,111,95,100,101,102,0,0,13,74,103,0
        db 30,13,2,117,32,32,32,32,39,114,101,116,117,114,110,39,58,100,111,95,114,101,116,117,114,110,44,39,119,104,105,108
        db 101,39,58,100,111,95,119,104,105,108,101,44,39,105,102,39,58,100,111,95,105,102,44,0,12,75,0,6,114,101,116,117
        db 114,110,0,0,12,103,0,9,100,111,95,114,101,116,117,114,110,0,0,0,13,76,103,0,12,77,0,5,119,104,105,108
        db 101,0,0,0,12,103,0,8,100,111,95,119,104,105,108,101,0,0,0,0,13,78,103,0,12,79,0,2,105,102,0,0
        db 12,103,0,5,100,111,95,105,102,0,0,0,13,80,103,0,30,19,2,118,32,32,32,32,39,98,114,101,97,107,39,58
        db 100,111,95,98,114,101,97,107,44,39,112,97,115,115,39,58,100,111,95,112,97,115,115,44,39,99,111,110,116,105,110,117
        db 101,39,58,100,111,95,99,111,110,116,105,110,117,101,44,39,102,111,114,39,58,100,111,95,102,111,114,44,0,0,0,0
        db 12,81,0,5,98,114,101,97,107,0,0,0,12,103,0,8,100,111,95,98,114,101,97,107,0,0,0,0,13,82,103,0
        db 12,83,0,4,112,97,115,115,0,0,0,0,12,103,0,7,100,111,95,112,97,115,115,0,13,84,103,0,12,85,0,8
        db 99,111,110,116,105,110,117,101,0,0,0,0,12,103,0,11,100,111,95,99,111,110,116,105,110,117,101,0,13,86,103,0
        db 12,87,0,3,102,111,114,0,12,103,0,6,100,111,95,102,111,114,0,0,13,88,103,0,30,18,2,119,32,32,32,32
        db 39,99,108,97,115,115,39,58,100,111,95,99,108,97,115,115,44,39,114,97,105,115,101,39,58,100,111,95,114,97,105,115
        db 101,44,39,116,114,121,39,58,100,111,95,116,114,121,44,39,105,109,112,111,114,116,39,58,100,111,95,105,109,112,111,114
        db 116,44,0,0,12,89,0,5,99,108,97,115,115,0,0,0,12,103,0,8,100,111,95,99,108,97,115,115,0,0,0,0
        db 13,90,103,0,12,91,0,5,114,97,105,115,101,0,0,0,12,103,0,8,100,111,95,114,97,105,115,101,0,0,0,0
        db 13,92,103,0,12,93,0,3,116,114,121,0,12,103,0,6,100,111,95,116,114,121,0,0,13,94,103,0,12,95,0,6
        db 105,109,112,111,114,116,0,0,12,103,0,9,100,111,95,105,109,112,111,114,116,0,0,0,13,96,103,0,30,14,2,120
        db 32,32,32,32,39,103,108,111,98,97,108,115,39,58,100,111,95,103,108,111,98,97,108,115,44,39,100,101,108,39,58,100
        db 111,95,100,101,108,44,39,102,114,111,109,39,58,100,111,95,102,114,111,109,44,0,0,0,12,97,0,7,103,108,111,98
        db 97,108,115,0,12,103,0,10,100,111,95,103,108,111,98,97,108,115,0,0,13,98,103,0,12,99,0,3,100,101,108,0
        db 12,103,0,6,100,111,95,100,101,108,0,0,13,100,103,0,12,101,0,4,102,114,111,109,0,0,0,0,12,103,0,7
        db 100,111,95,102,114,111,109,0,13,102,103,0,26,68,69,34,14,67,68,0,30,3,2,122,114,109,97,112,32,61,32,123
        db 0,0,0,0,12,67,0,4,114,109,97,112,0,0,0,0,30,18,2,123,32,32,32,32,39,108,105,115,116,39,58,100
        db 111,95,108,105,115,116,44,32,39,116,117,112,108,101,39,58,100,111,95,108,105,115,116,44,32,39,100,105,99,116,39,58
        db 100,111,95,100,105,99,116,44,32,39,115,108,105,99,101,39,58,100,111,95,108,105,115,116,44,0,0,0,12,69,0,4
        db 108,105,115,116,0,0,0,0,12,93,0,7,100,111,95,108,105,115,116,0,13,70,93,0,12,71,0,5,116,117,112,108
        db 101,0,0,0,12,93,0,7,100,111,95,108,105,115,116,0,13,72,93,0,12,73,0,4,100,105,99,116,0,0,0,0
        db 12,93,0,7,100,111,95,100,105,99,116,0,13,74,93,0,12,75,0,5,115,108,105,99,101,0,0,0,12,93,0,7
        db 100,111,95,108,105,115,116,0,13,76,93,0,30,19,2,124,32,32,32,32,39,99,111,109,112,39,58,100,111,95,99,111
        db 109,112,44,32,39,110,97,109,101,39,58,100,111,95,110,97,109,101,44,39,115,121,109,98,111,108,39,58,100,111,95,115
        db 121,109,98,111,108,44,39,110,117,109,98,101,114,39,58,100,111,95,110,117,109,98,101,114,44,0,0,0,12,77,0,4
        db 99,111,109,112,0,0,0,0,12,93,0,7,100,111,95,99,111,109,112,0,13,78,93,0,12,79,0,4,110,97,109,101
        db 0,0,0,0,12,93,0,7,100,111,95,110,97,109,101,0,13,80,93,0,12,81,0,6,115,121,109,98,111,108,0,0
        db 12,93,0,9,100,111,95,115,121,109,98,111,108,0,0,0,13,82,93,0,12,83,0,6,110,117,109,98,101,114,0,0
        db 12,93,0,9,100,111,95,110,117,109,98,101,114,0,0,0,13,84,93,0,30,17,2,125,32,32,32,32,39,115,116,114
        db 105,110,103,39,58,100,111,95,115,116,114,105,110,103,44,39,103,101,116,39,58,100,111,95,103,101,116,44,32,39,99,97
        db 108,108,39,58,100,111,95,99,97,108,108,44,32,39,114,101,103,39,58,100,111,95,114,101,103,44,0,0,12,85,0,6
        db 115,116,114,105,110,103,0,0,12,93,0,9,100,111,95,115,116,114,105,110,103,0,0,0,13,86,93,0,12,87,0,3
        db 103,101,116,0,12,93,0,6,100,111,95,103,101,116,0,0,13,88,93,0,12,89,0,4,99,97,108,108,0,0,0,0
        db 12,93,0,7,100,111,95,99,97,108,108,0,13,90,93,0,12,91,0,3,114,101,103,0,12,93,0,6,100,111,95,114
        db 101,103,0,0,13,92,93,0,26,68,69,24,14,67,68,0,30,5,2,128,100,101,102,32,100,111,40,116,44,114,61,78
        db 111,110,101,41,58,0,0,0,16,67,0,198,44,9,0,0,30,5,2,128,100,101,102,32,100,111,40,116,44,114,61,78
        db 111,110,101,41,58,0,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0,33,1,0,0
        db 12,1,0,2,100,111,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,2,0,0,28,3,0,0,32,2,0,3
        db 30,7,2,129,32,32,32,32,105,102,32,116,46,112,111,115,58,32,115,101,116,112,111,115,40,116,46,112,111,115,41,0
        db 12,4,0,3,112,111,115,0,9,3,1,4,21,3,0,0,18,0,0,11,12,5,0,6,115,101,116,112,111,115,0,0
        db 13,4,5,0,12,6,0,3,112,111,115,0,9,5,1,6,31,3,5,1,19,3,4,3,18,0,0,1,30,3,2,130
        db 32,32,32,32,116,114,121,58,0,0,0,0,38,0,0,70,30,7,2,131,32,32,32,32,32,32,32,32,105,102,32,116
        db 46,116,121,112,101,32,105,110,32,114,109,97,112,58,0,0,12,4,0,4,114,109,97,112,0,0,0,0,13,3,4,0
        db 12,5,0,4,116,121,112,101,0,0,0,0,9,4,1,5,36,3,3,4,21,3,0,0,18,0,0,27,30,10,2,132
        db 32,32,32,32,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,114,109,97,112,91,116,46,116,121,112,101,93,40
        db 116,44,114,41,0,0,0,0,12,5,0,4,114,109,97,112,0,0,0,0,13,4,5,0,12,6,0,4,116,121,112,101
        db 0,0,0,0,9,5,1,6,9,4,4,5,15,5,1,0,15,6,2,0,31,3,5,2,19,3,4,3,20,3,0,0
        db 18,0,0,1,30,8,2,134,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,102,109,97,112,91,116,46,116,121
        db 112,101,93,40,116,41,0,0,12,5,0,4,102,109,97,112,0,0,0,0,13,4,5,0,12,6,0,4,116,121,112,101
        db 0,0,0,0,9,5,1,6,9,4,4,5,15,5,1,0,31,3,5,1,19,3,4,3,20,3,0,0,38,0,0,0
        db 18,0,0,79,30,3,2,135,32,32,32,32,101,120,99,101,112,116,58,0,30,7,2,136,32,32,32,32,32,32,32,32
        db 105,102,32,68,46,101,114,114,111,114,58,32,114,97,105,115,101,0,0,0,12,4,0,1,68,0,0,0,13,3,4,0
        db 12,4,0,5,101,114,114,111,114,0,0,0,9,3,3,4,21,3,0,0,18,0,0,4,28,3,0,0,37,3,0,0
        db 18,0,0,1,30,6,2,137,32,32,32,32,32,32,32,32,68,46,101,114,114,111,114,32,61,32,84,114,117,101,0,0
        db 12,4,0,1,68,0,0,0,13,3,4,0,11,4,0,0,0,0,0,0,0,0,240,63,12,5,0,5,101,114,114,111
        db 114,0,0,0,10,3,5,4,30,12,2,138,32,32,32,32,32,32,32,32,116,111,107,101,110,105,122,101,46,117,95,101
        db 114,114,111,114,40,39,101,110,99,111,100,101,39,44,68,46,99,111,100,101,44,116,46,112,111,115,41,0,12,5,0,8
        db 116,111,107,101,110,105,122,101,0,0,0,0,13,4,5,0,12,5,0,7,117,95,101,114,114,111,114,0,9,4,4,5
        db 12,5,0,6,101,110,99,111,100,101,0,0,12,8,0,1,68,0,0,0,13,6,8,0,12,8,0,4,99,111,100,101
        db 0,0,0,0,9,6,6,8,12,8,0,3,112,111,115,0,9,7,1,8,31,3,5,3,19,3,4,3,0,0,0,0
        db 12,68,0,2,100,111,0,0,14,68,67,0,30,6,2,140,100,101,102,32,101,110,99,111,100,101,40,102,110,97,109,101
        db 44,115,44,116,41,58,0,0,16,68,0,192,44,12,0,0,30,6,2,140,100,101,102,32,101,110,99,111,100,101,40,102
        db 110,97,109,101,44,115,44,116,41,58,0,0,12,1,0,14,99,111,114,101,47,101,110,99,111,100,101,46,112,121,0,0
        db 33,1,0,0,12,1,0,6,101,110,99,111,100,101,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0
        db 9,2,0,3,28,4,0,0,9,3,0,4,30,11,2,141,32,32,32,32,116,32,61,32,84,111,107,101,110,40,40,49
        db 44,49,41,44,39,109,111,100,117,108,101,39,44,39,109,111,100,117,108,101,39,44,91,116,93,41,0,0,12,6,0,5
        db 84,111,107,101,110,0,0,0,13,5,6,0,11,10,0,0,0,0,0,0,0,0,240,63,11,11,0,0,0,0,0,0
        db 0,0,240,63,27,6,10,2,12,7,0,6,109,111,100,117,108,101,0,0,12,8,0,6,109,111,100,117,108,101,0,0
        db 15,10,3,0,27,9,10,1,31,4,6,4,19,4,5,4,15,3,4,0,30,4,2,142,32,32,32,32,103,108,111,98
        db 97,108,32,68,0,0,0,0,30,7,2,143,32,32,32,32,115,32,61,32,116,111,107,101,110,105,122,101,46,99,108,101
        db 97,110,40,115,41,0,0,0,12,6,0,8,116,111,107,101,110,105,122,101,0,0,0,0,13,5,6,0,12,6,0,5
        db 99,108,101,97,110,0,0,0,9,5,5,6,15,6,2,0,31,4,6,1,19,4,5,4,15,2,4,0,30,6,2,144
        db 32,32,32,32,68,32,61,32,68,83,116,97,116,101,40,115,44,102,110,97,109,101,41,0,12,4,0,1,68,0,0,0
        db 12,7,0,6,68,83,116,97,116,101,0,0,13,6,7,0,15,7,2,0,15,8,1,0,31,5,7,2,19,5,6,5
        db 14,4,5,0,30,5,2,145,32,32,32,32,68,46,98,101,103,105,110,40,84,114,117,101,41,0,0,0,12,6,0,1
        db 68,0,0,0,13,5,6,0,12,6,0,5,98,101,103,105,110,0,0,0,9,5,5,6,11,6,0,0,0,0,0,0
        db 0,0,240,63,31,4,6,1,19,4,5,4,30,3,2,146,32,32,32,32,100,111,40,116,41,0,0,0,12,6,0,2
        db 100,111,0,0,13,5,6,0,15,6,3,0,31,4,6,1,19,4,5,4,30,3,2,147,32,32,32,32,68,46,101,110
        db 100,40,41,0,12,6,0,1,68,0,0,0,13,5,6,0,12,6,0,3,101,110,100,0,9,5,5,6,31,4,0,0
        db 19,4,5,4,30,4,2,148,32,32,32,32,109,97,112,95,116,97,103,115,40,41,0,0,12,6,0,8,109,97,112,95
        db 116,97,103,115,0,0,0,0,13,5,6,0,31,4,0,0,19,4,5,4,30,7,2,149,32,32,32,32,111,117,116,32
        db 61,32,68,46,111,117,116,59,32,68,32,61,32,78,111,110,101,0,0,0,12,6,0,1,68,0,0,0,13,5,6,0
        db 12,6,0,3,111,117,116,0,9,5,5,6,15,4,5,0,12,5,0,1,68,0,0,0,28,6,0,0,14,5,6,0
        db 30,6,2,150,32,32,32,32,114,101,116,117,114,110,32,39,39,46,106,111,105,110,40,111,117,116,41,0,12,6,0,0
        db 0,0,0,0,12,7,0,4,106,111,105,110,0,0,0,0,9,6,6,7,15,7,4,0,31,5,7,1,19,5,6,5
        db 20,5,0,0,0,0,0,0,12,69,0,6,101,110,99,111,100,101,0,0,14,69,68,0,0,0,0,0
align 8
tp_py2bc:
        db 44,11,0,0,30,3,0,1,105,109,112,111,114,116,32,115,121,115,0,0,12,0,0,13,99,111,114,101,47,112,121,50
        db 98,99,46,112,121,0,0,0,33,0,0,0,12,0,0,1,63,0,0,0,34,0,0,0,12,2,0,6,105,109,112,111
        db 114,116,0,0,13,1,2,0,12,2,0,3,115,121,115,0,31,0,2,1,19,0,1,0,12,1,0,3,115,121,115,0
        db 14,1,0,0,30,8,0,2,105,102,32,110,111,116,32,34,116,105,110,121,112,121,34,32,105,110,32,115,121,115,46,118
        db 101,114,115,105,111,110,58,0,12,2,0,3,115,121,115,0,13,1,2,0,12,2,0,7,118,101,114,115,105,111,110,0
        db 9,1,1,2,12,2,0,6,116,105,110,121,112,121,0,0,36,1,1,2,47,0,1,0,21,0,0,0,18,0,0,30
        db 30,6,0,3,32,32,32,32,102,114,111,109,32,98,111,111,116,32,105,109,112,111,114,116,32,42,0,0,12,2,0,6
        db 105,109,112,111,114,116,0,0,13,1,2,0,12,2,0,4,98,111,111,116,0,0,0,0,31,0,2,1,19,0,1,0
        db 12,3,0,5,109,101,114,103,101,0,0,0,13,2,3,0,12,5,0,8,95,95,100,105,99,116,95,95,0,0,0,0
        db 13,3,5,0,15,4,0,0,31,1,3,2,19,1,2,1,18,0,0,1,30,8,0,5,105,109,112,111,114,116,32,116
        db 111,107,101,110,105,122,101,44,112,97,114,115,101,44,101,110,99,111,100,101,0,0,0,0,12,2,0,6,105,109,112,111
        db 114,116,0,0,13,1,2,0,12,2,0,8,116,111,107,101,110,105,122,101,0,0,0,0,31,0,2,1,19,0,1,0
        db 12,1,0,8,116,111,107,101,110,105,122,101,0,0,0,0,14,1,0,0,12,2,0,6,105,109,112,111,114,116,0,0
        db 13,1,2,0,12,2,0,5,112,97,114,115,101,0,0,0,31,0,2,1,19,0,1,0,12,1,0,5,112,97,114,115
        db 101,0,0,0,14,1,0,0,12,2,0,6,105,109,112,111,114,116,0,0,13,1,2,0,12,2,0,6,101,110,99,111
        db 100,101,0,0,31,0,2,1,19,0,1,0,12,1,0,6,101,110,99,111,100,101,0,0,14,1,0,0,30,6,0,7
        db 100,101,102,32,95,99,111,109,112,105,108,101,40,115,44,102,110,97,109,101,41,58,0,0,16,0,0,101,44,11,0,0
        db 30,6,0,7,100,101,102,32,95,99,111,109,112,105,108,101,40,115,44,102,110,97,109,101,41,58,0,0,12,1,0,13
        db 99,111,114,101,47,112,121,50,98,99,46,112,121,0,0,0,33,1,0,0,12,1,0,8,95,99,111,109,112,105,108,101
        db 0,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0,9,2,0,3,30,9,0,8,32,32,32,32
        db 116,111,107,101,110,115,32,61,32,116,111,107,101,110,105,122,101,46,116,111,107,101,110,105,122,101,40,115,41,0,0,0
        db 12,6,0,8,116,111,107,101,110,105,122,101,0,0,0,0,13,5,6,0,12,6,0,8,116,111,107,101,110,105,122,101
        db 0,0,0,0,9,5,5,6,15,6,1,0,31,4,6,1,19,4,5,4,15,3,4,0,30,8,0,9,32,32,32,32
        db 116,32,61,32,112,97,114,115,101,46,112,97,114,115,101,40,115,44,116,111,107,101,110,115,41,0,0,0,12,7,0,5
        db 112,97,114,115,101,0,0,0,13,6,7,0,12,7,0,5,112,97,114,115,101,0,0,0,9,6,6,7,15,7,1,0
        db 15,8,3,0,31,5,7,2,19,5,6,5,15,4,5,0,30,9,0,10,32,32,32,32,114,32,61,32,101,110,99,111
        db 100,101,46,101,110,99,111,100,101,40,102,110,97,109,101,44,115,44,116,41,0,0,0,0,12,8,0,6,101,110,99,111
        db 100,101,0,0,13,7,8,0,12,8,0,6,101,110,99,111,100,101,0,0,9,7,7,8,15,8,2,0,15,9,1,0
        db 15,10,4,0,31,6,8,3,19,6,7,6,15,5,6,0,30,4,0,11,32,32,32,32,114,101,116,117,114,110,32,114
        db 0,0,0,0,20,5,0,0,0,0,0,0,12,1,0,8,95,99,111,109,112,105,108,101,0,0,0,0,14,1,0,0
        db 30,5,0,13,100,101,102,32,95,105,109,112,111,114,116,40,110,97,109,101,41,58,0,0,16,1,1,33,44,12,0,0
        db 30,5,0,13,100,101,102,32,95,105,109,112,111,114,116,40,110,97,109,101,41,58,0,0,12,1,0,13,99,111,114,101
        db 47,112,121,50,98,99,46,112,121,0,0,0,33,1,0,0,12,1,0,7,95,105,109,112,111,114,116,0,34,1,0,0
        db 28,2,0,0,9,1,0,2,30,6,0,14,32,32,32,32,105,102,32,110,97,109,101,32,105,110,32,77,79,68,85,76
        db 69,83,58,0,12,3,0,7,77,79,68,85,76,69,83,0,13,2,3,0,36,2,2,1,21,2,0,0,18,0,0,17
        db 30,8,0,15,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,77,79,68,85,76,69,83,91,110,97,109,101,93
        db 0,0,0,0,12,3,0,7,77,79,68,85,76,69,83,0,13,2,3,0,9,2,2,1,20,2,0,0,18,0,0,1
        db 30,5,0,16,32,32,32,32,112,121,32,61,32,110,97,109,101,43,34,46,112,121,34,0,12,4,0,3,46,112,121,0
        db 1,3,1,4,15,2,3,0,30,6,0,17,32,32,32,32,116,112,99,32,61,32,110,97,109,101,43,34,46,116,112,99
        db 34,0,0,0,12,5,0,4,46,116,112,99,0,0,0,0,1,4,1,5,15,3,4,0,30,5,0,18,32,32,32,32
        db 105,102,32,101,120,105,115,116,115,40,112,121,41,58,0,0,12,6,0,6,101,120,105,115,116,115,0,0,13,5,6,0
        db 15,6,2,0,31,4,6,1,19,4,5,4,21,4,0,0,18,0,0,97,30,14,0,19,32,32,32,32,32,32,32,32
        db 105,102,32,110,111,116,32,101,120,105,115,116,115,40,116,112,99,41,32,111,114,32,109,116,105,109,101,40,112,121,41,32
        db 62,32,109,116,105,109,101,40,116,112,99,41,58,0,0,0,12,7,0,6,101,120,105,115,116,115,0,0,13,6,7,0
        db 15,7,3,0,31,5,7,1,19,5,6,5,47,4,5,0,46,4,0,0,18,0,0,16,12,6,0,5,109,116,105,109
        db 101,0,0,0,13,5,6,0,15,6,3,0,31,4,6,1,19,4,5,4,12,7,0,5,109,116,105,109,101,0,0,0
        db 13,6,7,0,15,7,2,0,31,5,7,1,19,5,6,5,25,4,4,5,21,4,0,0,18,0,0,54,30,7,0,20
        db 32,32,32,32,32,32,32,32,32,32,32,32,115,32,61,32,108,111,97,100,40,112,121,41,0,0,0,0,12,7,0,4
        db 108,111,97,100,0,0,0,0,13,6,7,0,15,7,2,0,31,5,7,1,19,5,6,5,15,4,5,0,30,9,0,21
        db 32,32,32,32,32,32,32,32,32,32,32,32,99,111,100,101,32,61,32,95,99,111,109,112,105,108,101,40,115,44,112,121
        db 41,0,0,0,12,8,0,8,95,99,111,109,112,105,108,101,0,0,0,0,13,7,8,0,15,8,4,0,15,9,2,0
        db 31,6,8,2,19,6,7,6,15,5,6,0,30,7,0,22,32,32,32,32,32,32,32,32,32,32,32,32,115,97,118,101
        db 40,116,112,99,44,99,111,100,101,41,0,0,12,8,0,4,115,97,118,101,0,0,0,0,13,7,8,0,15,8,3,0
        db 15,9,5,0,31,6,8,2,19,6,7,6,18,0,0,1,18,0,0,1,30,8,0,23,32,32,32,32,105,102,32,110
        db 111,116,32,101,120,105,115,116,115,40,116,112,99,41,58,32,114,97,105,115,101,0,0,0,12,9,0,6,101,120,105,115
        db 116,115,0,0,13,8,9,0,15,9,3,0,31,7,9,1,19,7,8,7,47,6,7,0,21,6,0,0,18,0,0,4
        db 28,6,0,0,37,6,0,0,18,0,0,1,30,6,0,24,32,32,32,32,99,111,100,101,32,61,32,108,111,97,100,40
        db 116,112,99,41,0,0,0,0,12,8,0,4,108,111,97,100,0,0,0,0,13,7,8,0,15,8,3,0,31,6,8,1
        db 19,6,7,6,15,5,6,0,30,11,0,25,32,32,32,32,103,32,61,32,123,39,95,95,110,97,109,101,95,95,39,58
        db 110,97,109,101,44,39,95,95,99,111,100,101,95,95,39,58,99,111,100,101,125,0,0,0,12,8,0,8,95,95,110,97
        db 109,101,95,95,0,0,0,0,15,9,1,0,12,10,0,8,95,95,99,111,100,101,95,95,0,0,0,0,15,11,5,0
        db 26,7,8,4,15,6,7,0,30,6,0,26,32,32,32,32,103,91,39,95,95,100,105,99,116,95,95,39,93,32,61,32
        db 103,0,0,0,12,7,0,8,95,95,100,105,99,116,95,95,0,0,0,0,10,6,7,6,30,6,0,27,32,32,32,32
        db 77,79,68,85,76,69,83,91,110,97,109,101,93,32,61,32,103,0,0,0,12,8,0,7,77,79,68,85,76,69,83,0
        db 13,7,8,0,10,7,1,6,30,5,0,28,32,32,32,32,101,120,101,99,40,99,111,100,101,44,103,41,0,0,0,0
        db 12,9,0,4,101,120,101,99,0,0,0,0,13,8,9,0,15,9,5,0,15,10,6,0,31,7,9,2,19,7,8,7
        db 30,4,0,29,32,32,32,32,114,101,116,117,114,110,32,103,0,0,0,0,20,6,0,0,0,0,0,0,12,2,0,7
        db 95,105,109,112,111,114,116,0,14,2,1,0,30,4,0,32,100,101,102,32,95,105,110,105,116,40,41,58,0,0,0,0
        db 16,2,0,65,44,4,0,0,30,4,0,32,100,101,102,32,95,105,110,105,116,40,41,58,0,0,0,0,12,1,0,13
        db 99,111,114,101,47,112,121,50,98,99,46,112,121,0,0,0,33,1,0,0,12,1,0,5,95,105,110,105,116,0,0,0
        db 34,1,0,0,30,9,0,33,32,32,32,32,66,85,73,76,84,73,78,83,91,39,99,111,109,112,105,108,101,39,93,32
        db 61,32,95,99,111,109,112,105,108,101,0,0,12,2,0,8,66,85,73,76,84,73,78,83,0,0,0,0,13,1,2,0
        db 12,3,0,8,95,99,111,109,112,105,108,101,0,0,0,0,13,2,3,0,12,3,0,7,99,111,109,112,105,108,101,0
        db 10,1,3,2,30,9,0,34,32,32,32,32,66,85,73,76,84,73,78,83,91,39,105,109,112,111,114,116,39,93,32,61
        db 32,95,105,109,112,111,114,116,0,0,0,0,12,2,0,8,66,85,73,76,84,73,78,83,0,0,0,0,13,1,2,0
        db 12,3,0,7,95,105,109,112,111,114,116,0,13,2,3,0,12,3,0,6,105,109,112,111,114,116,0,0,10,1,3,2
        db 0,0,0,0,12,3,0,5,95,105,110,105,116,0,0,0,14,3,2,0,30,8,0,36,100,101,102,32,105,109,112,111
        db 114,116,95,102,110,97,109,101,40,102,110,97,109,101,44,110,97,109,101,41,58,0,0,0,16,3,0,125,44,10,0,0
        db 30,8,0,36,100,101,102,32,105,109,112,111,114,116,95,102,110,97,109,101,40,102,110,97,109,101,44,110,97,109,101,41
        db 58,0,0,0,12,1,0,13,99,111,114,101,47,112,121,50,98,99,46,112,121,0,0,0,33,1,0,0,12,1,0,12
        db 105,109,112,111,114,116,95,102,110,97,109,101,0,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0
        db 9,2,0,3,30,3,0,37,32,32,32,32,103,32,61,32,123,125,0,0,26,4,0,0,15,3,4,0,30,7,0,38
        db 32,32,32,32,103,91,39,95,95,110,97,109,101,95,95,39,93,32,61,32,110,97,109,101,0,0,0,0,12,4,0,8
        db 95,95,110,97,109,101,95,95,0,0,0,0,10,3,4,2,30,6,0,39,32,32,32,32,77,79,68,85,76,69,83,91
        db 110,97,109,101,93,32,61,32,103,0,0,0,12,5,0,7,77,79,68,85,76,69,83,0,13,4,5,0,10,4,2,3
        db 30,5,0,40,32,32,32,32,115,32,61,32,108,111,97,100,40,102,110,97,109,101,41,0,12,7,0,4,108,111,97,100
        db 0,0,0,0,13,6,7,0,15,7,1,0,31,5,7,1,19,5,6,5,15,4,5,0,30,8,0,41,32,32,32,32
        db 99,111,100,101,32,61,32,95,99,111,109,112,105,108,101,40,115,44,102,110,97,109,101,41,0,0,0,0,12,8,0,8
        db 95,99,111,109,112,105,108,101,0,0,0,0,13,7,8,0,15,8,4,0,15,9,1,0,31,6,8,2,19,6,7,6
        db 15,5,6,0,30,7,0,42,32,32,32,32,103,91,39,95,95,99,111,100,101,95,95,39,93,32,61,32,99,111,100,101
        db 0,0,0,0,12,6,0,8,95,95,99,111,100,101,95,95,0,0,0,0,10,3,6,5,30,5,0,43,32,32,32,32
        db 101,120,101,99,40,99,111,100,101,44,103,41,0,0,0,0,12,8,0,4,101,120,101,99,0,0,0,0,13,7,8,0
        db 15,8,5,0,15,9,3,0,31,6,8,2,19,6,7,6,30,4,0,44,32,32,32,32,114,101,116,117,114,110,32,103
        db 0,0,0,0,20,3,0,0,0,0,0,0,12,4,0,12,105,109,112,111,114,116,95,102,110,97,109,101,0,0,0,0
        db 14,4,3,0,30,4,0,46,100,101,102,32,116,105,110,121,112,121,40,41,58,0,0,0,16,4,0,51,44,6,0,0
        db 30,4,0,46,100,101,102,32,116,105,110,121,112,121,40,41,58,0,0,0,12,1,0,13,99,111,114,101,47,112,121,50
        db 98,99,46,112,121,0,0,0,33,1,0,0,12,1,0,6,116,105,110,121,112,121,0,0,34,1,0,0,30,11,0,47
        db 32,32,32,32,114,101,116,117,114,110,32,105,109,112,111,114,116,95,102,110,97,109,101,40,65,82,71,86,91,48,93,44
        db 39,95,95,109,97,105,110,95,95,39,41,0,12,3,0,12,105,109,112,111,114,116,95,102,110,97,109,101,0,0,0,0
        db 13,2,3,0,12,5,0,4,65,82,71,86,0,0,0,0,13,3,5,0,11,5,0,0,0,0,0,0,0,0,0,0
        db 9,3,3,5,12,4,0,8,95,95,109,97,105,110,95,95,0,0,0,0,31,1,3,2,19,1,2,1,20,1,0,0
        db 0,0,0,0,12,5,0,6,116,105,110,121,112,121,0,0,14,5,4,0,30,5,0,49,100,101,102,32,109,97,105,110
        db 40,115,114,99,44,100,101,115,116,41,58,0,16,5,0,68,44,9,0,0,30,5,0,49,100,101,102,32,109,97,105,110
        db 40,115,114,99,44,100,101,115,116,41,58,0,12,1,0,13,99,111,114,101,47,112,121,50,98,99,46,112,121,0,0,0
        db 33,1,0,0,12,1,0,4,109,97,105,110,0,0,0,0,34,1,0,0,28,2,0,0,9,1,0,2,28,3,0,0
        db 9,2,0,3,30,5,0,50,32,32,32,32,115,32,61,32,108,111,97,100,40,115,114,99,41,0,0,0,12,6,0,4
        db 108,111,97,100,0,0,0,0,13,5,6,0,15,6,1,0,31,4,6,1,19,4,5,4,15,3,4,0,30,6,0,51
        db 32,32,32,32,114,32,61,32,95,99,111,109,112,105,108,101,40,115,44,115,114,99,41,0,12,7,0,8,95,99,111,109
        db 112,105,108,101,0,0,0,0,13,6,7,0,15,7,3,0,15,8,1,0,31,5,7,2,19,5,6,5,15,4,5,0
        db 30,5,0,52,32,32,32,32,115,97,118,101,40,100,101,115,116,44,114,41,0,0,0,0,12,7,0,4,115,97,118,101
        db 0,0,0,0,13,6,7,0,15,7,2,0,15,8,4,0,31,5,7,2,19,5,6,5,0,0,0,0,12,6,0,4
        db 109,97,105,110,0,0,0,0,14,6,5,0,30,7,0,54,105,102,32,95,95,110,97,109,101,95,95,32,61,61,32,39
        db 95,95,109,97,105,110,95,95,39,58,0,0,12,7,0,8,95,95,110,97,109,101,95,95,0,0,0,0,13,6,7,0
        db 12,7,0,8,95,95,109,97,105,110,95,95,0,0,0,0,23,6,6,7,21,6,0,0,18,0,0,242,30,7,0,55
        db 32,32,32,32,109,97,105,110,40,65,82,71,86,91,49,93,44,65,82,71,86,91,50,93,41,0,0,0,12,8,0,4
        db 109,97,105,110,0,0,0,0,13,7,8,0,12,10,0,4,65,82,71,86,0,0,0,0,13,8,10,0,11,10,0,0
        db 0,0,0,0,0,0,240,63,9,8,8,10,12,10,0,4,65,82,71,86,0,0,0,0,13,9,10,0,11,10,0,0
        db 0,0,0,0,0,0,0,64,9,9,9,10,31,6,8,2,19,6,7,6,30,7,0,56,32,32,32,32,109,97,105,110
        db 40,65,82,71,86,91,49,93,44,65,82,71,86,91,50,93,41,0,0,0,12,8,0,4,109,97,105,110,0,0,0,0
        db 13,7,8,0,12,10,0,4,65,82,71,86,0,0,0,0,13,8,10,0,11,10,0,0,0,0,0,0,0,0,240,63
        db 9,8,8,10,12,10,0,4,65,82,71,86,0,0,0,0,13,9,10,0,11,10,0,0,0,0,0,0,0,0,0,64
        db 9,9,9,10,31,6,8,2,19,6,7,6,30,7,0,57,32,32,32,32,109,97,105,110,40,65,82,71,86,91,49,93
        db 44,65,82,71,86,91,50,93,41,0,0,0,12,8,0,4,109,97,105,110,0,0,0,0,13,7,8,0,12,10,0,4
        db 65,82,71,86,0,0,0,0,13,8,10,0,11,10,0,0,0,0,0,0,0,0,240,63,9,8,8,10,12,10,0,4
        db 65,82,71,86,0,0,0,0,13,9,10,0,11,10,0,0,0,0,0,0,0,0,0,64,9,9,9,10,31,6,8,2
        db 19,6,7,6,30,7,0,58,32,32,32,32,109,97,105,110,40,65,82,71,86,91,49,93,44,65,82,71,86,91,50,93
        db 41,0,0,0,12,8,0,4,109,97,105,110,0,0,0,0,13,7,8,0,12,10,0,4,65,82,71,86,0,0,0,0
        db 13,8,10,0,11,10,0,0,0,0,0,0,0,0,240,63,9,8,8,10,12,10,0,4,65,82,71,86,0,0,0,0
        db 13,9,10,0,11,10,0,0,0,0,0,0,0,0,0,64,9,9,9,10,31,6,8,2,19,6,7,6,30,7,0,59
        db 32,32,32,32,109,97,105,110,40,65,82,71,86,91,49,93,44,65,82,71,86,91,50,93,41,0,0,0,12,8,0,4
        db 109,97,105,110,0,0,0,0,13,7,8,0,12,10,0,4,65,82,71,86,0,0,0,0,13,8,10,0,11,10,0,0
        db 0,0,0,0,0,0,240,63,9,8,8,10,12,10,0,4,65,82,71,86,0,0,0,0,13,9,10,0,11,10,0,0
        db 0,0,0,0,0,0,0,64,9,9,9,10,31,6,8,2,19,6,7,6,30,7,0,60,32,32,32,32,109,97,105,110
        db 40,65,82,71,86,91,49,93,44,65,82,71,86,91,50,93,41,0,0,0,12,8,0,4,109,97,105,110,0,0,0,0
        db 13,7,8,0,12,10,0,4,65,82,71,86,0,0,0,0,13,8,10,0,11,10,0,0,0,0,0,0,0,0,240,63
        db 9,8,8,10,12,10,0,4,65,82,71,86,0,0,0,0,13,9,10,0,11,10,0,0,0,0,0,0,0,0,0,64
        db 9,9,9,10,31,6,8,2,19,6,7,6,30,7,0,61,32,32,32,32,109,97,105,110,40,65,82,71,86,91,49,93
        db 44,65,82,71,86,91,50,93,41,0,0,0,12,8,0,4,109,97,105,110,0,0,0,0,13,7,8,0,12,10,0,4
        db 65,82,71,86,0,0,0,0,13,8,10,0,11,10,0,0,0,0,0,0,0,0,240,63,9,8,8,10,12,10,0,4
        db 65,82,71,86,0,0,0,0,13,9,10,0,11,10,0,0,0,0,0,0,0,0,0,64,9,9,9,10,31,6,8,2
        db 19,6,7,6,30,7,0,62,32,32,32,32,109,97,105,110,40,65,82,71,86,91,49,93,44,65,82,71,86,91,50,93
        db 41,0,0,0,12,8,0,4,109,97,105,110,0,0,0,0,13,7,8,0,12,10,0,4,65,82,71,86,0,0,0,0
        db 13,8,10,0,11,10,0,0,0,0,0,0,0,0,240,63,9,8,8,10,12,10,0,4,65,82,71,86,0,0,0,0
        db 13,9,10,0,11,10,0,0,0,0,0,0,0,0,0,64,9,9,9,10,31,6,8,2,19,6,7,6,18,0,0,1
        db 0,0,0,0
