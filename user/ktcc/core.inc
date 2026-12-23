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
        lea rsi, [ktcc_L_str]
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
        je ktcc_LBB2_2
        movaps dqword[rbp - 176], xmm0
        movaps dqword[rbp - 160], xmm1
        movaps dqword[rbp - 144], xmm2
        movaps dqword[rbp - 128], xmm3
        movaps dqword[rbp - 112], xmm4
        movaps dqword[rbp - 96], xmm5
        movaps dqword[rbp - 80], xmm6
        movaps dqword[rbp - 64], xmm7
ktcc_LBB2_2:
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
        jbe ktcc_LBB3_2
        xor r14d, r14d
        jmp ktcc_LBB3_9
ktcc_LBB3_2:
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
        jne ktcc_LBB3_8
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
        jle ktcc_LBB3_9
        sub rax, r15
ktcc_LBB3_5:
        test rbx, rbx
        je ktcc_LBB3_7
        lea rcx, [rax + rbx]
        mov rdx, qword[r13 + 8*r12]
        mov qword[rax + rbx], rdx
        sub rbx, r15
        mov qword[r13 + 8*r12], rcx
        jmp ktcc_LBB3_5
ktcc_LBB3_7:
        mov r14, qword[r13 + 8*r12]
ktcc_LBB3_8:
        mov rax, qword[r14]
        mov qword[r13 + 8*r12], rax
        mov qword[r14 + 8], r15
        add r14, 16
ktcc_LBB3_9:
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
ktcc_LBB4_1:
        inc ecx
        mov rdx, rax
        shl rdx, cl
        cmp rdx, rdi
        jb ktcc_LBB4_1
        mov eax, ecx
        pop rbp
        ret
free:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test rdi, rdi
        je ktcc_LBB5_3
        mov rbx, rdi
        mov rdi, qword[rdi - 8]
        add rbx, -16
        cmp rdi, 65536
        jb ktcc_LBB5_2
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
ktcc_LBB5_2:
        call class_for
        mov eax, eax
        lea rcx, [bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
ktcc_LBB5_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
realloc:
        test rdi, rdi
        je ktcc_LBB6_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        test rsi, rsi
        je ktcc_LBB6_2
        mov r14, qword[rbx - 8]
        add r14, -16
        cmp rsi, r14
        jbe ktcc_LBB6_7
        mov rdi, rsi
        call malloc
        test rax, rax
        je ktcc_LBB6_5
        mov r15, rax
        mov rdi, rax
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov rdi, rbx
        call free
        mov rbx, r15
        jmp ktcc_LBB6_7
ktcc_LBB6_8:
        mov rdi, rsi
        jmp malloc
ktcc_LBB6_2:
        mov rdi, rbx
        call free
ktcc_LBB6_5:
        xor ebx, ebx
ktcc_LBB6_7:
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
        jbe ktcc_LBB7_5
        mov rax, rdx
ktcc_LBB7_2:
        sub rax, 1
        jb ktcc_LBB7_4
        mov cl, byte[rsi + rdx - 1]
        mov byte[rdi + rdx - 1], cl
        mov rdx, rax
        jmp ktcc_LBB7_2
ktcc_LBB7_5:
        pop rbp
        jmp memcpy
ktcc_LBB7_4:
        mov rax, rdi
        pop rbp
        ret
memcmp:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
ktcc_LBB8_1:
        cmp rdx, rcx
        je ktcc_LBB8_4
        movzx r8d, byte[rdi + rcx]
        movzx r9d, byte[rsi + rcx]
        inc rcx
        cmp r8b, r9b
        je ktcc_LBB8_1
        sub r8d, r9d
        mov eax, r8d
ktcc_LBB8_4:
        pop rbp
        ret
strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
ktcc_LBB9_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne ktcc_LBB9_1
        pop rbp
        ret
strcmp:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
ktcc_LBB10_1:
        movzx eax, byte[rdi + rcx]
        mov dl, byte[rsi + rcx]
        test eax, eax
        je ktcc_LBB10_4
        cmp al, dl
        jne ktcc_LBB10_4
        inc rcx
        jmp ktcc_LBB10_1
ktcc_LBB10_4:
        movzx ecx, dl
        sub eax, ecx
        pop rbp
        ret
strncmp:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
ktcc_LBB11_1:
        cmp rdx, rcx
        je ktcc_LBB11_5
        movzx r8d, byte[rdi + rcx]
        mov r9b, byte[rsi + rcx]
        test r8d, r8d
        je ktcc_LBB11_4
        inc rcx
        cmp r8b, r9b
        je ktcc_LBB11_1
ktcc_LBB11_4:
        movzx eax, r9b
        sub r8d, eax
        mov eax, r8d
ktcc_LBB11_5:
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
ktcc_LBB14_1:
        movsx edx, byte[rax]
        cmp ecx, edx
        je ktcc_LBB14_4
        inc rax
        test dl, dl
        jne ktcc_LBB14_1
        xor eax, eax
ktcc_LBB14_4:
        pop rbp
        ret
strrchr:
        push rbp
        mov rbp, rsp
        movsx ecx, sil
        xor eax, eax
ktcc_LBB15_1:
        movsx edx, byte[rdi]
        cmp ecx, edx
        cmove rax, rdi
        inc rdi
        test edx, edx
        jne ktcc_LBB15_1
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
ktcc_LBB17_1:
        test rbx, rbx
        je ktcc_LBB17_3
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
        jg ktcc_LBB17_1
ktcc_LBB17_3:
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
ktcc_LBB20_1:
        movzx edx, byte[r8]
        cmp edx, 37
        je ktcc_LBB20_6
        test edx, edx
        je ktcc_LBB20_84
        lea rax, [r9 + 1]
        cmp rax, rsi
        jae ktcc_LBB20_5
        mov byte[rdi + r9], dl
        jmp ktcc_LBB20_5
ktcc_LBB20_6:
        mov r11b, byte[r8 + 1]
        cmp r11b, 42
        jne ktcc_LBB20_7
        mov edx, dword[rcx]
        cmp rdx, 40
        ja ktcc_LBB20_12
        mov rax, rdx
        add rax, qword[rcx + 16]
        add edx, 8
        mov dword[rcx], edx
        jmp ktcc_LBB20_13
ktcc_LBB20_7:
        inc r8
        xor r12d, r12d
        mov eax, r11d
ktcc_LBB20_8:
        lea edx, [rax - 48]
        cmp dl, 9
        ja ktcc_LBB20_14
        movzx eax, al
        imul edx, r12d, 10
        lea r12d, [rdx + rax]
        add r12d, -48
        mov al, byte[r8 + 1]
        inc r8
        jmp ktcc_LBB20_8
ktcc_LBB20_12:
        mov rax, qword[rcx + 8]
        lea rdx, [rax + 8]
        mov qword[rcx + 8], rdx
ktcc_LBB20_13:
        add r8, 2
        mov r12d, dword[rax]
        mov al, byte[r8]
ktcc_LBB20_14:
        cmp al, 46
        jne ktcc_LBB20_15
        mov al, byte[r8 + 1]
        cmp al, 42
        jne ktcc_LBB20_17
        mov edx, dword[rcx]
        cmp rdx, 40
        ja ktcc_LBB20_22
        mov rax, rdx
        add rax, qword[rcx + 16]
        add edx, 8
        mov dword[rcx], edx
        jmp ktcc_LBB20_23
ktcc_LBB20_15:
        push -1
        pop rdx
        jmp ktcc_LBB20_24
ktcc_LBB20_17:
        inc r8
        xor edx, edx
ktcc_LBB20_18:
        lea r10d, [rax - 48]
        cmp r10b, 9
        ja ktcc_LBB20_24
        movzx eax, al
        imul edx, edx, 10
        add edx, eax
        add edx, -48
        mov al, byte[r8 + 1]
        inc r8
        jmp ktcc_LBB20_18
ktcc_LBB20_22:
        mov rax, qword[rcx + 8]
        lea rdx, [rax + 8]
        mov qword[rcx + 8], rdx
ktcc_LBB20_23:
        add r8, 2
        mov edx, dword[rax]
ktcc_LBB20_24:
        mov r14b, 1
        xor r10d, r10d
ktcc_LBB20_25:
        movzx eax, byte[r8]
        cmp eax, 108
        je ktcc_LBB20_87
        cmp eax, 122
        jne ktcc_LBB20_27
ktcc_LBB20_87:
        inc r8
        mov r10b, 1
        xor r14d, r14d
        jmp ktcc_LBB20_25
ktcc_LBB20_27:
        test eax, eax
        je ktcc_LBB20_84
        cmp eax, 37
        je ktcc_LBB20_44
        cmp eax, 99
        je ktcc_LBB20_40
        cmp eax, 111
        je ktcc_LBB20_57
        cmp eax, 115
        jne ktcc_LBB20_45
        mov r10d, dword[rcx]
        cmp r10, 40
        ja ktcc_LBB20_34
        mov rax, r10
        add rax, qword[rcx + 16]
        add r10d, 8
        mov dword[rcx], r10d
        jmp ktcc_LBB20_35
ktcc_LBB20_40:
        mov edx, dword[rcx]
        cmp rdx, 40
        ja ktcc_LBB20_42
        mov rax, rdx
        add rax, qword[rcx + 16]
        add edx, 8
        mov dword[rcx], edx
        jmp ktcc_LBB20_43
ktcc_LBB20_45:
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
        je ktcc_LBB20_47
        cmp eax, 100
        jne ktcc_LBB20_57
ktcc_LBB20_47:
        mov edx, dword[rcx]
        test r14b, 1
        je ktcc_LBB20_48
        cmp edx, 40
        ja ktcc_LBB20_54
        mov r10, rdx
        add r10, qword[rcx + 16]
        add edx, 8
        mov dword[rcx], edx
        jmp ktcc_LBB20_55
ktcc_LBB20_57:
        cmp al, 112
        setne r14b
        not r10b
        mov edx, dword[rcx]
        test r10b, r14b
        jne ktcc_LBB20_62
        cmp edx, 40
        ja ktcc_LBB20_60
        mov r10, rdx
        add r10, qword[rcx + 16]
        add edx, 8
        mov dword[rcx], edx
        jmp ktcc_LBB20_61
ktcc_LBB20_62:
        cmp edx, 40
        ja ktcc_LBB20_64
        mov r10, rdx
        add r10, qword[rcx + 16]
        add edx, 8
        mov dword[rcx], edx
        jmp ktcc_LBB20_65
ktcc_LBB20_42:
        mov rax, qword[rcx + 8]
        lea rdx, [rax + 8]
        mov qword[rcx + 8], rdx
ktcc_LBB20_43:
        mov al, byte[rax]
ktcc_LBB20_44:
        mov byte[rbp - 49], al
        mov r14, r15
        push 1
        pop rax
        jmp ktcc_LBB20_73
ktcc_LBB20_34:
        mov rax, qword[rcx + 8]
        lea r10, [rax + 8]
        mov qword[rcx + 8], r10
ktcc_LBB20_35:
        mov r14, qword[rax]
        test r14, r14
        lea rax, [ktcc_L_str_1]
        cmove r14, rax
        xor eax, eax
ktcc_LBB20_36:
        test edx, edx
        sets r10b
        cmp eax, edx
        setl bl
        or bl, r10b
        cmp bl, 1
        jne ktcc_LBB20_37
        movsxd r10, eax
        cmp byte[r14 + r10], 0
        je ktcc_LBB20_37
        inc eax
        jmp ktcc_LBB20_36
ktcc_LBB20_37:
        push 8
        pop rbx
        jmp ktcc_LBB20_73
ktcc_LBB20_60:
        mov r10, qword[rcx + 8]
        lea rdx, [r10 + 8]
        mov qword[rcx + 8], rdx
ktcc_LBB20_61:
        mov r10, qword[r10]
        jmp ktcc_LBB20_66
ktcc_LBB20_64:
        mov r10, qword[rcx + 8]
        lea rdx, [r10 + 8]
        mov qword[rcx + 8], rdx
ktcc_LBB20_65:
        mov r10d, dword[r10]
ktcc_LBB20_66:
        mov r15b, 1
        jmp ktcc_LBB20_67
ktcc_LBB20_48:
        cmp edx, 40
        ja ktcc_LBB20_50
        mov r10, qword[rcx + 16]
        add r10, rdx
        add edx, 8
        mov dword[rcx], edx
        jmp ktcc_LBB20_51
ktcc_LBB20_54:
        mov r10, qword[rcx + 8]
        lea rdx, [r10 + 8]
        mov qword[rcx + 8], rdx
ktcc_LBB20_55:
        movsxd rdx, dword[r10]
        jmp ktcc_LBB20_56
ktcc_LBB20_50:
        mov r10, qword[rcx + 8]
        lea rdx, [r10 + 8]
        mov qword[rcx + 8], rdx
ktcc_LBB20_51:
        mov rdx, qword[r10]
ktcc_LBB20_56:
        mov r10, rdx
        neg r10
        cmovs r10, rdx
        test rdx, rdx
        setns r15b
ktcc_LBB20_67:
        cmp al, 88
        lea r13, [ktcc_L_str_3]
        lea rax, [ktcc_L_str_2]
        cmove r13, rax
        lea r14, [rbp - 49]
ktcc_LBB20_68:
        mov rax, r10
        xor edx, edx
        div rbx
        mov dl, byte[r13 + rdx]
        mov byte[r14], dl
        dec r14
        cmp rbx, r10
        mov r10, rax
        jbe ktcc_LBB20_68
        test r15b, r15b
        je ktcc_LBB20_71
        inc r14
        jmp ktcc_LBB20_72
ktcc_LBB20_71:
        mov byte[r14], 45
ktcc_LBB20_72:
        lea rax, [rbp - 48]
        lea r15, [rbp - 49]
        xor r13d, r13d
        push 8
        pop rbx
        sub eax, r14d
ktcc_LBB20_73:
        cmp r11b, 48
        sete dl
        shl dl, 4
        or dl, 32
ktcc_LBB20_74:
        cmp r12d, eax
        jle ktcc_LBB20_75
        lea r10, [r9 + 1]
        cmp r10, rsi
        jae ktcc_LBB20_82
        mov byte[rdi + r9], dl
ktcc_LBB20_82:
        dec r12d
        mov r9, r10
        jmp ktcc_LBB20_74
ktcc_LBB20_75:
        test eax, eax
        cmovle eax, r13d
        neg rax
        push 1
        pop rdx
ktcc_LBB20_76:
        lea r10, [rax + rdx]
        cmp r10, 1
        je ktcc_LBB20_83
        lea r10, [r9 + 1]
        cmp r10, rsi
        jae ktcc_LBB20_79
        mov r11b, byte[r14 + rdx - 1]
        mov byte[rdi + r9], r11b
ktcc_LBB20_79:
        inc rdx
        mov r9, r10
        jmp ktcc_LBB20_76
ktcc_LBB20_83:
        mov rax, r9
ktcc_LBB20_5:
        inc r8
        mov r9, rax
        jmp ktcc_LBB20_1
ktcc_LBB20_84:
        test rsi, rsi
        je ktcc_LBB20_86
        lea rax, [rsi - 1]
        cmp r9, rsi
        cmovb rax, r9
        mov byte[rdi + rax], 0
ktcc_LBB20_86:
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
        je ktcc_LBB21_2
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
ktcc_LBB21_2:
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
        je ktcc_LBB22_2
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
ktcc_LBB22_2:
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
        je ktcc_LBB23_2
        movaps dqword[rbp - 176], xmm0
        movaps dqword[rbp - 160], xmm1
        movaps dqword[rbp - 144], xmm2
        movaps dqword[rbp - 128], xmm3
        movaps dqword[rbp - 112], xmm4
        movaps dqword[rbp - 96], xmm5
        movaps dqword[rbp - 80], xmm6
        movaps dqword[rbp - 64], xmm7
ktcc_LBB23_2:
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
        js ktcc_LBB26_2
        pop rbp
        ret
ktcc_LBB26_2:
        lea rsi, [ktcc_L_str_4]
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
        js ktcc_LBB28_1
        mov rax, qword[rbp - 80]
        mov qword[rbx], rax
        mov eax, dword[rbp - 72]
        and eax, 16
        shl eax, 10
        mov qword[rbx + 8], rax
        and qword[rbx + 16], 0
        mov eax, 5381
ktcc_LBB28_3:
        movzx ecx, byte[r14]
        test rcx, rcx
        je ktcc_LBB28_5
        imul rax, rax, 33
        inc r14
        add rax, rcx
        jmp ktcc_LBB28_3
ktcc_LBB28_1:
        push -1
        pop rax
        jmp ktcc_LBB28_6
ktcc_LBB28_5:
        mov qword[rbx + 24], rax
        xor eax, eax
ktcc_LBB28_6:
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
ktcc_LBB29_1:
        movzx ecx, byte[rax]
        cmp ecx, 9
        je ktcc_LBB29_3
        cmp ecx, 32
        jne ktcc_LBB29_4
ktcc_LBB29_3:
        inc rax
        jmp ktcc_LBB29_1
ktcc_LBB29_4:
        cmp ecx, 43
        je ktcc_LBB29_6
        cmp ecx, 45
        jne ktcc_LBB29_7
ktcc_LBB29_6:
        inc rax
ktcc_LBB29_7:
        test edx, -17
        jne ktcc_LBB29_15
        cmp byte[rax], 48
        jne ktcc_LBB29_11
        movzx r8d, byte[rax + 1]
        or r8d, 32
        cmp r8d, 120
        jne ktcc_LBB29_12
        add rax, 2
        push 16
        pop rdx
        jmp ktcc_LBB29_15
ktcc_LBB29_11:
        push 10
        jmp ktcc_LBB29_13
ktcc_LBB29_12:
        push 8
ktcc_LBB29_13:
        pop r8
        test edx, edx
        cmove edx, r8d
ktcc_LBB29_15:
        movsxd r10, edx
        xor r9d, r9d
        push 36
        pop r11
        xor r8d, r8d
ktcc_LBB29_16:
        movsx ebx, byte[rax + r9]
        lea r14d, [rbx - 48]
        cmp r14d, 10
        jb ktcc_LBB29_18
        or ebx, 32
        lea r14d, [rbx - 97]
        add ebx, -87
        cmp r14d, 26
        cmovae ebx, r11d
        mov r14d, ebx
ktcc_LBB29_18:
        cmp r14d, edx
        jae ktcc_LBB29_20
        imul r8, r10
        mov ebx, r14d
        add r8, rbx
        inc r9
        jmp ktcc_LBB29_16
ktcc_LBB29_20:
        test rsi, rsi
        je ktcc_LBB29_22
        add rax, r9
        test r9, r9
        cmove rax, rdi
        mov qword[rsi], rax
ktcc_LBB29_22:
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
ktcc_LCPI32_0:
        dd 0x40000000
ldexp:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        movsd qword[rbp - 16], xmm0
        fld qword[rbp - 16]
        fld dword[ktcc_LCPI32_0]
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
        jne ktcc_LBB33_1
        jnp ktcc_LBB33_5
ktcc_LBB33_1:
        test edi, edi
        jns ktcc_LBB33_3
        fld1
        fdivrp st2, st0
        neg edi
        jmp ktcc_LBB33_3
ktcc_LBB33_4:
        test dil, 1
        fld st0
        fmul st0, st2
        fcmove st0, st1
        fstp st1
        shr edi, 1
        fxch st1
        fmul st0, st0
        fxch st1
ktcc_LBB33_3:
        test edi, edi
        jg ktcc_LBB33_4
ktcc_LBB33_5:
        fstp st1
        pop rbp
        ret
        align 4
ktcc_LCPI34_0:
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
        je ktcc_LBB34_2
        cmp r12d, 43
        jne ktcc_LBB34_3
ktcc_LBB34_2:
        inc rdi
ktcc_LBB34_3:
        xor ecx, ecx
        fldz
        push 1
        pop rax
        xor r14d, r14d
ktcc_LBB34_4:
        movsx edx, byte[rdi]
        test edx, edx
        je ktcc_LBB34_12
        test ecx, ecx
        jne ktcc_LBB34_8
        cmp dl, 46
        jne ktcc_LBB34_8
        inc rdi
        mov ecx, eax
        jmp ktcc_LBB34_4
ktcc_LBB34_8:
        lea esi, [rdx - 48]
        cmp esi, 9
        ja ktcc_LBB34_10
        fmul dword[ktcc_LCPI34_0]
        inc rdi
        mov dword[rbp - 36], esi
        fiadd dword[rbp - 36]
        sub r14d, ecx
        jmp ktcc_LBB34_4
ktcc_LBB34_10:
        or dl, 32
        cmp dl, 101
        jne ktcc_LBB34_12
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
ktcc_LBB34_12:
        test rbx, rbx
        je ktcc_LBB34_14
        mov qword[rbx], rdi
ktcc_LBB34_14:
        cmp r12b, 45
        fld st0
        fchs
        fxch st1
        fcmove st0, st1
        fstp st1
        fld dword[ktcc_LCPI34_0]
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
parse_string:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1016
        mov bl, byte[rdi]
        xor eax, eax
        cmp bl, 76
        sete al
        sub esi, eax
        lea r14, [rdi + rax]
        inc r14
        mov cl, byte[r14 - 1]
        lea eax, [rsi - 2]
        movsxd r15, eax
        cmp r15d, 1000
        mov byte[rbp - 41], cl
        jb ktcc_LBB39_2
        dec esi
        movsxd rdi, esi
        call tcc_malloc
        mov r13, rax
        jmp ktcc_LBB39_3
ktcc_LBB39_2:
        lea r13, [rbp - 1056]
ktcc_LBB39_3:
        mov rdi, r13
        mov rsi, r14
        mov rdx, r15
        call memcpy
        mov byte[r13 + r15], 0
        and dword[tokcstr], 0
        lea r12, [tokcstr]
        mov qword[rbp - 56], r13
        mov r14, r13
ktcc_LBB39_4:
        movzx r13d, byte[r14]
        test r13d, r13d
        je ktcc_LBB39_52
        cmp r13d, 92
        jne ktcc_LBB39_29
        movzx r13d, byte[r14 + 1]
        lea esi, [r13 - 48]
        cmp esi, 8
        jb ktcc_LBB39_34
        lea r15, [r14 + 1]
        cmp r13d, 34
        je ktcc_LBB39_30
        cmp r13d, 39
        je ktcc_LBB39_30
        cmp r13d, 63
        je ktcc_LBB39_30
        cmp r13d, 85
        je ktcc_LBB39_22
        cmp r13d, 92
        je ktcc_LBB39_30
        cmp r13d, 97
        je ktcc_LBB39_47
        cmp r13d, 98
        je ktcc_LBB39_40
        cmp r13d, 101
        je ktcc_LBB39_49
        cmp r13d, 102
        je ktcc_LBB39_42
        cmp r13d, 110
        je ktcc_LBB39_46
        cmp r13d, 114
        je ktcc_LBB39_45
        cmp r13d, 116
        je ktcc_LBB39_39
        cmp r13d, 117
        je ktcc_LBB39_22
        cmp r13d, 118
        je ktcc_LBB39_41
        cmp r13d, 120
        jne ktcc_LBB39_43
ktcc_LBB39_22:
        add r14, 2
        xor esi, esi
ktcc_LBB39_23:
        movzx eax, byte[r14]
        lea ecx, [rax - 97]
        cmp cl, 5
        ja ktcc_LBB39_25
        add eax, -87
        jmp ktcc_LBB39_28
ktcc_LBB39_25:
        lea ecx, [rax - 65]
        cmp cl, 5
        ja ktcc_LBB39_27
        add eax, -55
        jmp ktcc_LBB39_28
ktcc_LBB39_27:
        add eax, -48
        cmp eax, 9
        ja ktcc_LBB39_31
ktcc_LBB39_28:
        shl esi, 4
        add esi, eax
        inc r14
        jmp ktcc_LBB39_23
ktcc_LBB39_29:
        mov r15, r14
        jmp ktcc_LBB39_30
ktcc_LBB39_34:
        movzx eax, byte[r14 + 2]
        mov ecx, eax
        and ecx, -8
        cmp ecx, 48
        jne ktcc_LBB39_37
        lea esi, [rax + 8*rsi]
        add esi, -48
        movzx eax, byte[r14 + 3]
        mov ecx, eax
        and ecx, -8
        cmp ecx, 48
        jne ktcc_LBB39_38
        lea esi, [rax + 8*rsi]
        add esi, -48
        add r14, 4
        jmp ktcc_LBB39_31
ktcc_LBB39_37:
        add r14, 2
        jmp ktcc_LBB39_31
ktcc_LBB39_38:
        add r14, 3
        jmp ktcc_LBB39_31
ktcc_LBB39_39:
        push 9
        jmp ktcc_LBB39_48
ktcc_LBB39_40:
        push 8
        jmp ktcc_LBB39_48
ktcc_LBB39_41:
        push 11
        jmp ktcc_LBB39_48
ktcc_LBB39_42:
        push 12
        jmp ktcc_LBB39_48
ktcc_LBB39_43:
        lea eax, [r13 - 33]
        cmp al, 93
        ja ktcc_LBB39_50
        lea rdi, [ktcc_L_str_32]
        jmp ktcc_LBB39_51
ktcc_LBB39_45:
        push 13
        jmp ktcc_LBB39_48
ktcc_LBB39_46:
        push 10
        jmp ktcc_LBB39_48
ktcc_LBB39_47:
        push 7
        jmp ktcc_LBB39_48
ktcc_LBB39_49:
        push 27
ktcc_LBB39_48:
        pop rax
        mov r13d, eax
ktcc_LBB39_30:
        inc r15
        mov esi, r13d
        mov r14, r15
ktcc_LBB39_31:
        cmp bl, 76
        jne ktcc_LBB39_33
        mov edi, esi
        call cstr_wccat
        jmp ktcc_LBB39_4
ktcc_LBB39_33:
        mov rdi, r12
        call cstr_ccat
        jmp ktcc_LBB39_4
ktcc_LBB39_50:
        lea rdi, [ktcc_L_str_33]
ktcc_LBB39_51:
        mov esi, r13d
        xor eax, eax
        call tcc_warning
        jmp ktcc_LBB39_30
ktcc_LBB39_52:
        cmp bl, 76
        jne ktcc_LBB39_54
        xor edi, edi
        call cstr_wccat
        jmp ktcc_LBB39_55
ktcc_LBB39_54:
        lea rdi, [tokcstr]
        xor esi, esi
        call cstr_ccat
ktcc_LBB39_55:
        mov r14b, byte[rbp - 41]
        mov rdi, qword[rbp - 56]
        lea rax, [rbp - 1056]
        cmp rdi, rax
        je ktcc_LBB39_57
        call free
ktcc_LBB39_57:
        cmp r14b, 39
        jne ktcc_LBB39_63
        xor eax, eax
        cmp bl, 76
        sete al
        lea eax, [rax + 2*rax]
        inc eax
        mov ecx, dword[tokcstr]
        cmp ecx, eax
        jle ktcc_LBB39_67
        add eax, eax
        cmp ecx, eax
        jbe ktcc_LBB39_61
        lea rdi, [ktcc_L_str_6]
        xor eax, eax
        call tcc_warning
ktcc_LBB39_61:
        mov rax, qword[tokcstr+8]
        cmp bl, 76
        jne ktcc_LBB39_64
        movsxd rcx, dword[rax]
        mov eax, 180
        jmp ktcc_LBB39_65
ktcc_LBB39_63:
        xor eax, eax
        cmp bl, 76
        sete al
        mov ecx, dword[tokcstr]
        mov dword[tokc], ecx
        mov rcx, qword[tokcstr+8]
        mov qword[tokc+8], rcx
        mov rcx, qword[tokcstr+24]
        mov qword[tokc+16], rcx
        add eax, 185
        jmp ktcc_LBB39_66
ktcc_LBB39_64:
        movsx rcx, byte[rax]
        mov eax, 179
ktcc_LBB39_65:
        mov qword[tokc], rcx
ktcc_LBB39_66:
        mov dword[tok], eax
        add rsp, 1016
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB39_67:
        lea rdi, [ktcc_L_str_5]
        xor eax, eax
        call tcc_error
tcc_malloc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call malloc
        test rax, rax
        setne cl
        test rbx, rbx
        sete dl
        or dl, cl
        je ktcc_LBB40_2
        add rsp, 8
        pop rbx
        pop rbp
        ret
ktcc_LBB40_2:
        lea rdi, [ktcc_L_str_300]
        xor eax, eax
        call tcc_error
tcc_error:
        push rbp
        mov rbp, rsp
        sub rsp, 208
        mov qword[rbp - 200], rsi
        mov qword[rbp - 192], rdx
        mov qword[rbp - 184], rcx
        mov qword[rbp - 176], r8
        mov qword[rbp - 168], r9
        test al, al
        je ktcc_LBB41_4
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
ktcc_LBB41_4:
        test rdi, rdi
        je ktcc_LBB41_2
        mov r10, rdi
        mov rdi, qword[tcc_state]
        lea rax, [rbp - 208]
        lea rcx, [rbp - 32]
        mov qword[rcx + 16], rax
        lea rax, [rbp + 16]
        mov qword[rcx + 8], rax
        mov rax, 206158430216
        mov qword[rcx], rax
        xor esi, esi
        mov rdx, r10
        call error1
ktcc_LBB41_2:
        push 1
        pop rdi
        call kexit
tcc_warning:
        push rbp
        mov rbp, rsp
        sub rsp, 208
        mov r10, rdi
        test al, al
        je ktcc_LBB42_4
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
ktcc_LBB42_4:
        mov qword[rbp - 200], rsi
        mov qword[rbp - 192], rdx
        mov qword[rbp - 184], rcx
        mov qword[rbp - 176], r8
        mov qword[rbp - 168], r9
        mov rdi, qword[tcc_state]
        cmp dword[rdi + 100], 0
        jne ktcc_LBB42_2
        lea rax, [rbp - 208]
        lea rcx, [rbp - 32]
        mov qword[rcx + 16], rax
        lea rax, [rbp + 16]
        mov qword[rcx + 8], rax
        mov rax, 206158430216
        mov qword[rcx], rax
        push 1
        pop rsi
        mov rdx, r10
        call error1
ktcc_LBB42_2:
        add rsp, 208
        pop rbp
        ret
paste_tokens:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov r14, rcx
        mov r15d, edx
        mov rbx, rsi
        mov r12d, edi
        lea rdi, [rbp - 64]
        call cstr_new
        cmp r12d, 203
        je ktcc_LBB43_2
        mov edi, r12d
        mov rsi, rbx
        call get_tok_str
        lea rdi, [rbp - 64]
        push -1
        pop rdx
        mov rsi, rax
        call cstr_cat
ktcc_LBB43_2:
        movsxd rbx, dword[rbp - 64]
        cmp r15d, 203
        je ktcc_LBB43_4
        mov edi, r15d
        mov rsi, r14
        call get_tok_str
        lea rdi, [rbp - 64]
        push -1
        pop rdx
        mov rsi, rax
        call cstr_cat
ktcc_LBB43_4:
        lea r14, [rbp - 64]
        mov rdi, r14
        xor esi, esi
        call cstr_ccat
        mov rdi, qword[tcc_state]
        mov edx, dword[r14]
        lea rsi, [ktcc_L_str_7]
        call tcc_open_bf
        mov edi, 1088
        add rdi, qword[kt_file]
        mov rsi, qword[r14 + 8]
        movsxd rdx, dword[r14]
        call memcpy
        mov r14, 4294982144
ktcc_LBB43_5:
        call next_nomacro1
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        cmp byte[rax], 0
        je ktcc_LBB43_9
        mov eax, dword[tok]
        cmp rax, 32
        ja ktcc_LBB43_8
        bt r14, rax
        jb ktcc_LBB43_5
ktcc_LBB43_8:
        mov rdx, qword[rbp - 56]
        mov rcx, rbx
        add rcx, rdx
        lea rdi, [ktcc_L_str_8]
        mov esi, ebx
        xor eax, eax
        call tcc_warning
ktcc_LBB43_9:
        call tcc_close
        lea rdi, [rbp - 64]
        call cstr_free
        xor eax, eax
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cstr_new:
        push rbp
        mov rbp, rsp
        push 32
        pop rdx
        xor esi, esi
        pop rbp
        jmp memset
cstr_cat:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15d, edx
        mov r14, rsi
        mov rbx, rdi
        test edx, edx
        jg ktcc_LBB45_2
        mov rdi, r14
        call strlen
        add r15d, eax
        inc r15d
ktcc_LBB45_2:
        mov eax, dword[rbx]
        lea r12d, [rax + r15]
        cmp r12d, dword[rbx + 16]
        jle ktcc_LBB45_4
        mov rdi, rbx
        mov esi, r12d
        call cstr_realloc
        mov eax, dword[rbx]
ktcc_LBB45_4:
        movsxd rdi, eax
        add rdi, qword[rbx + 8]
        movsxd rdx, r15d
        mov rsi, r14
        call memmove
        mov dword[rbx], r12d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
get_tok_str:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        and dword[cstr_buf], 0
        mov r14d, edi
        mov rdi, qword[cstr_buf+8]
        lea eax, [r14 - 181]
        cmp eax, 2
        jb ktcc_LBB46_17
        lea eax, [r14 - 183]
        cmp eax, 2
        jb ktcc_LBB46_17
        lea eax, [r14 - 190]
        cmp eax, 2
        jb ktcc_LBB46_18
        cmp r14d, 129
        je ktcc_LBB46_31
        cmp r14d, 130
        je ktcc_LBB46_21
        cmp r14d, 156
        je ktcc_LBB46_19
        cmp r14d, 159
        je ktcc_LBB46_42
        cmp r14d, 179
        je ktcc_LBB46_46
        cmp r14d, 180
        je ktcc_LBB46_45
        cmp r14d, 185
        je ktcc_LBB46_34
        cmp r14d, 186
        je ktcc_LBB46_33
        cmp r14d, 187
        je ktcc_LBB46_29
        cmp r14d, 188
        je ktcc_LBB46_20
        cmp r14d, 189
        je ktcc_LBB46_23
        cmp r14d, 192
        je ktcc_LBB46_22
        cmp r14d, 200
        jne ktcc_LBB46_24
        lea rsi, [ktcc_L_str_40]
        jmp ktcc_LBB46_32
ktcc_LBB46_17:
        mov rdx, qword[rbx]
        lea rsi, [ktcc_L_str_35]
        xor eax, eax
        call sprintf
        jmp ktcc_LBB46_48
ktcc_LBB46_18:
        mov rax, qword[rbx + 8]
        jmp ktcc_LBB46_49
ktcc_LBB46_19:
        push 60
        jmp ktcc_LBB46_43
ktcc_LBB46_20:
        lea rdi, [cstr_buf]
        lea rsi, [ktcc_L_str_37]
        jmp ktcc_LBB46_30
ktcc_LBB46_21:
        lea rsi, [ktcc_L_str_42]
        jmp ktcc_LBB46_32
ktcc_LBB46_22:
        lea rdi, [cstr_buf]
        lea rsi, [ktcc_L_str_39]
        jmp ktcc_LBB46_30
ktcc_LBB46_23:
        lea rdi, [cstr_buf]
        lea rsi, [ktcc_L_str_38]
        jmp ktcc_LBB46_30
ktcc_LBB46_24:
        cmp r14d, 255
        jg ktcc_LBB46_50
        lea rax, [tok_two_chars+1]
ktcc_LBB46_26:
        mov cl, byte[rax - 1]
        test cl, cl
        je ktcc_LBB46_52
        movzx edx, byte[rax + 1]
        cmp r14d, edx
        je ktcc_LBB46_57
        add rax, 3
        jmp ktcc_LBB46_26
ktcc_LBB46_29:
        lea rdi, [cstr_buf]
        lea rsi, [ktcc_L_str_36]
ktcc_LBB46_30:
        xor edx, edx
        call cstr_cat
        jmp ktcc_LBB46_48
ktcc_LBB46_31:
        lea rsi, [ktcc_L_str_41]
ktcc_LBB46_32:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp strcpy
ktcc_LBB46_33:
        lea rdi, [cstr_buf]
        push 76
        pop rsi
        call cstr_ccat
ktcc_LBB46_34:
        lea rdi, [cstr_buf]
        push 34
        pop rsi
        call cstr_ccat
        mov r15d, dword[rbx]
        cmp r14d, 185
        jne ktcc_LBB46_38
        dec r15d
        xor r12d, r12d
        test r15d, r15d
        cmovle r15d, r12d
        lea r14, [cstr_buf]
ktcc_LBB46_36:
        cmp r15, r12
        je ktcc_LBB46_41
        mov rax, qword[rbx + 8]
        movzx esi, byte[rax + r12]
        mov rdi, r14
        call add_char
        inc r12
        jmp ktcc_LBB46_36
ktcc_LBB46_38:
        sar r15d, 2
        cmp r15d, 2
        push 1
        pop r12
        cmovge r12d, r15d
        dec r12d
        xor r15d, r15d
        lea r14, [cstr_buf]
ktcc_LBB46_39:
        cmp r12, r15
        je ktcc_LBB46_41
        mov rax, qword[rbx + 8]
        mov esi, dword[rax + 4*r15]
        mov rdi, r14
        call add_char
        inc r15
        jmp ktcc_LBB46_39
ktcc_LBB46_41:
        lea rbx, [cstr_buf]
        push 34
        pop rsi
        mov rdi, rbx
        call cstr_ccat
        mov rdi, rbx
        jmp ktcc_LBB46_47
ktcc_LBB46_42:
        push 62
ktcc_LBB46_43:
        pop r14
ktcc_LBB46_44:
        mov byte[rdi], r14b
        mov byte[rdi + 1], 0
        jmp ktcc_LBB46_48
ktcc_LBB46_45:
        lea rdi, [cstr_buf]
        push 76
        pop rsi
        call cstr_ccat
ktcc_LBB46_46:
        lea r14, [cstr_buf]
        push 39
        pop r15
        mov rdi, r14
        mov esi, r15d
        call cstr_ccat
        mov esi, dword[rbx]
        mov rdi, r14
        call add_char
        mov rdi, r14
        mov esi, r15d
        call cstr_ccat
        mov rdi, r14
ktcc_LBB46_47:
        xor esi, esi
        call cstr_ccat
ktcc_LBB46_48:
        mov rax, qword[cstr_buf+8]
ktcc_LBB46_49:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB46_50:
        cmp r14d, dword[tok_ident]
        jge ktcc_LBB46_54
        mov rax, qword[table_ident]
        mov ecx, r14d
        mov rax, qword[rax + 8*rcx - 2048]
        add rax, 48
        jmp ktcc_LBB46_49
ktcc_LBB46_52:
        cmp r14d, 127
        jl ktcc_LBB46_44
        lea rsi, [ktcc_L_str_43]
        jmp ktcc_LBB46_56
ktcc_LBB46_54:
        cmp r14d, 268435456
        jb ktcc_LBB46_58
        add r14d, -268435456
        lea rsi, [ktcc_L_str_44]
ktcc_LBB46_56:
        mov edx, r14d
        xor eax, eax
        call sprintf
        jmp ktcc_LBB46_48
ktcc_LBB46_57:
        mov byte[rdi], cl
        mov al, byte[rax]
        mov byte[rdi + 1], al
        mov byte[rdi + 2], 0
        jmp ktcc_LBB46_48
ktcc_LBB46_58:
        xor eax, eax
        jmp ktcc_LBB46_49
cstr_ccat:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov rbx, rdi
        movsxd r12, dword[rdi]
        lea r15d, [r12 + 1]
        cmp r15d, dword[rdi + 16]
        jle ktcc_LBB47_2
        mov rdi, rbx
        mov esi, r15d
        call cstr_realloc
ktcc_LBB47_2:
        mov rax, qword[rbx + 8]
        mov byte[rax + r12], r14b
        mov dword[rbx], r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tcc_open_bf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        test edx, edx
        mov eax, 8192
        cmovne eax, edx
        movsxd rdi, eax
        add rdi, 1096
        call tcc_mallocz
        mov r12, rax
        add rax, 1088
        mov qword[r12], rax
        movsxd rax, ebx
        lea rax, [r12 + rax + 1088]
        mov qword[r12 + 8], rax
        mov byte[rax], 92
        lea rdi, [r12 + 60]
        mov esi, 1024
        mov rdx, r14
        call pstrcpy
        mov dword[r12 + 32], 1
        mov rax, qword[r15 + 832]
        mov qword[r12 + 48], rax
        or dword[r12 + 16], -1
        mov rax, qword[kt_file]
        mov qword[r12 + 24], rax
        mov qword[kt_file], r12
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
next_nomacro1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2120
        mov rax, qword[kt_file]
        mov rbx, qword[rax]
ktcc_LBB49_1:
        lea rsi, [isidnum_table]
        mov rdi, 4294967296
        mov r12d, 268435453
ktcc_LBB49_2:
        mov ecx, -805306368
ktcc_LBB49_3:
        movzx r13d, byte[rbx]
        lea eax, [r13 - 11]
        cmp eax, 3
        jb ktcc_LBB49_13
        lea eax, [r13 - 95]
        cmp eax, 31
        jbe ktcc_LBB49_16
ktcc_LBB49_5:
        cmp r13d, 9
        je ktcc_LBB49_14
        cmp r13d, 10
        je ktcc_LBB49_97
        cmp r13d, 32
        je ktcc_LBB49_14
        cmp r13d, 35
        je ktcc_LBB49_24
        cmp r13d, 47
        je ktcc_LBB49_19
        cmp r13d, 92
        jne ktcc_LBB49_255
        mov r15, rdi
        mov rdi, rbx
        call handle_stray1
        mov rsi, qword[kt_file]
        mov rbx, qword[rsi]
        cmp eax, -1
        je ktcc_LBB49_242
        cmp eax, 92
        lea rsi, [isidnum_table]
        mov rdi, r15
        mov ecx, -805306368
        jne ktcc_LBB49_3
        jmp ktcc_LBB49_357
ktcc_LBB49_13:
        inc rbx
        jmp ktcc_LBB49_3
ktcc_LBB49_14:
        mov dword[tok], r13d
        test byte[parse_flags], 16
        jne ktcc_LBB49_295
ktcc_LBB49_15:
        movzx eax, byte[rbx + 1]
        inc rbx
        test byte[rax + rsi + 1], 1
        jne ktcc_LBB49_15
        jmp ktcc_LBB49_3
ktcc_LBB49_16:
        bt r12d, eax
        jb ktcc_LBB49_358
        bt ecx, eax
        jb ktcc_LBB49_357
        cmp eax, 29
        jne ktcc_LBB49_5
        jmp ktcc_LBB49_350
ktcc_LBB49_19:
        movzx eax, byte[rbx + 1]
        inc rbx
        mov r14, rdi
        cmp eax, 92
        jne ktcc_LBB49_21
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_21:
        cmp eax, 42
        je ktcc_LBB49_99
        cmp eax, 47
        jne ktcc_LBB49_379
        mov rdi, rbx
        xor esi, esi
        call parse_line_comment
        jmp ktcc_LBB49_100
ktcc_LBB49_24:
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_26
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_26:
        mov r12d, dword[tok_flags]
        test r12b, 1
        je ktcc_LBB49_252
        mov ecx, dword[parse_flags]
        test cl, 1
        je ktcc_LBB49_252
        mov rax, qword[kt_file]
        mov qword[rax], rbx
        and r12d, 2
        mov rbx, qword[tcc_state]
        mov qword[rbp - 48], rbx
        mov dword[rbp - 60], ecx
        mov eax, ecx
        and eax, 8
        mov qword[rbp - 88], rax
        add eax, 71
        mov dword[parse_flags], eax
        call next_nomacro
        shr r12d, 1
        lea rax, [rbx + 832]
        mov qword[rbp - 56], rax
        lea rax, [rbx + 576]
        mov qword[rbp - 72], rax
        mov r13d, dword[tok]
ktcc_LBB49_29:
        cmp r13d, 259
        je ktcc_LBB49_43
        cmp r13d, 260
        je ktcc_LBB49_38
        cmp r13d, 316
        je ktcc_LBB49_44
        mov r15b, 1
        lea rbx, [ktcc_L_str_53]
        push 1
        pop r14
        cmp r13d, 317
        je ktcc_LBB49_45
        cmp r13d, 318
        jne ktcc_LBB49_101
        mov rbx, qword[rbp - 56]
        mov rax, qword[rbx]
        cmp rax, qword[rbp - 72]
        je ktcc_LBB49_434
        mov eax, dword[rax - 4]
        cmp eax, 2
        jge ktcc_LBB49_435
        cmp eax, 1
        je ktcc_LBB49_52
        call expr_preprocess
        mov r14d, eax
        mov rax, qword[rbx]
        jmp ktcc_LBB49_41
ktcc_LBB49_38:
        mov rbx, qword[rbp - 56]
        mov rax, qword[rbx]
        cmp rax, qword[rbp - 72]
        je ktcc_LBB49_436
        mov r14d, dword[rax - 4]
        test r14b, 2
        jne ktcc_LBB49_437
        xor r14d, 3
ktcc_LBB49_41:
        mov dword[rax - 4], r14d
        mov rax, qword[kt_file]
        mov rcx, qword[rax + 48]
        add rcx, 4
        cmp qword[rbx], rcx
        jne ktcc_LBB49_51
        and dword[rax + 40], 0
        jmp ktcc_LBB49_51
ktcc_LBB49_43:
        call expr_preprocess
        mov r14d, eax
        jmp ktcc_LBB49_49
ktcc_LBB49_44:
        xor r15d, r15d
        lea rbx, [ktcc_L_str_16]
        xor r14d, r14d
ktcc_LBB49_45:
        call next_nomacro
        mov edi, dword[tok]
        cmp edi, 255
        jle ktcc_LBB49_432
        and r12b, r15b
        cmp r12b, 1
        jne ktcc_LBB49_48
        mov rax, qword[kt_file]
        mov dword[rax + 40], edi
ktcc_LBB49_48:
        call define_find
        xor ecx, ecx
        test rax, rax
        setne cl
        xor r14d, ecx
ktcc_LBB49_49:
        mov rdx, qword[rbp - 56]
        mov rax, qword[rdx]
        cmp rax, rdx
        jae ktcc_LBB49_428
        lea rcx, [rax + 4]
        mov qword[rdx], rcx
        mov dword[rax], r14d
ktcc_LBB49_51:
        test r14b, 1
        jne ktcc_LBB49_240
ktcc_LBB49_52:
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        xor r14d, r14d
ktcc_LBB49_53:
        xor ebx, ebx
ktcc_LBB49_54:
        xor r15d, r15d
ktcc_LBB49_55:
        mov r12d, r15d
ktcc_LBB49_56:
        movzx esi, byte[rax]
        lea ecx, [rsi - 11]
        cmp ecx, 3
        jb ktcc_LBB49_62
        cmp esi, 9
        je ktcc_LBB49_62
        cmp esi, 32
        je ktcc_LBB49_62
        cmp esi, 92
        jne ktcc_LBB49_65
        mov rcx, qword[kt_file]
        mov qword[rcx], rax
        call handle_eob
        cmp eax, 92
        je ktcc_LBB49_63
        cmp eax, -1
        jne ktcc_LBB49_64
        jmp ktcc_LBB49_423
ktcc_LBB49_62:
        inc rax
        jmp ktcc_LBB49_56
ktcc_LBB49_63:
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        movzx eax, byte[rax]
        mov dword[kt_ch], eax
        call handle_stray_noerror
ktcc_LBB49_64:
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        jmp ktcc_LBB49_56
ktcc_LBB49_65:
        cmp esi, 10
        je ktcc_LBB49_95
        cmp esi, 34
        je ktcc_LBB49_73
        cmp esi, 35
        je ktcc_LBB49_76
        cmp esi, 39
        je ktcc_LBB49_73
        cmp esi, 47
        jne ktcc_LBB49_74
        test r12d, r12d
        jne ktcc_LBB49_74
        mov rcx, qword[kt_file]
        mov qword[rcx], rax
        movzx eax, byte[rax]
        mov dword[kt_ch], eax
        call minp
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        mov bl, 1
        mov ecx, dword[kt_ch]
        cmp ecx, 47
        je ktcc_LBB49_93
        mov r15d, 0
        cmp ecx, 42
        jne ktcc_LBB49_55
        jmp ktcc_LBB49_94
ktcc_LBB49_73:
        test r12d, r12d
        je ktcc_LBB49_79
ktcc_LBB49_74:
        inc rax
ktcc_LBB49_75:
        mov bl, 1
        mov r15d, r12d
        jmp ktcc_LBB49_55
ktcc_LBB49_76:
        inc rax
        test bl, 1
        je ktcc_LBB49_80
        mov bl, 1
        test byte[parse_flags], 8
        mov r15d, r12d
        je ktcc_LBB49_55
        mov rdi, rax
        xor esi, esi
        call parse_line_comment
        mov r15d, r12d
        jmp ktcc_LBB49_55
ktcc_LBB49_79:
        xor r15d, r15d
        mov rdi, rax
        xor edx, edx
        call parse_pp_string
        mov bl, 1
        jmp ktcc_LBB49_55
ktcc_LBB49_80:
        mov rcx, qword[kt_file]
        mov qword[rcx], rax
        call next_nomacro
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        mov r13d, dword[tok]
        test r14d, r14d
        je ktcc_LBB49_84
        lea ecx, [r13 - 316]
        cmp ecx, 2
        jb ktcc_LBB49_86
        cmp r13d, 319
        je ktcc_LBB49_87
        cmp r13d, 259
        je ktcc_LBB49_86
        jmp ktcc_LBB49_89
ktcc_LBB49_84:
        lea ecx, [r13 - 259]
        cmp ecx, 60
        ja ktcc_LBB49_89
        mov rdx, 432345564227567617
        bt rdx, rcx
        jae ktcc_LBB49_88
ktcc_LBB49_86:
        inc r14d
        jmp ktcc_LBB49_75
ktcc_LBB49_87:
        dec r14d
        jmp ktcc_LBB49_75
ktcc_LBB49_88:
        mov rdx, 1729382256910270466
        bt rdx, rcx
        jb ktcc_LBB49_96
ktcc_LBB49_89:
        mov ecx, r13d
        and ecx, -2
        mov bl, 1
        push 1
        pop rdx
        mov r15d, edx
        cmp ecx, 322
        je ktcc_LBB49_55
        xor ebx, ebx
        mov r15d, 0
        cmp r13d, 10
        je ktcc_LBB49_55
        test byte[parse_flags], 8
        mov bl, 1
        mov r15d, r12d
        je ktcc_LBB49_55
        mov rdi, rax
        xor esi, esi
        call parse_line_comment
        jmp ktcc_LBB49_75
ktcc_LBB49_93:
        mov rdi, rax
        push 1
        pop rsi
        call parse_line_comment
        jmp ktcc_LBB49_54
ktcc_LBB49_94:
        mov rdi, rax
        push 1
        pop rsi
        call parse_comment
        jmp ktcc_LBB49_54
ktcc_LBB49_95:
        mov rcx, qword[kt_file]
        inc dword[rcx + 32]
        inc rax
        jmp ktcc_LBB49_53
ktcc_LBB49_96:
        xor r12d, r12d
        jmp ktcc_LBB49_29
ktcc_LBB49_97:
        mov rax, qword[kt_file]
        inc dword[rax + 32]
        or byte[tok_flags], 1
        inc rbx
        mov edx, dword[parse_flags]
ktcc_LBB49_98:
        test dl, 4
        je ktcc_LBB49_3
        jmp ktcc_LBB49_422
ktcc_LBB49_99:
        mov rdi, rbx
        xor esi, esi
        call parse_comment
ktcc_LBB49_100:
        mov rbx, rax
        mov dword[tok], 32
        mov rax, qword[tcc_state]
        cmp dword[rax + 3120], 0
        lea rsi, [isidnum_table]
        mov rdi, r14
        mov ecx, -805306368
        jne ktcc_LBB49_3
        jmp ktcc_LBB49_378
ktcc_LBB49_101:
        lea eax, [r13 - 314]
        cmp eax, 2
        jb ktcc_LBB49_111
        lea eax, [r13 - 322]
        cmp eax, 2
        jb ktcc_LBB49_114
        cmp r13d, 10
        je ktcc_LBB49_241
        cmp r13d, 190
        je ktcc_LBB49_142
        cmp r13d, 325
        je ktcc_LBB49_125
        cmp r13d, 319
        je ktcc_LBB49_132
        cmp r13d, 321
        je ktcc_LBB49_138
        cmp r13d, 324
        je ktcc_LBB49_140
        cmp r13d, 313
        jne ktcc_LBB49_150
        call next_nomacro
        call parse_define
        jmp ktcc_LBB49_240
ktcc_LBB49_111:
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        movzx eax, byte[rax]
        mov dword[kt_ch], eax
        call skip_spaces
        mov eax, dword[kt_ch]
        cmp eax, 60
        je ktcc_LBB49_154
        cmp eax, 34
        lea rbx, [rbp - 1119]
        lea r15, [rbp - 1120]
        lea r12, [rbp - 2160]
        jne ktcc_LBB49_191
        mov al, 1
        mov dword[rbp - 56], eax
        push 34
        pop rbx
        jmp ktcc_LBB49_155
ktcc_LBB49_114:
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        movzx eax, byte[rax]
        mov dword[kt_ch], eax
        call skip_spaces
        lea r14, [rbp - 1120]
        mov rbx, r14
ktcc_LBB49_115:
        mov eax, dword[kt_ch]
        cmp eax, -1
        je ktcc_LBB49_122
        cmp eax, 10
        je ktcc_LBB49_122
        mov rcx, rbx
        sub rcx, r14
        cmp rcx, 1022
        ja ktcc_LBB49_119
        mov byte[rbx], al
        inc rbx
        mov eax, dword[kt_ch]
ktcc_LBB49_119:
        cmp eax, 92
        jne ktcc_LBB49_121
        call handle_stray_noerror
        mov eax, eax
        add rbx, rax
        dec rbx
        jmp ktcc_LBB49_115
ktcc_LBB49_121:
        call inp
        jmp ktcc_LBB49_115
ktcc_LBB49_122:
        mov qword[rbp - 80], rbx
        mov byte[rbx], 0
        cmp r13d, 322
        je ktcc_LBB49_440
        lea rdi, [ktcc_L_str_62]
        mov rsi, r14
ktcc_LBB49_124:
        xor eax, eax
        call tcc_warning
        jmp ktcc_LBB49_240
ktcc_LBB49_125:
        call next_nomacro
        mov r14d, dword[tok]
        mov eax, r14d
        and eax, -2
        cmp eax, 378
        jne ktcc_LBB49_198
        call next
        cmp dword[tok], 40
        jne ktcc_LBB49_443
        call next
        cmp dword[tok], 185
        jne ktcc_LBB49_443
        mov rdi, qword[tokc+8]
        mov esi, dword[tokc]
        dec esi
        call tok_alloc
        mov ebx, dword[rax + 40]
        call next
        cmp dword[tok], 41
        jne ktcc_LBB49_443
        cmp r14d, 378
        jne ktcc_LBB49_208
ktcc_LBB49_130:
        mov edi, ebx
        call define_find
        test rax, rax
        jne ktcc_LBB49_213
        mov edi, ebx
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call define_push
        jmp ktcc_LBB49_130
ktcc_LBB49_132:
        mov rdx, qword[rbp - 56]
        mov rcx, qword[rdx]
        mov rax, qword[kt_file]
        cmp rcx, qword[rax + 48]
        jbe ktcc_LBB49_445
        add rcx, -4
        mov qword[rdx], rcx
        mov edx, dword[rax + 40]
        test edx, edx
        je ktcc_LBB49_240
        cmp rcx, qword[rax + 48]
        jne ktcc_LBB49_240
        mov dword[rax + 44], edx
        and dword[rax + 40], 0
        mov eax, 319
ktcc_LBB49_136:
        cmp eax, 10
        je ktcc_LBB49_214
        call next_nomacro
        mov eax, dword[tok]
        jmp ktcc_LBB49_136
ktcc_LBB49_138:
        call next_nomacro
        mov edi, dword[tok]
        call define_find
        test rax, rax
        je ktcc_LBB49_240
        mov rdi, rax
        call define_undef
        jmp ktcc_LBB49_240
ktcc_LBB49_140:
        call next
        cmp dword[tok], 181
        jne ktcc_LBB49_442
        mov r14, qword[tokc]
        jmp ktcc_LBB49_143
ktcc_LBB49_142:
        mov rdi, qword[tokc+8]
        lea rsi, [rbp - 80]
        push 10
        pop rdx
        call strtoul
        mov r14, rax
ktcc_LBB49_143:
        call next
        mov eax, dword[tok]
        cmp eax, 10
        je ktcc_LBB49_146
        cmp eax, 185
        jne ktcc_LBB49_197
        mov rdi, qword[kt_file]
        add rdi, 60
        mov rdx, qword[tokc+8]
        mov esi, 1024
        call pstrcpy
        dec r14d
ktcc_LBB49_146:
        mov rdi, qword[kt_file]
        cmp dword[rdi + 16], 0
        jle ktcc_LBB49_148
        mov eax, dword[rdi + 32]
        sub eax, r14d
        add dword[total_lines], eax
ktcc_LBB49_148:
        mov dword[rdi + 32], r14d
        mov rax, qword[rbp - 48]
        cmp dword[rax + 108], 0
        je ktcc_LBB49_240
        add rdi, 60
        mov esi, 130
        xor edx, edx
        xor ecx, ecx
        call put_stabs
        jmp ktcc_LBB49_240
ktcc_LBB49_150:
        cmp r13d, 33
        sete al
        cmp dword[rbp - 88], 0
        jne ktcc_LBB49_153
        and r12b, al
        jne ktcc_LBB49_153
        mov edi, r13d
        lea rsi, [tokc]
        call get_tok_str
        lea rdi, [ktcc_L_str_63]
        mov rsi, rax
        xor eax, eax
        call tcc_warning
ktcc_LBB49_153:
        mov rax, qword[kt_file]
        mov rdi, qword[rax]
        xor esi, esi
        call parse_line_comment
        mov rcx, qword[kt_file]
        mov qword[rcx], rax
        jmp ktcc_LBB49_241
ktcc_LBB49_154:
        mov dword[rbp - 56], 0
        push 62
        pop rbx
        lea r15, [rbp - 1120]
        lea r12, [rbp - 2160]
ktcc_LBB49_155:
        call inp
        mov r14, r15
ktcc_LBB49_156:
        mov eax, dword[kt_ch]
        cmp eax, ebx
        je ktcc_LBB49_164
        cmp eax, -1
        je ktcc_LBB49_164
        cmp eax, 10
        je ktcc_LBB49_164
        mov rcx, r14
        sub rcx, r15
        cmp rcx, 1022
        ja ktcc_LBB49_161
        mov byte[r14], al
        inc r14
        mov eax, dword[kt_ch]
ktcc_LBB49_161:
        cmp eax, 92
        jne ktcc_LBB49_163
        call handle_stray_noerror
        mov eax, eax
        add r14, rax
        dec r14
        jmp ktcc_LBB49_156
ktcc_LBB49_163:
        call inp
        jmp ktcc_LBB49_156
ktcc_LBB49_164:
        mov qword[rbp - 80], r14
        mov byte[r14], 0
        call minp
ktcc_LBB49_165:
        mov r14, qword[rbp - 48]
        lea rax, [r14 + 568]
        mov rcx, qword[r14 + 568]
        cmp rcx, rax
        jae ktcc_LBB49_441
        mov rax, qword[kt_file]
        mov qword[rcx], rax
        xor r13d, r13d
        cmp dword[tok], 315
        jne ktcc_LBB49_168
        mov r13d, dword[rax + 56]
ktcc_LBB49_168:
        mov eax, dword[r14 + 184]
        mov ecx, dword[r14 + 200]
        lea ebx, [rax + rcx]
        add ebx, 2
ktcc_LBB49_169:
        cmp r13d, ebx
        jge ktcc_LBB49_429
        cmp r13d, 1
        je ktcc_LBB49_174
        test r13d, r13d
        jne ktcc_LBB49_179
        cmp byte[rbp - 1120], 47
        jne ktcc_LBB49_187
        mov byte[rbp - 2160], 0
        jmp ktcc_LBB49_184
ktcc_LBB49_174:
        cmp byte[rbp - 56], 0
        je ktcc_LBB49_187
        mov r15, qword[kt_file]
        lea r14, [r15 + 60]
        mov rdi, r14
        xor esi, esi
        call strchr
        mov rcx, rax
        sub rcx, r15
        add rcx, -60
ktcc_LBB49_176:
        mov r12, rcx
        cmp rax, r14
        jbe ktcc_LBB49_178
        cmp byte[rax - 1], 47
        lea rax, [rax - 1]
        lea rcx, [r12 - 1]
        jne ktcc_LBB49_176
ktcc_LBB49_178:
        lea r15, [rbp - 2160]
        mov rdi, r15
        mov rsi, r14
        mov rdx, r12
        call memcpy
        mov byte[rbp + r12 - 2160], 0
        mov r12, r15
        lea r15, [rbp - 1120]
        mov r14, qword[rbp - 48]
        jmp ktcc_LBB49_184
ktcc_LBB49_179:
        lea eax, [r13 - 2]
        mov ecx, eax
        sub ecx, dword[r14 + 184]
        js ktcc_LBB49_181
        mov eax, ecx
        shl rax, 3
        add rax, qword[r14 + 192]
        jmp ktcc_LBB49_182
ktcc_LBB49_181:
        cdqe
        shl rax, 3
        add rax, qword[r14 + 176]
ktcc_LBB49_182:
        mov rdx, qword[rax]
        test rdx, rdx
        je ktcc_LBB49_187
        mov rdi, r12
        mov esi, 1024
        call pstrcpy
        mov rdi, r12
        mov esi, 1024
        lea rdx, [ktcc_L_str_50]
        call pstrcat
ktcc_LBB49_184:
        mov rdi, r12
        mov esi, 1024
        mov rdx, r15
        call pstrcat
        mov rdi, r14
        mov rsi, r12
        call search_cached_include
        test rax, rax
        je ktcc_LBB49_186
        mov edi, dword[rax]
        call define_find
        test rax, rax
        jne ktcc_LBB49_240
ktcc_LBB49_186:
        mov rdi, r14
        mov rsi, r12
        call tcc_open
        test eax, eax
        jns ktcc_LBB49_188
ktcc_LBB49_187:
        inc r13d
        jmp ktcc_LBB49_169
ktcc_LBB49_188:
        inc r13d
        mov rax, qword[kt_file]
        mov dword[rax + 56], r13d
        mov rbx, r14
        add r14, 296
        mov rdi, r12
        lea r12, [rbx + 304]
        call tcc_strdup
        mov rdi, r14
        mov rsi, r12
        mov rdx, rax
        call dynarray_add
        add qword[rbx + 568], 8
        cmp dword[rbx + 108], 0
        je ktcc_LBB49_190
        mov rdi, qword[kt_file]
        add rdi, 60
        mov esi, 130
        xor edx, edx
        xor ecx, ecx
        call put_stabs
ktcc_LBB49_190:
        or byte[tok_flags], 3
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        movzx eax, byte[rax]
        mov dword[kt_ch], eax
        jmp ktcc_LBB49_241
ktcc_LBB49_191:
        call next
        mov byte[rbp - 1120], 0
        mov edi, dword[tok]
        cmp edi, 185
        jne ktcc_LBB49_195
        mov eax, 185
ktcc_LBB49_193:
        cmp eax, 185
        jne ktcc_LBB49_200
        mov rdx, qword[tokc+8]
        mov rdi, r15
        mov esi, 1024
        call pstrcat
        call next
        mov eax, dword[tok]
        jmp ktcc_LBB49_193
ktcc_LBB49_195:
        cmp edi, 10
        je ktcc_LBB49_202
        lea rsi, [tokc]
        call get_tok_str
        mov rdi, r15
        mov esi, 1024
        mov rdx, rax
        call pstrcat
        call next
        mov edi, dword[tok]
        jmp ktcc_LBB49_195
ktcc_LBB49_197:
        test byte[parse_flags], 8
        jne ktcc_LBB49_240
        jmp ktcc_LBB49_442
ktcc_LBB49_198:
        cmp r14d, 380
        jne ktcc_LBB49_206
        lea rbx, [rbp - 2160]
        mov rdi, rbx
        lea rsi, [ktcc_L_str_290]
        call strcpy
        mov rsi, qword[kt_file]
        add rsi, 60
        mov rdi, rbx
        call strcat
        mov r14, qword[kt_file]
        add r14, 60
        mov rdi, rbx
        call strlen
        mov rdi, rbx
        mov esi, eax
        call tok_alloc
        mov edx, dword[rax + 40]
        mov rdi, qword[rbp - 48]
        mov rsi, r14
        call add_cached_include
        jmp ktcc_LBB49_240
ktcc_LBB49_200:
        cmp eax, 10
        jne ktcc_LBB49_438
        mov al, 1
        mov dword[rbp - 56], eax
        jmp ktcc_LBB49_165
ktcc_LBB49_202:
        mov rdi, r15
        call strlen
        cmp eax, 2
        jl ktcc_LBB49_438
        cmp byte[rbp - 1120], 60
        jne ktcc_LBB49_438
        lea ecx, [rax - 1]
        cmp byte[rbp + rcx - 1120], 62
        jne ktcc_LBB49_438
        mov rcx, 4294967296
        lea r14d, [rcx + rax]
        add r14d, -2
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r14
        call memmove
        mov byte[rbp + r14 - 1120], 0
        mov dword[rbp - 56], 0
        jmp ktcc_LBB49_165
ktcc_LBB49_206:
        mov rax, qword[rbp - 48]
        cmp qword[rax + 272], 0
        push 10
        pop rbx
        je ktcc_LBB49_216
        push 32
        pop rdi
        call unget_tok
        mov edi, 325
        call unget_tok
        push 35
        pop rdi
        call unget_tok
        mov edi, ebx
        call unget_tok
        jmp ktcc_LBB49_240
ktcc_LBB49_208:
        lea rax, [define_stack]
ktcc_LBB49_209:
        mov rax, qword[rax]
        test rax, rax
        je ktcc_LBB49_215
        cmp dword[rax], ebx
        jne ktcc_LBB49_212
        cmp qword[rax + 32], rax
        je ktcc_LBB49_223
ktcc_LBB49_212:
        add rax, 48
        jmp ktcc_LBB49_209
ktcc_LBB49_213:
        mov rcx, rax
        jmp ktcc_LBB49_224
ktcc_LBB49_214:
        or byte[tok_flags], 4
        jmp ktcc_LBB49_241
ktcc_LBB49_215:
        lea rdi, [ktcc_L_str_289]
        xor eax, eax
        call tcc_warning
        jmp ktcc_LBB49_240
ktcc_LBB49_216:
        cmp r14d, 376
        je ktcc_LBB49_225
        cmp r14d, 375
        jne ktcc_LBB49_228
        call next
        push 40
        pop rdi
        call skip
        mov eax, dword[tok]
        cmp eax, 41
        je ktcc_LBB49_230
        cmp eax, 655
        je ktcc_LBB49_231
        cmp eax, 659
        jne ktcc_LBB49_233
        call next
        mov rdx, qword[rbp - 48]
        mov rax, qword[rdx + 2936]
        lea rcx, [rdx + 2900]
        cmp rax, rcx
        jbe ktcc_LBB49_446
        add rax, -4
        mov qword[rdx + 2936], rax
        jmp ktcc_LBB49_238
ktcc_LBB49_223:
        xor ecx, ecx
ktcc_LBB49_224:
        mov qword[rax + 32], rcx
        mov rcx, qword[rax + 16]
        test rcx, rcx
        cmove rax, rcx
        mov rcx, qword[table_ident]
        add ebx, -256
        movsxd rdx, ebx
        mov rcx, qword[rcx + 8*rdx]
        mov qword[rcx + 8], rax
        jmp ktcc_LBB49_240
ktcc_LBB49_225:
        call next
        push 40
        pop rdi
        call skip
        mov r14d, dword[tok]
        cmp r14d, 377
        jne ktcc_LBB49_228
        call next
        push 44
        pop rdi
        call skip
        cmp dword[tok], 185
        jne ktcc_LBB49_443
        mov rdi, qword[tokc+8]
        call tcc_strdup
        mov rsi, qword[rbp - 48]
        lea rdi, [rsi + 2944]
        add rsi, 2952
        mov rdx, rax
        call dynarray_add
        call next
        jmp ktcc_LBB49_238
ktcc_LBB49_228:
        mov rax, qword[rbp - 48]
        cmp dword[rax + 92], 0
        je ktcc_LBB49_240
        mov edi, r14d
        lea rsi, [tokc]
        call get_tok_str
        lea rdi, [ktcc_L_str_292]
        mov rsi, rax
        jmp ktcc_LBB49_124
ktcc_LBB49_230:
        xor ebx, ebx
        jmp ktcc_LBB49_237
ktcc_LBB49_231:
        call next
        mov rdx, qword[rbp - 48]
        mov rax, qword[rdx + 2936]
        lea rcx, [rdx + 2928]
        cmp rax, rcx
        jae ktcc_LBB49_446
        add rax, 4
        mov qword[rdx + 2936], rax
        push 44
        pop rdi
        call skip
        mov eax, dword[tok]
ktcc_LBB49_233:
        cmp eax, 181
        jne ktcc_LBB49_443
        mov ebx, dword[tokc]
        lea eax, [rbx - 17]
        cmp eax, -16
        jb ktcc_LBB49_443
        lea eax, [rbx + 31]
        test eax, ebx
        jne ktcc_LBB49_443
        call next
ktcc_LBB49_237:
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 2936]
        mov dword[rax], ebx
ktcc_LBB49_238:
        cmp dword[tok], 41
        je ktcc_LBB49_240
        jmp ktcc_LBB49_443
ktcc_LBB49_239:
        call next_nomacro
ktcc_LBB49_240:
        cmp dword[tok], 10
        jne ktcc_LBB49_239
ktcc_LBB49_241:
        mov edx, dword[rbp - 60]
        mov dword[parse_flags], edx
        mov rax, qword[kt_file]
        mov rbx, qword[rax]
        lea rsi, [isidnum_table]
        mov rdi, 4294967296
        mov r12d, 268435453
        mov ecx, -805306368
        jmp ktcc_LBB49_98
ktcc_LBB49_242:
        mov r14, qword[tcc_state]
        mov eax, dword[parse_flags]
        test al, 4
        je ktcc_LBB49_244
        mov ecx, dword[tok_flags]
        test cl, 8
        je ktcc_LBB49_421
ktcc_LBB49_244:
        test al, 1
        je ktcc_LBB49_381
        mov rax, qword[r14 + 832]
        cmp rax, qword[rsi + 48]
        jne ktcc_LBB49_433
        lea rax, [r14 + 312]
        cmp qword[r14 + 568], rax
        je ktcc_LBB49_381
        mov ecx, dword[tok_flags]
        mov eax, ecx
        and eax, -9
        mov dword[tok_flags], eax
        mov rax, r14
        test cl, 4
        je ktcc_LBB49_249
        mov edx, dword[rsi + 44]
        add rsi, 60
        mov rdi, r14
        call add_cached_include
        and byte[tok_flags], -5
        mov rax, qword[tcc_state]
ktcc_LBB49_249:
        cmp dword[rax + 108], 0
        je ktcc_LBB49_251
        xor edi, edi
        mov esi, 162
        xor edx, edx
        xor ecx, ecx
        call put_stabs
ktcc_LBB49_251:
        call tcc_close
        add qword[r14 + 568], -8
        mov rax, qword[kt_file]
        mov rbx, qword[rax]
        lea rsi, [isidnum_table]
        mov rdi, r15
        jmp ktcc_LBB49_2
ktcc_LBB49_252:
        cmp eax, 35
        je ktcc_LBB49_382
        test byte[parse_flags], 8
        je ktcc_LBB49_383
        dec rbx
        mov rdi, rbx
        xor esi, esi
        call parse_line_comment
        mov rbx, rax
        jmp ktcc_LBB49_1
ktcc_LBB49_255:
        lea eax, [r13 - 77]
        cmp eax, 14
        jb ktcc_LBB49_358
        lea eax, [r13 - 65]
        cmp eax, 11
        jb ktcc_LBB49_358
        lea eax, [r13 - 48]
        cmp eax, 10
        jb ktcc_LBB49_283
        lea eax, [r13 - 40]
        cmp eax, 2
        jb ktcc_LBB49_357
        lea eax, [r13 - 58]
        cmp eax, 2
        jb ktcc_LBB49_357
        lea eax, [r13 - 63]
        cmp eax, 2
        jb ktcc_LBB49_357
        cmp r13d, 33
        je ktcc_LBB49_296
        cmp r13d, 34
        je ktcc_LBB49_294
        cmp r13d, 36
        je ktcc_LBB49_330
        cmp r13d, 37
        je ktcc_LBB49_336
        cmp r13d, 38
        je ktcc_LBB49_310
        cmp r13d, 39
        je ktcc_LBB49_294
        cmp r13d, 42
        je ktcc_LBB49_315
        cmp r13d, 43
        je ktcc_LBB49_305
        cmp r13d, 44
        je ktcc_LBB49_357
        cmp r13d, 45
        je ktcc_LBB49_324
        cmp r13d, 46
        je ktcc_LBB49_344
        cmp r13d, 60
        je ktcc_LBB49_300
        cmp r13d, 61
        je ktcc_LBB49_332
        cmp r13d, 62
        je ktcc_LBB49_319
        cmp r13d, 76
        je ktcc_LBB49_340
        cmp r13d, 91
        je ktcc_LBB49_357
        cmp r13d, 93
        je ktcc_LBB49_357
        cmp r13d, 94
        jne ktcc_LBB49_355
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_281
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_281:
        cmp eax, 61
        jne ktcc_LBB49_386
        inc rbx
        mov dword[tok], 222
        jmp ktcc_LBB49_377
ktcc_LBB49_283:
        and dword[tokcstr], 0
ktcc_LBB49_284:
        lea r14, [tokcstr]
        mov r12, 8800387991553
ktcc_LBB49_285:
        mov r15d, r13d
        mov rdi, r14
        mov esi, r13d
        call cstr_ccat
        movzx r13d, byte[rbx + 1]
        inc rbx
        cmp r13d, 92
        jne ktcc_LBB49_287
        mov rdi, rbx
        call handle_stray1
        mov r13d, eax
        mov rax, qword[kt_file]
        mov rbx, qword[rax]
ktcc_LBB49_287:
        lea eax, [r13 + 1]
        lea rcx, [isidnum_table]
        mov al, byte[rax + rcx]
        and al, 6
        cmp r13d, 46
        je ktcc_LBB49_285
        test al, al
        jne ktcc_LBB49_285
        cmp r13d, 45
        je ktcc_LBB49_291
        cmp r13d, 43
        jne ktcc_LBB49_293
ktcc_LBB49_291:
        add r15d, -69
        cmp r15d, 43
        ja ktcc_LBB49_293
        bt r12, r15
        jb ktcc_LBB49_285
ktcc_LBB49_293:
        lea rdi, [tokcstr]
        xor esi, esi
        call cstr_ccat
        mov eax, dword[tokcstr]
        mov dword[tokc], eax
        mov rax, qword[tokcstr+8]
        mov qword[tokc+8], rax
        mov rax, qword[tokcstr+24]
        mov qword[tokc+16], rax
        mov dword[tok], 190
        jmp ktcc_LBB49_377
ktcc_LBB49_294:
        and dword[tokcstr], 0
        jmp ktcc_LBB49_395
ktcc_LBB49_295:
        inc rbx
        jmp ktcc_LBB49_378
ktcc_LBB49_296:
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_298
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_298:
        cmp eax, 61
        jne ktcc_LBB49_384
        inc rbx
        mov dword[tok], 149
        jmp ktcc_LBB49_377
ktcc_LBB49_300:
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_302
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_302:
        cmp eax, 60
        je ktcc_LBB49_401
        cmp eax, 61
        jne ktcc_LBB49_407
        inc rbx
        mov dword[tok], 158
        jmp ktcc_LBB49_377
ktcc_LBB49_305:
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_307
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_307:
        cmp eax, 61
        je ktcc_LBB49_405
        cmp eax, 43
        jne ktcc_LBB49_412
        inc rbx
        mov dword[tok], 164
        jmp ktcc_LBB49_377
ktcc_LBB49_310:
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_312
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_312:
        cmp eax, 61
        je ktcc_LBB49_406
        cmp eax, 38
        jne ktcc_LBB49_413
        inc rbx
        mov dword[tok], 160
        jmp ktcc_LBB49_377
ktcc_LBB49_315:
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_317
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_317:
        cmp eax, 61
        jne ktcc_LBB49_385
        inc rbx
        mov dword[tok], 170
        jmp ktcc_LBB49_377
ktcc_LBB49_319:
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_321
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_321:
        cmp eax, 62
        je ktcc_LBB49_408
        cmp eax, 61
        jne ktcc_LBB49_414
        inc rbx
        mov dword[tok], 157
        jmp ktcc_LBB49_377
ktcc_LBB49_324:
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_326
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_326:
        cmp eax, 62
        je ktcc_LBB49_418
        cmp eax, 61
        je ktcc_LBB49_417
        cmp eax, 45
        jne ktcc_LBB49_419
        inc rbx
        mov dword[tok], 162
        jmp ktcc_LBB49_377
ktcc_LBB49_330:
        test byte[isidnum_table+37], 2
        je ktcc_LBB49_357
        test byte[parse_flags], 8
        je ktcc_LBB49_358
        jmp ktcc_LBB49_357
ktcc_LBB49_332:
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_334
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_334:
        cmp eax, 61
        jne ktcc_LBB49_387
        inc rbx
        mov dword[tok], 148
        jmp ktcc_LBB49_377
ktcc_LBB49_336:
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_338
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_338:
        cmp eax, 61
        jne ktcc_LBB49_388
        inc rbx
        mov dword[tok], 165
        jmp ktcc_LBB49_377
ktcc_LBB49_340:
        movzx eax, byte[rbx + 1]
        lea ecx, [rax - 34]
        cmp ecx, 58
        ja ktcc_LBB49_358
        mov rdx, 288230376151711777
        bt rdx, rcx
        jae ktcc_LBB49_358
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_391
        mov rdi, rbx
        call handle_stray1
        mov r13d, eax
        mov rax, qword[kt_file]
        mov rbx, qword[rax]
        jmp ktcc_LBB49_392
ktcc_LBB49_344:
        movzx r14d, byte[rbx + 1]
        inc rbx
        cmp r14d, 92
        jne ktcc_LBB49_346
        mov r14, rdi
        mov rdi, rbx
        call handle_stray1
        mov rdi, r14
        mov r14d, eax
        mov rax, qword[kt_file]
        mov rbx, qword[rax]
ktcc_LBB49_346:
        lea eax, [r14 - 58]
        cmp eax, -10
        jae ktcc_LBB49_389
        test byte[parse_flags], 8
        lea rsi, [isidnum_table]
        je ktcc_LBB49_396
        lea eax, [r14 + 1]
        test byte[rax + rsi], 6
        je ktcc_LBB49_396
        mov byte[rbx - 1], 46
        dec rbx
        jmp ktcc_LBB49_358
ktcc_LBB49_350:
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_352
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_352:
        cmp eax, 61
        je ktcc_LBB49_415
        cmp eax, 124
        jne ktcc_LBB49_416
        inc rbx
        mov dword[tok], 161
        jmp ktcc_LBB49_377
ktcc_LBB49_355:
        test r13b, r13b
        js ktcc_LBB49_358
        test byte[parse_flags], 8
        je ktcc_LBB49_444
ktcc_LBB49_357:
        mov dword[tok], r13d
        inc rbx
        jmp ktcc_LBB49_377
ktcc_LBB49_358:
        add r13d, 33
        push 1
        pop r15
        mov r12, rdi
ktcc_LBB49_359:
        movzx eax, byte[rbx + r15]
        test byte[rax + rsi + 1], 6
        je ktcc_LBB49_361
        imul ecx, r13d, 33
        shr r13d, 27
        add r13d, ecx
        add r13d, eax
        inc r15
        add r12, rdi
        jmp ktcc_LBB49_359
ktcc_LBB49_361:
        lea r14, [rbx + r15]
        cmp eax, 92
        jne ktcc_LBB49_364
        and dword[tokcstr], 0
        lea rdi, [tokcstr]
        mov rsi, rbx
        mov edx, r15d
        call cstr_cat
        movzx r13d, byte[rbx + r15]
        cmp r13d, 92
        jne ktcc_LBB49_369
        mov rdi, r14
        call handle_stray1
        mov r13d, eax
        mov rax, qword[kt_file]
        mov rbx, qword[rax]
        jmp ktcc_LBB49_370
ktcc_LBB49_364:
        and r13d, 16383
        lea rax, [hash_ident]
        lea rdi, [rax + 8*r13]
        sar r12, 32
ktcc_LBB49_365:
        mov r13, qword[rdi]
        test r13, r13
        je ktcc_LBB49_368
        mov rdi, r13
        cmp dword[r13 + 44], r15d
        jne ktcc_LBB49_365
        lea rdi, [r13 + 48]
        mov rsi, rbx
        mov rdx, r12
        call memcmp
        mov rdi, r13
        test eax, eax
        jne ktcc_LBB49_365
        jmp ktcc_LBB49_376
ktcc_LBB49_368:
        mov rsi, rbx
        mov edx, r15d
        call tok_alloc_new
        jmp ktcc_LBB49_375
ktcc_LBB49_369:
        mov rbx, r14
ktcc_LBB49_370:
        lea r15, [tokcstr]
        mov r14, rbx
ktcc_LBB49_371:
        lea eax, [r13 + 1]
        lea rcx, [isidnum_table]
        test byte[rax + rcx], 6
        je ktcc_LBB49_374
        mov rdi, r15
        mov esi, r13d
        call cstr_ccat
        movzx r13d, byte[r14 + 1]
        inc r14
        cmp r13d, 92
        jne ktcc_LBB49_371
        mov rdi, r14
        call handle_stray1
        mov r13d, eax
        mov rax, qword[kt_file]
        mov r14, qword[rax]
        jmp ktcc_LBB49_371
ktcc_LBB49_374:
        mov rdi, qword[tokcstr+8]
        mov esi, dword[tokcstr]
        call tok_alloc
ktcc_LBB49_375:
        mov r13, rax
ktcc_LBB49_376:
        mov eax, dword[r13 + 40]
        mov dword[tok], eax
        mov rbx, r14
ktcc_LBB49_377:
        and dword[tok_flags], 0
ktcc_LBB49_378:
        mov rax, qword[kt_file]
        mov qword[rax], rbx
        add rsp, 2120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB49_379:
        cmp eax, 61
        jne ktcc_LBB49_390
        inc rbx
        mov dword[tok], 175
        jmp ktcc_LBB49_377
ktcc_LBB49_381:
        or dword[tok], -1
        jmp ktcc_LBB49_377
ktcc_LBB49_382:
        inc rbx
        mov dword[tok], 202
        jmp ktcc_LBB49_377
ktcc_LBB49_383:
        mov dword[tok], 35
        jmp ktcc_LBB49_377
ktcc_LBB49_384:
        mov dword[tok], 33
        jmp ktcc_LBB49_377
ktcc_LBB49_385:
        mov dword[tok], 42
        jmp ktcc_LBB49_377
ktcc_LBB49_386:
        mov dword[tok], 94
        jmp ktcc_LBB49_377
ktcc_LBB49_387:
        mov dword[tok], 61
        jmp ktcc_LBB49_377
ktcc_LBB49_388:
        mov dword[tok], 37
        jmp ktcc_LBB49_377
ktcc_LBB49_389:
        and dword[tokcstr], 0
        lea rdi, [tokcstr]
        push 46
        pop rsi
        call cstr_ccat
        mov r13d, r14d
        jmp ktcc_LBB49_284
ktcc_LBB49_390:
        mov dword[tok], 47
        jmp ktcc_LBB49_377
ktcc_LBB49_391:
        mov r13d, eax
ktcc_LBB49_392:
        cmp r13d, 34
        je ktcc_LBB49_394
        cmp r13d, 39
        jne ktcc_LBB49_420
ktcc_LBB49_394:
        and dword[tokcstr], 0
        lea rdi, [tokcstr]
        push 76
        pop rsi
        call cstr_ccat
ktcc_LBB49_395:
        lea r14, [tokcstr]
        mov rdi, r14
        mov esi, r13d
        call cstr_ccat
        mov rdi, rbx
        mov esi, r13d
        mov rdx, r14
        call parse_pp_string
        mov rbx, rax
        mov rdi, r14
        mov esi, r13d
        call cstr_ccat
        mov rdi, r14
        xor esi, esi
        call cstr_ccat
        mov eax, dword[tokcstr]
        mov dword[tokc], eax
        mov rax, qword[tokcstr+8]
        mov qword[tokc+8], rax
        mov rax, qword[tokcstr+24]
        mov qword[tokc+16], rax
        mov dword[tok], 191
        jmp ktcc_LBB49_377
ktcc_LBB49_396:
        cmp r14d, 46
        jne ktcc_LBB49_427
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_399
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_399:
        cmp eax, 46
        jne ktcc_LBB49_426
        inc rbx
        mov dword[tok], 200
        jmp ktcc_LBB49_377
ktcc_LBB49_401:
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_403
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_403:
        cmp eax, 61
        jne ktcc_LBB49_424
        inc rbx
        mov dword[tok], 129
        jmp ktcc_LBB49_377
ktcc_LBB49_405:
        inc rbx
        mov dword[tok], 171
        jmp ktcc_LBB49_377
ktcc_LBB49_406:
        inc rbx
        mov dword[tok], 166
        jmp ktcc_LBB49_377
ktcc_LBB49_407:
        mov dword[tok], 156
        jmp ktcc_LBB49_377
ktcc_LBB49_408:
        movzx eax, byte[rbx + 1]
        inc rbx
        cmp eax, 92
        jne ktcc_LBB49_410
        mov rdi, rbx
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rbx, qword[rcx]
ktcc_LBB49_410:
        cmp eax, 61
        jne ktcc_LBB49_425
        inc rbx
        mov dword[tok], 130
        jmp ktcc_LBB49_377
ktcc_LBB49_412:
        mov dword[tok], 43
        jmp ktcc_LBB49_377
ktcc_LBB49_413:
        mov dword[tok], 38
        jmp ktcc_LBB49_377
ktcc_LBB49_414:
        mov dword[tok], 159
        jmp ktcc_LBB49_377
ktcc_LBB49_415:
        inc rbx
        mov dword[tok], 252
        jmp ktcc_LBB49_377
ktcc_LBB49_416:
        mov dword[tok], 124
        jmp ktcc_LBB49_377
ktcc_LBB49_417:
        inc rbx
        mov dword[tok], 173
        jmp ktcc_LBB49_377
ktcc_LBB49_418:
        inc rbx
        mov dword[tok], 199
        jmp ktcc_LBB49_377
ktcc_LBB49_419:
        mov dword[tok], 45
        jmp ktcc_LBB49_377
ktcc_LBB49_420:
        and dword[tokcstr], 0
        lea rdi, [tokcstr]
        push 76
        pop rsi
        call cstr_ccat
        jmp ktcc_LBB49_370
ktcc_LBB49_421:
        or ecx, 8
        mov dword[tok_flags], ecx
ktcc_LBB49_422:
        mov dword[tok], 10
        jmp ktcc_LBB49_378
ktcc_LBB49_423:
        lea rdi, [ktcc_L_str_288]
        call expect
ktcc_LBB49_424:
        mov dword[tok], 1
        jmp ktcc_LBB49_377
ktcc_LBB49_425:
        mov dword[tok], 2
        jmp ktcc_LBB49_377
ktcc_LBB49_426:
        mov byte[rbx - 1], 46
        dec rbx
ktcc_LBB49_427:
        mov dword[tok], 46
        jmp ktcc_LBB49_377
ktcc_LBB49_428:
        lea rdi, [ktcc_L_str_54]
        jmp ktcc_LBB49_439
ktcc_LBB49_429:
        lea rdi, [ktcc_L_str_51]
ktcc_LBB49_430:
        lea rsi, [rbp - 1120]
        jmp ktcc_LBB49_431
ktcc_LBB49_432:
        lea rdi, [ktcc_L_str_52]
        mov rsi, rbx
ktcc_LBB49_431:
        xor eax, eax
        call tcc_error
ktcc_LBB49_433:
        lea rdi, [ktcc_L_str_45]
        jmp ktcc_LBB49_439
ktcc_LBB49_434:
        lea rdi, [ktcc_L_str_57]
        jmp ktcc_LBB49_439
ktcc_LBB49_435:
        lea rdi, [ktcc_L_str_58]
        jmp ktcc_LBB49_439
ktcc_LBB49_436:
        lea rdi, [ktcc_L_str_55]
        jmp ktcc_LBB49_439
ktcc_LBB49_437:
        lea rdi, [ktcc_L_str_56]
        jmp ktcc_LBB49_439
ktcc_LBB49_438:
        lea rdi, [ktcc_L_str_48]
ktcc_LBB49_439:
        xor eax, eax
        call tcc_error
ktcc_LBB49_440:
        lea rdi, [ktcc_L_str_61]
        jmp ktcc_LBB49_430
ktcc_LBB49_441:
        lea rdi, [ktcc_L_str_49]
        jmp ktcc_LBB49_439
ktcc_LBB49_442:
        lea rdi, [ktcc_L_str_60]
        jmp ktcc_LBB49_439
ktcc_LBB49_443:
        lea rdi, [ktcc_L_str_293]
        jmp ktcc_LBB49_439
ktcc_LBB49_444:
        lea rdi, [ktcc_L_str_46]
        mov esi, r13d
        xor eax, eax
        call tcc_error
ktcc_LBB49_445:
        lea rdi, [ktcc_L_str_59]
        jmp ktcc_LBB49_439
ktcc_LBB49_446:
        lea rdi, [ktcc_L_str_291]
        jmp ktcc_LBB49_439
tcc_close:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[kt_file]
        mov edi, dword[rbx + 16]
        test edi, edi
        jle ktcc_LBB50_2
        call close
        mov eax, dword[rbx + 32]
        add dword[total_lines], eax
ktcc_LBB50_2:
        mov rax, qword[rbx + 24]
        mov qword[kt_file], rax
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp free
cstr_free:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[cstr_alloc]
        mov rsi, qword[rbx + 24]
        call tal_free_impl
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp cstr_new
patch_dynsym_undef:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rsi + 8]
        mov rax, rcx
ktcc_LBB52_1:
        add rcx, qword[rsi]
ktcc_LBB52_2:
        add rax, 24
        cmp rax, rcx
        jae ktcc_LBB52_6
        cmp word[rax + 6], 0
        jne ktcc_LBB52_2
        mov dl, byte[rax + 4]
        and dl, -16
        cmp dl, 32
        jne ktcc_LBB52_2
        and qword[rax + 8], 0
        mov rcx, qword[rsi + 8]
        jmp ktcc_LBB52_1
ktcc_LBB52_6:
        pop rbp
        ret
gen_le64:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call g
        mov rdi, rbx
        shr rdi, 8
        call g
        mov rdi, rbx
        shr rdi, 16
        call g
        mov rdi, rbx
        shr rdi, 24
        call g
        mov rdi, rbx
        shr rdi, 32
        call g
        mov rdi, rbx
        sar rdi, 40
        call g
        mov rdi, rbx
        sar rdi, 48
        call g
        sar rbx, 56
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp g
g:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        mov eax, dword[ind]
        lea r14d, [rax + 1]
        movsxd rsi, r14d
        mov rdi, qword[cur_text_section]
        cmp qword[rdi + 16], rsi
        jae ktcc_LBB54_2
        call section_realloc
        mov rdi, qword[cur_text_section]
        mov eax, dword[ind]
ktcc_LBB54_2:
        mov rcx, qword[rdi + 8]
        cdqe
        mov byte[rcx + rax], bl
        mov dword[ind], r14d
        pop rbx
        pop r14
        pop rbp
        ret
orex:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, ecx
        mov eax, esi
        not eax
        and eax, 48
        cmovne eax, esi
        mov ecx, edx
        not ecx
        and ecx, 48
        cmovne ecx, edx
        mov edx, ecx
        or edx, eax
        and edx, 8
        or edx, edi
        je ktcc_LBB55_2
        shr eax, 3
        and eax, 1
        shr ecx, 1
        and ecx, 4
        or ecx, eax
        lea edi, [rcx + 8*rdi]
        or edi, 64
        call o
ktcc_LBB55_2:
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp o
o:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
ktcc_LBB56_1:
        test ebx, ebx
        je ktcc_LBB56_3
        mov edi, ebx
        call g
        shr ebx, 8
        jmp ktcc_LBB56_1
ktcc_LBB56_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
get_file_info:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp stat
is_dir:
        push rbp
        mov rbp, rsp
        mov eax, 16384
        and eax, dword[rdi + 8]
        pop rbp
        ret
is_same_file:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi + 16]
        xor eax, eax
        cmp rcx, qword[rsi + 16]
        jne ktcc_LBB59_2
        mov rcx, qword[rdi + 24]
        xor eax, eax
        cmp rcx, qword[rsi + 24]
        sete al
ktcc_LBB59_2:
        pop rbp
        ret
compiler_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 8856
        mov rbx, rdi
        cmp qword[tcc_state], 0
        je ktcc_LBB60_8
        and qword[tcc_state], 0
        xor edi, edi
        call free_defines
ktcc_LBB60_2:
        cmp qword[macro_stack], 0
        je ktcc_LBB60_4
        call end_macro
        jmp ktcc_LBB60_2
ktcc_LBB60_4:
        and qword[macro_ptr], 0
        mov r14d, -256
        add r14d, dword[tok_ident]
        xor r15d, r15d
        test r14d, r14d
        cmovle r14d, r15d
ktcc_LBB60_5:
        cmp r14, r15
        je ktcc_LBB60_7
        mov rdi, qword[toksym_alloc]
        mov rax, qword[table_ident]
        mov rsi, qword[rax + 8*r15]
        call tal_free_impl
        inc r15
        jmp ktcc_LBB60_5
ktcc_LBB60_7:
        mov rdi, qword[table_ident]
        call free
        and qword[table_ident], 0
        lea rdi, [tokcstr]
        call cstr_free
        lea rdi, [cstr_buf]
        call cstr_free
        mov rdi, qword[tokstr_buf]
        call tok_str_free
        mov rdi, qword[toksym_alloc]
        call tal_delete
        and qword[toksym_alloc], 0
        mov rdi, qword[tokstr_alloc]
        call tal_delete
        and qword[tokstr_alloc], 0
        mov rdi, qword[cstr_alloc]
        call tal_delete
        and qword[cstr_alloc], 0
        lea rdi, [sym_pools]
        lea rsi, [nb_sym_pools]
        call dynarray_reset
        and qword[sym_free_first], 0
ktcc_LBB60_8:
        mov edi, 3152
        call tcc_mallocz
        mov r13, rax
        test rax, rax
        je ktcc_LBB60_27
        mov qword[tcc_state], r13
        mov rdi, qword[r13 + 32]
        call free
        lea rdi, [ktcc_L_str_301]
        call tcc_strdup
        mov qword[r13 + 32], rax
        and dword[r13 + 56], 0
        xor ecx, ecx
        lea rax, [isidnum_table]
        mov rdx, 4294982144
ktcc_LBB60_10:
        cmp rcx, 129
        je ktcc_LBB60_17
        lea rdi, [rcx - 1]
        cmp edi, 32
        ja ktcc_LBB60_14
        mov sil, 1
        mov r8d, edi
        bt rdx, r8
        jae ktcc_LBB60_14
ktcc_LBB60_13:
        mov byte[rcx + rax], sil
        inc rcx
        jmp ktcc_LBB60_10
ktcc_LBB60_14:
        mov sil, 2
        cmp rcx, 96
        je ktcc_LBB60_13
        and edi, -33
        add edi, -91
        cmp edi, -27
        ja ktcc_LBB60_13
        lea esi, [rcx - 59]
        cmp esi, -10
        setae sil
        shl sil, 2
        jmp ktcc_LBB60_13
ktcc_LBB60_17:
        xor ecx, ecx
ktcc_LBB60_18:
        cmp rcx, 128
        je ktcc_LBB60_20
        mov byte[rcx + rax + 129], 2
        inc rcx
        jmp ktcc_LBB60_18
ktcc_LBB60_20:
        lea rdi, [toksym_alloc]
        mov esi, 256
        mov edx, 786432
        call tal_new
        lea rdi, [tokstr_alloc]
        mov esi, 128
        mov edx, 786432
        call tal_new
        lea rdi, [cstr_alloc]
        mov esi, 1024
        mov edx, 262144
        call tal_new
        lea rdi, [hash_ident]
        mov edx, 131072
        xor esi, esi
        call memset
        lea r15, [cstr_buf]
        mov rdi, r15
        call cstr_new
        mov rdi, r15
        mov esi, 1024
        call cstr_realloc
        xorps xmm0, xmm0
        movups dqword[tokstr_buf], xmm0
        lea rdi, [tokstr_buf]
        or dword[tokstr_buf+16], -1
        mov esi, 256
        call tok_str_realloc
        mov dword[tok_ident], 256
        lea rdi, [tcc_keywords]
ktcc_LBB60_21:
        cmp byte[rdi], 0
        je ktcc_LBB60_26
        lea r14, [rdi + 1]
        mov al, 1
        xor esi, esi
ktcc_LBB60_23:
        test al, al
        je ktcc_LBB60_25
        mov al, byte[r14]
        inc r14
        inc esi
        jmp ktcc_LBB60_23
ktcc_LBB60_25:
        call tok_alloc
        mov rdi, r14
        jmp ktcc_LBB60_21
ktcc_LBB60_26:
        lea rax, [r13 + 312]
        mov qword[r13 + 568], rax
        mov edi, 326
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call define_push
        mov edi, 327
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call define_push
        mov edi, 328
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call define_push
        mov edi, 329
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call define_push
        lea rsi, [ktcc_L_str_81]
        lea r15, [rbp - 4768]
        mov rdi, r15
        mov edx, 926
        xor eax, eax
        call sprintf
        lea rsi, [ktcc_L_str_302]
        mov rdi, r13
        mov rdx, r15
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_303]
        mov rdi, r13
        xor edx, edx
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_304]
        lea rdx, [ktcc_L_str_305]
        mov rdi, r13
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_9]
        mov rdi, r13
        xor edx, edx
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_306]
        mov rdi, r13
        xor edx, edx
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_11]
        mov rdi, r13
        xor edx, edx
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_12]
        mov rdi, r13
        xor edx, edx
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_13]
        mov rdi, r13
        xor edx, edx
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_307]
        lea rdx, [ktcc_L_str_308]
        mov rdi, r13
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_309]
        lea rdx, [ktcc_L_str_138]
        mov rdi, r13
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_310]
        lea rdx, [ktcc_L_str_137]
        mov rdi, r13
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_311]
        lea rdx, [ktcc_L_str_312]
        mov rdi, r13
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_313]
        lea rdx, [ktcc_L_str_314]
        mov rdi, r13
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_315]
        lea rdx, [ktcc_L_str_316]
        mov rdi, r13
        call tcc_define_symbol
        lea rsi, [r13 + 224]
        lea rdx, [r13 + 232]
        lea rcx, [ktcc_L_str_317]
        mov rdi, r13
        call tcc_split_path
        lea rdi, [r13 + 2976]
        lea rsi, [r13 + 2984]
        xor edx, edx
        call dynarray_add
        lea rsi, [ktcc_L_str_318]
        push 6
        pop rcx
        mov rdi, r13
        push 1
        pop r14
        mov edx, r14d
        call new_section
        mov qword[text_section], rax
        lea rsi, [ktcc_L_str_319]
        push 3
        pop r15
        mov rdi, r13
        mov edx, r14d
        mov ecx, r15d
        call new_section
        mov qword[data_section], rax
        lea rsi, [ktcc_L_str_320]
        push 8
        pop rdx
        mov rdi, r13
        mov ecx, r15d
        call new_section
        mov qword[bss_section], rax
        lea rsi, [ktcc_L_str_321]
        lea rcx, [ktcc_L_str_322]
        lea r8, [ktcc_L_str_323]
        mov rdi, r13
        xor edx, edx
        call new_symtab
        mov qword[symtab_section], rax
        mov rcx, qword[rax + 88]
        mov qword[strtab_section], rcx
        mov qword[r13 + 3064], rax
        lea rsi, [ktcc_L_str_324]
        lea rcx, [ktcc_L_str_325]
        lea r8, [ktcc_L_str_326]
        mov rdi, r13
        mov edx, -2147483648
        call new_symtab
        mov qword[r13 + 3048], rax
        mov dword[r13 + 28], r14d
        mov dword[r13 + 12], r14d
        mov dword[r13 + 104], r14d
ktcc_LBB60_27:
        mov dword[r13 + 56], 4
        mov dword[r13 + 8], 1
        lea r15, [ktcc_L_str_9]
        mov rdi, r15
        call tcc_undefine_symbol
        lea rdx, [ktcc_L_str_10]
        mov rdi, r13
        mov rsi, r15
        call tcc_define_symbol
        lea rdi, [ktcc_L_str_11]
        call tcc_undefine_symbol
        lea rdi, [ktcc_L_str_12]
        call tcc_undefine_symbol
        lea rdi, [ktcc_L_str_13]
        call tcc_undefine_symbol
        lea rsi, [ktcc_L_str_14]
        lea rdx, [ktcc_L_str_15]
        mov rdi, r13
        call tcc_define_symbol
        test rbx, rbx
        lea rdi, [ktcc_L_str_16]
        cmovne rdi, rbx
        call tcc_strdup
        lea r12, [rbp - 144]
        mov qword[r12], rax
        lea rax, [r13 + 176]
        mov qword[rbp - 56], rax
        lea rax, [r13 + 184]
        mov qword[rbp - 72], rax
        xor ebx, ebx
        xor r14d, r14d
        mov qword[rbp - 48], r13
ktcc_LBB60_28:
        mov rdi, r12
        call argument
        test rax, rax
        je ktcc_LBB60_56
        mov r13, rax
        cmp byte[rax], 45
        jne ktcc_LBB60_40
        movsx r15d, byte[r13 + 1]
        test r15d, r15d
        je ktcc_LBB60_32
        lea rdi, [ktcc_L_str_18]
        mov esi, r15d
        call strchr
        test rax, rax
        jne ktcc_LBB60_42
ktcc_LBB60_32:
        mov rdi, r13
        lea rsi, [ktcc_L_str_20]
        call strcmp
        test eax, eax
        je ktcc_LBB60_37
        mov rdi, r13
        lea rsi, [ktcc_L_str_21]
        call strcmp
        test eax, eax
        je ktcc_LBB60_38
        mov rdi, r13
        lea rsi, [ktcc_L_str_22]
        call strcmp
        test eax, eax
        je ktcc_LBB60_39
        mov rdi, r13
        lea rsi, [ktcc_L_str_23]
        call strcmp
        test eax, eax
        jne ktcc_LBB60_75
        mov rax, qword[rbp - 48]
        mov dword[rax + 100], 1
        jmp ktcc_LBB60_28
ktcc_LBB60_37:
        mov rax, qword[rbp - 48]
        inc dword[rax]
        jmp ktcc_LBB60_28
ktcc_LBB60_38:
        mov rax, qword[rbp - 48]
        mov dword[rax + 104], 1
        jmp ktcc_LBB60_28
ktcc_LBB60_39:
        mov rax, qword[rbp - 48]
        mov dword[rax + 96], 1
        jmp ktcc_LBB60_28
ktcc_LBB60_40:
        cmp ebx, 64
        jae ktcc_LBB60_220
        mov eax, ebx
        inc rbx
        mov qword[rbp + 8*rax - 656], r13
        jmp ktcc_LBB60_28
ktcc_LBB60_42:
        cmp byte[r13 + 2], 0
        je ktcc_LBB60_44
        mov rax, r13
        add rax, 2
        jmp ktcc_LBB60_47
ktcc_LBB60_44:
        mov rdi, r12
        call argument
        test rax, rax
        je ktcc_LBB60_221
        cmp byte[rax], 0
        je ktcc_LBB60_221
        mov r15b, byte[r13 + 1]
ktcc_LBB60_47:
        cmp r15b, 111
        cmove r14, rax
        cmp r15b, 73
        mov qword[rbp - 64], rax
        jne ktcc_LBB60_49
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rbp - 72]
        mov rcx, rax
        call tcc_split_path
        mov rax, qword[rbp - 64]
        mov r15b, byte[r13 + 1]
ktcc_LBB60_49:
        cmp r15b, 85
        jne ktcc_LBB60_51
        mov rdi, rax
        call tcc_undefine_symbol
        mov rax, qword[rbp - 64]
        mov r15b, byte[r13 + 1]
ktcc_LBB60_51:
        cmp r15b, 68
        mov r13, qword[rbp - 48]
        jne ktcc_LBB60_28
        mov rdi, rax
        push 61
        pop rsi
        call strchr
        test rax, rax
        je ktcc_LBB60_54
        mov rdx, rax
        inc rdx
        mov byte[rax], 0
        jmp ktcc_LBB60_55
ktcc_LBB60_54:
        xor edx, edx
ktcc_LBB60_55:
        mov rdi, r13
        mov rsi, qword[rbp - 64]
        call tcc_define_symbol
        jmp ktcc_LBB60_28
ktcc_LBB60_56:
        test ebx, ebx
        je ktcc_LBB60_77
        test r14, r14
        jne ktcc_LBB60_62
        mov r15, qword[rbp - 656]
        mov rdi, r15
        call strlen
        lea rdi, [rax + 5]
        call tcc_malloc
        mov r14, rax
        mov rdi, rax
        mov rsi, r15
        call strcpy
        push 46
        pop rsi
        mov rdi, r14
        call strrchr
        mov r15, rax
        push 47
        pop rsi
        mov rdi, r14
        call strrchr
        test r15, r15
        je ktcc_LBB60_61
        test rax, rax
        sete cl
        cmp rax, r15
        setb al
        or al, cl
        cmp al, 1
        jne ktcc_LBB60_61
        mov byte[r15], 0
ktcc_LBB60_61:
        lea rsi, [ktcc_L_str_28]
        mov rdi, r14
        call strcat
ktcc_LBB60_62:
        lea rsi, [rbp - 4768]
        mov qword[rbp - 88], r14
        mov rdi, r14
        call canonical
        mov rdi, qword[rbp - 48]
        lea rsi, [rdi + 192]
        mov rdx, rdi
        add rdx, 200
        lea rcx, [ktcc_L_str_29]
        call tcc_split_path
        lea r14, [rbp - 656]
        lea r15, [rbp - 8880]
        mov r13, qword[rbp - 48]
ktcc_LBB60_63:
        sub rbx, 1
        jb ktcc_LBB60_68
        mov r12, qword[r14]
        mov rdi, r12
        mov rsi, r15
        call canonical
        lea rdi, [rbp - 4768]
        mov rsi, r15
        call strcmp
        test eax, eax
        je ktcc_LBB60_217
        mov rdi, r13
        mov rsi, r12
        call tcc_open
        test eax, eax
        js ktcc_LBB60_218
        mov rdi, r13
        call tcc_compile
        test eax, eax
        jne ktcc_LBB60_74
        call tcc_close
        add r14, 8
        jmp ktcc_LBB60_63
ktcc_LBB60_68:
        lea rbx, [runtime_source]
        mov rdi, rbx
        call strlen
        mov r15, rax
        lea rsi, [ktcc_L_str_337]
        mov r13, qword[rbp - 48]
        mov rdi, r13
        mov edx, r15d
        call tcc_open_bf
        mov edi, 1088
        add rdi, qword[kt_file]
        movsxd rdx, r15d
        mov rsi, rbx
        call memcpy
        mov rdi, r13
        call tcc_compile
        mov ebx, eax
        call tcc_close
        test ebx, ebx
        push 1
        pop rbx
        jne ktcc_LBB60_78
        mov rax, 4299161600
        mov rdi, qword[symtab_section]
        lea rsi, [rax + 112]
        lea rax, [ktcc_L_str_338]
        mov qword[rsp], rax
        push 18
        pop rcx
        xor edx, edx
        xor r8d, r8d
        mov r9d, 65521
        call add_elf_sym
        mov rax, qword[symtab_section]
        mov rdx, qword[rax + 8]
        mov rsi, qword[bss_section]
        mov r8, rdx
ktcc_LBB60_70:
        mov rcx, qword[rax]
        lea r9, [rdx + rcx]
        add r8, 24
ktcc_LBB60_71:
        cmp r8, r9
        jae ktcc_LBB60_79
        lea rdi, [r8 + 24]
        cmp word[r8 + 6], -14
        mov r8, rdi
        jne ktcc_LBB60_71
        mov rcx, qword[rdi - 16]
        mov rdx, qword[rsi]
        add rdx, rcx
        dec rdx
        neg rcx
        and rcx, rdx
        mov qword[rdi - 16], rcx
        movzx edx, word[rsi + 28]
        mov word[rdi - 18], dx
        add rcx, qword[rdi - 8]
        mov qword[rsi], rcx
        mov rdx, qword[rax + 8]
        add rdi, -24
        mov r8, rdi
        jmp ktcc_LBB60_70
ktcc_LBB60_74:
        push 1
        pop rbx
        jmp ktcc_LBB60_78
ktcc_LBB60_75:
        lea rsi, [ktcc_L_str_24]
        mov rdi, r13
        call strcmp
        test eax, eax
        je ktcc_LBB60_77
        lea rsi, [ktcc_L_str_25]
        mov rdi, r13
        call strcmp
        test eax, eax
        jne ktcc_LBB60_224
ktcc_LBB60_77:
        lea rdi, [ktcc_L_str_27]
        xor ebx, ebx
        xor eax, eax
        call printf
ktcc_LBB60_78:
        mov eax, ebx
        add rsp, 8856
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB60_79:
        mov rsi, rdx
ktcc_LBB60_80:
        add rcx, rdx
        mov rdx, rsi
ktcc_LBB60_81:
        lea rsi, [rdx + 24]
        cmp rsi, rcx
        jae ktcc_LBB60_84
        cmp word[rdx + 30], 0
        mov rdx, rsi
        je ktcc_LBB60_81
        mov byte[rsi + 5], 2
        mov rcx, qword[rax]
        mov rdx, qword[rax + 8]
        jmp ktcc_LBB60_80
ktcc_LBB60_84:
        push 1
        pop rbx
ktcc_LBB60_85:
        movsxd r14, dword[r13 + 2984]
        cmp rbx, r14
        jge ktcc_LBB60_130
        mov rax, qword[r13 + 2976]
        mov rcx, qword[rax + 8*rbx]
        cmp dword[rcx + 32], 4
        jne ktcc_LBB60_88
        mov rax, qword[rcx + 88]
        cmp rax, qword[symtab_section]
        je ktcc_LBB60_89
ktcc_LBB60_88:
        inc rbx
        jmp ktcc_LBB60_85
ktcc_LBB60_89:
        mov rax, qword[rcx + 8]
        mov rdx, rax
        mov qword[rbp - 136], rbx
        mov qword[rbp - 72], rcx
ktcc_LBB60_90:
        add rax, qword[rcx]
        cmp rdx, rax
        jae ktcc_LBB60_88
        mov r14, qword[rdx + 8]
        cmp r14d, 42
        ja ktcc_LBB60_129
        mov r15d, r14d
        mov rax, 6597073961496
        bt rax, r15
        jae ktcc_LBB60_129
        mov rax, qword[symtab_section]
        mov r12, r14
        sar r12, 32
        imul r13, r12, 24
        mov rax, qword[rax + 8]
        add rax, r13
        cmp r14d, 4
        jne ktcc_LBB60_96
        test byte[rax + 5], 3
        je ktcc_LBB60_96
        mov rax, -4294967296
        and r14, rax
        or r14, 2
        mov qword[rdx + 8], r14
        jmp ktcc_LBB60_129
ktcc_LBB60_96:
        mov rdi, qword[rbp - 48]
        cmp qword[rdi + 3008], 0
        mov qword[rbp - 56], rdx
        jne ktcc_LBB60_98
        call build_got
        mov rdx, qword[rbp - 56]
        mov rax, qword[symtab_section]
        mov rax, qword[rax + 8]
        add rax, r13
ktcc_LBB60_98:
        mov qword[rbp - 64], r13
        cmp r14d, 42
        ja ktcc_LBB60_129
        mov rcx, 6597069767192
        bt rcx, r15
        jae ktcc_LBB60_129
        cmp r14d, 4
        sete byte[rbp - 104]
        mov rcx, qword[rax + 16]
        mov qword[rbp - 96], rcx
        movzx eax, byte[rax + 4]
        mov dword[rbp - 80], eax
        mov rdi, qword[rbp - 48]
        cmp qword[rdi + 3008], 0
        jne ktcc_LBB60_102
        call build_got
        mov rdx, qword[rbp - 56]
ktcc_LBB60_102:
        mov r13, r14
        shr r13, 32
        cmp r14d, 4
        jne ktcc_LBB60_108
        mov r15, qword[rbp - 48]
        cmp qword[r15 + 3016], 0
        jne ktcc_LBB60_105
        mov rdi, r15
        lea rsi, [ktcc_L_str_349]
        push 1
        pop rdx
        push 6
        pop rcx
        call new_section
        mov rdx, qword[rbp - 56]
        mov qword[r15 + 3016], rax
        mov dword[rax + 48], 4
ktcc_LBB60_105:
        cmp dword[r15 + 3032], r13d
        jle ktcc_LBB60_111
        mov rax, qword[r15 + 3024]
        shl r12, 4
        mov rcx, qword[rax + r12 + 8]
        test rcx, rcx
        jne ktcc_LBB60_128
        add r12, rax
        jmp ktcc_LBB60_115
ktcc_LBB60_108:
        mov rax, qword[rbp - 48]
        cmp dword[rax + 3032], r13d
        jle ktcc_LBB60_111
        mov rax, qword[rax + 3024]
        shl r12, 4
        cmp qword[rax + r12], 0
        jne ktcc_LBB60_129
        add r12, rax
        jmp ktcc_LBB60_114
ktcc_LBB60_111:
        push 1
        pop rax
ktcc_LBB60_112:
        mov r15d, eax
        lea eax, [r15 + r15]
        cmp r15d, r13d
        jle ktcc_LBB60_112
        mov rbx, qword[rbp - 48]
        mov rdi, qword[rbx + 3024]
        movsxd rsi, r15d
        shl rsi, 4
        call tcc_realloc
        mov qword[rbx + 3024], rax
        movsxd rdi, dword[rbx + 3032]
        mov ecx, r15d
        sub ecx, edi
        shl rdi, 4
        add rdi, rax
        movsxd rdx, ecx
        shl rdx, 4
        xor esi, esi
        call memset
        shl r12, 4
        add r12, qword[rbx + 3024]
        mov dword[rbx + 3032], r15d
        cmp r14d, 4
        je ktcc_LBB60_115
ktcc_LBB60_114:
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 3008]
        mov rax, qword[rax]
        mov qword[r12], rax
ktcc_LBB60_115:
        mov rax, qword[symtab_section]
        mov rcx, qword[rax + 8]
        mov rax, qword[rax + 88]
        mov rdx, qword[rbp - 64]
        lea r8, [rcx + rdx]
        mov r10d, dword[rcx + rdx]
        add r10, qword[rax + 8]
        mov rsi, qword[rcx + rdx + 8]
        cmp r14d, 4
        mov r15d, 0
        jne ktcc_LBB60_123
        mov rbx, qword[rbp - 48]
        mov rdi, qword[rbx + 3016]
        cmp qword[rdi], 0
        mov qword[rbp - 128], r10
        mov qword[rbp - 120], r8
        mov qword[rbp - 112], rsi
        mov qword[rbp - 64], rdi
        jne ktcc_LBB60_118
        mov rdi, qword[rbp - 64]
        push 16
        pop rsi
        call section_ptr_add
        mov rdi, qword[rbp - 64]
        mov rcx, 2737907098465089023
        mov qword[rax], rcx
        mov dword[rax + 8], 16
ktcc_LBB60_118:
        mov rax, qword[rbx + 3008]
        mov rax, qword[rax + 96]
        test rax, rax
        je ktcc_LBB60_120
        mov rax, qword[rax]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov rbx, rax
        jmp ktcc_LBB60_121
ktcc_LBB60_120:
        xor ebx, ebx
ktcc_LBB60_121:
        mov rax, qword[rdi]
        mov qword[r12 + 8], rax
        mov rdi, qword[rbp - 64]
        push 16
        pop rsi
        call section_ptr_add
        mov rdi, qword[rbp - 64]
        mov word[rax], 9727
        mov rcx, qword[rbp - 48]
        mov rcx, qword[rcx + 3008]
        mov rcx, qword[rcx]
        mov byte[rax + 2], cl
        mov byte[rax + 3], ch
        mov edx, ecx
        shr edx, 16
        mov byte[rax + 4], dl
        shr ecx, 24
        mov byte[rax + 5], cl
        mov byte[rax + 6], 104
        mov byte[rax + 7], bl
        mov byte[rax + 8], bh
        mov ecx, ebx
        shr ecx, 16
        mov byte[rax + 9], cl
        shr ebx, 24
        mov byte[rax + 10], bl
        mov byte[rax + 11], -23
        xor ecx, ecx
        sub ecx, dword[rdi]
        mov dword[rax + 12], ecx
        mov r8, qword[rbp - 120]
        cmp word[r8 + 6], 0
        mov r10, qword[rbp - 128]
        mov rsi, qword[rbp - 112]
        jne ktcc_LBB60_123
        mov rsi, qword[rdi]
        add rsi, -16
ktcc_LBB60_123:
        mov al, byte[rbp - 104]
        mov r15b, al
        or r15d, 6
        mov rbx, qword[rbp - 48]
        mov rdi, qword[rbx + 3056]
        test rdi, rdi
        je ktcc_LBB60_125
        movzx r9d, word[r8 + 6]
        mov qword[rsp], r10
        mov rdx, qword[rbp - 96]
        mov ecx, dword[rbp - 80]
        xor r8d, r8d
        call put_elf_sym
        mov rsi, qword[rbx + 3008]
        mov rdi, qword[rbx + 3056]
        mov rdx, qword[rsi]
        mov ecx, r15d
        mov r8d, eax
        jmp ktcc_LBB60_126
ktcc_LBB60_125:
        mov rdi, qword[symtab_section]
        mov rsi, qword[rbx + 3008]
        mov rdx, qword[rsi]
        mov ecx, r15d
        mov r8d, r13d
ktcc_LBB60_126:
        call put_elf_reloc
        mov rdi, qword[rbx + 3008]
        push 8
        pop rsi
        call section_ptr_add
        and dword[rax], 0
        cmp r14d, 4
        mov rbx, qword[rbp - 136]
        mov rdx, qword[rbp - 56]
        jne ktcc_LBB60_129
        mov rcx, qword[r12 + 8]
ktcc_LBB60_128:
        add qword[rdx + 16], rcx
ktcc_LBB60_129:
        add rdx, 24
        mov rcx, qword[rbp - 72]
        mov rax, qword[rcx + 8]
        mov r13, qword[rbp - 48]
        jmp ktcc_LBB60_90
ktcc_LBB60_130:
        xor r9d, r9d
        mov ebx, 144
        mov rax, 4299161600
        add rax, 2097152
        push 1
        pop rcx
        push 2
        pop rdx
        push 16
        pop rdi
        xor r8d, r8d
        mov qword[rbp - 56], 0
ktcc_LBB60_131:
        cmp r8d, 3
        je ktcc_LBB60_145
        test r8d, r8d
        mov r10, rax
        mov rsi, 4299161600
        cmove r10, rsi
        mov r11, rcx
ktcc_LBB60_133:
        movsxd rsi, r14d
        cmp r11, rsi
        jge ktcc_LBB60_144
        mov rsi, qword[r13 + 2976]
        mov rsi, qword[rsi + 8*r11]
        mov r15d, dword[rsi + 36]
        test r15b, 2
        je ktcc_LBB60_142
        mov r12d, r15d
        and r12d, 1
        cmp dword[rsi + 32], 8
        cmove r12d, edx
        cmp r12d, r8d
        jne ktcc_LBB60_142
        not r15d
        test r15b, 5
        je ktcc_LBB60_216
        mov r15d, dword[rsi + 44]
        cmp r15d, 17
        mov r14d, edi
        cmovae r14d, r15d
        cmp r15d, 2097152
        ja ktcc_LBB60_214
        movsxd r14, r14d
        lea r15, [r14 + 4194303]
        test r15, r14
        jne ktcc_LBB60_214
        test r8d, r8d
        mov r15, r9
        cmove r15, rbx
        add r15, r14
        dec r15
        neg r14
        and r14, r15
        mov r15, qword[rsi]
        add r15, r14
        test r8d, r8d
        cmove rbx, r15
        cmove r15, r9
        add r14, r10
        mov qword[rsi + 64], r14
        cmp rbx, 2097152
        ja ktcc_LBB60_215
        cmp r15, 2027520
        ja ktcc_LBB60_215
        mov r14d, dword[r13 + 2984]
        jmp ktcc_LBB60_143
ktcc_LBB60_142:
        mov r15, r9
ktcc_LBB60_143:
        inc r11
        mov r9, r15
        jmp ktcc_LBB60_133
ktcc_LBB60_144:
        cmp r8d, 1
        mov rsi, qword[rbp - 56]
        cmove rsi, r9
        mov qword[rbp - 56], rsi
        inc r8d
        jmp ktcc_LBB60_131
ktcc_LBB60_145:
        add rbx, 15
        mov rcx, rbx
        and rcx, -16
        mov rax, qword[rbp - 56]
        mov qword[rbp - 72], rcx
        add rax, rcx
        mov qword[rbp - 80], rax
        cmp rax, 2097152
        ja ktcc_LBB60_227
        mov r14, qword[symtab_section]
        mov r12, qword[r14 + 8]
        lea r15, [r12 + 24]
ktcc_LBB60_147:
        mov rax, qword[r14]
        add rax, r12
        cmp r15, rax
        jae ktcc_LBB60_160
        movzx eax, word[r15 + 6]
        test rax, rax
        je ktcc_LBB60_151
        cmp ax, -257
        ja ktcc_LBB60_159
        mov rcx, qword[r13 + 2976]
        mov rax, qword[rcx + 8*rax]
        mov rax, qword[rax + 64]
        add qword[r15 + 8], rax
        jmp ktcc_LBB60_159
ktcc_LBB60_151:
        mov rax, qword[strtab_section]
        mov r12d, dword[r15]
        add r12, qword[rax + 8]
        mov r13, qword[r13 + 3056]
        test r13, r13
        je ktcc_LBB60_154
        mov rdi, r13
        mov rsi, r12
        call find_elf_sym
        test eax, eax
        je ktcc_LBB60_154
        mov rcx, qword[r13 + 8]
        cdqe
        imul rax, rax, 24
        mov rax, qword[rcx + rax + 8]
        mov qword[r15 + 8], rax
        jmp ktcc_LBB60_157
ktcc_LBB60_154:
        mov rdi, r12
        lea rsi, [ktcc_L_str_350]
        call strcmp
        test eax, eax
        je ktcc_LBB60_157
        mov al, byte[r15 + 4]
        and al, -16
        cmp al, 32
        mov r13, qword[rbp - 48]
        jne ktcc_LBB60_158
        and qword[r15 + 8], 0
        jmp ktcc_LBB60_159
ktcc_LBB60_157:
        mov r13, qword[rbp - 48]
        jmp ktcc_LBB60_159
ktcc_LBB60_158:
        lea rdi, [ktcc_L_str_351]
        mov rsi, r12
        xor eax, eax
        call tcc_error_noabort
        mov r14, qword[symtab_section]
ktcc_LBB60_159:
        mov r12, qword[r14 + 8]
        add r15, 24
        jmp ktcc_LBB60_147
ktcc_LBB60_160:
        cmp dword[r13 + 264], 0
        jne ktcc_LBB60_223
        lea rsi, [ktcc_L_str_343]
        mov rdi, r14
        call find_elf_sym
        test eax, eax
        mov r15, 4299161600
        je ktcc_LBB60_222
        cdqe
        imul rax, rax, 24
        mov rcx, qword[r12 + rax + 8]
        lea rdx, [r15 - 1]
        cmp rcx, rdx
        jbe ktcc_LBB60_222
        mov rdx, qword[rbp - 72]
        add rdx, r15
        cmp rcx, rdx
        jae ktcc_LBB60_222
        lea r14, [r12 + rax]
        add r14, 8
        mov rdi, qword[rbp - 80]
        call tcc_mallocz
        mov r12, rax
        call startup_template
        mov edx, 144
        mov rdi, r12
        mov rsi, rax
        call memcpy
        lea rdi, [r12 + 24]
        mov rsi, qword[r14]
        call write64le
        mov rdx, qword[rbp - 72]
        mov rsi, r12
        mov byte[r12 + 32], dl
        mov byte[rsi + 33], bh
        mov eax, ebx
        shr eax, 16
        mov byte[r12 + 34], al
        shr ebx, 24
        mov byte[r12 + 35], bl
        mov rcx, qword[rbp - 56]
        mov byte[r12 + 36], cl
        mov byte[rsi + 37], ch
        mov eax, ecx
        shr eax, 16
        mov byte[r12 + 38], al
        shr ecx, 24
        mov qword[rbp - 56], r12
        mov byte[r12 + 39], cl
        mov rax, -4294967296
        lea rcx, [rax + rdx]
        add rcx, -6291456
        mov qword[rbp - 104], rcx
        push 1
        pop r14
        add r15, 2097151
        mov qword[rbp - 64], r15
        add rax, -4194304
        mov qword[rbp - 96], rax
ktcc_LBB60_165:
        movsxd rax, dword[r13 + 2984]
        cmp r14, rax
        jge ktcc_LBB60_205
        mov rax, qword[r13 + 2976]
        mov rbx, qword[rax + 8*r14]
        test byte[rbx + 36], 2
        je ktcc_LBB60_204
        cmp dword[rbx + 32], 8
        je ktcc_LBB60_204
        cmp qword[rbx], 0
        je ktcc_LBB60_204
        mov r15, qword[rbx + 96]
        test r15, r15
        je ktcc_LBB60_203
        mov qword[rbp - 72], r14
        mov rax, qword[r15 + 8]
        mov r14, rax
        mov r12, rax
ktcc_LBB60_171:
        add rax, qword[r15]
        cmp r12, rax
        jae ktcc_LBB60_201
        mov rdx, qword[r12]
        mov r9, qword[r12 + 8]
        mov rdi, qword[rbx + 8]
        add rdi, rdx
        mov rax, qword[symtab_section]
        mov rax, qword[rax + 8]
        mov rcx, r9
        sar rcx, 32
        imul rsi, rcx, 24
        mov rax, qword[rax + rsi + 8]
        mov r10, qword[r12 + 16]
        lea rsi, [r10 + rax]
        mov r8, qword[rbx + 64]
        add r8, rdx
        cmp r9d, 42
        ja ktcc_LBB60_180
        mov r11d, r9d
        mov r13, 6597069767168
        bt r13, r11
        jb ktcc_LBB60_177
        mov r13d, 3072
        bt r13, r11
        jae ktcc_LBB60_178
        mov rax, qword[rbp - 48]
        cmp dword[rax + 56], 3
        jne ktcc_LBB60_195
        mov qword[r14 + 8], 8
        movsxd rax, dword[rdi]
        add rax, rsi
        mov qword[r14 + 16], rax
        add r14, 24
        jmp ktcc_LBB60_195
ktcc_LBB60_177:
        mov eax, dword[rdi]
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rsi + 3008]
        mov rsi, qword[rsi + 3024]
        mov edx, dword[rdx + 64]
        sub edx, r8d
        shl rcx, 4
        add edx, dword[rsi + rcx]
        add eax, edx
        add eax, -4
        mov dword[rdi], eax
        jmp ktcc_LBB60_200
ktcc_LBB60_178:
        cmp r11, 22
        jne ktcc_LBB60_180
        add esi, dword[rdi]
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 3008]
        sub esi, dword[rax + 64]
        mov dword[rdi], esi
        jmp ktcc_LBB60_200
ktcc_LBB60_180:
        lea r11d, [r9 - 6]
        cmp r11d, 2
        jb ktcc_LBB60_188
        cmp r9d, 4
        je ktcc_LBB60_189
        cmp r9d, 2
        je ktcc_LBB60_190
        cmp r9d, 3
        je ktcc_LBB60_196
        cmp r9d, 1
        jne ktcc_LBB60_200
        mov rax, qword[rbp - 48]
        cmp dword[rax + 56], 3
        jne ktcc_LBB60_198
        mov rax, qword[rax + 3040]
        movsxd rax, dword[rax + 4*rcx]
        mov qword[r14], rdx
        test rax, rax
        je ktcc_LBB60_197
        shl rax, 32
        inc rax
        mov qword[r14 + 8], rax
        mov rax, qword[r12 + 16]
        jmp ktcc_LBB60_193
ktcc_LBB60_188:
        mov rsi, rax
        jmp ktcc_LBB60_199
ktcc_LBB60_189:
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 3016]
        add r10, qword[rax + 64]
        mov rsi, r10
        jmp ktcc_LBB60_194
ktcc_LBB60_190:
        mov rax, qword[rbp - 48]
        cmp dword[rax + 56], 3
        jne ktcc_LBB60_194
        mov rax, qword[rax + 3040]
        movsxd rax, dword[rax + 4*rcx]
        test rax, rax
        je ktcc_LBB60_194
        mov qword[r14], rdx
        shl rax, 32
        or rax, 2
        mov qword[r14 + 8], rax
        movsxd rax, dword[rdi]
ktcc_LBB60_193:
        mov qword[r14 + 16], rax
        add r14, 24
        jmp ktcc_LBB60_200
ktcc_LBB60_194:
        sub rsi, r8
        lea rax, [rsi - 2147483648]
        mov rcx, -4294967296
        cmp rax, rcx
        jb ktcc_LBB60_219
ktcc_LBB60_195:
        add dword[rdi], esi
        jmp ktcc_LBB60_200
ktcc_LBB60_196:
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 3024]
        shl rcx, 4
        mov eax, dword[rax + rcx]
        add dword[rdi], eax
        jmp ktcc_LBB60_200
ktcc_LBB60_197:
        mov qword[r14 + 8], 8
        mov rax, qword[rdi]
        add rax, rsi
        mov qword[r14 + 16], rax
        add r14, 24
ktcc_LBB60_198:
        add rsi, qword[rdi]
ktcc_LBB60_199:
        call write64le
ktcc_LBB60_200:
        add r12, 24
        mov rax, qword[r15 + 8]
        jmp ktcc_LBB60_171
ktcc_LBB60_201:
        test byte[r15 + 36], 2
        mov r13, qword[rbp - 48]
        mov r14, qword[rbp - 72]
        je ktcc_LBB60_203
        mov rax, qword[r13 + 3056]
        mov qword[r15 + 88], rax
ktcc_LBB60_203:
        mov rdi, qword[rbx + 64]
        cmp rdi, qword[rbp - 64]
        mov rax, qword[rbp - 96]
        cmova rax, qword[rbp - 104]
        add rdi, qword[rbp - 56]
        add rdi, rax
        mov rdx, qword[rbx]
        mov rsi, qword[rbx + 8]
        call memcpy
ktcc_LBB60_204:
        inc r14
        jmp ktcc_LBB60_165
ktcc_LBB60_205:
        cmp dword[r13 + 264], 0
        jne ktcc_LBB60_223
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, qword[rbp - 88]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne ktcc_LBB60_211
        push 11
        pop rbx
        push 7
        pop r14
        mov rax, qword[rbp - 80]
        mov r13d, eax
ktcc_LBB60_208:
        test r13d, r13d
        je ktcc_LBB60_212
        mov eax, 16384
        cmp r13d, eax
        mov r15d, 16384
        cmovb r15d, r13d
        mov rdi, rbx
        mov rsi, r14
        mov r12, qword[rbp - 56]
        mov rdx, r12
        mov rcx, r15
        xor r8d, r8d
        call native_call
        sub r13d, r15d
        add r12, r15
        mov qword[rbp - 56], r12
        test rax, rax
        je ktcc_LBB60_208
ktcc_LBB60_210:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
ktcc_LBB60_211:
        lea rdi, [ktcc_L_str_345]
        mov rsi, qword[rbp - 88]
        jmp ktcc_LBB60_226
ktcc_LBB60_212:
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
        jne ktcc_LBB60_210
        lea rdi, [ktcc_L_str_346]
        mov rsi, qword[rbp - 88]
        mov rdx, qword[rbp - 80]
        xor eax, eax
        call printf
        jmp ktcc_LBB60_78
ktcc_LBB60_214:
        lea rdi, [ktcc_L_str_340]
        jmp ktcc_LBB60_228
ktcc_LBB60_215:
        lea rdi, [ktcc_L_str_341]
        jmp ktcc_LBB60_228
ktcc_LBB60_216:
        add rsi, 120
        lea rdi, [ktcc_L_str_339]
        jmp ktcc_LBB60_226
ktcc_LBB60_217:
        lea rdi, [ktcc_L_str_30]
ktcc_LBB60_228:
        xor eax, eax
        call tcc_error
ktcc_LBB60_218:
        lea rdi, [ktcc_L_str_31]
        mov rsi, r12
ktcc_LBB60_226:
        xor eax, eax
        call tcc_error
ktcc_LBB60_219:
        lea rdi, [ktcc_L_str_352]
        jmp ktcc_LBB60_228
ktcc_LBB60_220:
        lea rdi, [ktcc_L_str_17]
        jmp ktcc_LBB60_228
ktcc_LBB60_221:
        lea rdi, [ktcc_L_str_19]
        jmp ktcc_LBB60_225
ktcc_LBB60_222:
        lea rdi, [ktcc_L_str_344]
        jmp ktcc_LBB60_228
ktcc_LBB60_223:
        push 1
        pop rdi
        call kexit
ktcc_LBB60_224:
        lea rdi, [ktcc_L_str_26]
ktcc_LBB60_225:
        mov rsi, r13
        jmp ktcc_LBB60_226
ktcc_LBB60_227:
        lea rdi, [ktcc_L_str_342]
        jmp ktcc_LBB60_228
tcc_undefine_symbol:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call strlen
        mov rdi, rbx
        mov esi, eax
        call tok_alloc
        mov edi, dword[rax + 40]
        call define_find
        test rax, rax
        je ktcc_LBB61_1
        mov rdi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp define_undef
ktcc_LBB61_1:
        add rsp, 8
        pop rbx
        pop rbp
        ret
tcc_define_symbol:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov r15, rdi
        test rdx, rdx
        lea rbx, [ktcc_L_str_15]
        cmovne rbx, rdx
        mov rdi, rsi
        call strlen
        mov r12, rax
        mov rdi, rbx
        call strlen
        mov r13, rax
        lea edx, [r12 + rax]
        inc edx
        lea rsi, [ktcc_L_str_327]
        mov rdi, r15
        call tcc_open_bf
        mov edi, 1088
        add rdi, qword[kt_file]
        movsxd r15, r12d
        mov rsi, r14
        mov rdx, r15
        call memcpy
        mov rax, qword[kt_file]
        mov byte[rax + r15 + 1088], 32
        mov rax, qword[kt_file]
        lea rdi, [rax + r15]
        add rdi, 1089
        movsxd rdx, r13d
        mov rsi, rbx
        call memcpy
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        movzx eax, byte[rax]
        mov dword[kt_ch], eax
        call next_nomacro
        call parse_define
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp tcc_close
tcc_strdup:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call strlen
        lea rdi, [rax + 1]
        call tcc_malloc
        mov r14, rax
        mov rdi, rax
        mov rsi, rbx
        call strcpy
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
argument:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
ktcc_LBB64_1:
        movzx esi, byte[rax]
        cmp esi, 9
        je ktcc_LBB64_18
        cmp esi, 32
        jne ktcc_LBB64_3
ktcc_LBB64_18:
        inc rax
        jmp ktcc_LBB64_1
ktcc_LBB64_3:
        test esi, esi
        jne ktcc_LBB64_4
        xor eax, eax
        jmp ktcc_LBB64_17
ktcc_LBB64_4:
        xor r8d, r8d
        mov rcx, rax
        mov rdx, rax
ktcc_LBB64_5:
        test sil, sil
        je ktcc_LBB64_14
        test r8d, r8d
        je ktcc_LBB64_7
        cmp sil, 34
        jne ktcc_LBB64_10
        jmp ktcc_LBB64_12
ktcc_LBB64_7:
        cmp sil, 34
        je ktcc_LBB64_12
        movzx r9d, sil
        cmp r9d, 9
        je ktcc_LBB64_15
        cmp r9d, 32
        je ktcc_LBB64_15
ktcc_LBB64_10:
        mov byte[rdx], sil
        inc rdx
        jmp ktcc_LBB64_13
ktcc_LBB64_12:
        xor r8d, 1
ktcc_LBB64_13:
        mov sil, byte[rcx + 1]
        inc rcx
        jmp ktcc_LBB64_5
ktcc_LBB64_14:
        test r8d, r8d
        jne ktcc_LBB64_19
ktcc_LBB64_15:
        cmp sil, 1
        sbb rcx, -1
        mov qword[rdi], rcx
        mov byte[rdx], 0
ktcc_LBB64_17:
        pop rbp
        ret
ktcc_LBB64_19:
        lea rdi, [ktcc_L_str_328]
        xor eax, eax
        call tcc_error
canonical:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15, rsi
        mov rbx, rdi
        mov al, byte[rdi]
        test al, al
        je ktcc_LBB65_3
        cmp byte[rbx + 1], 58
        jne ktcc_LBB65_4
        mov byte[r15], al
        mov al, byte[rbx + 1]
        mov byte[r15 + 1], al
        mov al, byte[rbx + 2]
        add rbx, 2
        lea r12, [r15 + 2]
        jmp ktcc_LBB65_5
ktcc_LBB65_3:
        mov r12, r15
        jmp ktcc_LBB65_6
ktcc_LBB65_4:
        mov r12, r15
ktcc_LBB65_5:
        mov r14, r12
        cmp al, 47
        je ktcc_LBB65_9
ktcc_LBB65_6:
        mov esi, 4096
        mov rdi, r12
        call getcwd
        test rax, rax
        je ktcc_LBB65_31
        mov rdi, r12
        call strlen
        lea r14, [r12 + rax]
        test rax, rax
        je ktcc_LBB65_9
        lea rax, [r14 - 1]
        cmp byte[r14 - 1], 47
        cmove r14, rax
ktcc_LBB65_9:
        mov qword[rbp - 48], r12
        mov qword[rbp - 64], r15
        neg r15
        mov qword[rbp - 56], r15
        push 47
        pop rsi
ktcc_LBB65_10:
        mov r15, rbx
        mov r13, rbx
ktcc_LBB65_11:
        movzx r12d, byte[r13]
        cmp r12d, 47
        jne ktcc_LBB65_13
        inc r13
        inc r15
        jmp ktcc_LBB65_11
ktcc_LBB65_13:
        test r12d, r12d
        je ktcc_LBB65_29
        mov rdi, r13
        call strchr
        mov rbx, rax
        test rax, rax
        jne ktcc_LBB65_16
        mov rdi, r13
        call strlen
        mov rbx, rax
        add rbx, r13
ktcc_LBB65_16:
        mov rax, rbx
        sub rax, r15
        cmp rax, 1
        je ktcc_LBB65_24
        cmp rax, 2
        push 47
        pop rsi
        jne ktcc_LBB65_25
        cmp r12b, 46
        jne ktcc_LBB65_25
        cmp byte[r13 + 1], 46
        jne ktcc_LBB65_25
        mov rcx, qword[rbp - 48]
ktcc_LBB65_21:
        cmp r14, rcx
        jbe ktcc_LBB65_10
        lea rax, [r14 - 1]
        cmp byte[r14 - 1], 47
        mov r14, rax
        jne ktcc_LBB65_21
        mov r14, rax
        jmp ktcc_LBB65_10
ktcc_LBB65_24:
        cmp r12b, 46
        push 47
        pop rsi
        je ktcc_LBB65_10
ktcc_LBB65_25:
        mov rax, qword[rbp - 56]
        add rax, r14
        add rax, rbx
        sub rax, r15
        cmp rax, 4095
        jge ktcc_LBB65_30
        mov byte[r14], 47
ktcc_LBB65_27:
        inc r14
        cmp r13, rbx
        jae ktcc_LBB65_10
        movzx eax, byte[r13]
        inc r13
        lea ecx, [rax - 97]
        lea edx, [rax - 32]
        cmp cl, 26
        movzx ecx, dl
        cmovae ecx, eax
        mov byte[r14], cl
        jmp ktcc_LBB65_27
ktcc_LBB65_29:
        mov byte[r14], 0
        mov rax, qword[rbp - 64]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB65_30:
        lea rdi, [ktcc_L_str_330]
        jmp ktcc_LBB65_32
ktcc_LBB65_31:
        lea rdi, [ktcc_L_str_329]
ktcc_LBB65_32:
        xor eax, eax
        call tcc_error
tcc_open:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        lea rsi, [ktcc_L_str_331]
        mov rdi, r14
        call strcmp
        test eax, eax
        je ktcc_LBB66_1
        mov rdi, r14
        xor eax, eax
        call open
        mov r15d, eax
        jmp ktcc_LBB66_3
ktcc_LBB66_1:
        xor r15d, r15d
        lea r14, [ktcc_L_str_332]
ktcc_LBB66_3:
        mov edx, dword[rbx]
        cmp edx, 2
        sete al
        test r15d, r15d
        setns cl
        cmp edx, 3
        je ktcc_LBB66_5
        and al, cl
        je ktcc_LBB66_6
ktcc_LBB66_5:
        test r15d, r15d
        lea rax, [ktcc_L_str_334]
        lea rsi, [ktcc_L_str_335]
        cmovs rsi, rax
        mov rdx, qword[rbx + 568]
        sub rdx, rbx
        add rdx, -312
        shr rdx, 3
        lea rdi, [ktcc_L_str_333]
        lea rcx, [ktcc_L_str_16]
        mov r8, r14
        xor eax, eax
        call printf
ktcc_LBB66_6:
        test r15d, r15d
        js ktcc_LBB66_7
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        call tcc_open_bf
        mov rax, qword[kt_file]
        mov dword[rax + 16], r15d
        jmp ktcc_LBB66_9
ktcc_LBB66_7:
        push -1
        pop r15
ktcc_LBB66_9:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tcc_compile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 536
        mov rbx, rdi
        lea rax, [rdi + 312]
        mov qword[rdi + 568], rax
        lea rcx, [rdi + 576]
        mov qword[rdi + 832], rcx
        mov rax, qword[kt_file]
        mov qword[rax + 48], rcx
        lea rcx, [__vstack]
        mov qword[vtop], rcx
        mov qword[pvtop], rcx
        lea rcx, [rdi + 2900]
        and dword[rdi + 2900], 0
        mov qword[rdi + 2936], rcx
        mov rcx, qword[tcc_state]
        xor edx, edx
        cmp dword[rcx + 80], edx
        setne cl
        add cl, cl
        mov byte[isidnum_table+37], cl
        mov cl, byte[parse_flags]
        shr cl, 2
        and qword[cur_text_section], 0
        and cl, 2
        mov byte[isidnum_table+47], cl
        lea rcx, [ktcc_L_str_16]
        mov qword[funcname], rcx
        mov dword[anon_sym], 268435456
        mov dword[rbp - 44], edx
        cmp dword[rdi + 108], edx
        je ktcc_LBB67_2
        mov rdi, qword[symtab_section]
        mov rax, qword[text_section]
        mov r9d, dword[rax + 28]
        and qword[rsp], 0
        push 3
        pop rcx
        xor esi, esi
        xor edx, edx
        xor r8d, r8d
        call put_elf_sym
        mov dword[rbp - 44], eax
        lea r14, [rbp - 560]
        mov esi, 512
        mov rdi, r14
        call getcwd
        lea rdx, [ktcc_L_str_50]
        mov rdi, r14
        mov esi, 512
        call pstrcat
        mov rax, qword[text_section]
        mov rcx, qword[rax]
        mov r8d, dword[rbp - 44]
        push 100
        pop r15
        mov rdi, r14
        mov esi, r15d
        xor edx, edx
        call put_stabs_r
        mov rdi, qword[kt_file]
        add rdi, 60
        mov rax, qword[text_section]
        mov rcx, qword[rax]
        mov r8d, dword[rbp - 44]
        mov esi, r15d
        xor edx, edx
        call put_stabs_r
        mov rax, qword[kt_file]
ktcc_LBB67_2:
        mov rdi, qword[symtab_section]
        add rax, 60
        mov qword[rsp], rax
        push 4
        pop rcx
        xor esi, esi
        xor edx, edx
        xor r8d, r8d
        mov r9d, 65521
        call put_elf_sym
        and dword[int_type], 0
        lea r14, [int_type]
        push 1
        pop r15
        mov dword[char_pointer_type], r15d
        lea rdi, [char_pointer_type]
        call mk_pointer
        mov dword[size_type], 12
        mov dword[func_old_type], 6
        push 2
        pop rcx
        mov edi, 536870912
        mov rsi, r14
        xor edx, edx
        call sym_push
        mov qword[func_old_type+8], rax
        mov r14, qword[define_stack]
        mov byte[nocode_wanted], 1
        and dword[rbx + 264], 0
        mov dword[rbx + 256], r15d
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        movzx eax, byte[rax]
        mov dword[kt_ch], eax
        mov dword[tok_flags], 3
        mov dword[parse_flags], 67
        call next
        push 48
        pop rdi
        call decl
        cmp dword[tok], -1
        jne ktcc_LBB67_20
        call check_vstack
        cmp dword[rbx + 108], 0
        je ktcc_LBB67_5
        mov rax, qword[text_section]
        mov rcx, qword[rax]
        mov r8d, dword[rbp - 44]
        push 100
        pop rsi
        xor edi, edi
        xor edx, edx
        call put_stabs_r
ktcc_LBB67_5:
        and dword[rbx + 256], 0
        mov rdi, r14
        call free_defines
        mov rax, qword[kt_file]
        mov r12d, dword[rax + 32]
        xor r13d, r13d
        mov rsi, qword[tcc_state]
        xor eax, eax
ktcc_LBB67_6:
        movsxd rcx, dword[rsi + 2968]
        cmp r13, rcx
        jl ktcc_LBB67_7
        xor r13d, r13d
        test eax, eax
        mov eax, 0
        jne ktcc_LBB67_6
        jmp ktcc_LBB67_14
ktcc_LBB67_7:
        mov rcx, qword[rsi + 2960]
        mov r15, qword[rcx + 8*r13]
        mov r14, qword[r15 + 48]
        test r14, r14
        je ktcc_LBB67_12
        cmp qword[r14 + 16], 0
        je ktcc_LBB67_12
        and qword[r15 + 48], 0
        mov rdi, qword[kt_file]
        test rdi, rdi
        je ktcc_LBB67_11
        add rdi, 60
        lea rdx, [r15 + 56]
        mov esi, 1024
        call pstrcpy
ktcc_LBB67_11:
        mov qword[r14 + 8], 560
        and byte[r14 + 25], -5
        mov byte[r15 + 40], 0
        mov rax, qword[macro_stack]
        mov qword[r15 + 24], rax
        mov rax, qword[macro_ptr]
        mov qword[r15 + 32], rax
        mov rax, qword[r15]
        mov qword[macro_ptr], rax
        mov qword[macro_stack], r15
        call next
        mov rax, qword[text_section]
        mov qword[cur_text_section], rax
        mov rdi, r14
        call gen_function
        call end_macro
        mov rsi, qword[tcc_state]
        push 1
        pop rax
ktcc_LBB67_12:
        inc r13
        jmp ktcc_LBB67_6
ktcc_LBB67_14:
        mov rax, qword[kt_file]
        mov dword[rax + 32], r12d
        xor r14d, r14d
ktcc_LBB67_15:
        movsxd rax, dword[rsi + 2968]
        lea rdi, [rsi + 2960]
        cmp r14, rax
        jge ktcc_LBB67_19
        mov rax, qword[rdi]
        mov rax, qword[rax + 8*r14]
        cmp qword[rax + 48], 0
        je ktcc_LBB67_18
        mov rdi, qword[rax]
        call tok_str_free
        mov rsi, qword[tcc_state]
ktcc_LBB67_18:
        inc r14
        jmp ktcc_LBB67_15
ktcc_LBB67_19:
        add rsi, 2968
        call dynarray_reset
        lea rdi, [global_stack]
        xor r14d, r14d
        xor esi, esi
        call sym_pop
        lea rdi, [local_stack]
        xor esi, esi
        call sym_pop
        cmp r14d, dword[rbx + 264]
        sbb r14d, r14d
        mov eax, r14d
        add rsp, 536
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB67_20:
        lea rdi, [ktcc_L_str_336]
        call expect
cstr_wccat:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, edi
        mov ebx, dword[tokcstr]
        add ebx, 4
        cmp ebx, dword[tokcstr+16]
        jle ktcc_LBB68_2
        lea rdi, [tokcstr]
        mov esi, ebx
        call cstr_realloc
ktcc_LBB68_2:
        mov rax, qword[tokcstr+8]
        movsxd rcx, ebx
        mov dword[rax + rcx - 4], r14d
        mov dword[tokcstr], ebx
        pop rbx
        pop r14
        pop rbp
        ret
cstr_realloc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov ecx, dword[rdi + 16]
        cmp ecx, 9
        push 8
        pop rax
        cmovge eax, ecx
ktcc_LBB69_1:
        mov r14d, eax
        lea eax, [r14 + r14]
        cmp r14d, esi
        jl ktcc_LBB69_1
        mov rsi, qword[rbx + 24]
        movsxd rdx, r14d
        lea rdi, [cstr_alloc]
        call tal_realloc_impl
        mov qword[rbx + 24], rax
        mov dword[rbx + 16], r14d
        mov qword[rbx + 8], rax
        pop rbx
        pop r14
        pop rbp
        ret
tal_realloc_impl:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdx
        mov rbx, rsi
        lea r12, [rdx + 3]
        and r12, -4
        mov qword[rbp - 48], rdi
        mov rax, qword[rdi]
ktcc_LBB70_1:
        mov r13, rax
        mov rcx, qword[rax + 16]
        cmp rcx, rbx
        jbe ktcc_LBB70_3
        xor eax, eax
        jmp ktcc_LBB70_4
ktcc_LBB70_3:
        mov rax, qword[r13 + 8]
        add rax, rcx
        cmp rbx, rax
        setb al
ktcc_LBB70_4:
        test rbx, rbx
        je ktcc_LBB70_6
        test al, al
        je ktcc_LBB70_17
ktcc_LBB70_6:
        cmp r14, qword[r13]
        jbe ktcc_LBB70_7
ktcc_LBB70_17:
        test al, al
        jne ktcc_LBB70_18
        mov rax, qword[r13 + 40]
        test rax, rax
        jne ktcc_LBB70_1
        jmp ktcc_LBB70_21
ktcc_LBB70_7:
        mov rdx, qword[r13 + 24]
        lea rsi, [rdx + r12]
        add rsi, 8
        add rcx, qword[r13 + 8]
        cmp rsi, rcx
        jb ktcc_LBB70_8
        test al, al
        jne ktcc_LBB70_13
        mov rax, qword[r13 + 40]
        test rax, rax
        jne ktcc_LBB70_1
        mov r15, qword[r13 + 48]
        test r15, r15
        cmove r15, r13
        mov rsi, qword[r15]
        mov rdx, qword[r15 + 8]
        add rdx, rdx
        mov rdi, qword[rbp - 48]
        call tal_new
        mov qword[rax + 40], r15
        mov qword[r13 + 48], rax
        jmp ktcc_LBB70_1
ktcc_LBB70_18:
        dec qword[r13 + 32]
        mov rdi, r14
        call tcc_malloc
        jmp ktcc_LBB70_19
ktcc_LBB70_21:
        mov rdi, rbx
        mov rsi, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp tcc_realloc
ktcc_LBB70_8:
        mov qword[rdx], r12
        mov r14, qword[r13 + 24]
        lea rcx, [r14 + r12]
        add rcx, 8
        add r14, 8
        mov qword[r13 + 24], rcx
        test al, al
        je ktcc_LBB70_11
        mov rdx, qword[rbx - 8]
        mov rdi, r14
        jmp ktcc_LBB70_10
ktcc_LBB70_13:
        dec qword[r13 + 32]
        mov rdi, qword[rbp - 48]
        xor esi, esi
        mov rdx, r14
        call tal_realloc_impl
ktcc_LBB70_19:
        mov r14, rax
        mov rdx, qword[rbx - 8]
        mov rdi, rax
ktcc_LBB70_10:
        mov rsi, rbx
        call memcpy
ktcc_LBB70_12:
        mov rax, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB70_11:
        inc qword[r13 + 32]
        jmp ktcc_LBB70_12
tal_new:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15, rdx
        mov r12, rsi
        mov rbx, rdi
        push 56
        pop rdi
        call tcc_mallocz
        mov r14, rax
        mov rdi, r15
        call tcc_malloc
        mov qword[r14 + 16], rax
        mov qword[r14 + 24], rax
        mov qword[r14], r12
        mov qword[r14 + 8], r15
        test rbx, rbx
        je ktcc_LBB71_2
        mov qword[rbx], r14
ktcc_LBB71_2:
        mov rax, r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tcc_realloc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        call realloc
        test rax, rax
        setne cl
        test rbx, rbx
        sete dl
        or dl, cl
        je ktcc_LBB72_2
        add rsp, 8
        pop rbx
        pop rbp
        ret
ktcc_LBB72_2:
        lea rdi, [ktcc_L_str_34]
        xor eax, eax
        call tcc_error
tcc_mallocz:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call tcc_malloc
        mov r14, rax
        mov rdi, rax
        xor esi, esi
        mov rdx, rbx
        call memset
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
add_char:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        lea eax, [rbx - 34]
        cmp eax, 58
        ja ktcc_LBB74_3
        mov rcx, 288230376151711777
        bt rcx, rax
        jae ktcc_LBB74_3
        push 92
        pop rsi
        mov rdi, r14
        call cstr_ccat
ktcc_LBB74_7:
        mov rdi, r14
        mov esi, ebx
        pop rbx
        pop r14
        pop rbp
        jmp cstr_ccat
ktcc_LBB74_3:
        lea eax, [rbx - 32]
        cmp eax, 95
        jb ktcc_LBB74_7
        push 92
        pop rsi
        mov rdi, r14
        call cstr_ccat
        cmp ebx, 10
        jne ktcc_LBB74_6
        push 110
        pop rbx
        jmp ktcc_LBB74_7
ktcc_LBB74_6:
        mov esi, ebx
        shr esi, 6
        and esi, 7
        or esi, 48
        mov rdi, r14
        call cstr_ccat
        mov esi, ebx
        shr esi, 3
        and esi, 7
        or esi, 48
        mov rdi, r14
        call cstr_ccat
        and ebx, 7
        or ebx, 48
        jmp ktcc_LBB74_7
handle_stray1:
        push rbp
        mov rbp, rsp
        mov rax, qword[kt_file]
        mov qword[rax], rdi
        mov rax, qword[kt_file]
        cmp rdi, qword[rax + 8]
        jb ktcc_LBB75_3
        call handle_eob
        cmp eax, 92
        jne ktcc_LBB75_7
        mov rax, qword[kt_file]
        mov rdi, qword[rax]
ktcc_LBB75_3:
        movzx eax, byte[rdi]
        mov dword[kt_ch], eax
        call handle_stray_noerror
        test eax, eax
        je ktcc_LBB75_6
        test byte[parse_flags], 32
        je ktcc_LBB75_8
        mov rax, qword[kt_file]
        mov rcx, qword[rax]
        lea rdx, [rcx - 1]
        mov qword[rax], rdx
        mov byte[rcx - 1], 92
ktcc_LBB75_6:
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        movzx eax, byte[rax]
ktcc_LBB75_7:
        pop rbp
        ret
ktcc_LBB75_8:
        lea rdi, [ktcc_L_str_47]
        xor eax, eax
        call tcc_error
add_cached_include:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15d, edx
        mov r14, rsi
        mov rbx, rdi
        call search_cached_include
        test rax, rax
        jne ktcc_LBB76_2
        mov rdi, r14
        call strlen
        lea rdi, [rax + 12]
        call tcc_malloc
        mov r12, rax
        lea rdi, [rax + 8]
        mov rsi, r14
        call strcpy
        mov dword[r12], r15d
        lea rdi, [rbx + 2888]
        lea rsi, [rbx + 2896]
        mov rdx, r12
        call dynarray_add
        mov rdi, r14
        call hash_cached_include
        mov eax, eax
        mov ecx, dword[rbx + 4*rax + 840]
        mov dword[r12 + 4], ecx
        mov ecx, dword[rbx + 2896]
        mov dword[rbx + 4*rax + 840], ecx
ktcc_LBB76_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
parse_line_comment:
        push rbp
        mov rbp, rsp
        inc rdi
        test esi, esi
        jne ktcc_LBB77_2
        mov rax, qword[tcc_state]
        cmp dword[rax + 3120], 0
        je ktcc_LBB77_2
        push 1
        pop rsi
        pop rbp
        jmp parse_print_comment
ktcc_LBB77_6:
        inc rdi
        jmp ktcc_LBB77_2
ktcc_LBB77_14:
        movzx eax, byte[rdi + 1]
        inc rdi
        cmp eax, 92
        jne ktcc_LBB77_11
        mov qword[rcx], rdi
        call handle_eob
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
        jmp ktcc_LBB77_11
ktcc_LBB77_2:
        movzx eax, byte[rdi]
ktcc_LBB77_3:
        cmp eax, 92
        jne ktcc_LBB77_4
        mov rax, qword[kt_file]
        mov qword[rax], rdi
        call handle_eob
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
        cmp eax, 92
        jne ktcc_LBB77_3
        movzx eax, byte[rdi + 1]
        inc rdi
        cmp eax, 92
        jne ktcc_LBB77_10
        mov qword[rcx], rdi
        call handle_eob
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
ktcc_LBB77_10:
        cmp eax, 13
        je ktcc_LBB77_14
ktcc_LBB77_11:
        cmp eax, 10
        jne ktcc_LBB77_2
        inc dword[rcx + 32]
        lea rax, [rdi + 1]
        cmp byte[rdi + 1], 92
        mov rdi, rax
        jne ktcc_LBB77_2
        mov qword[rcx], rax
        call handle_eob
        mov rax, qword[kt_file]
        mov rdi, qword[rax]
        jmp ktcc_LBB77_2
ktcc_LBB77_4:
        cmp eax, -1
        je ktcc_LBB77_16
        cmp eax, 10
        jne ktcc_LBB77_6
ktcc_LBB77_16:
        mov rax, rdi
        pop rbp
        ret
tok_alloc_new:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        movsxd rax, dword[tok_ident]
        cmp rax, 268435456
        jge ktcc_LBB78_4
        mov r15d, edx
        mov r14, rsi
        mov rbx, rdi
        lea r13d, [rax - 256]
        test r13w, 511
        jne ktcc_LBB78_3
        mov rdi, qword[table_ident]
        lea rsi, [8*rax + 2048]
        call tcc_realloc
        mov qword[table_ident], rax
ktcc_LBB78_3:
        movsxd r15, r15d
        lea rdx, [r15 + 56]
        lea rdi, [toksym_alloc]
        xor esi, esi
        call tal_realloc_impl
        mov r12, rax
        mov rax, qword[table_ident]
        movsxd rcx, r13d
        mov qword[rax + 8*rcx], r12
        mov eax, dword[tok_ident]
        lea ecx, [rax + 1]
        mov dword[tok_ident], ecx
        mov dword[r12 + 40], eax
        and qword[r12 + 32], 0
        mov dword[r12 + 44], r15d
        xorps xmm0, xmm0
        movups dqword[r12 + 16], xmm0
        movups dqword[r12], xmm0
        lea rdi, [r12 + 48]
        mov rsi, r14
        mov rdx, r15
        call memcpy
        mov byte[r12 + r15 + 48], 0
        mov qword[rbx], r12
        mov rax, r12
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB78_4:
        lea rdi, [ktcc_L_str_297]
        xor eax, eax
        call tcc_error
tok_alloc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14, rdi
        xor ecx, ecx
        test esi, esi
        mov edx, 0
        cmovg edx, esi
        push 1
        pop rax
ktcc_LBB79_1:
        cmp rdx, rcx
        je ktcc_LBB79_3
        imul esi, eax, 33
        shr eax, 27
        add eax, esi
        movzx esi, byte[r14 + rcx]
        add eax, esi
        inc rcx
        jmp ktcc_LBB79_1
ktcc_LBB79_3:
        and eax, 16383
        lea rcx, [hash_ident]
        lea rdi, [rcx + 8*rax]
        movsxd r15, ebx
ktcc_LBB79_4:
        mov r12, qword[rdi]
        test r12, r12
        je ktcc_LBB79_8
        mov rdi, r12
        cmp dword[r12 + 44], ebx
        jne ktcc_LBB79_4
        lea rdi, [r12 + 48]
        mov rsi, r14
        mov rdx, r15
        call memcmp
        mov rdi, r12
        test eax, eax
        jne ktcc_LBB79_4
        mov rax, r12
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB79_8:
        mov rsi, r14
        mov edx, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp tok_alloc_new
parse_pp_string:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdx
        mov ebx, esi
        mov r13, rdi
        inc r13
        push 10
        pop r15
ktcc_LBB80_1:
        movzx esi, byte[r13]
        cmp ebx, esi
        je ktcc_LBB80_28
        cmp esi, 10
        je ktcc_LBB80_10
        cmp esi, 13
        je ktcc_LBB80_7
        cmp esi, 92
        jne ktcc_LBB80_11
        mov rax, qword[kt_file]
        mov qword[rax], r13
        call handle_eob
        mov rcx, qword[kt_file]
        mov r13, qword[rcx]
        cmp eax, 92
        je ktcc_LBB80_17
        cmp eax, -1
        jne ktcc_LBB80_1
        jmp ktcc_LBB80_29
ktcc_LBB80_7:
        movzx eax, byte[r13 + 1]
        inc r13
        cmp eax, 92
        jne ktcc_LBB80_9
        mov rax, qword[kt_file]
        mov qword[rax], r13
        call handle_eob
        mov rcx, qword[kt_file]
        mov r13, qword[rcx]
ktcc_LBB80_9:
        cmp eax, 10
        jne ktcc_LBB80_15
ktcc_LBB80_10:
        mov rax, qword[kt_file]
        inc dword[rax + 32]
        mov esi, r15d
ktcc_LBB80_11:
        test r14, r14
        je ktcc_LBB80_14
        mov rdi, r14
ktcc_LBB80_13:
        call cstr_ccat
ktcc_LBB80_14:
        inc r13
        jmp ktcc_LBB80_1
ktcc_LBB80_15:
        test r14, r14
        je ktcc_LBB80_1
        mov rdi, r14
        push 13
        pop rsi
        call cstr_ccat
        jmp ktcc_LBB80_1
ktcc_LBB80_17:
        movzx r12d, byte[r13 + 1]
        inc r13
        cmp r12d, 92
        jne ktcc_LBB80_19
        mov qword[rcx], r13
        call handle_eob
        mov r12d, eax
        mov rcx, qword[kt_file]
        mov r13, qword[rcx]
ktcc_LBB80_19:
        cmp r12d, 10
        je ktcc_LBB80_27
        cmp r12d, 13
        je ktcc_LBB80_24
        cmp r12d, -1
        je ktcc_LBB80_29
        test r14, r14
        je ktcc_LBB80_14
        mov rdi, r14
        push 92
        pop rsi
        call cstr_ccat
        mov rdi, r14
        mov esi, r12d
        jmp ktcc_LBB80_13
ktcc_LBB80_24:
        movzx eax, byte[r13 + 1]
        inc r13
        cmp eax, 92
        jne ktcc_LBB80_26
        mov qword[rcx], r13
        call handle_eob
        mov rcx, qword[kt_file]
        mov r13, qword[rcx]
ktcc_LBB80_26:
        cmp eax, 10
        jne ktcc_LBB80_30
ktcc_LBB80_27:
        inc dword[rcx + 32]
        jmp ktcc_LBB80_14
ktcc_LBB80_28:
        inc r13
        mov rax, r13
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB80_29:
        lea rdi, [ktcc_L_str_298]
        mov esi, ebx
        xor eax, eax
        call tcc_error
ktcc_LBB80_30:
        lea rdi, [ktcc_L_str_299]
        call expect
parse_comment:
        push rbp
        mov rbp, rsp
        inc rdi
        test esi, esi
        jne ktcc_LBB81_2
        mov rax, qword[tcc_state]
        cmp dword[rax + 3120], 0
        je ktcc_LBB81_2
        xor esi, esi
        pop rbp
        jmp parse_print_comment
ktcc_LBB81_2:
        movzx ecx, byte[rdi]
        cmp ecx, 10
        je ktcc_LBB81_3
        cmp ecx, 42
        je ktcc_LBB81_3
        cmp ecx, 92
        jne ktcc_LBB81_9
ktcc_LBB81_3:
        mov rax, rdi
ktcc_LBB81_4:
        cmp cl, 42
        je ktcc_LBB81_13
        movzx ecx, cl
        cmp ecx, 10
        jne ktcc_LBB81_31
        mov rcx, qword[kt_file]
        inc dword[rcx + 32]
        inc rax
        mov rdi, rax
        jmp ktcc_LBB81_2
ktcc_LBB81_13:
        inc rax
        mov rdi, rax
ktcc_LBB81_14:
        movzx eax, byte[rdi]
        cmp eax, 42
        je ktcc_LBB81_18
        cmp eax, 92
        jne ktcc_LBB81_16
        mov rax, qword[kt_file]
        mov qword[rax], rdi
        call handle_eob
        cmp eax, -1
        je ktcc_LBB81_33
ktcc_LBB81_29:
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
ktcc_LBB81_30:
        cmp eax, 92
        jne ktcc_LBB81_14
        movzx eax, byte[rdi + 1]
        inc rdi
        cmp eax, 92
        jne ktcc_LBB81_22
        mov qword[rcx], rdi
        call handle_eob
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
ktcc_LBB81_22:
        cmp eax, 13
        je ktcc_LBB81_24
        cmp eax, 10
        jne ktcc_LBB81_2
        jmp ktcc_LBB81_27
ktcc_LBB81_24:
        movzx eax, byte[rdi + 1]
        inc rdi
        cmp eax, 92
        jne ktcc_LBB81_26
        mov qword[rcx], rdi
        call handle_eob
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
ktcc_LBB81_26:
        cmp eax, 10
        jne ktcc_LBB81_30
ktcc_LBB81_27:
        inc dword[rcx + 32]
        movzx eax, byte[rdi + 1]
        inc rdi
        cmp eax, 92
        jne ktcc_LBB81_30
        mov qword[rcx], rdi
        call handle_eob
        jmp ktcc_LBB81_29
ktcc_LBB81_18:
        inc rdi
        jmp ktcc_LBB81_14
ktcc_LBB81_31:
        mov rcx, qword[kt_file]
        mov qword[rcx], rax
        call handle_eob
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
        cmp eax, 92
        je ktcc_LBB81_34
        cmp eax, -1
        jne ktcc_LBB81_2
        jmp ktcc_LBB81_33
ktcc_LBB81_9:
        lea rax, [rdi + 1]
        movzx ecx, byte[rdi + 1]
        cmp ecx, 10
        je ktcc_LBB81_4
        cmp ecx, 42
        je ktcc_LBB81_4
        cmp ecx, 92
        je ktcc_LBB81_4
        add rdi, 2
        jmp ktcc_LBB81_2
ktcc_LBB81_34:
        inc rdi
        jmp ktcc_LBB81_2
ktcc_LBB81_16:
        cmp eax, 47
        jne ktcc_LBB81_2
        inc rdi
        mov rax, rdi
        pop rbp
        ret
ktcc_LBB81_33:
        lea rdi, [ktcc_L_str_296]
        xor eax, eax
        call tcc_error
handle_eob:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[kt_file]
        mov rax, qword[rbx]
        mov rcx, qword[rbx + 8]
        cmp rax, rcx
        jb ktcc_LBB82_5
        mov edi, dword[rbx + 16]
        cmp edi, -1
        je ktcc_LBB82_2
        lea rsi, [rbx + 1088]
        mov edx, 8192
        call read
        xor ecx, ecx
        test eax, eax
        cmovg ecx, eax
        jmp ktcc_LBB82_4
ktcc_LBB82_2:
        xor ecx, ecx
ktcc_LBB82_4:
        add dword[total_bytes], ecx
        lea rax, [rbx + 1088]
        mov qword[rbx], rax
        mov ecx, ecx
        add rcx, rbx
        add rcx, 1088
        mov qword[rbx + 8], rcx
        mov byte[rcx], 92
ktcc_LBB82_5:
        cmp rax, rcx
        jae ktcc_LBB82_7
        movzx eax, byte[rax]
        jmp ktcc_LBB82_8
ktcc_LBB82_7:
        mov qword[rbx], rcx
        push -1
        pop rax
ktcc_LBB82_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
handle_stray_noerror:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
ktcc_LBB83_1:
        cmp dword[kt_ch], 92
        jne ktcc_LBB83_2
        call inp
        mov eax, dword[kt_ch]
        cmp eax, 10
        je ktcc_LBB83_7
        cmp eax, 13
        jne ktcc_LBB83_3
        call inp
        cmp dword[kt_ch], 10
        jne ktcc_LBB83_3
ktcc_LBB83_7:
        mov rax, qword[kt_file]
        inc dword[rax + 32]
        call inp
        jmp ktcc_LBB83_1
ktcc_LBB83_2:
        xor ebx, ebx
ktcc_LBB83_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
inp:
        mov rax, qword[kt_file]
        mov rcx, qword[rax]
        lea rdx, [rcx + 1]
        mov qword[rax], rdx
        movzx eax, byte[rcx + 1]
        mov dword[kt_ch], eax
        cmp eax, 92
        jne ktcc_LBB84_2
        push rbp
        mov rbp, rsp
        call handle_eob
        mov dword[kt_ch], eax
        pop rbp
ktcc_LBB84_2:
        ret
search_cached_include:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call hash_cached_include
        mov eax, eax
        lea r15, [r14 + 4*rax]
        add r15, 840
ktcc_LBB85_1:
        mov eax, dword[r15]
        test eax, eax
        je ktcc_LBB85_2
        mov rcx, qword[r14 + 2888]
        dec eax
        cdqe
        mov r15, qword[rcx + 8*rax]
        lea rdi, [r15 + 8]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je ktcc_LBB85_3
        add r15, 4
        jmp ktcc_LBB85_1
ktcc_LBB85_2:
        xor r15d, r15d
ktcc_LBB85_3:
        mov rax, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
dynarray_add:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdx
        mov rbx, rsi
        movsxd r12, dword[rsi]
        mov rax, qword[rdi]
        lea ecx, [r12 - 1]
        test r12d, ecx
        jne ktcc_LBB86_2
        mov r15, rdi
        lea ecx, [r12 + r12]
        movsxd rcx, ecx
        shl rcx, 3
        test r12d, r12d
        push 8
        pop rsi
        cmovne rsi, rcx
        mov rdi, rax
        call tcc_realloc
        mov qword[r15], rax
ktcc_LBB86_2:
        lea ecx, [r12 + 1]
        mov qword[rax + 8*r12], r14
        mov dword[rbx], ecx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
hash_cached_include:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
ktcc_LBB87_1:
        movzx ecx, byte[rdi]
        test ecx, ecx
        je ktcc_LBB87_3
        imul edx, eax, 33
        shr eax, 27
        add eax, edx
        add eax, ecx
        inc rdi
        jmp ktcc_LBB87_1
ktcc_LBB87_3:
        and eax, 511
        pop rbp
        ret
put_stabs:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov qword[rbp - 48], rcx
        mov r14d, edx
        mov r15d, esi
        mov r13, rdi
        xor ebx, ebx
        push 12
        pop rsi
        xor edi, edi
        call section_ptr_add
        mov r12, rax
        test r13, r13
        je ktcc_LBB88_2
        xor edi, edi
        mov rsi, r13
        call put_elf_str
        mov ebx, eax
ktcc_LBB88_2:
        mov dword[r12], ebx
        mov byte[r12 + 4], r15b
        mov byte[r12 + 5], 0
        mov word[r12 + 6], r14w
        mov rax, qword[rbp - 48]
        mov dword[r12 + 8], eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
section_ptr_add:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rsi
        mov rbx, rdi
        mov r14, qword[rdi]
        add r15, r14
        cmp r15, qword[rdi + 16]
        jbe ktcc_LBB89_2
        mov rdi, rbx
        mov rsi, r15
        call section_realloc
ktcc_LBB89_2:
        mov qword[rbx], r15
        add r14, qword[rbx + 8]
        mov rax, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
put_elf_str:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call strlen
        mov r15d, dword[r14]
        inc eax
        movsxd r12, eax
        mov rdi, r14
        mov rsi, r12
        call section_ptr_add
        mov rdi, rax
        mov rsi, rbx
        mov rdx, r12
        call memcpy
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
section_realloc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 16]
        cmp rax, 1
        adc rax, 0
ktcc_LBB91_1:
        mov r14, rax
        add rax, rax
        cmp r14, rsi
        jb ktcc_LBB91_1
        mov rdi, qword[rbx + 8]
        mov rsi, r14
        call tcc_realloc
        mov r15, rax
        mov rax, qword[rbx + 16]
        lea rdi, [r15 + rax]
        mov rdx, r14
        sub rdx, rax
        xor esi, esi
        call memset
        mov qword[rbx + 8], r15
        mov qword[rbx + 16], r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
next_nomacro:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [isidnum_table]
ktcc_LBB92_1:
        call next_nomacro_spc
        movsxd rax, dword[tok]
        cmp rax, 255
        jg ktcc_LBB92_3
        test byte[rax + rbx + 1], 1
        jne ktcc_LBB92_1
ktcc_LBB92_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
parse_define:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov edi, dword[tok]
        cmp edi, 255
        jle ktcc_LBB93_45
        mov dword[rbp - 60], edi
        and qword[rbp - 72], 0
        mov eax, dword[parse_flags]
        mov dword[rbp - 56], eax
        or eax, 16
        mov dword[parse_flags], eax
        call next_nomacro_spc
        cmp dword[tok], 40
        mov eax, dword[parse_flags]
        jne ktcc_LBB93_4
        and eax, -9
        mov dword[parse_flags], eax
        mov byte[isidnum_table+47], 0
        call next_nomacro
        mov r15d, dword[tok]
        cmp r15d, 41
        jne ktcc_LBB93_33
ktcc_LBB93_3:
        call next_nomacro_spc
        mov eax, dword[rbp - 56]
        and eax, 8
        or eax, dword[parse_flags]
        mov ecx, eax
        shr cl, 2
        and cl, 2
        mov byte[isidnum_table+47], cl
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        jmp ktcc_LBB93_5
ktcc_LBB93_4:
        mov dword[rbp - 48], 0
ktcc_LBB93_5:
        and dword[tokstr_buf+8], 0
        lea rcx, [rbp - 44]
        mov dword[rcx], 2
        or eax, 52
        mov dword[parse_flags], eax
        push 4
        pop r14
        lea r12, [tokstr_buf]
        lea r13, [tokc]
        push 3
        pop r15
ktcc_LBB93_6:
        mov ebx, dword[tok]
        mov eax, r14d
        cmp ebx, 35
        je ktcc_LBB93_14
        cmp ebx, 202
        je ktcc_LBB93_11
        cmp ebx, -1
        je ktcc_LBB93_17
        cmp ebx, 10
        je ktcc_LBB93_17
        mov edi, ebx
        lea rsi, [rbp - 44]
        call check_space
        test eax, eax
        je ktcc_LBB93_15
        jmp ktcc_LBB93_16
ktcc_LBB93_11:
        mov ecx, dword[rbp - 44]
        cmp ecx, 1
        je ktcc_LBB93_13
        mov eax, r15d
        cmp ecx, 2
        jne ktcc_LBB93_14
        jmp ktcc_LBB93_43
ktcc_LBB93_13:
        dec dword[tokstr_buf+8]
        mov eax, r15d
ktcc_LBB93_14:
        mov dword[rbp - 44], eax
ktcc_LBB93_15:
        mov rdi, r12
        mov esi, ebx
        mov rdx, r13
        call tok_str_add2
ktcc_LBB93_16:
        call next_nomacro_spc
        jmp ktcc_LBB93_6
ktcc_LBB93_17:
        mov eax, dword[rbp - 56]
        mov dword[parse_flags], eax
        mov ebx, dword[rbp - 44]
        cmp ebx, 1
        jne ktcc_LBB93_19
        dec dword[tokstr_buf+8]
ktcc_LBB93_19:
        lea rdi, [tokstr_buf]
        xor esi, esi
        call tok_str_add
        cmp ebx, 3
        je ktcc_LBB93_43
        mov rcx, qword[rbp - 72]
        lea rdx, [tokstr_buf]
        mov ebx, dword[rbp - 60]
        mov edi, ebx
        mov esi, dword[rbp - 48]
        call define_push
        mov rax, qword[tcc_state]
        mov r15, qword[rax + 288]
        mov edi, ebx
        call define_find
        mov r14, rax
        mov rdi, rax
        call define_print_prepared
        test eax, eax
        je ktcc_LBB93_32
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rsi, [ktcc_L_str_69]
        mov rdi, r15
        mov rdx, rax
        xor eax, eax
        call fprintf
        cmp dword[r14 + 24], 1
        jne ktcc_LBB93_27
        mov qword[rbp - 56], r14
        mov r13, qword[r14 + 40]
        lea rsi, [ktcc_L_str_70]
        mov rdi, r15
        xor eax, eax
        call fprintf
        test r13, r13
        je ktcc_LBB93_26
        mov r14d, -536870913
        lea rbx, [ktcc_L_str_71]
        lea r12, [ktcc_L_str_72]
ktcc_LBB93_24:
        mov edi, dword[r13]
        and edi, r14d
        xor esi, esi
        call get_tok_str
        mov rdi, r15
        mov rsi, rbx
        mov rdx, rax
        xor eax, eax
        call fprintf
        mov r13, qword[r13 + 40]
        test r13, r13
        je ktcc_LBB93_26
        mov rdi, r15
        mov rsi, r12
        xor eax, eax
        call fprintf
        jmp ktcc_LBB93_24
ktcc_LBB93_26:
        lea rsi, [ktcc_L_str_73]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov r14, qword[rbp - 56]
ktcc_LBB93_27:
        mov r14, qword[r14 + 16]
        lea rax, [rbp - 80]
        mov qword[rax], r14
        mov rax, qword[tcc_state]
        mov rbx, qword[rax + 288]
        lea rsi, [ktcc_L_str_79]
        lea rdx, [ktcc_L_str_16]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea r15, [rbp - 64]
        lea r12, [rbp - 112]
        lea r13, [ktcc_L_str_71]
ktcc_LBB93_28:
        test r14, r14
        je ktcc_LBB93_31
        mov rdi, r15
        lea rsi, [rbp - 80]
        mov rdx, r12
        call TOK_GET
        mov edi, dword[rbp - 64]
        test edi, edi
        je ktcc_LBB93_31
        mov rsi, r12
        call get_tok_str
        mov rdi, rbx
        mov rsi, r13
        mov rdx, rax
        xor eax, eax
        call fprintf
        mov r14, qword[rbp - 80]
        jmp ktcc_LBB93_28
ktcc_LBB93_31:
        lea rsi, [ktcc_L_str_74]
        mov rdi, rbx
        xor eax, eax
        call fprintf
ktcc_LBB93_32:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB93_33:
        lea r13, [rbp - 72]
        lea r14, [define_stack]
ktcc_LBB93_34:
        call next_nomacro
        cmp r15d, 200
        jne ktcc_LBB93_36
        mov r15d, 331
        mov r12b, 1
        push 1
        pop rdx
        jmp ktcc_LBB93_39
ktcc_LBB93_36:
        xor edx, edx
        cmp dword[tok], 200
        sete r12b
        jne ktcc_LBB93_38
        call next_nomacro
        push 1
        pop rdx
ktcc_LBB93_38:
        cmp r15d, 255
        jle ktcc_LBB93_42
ktcc_LBB93_39:
        or r15d, 536870912
        mov rdi, r14
        mov esi, r15d
        xor ecx, ecx
        call sym_push2
        mov rbx, rax
        mov qword[r13], rax
        mov eax, dword[tok]
        cmp eax, 41
        je ktcc_LBB93_3
        cmp eax, 44
        setne al
        or r12b, al
        jne ktcc_LBB93_42
        add rbx, 40
        call next_nomacro
        mov r15d, dword[tok]
        mov r13, rbx
        jmp ktcc_LBB93_34
ktcc_LBB93_42:
        lea rdi, [ktcc_L_str_65]
        jmp ktcc_LBB93_44
ktcc_LBB93_43:
        lea rdi, [ktcc_L_str_66]
ktcc_LBB93_44:
        xor eax, eax
        call tcc_error
ktcc_LBB93_45:
        lea rsi, [tokc]
        call get_tok_str
        lea rdi, [ktcc_L_str_64]
        mov rsi, rax
        xor eax, eax
        call tcc_error
define_find:
        mov eax, -256
        add edi, eax
        add eax, dword[tok_ident]
        cmp edi, eax
        jae ktcc_LBB94_1
        push rbp
        mov rbp, rsp
        mov rax, qword[table_ident]
        movsxd rcx, edi
        mov rax, qword[rax + 8*rcx]
        mov rax, qword[rax + 8]
        pop rbp
        ret
ktcc_LBB94_1:
        xor eax, eax
        ret
define_undef:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, dword[rdi]
        mov rax, qword[tcc_state]
        mov r14, qword[rax + 288]
        mov edi, ebx
        call define_find
        mov r15, rax
        mov rdi, rax
        call define_print_prepared
        test eax, eax
        je ktcc_LBB95_2
        mov edi, dword[r15]
        xor esi, esi
        call get_tok_str
        lea rsi, [ktcc_L_str_80]
        mov rdi, r14
        mov rdx, rax
        xor eax, eax
        call fprintf
ktcc_LBB95_2:
        cmp ebx, 256
        jl ktcc_LBB95_5
        cmp ebx, dword[tok_ident]
        jge ktcc_LBB95_5
        mov rax, qword[table_ident]
        mov rax, qword[rax + 8*rbx - 2048]
        and qword[rax + 8], 0
ktcc_LBB95_5:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
skip_spaces:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [isidnum_table]
ktcc_LBB96_1:
        mov eax, dword[kt_ch]
        inc eax
        test byte[rax + rbx], 1
        je ktcc_LBB96_3
        call minp
        jmp ktcc_LBB96_1
ktcc_LBB96_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
minp:
        push rbp
        mov rbp, rsp
        call inp
        cmp dword[kt_ch], 92
        jne ktcc_LBB97_2
        call handle_stray_noerror
        test eax, eax
        jne ktcc_LBB97_3
ktcc_LBB97_2:
        pop rbp
        ret
ktcc_LBB97_3:
        lea rdi, [ktcc_L_str_47]
        xor eax, eax
        call tcc_error
        align 8
ktcc_LCPI98_0:
        dq 0x41f0000000000000
next:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea rbx, [tokstr_buf]
        lea r15, [rbp - 48]
        push 1
        pop r14
ktcc_LBB98_1:
        test byte[parse_flags], 16
        jne ktcc_LBB98_3
        call next_nomacro
        jmp ktcc_LBB98_4
ktcc_LBB98_3:
        call next_nomacro_spc
ktcc_LBB98_4:
        cmp qword[macro_ptr], 0
        mov r12d, dword[tok]
        je ktcc_LBB98_8
        lea eax, [r12 - 203]
        cmp eax, 2
        jb ktcc_LBB98_1
        test r12d, r12d
        jne ktcc_LBB98_14
        call end_macro
        jmp ktcc_LBB98_1
ktcc_LBB98_8:
        cmp r12d, 256
        jl ktcc_LBB98_12
        test byte[parse_flags], 1
        je ktcc_LBB98_12
        mov edi, r12d
        call define_find
        test rax, rax
        je ktcc_LBB98_12
        and dword[tokstr_buf+8], 0
        and qword[rbp - 48], 0
        mov rdi, rbx
        mov rsi, r15
        mov rdx, rax
        mov ecx, r14d
        call macro_subst_tok
        mov rdi, rbx
        xor esi, esi
        call tok_str_add
        mov byte[tokstr_buf+40], 2
        mov rax, qword[macro_stack]
        mov qword[tokstr_buf+24], rax
        mov rax, qword[macro_ptr]
        mov qword[tokstr_buf+32], rax
        mov rax, qword[tokstr_buf]
        mov qword[macro_ptr], rax
        mov qword[macro_stack], rbx
        jmp ktcc_LBB98_1
ktcc_LBB98_12:
        cmp r12d, 191
        je ktcc_LBB98_16
        cmp r12d, 190
        jne ktcc_LBB98_129
        jmp ktcc_LBB98_18
ktcc_LBB98_14:
        cmp r12d, 190
        je ktcc_LBB98_18
        cmp r12d, 191
        jne ktcc_LBB98_129
ktcc_LBB98_16:
        test byte[parse_flags], 64
        je ktcc_LBB98_129
        mov rdi, qword[tokc+8]
        mov esi, dword[tokc]
        dec esi
        call parse_string
        jmp ktcc_LBB98_129
ktcc_LBB98_18:
        test byte[parse_flags], 2
        je ktcc_LBB98_129
        mov rdi, qword[tokc+8]
        movzx ecx, byte[rdi]
        lea r12, [rdi + 2]
        movsx r13d, byte[rdi + 1]
        mov byte[token_buf], cl
        lea rax, [token_buf+1]
        cmp ecx, 46
        je ktcc_LBB98_106
        push 10
        pop r11
        cmp ecx, 48
        jne ktcc_LBB98_24
        mov esi, r13d
        and sil, -33
        mov dl, 1
        xor ecx, ecx
        cmp sil, 88
        je ktcc_LBB98_25
        mov r8d, r13d
        and r8d, 223
        mov esi, 0
        cmp r8d, 66
        jne ktcc_LBB98_27
        push 2
        pop r11
        mov cl, 1
        xor edx, edx
        jmp ktcc_LBB98_26
ktcc_LBB98_24:
        xor ecx, ecx
        mov dl, 1
        xor esi, esi
        jmp ktcc_LBB98_27
ktcc_LBB98_25:
        push 16
        pop r11
ktcc_LBB98_26:
        mov esi, ecx
        mov ecx, edx
        movsx r13d, byte[rdi + 2]
        add rdi, 3
        lea rax, [token_buf]
        xor edx, edx
        mov r12, rdi
ktcc_LBB98_27:
        lea rdi, [token_buf+1024]
ktcc_LBB98_28:
        lea r8d, [r13 - 97]
        cmp r8d, 5
        ja ktcc_LBB98_30
        lea r8d, [r13 - 87]
        jmp ktcc_LBB98_33
ktcc_LBB98_30:
        lea r8d, [r13 - 65]
        cmp r8d, 5
        ja ktcc_LBB98_32
        lea r8d, [r13 - 55]
        jmp ktcc_LBB98_33
ktcc_LBB98_32:
        lea r8d, [r13 - 48]
        cmp r8d, 9
        ja ktcc_LBB98_36
ktcc_LBB98_33:
        cmp r8d, r11d
        jae ktcc_LBB98_40
        cmp rax, rdi
        jae ktcc_LBB98_130
        mov byte[rax], r13b
        inc rax
        movsx r13d, byte[r12]
        inc r12
        jmp ktcc_LBB98_28
ktcc_LBB98_36:
        cmp r13d, 46
        jne ktcc_LBB98_40
        mov sil, 1
        test dl, dl
        je ktcc_LBB98_45
        cmp rax, rdi
        jae ktcc_LBB98_130
        mov byte[rax], 46
        jmp ktcc_LBB98_105
ktcc_LBB98_40:
        mov edi, r13d
        and edi, -33
        cmp edi, 69
        sete r8b
        test dl, r8b
        jne ktcc_LBB98_43
        or sil, cl
        cmp sil, 1
        jne ktcc_LBB98_57
        cmp edi, 80
        jne ktcc_LBB98_57
ktcc_LBB98_43:
        test dl, dl
        jne ktcc_LBB98_109
        xor esi, esi
ktcc_LBB98_45:
        mov dword[rbp - 56], esi
        mov qword[rbp - 64], r11
        mov dword[rbp - 52], r14d
        mov byte[rax], 0
        movzx eax, cl
        lea r15d, [rax + 2*rax]
        inc r15d
        lea rax, [rbp - 48]
        and qword[rax], 0
        lea rbx, [r12 + 1]
        lea r14, [token_buf]
ktcc_LBB98_46:
        movsx eax, byte[r14]
        test eax, eax
        je ktcc_LBB98_50
        push -55
        pop rdx
        cmp al, 65
        jge ktcc_LBB98_49
        push -48
        pop rdx
ktcc_LBB98_49:
        inc r14
        cmp al, 97
        push -87
        pop rcx
        cmovge edx, ecx
        add edx, eax
        lea rdi, [rbp - 48]
        mov esi, r15d
        call bn_lshift
        jmp ktcc_LBB98_46
ktcc_LBB98_50:
        xor r14d, r14d
        cmp byte[rbp - 56], 0
        je ktcc_LBB98_80
        xor r14d, r14d
        lea r12, [rbp - 48]
ktcc_LBB98_52:
        movsx r13d, byte[rbx - 1]
        lea eax, [r13 - 97]
        push -87
        pop rdx
        cmp al, 6
        jb ktcc_LBB98_55
        lea eax, [r13 - 65]
        push -55
        pop rdx
        cmp al, 6
        jb ktcc_LBB98_55
        lea eax, [r13 - 48]
        push -48
        pop rdx
        cmp al, 9
        ja ktcc_LBB98_79
ktcc_LBB98_55:
        add edx, r13d
        cmp edx, dword[rbp - 64]
        jge ktcc_LBB98_99
        mov rdi, r12
        mov esi, r15d
        call bn_lshift
        add r14d, r15d
        inc rbx
        jmp ktcc_LBB98_52
ktcc_LBB98_57:
        mov byte[rax], 0
        lea rax, [token_buf]
        xor ecx, ecx
        cmp byte[token_buf], 48
        setne cl
        lea esi, [rcx + rcx + 8]
        lea rcx, [token_buf+1]
        cmovne rcx, rax
        test dl, dl
        cmovne r11d, esi
        cmove rcx, rax
        xor eax, eax
        push -55
        pop rdx
        push -48
        pop rsi
        push -87
        pop rdi
ktcc_LBB98_58:
        movsx r9d, byte[rcx]
        test r9d, r9d
        je ktcc_LBB98_64
        mov r8d, edx
        cmp r9b, 65
        jge ktcc_LBB98_61
        mov r8d, esi
ktcc_LBB98_61:
        cmp r9b, 97
        cmovge r8d, edi
        add r8d, r9d
        cmp r8d, r11d
        jge ktcc_LBB98_99
        inc rcx
        mov r9, rax
        imul r9, r11
        movsxd r8, r8d
        add r8, r9
        cmp r8, rax
        mov rax, r8
        jae ktcc_LBB98_58
ktcc_LBB98_63:
        lea rdi, [ktcc_L_str_92]
        jmp ktcc_LBB98_101
ktcc_LBB98_64:
        xor edx, edx
        push 1
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        mov rdi, r12
ktcc_LBB98_65:
        lea r10d, [r13 - 97]
        lea r9d, [r13 - 32]
        cmp r10d, 26
        cmovae r9d, r13d
        cmp r9d, 85
        je ktcc_LBB98_71
        cmp r9d, 76
        jne ktcc_LBB98_73
        cmp edx, 2
        jge ktcc_LBB98_100
        test edx, edx
        je ktcc_LBB98_70
        movsx r8d, byte[rdi - 1]
        cmp r13d, r8d
        jne ktcc_LBB98_103
ktcc_LBB98_70:
        inc edx
        mov r8d, esi
        jmp ktcc_LBB98_72
ktcc_LBB98_71:
        test ecx, ecx
        mov ecx, esi
        jne ktcc_LBB98_102
ktcc_LBB98_72:
        movsx r13d, byte[rdi]
        inc rdi
        jmp ktcc_LBB98_65
ktcc_LBB98_73:
        mov rsi, rax
        shr rsi, 32
        setne dil
        test r8d, r8d
        setne dl
        or dl, dil
        movzx edi, dl
        lea r8d, [2*rdi + 181]
        mov dword[tok], r8d
        test ecx, ecx
        jne ktcc_LBB98_76
        test dl, dl
        cmove rsi, rax
        cmp r11d, 10
        je ktcc_LBB98_97
        mov rcx, rsi
        shr rcx, 31
        je ktcc_LBB98_97
ktcc_LBB98_76:
        lea ecx, [2*rdi + 182]
ktcc_LBB98_77:
        mov dword[tok], ecx
ktcc_LBB98_78:
        mov qword[tokc], rax
        jmp ktcc_LBB98_128
ktcc_LBB98_79:
        mov r12, rbx
ktcc_LBB98_80:
        and r13d, -33
        cmp r13d, 80
        jne ktcc_LBB98_104
        movzx eax, byte[r12]
        cmp eax, 43
        je ktcc_LBB98_84
        cmp eax, 45
        jne ktcc_LBB98_85
        push -1
        pop rax
        mov dword[rbp - 52], eax
ktcc_LBB98_84:
        mov al, byte[r12 + 1]
        add r12, 2
        jmp ktcc_LBB98_86
ktcc_LBB98_85:
        inc r12
ktcc_LBB98_86:
        lea ecx, [rax - 58]
        cmp cl, -10
        jb ktcc_LBB98_132
        xor edi, edi
ktcc_LBB98_88:
        movsx r13d, al
        lea eax, [r13 - 48]
        cmp al, 9
        ja ktcc_LBB98_90
        imul eax, edi, 10
        lea edi, [rax + r13]
        add edi, -48
        mov al, byte[r12]
        inc r12
        jmp ktcc_LBB98_88
ktcc_LBB98_90:
        imul edi, dword[rbp - 52]
        sub edi, r14d
        mov eax, dword[rbp - 44]
        cvtsi2sd xmm1, rax
        mulsd xmm1, qword[ktcc_LCPI98_0]
        mov eax, dword[rbp - 48]
        cvtsi2sd xmm0, rax
        addsd xmm0, xmm1
        call ldexp
        lea ecx, [r13 - 97]
        lea eax, [r13 - 32]
        cmp ecx, 26
        cmovae eax, r13d
        cmp eax, 76
        je ktcc_LBB98_94
        cmp eax, 70
        jne ktcc_LBB98_96
        movsx r13d, byte[r12]
        mov dword[tok], 187
        cvtsd2ss xmm0, xmm0
        jmp ktcc_LBB98_93
ktcc_LBB98_94:
        movsx r13d, byte[r12]
        mov dword[tok], 189
        movsd qword[rbp - 72], xmm0
        fld qword[rbp - 72]
        jmp ktcc_LBB98_95
ktcc_LBB98_96:
        mov dword[tok], 188
        jmp ktcc_LBB98_127
ktcc_LBB98_97:
        shr rsi, 31
        je ktcc_LBB98_78
        mov ecx, 183
        test dl, dl
        jne ktcc_LBB98_63
        jmp ktcc_LBB98_77
ktcc_LBB98_99:
        lea rdi, [ktcc_L_str_89]
        jmp ktcc_LBB98_101
ktcc_LBB98_100:
        lea rdi, [ktcc_L_str_93]
        jmp ktcc_LBB98_101
ktcc_LBB98_102:
        lea rdi, [ktcc_L_str_95]
        jmp ktcc_LBB98_101
ktcc_LBB98_103:
        lea rdi, [ktcc_L_str_94]
        mov rsi, r12
        xor eax, eax
        call tcc_error
ktcc_LBB98_104:
        lea rdi, [ktcc_L_str_90]
        call expect
ktcc_LBB98_105:
        inc rax
        movsx r13d, byte[r12]
        inc r12
ktcc_LBB98_106:
        lea ecx, [r13 - 48]
        cmp ecx, 9
        ja ktcc_LBB98_109
        lea rcx, [token_buf+1024]
        cmp rax, rcx
        jae ktcc_LBB98_130
        mov byte[rax], r13b
        jmp ktcc_LBB98_105
ktcc_LBB98_109:
        mov ecx, r13d
        and ecx, -33
        cmp ecx, 69
        jne ktcc_LBB98_115
        lea rcx, [token_buf+1024]
        cmp rax, rcx
        jae ktcc_LBB98_130
        lea rdx, [rax + 1]
        mov byte[rax], r13b
        movzx esi, byte[r12]
        cmp esi, 45
        je ktcc_LBB98_113
        cmp esi, 43
        jne ktcc_LBB98_116
ktcc_LBB98_113:
        cmp rdx, rcx
        jae ktcc_LBB98_130
        mov byte[rax + 1], sil
        add rax, 2
        mov sil, byte[r12 + 1]
        add r12, 2
        mov rdx, rax
        jmp ktcc_LBB98_117
ktcc_LBB98_115:
        mov rdx, rax
        jmp ktcc_LBB98_122
ktcc_LBB98_116:
        inc r12
ktcc_LBB98_117:
        lea eax, [rsi - 58]
        cmp al, -10
        jb ktcc_LBB98_132
ktcc_LBB98_118:
        lea eax, [rsi - 48]
        cmp al, 9
        ja ktcc_LBB98_121
        cmp rdx, rcx
        jae ktcc_LBB98_130
        mov byte[rdx], sil
        inc rdx
        mov sil, byte[r12]
        inc r12
        jmp ktcc_LBB98_118
ktcc_LBB98_121:
        movsx r13d, sil
ktcc_LBB98_122:
        mov byte[rdx], 0
        lea ecx, [r13 - 97]
        lea eax, [r13 - 32]
        cmp ecx, 26
        cmovae eax, r13d
        cmp eax, 76
        je ktcc_LBB98_125
        cmp eax, 70
        jne ktcc_LBB98_126
        movsx r13d, byte[r12]
        mov dword[tok], 187
        lea rdi, [token_buf]
        xor esi, esi
        call strtof
ktcc_LBB98_93:
        movss dword[tokc], xmm0
        jmp ktcc_LBB98_128
ktcc_LBB98_125:
        movsx r13d, byte[r12]
        mov dword[tok], 189
        lea rdi, [token_buf]
        xor esi, esi
        call strtold
ktcc_LBB98_95:
        fstp tbyte[tokc]
        jmp ktcc_LBB98_128
ktcc_LBB98_126:
        mov dword[tok], 188
        lea rdi, [token_buf]
        xor esi, esi
        call strtod
ktcc_LBB98_127:
        movsd qword[tokc], xmm0
ktcc_LBB98_128:
        test r13d, r13d
        jne ktcc_LBB98_131
ktcc_LBB98_129:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB98_130:
        lea rdi, [ktcc_L_str_88]
ktcc_LBB98_101:
        xor eax, eax
        call tcc_error
ktcc_LBB98_131:
        lea rdi, [ktcc_L_str_96]
        jmp ktcc_LBB98_101
ktcc_LBB98_132:
        lea rdi, [ktcc_L_str_91]
        call expect
pstrcat:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdx
        mov r15d, esi
        mov rbx, rdi
        call strlen
        sub r15d, eax
        jle ktcc_LBB99_2
        movsxd rdi, eax
        add rdi, rbx
        mov esi, r15d
        mov rdx, r14
        call pstrcpy
ktcc_LBB99_2:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pstrcpy:
        mov rax, rdi
        test esi, esi
        jle ktcc_LBB100_6
        push rbp
        mov rbp, rsp
        mov ecx, esi
        lea rsi, [rax + rcx]
        dec rsi
        mov rcx, rax
ktcc_LBB100_2:
        cmp rcx, rsi
        jae ktcc_LBB100_5
        mov dil, byte[rdx]
        test dil, dil
        je ktcc_LBB100_5
        inc rdx
        mov byte[rcx], dil
        inc rcx
        jmp ktcc_LBB100_2
ktcc_LBB100_5:
        mov byte[rcx], 0
        pop rbp
ktcc_LBB100_6:
        ret
expr_preprocess:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 56
        xorps xmm0, xmm0
        lea rbx, [rbp - 72]
        movups dqword[rbx], xmm0
        or dword[rbx + 16], -1
ktcc_LBB101_1:
        mov eax, dword[tok]
        cmp eax, -1
        je ktcc_LBB101_13
        cmp eax, 10
        je ktcc_LBB101_13
        call next
        mov eax, dword[tok]
        cmp eax, 320
        jne ktcc_LBB101_9
        call next_nomacro
        mov r15d, dword[tok]
        mov edi, r15d
        cmp r15d, 40
        jne ktcc_LBB101_6
        call next_nomacro
        mov edi, dword[tok]
ktcc_LBB101_6:
        call define_find
        mov r14, rax
        cmp r15d, 40
        jne ktcc_LBB101_8
        call next_nomacro
ktcc_LBB101_8:
        xor eax, eax
        test r14, r14
        setne al
        mov dword[tok], 181
        jmp ktcc_LBB101_11
ktcc_LBB101_9:
        cmp eax, 256
        jl ktcc_LBB101_12
        mov dword[tok], 181
        xor eax, eax
ktcc_LBB101_11:
        mov qword[tokc], rax
ktcc_LBB101_12:
        mov rdi, rbx
        call tok_str_add_tok
        jmp ktcc_LBB101_1
ktcc_LBB101_13:
        push -1
        pop rsi
        mov rdi, rbx
        call tok_str_add
        mov rdi, rbx
        xor esi, esi
        call tok_str_add
        mov byte[rbp - 32], 0
        mov rax, qword[macro_stack]
        mov qword[rbp - 48], rax
        mov rax, qword[macro_ptr]
        mov qword[rbp - 40], rax
        mov rax, qword[rbp - 72]
        mov qword[macro_ptr], rax
        mov qword[macro_stack], rbx
        call next
        call expr_const
        mov ebx, eax
        call end_macro
        xor eax, eax
        test ebx, ebx
        setne al
        add rsp, 56
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
next_nomacro_spc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rax, qword[macro_ptr]
        test rax, rax
        je ktcc_LBB102_5
        mov r12, qword[kt_file]
        lea rbx, [tok]
        lea r14, [macro_ptr]
        lea r15, [tokc]
ktcc_LBB102_2:
        mov eax, dword[rax]
        mov dword[tok], eax
        test eax, eax
        je ktcc_LBB102_6
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        call TOK_GET
        cmp dword[tok], 192
        jne ktcc_LBB102_6
        mov eax, dword[tokc]
        mov dword[r12 + 32], eax
        mov rax, qword[macro_ptr]
        jmp ktcc_LBB102_2
ktcc_LBB102_6:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB102_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp next_nomacro1
TOK_GET:
        mov rcx, qword[rsi]
        mov r8d, dword[rcx]
        mov dword[rdi], r8d
        lea eax, [r8 - 179]
        cmp eax, 4
        jb ktcc_LBB103_8
        lea rax, [rcx + 4]
        push 2
        pop rdi
        lea r9d, [r8 - 183]
        cmp r9d, 2
        jb ktcc_LBB103_11
        lea r9d, [r8 - 185]
        cmp r9d, 2
        jb ktcc_LBB103_9
        lea r9d, [r8 - 190]
        cmp r9d, 2
        jb ktcc_LBB103_9
        cmp r8d, 192
        je ktcc_LBB103_8
        cmp r8d, 188
        je ktcc_LBB103_11
        cmp r8d, 189
        je ktcc_LBB103_10
        cmp r8d, 187
        jne ktcc_LBB103_14
ktcc_LBB103_8:
        mov eax, dword[rcx + 4]
        add rcx, 8
        mov dword[rdx], eax
        mov rax, rcx
        jmp ktcc_LBB103_14
ktcc_LBB103_9:
        lea rax, [rcx + 8]
        movsxd rdi, dword[rcx + 4]
        mov dword[rdx], edi
        mov qword[rdx + 8], rax
        and qword[rdx + 16], 0
        add rdi, 3
        and rdi, -4
        lea rax, [rcx + rdi]
        add rax, 8
        jmp ktcc_LBB103_14
ktcc_LBB103_10:
        push 4
        pop rdi
ktcc_LBB103_11:
        push rbp
        mov rbp, rsp
        shl edi, 2
        xor ecx, ecx
ktcc_LBB103_12:
        mov r8d, dword[rax + rcx]
        mov dword[rdx + rcx], r8d
        add rcx, 4
        cmp edi, ecx
        jne ktcc_LBB103_12
        add rax, rcx
        pop rbp
ktcc_LBB103_14:
        mov qword[rsi], rax
        ret
sym_push2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rcx
        mov r12d, edx
        mov r15d, esi
        mov rbx, rdi
        lea rax, [local_stack]
        cmp rdi, rax
        je ktcc_LBB104_1
ktcc_LBB104_7:
        mov rax, qword[sym_free_first]
        test rax, rax
        je ktcc_LBB104_8
ktcc_LBB104_11:
        mov rcx, qword[rax + 40]
        mov qword[sym_free_first], rcx
        and dword[rax + 4], 0
        mov dword[rax], r15d
        mov dword[rax + 24], r12d
        xorps xmm0, xmm0
        movups dqword[rax + 32], xmm0
        mov qword[rax + 16], r14
        mov rcx, qword[rbx]
        mov qword[rax + 48], rcx
        mov qword[rbx], rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB104_1:
        mov rcx, qword[scope_stack_bottom]
        bt r15d, 29
        setae sil
        mov edx, r15d
        and edx, -1610612737
        cmp edx, 268435456
        setl dl
        and dl, sil
ktcc_LBB104_2:
        mov rax, qword[rax]
        test rax, rax
        je ktcc_LBB104_7
        cmp rax, rcx
        je ktcc_LBB104_7
        test dl, dl
        je ktcc_LBB104_6
        cmp dword[rax], r15d
        je ktcc_LBB104_12
ktcc_LBB104_6:
        add rax, 48
        jmp ktcc_LBB104_2
ktcc_LBB104_8:
        mov edi, 8192
        call tcc_malloc
        mov r13, rax
        lea rdi, [sym_pools]
        lea rsi, [nb_sym_pools]
        mov rdx, rax
        call dynarray_add
        xor ecx, ecx
        mov rax, qword[sym_free_first]
ktcc_LBB104_9:
        cmp ecx, 8192
        je ktcc_LBB104_11
        mov qword[r13 + rcx + 40], rax
        lea rax, [rcx + r13]
        add rcx, 64
        jmp ktcc_LBB104_9
ktcc_LBB104_12:
        mov edi, r15d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_67]
        mov rsi, rax
        xor eax, eax
        call tcc_error
check_space:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp edi, 255
        jg ktcc_LBB105_3
        movsxd rcx, edi
        lea rdx, [isidnum_table]
        test byte[rcx + rdx + 1], 1
        je ktcc_LBB105_3
        push 1
        pop rax
        cmp dword[rsi], 0
        jne ktcc_LBB105_4
ktcc_LBB105_3:
        mov dword[rsi], eax
        xor eax, eax
ktcc_LBB105_4:
        pop rbp
        ret
tok_str_add2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, esi
        mov rbx, rdi
        movsxd r12, dword[rdi + 8]
        lea r14d, [r12 + 4]
        cmp r14d, dword[rdi + 12]
        jge ktcc_LBB106_2
        mov rax, qword[rbx]
        jmp ktcc_LBB106_3
ktcc_LBB106_2:
        lea esi, [r12 + 5]
        mov rdi, rbx
        mov r13, rdx
        call tok_str_realloc
        mov rdx, r13
ktcc_LBB106_3:
        lea r13d, [r12 + 1]
        mov dword[rax + 4*r12], r15d
        lea ecx, [r15 - 179]
        cmp ecx, 4
        jb ktcc_LBB106_11
        lea ecx, [r15 - 183]
        cmp ecx, 2
        jb ktcc_LBB106_15
        lea ecx, [r15 - 185]
        cmp ecx, 2
        jb ktcc_LBB106_12
        lea ecx, [r15 - 190]
        cmp ecx, 2
        jb ktcc_LBB106_12
        cmp r15d, 192
        je ktcc_LBB106_11
        cmp r15d, 188
        je ktcc_LBB106_15
        cmp r15d, 189
        je ktcc_LBB106_16
        cmp r15d, 187
        jne ktcc_LBB106_18
ktcc_LBB106_11:
        mov ecx, dword[rdx]
        add r12d, 2
        movsxd rdx, r13d
        jmp ktcc_LBB106_17
ktcc_LBB106_12:
        movsxd rcx, dword[rdx]
        mov rsi, rcx
        add rsi, 3
        shr rsi, 2
        movsxd r14, r13d
        lea r13, [r14 + rsi]
        inc r13
        movsxd rsi, dword[rbx + 12]
        cmp r13, rsi
        jb ktcc_LBB106_14
        lea esi, [r13 + 1]
        mov rdi, rbx
        mov r15, rdx
        call tok_str_realloc
        mov rdx, r15
        mov ecx, dword[r15]
ktcc_LBB106_14:
        mov dword[rax + 4*r14], ecx
        add r12d, 2
        movsxd rcx, r12d
        lea rdi, [rax + 4*rcx]
        mov rsi, qword[rdx + 8]
        movsxd rdx, dword[rdx]
        call memcpy
        jmp ktcc_LBB106_18
ktcc_LBB106_15:
        mov ecx, dword[rdx]
        lea edi, [r12 + 2]
        movsxd rsi, r13d
        mov dword[rax + 4*rsi], ecx
        mov ecx, dword[rdx + 4]
        add r12d, 3
        movsxd rdx, edi
        jmp ktcc_LBB106_17
ktcc_LBB106_16:
        mov ecx, dword[rdx]
        lea edi, [r12 + 2]
        movsxd rsi, r13d
        mov dword[rax + 4*rsi], ecx
        mov ecx, dword[rdx + 4]
        lea esi, [r12 + 3]
        movsxd rdi, edi
        mov dword[rax + 4*rdi], ecx
        mov ecx, dword[rdx + 8]
        movsxd rsi, esi
        mov dword[rax + 4*rsi], ecx
        mov ecx, dword[rdx + 12]
        add r12d, 5
        movsxd rdx, r14d
ktcc_LBB106_17:
        mov dword[rax + 4*rdx], ecx
        mov r13d, r12d
ktcc_LBB106_18:
        mov dword[rbx + 8], r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tok_str_add:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov rbx, rdi
        movsxd r12, dword[rdi + 8]
        cmp r12d, dword[rdi + 12]
        jge ktcc_LBB107_2
        mov rax, qword[rbx]
        lea r15d, [r12 + 1]
        jmp ktcc_LBB107_3
ktcc_LBB107_2:
        lea r15d, [r12 + 1]
        mov rdi, rbx
        mov esi, r15d
        call tok_str_realloc
ktcc_LBB107_3:
        mov dword[rax + 4*r12], r14d
        mov dword[rbx + 8], r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
define_push:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r13, rcx
        mov r15, rdx
        mov dword[rbp - 48], esi
        mov ebx, edi
        test rdx, rdx
        je ktcc_LBB108_9
        mov edi, ebx
        call define_find
        test rax, rax
        je ktcc_LBB108_9
        mov qword[rbp - 56], r13
        mov rax, qword[rax + 16]
        mov rcx, qword[r15]
        lea rdx, [rbp - 72]
        mov qword[rdx], rax
        lea rax, [rbp - 64]
        mov qword[rax], rcx
        lea r12, [rbp - 44]
        lea r13, [rbp - 112]
ktcc_LBB108_3:
        mov rax, qword[rbp - 72]
        cmp dword[rax], 0
        mov rax, qword[rbp - 64]
        mov eax, dword[rax]
        je ktcc_LBB108_7
        test eax, eax
        je ktcc_LBB108_6
        and dword[cstr_buf], 0
        mov rdi, r12
        lea rsi, [rbp - 72]
        mov rdx, r13
        call TOK_GET
        mov edi, dword[rbp - 44]
        mov rsi, r13
        call get_tok_str
        lea rdi, [cstr_buf]
        mov rsi, rax
        xor edx, edx
        call cstr_cat
        mov rdi, r12
        lea rsi, [rbp - 64]
        mov rdx, r13
        call TOK_GET
        mov r14, qword[cstr_buf+8]
        mov edi, dword[rbp - 44]
        mov rsi, r13
        call get_tok_str
        mov rdi, r14
        mov rsi, rax
        call strcmp
        test eax, eax
        je ktcc_LBB108_3
ktcc_LBB108_6:
        mov r13, qword[rbp - 56]
        jmp ktcc_LBB108_8
ktcc_LBB108_7:
        test eax, eax
        mov r13, qword[rbp - 56]
        je ktcc_LBB108_9
ktcc_LBB108_8:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_68]
        mov rsi, rax
        xor eax, eax
        call tcc_warning
ktcc_LBB108_9:
        lea rdi, [define_stack]
        xor r12d, r12d
        mov esi, ebx
        mov edx, dword[rbp - 48]
        xor ecx, ecx
        call sym_push2
        mov r14, rax
        test r15, r15
        je ktcc_LBB108_11
        movsxd rdx, dword[r15 + 8]
        shl rdx, 2
        lea rdi, [tokstr_alloc]
        xor esi, esi
        call tal_realloc_impl
        mov r12, rax
        mov rsi, qword[r15]
        movsxd rdx, dword[r15 + 8]
        shl rdx, 2
        mov rdi, rax
        call memcpy
ktcc_LBB108_11:
        mov qword[r14 + 16], r12
        mov qword[r14 + 40], r13
        mov rax, qword[table_ident]
        add ebx, -256
        movsxd rcx, ebx
        mov rax, qword[rax + 8*rcx]
        mov qword[rax + 8], r14
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tok_str_realloc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov ecx, dword[rdi + 12]
        cmp ecx, 17
        push 16
        pop rax
        cmovge eax, ecx
ktcc_LBB109_1:
        mov r14d, eax
        lea eax, [r14 + r14]
        cmp r14d, esi
        jl ktcc_LBB109_1
        mov rax, qword[rbx]
        cmp r14d, ecx
        jle ktcc_LBB109_4
        movsxd rdx, r14d
        shl rdx, 2
        lea rdi, [tokstr_alloc]
        mov rsi, rax
        call tal_realloc_impl
        mov dword[rbx + 12], r14d
        mov qword[rbx], rax
ktcc_LBB109_4:
        pop rbx
        pop r14
        pop rbp
        ret
define_print_prepared:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor ebx, ebx
        test rdi, rdi
        je ktcc_LBB110_7
        mov rax, rdi
        mov rdi, qword[tcc_state]
        cmp qword[rdi + 288], 0
        je ktcc_LBB110_7
        mov cl, byte[rdi + 284]
        test cl, cl
        je ktcc_LBB110_7
        mov eax, dword[rax]
        cmp eax, 256
        jl ktcc_LBB110_7
        cmp eax, dword[tok_ident]
        jge ktcc_LBB110_7
        mov rsi, qword[kt_file]
        test rsi, rsi
        sete al
        cmp cl, 68
        setne cl
        push 1
        pop rbx
        or cl, al
        jne ktcc_LBB110_7
        dec dword[rsi + 32]
        call pp_line
        mov rax, qword[kt_file]
        mov ecx, dword[rax + 32]
        inc ecx
        mov dword[rax + 32], ecx
        mov dword[rax + 36], ecx
ktcc_LBB110_7:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
pp_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov rax, rdi
        mov rdi, qword[rdi + 272]
        test rdi, rdi
        je ktcc_LBB111_9
        mov edx, dword[rbx + 32]
        mov ecx, dword[rbx + 36]
        mov r15d, edx
        sub r15d, ecx
        mov eax, dword[rax + 280]
        cmp eax, 1
        je ktcc_LBB111_3
        test ecx, ecx
        setne cl
        cmp r15d, 8
        setl sil
        and sil, cl
        cmp sil, 1
        jne ktcc_LBB111_6
ktcc_LBB111_3:
        lea r14, [ktcc_L_str_74]
ktcc_LBB111_4:
        test r15d, r15d
        jle ktcc_LBB111_9
        mov rdi, r14
        call fputs
        dec r15d
        jmp ktcc_LBB111_4
ktcc_LBB111_6:
        lea rcx, [rbx + 60]
        cmp eax, 2
        jne ktcc_LBB111_8
        lea rsi, [ktcc_L_str_75]
        xor eax, eax
        call fprintf
        jmp ktcc_LBB111_9
ktcc_LBB111_8:
        lea rsi, [ktcc_L_str_76]
        lea r8, [ktcc_L_str_16]
        xor eax, eax
        call fprintf
ktcc_LBB111_9:
        mov eax, dword[rbx + 32]
        mov dword[rbx + 36], eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
end_macro:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[macro_stack]
        mov rax, qword[rbx + 24]
        mov qword[macro_stack], rax
        mov rax, qword[rbx + 32]
        mov qword[macro_ptr], rax
        cmp byte[rbx + 40], 2
        jne ktcc_LBB112_2
        mov byte[rbx + 40], 3
        jmp ktcc_LBB112_3
ktcc_LBB112_2:
        mov rdi, qword[rbx]
        call tok_str_free
        cmp byte[rbx + 40], 1
        jne ktcc_LBB112_3
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp free
ktcc_LBB112_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
macro_subst_tok:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 344
        mov dword[rbp - 60], ecx
        mov qword[rbp - 80], rsi
        mov r12, rdi
        mov eax, dword[tok]
        cmp eax, 327
        je ktcc_LBB113_3
        cmp eax, 326
        jne ktcc_LBB113_7
        mov rax, qword[kt_file]
        mov ecx, dword[rax + 32]
        lea rdx, [ktcc_L_str_81]
        lea rbx, [rbp - 288]
        push 32
        pop rsi
        mov rdi, rbx
        xor eax, eax
        call snprintf
        mov r14d, 190
        jmp ktcc_LBB113_5
ktcc_LBB113_3:
        mov rbx, qword[kt_file]
        add rbx, 60
ktcc_LBB113_4:
        mov r14d, 185
ktcc_LBB113_5:
        lea r15, [rbp - 376]
        mov rdi, r15
        call cstr_new
        mov rdi, r15
        mov rsi, rbx
        xor edx, edx
        call cstr_cat
        mov eax, dword[r15]
        lea rdx, [rbp - 192]
        mov dword[rdx], eax
        mov rax, qword[r15 + 8]
        mov qword[rdx + 8], rax
        mov rax, qword[r15 + 24]
        mov qword[rdx + 16], rax
        mov rdi, r12
        mov esi, r14d
        call tok_str_add2
        mov rdi, r15
        call cstr_free
ktcc_LBB113_6:
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB113_7:
        and eax, -2
        cmp eax, 328
        jne ktcc_LBB113_10
        lea rbx, [rbp - 328]
        mov rdi, rbx
        call time
        mov rdi, rbx
        call localtime
        cmp dword[tok], 328
        jne ktcc_LBB113_44
        movsxd rax, dword[localtime.tm+16]
        lea rcx, [ab_month_name]
        lea rcx, [rcx + 4*rax]
        mov r8d, dword[localtime.tm+12]
        mov r9d, 1900
        add r9d, dword[localtime.tm+20]
        lea rdx, [ktcc_L_str_82]
        lea rbx, [rbp - 288]
        push 32
        pop rsi
        mov rdi, rbx
        xor eax, eax
        call snprintf
        jmp ktcc_LBB113_4
ktcc_LBB113_10:
        mov rbx, rdx
        mov r15d, dword[parse_flags]
        mov rax, qword[rdx + 16]
        mov qword[rbp - 56], rax
        cmp dword[rdx + 24], 1
        jne ktcc_LBB113_48
        xorps xmm0, xmm0
        lea rdx, [rbp - 288]
        movups dqword[rdx], xmm0
        or dword[rdx + 16], -1
        and dword[rbp - 64], 0
        mov eax, r15d
        or eax, 52
        mov dword[parse_flags], eax
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 60]
        call next_argstream
        mov dword[rbp - 132], eax
        cmp eax, 40
        mov qword[rbp - 112], rbx
        jne ktcc_LBB113_45
        mov dword[rbp - 84], r15d
        mov rdi, qword[rbp - 288]
        call tok_str_free
        call next_nomacro
        lea rax, [rbp - 128]
        and qword[rax], 0
        mov rbx, qword[rbx + 40]
        mov qword[rbp - 96], 0
        lea r14, [rbp - 376]
        lea r15, [rbp - 64]
        mov r13, 4294982144
        mov qword[rbp - 200], r12
ktcc_LBB113_13:
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 60]
        xor edx, edx
        call next_argstream
        mov eax, dword[tok]
        cmp rax, 32
        ja ktcc_LBB113_15
        mov cl, 1
        bt r13, rax
        jb ktcc_LBB113_16
ktcc_LBB113_15:
        xor ecx, ecx
ktcc_LBB113_16:
        cmp eax, 10
        sete dl
        or dl, cl
        jne ktcc_LBB113_13
        cmp eax, 41
        sete al
ktcc_LBB113_18:
        mov rcx, qword[rbp - 128]
        or rcx, rbx
        sete cl
        test cl, al
        jne ktcc_LBB113_54
        test rbx, rbx
        je ktcc_LBB113_94
        xorps xmm0, xmm0
        movups dqword[rbp - 376], xmm0
        or dword[rbp - 360], -1
        and dword[rbp - 64], 0
        xor r12d, r12d
ktcc_LBB113_21:
        mov r13d, dword[tok]
        test r12d, r12d
        jg ktcc_LBB113_24
        cmp r13d, 44
        je ktcc_LBB113_31
        cmp r13d, 41
        je ktcc_LBB113_38
ktcc_LBB113_24:
        lea eax, [r13 + 1]
        cmp eax, 2
        jb ktcc_LBB113_38
        cmp r13d, 10
        je ktcc_LBB113_30
        cmp r13d, 41
        je ktcc_LBB113_29
        cmp r13d, 40
        jne ktcc_LBB113_35
        inc r12d
        push 40
        jmp ktcc_LBB113_33
ktcc_LBB113_29:
        dec r12d
        push 41
        jmp ktcc_LBB113_33
ktcc_LBB113_30:
        mov dword[tok], 32
        push 32
        jmp ktcc_LBB113_33
ktcc_LBB113_31:
        cmp dword[rbx + 24], 0
        je ktcc_LBB113_38
        push 44
ktcc_LBB113_33:
        pop rax
        mov r13d, eax
ktcc_LBB113_35:
        mov edi, r13d
        mov rsi, r15
        call check_space
        test eax, eax
        jne ktcc_LBB113_37
        mov rdi, r14
        mov esi, r13d
        lea rdx, [tokc]
        call tok_str_add2
ktcc_LBB113_37:
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 60]
        xor edx, edx
        call next_argstream
        jmp ktcc_LBB113_21
ktcc_LBB113_38:
        test r12d, r12d
        jne ktcc_LBB113_95
        mov eax, dword[rbp - 64]
        sub dword[rbp - 368], eax
        mov rdi, r14
        xor esi, esi
        call tok_str_add
        mov esi, dword[rbx]
        mov eax, -536870913
        and esi, eax
        mov edx, dword[rbx + 24]
        lea rdi, [rbp - 128]
        xor ecx, ecx
        call sym_push2
        mov rcx, qword[rbp - 376]
        mov qword[rax + 16], rcx
        mov rbx, qword[rbx + 40]
        mov eax, dword[tok]
        cmp eax, 41
        mov r13, 4294982144
        jne ktcc_LBB113_42
        test rbx, rbx
        je ktcc_LBB113_53
        mov al, 1
        cmp dword[rbx + 24], 0
        jne ktcc_LBB113_18
        jmp ktcc_LBB113_96
ktcc_LBB113_42:
        cmp eax, 44
        je ktcc_LBB113_13
        lea rdi, [ktcc_L_str_72]
        call expect
ktcc_LBB113_44:
        mov ecx, dword[localtime.tm+8]
        mov r8d, dword[localtime.tm+4]
        mov r9d, dword[localtime.tm]
        lea rdx, [ktcc_L_str_83]
        lea rbx, [rbp - 288]
        push 32
        pop rsi
        mov rdi, rbx
        xor eax, eax
        call snprintf
        jmp ktcc_LBB113_4
ktcc_LBB113_45:
        mov r13d, r15d
        mov dword[parse_flags], r15d
        mov esi, dword[tok]
        mov rdi, r12
        call tok_str_add
        test byte[parse_flags], 16
        mov rbx, qword[rbp - 288]
        jne ktcc_LBB113_50
ktcc_LBB113_46:
        mov rdi, rbx
        call tok_str_free
        mov r15d, r13d
ktcc_LBB113_47:
        cmp dword[rbp - 132], 40
        mov rbx, qword[rbp - 112]
        jne ktcc_LBB113_6
ktcc_LBB113_48:
        mov esi, dword[rbx]
        mov r14, qword[rbp - 80]
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        call sym_push2
        mov dword[parse_flags], r15d
        mov ecx, dword[rbp - 60]
        or ecx, 2
        mov rdi, r12
        mov rsi, r14
        mov r15, qword[rbp - 56]
        mov rdx, r15
        call macro_subst
        mov rax, qword[r14]
        mov rcx, qword[rax + 48]
        mov qword[r14], rcx
        mov rcx, qword[sym_free_first]
        mov qword[rax + 40], rcx
        mov qword[sym_free_first], rax
        cmp r15, qword[rbx + 16]
        je ktcc_LBB113_6
        mov rdi, qword[rbp - 56]
        call tok_str_free
        jmp ktcc_LBB113_6
ktcc_LBB113_50:
        mov r14d, dword[rbp - 280]
        xor r15d, r15d
        test r14d, r14d
        cmovle r14d, r15d
ktcc_LBB113_51:
        cmp r14, r15
        je ktcc_LBB113_46
        mov esi, dword[rbx + 4*r15]
        mov rdi, r12
        call tok_str_add
        inc r15
        jmp ktcc_LBB113_51
ktcc_LBB113_53:
        mov rax, qword[rbp - 128]
        mov qword[rbp - 96], rax
ktcc_LBB113_54:
        mov eax, dword[rbp - 84]
        mov dword[parse_flags], eax
        xorps xmm0, xmm0
        lea rax, [rbp - 192]
        movups dqword[rax], xmm0
        or dword[rax + 16], -1
        lea rbx, [rbp - 72]
        mov rax, qword[rbp - 56]
        mov qword[rbx], rax
        xor r15d, r15d
        lea rdi, [rbp - 44]
        lea r14, [rbp - 320]
        lea r13, [rbp - 232]
        xor ecx, ecx
ktcc_LBB113_55:
        mov dword[rbp - 136], ecx
        mov dword[rbp - 56], r15d
        mov rsi, rbx
        mov rdx, r14
        mov r12, rdi
        call TOK_GET
        mov r15d, dword[rbp - 44]
        cmp r15d, 35
        je ktcc_LBB113_70
        test r15d, r15d
        je ktcc_LBB113_90
        cmp r15d, 256
        jl ktcc_LBB113_85
        mov rdi, qword[rbp - 96]
        mov esi, r15d
        call sym_find2
        test rax, rax
        mov ebx, dword[rbp - 56]
        je ktcc_LBB113_88
        mov ecx, dword[rbp - 184]
        mov qword[rbp - 120], rcx
        mov rdx, qword[rax + 16]
        mov qword[rbp - 104], rdx
        mov rcx, qword[rbp - 72]
        mov esi, 202
        cmp dword[rcx], esi
        setne cl
        cmp ebx, esi
        setne sil
        test cl, sil
        lea r12, [rbp - 104]
        jne ktcc_LBB113_64
        mov ecx, ebx
        xor ecx, 202
        mov esi, dword[rbp - 136]
        xor esi, 44
        or esi, ecx
        lea rbx, [rbp - 192]
        jne ktcc_LBB113_66
        cmp dword[rax + 24], 0
        je ktcc_LBB113_66
        cmp dword[rdx], 0
        je ktcc_LBB113_89
        mov rax, qword[rbp - 120]
        dec eax
        mov dword[rbp - 184], eax
        mov ebx, dword[rbp - 56]
ktcc_LBB113_64:
        lea rdi, [rbp - 192]
        mov rsi, qword[rbp - 80]
        xor ecx, ecx
        call macro_subst
        jmp ktcc_LBB113_68
ktcc_LBB113_65:
        mov rdi, rbx
        mov rdx, r14
        call tok_str_add2
ktcc_LBB113_66:
        lea rdi, [rbp - 140]
        mov rsi, r12
        mov rdx, r14
        call TOK_GET
        mov esi, dword[rbp - 140]
        test esi, esi
        jne ktcc_LBB113_65
ktcc_LBB113_67:
        mov ebx, dword[rbp - 56]
ktcc_LBB113_68:
        mov ecx, ebx
        mov rax, qword[rbp - 120]
        cmp dword[rbp - 184], eax
        mov r12d, ebx
        lea rbx, [rbp - 72]
        lea rdi, [rbp - 44]
        jne ktcc_LBB113_55
        lea rdi, [rbp - 192]
        mov esi, 203
        call tok_str_add
        lea rdi, [rbp - 44]
        mov ecx, r12d
        jmp ktcc_LBB113_55
ktcc_LBB113_70:
        mov rdi, r12
        mov rsi, rbx
        mov rdx, r14
        call TOK_GET
        mov r15d, dword[rbp - 44]
        test r15d, r15d
        je ktcc_LBB113_93
        mov rdi, qword[rbp - 96]
        mov esi, r15d
        call sym_find2
        test rax, rax
        je ktcc_LBB113_93
        mov rbx, rax
        mov rdi, r13
        call cstr_new
        mov rdi, r13
        push 34
        pop rsi
        call cstr_ccat
        mov rax, qword[rbx + 16]
        mov qword[rbp - 104], rax
        and dword[rbp - 88], 0
        lea r12, [rbp - 104]
ktcc_LBB113_73:
        cmp dword[rax], 0
        je ktcc_LBB113_84
        lea rdi, [rbp - 44]
        mov rsi, r12
        mov rdx, r14
        call TOK_GET
        mov r15d, dword[rbp - 44]
        lea eax, [r15 - 205]
        cmp eax, -3
        ja ktcc_LBB113_76
        mov edi, r15d
        lea rsi, [rbp - 88]
        call check_space
        test eax, eax
        je ktcc_LBB113_77
ktcc_LBB113_76:
        mov rax, qword[rbp - 104]
        jmp ktcc_LBB113_73
ktcc_LBB113_77:
        mov edi, r15d
        mov rsi, r14
        call get_tok_str
        mov rbx, rax
ktcc_LBB113_78:
        movsx esi, byte[rbx]
        test esi, esi
        je ktcc_LBB113_76
        cmp r15d, 191
        jne ktcc_LBB113_82
        cmp sil, 39
        je ktcc_LBB113_82
        mov rdi, r13
        call add_char
        jmp ktcc_LBB113_83
ktcc_LBB113_82:
        mov rdi, r13
        call cstr_ccat
ktcc_LBB113_83:
        inc rbx
        jmp ktcc_LBB113_78
ktcc_LBB113_84:
        mov eax, dword[rbp - 88]
        sub dword[rbp - 232], eax
        mov rdi, r13
        push 34
        pop rsi
        call cstr_ccat
        mov rdi, r13
        xor esi, esi
        call cstr_ccat
        mov eax, dword[rbp - 232]
        mov dword[rbp - 320], eax
        mov rax, qword[rbp - 224]
        mov qword[rbp - 312], rax
        mov rax, qword[rbp - 208]
        mov qword[rbp - 304], rax
        lea rdi, [rbp - 192]
        mov esi, 191
        mov rdx, r14
        call tok_str_add2
        mov rdi, r13
        call cstr_free
        jmp ktcc_LBB113_86
ktcc_LBB113_85:
        lea rdi, [rbp - 192]
        mov esi, r15d
        mov rdx, r14
        call tok_str_add2
ktcc_LBB113_86:
        mov ecx, dword[rbp - 56]
ktcc_LBB113_87:
        lea rbx, [rbp - 72]
        lea rdi, [rbp - 44]
        jmp ktcc_LBB113_55
ktcc_LBB113_88:
        lea rdi, [rbp - 192]
        mov esi, r15d
        call tok_str_add
        mov ecx, ebx
        jmp ktcc_LBB113_87
ktcc_LBB113_89:
        mov rax, qword[rbp - 120]
        add eax, -2
        mov dword[rbp - 184], eax
        jmp ktcc_LBB113_67
ktcc_LBB113_90:
        lea rbx, [rbp - 192]
        mov rdi, rbx
        xor esi, esi
        call tok_str_add
        mov rax, qword[rbx]
        mov qword[rbp - 56], rax
        mov r12, qword[rbp - 200]
        mov r15d, dword[rbp - 84]
        mov r14, qword[rbp - 96]
ktcc_LBB113_91:
        test r14, r14
        je ktcc_LBB113_47
        mov rdi, qword[r14 + 16]
        mov rbx, qword[r14 + 48]
        call tok_str_free
        mov rax, qword[sym_free_first]
        mov qword[r14 + 40], rax
        mov qword[sym_free_first], r14
        mov r14, rbx
        jmp ktcc_LBB113_91
ktcc_LBB113_93:
        lea rdi, [ktcc_L_str_87]
        call expect
ktcc_LBB113_94:
        mov rax, qword[rbp - 112]
        mov edi, dword[rax]
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_84]
        jmp ktcc_LBB113_97
ktcc_LBB113_95:
        lea rdi, [ktcc_L_str_73]
        call expect
ktcc_LBB113_96:
        mov rax, qword[rbp - 112]
        mov edi, dword[rax]
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_85]
ktcc_LBB113_97:
        mov rsi, rax
        xor eax, eax
        call tcc_error
tok_str_free:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        mov rdi, qword[tokstr_alloc]
        pop rbp
        jmp tal_free_impl
tal_free_impl:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je ktcc_LBB115_5
ktcc_LBB115_1:
        mov rax, qword[rdi + 16]
        cmp rax, rsi
        ja ktcc_LBB115_6
        mov rcx, qword[rdi + 8]
        add rcx, rax
        cmp rsi, rcx
        jb ktcc_LBB115_3
ktcc_LBB115_6:
        mov rdi, qword[rdi + 40]
        test rdi, rdi
        jne ktcc_LBB115_1
        mov rdi, rsi
        pop rbp
        jmp free
ktcc_LBB115_3:
        dec qword[rdi + 32]
        jne ktcc_LBB115_5
        mov qword[rdi + 24], rax
ktcc_LBB115_5:
        pop rbp
        ret
next_argstream:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r14d, esi
        mov r15, rdi
        mov r12, 4294983168
ktcc_LBB116_1:
        mov r13, qword[macro_ptr]
        test r13, r13
        je ktcc_LBB116_15
        mov esi, dword[r13]
        test rbx, rbx
        je ktcc_LBB116_8
ktcc_LBB116_3:
        add r13, 4
        cmp esi, 32
        ja ktcc_LBB116_6
        mov eax, esi
        bt r12, rax
        jae ktcc_LBB116_6
        mov rdi, rbx
        call tok_str_add
        mov esi, dword[r13]
        jmp ktcc_LBB116_3
ktcc_LBB116_6:
        test r14d, r14d
        je ktcc_LBB116_30
        test esi, esi
        jne ktcc_LBB116_30
        jmp ktcc_LBB116_10
ktcc_LBB116_8:
        test r14d, r14d
        je ktcc_LBB116_29
        test esi, esi
        jne ktcc_LBB116_29
ktcc_LBB116_10:
        call end_macro
        mov rax, r15
ktcc_LBB116_11:
        mov rax, qword[rax]
        test rax, rax
        je ktcc_LBB116_1
        cmp dword[rax], 0
        jne ktcc_LBB116_14
        add rax, 48
        jmp ktcc_LBB116_11
ktcc_LBB116_14:
        and dword[rax], 0
        jmp ktcc_LBB116_1
ktcc_LBB116_15:
        call handle_eob
        mov dword[kt_ch], eax
        test rbx, rbx
        je ktcc_LBB116_29
        mov esi, eax
        push 32
        pop r14
ktcc_LBB116_17:
        lea eax, [rsi - 9]
        cmp eax, 5
        jae ktcc_LBB116_18
ktcc_LBB116_28:
        mov rdi, rbx
        call tok_str_add
        call minp
        mov esi, dword[kt_ch]
        jmp ktcc_LBB116_17
ktcc_LBB116_18:
        cmp esi, 32
        je ktcc_LBB116_28
        cmp esi, 47
        jne ktcc_LBB116_30
        mov rax, qword[kt_file]
        mov rdi, qword[rax]
        movzx eax, byte[rdi + 1]
        inc rdi
        cmp eax, 92
        jne ktcc_LBB116_22
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
ktcc_LBB116_22:
        cmp eax, 42
        je ktcc_LBB116_25
        cmp eax, 47
        jne ktcc_LBB116_24
        xor esi, esi
        call parse_line_comment
        jmp ktcc_LBB116_27
ktcc_LBB116_25:
        xor esi, esi
        call parse_comment
ktcc_LBB116_27:
        dec rax
        mov rcx, qword[kt_file]
        mov qword[rcx], rax
        mov dword[kt_ch], 32
        mov esi, r14d
        jmp ktcc_LBB116_28
ktcc_LBB116_29:
        call next_nomacro_spc
        mov esi, dword[tok]
        jmp ktcc_LBB116_30
ktcc_LBB116_24:
        mov esi, dword[kt_ch]
ktcc_LBB116_30:
        mov eax, esi
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
expect:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        lea rdi, [ktcc_L_str_86]
        xor eax, eax
        call tcc_error
macro_subst:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov qword[rbp - 104], rsi
        mov qword[rbp - 88], rdx
        and dword[rbp - 68], 0
        mov dword[rbp - 92], ecx
        test cl, 1
        mov qword[rbp - 80], rdi
        jne ktcc_LBB118_2
        mov r15, rdi
ktcc_LBB118_23:
        mov qword[rbp - 56], 0
        jmp ktcc_LBB118_25
ktcc_LBB118_2:
        mov rbx, rdx
        lea r14, [rbp - 64]
        mov qword[r14], rdx
        lea r15, [rbp - 44]
        lea r12, [rbp - 192]
ktcc_LBB118_3:
        mov rdi, r15
        mov rsi, r14
        mov rdx, r12
        call TOK_GET
        mov eax, dword[rbp - 44]
        cmp eax, 202
        je ktcc_LBB118_6
        test eax, eax
        jne ktcc_LBB118_3
        mov qword[rbp - 56], 0
        mov r15, qword[rbp - 80]
        jmp ktcc_LBB118_25
ktcc_LBB118_6:
        xorps xmm0, xmm0
        lea rax, [rbp - 160]
        movups dqword[rax], xmm0
        or dword[rax + 16], -1
        lea rsi, [rbp - 64]
        mov qword[rsi], rbx
        push -1
        pop rbx
        lea rdi, [rbp - 44]
        lea r8, [rbp - 192]
        mov dword[rbp - 56], ebx
ktcc_LBB118_7:
        mov r15, qword[rbp - 80]
ktcc_LBB118_8:
        mov rdx, r8
        mov r12, rdi
        mov r14, r8
        mov rbx, rsi
        call TOK_GET
        mov rsi, rbx
        mov r8, r14
        mov rdi, r12
        mov r13d, dword[rbp - 44]
        cmp r13d, 202
        je ktcc_LBB118_8
        test r13d, r13d
        je ktcc_LBB118_22
        mov r15d, dword[rbp - 152]
        mov esi, dword[rbp - 56]
ktcc_LBB118_11:
        mov rax, qword[rbp - 64]
        cmp dword[rax], 202
        jne ktcc_LBB118_21
        test esi, esi
        cmovns r15d, esi
ktcc_LBB118_13:
        mov ecx, dword[rax + 4]
        add rax, 4
        cmp ecx, 204
        je ktcc_LBB118_13
        test ecx, ecx
        je ktcc_LBB118_19
        cmp ecx, 58
        je ktcc_LBB118_19
        cmp ecx, 202
        jne ktcc_LBB118_17
ktcc_LBB118_19:
        mov qword[rbp - 64], rax
        mov eax, r13d
ktcc_LBB118_20:
        mov r13d, eax
        jmp ktcc_LBB118_11
ktcc_LBB118_17:
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 96]
        mov rsi, rbx
        lea rdx, [rbp - 224]
        call TOK_GET
        mov r8, r14
        mov eax, 203
        mov ecx, r13d
        xor ecx, eax
        mov edx, dword[rbp - 96]
        mov esi, edx
        xor esi, eax
        or esi, ecx
        mov esi, dword[rbp - 56]
        je ktcc_LBB118_20
        mov edi, r13d
        mov rsi, r8
        lea rcx, [rbp - 224]
        call paste_tokens
        mov esi, dword[rbp - 56]
        mov r8, r14
        mov eax, dword[tok]
        movaps xmm0, dqword[tokc]
        movaps dqword[rbp - 192], xmm0
        movaps xmm0, dqword[tokc+16]
        movaps dqword[rbp - 176], xmm0
        jmp ktcc_LBB118_20
ktcc_LBB118_21:
        test esi, esi
        mov dword[rbp - 152], r15d
        cmovs esi, r15d
        mov dword[rbp - 44], r13d
        cmp r13d, 204
        push -1
        pop rax
        cmovne esi, eax
        mov dword[rbp - 56], esi
        lea rdi, [rbp - 160]
        mov esi, r13d
        mov rdx, r8
        call tok_str_add2
        mov r8, r14
        mov rdi, r12
        mov rsi, rbx
        jmp ktcc_LBB118_7
ktcc_LBB118_22:
        lea rbx, [rbp - 160]
        mov rdi, rbx
        xor esi, esi
        call tok_str_add
        mov rax, qword[rbx]
        test rax, rax
        je ktcc_LBB118_23
        mov qword[rbp - 56], rax
        mov qword[rbp - 88], rax
ktcc_LBB118_25:
        mov r12b, 1
        lea r14, [rbp - 160]
        lea r13, [rbp - 224]
ktcc_LBB118_26:
        lea rdi, [rbp - 44]
        lea rsi, [rbp - 88]
        lea rdx, [rbp - 192]
        call TOK_GET
        mov ebx, dword[rbp - 44]
        test ebx, ebx
        je ktcc_LBB118_46
        cmp ebx, 256
        setl al
        not r12b
        or r12b, al
        test r12b, 1
        jne ktcc_LBB118_41
        mov edi, ebx
        call define_find
        test rax, rax
        je ktcc_LBB118_43
        mov r12, rax
        mov r15, qword[rbp - 104]
        mov rdi, qword[r15]
        mov esi, ebx
        call sym_find2
        test rax, rax
        je ktcc_LBB118_31
        mov r15, qword[rbp - 80]
        mov rdi, r15
        mov esi, 204
        xor edx, edx
        call tok_str_add2
        jmp ktcc_LBB118_43
ktcc_LBB118_41:
        cmp ebx, 92
        jne ktcc_LBB118_43
        test byte[parse_flags], 32
        je ktcc_LBB118_49
ktcc_LBB118_43:
        mov edi, ebx
        lea rsi, [rbp - 68]
        call check_space
        test eax, eax
        jne ktcc_LBB118_45
        mov rdi, r15
        mov esi, ebx
        lea rdx, [rbp - 192]
        call tok_str_add2
ktcc_LBB118_45:
        cmp ebx, 204
        setne r12b
        jmp ktcc_LBB118_26
ktcc_LBB118_31:
        mov rax, qword[rbp - 88]
        mov qword[rbp - 160], rax
        mov byte[rbp - 120], 2
        mov rcx, qword[macro_stack]
        mov qword[rbp - 136], rcx
        mov rcx, qword[macro_ptr]
        mov qword[rbp - 128], rcx
        mov qword[macro_ptr], rax
        mov qword[macro_stack], r14
        mov dword[tok], ebx
        mov rbx, qword[rbp - 80]
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r12
        mov ecx, dword[rbp - 92]
        call macro_subst_tok
        cmp byte[rbp - 120], 3
        je ktcc_LBB118_46
        mov rax, qword[macro_ptr]
        mov qword[rbp - 88], rax
        call end_macro
        movsxd rcx, dword[rbx + 8]
        test rcx, rcx
        mov r15, rbx
        je ktcc_LBB118_33
        mov rax, qword[r15]
        lea rbx, [rax + 4*rcx]
        mov qword[rbp - 224], rax
        and dword[rbp - 64], 0
        lea r12, [rbp - 64]
ktcc_LBB118_35:
        cmp rax, rbx
        jae ktcc_LBB118_37
        mov rdi, r12
        mov rsi, r13
        mov rdx, r14
        call TOK_GET
        mov rax, qword[rbp - 224]
        jmp ktcc_LBB118_35
ktcc_LBB118_37:
        mov ecx, dword[rbp - 64]
        cmp rcx, 32
        ja ktcc_LBB118_39
        mov rax, 4294973952
        bt rax, rcx
        push 1
        pop rax
        jb ktcc_LBB118_40
ktcc_LBB118_39:
        xor eax, eax
        cmp ecx, 13
        sete al
        jmp ktcc_LBB118_40
ktcc_LBB118_33:
        xor eax, eax
ktcc_LBB118_40:
        mov dword[rbp - 68], eax
        mov r12b, 1
        jmp ktcc_LBB118_26
ktcc_LBB118_46:
        mov rdi, qword[rbp - 56]
        test rdi, rdi
        je ktcc_LBB118_48
        call tok_str_free
ktcc_LBB118_48:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB118_49:
        lea rdi, [ktcc_L_str_47]
        xor eax, eax
        call tcc_error
sym_find2:
        push rbp
        mov rbp, rsp
        mov rax, rdi
ktcc_LBB119_1:
        test rax, rax
        je ktcc_LBB119_2
        mov ecx, dword[rax]
        cmp ecx, esi
        je ktcc_LBB119_3
        cmp ecx, -1
        je ktcc_LBB119_2
        mov rax, qword[rax + 48]
        jmp ktcc_LBB119_1
ktcc_LBB119_2:
        xor eax, eax
ktcc_LBB119_3:
        pop rbp
        ret
bn_lshift:
        push rbp
        mov rbp, rsp
        push 32
        pop rax
        sub eax, esi
        xor r8d, r8d
ktcc_LBB120_1:
        cmp r8, 2
        je ktcc_LBB120_3
        mov r9d, dword[rdi + 4*r8]
        mov r10d, r9d
        mov ecx, esi
        shl r10d, cl
        mov ecx, eax
        shr r9d, cl
        or r10d, edx
        mov dword[rdi + 4*r8], r10d
        inc r8
        mov edx, r9d
        jmp ktcc_LBB120_1
ktcc_LBB120_3:
        pop rbp
        ret
tok_str_add_tok:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        mov rbx, rdi
        mov rax, qword[kt_file]
        mov eax, dword[rax + 32]
        cmp eax, dword[rdi + 16]
        je ktcc_LBB121_2
        movsxd rcx, eax
        mov dword[rbx + 16], eax
        lea rdx, [rbp - 48]
        mov qword[rdx], rcx
        mov rdi, rbx
        mov esi, 192
        call tok_str_add2
ktcc_LBB121_2:
        mov esi, dword[tok]
        lea rdx, [tokc]
        mov rdi, rbx
        add rsp, 40
        pop rbx
        pop rbp
        jmp tok_str_add2
expr_const:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call expr_const1
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
        and ecx, 831
        cmp cx, 48
        jne ktcc_LBB122_2
        mov ebx, dword[rax + 32]
        call vpop
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ktcc_LBB122_2:
        lea rdi, [ktcc_L_str_97]
        call expect
expr_const1:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov bl, byte[const_wanted]
        mov byte[const_wanted], 1
        call expr_cond
        mov byte[const_wanted], bl
        add rsp, 8
        pop rbx
        pop rbp
        ret
vpop:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[vtop]
        movzx eax, word[rbx + 16]
        mov ecx, eax
        and ecx, 63
        cmp cx, 24
        jne ktcc_LBB124_3
        test byte[nocode_wanted], 1
        jne ktcc_LBB124_3
        mov edi, 55517
        call o
        mov rbx, qword[vtop]
        jmp ktcc_LBB124_5
ktcc_LBB124_3:
        and eax, 62
        cmp ax, 52
        jne ktcc_LBB124_5
        mov edi, dword[rbx + 32]
        call gsym
ktcc_LBB124_5:
        add rbx, -80
        mov qword[vtop], rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
expr_cond:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        call expr_lor
        cmp dword[tok], 63
        jne ktcc_LBB125_40
        call next
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
        and ecx, 831
        cmp cx, 48
        jne ktcc_LBB125_6
        mov r14b, byte[nocode_wanted]
        lea rbx, [rbp - 240]
        mov dword[rbx], 11
        call vdup
        mov rdi, rbx
        call gen_cast
        mov rax, qword[vtop]
        mov ebx, dword[rax + 32]
        call vpop
        test ebx, ebx
        je ktcc_LBB125_19
        cmp dword[tok], 58
        je ktcc_LBB125_5
        call vpop
        call gexpr
ktcc_LBB125_5:
        push 58
        pop rdi
        call skip
        mov byte[nocode_wanted], 1
        call expr_cond
        call vpop
        and r14b, 1
        mov byte[nocode_wanted], r14b
        jmp ktcc_LBB125_40
ktcc_LBB125_6:
        lea rcx, [__vstack+80]
        push 2
        pop r15
        cmp rax, rcx
        je ktcc_LBB125_8
        mov eax, dword[rax]
        and eax, 15
        lea ecx, [rax - 11]
        cmp eax, 10
        mov edx, 128
        cmovne edx, r15d
        cmp ecx, -3
        push 1
        pop rbx
        mov edi, edx
        cmovb edi, ebx
        cmp eax, 15
        cmove edi, edx
        call gv
        mov edi, ebx
        call save_regs
ktcc_LBB125_8:
        cmp dword[tok], 58
        jne ktcc_LBB125_10
        call gv_dup
        push 1
        pop rdi
        xor esi, esi
        call gvtst
        mov r14d, eax
        jmp ktcc_LBB125_11
ktcc_LBB125_10:
        push 1
        pop rdi
        xor esi, esi
        call gvtst
        mov r14d, eax
        call gexpr
ktcc_LBB125_11:
        mov rax, qword[vtop]
        mov r13d, dword[rax]
        mov rcx, qword[rax + 4]
        mov qword[rbp - 80], rcx
        mov ecx, dword[rax + 12]
        mov dword[rbp - 72], ecx
        push 80
        pop rcx
        lea rdi, [rbp - 160]
        mov rsi, rax
        rep movsb
        add rax, -80
        mov qword[vtop], rax
        push 58
        pop rdi
        call skip
        xor edi, edi
        call gjmp
        mov dword[rbp - 44], eax
        mov edi, r14d
        call gsym
        call expr_cond
        mov r14, qword[vtop]
        mov r12d, dword[r14]
        mov ebx, r13d
        mov eax, r13d
        and eax, 15
        mov ecx, r12d
        and ecx, 15
        cmp eax, 15
        ja ktcc_LBB125_41
        mov edx, 34560
        bt edx, eax
        jae ktcc_LBB125_41
ktcc_LBB125_13:
        cmp eax, 10
        sete dl
        cmp ecx, 10
        sete sil
        or sil, dl
        cmp sil, 1
        jne ktcc_LBB125_17
        mov dword[rbp - 64], 10
        push 10
ktcc_LBB125_15:
        pop r12
ktcc_LBB125_16:
        mov ebx, dword[rbp - 44]
        jmp ktcc_LBB125_24
ktcc_LBB125_17:
        cmp eax, 9
        sete al
        cmp ecx, 9
        sete cl
        or cl, al
        cmp cl, 1
        mov ebx, dword[rbp - 44]
        jne ktcc_LBB125_22
        mov dword[rbp - 64], 9
        push 9
        jmp ktcc_LBB125_23
ktcc_LBB125_19:
        call vpop
        cmp dword[tok], 58
        je ktcc_LBB125_21
        mov byte[nocode_wanted], 1
        call gexpr
        call vpop
        and r14b, 1
        mov byte[nocode_wanted], r14b
ktcc_LBB125_21:
        push 58
        pop rdi
        call skip
        call expr_cond
        jmp ktcc_LBB125_40
ktcc_LBB125_22:
        mov dword[rbp - 64], 8
        push 8
ktcc_LBB125_23:
        pop r12
ktcc_LBB125_24:
        test byte[r14 + 17], 1
        je ktcc_LBB125_26
        test byte[rbp - 143], 1
        jne ktcc_LBB125_27
ktcc_LBB125_26:
        xor r13d, r13d
        jmp ktcc_LBB125_28
ktcc_LBB125_27:
        mov eax, r12d
        and eax, 15
        cmp eax, 7
        sete r13b
ktcc_LBB125_28:
        lea rdi, [rbp - 64]
        call gen_cast
        mov rdi, qword[vtop]
        test r13b, r13b
        je ktcc_LBB125_30
        call mk_pointer
        jmp ktcc_LBB125_31
ktcc_LBB125_30:
        mov eax, dword[rdi]
        and eax, 15
        cmp eax, 7
        jne ktcc_LBB125_32
ktcc_LBB125_31:
        call gaddrof
ktcc_LBB125_32:
        mov dword[rbp - 44], r12d
        mov eax, r12d
        and eax, 15
        cmp eax, 10
        mov ecx, 128
        cmove r15d, ecx
        lea ecx, [rax - 11]
        xor edx, edx
        cmp eax, 12
        sete dl
        cmp ecx, -3
        lea r12d, [rdx + 2*rdx + 1]
        cmovae r12d, r15d
        cmp eax, 15
        cmove r12d, r15d
        mov edi, r12d
        call gv
        mov r14d, eax
        xor edi, edi
        call gjmp
        mov r15d, eax
        mov edi, ebx
        call gsym
        mov rdi, qword[vtop]
        push 80
        pop rcx
        lea rsi, [rbp - 160]
        rep movsb
        lea rdi, [rbp - 64]
        call gen_cast
        mov rdi, qword[vtop]
        test r13b, r13b
        je ktcc_LBB125_34
        call mk_pointer
        jmp ktcc_LBB125_35
ktcc_LBB125_34:
        mov eax, dword[rdi]
        and eax, 15
        cmp eax, 7
        jne ktcc_LBB125_36
ktcc_LBB125_35:
        call gaddrof
ktcc_LBB125_36:
        mov edi, r12d
        call gv
        cmp r14d, eax
        je ktcc_LBB125_38
        mov ebx, eax
        mov edi, r14d
        call save_reg
        lea rsi, [rbp - 240]
        mov eax, dword[rbp - 44]
        mov dword[rsi], eax
        and qword[rsi + 8], 0
        mov word[rsi + 16], bx
        and qword[rsi + 32], 0
        mov edi, r14d
        call kt_load
ktcc_LBB125_38:
        mov rax, qword[vtop]
        mov word[rax + 16], r14w
        mov edi, r15d
        call gsym
        test r13b, r13b
        je ktcc_LBB125_40
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp indir
ktcc_LBB125_40:
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB125_41:
        cmp ecx, 15
        ja ktcc_LBB125_43
        mov edx, 34560
        bt edx, ecx
        jb ktcc_LBB125_13
ktcc_LBB125_43:
        cmp eax, 12
        sete dl
        cmp ecx, 12
        sete sil
        or sil, dl
        cmp sil, 1
        jne ktcc_LBB125_46
        and ebx, 31
        cmp ebx, 28
        sete al
        and r12d, 31
        cmp r12d, 28
        sete cl
        or cl, al
        movzx r12d, cl
        shl r12d, 4
        or r12d, 12
ktcc_LBB125_45:
        mov dword[rbp - 64], r12d
        jmp ktcc_LBB125_16
ktcc_LBB125_46:
        lea r13, [r14 + 4]
        cmp eax, 4
        sete dl
        cmp ecx, 4
        sete sil
        or sil, dl
        cmp sil, 1
        jne ktcc_LBB125_49
        mov rdi, r14
        call is_null_pointer
        test eax, eax
        je ktcc_LBB125_54
        mov r12d, ebx
        mov dword[rbp - 64], ebx
        mov rax, qword[rbp - 80]
        mov qword[rbp - 60], rax
        mov eax, dword[rbp - 72]
        mov dword[rbp - 52], eax
        jmp ktcc_LBB125_16
ktcc_LBB125_49:
        cmp eax, 6
        sete dl
        cmp ecx, 6
        sete sil
        or sil, dl
        cmp sil, 1
        jne ktcc_LBB125_52
        lea rcx, [rbp - 60]
        cmp eax, 6
        jne ktcc_LBB125_55
ktcc_LBB125_51:
        mov r12d, ebx
        mov dword[rbp - 64], ebx
        mov eax, dword[rbp - 72]
        mov dword[rcx + 8], eax
        mov rax, qword[rbp - 80]
        jmp ktcc_LBB125_56
ktcc_LBB125_52:
        cmp eax, 7
        sete dl
        cmp ecx, 7
        sete sil
        or sil, dl
        cmp sil, 1
        jne ktcc_LBB125_57
        lea rcx, [rbp - 60]
        cmp eax, 7
        je ktcc_LBB125_51
        jmp ktcc_LBB125_55
ktcc_LBB125_54:
        lea rdi, [rbp - 160]
        call is_null_pointer
        lea rcx, [rbp - 60]
        test eax, eax
        je ktcc_LBB125_51
ktcc_LBB125_55:
        mov dword[rbp - 64], r12d
        mov eax, dword[r13 + 8]
        mov dword[rcx + 8], eax
        mov rax, qword[r13]
ktcc_LBB125_56:
        mov qword[rcx], rax
        jmp ktcc_LBB125_16
ktcc_LBB125_57:
        cmp eax, 3
        sete al
        cmp ecx, 3
        sete cl
        or cl, al
        cmp cl, 1
        jne ktcc_LBB125_59
        mov dword[rbp - 64], 3
        push 3
        jmp ktcc_LBB125_15
ktcc_LBB125_59:
        and ebx, 31
        cmp ebx, 16
        sete al
        and r12d, 31
        cmp r12d, 16
        sete cl
        or cl, al
        movzx r12d, cl
        shl r12d, 4
        jmp ktcc_LBB125_45
expr_lor:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        call expr_land
        cmp dword[tok], 161
        jne ktcc_LBB126_6
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        and eax, 831
        cmp ax, 48
        jne ktcc_LBB126_7
        lea rbx, [rbp - 40]
        mov dword[rbx], 11
        and dword[rbp - 24], 0
        call next
        mov rdi, rbx
        call gen_cast
        mov rax, qword[vtop]
        cmp qword[rax + 32], 0
        je ktcc_LBB126_4
        mov bl, byte[nocode_wanted]
        mov byte[nocode_wanted], 1
        call expr_lor
        call vpop
        mov byte[nocode_wanted], bl
        jmp ktcc_LBB126_5
ktcc_LBB126_7:
        push 1
        pop rdi
        call save_regs
        xor ebx, ebx
ktcc_LBB126_8:
        xor edi, edi
        mov esi, ebx
        call gvtst
        mov ebx, eax
        cmp dword[tok], 161
        jne ktcc_LBB126_10
        call next
        call expr_land
        jmp ktcc_LBB126_8
ktcc_LBB126_10:
        push 52
        pop rdi
        mov esi, ebx
        add rsp, 40
        pop rbx
        pop rbp
        jmp vseti
ktcc_LBB126_4:
        call vpop
        call expr_lor
        lea rdi, [rbp - 40]
        call gen_cast
ktcc_LBB126_5:
        lea rdi, [rbp - 24]
        call gen_cast
ktcc_LBB126_6:
        add rsp, 40
        pop rbx
        pop rbp
        ret
vdup:
        push rbp
        mov rbp, rsp
        mov rdi, qword[vtop]
        pop rbp
        jmp vpushv
        align 8
ktcc_LCPI128_0:
        dq 6881500230622117888
        align 4
ktcc_LCPI128_1:
        dd 0x5f000000
gen_cast:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, rdi
        mov r15, qword[vtop]
        mov eax, dword[r15 + 16]
        bt eax, 10
        jae ktcc_LBB128_2
        and eax, 64511
        mov word[r15 + 16], ax
        mov edi, dword[r15]
        call force_charshort_cast
        mov r15, qword[vtop]
ktcc_LBB128_2:
        mov ecx, dword[r15]
        test cl, 64
        je ktcc_LBB128_5
        test byte[nocode_wanted], 1
        jne ktcc_LBB128_5
        push 1
        pop rdi
        call gv
        mov r15, qword[vtop]
        mov ecx, dword[r15]
ktcc_LBB128_5:
        mov qword[rbp - 56], rbx
        mov eax, dword[rbx]
        mov r14d, eax
        and r14d, 31
        mov ebx, ecx
        and ebx, 31
        cmp ebx, r14d
        jne ktcc_LBB128_9
        and eax, 15
        cmp eax, 4
        jne ktcc_LBB128_46
        movzx ebx, word[r15 + 16]
        bt ebx, 8
        jb ktcc_LBB128_46
        and ebx, 36607
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 8]
        mov edi, dword[rax + 24]
        call lvalue_type
        and eax, 28672
        or eax, ebx
        mov word[r15 + 16], ax
        jmp ktcc_LBB128_46
ktcc_LBB128_9:
        mov r13d, ecx
        and r13d, 15
        lea esi, [r13 - 8]
        cmp esi, 3
        setb dil
        cmp r13d, 15
        sete dl
        or dl, dil
        mov r12d, eax
        and r12d, 15
        lea edi, [r12 - 8]
        cmp edi, 3
        setb dil
        cmp r12d, 15
        sete r8b
        movzx r9d, word[r15 + 16]
        and r9d, 831
        cmp r9w, 48
        jne ktcc_LBB128_13
        cmp ebx, 9
        je ktcc_LBB128_19
        cmp ebx, 8
        jne ktcc_LBB128_21
        fld dword[r15 + 32]
        jmp ktcc_LBB128_20
ktcc_LBB128_13:
        cmp r14d, 11
        jne ktcc_LBB128_16
        cmp r9w, 560
        jne ktcc_LBB128_16
        mov word[r15 + 16], 48
        mov qword[r15 + 32], 1
        jmp ktcc_LBB128_46
ktcc_LBB128_16:
        cmp byte[nocode_wanted], 0
        jne ktcc_LBB128_46
        or r8b, dil
        and dl, r8b
        cmp dl, 1
        jne ktcc_LBB128_32
        mov edi, r14d
        call gen_cvt_ftof
        jmp ktcc_LBB128_46
ktcc_LBB128_19:
        fld qword[r15 + 32]
ktcc_LBB128_20:
        fstp tbyte[r15 + 32]
ktcc_LBB128_21:
        cmp r12d, 15
        ja ktcc_LBB128_28
        mov edi, 34560
        bt edi, r12d
        jae ktcc_LBB128_28
        cmp esi, 3
        jb ktcc_LBB128_42
        cmp r13d, 15
        je ktcc_LBB128_42
        and ecx, 16
        shr ecx, 4
        cmp r13d, 12
        jne ktcc_LBB128_30
        mov rax, qword[r15 + 32]
        test rax, rax
        setns dl
        or dl, cl
        cmp dl, 1
        jne ktcc_LBB128_38
        mov qword[rbp - 96], rax
        xor ecx, ecx
        test rax, rax
        sets cl
        fild qword[rbp - 96]
        lea rax, [ktcc_LCPI128_0]
        fadd dword[rax + 4*rcx]
        jmp ktcc_LBB128_41
ktcc_LBB128_28:
        cmp r14d, 28
        setne sil
        xor dl, 1
        or sil, dl
        jne ktcc_LBB128_36
        fld tbyte[r15 + 32]
        fld dword[ktcc_LCPI128_1]
        xor eax, eax
        fucomi st1
        setbe al
        fldz
        fcmovbe st0, st1
        fstp st1
        fsubp st1, st0
        fnstcw word[rbp - 44]
        movzx ecx, word[rbp - 44]
        or ecx, 3072
        mov word[rbp - 48], cx
        fldcw word[rbp - 48]
        fistp qword[rbp - 64]
        fldcw word[rbp - 44]
        shl rax, 63
        xor rax, qword[rbp - 64]
        jmp ktcc_LBB128_59
ktcc_LBB128_30:
        mov rax, qword[r15 + 32]
        test rax, -2147483648
        sete dl
        or dl, cl
        cmp dl, 1
        jne ktcc_LBB128_39
        mov eax, eax
        mov qword[rbp - 80], rax
        fild qword[rbp - 80]
        jmp ktcc_LBB128_41
ktcc_LBB128_32:
        cmp r12d, 15
        ja ktcc_LBB128_63
        mov eax, 34560
        bt eax, r12d
        jae ktcc_LBB128_63
        cmp ebx, 28
        jne ktcc_LBB128_47
        xor ebx, ebx
        cmp r14d, 10
        sete bl
        lea eax, [rbx + 392]
        cmp r14d, 8
        mov edi, 391
        cmovne edi, eax
        call vpush_global_sym
        push 2
        pop rdi
        call vrott
        push 1
        pop rdi
        call gfunc_call
        xor edi, edi
        call vpushi
        lea eax, [8*rbx + 16]
        mov rcx, qword[vtop]
        mov word[rcx + 16], ax
        jmp ktcc_LBB128_46
ktcc_LBB128_36:
        cmp r14d, 11
        setne sil
        or sil, dl
        jne ktcc_LBB128_52
        fld tbyte[r15 + 32]
        fldz
        fucomip st1
        fstp st0
        setp al
        setne cl
        or cl, al
        movzx eax, cl
ktcc_LBB128_59:
        mov qword[r15 + 32], rax
        jmp ktcc_LBB128_46
ktcc_LBB128_38:
        xor ecx, ecx
        neg rax
        mov qword[rbp - 104], rax
        sets cl
        fild qword[rbp - 104]
        lea rax, [ktcc_LCPI128_0]
        fadd dword[rax + 4*rcx]
        jmp ktcc_LBB128_40
ktcc_LBB128_39:
        neg eax
        mov qword[rbp - 88], rax
        fild qword[rbp - 88]
ktcc_LBB128_40:
        fchs
ktcc_LBB128_41:
        fstp tbyte[r15 + 32]
ktcc_LBB128_42:
        cmp r14d, 9
        je ktcc_LBB128_45
        cmp r14d, 8
        jne ktcc_LBB128_46
        fld tbyte[r15 + 32]
        fstp dword[r15 + 32]
        jmp ktcc_LBB128_46
ktcc_LBB128_45:
        fld tbyte[r15 + 32]
        fstp qword[r15 + 32]
ktcc_LBB128_46:
        mov rax, qword[vtop]
        mov rcx, qword[rbp - 56]
        movups xmm0, dqword[rcx]
        movups dqword[rax], xmm0
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB128_47:
        cmp r12d, 10
        jne ktcc_LBB128_60
        push 24
        pop rdi
        call save_reg
        push 1
        pop rdi
        call gv
        mov rax, qword[vtop]
        mov ecx, dword[rax]
        mov edx, ecx
        and edx, 15
        mov r14d, 147096392
        mov r15d, 2370783
        cmp edx, 12
        je ktcc_LBB128_51
        and ecx, 31
        mov r15d, 2360539
        cmp ecx, 16
        jne ktcc_LBB128_51
        push 106
        pop rdi
        call o
        xor edi, edi
        call g
        mov r14d, 281314120
        mov rax, qword[vtop]
        mov r15d, 2370783
ktcc_LBB128_51:
        movzx edi, word[rax + 16]
        and edi, 63
        add edi, 80
        call o
        mov edi, r15d
        call o
        mov edi, r14d
        call o
        mov rax, qword[vtop]
        mov word[rax + 16], 24
        jmp ktcc_LBB128_46
ktcc_LBB128_52:
        cmp r13d, 15
        ja ktcc_LBB128_72
        mov edx, 34560
        bt edx, r13d
        jae ktcc_LBB128_72
        fld tbyte[r15 + 32]
        fld dword[ktcc_LCPI128_1]
        xor ecx, ecx
        fucomi st1
        setbe cl
        fldz
        fcmovbe st0, st1
        fstp st1
        fsubp st1, st0
        fnstcw word[rbp - 42]
        movzx edx, word[rbp - 42]
        or edx, 3072
        mov word[rbp - 46], dx
        fldcw word[rbp - 46]
        fistp qword[rbp - 72]
        fldcw word[rbp - 42]
        shl rcx, 63
        xor rcx, qword[rbp - 72]
ktcc_LBB128_55:
        mov qword[r15 + 32], rcx
ktcc_LBB128_56:
        cmp r14d, 28
        je ktcc_LBB128_46
        cmp r14d, 11
        jne ktcc_LBB128_67
        xor eax, eax
        cmp qword[r15 + 32], 0
        setne al
        jmp ktcc_LBB128_59
ktcc_LBB128_60:
        push 2
        pop rdi
        call get_reg
        mov r14d, eax
        push 1
        pop rdi
        call gv
        xor edi, edi
        cmp r12d, 8
        sete dil
        or edi, 242
        call o
        mov rax, qword[vtop]
        mov eax, dword[rax]
        mov ecx, eax
        and ecx, 31
        cmp ecx, 16
        setne cl
        and eax, 15
        cmp eax, 12
        setne al
        test cl, al
        jne ktcc_LBB128_62
        push 72
        pop rdi
        call o
ktcc_LBB128_62:
        mov edi, 10767
        call o
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        and eax, 63
        mov ecx, r14d
        and ecx, 7
        lea edi, [rax + 8*rcx]
        add edi, 192
        call o
        mov rax, qword[vtop]
        mov word[rax + 16], r14w
        jmp ktcc_LBB128_46
ktcc_LBB128_63:
        cmp r13d, 15
        ja ktcc_LBB128_78
        mov eax, 34560
        bt eax, r13d
        jae ktcc_LBB128_78
        cmp r14d, 11
        jne ktcc_LBB128_70
ktcc_LBB128_66:
        xor edi, edi
        call vpushi
        mov edi, 149
        call gen_op
        jmp ktcc_LBB128_46
ktcc_LBB128_67:
        mov ecx, eax
        and ecx, 23
        cmp ecx, 4
        je ktcc_LBB128_46
        xor edx, edx
        cmp r12d, 2
        setne dl
        neg edx
        or edx, 65535
        cmp r12d, 1
        mov ecx, 255
        cmovne ecx, edx
        mov edx, dword[r15 + 32]
        and edx, ecx
        mov qword[r15 + 32], rdx
        test al, 16
        jne ktcc_LBB128_46
        shr ecx, 1
        inc ecx
        and ecx, edx
        neg rcx
        or rcx, rdx
        mov qword[r15 + 32], rcx
        jmp ktcc_LBB128_46
ktcc_LBB128_70:
        xor ebx, ebx
        cmp r12d, 12
        cmove ebx, r14d
        cmp r14d, 16
        cmove ebx, r14d
        cmp ebx, 28
        jne ktcc_LBB128_76
        xor eax, eax
        cmp r13d, 10
        setne al
        lea eax, [2*rax + 394]
        cmp r13d, 8
        mov edi, 395
        cmovne edi, eax
        call vpush_global_sym
        push 2
        pop rdi
        call vrott
        push 1
        pop rdi
        call gfunc_call
        xor edi, edi
        call vpushi
        mov rax, qword[vtop]
        mov dword[rax + 16], 131072
        jmp ktcc_LBB128_46
ktcc_LBB128_72:
        cmp ebx, 28
        je ktcc_LBB128_56
        test cl, 16
        jne ktcc_LBB128_90
        and ecx, 7
        cmp ecx, 4
        je ktcc_LBB128_56
        mov rcx, qword[r15 + 32]
        mov edx, ecx
        and ecx, -2147483648
        neg rcx
        or rcx, rdx
        jmp ktcc_LBB128_55
ktcc_LBB128_76:
        cmp r13d, 10
        jne ktcc_LBB128_84
        push 9
        pop rdi
        call gen_cvt_ftof
        push 2
        pop rdi
        call gv
        test ebx, ebx
        setne r15b
        push 1
        pop rdi
        call get_reg
        mov r14d, eax
        jmp ktcc_LBB128_86
ktcc_LBB128_78:
        cmp r12d, 12
        ja ktcc_LBB128_91
        mov eax, 4176
        bt eax, r12d
        jae ktcc_LBB128_91
        cmp r13d, 12
        ja ktcc_LBB128_82
        bt eax, r13d
        jb ktcc_LBB128_46
ktcc_LBB128_82:
        push 1
        pop rdi
        call gv
        cmp ebx, 16
        je ktcc_LBB128_46
        push 1
        pop rdi
        call gv
        mov r14d, eax
        mov edi, 25416
        call o
        and r14d, 7
        lea edi, [r14 + 8*r14]
        add edi, 192
        call o
        jmp ktcc_LBB128_46
ktcc_LBB128_84:
        push 2
        pop rdi
        call gv
        test ebx, ebx
        setne r15b
        push 1
        pop rdi
        call get_reg
        mov r14d, eax
        mov edi, 243
        cmp r13d, 8
        je ktcc_LBB128_87
        cmp r13d, 9
        jne ktcc_LBB128_99
ktcc_LBB128_86:
        mov edi, 242
ktcc_LBB128_87:
        call o
        movzx edi, r15b
        mov esi, r14d
        xor edx, edx
        mov ecx, 11279
        call orex
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        and eax, 7
        mov ecx, r14d
        and ecx, 31
        lea edi, [rax + 8*rcx]
        or edi, 192
        call o
        mov rax, qword[vtop]
        mov word[rax + 16], r14w
        test ebx, ebx
        jne ktcc_LBB128_46
        mov rcx, qword[rbp - 56]
        test byte[rcx], 31
        je ktcc_LBB128_46
        and dword[rax], 0
        mov rdi, qword[rbp - 56]
        call gen_cast
        jmp ktcc_LBB128_46
ktcc_LBB128_90:
        and dword[r15 + 36], 0
        jmp ktcc_LBB128_56
ktcc_LBB128_91:
        cmp r14d, 11
        je ktcc_LBB128_66
        lea eax, [r12 - 1]
        cmp eax, 2
        jae ktcc_LBB128_96
        cmp ebx, 4
        jne ktcc_LBB128_95
        and dword[r15], 0
        lea rdi, [ktcc_L_str_286]
        xor eax, eax
        call tcc_warning
ktcc_LBB128_95:
        mov edi, r14d
        call force_charshort_cast
        jmp ktcc_LBB128_46
ktcc_LBB128_96:
        test r12d, r12d
        jne ktcc_LBB128_46
        cmp ebx, 12
        jne ktcc_LBB128_46
        call lexpand
        call vpop
        jmp ktcc_LBB128_46
ktcc_LBB128_99:
        call abort
gexpr:
        push rbp
        mov rbp, rsp
ktcc_LBB129_1:
        call expr_eq
        cmp dword[tok], 44
        jne ktcc_LBB129_3
        call vpop
        call next
        jmp ktcc_LBB129_1
ktcc_LBB129_3:
        pop rbp
        ret
skip:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        mov edi, dword[tok]
        cmp edi, ebx
        jne ktcc_LBB130_1
        add rsp, 8
        pop rbx
        pop rbp
        jmp next
ktcc_LBB130_1:
        lea rsi, [tokc]
        call get_tok_str
        lea rdi, [ktcc_L_str_287]
        mov esi, ebx
        mov rdx, rax
        xor eax, eax
        call tcc_error
gv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, edi
        mov r15, qword[vtop]
        mov eax, dword[r15]
        test al, 64
        jne ktcc_LBB131_9
        and eax, 15
        cmp eax, 15
        ja ktcc_LBB131_11
        mov ecx, 34560
        bt ecx, eax
        jae ktcc_LBB131_11
        movzx ecx, word[r15 + 16]
        mov eax, ecx
        and eax, 319
        cmp ax, 48
        jne ktcc_LBB131_12
        lea r12, [rbp - 56]
        mov rdi, r15
        mov rsi, r12
        call type_size
        mov r14d, eax
        mov rdi, qword[data_section]
        mov rax, qword[rdi]
        movsxd rcx, dword[r12]
        add rax, rcx
        dec rax
        neg ecx
        movsxd r12, ecx
        and r12, rax
        mov qword[rdi], r12
        cmp r14d, 16
        jne ktcc_LBB131_6
        movzx eax, word[r15 + 40]
        mov dword[r15 + 40], eax
        and dword[r15 + 44], 0
ktcc_LBB131_6:
        movsxd rsi, r14d
        call section_ptr_add
        mov ecx, r14d
        sar ecx, 2
        mov rdi, qword[vtop]
        xor edx, edx
        test ecx, ecx
        cmovle ecx, edx
ktcc_LBB131_7:
        cmp rcx, rdx
        je ktcc_LBB131_10
        mov esi, dword[rdi + 4*rdx + 32]
        mov dword[rax + 4*rdx], esi
        inc rdx
        jmp ktcc_LBB131_7
ktcc_LBB131_9:
        mov r13d, eax
        shr r13d, 19
        and r13d, 63
        mov r12d, eax
        shr r12d, 25
        and r12d, 63
        mov ecx, eax
        and ecx, 524223
        mov dword[r15], ecx
        mov ecx, eax
        and ecx, 15
        xor edx, edx
        xor r14d, r14d
        cmp ecx, 12
        cmove edx, ecx
        sete r14b
        shl r14d, 5
        add r14d, 32
        lea esi, [rdx + 16]
        cmp ecx, 11
        cmove edx, esi
        test al, 16
        cmovne edx, esi
        lea rdi, [rbp - 56]
        mov dword[rdi], edx
        call gen_cast
        add r13d, r12d
        mov edi, r14d
        sub edi, r13d
        call vpushi
        push 1
        pop rdi
        call gen_op
        sub r14d, r12d
        mov edi, r14d
        call vpushi
        push 2
        pop rdi
        call gen_op
        mov edi, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gv
ktcc_LBB131_10:
        mov rsi, qword[data_section]
        and r14d, -4
        movsxd rcx, r14d
        mov rdx, r12
        call get_sym_ref
        mov r15, qword[vtop]
        mov ecx, 768
        or ecx, dword[r15 + 16]
        mov word[r15 + 16], cx
        mov qword[r15 + 64], rax
        and qword[r15 + 32], 0
        jmp ktcc_LBB131_12
ktcc_LBB131_11:
        movzx ecx, word[r15 + 16]
ktcc_LBB131_12:
        mov r14d, ecx
        and r14d, 63
        cmp ebx, 4
        jne ktcc_LBB131_14
        push 16
        pop r12
        jmp ktcc_LBB131_15
ktcc_LBB131_14:
        mov eax, ebx
        and eax, 2
        cmp eax, 1
        push 2
        pop rax
        sbb eax, 0
        cmp ebx, 4096
        mov r12d, 8192
        cmovne r12d, eax
ktcc_LBB131_15:
        cmp r14w, 48
        setae al
        shr ecx, 8
        and ecx, 1
        or cl, al
        jne ktcc_LBB131_20
        mov ecx, r14d
        lea rax, [reg_classes]
        test dword[rax + 4*rcx], ebx
        je ktcc_LBB131_20
        mov ecx, dword[r15]
        and ecx, 15
        cmp ecx, 15
        je ktcc_LBB131_19
        cmp ecx, 14
        jne ktcc_LBB131_36
ktcc_LBB131_19:
        movzx ecx, word[r15 + 18]
        test dword[rax + 4*rcx], r12d
        jne ktcc_LBB131_36
ktcc_LBB131_20:
        mov edi, ebx
        call get_reg
        mov r14d, eax
        mov rsi, qword[vtop]
        mov r13d, dword[rsi]
        mov ecx, r13d
        and ecx, 15
        mov eax, r13d
        not eax
        test al, 14
        jne ktcc_LBB131_24
        xor eax, eax
        cmp ecx, 14
        sete cl
        cmp r14d, 47
        jg ktcc_LBB131_28
        test byte[rsi + 17], 1
        jne ktcc_LBB131_28
        mov edi, r14d
        call kt_load
        call vdup
        mov rax, qword[vtop]
        mov word[rax - 64], r14w
        movzx ecx, word[rax - 62]
        mov word[rax + 16], cx
        jmp ktcc_LBB131_29
ktcc_LBB131_24:
        movzx eax, word[rsi + 16]
        mov edx, eax
        shr edx, 8
        add ecx, -11
        cmp ecx, -3
        setb cl
        and cl, dl
        cmp cl, 1
        jne ktcc_LBB131_30
        test al, 64
        jne ktcc_LBB131_31
        bt eax, 12
        jb ktcc_LBB131_32
        bt eax, 13
        push 2
        pop rcx
        cmovae ecx, r13d
        jmp ktcc_LBB131_34
ktcc_LBB131_28:
        mov al, cl
        lea ebx, [rax + 2*rax]
        add ebx, 9
        push 1
        pop rdi
        call save_regs
        mov rsi, qword[vtop]
        mov dword[rsi], ebx
        mov edi, r14d
        call kt_load
        call vdup
        mov rax, qword[vtop]
        mov word[rax - 64], r14w
        mov dword[rax], 12
        call gaddrof
        push 8
        pop rdi
        call vpushi
        push 43
        pop rdi
        call gen_op
        mov rax, qword[vtop]
        or word[rax + 16], 256
        mov dword[rax], ebx
ktcc_LBB131_29:
        mov edi, r12d
        call get_reg
        mov ebx, eax
        mov rsi, qword[vtop]
        mov edi, eax
        call kt_load
        call vpop
        mov r15, qword[vtop]
        mov word[r15 + 18], bx
        jmp ktcc_LBB131_35
ktcc_LBB131_30:
        mov edi, r14d
        call kt_load
        mov r15, qword[vtop]
        jmp ktcc_LBB131_36
ktcc_LBB131_31:
        push 4
        jmp ktcc_LBB131_33
ktcc_LBB131_32:
        push 1
ktcc_LBB131_33:
        pop rcx
ktcc_LBB131_34:
        shr eax, 10
        and eax, 16
        or eax, ecx
        mov dword[rsi], eax
        mov edi, r14d
        call kt_load
        mov r15, qword[vtop]
ktcc_LBB131_35:
        mov dword[r15], r13d
ktcc_LBB131_36:
        mov word[r15 + 16], r14w
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
save_regs:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, edi
        neg rax
        imul rbx, rax, 80
        add rbx, qword[vtop]
        lea r14, [__vstack+80]
ktcc_LBB132_1:
        cmp r14, rbx
        ja ktcc_LBB132_5
        movzx edi, word[r14 + 16]
        and edi, 63
        cmp di, 47
        ja ktcc_LBB132_4
        call save_reg
ktcc_LBB132_4:
        add r14, 80
        jmp ktcc_LBB132_1
ktcc_LBB132_5:
        pop rbx
        pop r14
        pop rbp
        ret
gv_dup:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 80
        mov rax, qword[vtop]
        mov ebx, dword[rax]
        mov eax, ebx
        and eax, 15
        lea ecx, [rax - 8]
        cmp ecx, 3
        jb ktcc_LBB133_5
        cmp eax, 15
        je ktcc_LBB133_5
        cmp eax, 12
        jne ktcc_LBB133_3
        call lexpand
        call gv_dup
        call vswap
        push 3
        pop r14
        mov edi, r14d
        call vrotb
        call gv_dup
        push 4
        pop rdi
        call vrotb
        mov edi, ebx
        call lbuild
        mov edi, r14d
        call vrotb
        mov edi, r14d
        call vrotb
        call vswap
        mov edi, ebx
        call lbuild
        add rsp, 80
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp vswap
ktcc_LBB133_5:
        cmp eax, 10
        mov eax, 128
        push 2
        pop r14
        cmove r14d, eax
ktcc_LBB133_6:
        lea r15, [rbp - 112]
        mov dword[r15], ebx
        mov edi, r14d
        call gv
        mov r12d, eax
        mov edi, r14d
        call get_reg
        mov ebx, eax
        mov word[r15 + 16], r12w
        and qword[r15 + 32], 0
        mov edi, eax
        mov rsi, r15
        call kt_load
        call vdup
        cmp r12d, ebx
        je ktcc_LBB133_8
        mov rax, qword[vtop]
        mov word[rax + 16], bx
ktcc_LBB133_8:
        add rsp, 80
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB133_3:
        push 1
        pop r14
        xor ebx, ebx
        jmp ktcc_LBB133_6
gvtst:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
        mov edx, ecx
        and edx, 63
        add edx, -54
        cmp dx, -4
        ja ktcc_LBB134_2
        xor edi, edi
        call vpushi
        mov edi, 149
        call gen_op
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
ktcc_LBB134_2:
        and ecx, 831
        cmp cx, 48
        jne ktcc_LBB134_6
        xor ecx, ecx
        cmp qword[rax + 32], 0
        setne cl
        cmp r14d, ecx
        je ktcc_LBB134_5
        mov edi, ebx
        call gjmp
        mov ebx, eax
        mov rax, qword[vtop]
ktcc_LBB134_5:
        add rax, -80
        mov qword[vtop], rax
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
ktcc_LBB134_6:
        mov edi, r14d
        mov esi, ebx
        pop rbx
        pop r14
        pop rbp
        jmp gtst
gjmp:
        push rbp
        mov rbp, rsp
        mov esi, edi
        mov edi, 233
        pop rbp
        jmp oad
gsym:
        push rbp
        mov rbp, rsp
        mov esi, dword[ind]
        pop rbp
        jmp gsym_addr
is_null_pointer:
        push rbp
        mov rbp, rsp
        movzx ecx, word[rdi + 16]
        and ecx, 831
        xor eax, eax
        cmp cx, 48
        jne ktcc_LBB137_8
        mov ecx, dword[rdi]
        and ecx, 15
        cmp ecx, 12
        je ktcc_LBB137_6
        cmp ecx, 4
        je ktcc_LBB137_7
        test ecx, ecx
        jne ktcc_LBB137_8
        cmp dword[rdi + 32], 0
        je ktcc_LBB137_5
        jmp ktcc_LBB137_8
ktcc_LBB137_7:
        xor eax, eax
        cmp qword[rdi + 32], 0
        sete al
        jmp ktcc_LBB137_8
ktcc_LBB137_6:
        cmp qword[rdi + 32], 0
        jne ktcc_LBB137_8
ktcc_LBB137_5:
        push 1
        pop rax
ktcc_LBB137_8:
        pop rbp
        ret
mk_pointer:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        push -1
        pop rcx
        mov edi, 536870912
        mov rsi, rbx
        xor edx, edx
        call sym_push
        mov ecx, 1689472
        and ecx, dword[rbx]
        or ecx, 4
        mov dword[rbx], ecx
        mov qword[rbx + 8], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
gaddrof:
        push rbp
        mov rbp, rsp
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
        test cl, 64
        je ktcc_LBB139_3
        test byte[nocode_wanted], 1
        jne ktcc_LBB139_3
        push 1
        pop rdi
        call gv
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
ktcc_LBB139_3:
        mov edx, ecx
        and edx, -257
        mov esi, ecx
        and esi, 63
        and ecx, -28992
        or ecx, 306
        cmp si, 49
        cmovne ecx, edx
        mov word[rax + 16], cx
        pop rbp
        ret
indir:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[vtop]
        mov eax, dword[rbx]
        and eax, 15
        cmp eax, 4
        je ktcc_LBB140_3
        cmp eax, 6
        je ktcc_LBB140_8
        lea rdi, [ktcc_L_str_191]
        call expect
ktcc_LBB140_3:
        test byte[rbx + 17], 1
        je ktcc_LBB140_6
        test byte[nocode_wanted], 1
        jne ktcc_LBB140_6
        push 1
        pop rdi
        call gv
        mov rbx, qword[vtop]
ktcc_LBB140_6:
        mov rax, qword[rbx + 8]
        movups xmm0, dqword[rax + 24]
        movups dqword[rbx], xmm0
        mov edi, dword[rbx]
        test edi, 131104
        setne al
        mov ecx, edi
        and ecx, 15
        cmp ecx, 6
        sete cl
        or cl, al
        jne ktcc_LBB140_8
        call lvalue_type
        or word[rbx + 16], ax
ktcc_LBB140_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
expr_land:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        call expr_or
        cmp dword[tok], 160
        jne ktcc_LBB141_6
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        and eax, 831
        cmp ax, 48
        jne ktcc_LBB141_7
        lea rbx, [rbp - 48]
        mov dword[rbx], 11
        and dword[rbp - 32], 0
        call next
        mov rdi, rbx
        call gen_cast
        mov rax, qword[vtop]
        cmp qword[rax + 32], 0
        je ktcc_LBB141_4
        call vpop
        call expr_land
        lea rdi, [rbp - 48]
        call gen_cast
        jmp ktcc_LBB141_5
ktcc_LBB141_7:
        push 1
        pop rbx
        mov edi, ebx
        call save_regs
        xor r14d, r14d
ktcc_LBB141_8:
        mov edi, ebx
        mov esi, r14d
        call gvtst
        mov r14d, eax
        cmp dword[tok], 160
        jne ktcc_LBB141_10
        call next
        call expr_or
        jmp ktcc_LBB141_8
ktcc_LBB141_10:
        push 53
        pop rdi
        mov esi, r14d
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        jmp vseti
ktcc_LBB141_4:
        mov bl, byte[nocode_wanted]
        mov byte[nocode_wanted], 1
        call expr_land
        call vpop
        mov byte[nocode_wanted], bl
ktcc_LBB141_5:
        lea rdi, [rbp - 32]
        call gen_cast
ktcc_LBB141_6:
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
vseti:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov edx, esi
        lea rax, [rbp - 16]
        and dword[rax], 0
        mov esi, edi
        and qword[rax + 8], 0
        mov rdi, rax
        call vset
        add rsp, 16
        pop rbp
        ret
expr_or:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call expr_xor
        push 124
        pop rbx
ktcc_LBB143_1:
        cmp dword[tok], 124
        jne ktcc_LBB143_3
        call next
        call expr_xor
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB143_1
ktcc_LBB143_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
expr_xor:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call expr_and
        push 94
        pop rbx
ktcc_LBB144_1:
        cmp dword[tok], 94
        jne ktcc_LBB144_3
        call next
        call expr_and
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB144_1
ktcc_LBB144_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
gen_op:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov r14d, edi
        mov rsi, qword[vtop]
        mov eax, dword[rsi - 80]
        mov edi, dword[rsi]
        mov edx, eax
        and edx, 15
        mov ecx, edi
        and ecx, 15
        cmp edx, 4
        sete r8b
        cmp ecx, 4
        sete r9b
        or r9b, r8b
        push 2
        pop rbx
        push 28
        pop r13
        cmp r9b, 1
        jne ktcc_LBB145_3
        lea rdi, [rsi - 80]
        lea r8d, [r14 - 146]
        cmp r8d, 15
        ja ktcc_LBB145_17
        mov edx, r14d
        call check_comparison_pointer_types
        jmp ktcc_LBB145_9
ktcc_LBB145_3:
        cmp edx, 15
        ja ktcc_LBB145_28
        mov esi, 34560
        bt esi, edx
        jae ktcc_LBB145_28
ktcc_LBB145_5:
        cmp edx, 9
        sete al
        cmp ecx, 9
        sete sil
        or sil, al
        movzx r13d, sil
        or r13d, 8
        cmp ecx, 10
        cmove r13d, ecx
        cmp edx, 10
        cmove r13d, edx
        lea eax, [r14 - 160]
        cmp eax, -15
        ja ktcc_LBB145_8
        cmp r14d, 47
        ja ktcc_LBB145_150
        mov eax, r14d
        mov rcx, 189115999977472
        bt rcx, rax
        jae ktcc_LBB145_150
ktcc_LBB145_8:
        test r13b, 16
        je ktcc_LBB145_39
ktcc_LBB145_9:
        cmp r14d, 2
        je ktcc_LBB145_36
        cmp r14d, 37
        je ktcc_LBB145_38
        cmp r14d, 159
        je ktcc_LBB145_37
        cmp r14d, 156
        je ktcc_LBB145_33
        cmp r14d, 157
        je ktcc_LBB145_35
        cmp r14d, 158
        je ktcc_LBB145_34
        cmp r14d, 47
        jne ktcc_LBB145_39
        mov r14d, 176
        jmp ktcc_LBB145_39
ktcc_LBB145_17:
        mov r8d, ecx
        xor r8d, 4
        xor edx, 4
        or edx, r8d
        jne ktcc_LBB145_21
        cmp r14d, 45
        jne ktcc_LBB145_147
        push 45
        pop rdx
        call check_comparison_pointer_types
        mov rax, qword[vtop]
        lea rdi, [rax - 80]
        test byte[rax - 78], 2
        jne ktcc_LBB145_61
        call pointed_size
        mov edi, eax
        call vpushi
        jmp ktcc_LBB145_62
ktcc_LBB145_21:
        cmp r14d, 43
        je ktcc_LBB145_23
        cmp r14d, 45
        jne ktcc_LBB145_147
ktcc_LBB145_23:
        cmp ecx, 4
        jne ktcc_LBB145_25
        call vswap
        mov rsi, qword[vtop]
        mov eax, dword[rsi - 80]
ktcc_LBB145_25:
        movups xmm0, dqword[rsi - 80]
        add rsi, -80
        movaps dqword[rbp - 80], xmm0
        and byte[rbp - 80], -33
        mov rdi, rsi
        bt eax, 17
        jb ktcc_LBB145_59
        call pointed_size
        test eax, eax
        js ktcc_LBB145_149
        mov edi, eax
        call vpushll
        jmp ktcc_LBB145_60
ktcc_LBB145_28:
        cmp ecx, 15
        ja ktcc_LBB145_30
        mov esi, 34560
        bt esi, ecx
        jb ktcc_LBB145_5
ktcc_LBB145_30:
        lea esi, [r14 - 1]
        cmp esi, 2
        jb ktcc_LBB145_32
        cmp r14d, 201
        jne ktcc_LBB145_140
ktcc_LBB145_32:
        xor r13d, r13d
        cmp edx, 12
        cmove r13d, edx
        and eax, 31
        lea ecx, [r13 + 16]
        cmp eax, ecx
        cmove r13d, ecx
        jmp ktcc_LBB145_8
ktcc_LBB145_33:
        mov r14d, 146
        jmp ktcc_LBB145_39
ktcc_LBB145_34:
        mov r14d, 150
        jmp ktcc_LBB145_39
ktcc_LBB145_35:
        mov r14d, 147
        jmp ktcc_LBB145_39
ktcc_LBB145_36:
        mov r14d, 201
        jmp ktcc_LBB145_39
ktcc_LBB145_37:
        mov r14d, 151
        jmp ktcc_LBB145_39
ktcc_LBB145_38:
        mov r14d, 177
ktcc_LBB145_39:
        call vswap
        lea rdi, [rbp - 80]
        mov dword[rdi], r13d
        call gen_cast
        call vswap
        lea eax, [r14 - 1]
        cmp eax, 2
        jb ktcc_LBB145_41
        cmp r14d, 201
        jne ktcc_LBB145_42
ktcc_LBB145_41:
        and dword[rbp - 80], 0
ktcc_LBB145_42:
        lea rdi, [rbp - 80]
        call gen_cast
        mov eax, r13d
        and eax, 15
        cmp eax, 15
        ja ktcc_LBB145_49
        mov ecx, 34560
        bt ecx, eax
        jae ktcc_LBB145_49
        mov r15, qword[vtop]
        movzx ecx, word[r15 - 64]
        mov eax, 831
        and ecx, eax
        cmp cx, 48
        jne ktcc_LBB145_65
        movzx ecx, word[r15 + 16]
        and ecx, eax
        cmp cx, 48
        jne ktcc_LBB145_65
        mov eax, dword[r15 - 80]
        cmp eax, 9
        je ktcc_LBB145_50
        cmp eax, 8
        jne ktcc_LBB145_51
        fld dword[r15 - 48]
        fld dword[r15 + 32]
        jmp ktcc_LBB145_52
ktcc_LBB145_49:
        mov edi, r14d
        call gen_opic
        mov rsi, qword[vtop]
        jmp ktcc_LBB145_67
ktcc_LBB145_50:
        fld qword[r15 - 48]
        fld qword[r15 + 32]
        jmp ktcc_LBB145_52
ktcc_LBB145_51:
        fld tbyte[r15 - 48]
        fld tbyte[r15 + 32]
ktcc_LBB145_52:
        fstp tbyte[rbp - 52]
        fld st0
        fstp tbyte[rbp - 64]
        fstp qword[rbp - 96]
        movsd xmm0, qword[rbp - 96]
        call ieee_finite
        test eax, eax
        je ktcc_LBB145_65
        fld tbyte[rbp - 52]
        fstp qword[rbp - 88]
        movsd xmm0, qword[rbp - 88]
        call ieee_finite
        test eax, eax
        je ktcc_LBB145_65
        cmp r14d, 42
        je ktcc_LBB145_105
        cmp r14d, 47
        fld tbyte[rbp - 64]
        je ktcc_LBB145_63
        cmp r14d, 45
        je ktcc_LBB145_104
        fstp st0
        cmp r14d, 43
        jne ktcc_LBB145_65
        fld tbyte[rbp - 64]
        fld tbyte[rbp - 52]
        faddp st1, st0
        jmp ktcc_LBB145_129
ktcc_LBB145_59:
        call vla_runtime_pointed_size
ktcc_LBB145_60:
        push 42
        pop rdi
        call gen_op
        mov edi, r14d
        call gen_opic
        mov rsi, qword[vtop]
        movaps xmm0, dqword[rbp - 80]
        movups dqword[rsi], xmm0
        jmp ktcc_LBB145_136
ktcc_LBB145_61:
        call vla_runtime_pointed_size
ktcc_LBB145_62:
        push 3
        pop rdi
        call vrott
        push 45
        pop rdi
        call gen_opic
        mov rax, qword[vtop]
        mov dword[rax], 12
        call vswap
        mov edi, 178
        call gen_op
        mov rsi, qword[vtop]
        jmp ktcc_LBB145_136
ktcc_LBB145_63:
        fldz
        fld tbyte[rbp - 52]
        fucomi st1
        fstp st1
        jne ktcc_LBB145_128
        jp ktcc_LBB145_128
        fstp st0
        fstp st0
        cmp byte[const_wanted], 1
        je ktcc_LBB145_152
ktcc_LBB145_65:
        mov rsi, qword[vtop]
        cmp byte[nocode_wanted], 0
        je ktcc_LBB145_68
        add rsi, -80
        mov qword[vtop], rsi
ktcc_LBB145_67:
        add r14d, -146
        cmp r14d, 14
        jb ktcc_LBB145_110
        jmp ktcc_LBB145_135
ktcc_LBB145_68:
        mov eax, dword[rsi]
        and eax, 15
        cmp eax, 10
        mov r15d, 128
        cmovne r15d, ebx
        movzx eax, word[rsi - 64]
        and eax, 319
        cmp ax, 48
        jne ktcc_LBB145_70
        call vswap
        mov edi, r15d
        call gv
        call vswap
        mov rsi, qword[vtop]
ktcc_LBB145_70:
        movzx eax, word[rsi + 16]
        and eax, 319
        cmp ax, 48
        jne ktcc_LBB145_72
        mov edi, r15d
        call gv
        mov rsi, qword[vtop]
ktcc_LBB145_72:
        xor ecx, ecx
        mov r12b, 1
        test byte[rsi - 63], 1
        je ktcc_LBB145_76
        test byte[rsi + 17], 1
        je ktcc_LBB145_75
        call vswap
        mov edi, r15d
        call gv
        call vswap
        xor ecx, ecx
        mov rsi, qword[vtop]
        test byte[rsi - 63], 1
        je ktcc_LBB145_76
ktcc_LBB145_75:
        call vswap
        push 1
        pop rcx
        xor r12d, r12d
        mov rsi, qword[vtop]
ktcc_LBB145_76:
        mov r15d, dword[rsi]
        and r15d, 15
        lea ebx, [r14 - 146]
        cmp r15d, 10
        jne ktcc_LBB145_83
        mov dword[rbp - 52], ecx
        push 24
        pop rdi
        call kt_load
        cmp ebx, 13
        ja ktcc_LBB145_94
        xor ebx, ebx
        xor edi, edi
        call save_reg
        mov eax, r14d
        not eax
        mov r15d, r14d
        and r15d, 158
        cmp r15d, 148
        mov ecx, dword[rbp - 52]
        cmove ecx, ebx
        test al, -99
        movzx eax, r12b
        cmovne eax, ecx
        test eax, eax
        je ktcc_LBB145_80
        mov edi, 51673
        call o
ktcc_LBB145_80:
        cmp r15d, 148
        mov eax, 59866
        mov edi, 55774
        cmove edi, eax
        call o
        mov edi, 57567
        call o
        cmp r14b, -107
        push 2
        pop rbx
        je ktcc_LBB145_106
        cmp r14d, 148
        jne ktcc_LBB145_107
        mov edi, 4580480
        call o
        mov r14d, 148
        mov edi, 4258944
        jmp ktcc_LBB145_108
ktcc_LBB145_83:
        cmp ebx, 13
        ja ktcc_LBB145_98
        movzx r13d, word[rsi + 16]
        mov r15, qword[rsi + 32]
        mov eax, r13d
        and eax, 63
        cmp eax, 49
        jne ktcc_LBB145_86
        push 1
        pop rdi
        mov ebx, ecx
        call get_reg
        mov r13d, eax
        lea rsi, [rbp - 176]
        mov dword[rsi], 4
        mov word[rsi + 16], 306
        movsxd rax, r15d
        mov qword[rsi + 32], rax
        mov edi, r13d
        call kt_load
        mov ecx, ebx
        xor r15d, r15d
ktcc_LBB145_86:
        mov eax, r14d
        and eax, 158
        cmp eax, 148
        je ktcc_LBB145_89
        mov eax, r14d
        and eax, 157
        cmp eax, 156
        movzx eax, r12b
        cmove ecx, eax
        add r14d, -157
        xor eax, eax
        cmp r14d, 2
        setae al
        lea r14d, [4*rax + 147]
        test ecx, ecx
        je ktcc_LBB145_89
        push 2
        pop rdi
        call gv
        call vswap
ktcc_LBB145_89:
        push 2
        pop rbx
        mov rax, qword[vtop]
        test byte[rax - 63], 1
        jne ktcc_LBB145_148
        mov eax, dword[rax]
        and eax, 15
        cmp eax, 9
        jne ktcc_LBB145_92
        push 102
        pop rdi
        call o
ktcc_LBB145_92:
        mov eax, r14d
        and eax, 150
        xor edi, edi
        cmp eax, 148
        setne dil
        shl edi, 8
        or edi, 11791
        call o
        mov rcx, qword[vtop]
        movzx eax, word[rcx + 16]
        bt eax, 8
        jb ktcc_LBB145_102
        and eax, 7
        mov ecx, dword[rcx - 64]
        and ecx, 31
        lea edi, [rax + 8*rcx]
        or edi, 192
        call o
        jmp ktcc_LBB145_103
ktcc_LBB145_94:
        cmp r14d, 42
        je ktcc_LBB145_113
        cmp r14d, 47
        push 2
        pop rbx
        je ktcc_LBB145_111
        mov r15d, 193
        cmp r14d, 45
        jne ktcc_LBB145_114
        movzx eax, r12b
        lea r15d, [8*rax + 225]
        jmp ktcc_LBB145_114
ktcc_LBB145_98:
        cmp r14d, 42
        mov ebx, r12d
        je ktcc_LBB145_115
        cmp r14d, 47
        je ktcc_LBB145_112
        cmp r14d, 45
        jne ktcc_LBB145_116
        push 92
        jmp ktcc_LBB145_117
ktcc_LBB145_102:
        movzx edi, word[rcx - 64]
        mov rdx, qword[rcx + 64]
        mov esi, r13d
        mov ecx, r15d
        call gen_modrm
ktcc_LBB145_103:
        mov rax, qword[vtop]
        lea rsi, [rax - 80]
        mov qword[vtop], rsi
        mov word[rax - 64], 51
        or r14d, 256
        jmp ktcc_LBB145_109
ktcc_LBB145_104:
        fld tbyte[rbp - 52]
        fsubp st1, st0
        jmp ktcc_LBB145_129
ktcc_LBB145_105:
        fld tbyte[rbp - 64]
        fld tbyte[rbp - 52]
        fmulp st1, st0
        jmp ktcc_LBB145_129
ktcc_LBB145_106:
        mov edi, 4580480
        call o
        mov r14d, 149
        mov edi, 4256896
        jmp ktcc_LBB145_108
ktcc_LBB145_107:
        add r14d, -157
        xor edi, edi
        cmp r14d, 2
        setae dil
        shl edi, 22
        or edi, 378102
        mov r14d, 148
ktcc_LBB145_108:
        call o
        mov rax, qword[vtop]
        lea rsi, [rax - 80]
        mov qword[vtop], rsi
        mov word[rax - 64], 51
ktcc_LBB145_109:
        mov qword[rax - 48], r14
ktcc_LBB145_110:
        and dword[rsi], 0
        jmp ktcc_LBB145_136
ktcc_LBB145_111:
        movzx eax, r12b
        lea r15d, [8*rax + 241]
        jmp ktcc_LBB145_114
ktcc_LBB145_112:
        push 94
        jmp ktcc_LBB145_117
ktcc_LBB145_113:
        mov r15d, 201
        push 2
        pop rbx
ktcc_LBB145_114:
        mov edi, 222
        call o
        mov edi, r15d
        call o
        jmp ktcc_LBB145_134
ktcc_LBB145_115:
        push 89
        jmp ktcc_LBB145_117
ktcc_LBB145_116:
        push 88
ktcc_LBB145_117:
        pop rax
        mov dword[rbp - 52], eax
        mov r12, qword[rsi + 32]
        movzx r14d, word[rsi + 16]
        mov eax, r14d
        and eax, 63
        cmp eax, 49
        jne ktcc_LBB145_120
        push 1
        pop rdi
        call get_reg
        mov r14d, eax
        lea rsi, [rbp - 176]
        mov dword[rsi], 4
        mov word[rsi + 16], 306
        movsxd rax, r12d
        mov qword[rsi + 32], rax
        mov edi, r14d
        call kt_load
        xor r12d, r12d
        mov rsi, qword[vtop]
ktcc_LBB145_120:
        test byte[rsi - 63], 1
        jne ktcc_LBB145_148
        test bl, bl
        jne ktcc_LBB145_124
        test byte[rsi + 17], 1
        je ktcc_LBB145_148
        push 2
        pop rdi
        call gv
        call vswap
ktcc_LBB145_124:
        xor edi, edi
        cmp r15d, 9
        sete dil
        xor edi, 243
        call o
        push 15
        pop rdi
        call o
        mov edi, dword[rbp - 52]
        call o
        mov rcx, qword[vtop]
        movzx eax, word[rcx + 16]
        bt eax, 8
        jb ktcc_LBB145_126
        and eax, 7
        mov ecx, dword[rcx - 64]
        and ecx, 31
        lea edi, [rax + 8*rcx]
        or edi, 192
        call o
        jmp ktcc_LBB145_127
ktcc_LBB145_126:
        movzx edi, word[rcx - 64]
        mov rdx, qword[rcx + 64]
        mov esi, r14d
        mov ecx, r12d
        call gen_modrm
ktcc_LBB145_127:
        push 2
        pop rbx
        jmp ktcc_LBB145_134
ktcc_LBB145_128:
        fdivp st1, st0
ktcc_LBB145_129:
        mov eax, dword[r15 - 80]
        cmp eax, 9
        je ktcc_LBB145_132
        cmp eax, 8
        jne ktcc_LBB145_133
        fstp dword[r15 - 48]
        jmp ktcc_LBB145_134
ktcc_LBB145_132:
        fstp qword[r15 - 48]
        jmp ktcc_LBB145_134
ktcc_LBB145_133:
        fstp tbyte[r15 - 48]
ktcc_LBB145_134:
        mov rsi, qword[vtop]
        add rsi, -80
        mov qword[vtop], rsi
ktcc_LBB145_135:
        mov dword[rsi], r13d
ktcc_LBB145_136:
        test byte[rsi + 17], 1
        je ktcc_LBB145_139
        test byte[nocode_wanted], 1
        jne ktcc_LBB145_139
        mov eax, dword[rsi]
        and eax, 15
        lea ecx, [rax - 11]
        cmp ecx, -3
        setb cl
        cmp eax, 15
        setne al
        and al, cl
        movzx eax, al
        sub ebx, eax
        mov edi, ebx
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gv
ktcc_LBB145_139:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB145_140:
        cmp edx, 12
        sete sil
        cmp ecx, 12
        sete r8b
        or r8b, sil
        cmp r8b, 1
        jne ktcc_LBB145_143
        and eax, 31
        cmp eax, 28
        sete al
        and edi, 31
        cmp edi, 28
        sete cl
        or cl, al
        jne ktcc_LBB145_9
        push 12
        pop r13
        jmp ktcc_LBB145_39
ktcc_LBB145_143:
        cmp edx, 7
        je ktcc_LBB145_153
        cmp ecx, 7
        je ktcc_LBB145_153
        and eax, 31
        cmp eax, 16
        sete al
        and edi, 31
        cmp edi, 16
        sete cl
        xor r13d, r13d
        or cl, al
        je ktcc_LBB145_39
        push 16
        pop r13
        jmp ktcc_LBB145_9
ktcc_LBB145_147:
        lea rdi, [ktcc_L_str_278]
        jmp ktcc_LBB145_151
ktcc_LBB145_148:
        call abort
ktcc_LBB145_149:
        lea rdi, [ktcc_L_str_279]
        jmp ktcc_LBB145_151
ktcc_LBB145_150:
        lea rdi, [ktcc_L_str_280]
ktcc_LBB145_151:
        xor eax, eax
        call tcc_error
ktcc_LBB145_152:
        lea rdi, [ktcc_L_str_285]
        jmp ktcc_LBB145_151
ktcc_LBB145_153:
        lea rdi, [ktcc_L_str_281]
        jmp ktcc_LBB145_151
expr_and:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call expr_cmpeq
        push 38
        pop rbx
ktcc_LBB146_1:
        cmp dword[tok], 38
        jne ktcc_LBB146_3
        call next
        call expr_cmpeq
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB146_1
ktcc_LBB146_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
expr_cmpeq:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call expr_cmp
ktcc_LBB147_1:
        mov ebx, dword[tok]
        mov eax, ebx
        and eax, -2
        cmp eax, 148
        jne ktcc_LBB147_3
        call next
        call expr_cmp
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB147_1
ktcc_LBB147_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
expr_cmp:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call expr_shift
ktcc_LBB148_1:
        mov ebx, dword[tok]
        lea eax, [rbx - 150]
        cmp eax, 10
        setae al
        mov ecx, ebx
        and ecx, -2
        cmp ecx, 146
        setne cl
        test al, cl
        jne ktcc_LBB148_3
        call next
        call expr_shift
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB148_1
ktcc_LBB148_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
expr_shift:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call expr_sum
ktcc_LBB149_1:
        mov ebx, dword[tok]
        lea eax, [rbx - 1]
        cmp eax, 1
        ja ktcc_LBB149_3
        call next
        call expr_sum
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB149_1
ktcc_LBB149_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
expr_sum:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call expr_prod
ktcc_LBB150_1:
        mov ebx, dword[tok]
        cmp ebx, 45
        je ktcc_LBB150_3
        cmp ebx, 43
        jne ktcc_LBB150_4
ktcc_LBB150_3:
        call next
        call expr_prod
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB150_1
ktcc_LBB150_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
expr_prod:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call unary
        mov r14, 145272973819904
ktcc_LBB151_1:
        mov ebx, dword[tok]
        cmp rbx, 47
        ja ktcc_LBB151_4
        bt r14, rbx
        jae ktcc_LBB151_4
        call next
        call unary
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB151_1
ktcc_LBB151_4:
        pop rbx
        pop r14
        pop rbp
        ret
unary:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov r14d, dword[unary.in_sizeof]
        and dword[unary.in_sizeof], 0
ktcc_LBB152_1:
        mov ebx, dword[tok]
        cmp ebx, 291
        jne ktcc_LBB152_3
        call next
        jmp ktcc_LBB152_1
ktcc_LBB152_3:
        lea eax, [rbx - 179]
        cmp eax, 3
        jb ktcc_LBB152_36
        lea eax, [rbx - 304]
        cmp eax, 2
        jb ktcc_LBB152_37
        lea eax, [rbx - 369]
        cmp eax, 2
        jb ktcc_LBB152_43
        cmp ebx, 33
        je ktcc_LBB152_70
        cmp ebx, 38
        je ktcc_LBB152_98
        cmp ebx, 40
        je ktcc_LBB152_83
        cmp ebx, 42
        je ktcc_LBB152_52
        cmp ebx, 43
        je ktcc_LBB152_58
        cmp ebx, 45
        je ktcc_LBB152_93
        cmp ebx, 126
        je ktcc_LBB152_92
        cmp ebx, 160
        je ktcc_LBB152_88
        cmp ebx, 162
        je ktcc_LBB152_42
        cmp ebx, 164
        je ktcc_LBB152_42
        cmp ebx, 182
        je ktcc_LBB152_55
        cmp ebx, 183
        je ktcc_LBB152_68
        cmp ebx, 184
        je ktcc_LBB152_51
        cmp ebx, 185
        je ktcc_LBB152_80
        cmp ebx, 186
        je ktcc_LBB152_75
        cmp ebx, 187
        je ktcc_LBB152_72
        cmp ebx, 188
        je ktcc_LBB152_76
        cmp ebx, 189
        je ktcc_LBB152_56
        cmp ebx, 301
        je ktcc_LBB152_37
        cmp ebx, 330
        je ktcc_LBB152_41
        cmp ebx, 332
        je ktcc_LBB152_41
        cmp ebx, 333
        je ktcc_LBB152_73
        cmp ebx, 334
        je ktcc_LBB152_54
        cmp ebx, 335
        je ktcc_LBB152_69
        cmp ebx, 367
        je ktcc_LBB152_57
        cmp ebx, 368
        je ktcc_LBB152_62
        cmp ebx, 371
        je ktcc_LBB152_63
        cmp ebx, 372
        jne ktcc_LBB152_101
        call next
        push 40
        pop rdi
        call skip
        lea rbx, [rbp - 192]
        mov rdi, rbx
        call parse_type
        push 41
        pop rdi
        call skip
        xor r14d, r14d
        lea rdx, [rbp - 216]
        lea rcx, [rbp - 96]
        lea r8, [rbp - 64]
        mov rdi, rbx
        xor esi, esi
        call classify_x86_64_arg
        xor edi, edi
        cmp eax, 3
        setne dil
        inc edi
        cmp eax, 2
        cmove edi, r14d
        jmp ktcc_LBB152_35
ktcc_LBB152_36:
        mov edi, dword[tokc]
        call vpushi
        jmp ktcc_LBB152_79
ktcc_LBB152_37:
        call next
        inc dword[unary.in_sizeof]
        mov r15b, byte[nocode_wanted]
        mov byte[nocode_wanted], 1
        call unary
        mov rax, qword[vtop]
        movups xmm0, dqword[rax]
        lea r14, [rbp - 64]
        movaps dqword[r14], xmm0
        call vpop
        mov byte[nocode_wanted], r15b
        lea rsi, [rbp - 44]
        mov rdi, r14
        call type_size
        cmp ebx, 301
        jne ktcc_LBB152_49
        test byte[rbp - 62], 2
        jne ktcc_LBB152_110
        test eax, eax
        js ktcc_LBB152_210
        mov edi, eax
        jmp ktcc_LBB152_50
ktcc_LBB152_41:
        mov rdi, qword[funcname]
        call strlen
        mov rbx, rax
        lea r14, [rbp - 64]
        mov dword[r14], 1
        mov rdi, r14
        call mk_pointer
        or byte[r14], 32
        inc ebx
        movsxd rbx, ebx
        mov rax, qword[r14 + 8]
        mov qword[rax + 16], rbx
        mov rsi, qword[data_section]
        mov rdx, qword[rsi]
        mov rdi, r14
        mov rcx, rbx
        call get_sym_ref
        mov rdi, r14
        mov rsi, rax
        call vpushsym
        mov rdi, qword[data_section]
        mov rsi, rbx
        call section_ptr_add
        mov rsi, qword[funcname]
        mov rdi, rax
        mov rdx, rbx
        call memcpy
        jmp ktcc_LBB152_79
ktcc_LBB152_42:
        call next
        call unary
        xor edi, edi
        mov esi, ebx
        call kt_inc
        jmp ktcc_LBB152_135
ktcc_LBB152_43:
        call next
        push 40
        pop rdi
        call skip
        cmp dword[tok], 181
        jne ktcc_LBB152_207
        mov r15d, dword[tokc]
        call next
        push 41
        pop rdi
        call skip
        lea r14, [rbp - 192]
        mov dword[r14], 3
        mov rdi, r14
        call mk_pointer
        push 50
        pop rsi
        mov rdi, r14
        xor edx, edx
        call vset
ktcc_LBB152_45:
        sub r15d, 1
        jb ktcc_LBB152_47
        mov rdi, qword[vtop]
        call mk_pointer
        call indir
        jmp ktcc_LBB152_45
ktcc_LBB152_47:
        cmp ebx, 370
        jne ktcc_LBB152_135
        push 8
        pop rdi
        call vpushi
        push 43
        pop rdi
        call gen_op
        mov rdi, qword[vtop]
        call mk_pointer
        jmp ktcc_LBB152_53
ktcc_LBB152_49:
        movsxd rdi, dword[rbp - 44]
ktcc_LBB152_50:
        call vpushs
        jmp ktcc_LBB152_111
ktcc_LBB152_51:
        push 28
        jmp ktcc_LBB152_77
ktcc_LBB152_52:
        call next
        call unary
ktcc_LBB152_53:
        call indir
        jmp ktcc_LBB152_135
ktcc_LBB152_54:
        mov rsi, 9218868437227405312
        inc rsi
        push 9
        pop rdi
        jmp ktcc_LBB152_74
ktcc_LBB152_55:
        push 16
        jmp ktcc_LBB152_77
ktcc_LBB152_56:
        push 10
        jmp ktcc_LBB152_77
ktcc_LBB152_57:
        call next
        push 40
        pop rdi
        call skip
        lea rbx, [rbp - 192]
        mov rdi, rbx
        call parse_type
        push 44
        pop rdi
        call skip
        lea r14, [rbp - 216]
        mov rdi, r14
        call parse_type
        push 41
        pop rdi
        call skip
        and byte[rbx + 1], -25
        and byte[r14 + 1], -25
        mov rdi, rbx
        mov rsi, r14
        call is_compatible_types
        mov edi, eax
        jmp ktcc_LBB152_35
ktcc_LBB152_58:
        call next
        call unary
        mov rax, qword[vtop]
        mov eax, dword[rax]
        and eax, 15
        lea ecx, [rax - 8]
        cmp ecx, 3
        jb ktcc_LBB152_135
        cmp eax, 15
        je ktcc_LBB152_135
        cmp eax, 4
        je ktcc_LBB152_212
        xor edi, edi
        call vpushi
        push 43
        jmp ktcc_LBB152_134
ktcc_LBB152_62:
        call next
        push 40
        pop rdi
        call skip
        mov r14b, byte[nocode_wanted]
        mov byte[nocode_wanted], 1
        call gexpr
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        and eax, 831
        xor ebx, ebx
        cmp ax, 48
        sete bl
        call vpop
        mov byte[nocode_wanted], r14b
        push 41
        pop rdi
        call skip
        mov edi, ebx
ktcc_LBB152_35:
        call vpushi
        jmp ktcc_LBB152_135
ktcc_LBB152_63:
        call next
        push 40
        pop rdi
        call skip
        call expr_eq
        push 44
        pop rdi
        call skip
        mov bl, byte[nocode_wanted]
        mov byte[nocode_wanted], 1
        call expr_land_const
ktcc_LBB152_64:
        cmp dword[tok], 161
        jne ktcc_LBB152_66
        call next
        call expr_land_const
        mov edi, 161
        call gen_op
        jmp ktcc_LBB152_64
ktcc_LBB152_66:
        call vpop
        and bl, 1
        mov byte[nocode_wanted], bl
ktcc_LBB152_67:
        push 41
        pop rdi
        call skip
        jmp ktcc_LBB152_135
ktcc_LBB152_68:
        push 12
        jmp ktcc_LBB152_77
ktcc_LBB152_69:
        push 9
        pop rdi
        mov rsi, 9218868437227405312
        jmp ktcc_LBB152_74
ktcc_LBB152_70:
        call next
        call unary
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
        mov edx, ecx
        and edx, 831
        cmp edx, 48
        jne ktcc_LBB152_112
        lea rdi, [rbp - 192]
        mov dword[rdi], 11
        call gen_cast
        mov rax, qword[vtop]
        xor ecx, ecx
        cmp qword[rax + 32], 0
        sete cl
        mov qword[rax + 32], rcx
        jmp ktcc_LBB152_135
ktcc_LBB152_72:
        push 8
        jmp ktcc_LBB152_77
ktcc_LBB152_73:
        push 9
        pop rdi
        mov rsi, 9221120237041090560
ktcc_LBB152_74:
        call vpush64
        jmp ktcc_LBB152_79
ktcc_LBB152_75:
        xor eax, eax
        jmp ktcc_LBB152_81
ktcc_LBB152_76:
        push 9
ktcc_LBB152_77:
        pop rdi
        call vpush_tokc
ktcc_LBB152_79:
        call next
ktcc_LBB152_135:
        lea r14, [rbp - 192]
ktcc_LBB152_136:
        push 1
        pop r12
        mov r13d, 6144
ktcc_LBB152_137:
        mov esi, dword[tok]
        cmp esi, 40
        je ktcc_LBB152_156
        cmp esi, 46
        je ktcc_LBB152_147
        cmp esi, 91
        je ktcc_LBB152_145
        cmp esi, 162
        je ktcc_LBB152_144
        cmp esi, 199
        je ktcc_LBB152_146
        cmp esi, 188
        je ktcc_LBB152_147
        cmp esi, 164
        jne ktcc_LBB152_128
ktcc_LBB152_144:
        mov edi, r12d
        call kt_inc
        call next
        jmp ktcc_LBB152_137
ktcc_LBB152_145:
        call next
        call gexpr
        push 43
        pop rdi
        call gen_op
        call indir
        push 93
        pop rdi
        call skip
        jmp ktcc_LBB152_137
ktcc_LBB152_146:
        call indir
ktcc_LBB152_147:
        mov rax, qword[vtop]
        mov r15d, dword[rax]
        and r15d, r13d
        call test_lvalue
        call gaddrof
        mov rax, qword[vtop]
        mov eax, dword[rax]
        and eax, 15
        cmp eax, 7
        jne ktcc_LBB152_204
        cmp dword[tok], 188
        je ktcc_LBB152_202
        call next
        mov edi, dword[tok]
        lea eax, [rdi - 181]
        cmp eax, 1
        jbe ktcc_LBB152_202
        mov rax, qword[vtop]
        mov rbx, qword[rax + 8]
        mov ecx, edi
        or ecx, 536870912
        mov dword[tok], ecx
ktcc_LBB152_151:
        mov rbx, qword[rbx + 40]
        test rbx, rbx
        je ktcc_LBB152_199
        cmp dword[rbx], ecx
        jne ktcc_LBB152_151
        movups xmm0, dqword[char_pointer_type]
        movups dqword[rax], xmm0
        mov edi, dword[rbx + 16]
        call vpushi
        push 43
        pop rdi
        call gen_op
        mov r14, qword[vtop]
        movups xmm0, dqword[rbx + 24]
        movups dqword[r14], xmm0
        mov eax, dword[r14]
        or r15d, eax
        mov dword[r14], r15d
        test al, 32
        jne ktcc_LBB152_155
        mov edi, r15d
        call lvalue_type
        or word[r14 + 16], ax
ktcc_LBB152_155:
        call next
        lea r14, [rbp - 192]
        jmp ktcc_LBB152_137
ktcc_LBB152_156:
        mov rax, qword[vtop]
        mov ecx, dword[rax]
        mov edx, ecx
        and edx, 15
        cmp edx, 6
        jne ktcc_LBB152_158
        and byte[rax + 17], -2
        jmp ktcc_LBB152_160
ktcc_LBB152_158:
        and ecx, 47
        cmp ecx, 4
        jne ktcc_LBB152_205
        mov rcx, qword[rax + 8]
        movups xmm0, dqword[rcx + 24]
        movups dqword[rax], xmm0
        mov ecx, dword[rax]
        and ecx, 15
        cmp ecx, 6
        jne ktcc_LBB152_205
ktcc_LBB152_160:
        mov rbx, qword[rax + 8]
        call next
        mov r15, qword[rbx + 40]
        mov word[rbp - 174], 48
        lea r13, [rbx + 24]
        mov eax, dword[rbx + 24]
        and eax, 15
        cmp eax, 7
        mov qword[rbp - 104], r13
        jne ktcc_LBB152_163
        mov rdi, r13
        mov rsi, r14
        lea rdx, [rbp - 220]
        lea rcx, [rbp - 68]
        call gfunc_sret
        test eax, eax
        jne ktcc_LBB152_164
        mov rdi, r13
        lea rsi, [rbp - 44]
        call type_size
        mov ecx, dword[loc]
        sub ecx, eax
        mov dword[rbp - 48], 0
        xor esi, esi
        sub esi, dword[rbp - 44]
        and esi, ecx
        mov dword[loc], esi
        movups xmm0, dqword[r13]
        movaps dqword[rbp - 192], xmm0
        mov word[rbp - 176], 306
        push 50
        pop rdi
        call vseti
        mov rax, qword[vtop]
        movaps xmm0, dqword[rax + 32]
        movaps xmm1, dqword[rax + 48]
        lea rax, [rbp - 160]
        movaps dqword[rax + 16], xmm1
        movaps dqword[rax], xmm0
        mov r14d, 306
        mov r13d, r12d
        xor r12d, r12d
        jmp ktcc_LBB152_172
ktcc_LBB152_163:
        movups xmm0, dqword[r13]
        movaps dqword[rbp - 192], xmm0
ktcc_LBB152_164:
        mov ecx, dword[rbp - 192]
        mov eax, ecx
        and eax, 15
        lea edx, [rax - 8]
        cmp edx, 3
        jb ktcc_LBB152_167
        cmp eax, 14
        je ktcc_LBB152_169
        cmp eax, 15
        jne ktcc_LBB152_170
ktcc_LBB152_167:
        xor edx, edx
        cmp ecx, 10
        sete dl
        lea ecx, [8*rdx + 16]
        mov word[rbp - 176], cx
        cmp eax, 15
        jne ktcc_LBB152_171
        mov word[rbp - 174], 17
        jmp ktcc_LBB152_171
ktcc_LBB152_169:
        mov word[rbp - 174], 2
ktcc_LBB152_170:
        and word[rbp - 176], 0
        xor ecx, ecx
ktcc_LBB152_171:
        and qword[rbp - 160], 0
        movzx r14d, cx
        xor r13d, r13d
        mov al, 1
        mov dword[rbp - 48], eax
ktcc_LBB152_172:
        cmp dword[tok], 41
        jne ktcc_LBB152_176
ktcc_LBB152_173:
        test r15, r15
        jne ktcc_LBB152_206
        push 41
        pop rdi
        call skip
        cmp byte[nocode_wanted], 0
        lea r15, [rbp - 160]
        je ktcc_LBB152_189
        inc r13d
        movsxd rax, r13d
        neg rax
        imul rax, rax, 80
        add qword[vtop], rax
        jmp ktcc_LBB152_190
ktcc_LBB152_176:
        call expr_eq
        mov eax, dword[rbx + 16]
        cmp eax, 2
        je ktcc_LBB152_178
        cmp eax, 3
        setne al
        test r15, r15
        setne cl
        or cl, al
        jne ktcc_LBB152_184
ktcc_LBB152_178:
        mov rax, qword[vtop]
        mov eax, dword[rax]
        mov edx, eax
        and edx, 15
        push 9
        pop rcx
        cmp edx, 8
        je ktcc_LBB152_181
        test al, 64
        je ktcc_LBB152_182
        and eax, 31
        mov ecx, eax
ktcc_LBB152_181:
        mov dword[rbp - 96], ecx
        lea rdi, [rbp - 96]
        call gen_cast
ktcc_LBB152_182:
        inc r13d
        test r15, r15
        jne ktcc_LBB152_186
        xor r15d, r15d
        jmp ktcc_LBB152_187
ktcc_LBB152_184:
        test r15, r15
        je ktcc_LBB152_203
        movups xmm0, dqword[r15 + 24]
        movaps dqword[rbp - 96], xmm0
        and byte[rbp - 95], -9
        lea rdi, [rbp - 96]
        call gen_assign_cast
        inc r13d
ktcc_LBB152_186:
        mov r15, qword[r15 + 40]
ktcc_LBB152_187:
        cmp dword[tok], 41
        je ktcc_LBB152_173
        push 44
        pop rdi
        call skip
        jmp ktcc_LBB152_176
ktcc_LBB152_189:
        mov edi, r13d
        call gfunc_call
ktcc_LBB152_190:
        mov eax, dword[rbp - 48]
        xor al, 1
        mov dword[rbp - 48], eax
        movzx r13d, al
        add r13d, r14d
        add r13d, r12d
        movzx ebx, word[rbp - 174]
ktcc_LBB152_191:
        cmp r13d, r14d
        jle ktcc_LBB152_193
        dec r13d
        lea rdi, [rbp - 192]
        mov esi, r13d
        mov rdx, r15
        call vsetc
        mov rax, qword[vtop]
        mov word[rax + 18], bx
        jmp ktcc_LBB152_191
ktcc_LBB152_193:
        mov rdi, qword[rbp - 104]
        mov eax, dword[rdi]
        and eax, 15
        cmp eax, 7
        setne al
        mov ecx, dword[rbp - 48]
        or cl, al
        lea r14, [rbp - 192]
        jne ktcc_LBB152_136
        lea rsi, [rbp - 44]
        call type_size
        mov ebx, dword[rbp - 68]
        mov r15d, dword[rbp - 44]
        cmp ebx, r15d
        cmovg r15d, ebx
        mov dword[rbp - 44], r15d
        mov ecx, dword[loc]
        sub ecx, eax
        neg r15d
        and r15d, ecx
        mov dword[loc], r15d
        mov r13d, r15d
ktcc_LBB152_195:
        mov rdi, r14
        mov esi, 306
        mov edx, r13d
        call vset
        call vswap
        call vstore
        add qword[vtop], -80
        add r13d, ebx
        dec r12d
        jne ktcc_LBB152_195
        mov rdi, qword[rbp - 104]
        mov esi, 306
        mov edx, r15d
        call vset
        jmp ktcc_LBB152_136
ktcc_LBB152_80:
        push 1
        pop rax
ktcc_LBB152_81:
        mov rcx, qword[tcc_state]
        lea edx, [rax + 2048]
        cmp dword[rcx + 88], 0
        cmove edx, eax
        lea rbx, [rbp - 64]
        mov dword[rbx], edx
        mov rdi, rbx
        call mk_pointer
        or byte[rbx], 32
        lea r14, [rbp - 216]
        push 24
        pop rdx
        mov rdi, r14
        xor esi, esi
        call memset
        push 48
        pop rdx
        push 2
        pop rcx
        mov rdi, rbx
        mov rsi, r14
ktcc_LBB152_82:
        xor r8d, r8d
        xor r9d, r9d
        call decl_initializer_alloc
        jmp ktcc_LBB152_135
ktcc_LBB152_83:
        call next
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 216]
        call parse_btype
        test eax, eax
        je ktcc_LBB152_117
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 216]
        lea rdx, [rbp - 224]
        push 1
        pop rcx
        call type_decl
        push 41
        pop rdi
        call skip
        cmp dword[tok], 123
        jne ktcc_LBB152_126
        movzx eax, byte[global_expr]
        xor eax, 1
        lea ebx, [2*rax + 48]
        mov edi, dword[rbp - 64]
        test dil, 32
        jne ktcc_LBB152_87
        call lvalue_type
        or ebx, eax
ktcc_LBB152_87:
        lea r14, [rbp - 216]
        push 24
        pop rdx
        mov rdi, r14
        xor esi, esi
        call memset
        lea rdi, [rbp - 64]
        push 1
        pop rcx
        mov rsi, r14
        mov edx, ebx
        jmp ktcc_LBB152_82
ktcc_LBB152_88:
        call next
        mov r14d, dword[tok]
        cmp r14d, 312
        jle ktcc_LBB152_208
        mov edi, r14d
        call label_find
        test rax, rax
        je ktcc_LBB152_122
        mov rbx, rax
        cmp qword[rax + 8], 2
        jne ktcc_LBB152_123
        mov qword[rbx + 8], 1
        jmp ktcc_LBB152_123
ktcc_LBB152_92:
        call next
        call unary
        push -1
        pop rdi
        call vpushi
        push 94
        jmp ktcc_LBB152_134
ktcc_LBB152_93:
        call next
        call unary
        mov rdi, qword[vtop]
        mov ebx, dword[rdi]
        and ebx, 15
        cmp ebx, 15
        ja ktcc_LBB152_132
        mov eax, 34560
        bt eax, ebx
        jae ktcc_LBB152_132
        call vpush
        mov rax, qword[vtop]
        cmp ebx, 9
        je ktcc_LBB152_129
        cmp ebx, 8
        jne ktcc_LBB152_130
        mov dword[rax + 32], -2147483648
        jmp ktcc_LBB152_133
ktcc_LBB152_98:
        call next
        call unary
        mov rdi, qword[vtop]
        mov eax, dword[rdi]
        mov ecx, eax
        and ecx, 15
        cmp ecx, 6
        sete cl
        test al, 49
        setne al
        or al, cl
        jne ktcc_LBB152_100
        call test_lvalue
        mov rdi, qword[vtop]
ktcc_LBB152_100:
        call mk_pointer
        call gaddrof
        jmp ktcc_LBB152_135
ktcc_LBB152_101:
        call next
        cmp ebx, 312
        jle ktcc_LBB152_209
        mov edi, ebx
        call sym_find
        mov r14, rax
        test rax, rax
        jne ktcc_LBB152_107
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        cmp dword[tok], 40
        jne ktcc_LBB152_211
        mov rcx, qword[tcc_state]
        cmp dword[rcx + 104], 0
        je ktcc_LBB152_106
        lea rdi, [ktcc_L_str_107]
        mov rsi, rax
        xor eax, eax
        call tcc_warning
ktcc_LBB152_106:
        mov edi, ebx
        call external_global_sym
        mov r14, rax
ktcc_LBB152_107:
        lea rbx, [r14 + 24]
        mov eax, 1295
        and eax, dword[r14 + 24]
        cmp eax, 1286
        jne ktcc_LBB152_114
        mov r15d, 560
        cmp qword[r14 + 16], 0
        jne ktcc_LBB152_115
        mov rsi, qword[text_section]
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        call put_extern_sym
        jmp ktcc_LBB152_115
ktcc_LBB152_110:
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 44]
        call vla_runtime_type_size
ktcc_LBB152_111:
        mov rax, qword[vtop]
        or dword[rax], 16
        jmp ktcc_LBB152_135
ktcc_LBB152_112:
        and ecx, 63
        cmp ecx, 51
        jne ktcc_LBB152_131
        xor byte[rax + 32], 1
        jmp ktcc_LBB152_135
ktcc_LBB152_114:
        mov r15d, dword[r14 + 8]
ktcc_LBB152_115:
        mov edx, dword[r14 + 16]
        mov rdi, rbx
        mov esi, r15d
        call vset
        mov rax, qword[vtop]
        test byte[rax + 17], 2
        je ktcc_LBB152_135
        mov qword[rax + 64], r14
        and qword[rax + 32], 0
        jmp ktcc_LBB152_135
ktcc_LBB152_117:
        cmp dword[tok], 123
        jne ktcc_LBB152_197
        cmp byte[const_wanted], 1
        je ktcc_LBB152_213
        cmp byte[nocode_wanted], 0
        jne ktcc_LBB152_121
        xor edi, edi
        call save_regs
ktcc_LBB152_121:
        push 1
        pop r9
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call block
        jmp ktcc_LBB152_67
ktcc_LBB152_122:
        lea rdi, [global_label_stack]
        push 1
        pop rdx
        mov esi, r14d
        call label_push
        mov rbx, rax
ktcc_LBB152_123:
        lea r14, [rbx + 24]
        cmp dword[rbx + 24], 0
        jne ktcc_LBB152_125
        mov dword[r14], 3
        mov rdi, r14
        call mk_pointer
        or byte[r14 + 1], 1
ktcc_LBB152_125:
        mov rdi, r14
        mov rsi, rbx
        call vpushsym
        jmp ktcc_LBB152_79
ktcc_LBB152_126:
        test r14d, r14d
        je ktcc_LBB152_198
        lea rdi, [rbp - 64]
        call vpush
ktcc_LBB152_128:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB152_129:
        mov rcx, -9223372036854775808
        mov qword[rax + 32], rcx
        jmp ktcc_LBB152_133
ktcc_LBB152_130:
        fldz
        fchs
        fstp tbyte[rax + 32]
        jmp ktcc_LBB152_133
ktcc_LBB152_131:
        push 1
        pop rbx
        mov edi, ebx
        call save_regs
        mov edi, ebx
        xor esi, esi
        call gvtst
        push 52
        pop rdi
        mov esi, eax
        call vseti
        jmp ktcc_LBB152_135
ktcc_LBB152_132:
        xor edi, edi
        call vpushi
ktcc_LBB152_133:
        call vswap
        push 45
ktcc_LBB152_134:
        pop rdi
        call gen_op
        jmp ktcc_LBB152_135
ktcc_LBB152_197:
        call gexpr
        jmp ktcc_LBB152_67
ktcc_LBB152_198:
        call unary
        lea rdi, [rbp - 64]
        call gen_cast
        jmp ktcc_LBB152_135
ktcc_LBB152_199:
        and edi, -536870913
        lea rsi, [tokc]
        call get_tok_str
        lea rdi, [ktcc_L_str_110]
ktcc_LBB152_200:
        mov rsi, rax
ktcc_LBB152_201:
        xor eax, eax
        call tcc_error
ktcc_LBB152_202:
        lea rdi, [ktcc_L_str_109]
        call expect
ktcc_LBB152_203:
        lea rdi, [ktcc_L_str_276]
        jmp ktcc_LBB152_214
ktcc_LBB152_204:
        lea rdi, [ktcc_L_str_108]
        call expect
ktcc_LBB152_205:
        lea rdi, [ktcc_L_str_111]
        call expect
ktcc_LBB152_206:
        lea rdi, [ktcc_L_str_112]
ktcc_LBB152_214:
        xor eax, eax
        call tcc_error
ktcc_LBB152_207:
        cmp ebx, 370
        lea rax, [ktcc_L_str_102]
        lea rsi, [ktcc_L_str_103]
        cmove rsi, rax
        lea rdi, [ktcc_L_str_101]
        jmp ktcc_LBB152_201
ktcc_LBB152_208:
        lea rdi, [ktcc_L_str_104]
        call expect
ktcc_LBB152_209:
        lea rdi, [ktcc_L_str_105]
        call expect
ktcc_LBB152_210:
        lea rdi, [ktcc_L_str_100]
        jmp ktcc_LBB152_214
ktcc_LBB152_211:
        lea rdi, [ktcc_L_str_106]
        jmp ktcc_LBB152_200
ktcc_LBB152_212:
        lea rdi, [ktcc_L_str_99]
        jmp ktcc_LBB152_214
ktcc_LBB152_213:
        lea rdi, [ktcc_L_str_98]
        jmp ktcc_LBB152_214
vpushi:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        movsxd rax, edi
        lea rdx, [rbp - 32]
        mov qword[rdx], rax
        lea rdi, [int_type]
        push 48
        pop rsi
        call vsetc
        add rsp, 32
        pop rbp
        ret
vpush_tokc:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 16]
        mov dword[rax], edi
        and qword[rax + 8], 0
        lea rdx, [tokc]
        push 48
        pop rsi
        mov rdi, rax
        call vsetc
        add rsp, 16
        pop rbp
        ret
decl_initializer_alloc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov dword[rbp - 80], r9d
        mov dword[rbp - 44], r8d
        mov r12d, ecx
        mov dword[rbp - 52], edx
        mov qword[rbp - 88], rsi
        mov rbx, rdi
        xorps xmm0, xmm0
        movaps dqword[rbp - 128], xmm0
        movaps dqword[rbp - 144], xmm0
        mov eax, dword[rdi]
        and eax, 15
        cmp eax, 7
        jne ktcc_LBB155_4
        mov rax, qword[rbx + 8]
        mov rcx, qword[rax + 40]
        test rcx, rcx
        je ktcc_LBB155_4
ktcc_LBB155_2:
        mov rax, rcx
        mov rcx, qword[rcx + 40]
        test rcx, rcx
        jne ktcc_LBB155_2
        test byte[rax + 24], 32
        jne ktcc_LBB155_23
ktcc_LBB155_4:
        xor r15d, r15d
ktcc_LBB155_5:
        lea rsi, [rbp - 48]
        mov rdi, rbx
        call type_size
        xorps xmm0, xmm0
        movups dqword[rbp - 192], xmm0
        or dword[rbp - 176], -1
        test eax, eax
        mov dword[rbp - 76], r12d
        js ktcc_LBB155_8
        mov r13d, eax
        mov qword[rbp - 104], 0
        test r12d, r12d
        je ktcc_LBB155_24
        mov dword[rbp - 72], 0
        mov dword[rbp - 68], 0
        test r15, r15
        je ktcc_LBB155_27
ktcc_LBB155_8:
        cmp r12d, 2
        je ktcc_LBB155_20
        test r12d, r12d
        je ktcc_LBB155_83
        mov r12, r15
        xor r15d, r15d
        lea r14, [rbp - 192]
ktcc_LBB155_11:
        mov eax, dword[tok]
        test r15d, r15d
        jg ktcc_LBB155_14
        cmp eax, 44
        je ktcc_LBB155_26
        cmp eax, 59
        je ktcc_LBB155_26
ktcc_LBB155_14:
        test eax, eax
        js ktcc_LBB155_81
        mov rdi, r14
        call tok_str_add_tok
        mov eax, dword[tok]
        cmp eax, 125
        je ktcc_LBB155_18
        cmp eax, 123
        jne ktcc_LBB155_19
        inc r15d
        jmp ktcc_LBB155_19
ktcc_LBB155_18:
        dec r15d
        test r15d, r15d
        jle ktcc_LBB155_25
ktcc_LBB155_19:
        call next
        jmp ktcc_LBB155_11
ktcc_LBB155_20:
        mov r12, r15
        mov r15d, -185
        lea r14, [rbp - 192]
ktcc_LBB155_21:
        mov eax, dword[tok]
        add eax, r15d
        cmp eax, 1
        ja ktcc_LBB155_26
        mov rdi, r14
        call tok_str_add_tok
        call next
        jmp ktcc_LBB155_21
ktcc_LBB155_23:
        mov rcx, qword[rax + 32]
        mov r15, qword[rcx + 16]
        sar r15, 63
        and r15, rax
        jmp ktcc_LBB155_5
ktcc_LBB155_24:
        mov dword[rbp - 72], 0
        mov dword[rbp - 68], 0
        jmp ktcc_LBB155_27
ktcc_LBB155_25:
        call next
ktcc_LBB155_26:
        lea r14, [rbp - 192]
        push -1
        pop rsi
        mov rdi, r14
        call tok_str_add
        mov rdi, r14
        xor esi, esi
        call tok_str_add
        mov rax, qword[kt_file]
        mov eax, dword[rax + 32]
        mov dword[rbp - 72], eax
        mov rcx, qword[macro_ptr]
        mov eax, dword[tok]
        mov dword[rbp - 68], eax
        movaps xmm0, dqword[tokc]
        movaps dqword[rbp - 144], xmm0
        movaps xmm0, dqword[tokc+16]
        movaps dqword[rbp - 128], xmm0
        mov byte[r14 + 40], 0
        mov rax, qword[macro_stack]
        mov qword[r14 + 24], rax
        mov qword[rbp - 104], rcx
        mov qword[r14 + 32], rcx
        mov rax, qword[r14]
        mov qword[macro_ptr], rax
        mov qword[macro_stack], r14
        call next
        push 1
        pop rcx
        mov rdi, rbx
        xor esi, esi
        xor edx, edx
        mov r8d, ecx
        call decl_initializer
        mov rax, qword[r14]
        mov qword[macro_ptr], rax
        call next
        lea rsi, [rbp - 48]
        mov rdi, rbx
        call type_size
        mov r13d, eax
        test eax, eax
        mov r15, r12
        mov r12d, dword[rbp - 76]
        js ktcc_LBB155_83
ktcc_LBB155_27:
        test r15, r15
        je ktcc_LBB155_30
        mov rax, qword[r15 + 32]
        mov r14, qword[rax + 16]
        test r14, r14
        jle ktcc_LBB155_30
        lea rdi, [r15 + 24]
        call pointed_size
        imul r14d, eax
        add r14d, r13d
        mov r13d, r14d
ktcc_LBB155_30:
        mov rax, qword[rbp - 88]
        mov ecx, dword[rax]
        mov eax, ecx
        shr eax, 3
        and eax, 31
        mov edi, dword[rbp - 44]
        je ktcc_LBB155_32
        mov ecx, dword[rbp - 48]
        cmp eax, ecx
        cmovg ecx, eax
        jmp ktcc_LBB155_34
ktcc_LBB155_32:
        bt ecx, 8
        jae ktcc_LBB155_35
        push 1
        pop rcx
ktcc_LBB155_34:
        mov dword[rbp - 48], ecx
ktcc_LBB155_35:
        mov eax, dword[rbp - 52]
        and eax, 63
        cmp eax, 50
        jne ktcc_LBB155_39
        mov eax, dword[loc]
        xor r14d, r14d
        sub r14d, dword[rbp - 48]
        sub eax, r13d
        and r14d, eax
        mov dword[loc], r14d
        test edi, edi
        je ktcc_LBB155_45
        mov rsi, rbx
        mov edx, dword[rbp - 52]
        mov ecx, r14d
        call sym_push
        jmp ktcc_LBB155_38
ktcc_LBB155_39:
        test edi, edi
        sete al
        cmp dword[rbp - 80], 48
        setne cl
        or cl, al
        jne ktcc_LBB155_44
        call sym_find
        test rax, rax
        je ktcc_LBB155_46
        mov qword[rbp - 64], rax
        lea r14, [rax + 24]
        mov rdi, r14
        mov rsi, rbx
        call is_compatible_types
        test eax, eax
        je ktcc_LBB155_84
        mov eax, dword[r14]
        test al, al
        mov edi, dword[rbp - 44]
        js ktcc_LBB155_47
        test r12d, r12d
        jne ktcc_LBB155_51
        jmp ktcc_LBB155_79
ktcc_LBB155_44:
        mov qword[rbp - 64], 0
        jmp ktcc_LBB155_51
ktcc_LBB155_45:
        mov rdi, rbx
        mov esi, dword[rbp - 52]
        mov edx, r14d
        call vset
ktcc_LBB155_38:
        xor r12d, r12d
        jmp ktcc_LBB155_73
ktcc_LBB155_46:
        mov qword[rbp - 64], 0
        mov edi, dword[rbp - 44]
        jmp ktcc_LBB155_51
ktcc_LBB155_47:
        mov ecx, eax
        and ecx, -129
        mov dword[r14], ecx
        test al, 32
        je ktcc_LBB155_51
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + 32]
        cmp qword[rax + 16], 0
        jns ktcc_LBB155_51
        mov rcx, qword[rbx + 8]
        mov rcx, qword[rcx + 16]
        test rcx, rcx
        js ktcc_LBB155_51
        mov qword[rax + 16], rcx
ktcc_LBB155_51:
        mov rax, qword[rbp - 88]
        mov r12, qword[rax + 8]
        test r12, r12
        jne ktcc_LBB155_57
        cmp dword[rbp - 76], 0
        je ktcc_LBB155_54
        lea rax, [data_section]
        jmp ktcc_LBB155_56
ktcc_LBB155_54:
        mov rax, qword[tcc_state]
        cmp dword[rax + 12], 0
        je ktcc_LBB155_80
        lea rax, [bss_section]
ktcc_LBB155_56:
        mov r12, qword[rax]
        test r12, r12
        je ktcc_LBB155_80
ktcc_LBB155_57:
        mov qword[rbp - 96], r15
        mov r15d, dword[rbp - 48]
        mov eax, dword[r12]
        mov ecx, dword[r12 + 32]
        add eax, r15d
        dec eax
        mov r14d, r15d
        neg r14d
        and r14d, eax
        lea eax, [r14 + r13]
        movsxd rsi, eax
        mov qword[r12], rsi
        cmp ecx, 8
        je ktcc_LBB155_60
        cmp qword[r12 + 16], rsi
        jae ktcc_LBB155_60
        mov rdi, r12
        call section_realloc
        mov edi, dword[rbp - 44]
ktcc_LBB155_60:
        cmp r15d, dword[r12 + 44]
        jle ktcc_LBB155_62
        mov dword[r12 + 44], r15d
ktcc_LBB155_62:
        xor edx, edx
        mov r15, qword[rbp - 96]
ktcc_LBB155_63:
        test edi, edi
        je ktcc_LBB155_68
        cmp dword[rbp - 80], 48
        sete al
        cmp qword[rbp - 64], 0
        setne cl
        test al, cl
        jne ktcc_LBB155_66
        mov dword[rbp - 44], edx
        mov edx, dword[rbp - 52]
        or edx, 512
        mov rsi, rbx
        xor ecx, ecx
        call sym_push
        mov rcx, rax
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 20]
        mov qword[rbp - 64], rcx
        mov edx, dword[rbp - 44]
        mov dword[rcx + 4], eax
ktcc_LBB155_66:
        test dl, dl
        je ktcc_LBB155_69
        movsxd rdx, dword[rbp - 48]
        movsxd rcx, r13d
        mov r13, qword[rbp - 64]
        mov rdi, r13
        xor esi, esi
        call put_extern_sym
        mov rax, qword[symtab_section]
        mov rax, qword[rax + 8]
        imul rcx, qword[r13 + 16], 24
        mov word[rax + rcx + 6], -14
        jmp ktcc_LBB155_70
ktcc_LBB155_68:
        movsxd rdx, r14d
        movsxd rcx, r13d
        mov rdi, rbx
        mov rsi, r12
        call get_sym_ref
        mov r13, rax
        mov rdi, rbx
        mov rsi, rax
        call vpushsym
        jmp ktcc_LBB155_70
ktcc_LBB155_69:
        movsxd rdx, r14d
        movsxd rcx, r13d
        mov r13, qword[rbp - 64]
        mov rdi, r13
        mov rsi, r12
        call put_extern_sym
ktcc_LBB155_70:
        test byte[rbx + 2], 1
        je ktcc_LBB155_72
        mov rdi, r13
        call weaken_symbol
ktcc_LBB155_72:
        mov rdi, r13
        mov rsi, rbx
        call apply_visibility
ktcc_LBB155_73:
        cmp dword[rbp - 76], 0
        jne ktcc_LBB155_75
        test byte[rbx + 2], 2
        je ktcc_LBB155_79
ktcc_LBB155_75:
        movsxd rdx, r14d
        push 1
        pop rcx
        mov rdi, rbx
        mov rsi, r12
        xor r8d, r8d
        call decl_initializer
        cmp qword[rbp - 192], 0
        je ktcc_LBB155_77
        call end_macro
        mov rax, qword[kt_file]
        mov ecx, dword[rbp - 72]
        mov dword[rax + 32], ecx
        mov rax, qword[rbp - 104]
        mov qword[macro_ptr], rax
        mov eax, dword[rbp - 68]
        mov dword[tok], eax
        movaps xmm0, dqword[rbp - 144]
        movaps xmm1, dqword[rbp - 128]
        movaps dqword[tokc], xmm0
        movaps dqword[tokc+16], xmm1
ktcc_LBB155_77:
        test r15, r15
        je ktcc_LBB155_79
        mov rax, qword[r15 + 32]
        or qword[rax + 16], -1
ktcc_LBB155_79:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB155_80:
        xor r12d, r12d
        mov dl, 1
        xor r14d, r14d
        jmp ktcc_LBB155_63
ktcc_LBB155_81:
        lea rdi, [ktcc_L_str_114]
ktcc_LBB155_82:
        xor eax, eax
        call tcc_error
ktcc_LBB155_83:
        lea rdi, [ktcc_L_str_113]
        jmp ktcc_LBB155_82
ktcc_LBB155_84:
        mov edi, dword[rbp - 44]
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_67]
        mov rsi, rax
        xor eax, eax
        call tcc_error
parse_btype:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov qword[rbp - 48], rdi
        mov dword[rbp - 52], 0
        push 24
        pop rdx
        mov qword[rbp - 64], rsi
        mov rdi, rsi
        xor esi, esi
        call memset
        push 1
        pop r13
        xor r15d, r15d
        xor r14d, r14d
        xor r12d, r12d
ktcc_LBB156_1:
        mov edi, dword[tok]
        cmp edi, 291
        je ktcc_LBB156_26
        lea eax, [rdi - 273]
        cmp eax, 3
        jb ktcc_LBB156_27
        lea eax, [rdi - 276]
        cmp eax, 3
        jb ktcc_LBB156_31
        lea eax, [rdi - 281]
        cmp eax, 3
        jb ktcc_LBB156_34
        lea eax, [rdi - 285]
        cmp eax, 3
        jb ktcc_LBB156_28
        lea eax, [rdi - 288]
        cmp eax, 3
        jb ktcc_LBB156_33
        lea eax, [rdi - 306]
        cmp eax, 3
        jb ktcc_LBB156_29
        lea eax, [rdi - 296]
        cmp eax, 2
        jb ktcc_LBB156_36
        lea eax, [rdi - 302]
        cmp eax, 2
        jb ktcc_LBB156_39
        cmp edi, 256
        je ktcc_LBB156_51
        cmp edi, 257
        je ktcc_LBB156_44
        cmp edi, 258
        je ktcc_LBB156_67
        cmp edi, 265
        je ktcc_LBB156_47
        cmp edi, 266
        je ktcc_LBB156_45
        cmp edi, 267
        je ktcc_LBB156_79
        cmp edi, 279
        je ktcc_LBB156_48
        cmp edi, 280
        je ktcc_LBB156_33
        cmp edi, 284
        je ktcc_LBB156_33
        cmp edi, 292
        je ktcc_LBB156_68
        cmp edi, 293
        je ktcc_LBB156_65
        cmp edi, 294
        je ktcc_LBB156_46
        cmp edi, 295
        je ktcc_LBB156_52
        cmp edi, 298
        je ktcc_LBB156_50
        cmp edi, 300
        jne ktcc_LBB156_53
        lea rdi, [rbp - 80]
        mov rsi, qword[rbp - 64]
        push 5
        jmp ktcc_LBB156_37
ktcc_LBB156_26:
        call next
        jmp ktcc_LBB156_1
ktcc_LBB156_27:
        mov rbx, qword[rbp - 48]
        mov dword[rbx], r12d
        mov rdi, rbx
        mov esi, 2048
        jmp ktcc_LBB156_32
ktcc_LBB156_28:
        or r12d, 1024
        jmp ktcc_LBB156_33
ktcc_LBB156_29:
        call next
        push 40
        pop rdi
        call skip
        lea rbx, [rbp - 80]
        mov rdi, rbx
        lea r14, [rbp - 112]
        mov rsi, r14
        call parse_btype
        test eax, eax
        je ktcc_LBB156_41
        mov rdi, rbx
        mov rsi, r14
        lea rdx, [rbp - 84]
        mov ecx, r13d
        call type_decl
        jmp ktcc_LBB156_42
ktcc_LBB156_31:
        mov rbx, qword[rbp - 48]
        mov dword[rbx], r12d
        mov rdi, rbx
        mov esi, 4096
ktcc_LBB156_32:
        call parse_btype_qualify
        mov r12d, dword[rbx]
ktcc_LBB156_33:
        call next
        mov r15d, r13d
        jmp ktcc_LBB156_1
ktcc_LBB156_34:
        mov eax, r12d
        not eax
        test ax, 8208
        je ktcc_LBB156_87
        or r12d, 8192
        jmp ktcc_LBB156_81
ktcc_LBB156_36:
        lea rdi, [rbp - 80]
        mov rsi, qword[rbp - 64]
        push 7
ktcc_LBB156_37:
        pop rdx
        call struct_decl
        mov r14, qword[rbp - 48]
        jmp ktcc_LBB156_43
ktcc_LBB156_39:
        mov rbx, qword[rbp - 64]
        mov rdi, rbx
        call parse_attribute
        mov eax, dword[rbx]
        shr eax, 17
        mov r15d, r13d
        and eax, 15
        je ktcc_LBB156_1
        dec eax
        and r12d, -16
        or r12d, eax
        mov r15d, r13d
        jmp ktcc_LBB156_1
ktcc_LBB156_41:
        mov bl, byte[nocode_wanted]
        mov byte[nocode_wanted], 1
        call gexpr
        mov rax, qword[vtop]
        movups xmm0, dqword[rax]
        movaps dqword[rbp - 80], xmm0
        call vpop
        mov byte[nocode_wanted], bl
ktcc_LBB156_42:
        mov r14, qword[rbp - 48]
        push 41
        pop rdi
        call skip
        and dword[rbp - 80], -1688961
ktcc_LBB156_43:
        mov ebx, dword[rbp - 80]
        mov rax, qword[rbp - 72]
        mov qword[r14 + 8], rax
        jmp ktcc_LBB156_71
ktcc_LBB156_44:
        push 3
        jmp ktcc_LBB156_69
ktcc_LBB156_45:
        or r12d, 256
        jmp ktcc_LBB156_33
ktcc_LBB156_46:
        push 11
        jmp ktcc_LBB156_69
ktcc_LBB156_47:
        or r12d, 128
        jmp ktcc_LBB156_33
ktcc_LBB156_48:
        call next
        mov eax, r12d
        and eax, 15
        cmp eax, 13
        je ktcc_LBB156_83
        push 13
        pop rbx
        cmp eax, 9
        je ktcc_LBB156_66
        jmp ktcc_LBB156_71
ktcc_LBB156_50:
        or r12d, 512
        jmp ktcc_LBB156_33
ktcc_LBB156_51:
        xor ebx, ebx
        jmp ktcc_LBB156_70
ktcc_LBB156_52:
        push 2
        jmp ktcc_LBB156_69
ktcc_LBB156_53:
        test r14d, r14d
        jne ktcc_LBB156_84
        call sym_find
        test rax, rax
        je ktcc_LBB156_84
        mov r14, rax
        mov eax, dword[rax + 24]
        bt eax, 9
        jae ktcc_LBB156_84
        and eax, -513
        mov ebx, r12d
        and ebx, -6145
        or ebx, eax
        mov r15, qword[rbp - 48]
        mov dword[r15], ebx
        mov rax, qword[r14 + 32]
        mov qword[r15 + 8], rax
        and r12d, 6144
        je ktcc_LBB156_58
        mov rdi, r15
        mov esi, r12d
        call parse_btype_qualify
        mov ebx, dword[r15]
ktcc_LBB156_58:
        mov rax, qword[r14 + 8]
        test rax, rax
        je ktcc_LBB156_64
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rdx]
        test cl, -8
        jne ktcc_LBB156_61
        and eax, 248
        or ecx, eax
        mov dword[rdx], ecx
        mov eax, dword[r14 + 8]
ktcc_LBB156_61:
        test cl, 7
        jne ktcc_LBB156_63
        and eax, 7
        or eax, ecx
        mov dword[rdx], eax
        mov ecx, eax
        mov eax, dword[r14 + 8]
ktcc_LBB156_63:
        and eax, 256
        or eax, ecx
        mov dword[rdx], eax
ktcc_LBB156_64:
        call next
        mov r15d, r13d
        mov r14d, r13d
        mov r12d, ebx
        jmp ktcc_LBB156_1
ktcc_LBB156_65:
        call next
        mov eax, r12d
        and eax, 15
        push 9
        pop rbx
        cmp eax, 13
        jne ktcc_LBB156_71
ktcc_LBB156_66:
        and r12d, -16
        or r12d, 10
        mov r15d, r13d
        jmp ktcc_LBB156_1
ktcc_LBB156_67:
        mov ebx, r13d
        jmp ktcc_LBB156_70
ktcc_LBB156_68:
        push 8
ktcc_LBB156_69:
        pop rbx
ktcc_LBB156_70:
        call next
ktcc_LBB156_71:
        cmp dword[rbp - 52], 0
        jne ktcc_LBB156_85
        mov eax, ebx
        and eax, 15
        cmp eax, 13
        ja ktcc_LBB156_75
        mov ecx, 12292
        bt ecx, eax
        jae ktcc_LBB156_75
        xor eax, eax
        jmp ktcc_LBB156_76
ktcc_LBB156_75:
        mov al, 1
ktcc_LBB156_76:
        or r12d, ebx
        test ebx, ebx
        je ktcc_LBB156_78
        bt r12d, 9
        setae cl
        and al, cl
        mov dword[rbp - 52], 0
        mov r15d, r13d
        mov r14d, r13d
        cmp al, 1
        jne ktcc_LBB156_1
ktcc_LBB156_78:
        mov dword[rbp - 52], r13d
        jmp ktcc_LBB156_82
ktcc_LBB156_79:
        mov eax, r12d
        and eax, 8208
        cmp eax, 8192
        je ktcc_LBB156_87
        or r12d, 8208
ktcc_LBB156_81:
        call next
ktcc_LBB156_82:
        mov r15d, r13d
        mov r14d, r13d
        jmp ktcc_LBB156_1
ktcc_LBB156_83:
        and r12d, -4
        mov r15d, r13d
        jmp ktcc_LBB156_1
ktcc_LBB156_84:
        mov rax, qword[tcc_state]
        mov ecx, r12d
        and ecx, 8207
        mov edx, r12d
        or edx, 16
        cmp ecx, 1
        cmovne edx, r12d
        cmp dword[rax + 64], 0
        cmove edx, r12d
        mov eax, edx
        and eax, 15
        mov ecx, edx
        and ecx, -4
        cmp eax, 13
        cmovne ecx, edx
        mov rax, qword[rbp - 48]
        mov dword[rax], ecx
        mov eax, r15d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB156_85:
        lea rdi, [ktcc_L_str_157]
        jmp ktcc_LBB156_86
ktcc_LBB156_87:
        lea rdi, [ktcc_L_str_158]
ktcc_LBB156_86:
        xor eax, eax
        call tcc_error
type_decl:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 44], ecx
        mov qword[rbp - 56], rdx
        mov qword[rbp - 88], rsi
        mov qword[rbp - 64], rdi
        mov r13d, -273
        mov r15d, 229376
        push 7
        pop r12
        push 56
        pop r14
ktcc_LBB157_1:
        mov eax, dword[tok]
        cmp eax, 42
        jne ktcc_LBB157_10
        xor ebx, ebx
ktcc_LBB157_3:
        call next
        mov eax, dword[tok]
        add eax, r13d
        cmp eax, 17
        ja ktcc_LBB157_9
        bt r15d, eax
        jb ktcc_LBB157_3
        bt r12d, eax
        jb ktcc_LBB157_30
        bt r14d, eax
        jae ktcc_LBB157_9
        mov eax, 4096
        jmp ktcc_LBB157_8
ktcc_LBB157_30:
        mov eax, 2048
ktcc_LBB157_8:
        or ebx, eax
        jmp ktcc_LBB157_3
ktcc_LBB157_9:
        mov r12d, r14d
        mov r14, qword[rbp - 64]
        mov rdi, r14
        call mk_pointer
        or dword[r14], ebx
        mov r14d, r12d
        push 7
        pop r12
        jmp ktcc_LBB157_1
ktcc_LBB157_10:
        mov ecx, eax
        and ecx, -2
        cmp ecx, 302
        mov r12, qword[rbp - 88]
        jne ktcc_LBB157_12
        mov rdi, r12
        call parse_attribute
        mov eax, dword[tok]
ktcc_LBB157_12:
        and dword[rbp - 80], 0
        cmp eax, 40
        mov r15, qword[rbp - 64]
        jne ktcc_LBB157_16
        call next
        mov eax, dword[tok]
        and eax, -2
        cmp eax, 302
        jne ktcc_LBB157_15
        mov rdi, r12
        call parse_attribute
ktcc_LBB157_15:
        lea rdi, [rbp - 80]
        mov rsi, r12
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rbp - 44]
        call type_decl
        push 41
        pop rdi
        call skip
        jmp ktcc_LBB157_20
ktcc_LBB157_16:
        cmp eax, 256
        setl cl
        mov esi, dword[rbp - 44]
        cmp esi, 2
        setb dl
        or dl, cl
        je ktcc_LBB157_17
        test sil, 1
        je ktcc_LBB157_31
        mov rax, qword[rbp - 56]
        and dword[rax], 0
        jmp ktcc_LBB157_20
ktcc_LBB157_17:
        mov rcx, qword[rbp - 56]
        mov dword[rcx], eax
        call next
ktcc_LBB157_20:
        mov eax, dword[r15]
        mov ebx, eax
        and ebx, 1689472
        mov ecx, eax
        and ecx, -1689473
        mov dword[r15], ecx
        bt eax, 8
        jb ktcc_LBB157_21
        mov rdi, r15
        mov rsi, r12
        call post_type
        jmp ktcc_LBB157_23
ktcc_LBB157_21:
        mov r14b, byte[nocode_wanted]
        mov byte[nocode_wanted], 1
        mov rdi, r15
        mov rsi, r12
        call post_type
        mov byte[nocode_wanted], r14b
ktcc_LBB157_23:
        or dword[r15], ebx
        mov eax, dword[tok]
        and eax, -2
        cmp eax, 302
        jne ktcc_LBB157_25
        mov rdi, r12
        call parse_attribute
ktcc_LBB157_25:
        cmp dword[rbp - 80], 0
        je ktcc_LBB157_29
        lea rax, [rbp - 80]
ktcc_LBB157_27:
        mov rcx, qword[rax + 8]
        lea rax, [rcx + 24]
        cmp dword[rcx + 24], 0
        jne ktcc_LBB157_27
        movups xmm0, dqword[r15]
        movups dqword[rax], xmm0
        movups xmm0, dqword[rbp - 80]
        movups dqword[r15], xmm0
ktcc_LBB157_29:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB157_31:
        lea rdi, [ktcc_L_str_105]
        call expect
lvalue_type:
        push rbp
        mov rbp, rsp
        mov ecx, edi
        and ecx, 15
        mov eax, 4352
        cmp ecx, 1
        je ktcc_LBB158_4
        cmp ecx, 11
        je ktcc_LBB158_4
        mov eax, 256
        cmp ecx, 2
        jne ktcc_LBB158_5
        mov eax, 8448
ktcc_LBB158_4:
        and edi, 16
        shl edi, 10
        or edi, eax
        mov eax, edi
ktcc_LBB158_5:
        pop rbp
        ret
vpush:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        push 48
        pop rsi
        lea rdx, [rbp - 32]
        call vsetc
        add rsp, 32
        pop rbp
        ret
block:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov ebx, r9d
        mov r15d, r8d
        mov r13, rcx
        mov r12, rdx
        mov r14, rsi
        mov qword[rbp - 72], rdi
        mov rax, qword[tcc_state]
        cmp dword[rax + 108], 0
        je ktcc_LBB160_4
        mov rax, qword[kt_file]
        mov esi, dword[rax + 32]
        mov edx, dword[ind]
        cmp dword[last_line_num], esi
        jne ktcc_LBB160_3
        cmp dword[last_ind], edx
        je ktcc_LBB160_4
ktcc_LBB160_3:
        sub edx, dword[func_ind]
        push 68
        pop rdi
        call put_stabn
        mov eax, dword[ind]
        mov dword[last_ind], eax
        mov rax, qword[kt_file]
        mov eax, dword[rax + 32]
        mov dword[last_line_num], eax
ktcc_LBB160_4:
        test ebx, ebx
        je ktcc_LBB160_6
        xor edi, edi
        call vpushi
        mov rax, qword[vtop]
        mov dword[rax], 3
ktcc_LBB160_6:
        mov eax, dword[tok]
        lea ecx, [rax - 310]
        cmp ecx, 3
        jb ktcc_LBB160_21
        cmp eax, 123
        je ktcc_LBB160_27
        cmp eax, 299
        je ktcc_LBB160_22
        cmp eax, 261
        je ktcc_LBB160_72
        cmp eax, 262
        je ktcc_LBB160_41
        cmp eax, 263
        je ktcc_LBB160_75
        cmp eax, 264
        je ktcc_LBB160_54
        cmp eax, 268
        je ktcc_LBB160_69
        mov dword[rbp - 44], r15d
        cmp eax, 269
        je ktcc_LBB160_68
        cmp eax, 270
        je ktcc_LBB160_25
        cmp eax, 271
        je ktcc_LBB160_51
        cmp eax, 272
        je ktcc_LBB160_45
        cmp eax, 259
        jne ktcc_LBB160_64
        call next
        push 40
        pop rdi
        call skip
        call gexpr
        push 41
        pop rdi
        call skip
        push 1
        pop rdi
        xor esi, esi
        call gvtst
        mov dword[rbp - 64], eax
        mov rbx, qword[rbp - 72]
        mov rdi, rbx
        mov rsi, r14
        mov r15, r12
        mov rdx, r12
        mov rcx, r13
        mov r12d, dword[rbp - 44]
        mov r8d, r12d
        xor r9d, r9d
        call block
        cmp dword[tok], 260
        jne ktcc_LBB160_97
        call next
        xor edi, edi
        call gjmp
        mov dword[rbp - 48], eax
        mov edi, dword[rbp - 64]
        call gsym
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        mov rcx, r13
        mov r8d, r12d
        xor r9d, r9d
        call block
        mov edi, dword[rbp - 48]
        jmp ktcc_LBB160_98
ktcc_LBB160_21:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp asm_instr
ktcc_LBB160_22:
        call next
        push 58
        pop rdi
        call skip
        test r13, r13
        je ktcc_LBB160_129
        cmp dword[r13], 0
        jne ktcc_LBB160_132
        mov eax, dword[ind]
        mov dword[r13], eax
        xor ebx, ebx
        jmp ktcc_LBB160_116
ktcc_LBB160_25:
        test r14, r14
        je ktcc_LBB160_130
        call vla_sp_restore_root
        mov edi, dword[r14]
        call gjmp
        mov dword[r14], eax
        jmp ktcc_LBB160_43
ktcc_LBB160_27:
        mov qword[rbp - 64], r12
        mov eax, dword[vla_sp_loc]
        mov dword[rbp - 116], eax
        mov eax, dword[vlas_in_scope]
        mov dword[rbp - 120], eax
        call next
        mov rax, qword[local_stack]
        mov qword[rbp - 144], rax
        lea rdi, [local_stack]
        mov esi, 536870912
        xor edx, edx
        xor ecx, ecx
        call sym_push2
        mov rcx, qword[scope_stack_bottom]
        mov qword[rax + 40], rcx
        mov qword[scope_stack_bottom], rax
        mov rax, qword[local_label_stack]
        mov qword[rbp - 136], rax
        mov r12d, dword[tok]
        cmp r12d, 309
        jne ktcc_LBB160_32
        mov qword[rbp - 96], r14
        lea r14, [local_label_stack]
        push 2
        pop r12
ktcc_LBB160_29:
        call next
        mov esi, dword[tok]
        cmp esi, 312
        jle ktcc_LBB160_128
        mov rdi, r14
        mov edx, r12d
        call label_push
        call next
        cmp dword[tok], 44
        je ktcc_LBB160_29
        push 59
        pop rdi
        call skip
        mov r12d, dword[tok]
        mov r14, qword[rbp - 96]
ktcc_LBB160_32:
        mov dword[rbp - 44], r15d
        push 125
        pop r15
        mov dword[rbp - 48], ebx
ktcc_LBB160_33:
        cmp r12d, 125
        je ktcc_LBB160_85
        cmp r12d, 313
        jl ktcc_LBB160_36
        call next
        mov ebx, r15d
        mov r15, r14
        mov r14, r13
        mov r13d, dword[tok]
        mov edi, r12d
        call unget_tok
        cmp r13d, 58
        mov r13, r14
        mov r14, r15
        mov r15d, ebx
        mov ebx, dword[rbp - 48]
        je ktcc_LBB160_37
ktcc_LBB160_36:
        push 50
        pop rdi
        call decl
ktcc_LBB160_37:
        cmp dword[tok], 125
        mov r12d, r15d
        je ktcc_LBB160_33
        test ebx, ebx
        je ktcc_LBB160_40
        call vpop
ktcc_LBB160_40:
        mov rdi, qword[rbp - 72]
        mov rsi, r14
        mov rdx, qword[rbp - 64]
        mov rcx, r13
        mov r8d, dword[rbp - 44]
        mov r9d, ebx
        call block
        mov r12d, dword[tok]
        jmp ktcc_LBB160_33
ktcc_LBB160_41:
        mov rbx, qword[rbp - 72]
        test rbx, rbx
        je ktcc_LBB160_131
        mov edi, dword[rbx]
        call gjmp
        mov dword[rbx], eax
ktcc_LBB160_43:
        call next
ktcc_LBB160_44:
        push 59
        pop rdi
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp skip
ktcc_LBB160_45:
        test r12, r12
        je ktcc_LBB160_129
        call next
        call expr_const
        mov ebx, eax
        cmp dword[tok], 200
        mov r15d, eax
        jne ktcc_LBB160_49
        call next
        call expr_const
        mov r15d, eax
        cmp eax, ebx
        jge ktcc_LBB160_49
        lea rdi, [ktcc_L_str_189]
        xor eax, eax
        call tcc_warning
ktcc_LBB160_49:
        mov qword[rbp - 96], r14
        xor edi, edi
        call gjmp
        mov dword[rbp - 64], eax
        mov edi, dword[r12]
        call gsym
        mov r14d, dword[rbp - 44]
        mov edi, r14d
        xor esi, esi
        call vseti
        call vdup
        mov edi, ebx
        call vpushi
        cmp ebx, r15d
        jne ktcc_LBB160_103
        mov edi, 148
        call gen_op
        xor esi, esi
        jmp ktcc_LBB160_104
ktcc_LBB160_51:
        call next
        push 40
        pop rdi
        call skip
        call gexpr
        push 1
        pop rdi
        call gv
        mov ebx, eax
        call vpop
        push 41
        pop rdi
        call skip
        mov r12, r14
        lea r14, [rbp - 112]
        and dword[r14], 0
        xor edi, edi
        call gjmp
        lea rdx, [rbp - 88]
        mov dword[rdx], eax
        lea r15, [rbp - 52]
        and dword[r15], 0
        mov rdi, r14
        mov rsi, r12
        mov rcx, r15
        mov r8d, ebx
        xor r9d, r9d
        call block
        mov esi, dword[r15]
        test esi, esi
        jne ktcc_LBB160_53
        mov esi, dword[ind]
        mov dword[rbp - 52], esi
ktcc_LBB160_53:
        mov edi, dword[rbp - 88]
        call gsym_addr
        mov edi, dword[rbp - 112]
        call gsym
        jmp ktcc_LBB160_112
ktcc_LBB160_54:
        mov dword[rbp - 44], r15d
        call next
        push 40
        pop rdi
        call skip
        mov rbx, qword[local_stack]
        lea rdi, [local_stack]
        mov esi, 536870912
        xor edx, edx
        xor ecx, ecx
        call sym_push2
        mov rcx, qword[scope_stack_bottom]
        mov qword[rax + 40], rcx
        mov qword[scope_stack_bottom], rax
        cmp dword[tok], 59
        je ktcc_LBB160_57
        push 50
        pop rdi
        push 1
        pop rsi
        call decl0
        test eax, eax
        jne ktcc_LBB160_57
        call gexpr
        call vpop
ktcc_LBB160_57:
        push 59
        pop rdi
        call skip
        mov r15d, dword[ind]
        call vla_sp_restore
        and dword[rbp - 112], 0
        and dword[rbp - 88], 0
        cmp dword[tok], 59
        je ktcc_LBB160_59
        call gexpr
        push 1
        pop rdi
        xor esi, esi
        call gvtst
        mov dword[rbp - 112], eax
ktcc_LBB160_59:
        push 59
        pop rdi
        call skip
        cmp dword[tok], 41
        je ktcc_LBB160_61
        xor edi, edi
        call gjmp
        mov r14d, eax
        mov qword[rbp - 72], rbx
        mov rbx, r12
        mov r12d, dword[ind]
        call vla_sp_restore
        call gexpr
        call vpop
        mov edi, r15d
        call gjmp_addr
        mov edi, r14d
        call gsym
        mov r15d, r12d
        mov r12, rbx
        mov rbx, qword[rbp - 72]
ktcc_LBB160_61:
        push 41
        pop rdi
        call skip
        lea rdi, [rbp - 112]
        lea rsi, [rbp - 88]
        mov rdx, r12
        mov rcx, r13
        mov r8d, dword[rbp - 44]
        xor r9d, r9d
        call block
        cmp byte[nocode_wanted], 0
        jne ktcc_LBB160_63
        mov edi, r15d
        call gjmp_addr
ktcc_LBB160_63:
        mov edi, dword[rbp - 112]
        call gsym
        mov edi, dword[rbp - 88]
        mov esi, r15d
        call gsym_addr
        mov rax, qword[scope_stack_bottom]
        mov rax, qword[rax + 40]
        mov qword[scope_stack_bottom], rax
        lea rdi, [local_stack]
        mov rsi, rbx
        call sym_pop
        jmp ktcc_LBB160_112
ktcc_LBB160_64:
        call is_label
        mov dword[rbp - 88], eax
        test eax, eax
        je ktcc_LBB160_105
        mov r15d, eax
        mov qword[rbp - 96], r14
        mov edi, eax
        call label_find
        test rax, rax
        je ktcc_LBB160_113
        mov r14, rax
        cmp qword[rax + 8], 0
        je ktcc_LBB160_134
        mov edi, dword[r14 + 40]
        call gsym
        and qword[r14 + 8], 0
        jmp ktcc_LBB160_114
ktcc_LBB160_68:
        call next
        lea rbx, [rbp - 112]
        and dword[rbx], 0
        lea r15, [rbp - 88]
        and dword[r15], 0
        mov r14d, dword[ind]
        call vla_sp_restore
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r12
        mov rcx, r13
        mov r8d, dword[rbp - 44]
        xor r9d, r9d
        call block
        mov edi, 261
        call skip
        push 40
        pop rdi
        call skip
        mov edi, dword[r15]
        call gsym
        call gexpr
        xor edi, edi
        xor esi, esi
        call gvtst
        mov edi, eax
        mov esi, r14d
        call gsym_addr
        push 41
        pop rdi
        call skip
        mov edi, dword[rbx]
        call gsym
        push 59
        pop rdi
        call skip
        jmp ktcc_LBB160_112
ktcc_LBB160_69:
        call next
        mov r14d, dword[tok]
        cmp r14d, 42
        jne ktcc_LBB160_99
        call next
        call gexpr
        mov rax, qword[vtop]
        mov eax, dword[rax]
        and eax, 15
        cmp eax, 4
        jne ktcc_LBB160_133
        push 1
        pop rdi
        call gcall_or_jmp
        add qword[vtop], -80
        jmp ktcc_LBB160_44
ktcc_LBB160_72:
        call next
        mov ebx, dword[ind]
        call vla_sp_restore
        push 40
        pop rdi
        call skip
        call gexpr
        push 41
        pop rdi
        call skip
        push 1
        pop rdi
        xor esi, esi
        call gvtst
        lea rdi, [rbp - 112]
        mov dword[rdi], eax
        lea rsi, [rbp - 88]
        and dword[rsi], 0
        mov rdx, r12
        mov rcx, r13
        mov r8d, r15d
        xor r9d, r9d
        call block
        cmp byte[nocode_wanted], 0
        jne ktcc_LBB160_74
        mov edi, ebx
        call gjmp_addr
ktcc_LBB160_74:
        mov edi, dword[rbp - 112]
        call gsym
        mov edi, dword[rbp - 88]
        mov esi, ebx
        call gsym_addr
        jmp ktcc_LBB160_112
ktcc_LBB160_75:
        call next
        cmp dword[tok], 59
        je ktcc_LBB160_111
        call gexpr
        lea rdi, [func_vt]
        call gen_assign_cast
        mov eax, dword[func_vt]
        mov ecx, eax
        and ecx, 15
        lea edx, [rcx - 8]
        cmp edx, 3
        jb ktcc_LBB160_108
        cmp ecx, 15
        je ktcc_LBB160_108
        cmp ecx, 7
        jne ktcc_LBB160_125
        lea rdi, [func_vt]
        lea rsi, [rbp - 88]
        lea rdx, [rbp - 52]
        lea rcx, [rbp - 148]
        call gfunc_sret
        test eax, eax
        je ktcc_LBB160_127
        lea rdi, [func_vt]
        lea rsi, [rbp - 124]
        call type_size
        mov rcx, qword[vtop]
        cmp word[rcx + 16], 306
        mov ebx, dword[rbp - 52]
        lea edx, [rbx - 1]
        jne ktcc_LBB160_82
        movsxd rsi, edx
        test qword[rcx + 32], rsi
        je ktcc_LBB160_84
ktcc_LBB160_82:
        test dword[rbp - 124], edx
        je ktcc_LBB160_84
        mov ecx, dword[loc]
        sub ecx, eax
        neg ebx
        and ebx, ecx
        mov dword[loc], ebx
        movups xmm0, dqword[func_vt]
        lea rdi, [rbp - 112]
        movaps dqword[rdi], xmm0
        mov esi, 306
        mov edx, ebx
        call vset
        call vswap
        call vstore
        call vpop
        lea rdi, [rbp - 88]
        mov esi, 306
        mov edx, ebx
        call vset
        mov rcx, qword[vtop]
ktcc_LBB160_84:
        movups xmm0, dqword[rbp - 88]
        movups dqword[rcx], xmm0
        mov eax, dword[rbp - 88]
        mov ecx, eax
        and ecx, 15
        lea edx, [rcx - 11]
        cmp eax, 10
        mov eax, 128
        mov esi, 4096
        cmove esi, eax
        cmp edx, -3
        push 4
        pop rdi
        cmovae edi, esi
        cmp ecx, 15
        cmove edi, esi
        jmp ktcc_LBB160_109
ktcc_LBB160_85:
        lea rdi, [local_label_stack]
        mov rsi, qword[rbp - 136]
        call label_pop
        test ebx, ebx
        mov ebx, dword[rbp - 120]
        mov rsi, qword[rbp - 144]
        je ktcc_LBB160_92
        mov rax, qword[vtop]
        mov ecx, dword[rax]
        and ecx, 15
        add ecx, -5
        cmp ecx, 2
        ja ktcc_LBB160_92
        mov rax, qword[rax + 8]
ktcc_LBB160_88:
        test rax, rax
        je ktcc_LBB160_92
        mov rax, qword[rax + 48]
        cmp rax, rsi
        jne ktcc_LBB160_88
        lea rdi, [ktcc_L_str_185]
ktcc_LBB160_91:
        xor eax, eax
        call tcc_error
ktcc_LBB160_92:
        mov rax, qword[scope_stack_bottom]
        mov rax, qword[rax + 40]
        mov qword[scope_stack_bottom], rax
        lea rdi, [local_stack]
        call sym_pop
        cmp dword[vlas_in_scope], ebx
        jle ktcc_LBB160_96
        test ebx, ebx
        mov eax, dword[rbp - 116]
        jne ktcc_LBB160_95
        mov eax, dword[vla_sp_root_loc]
ktcc_LBB160_95:
        mov dword[vla_sp_loc], eax
        call vla_sp_restore
ktcc_LBB160_96:
        mov dword[vlas_in_scope], ebx
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp next
ktcc_LBB160_97:
        mov edi, dword[rbp - 64]
ktcc_LBB160_98:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gsym
ktcc_LBB160_99:
        cmp r14d, 313
        jl ktcc_LBB160_128
        mov edi, r14d
        call label_find
        test rax, rax
        je ktcc_LBB160_121
        mov rbx, rax
        cmp qword[rax + 8], 2
        jne ktcc_LBB160_122
        mov qword[rbx + 8], 1
        jmp ktcc_LBB160_122
ktcc_LBB160_103:
        mov edi, 157
        call gen_op
        push 1
        pop rdi
        xor esi, esi
        call gtst
        mov dword[r12], eax
        mov edi, r14d
        xor esi, esi
        call vseti
        mov edi, r15d
        call vpushi
        mov edi, 158
        call gen_op
        mov esi, dword[r12]
ktcc_LBB160_104:
        push 1
        pop rbx
        mov edi, ebx
        call gtst
        mov dword[r12], eax
        mov edi, ebx
        call gv
        mov r15d, eax
        call vpop
        mov edi, dword[rbp - 64]
        call gsym
        push 58
        pop rdi
        call skip
        xor ebx, ebx
        jmp ktcc_LBB160_115
ktcc_LBB160_105:
        cmp dword[tok], 59
        je ktcc_LBB160_44
        test ebx, ebx
        je ktcc_LBB160_126
        call vpop
        call gexpr
        jmp ktcc_LBB160_44
ktcc_LBB160_108:
        cmp eax, 10
        mov eax, 128
        mov edi, 4096
        cmove edi, eax
ktcc_LBB160_109:
        call gv
ktcc_LBB160_110:
        add qword[vtop], -80
ktcc_LBB160_111:
        push 59
        pop rdi
        call skip
        mov edi, dword[rsym]
        call gjmp
        mov dword[rsym], eax
ktcc_LBB160_112:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB160_113:
        lea rdi, [global_label_stack]
        mov esi, r15d
        xor edx, edx
        call label_push
        mov r14, rax
ktcc_LBB160_114:
        mov r15d, dword[rbp - 44]
        movsxd rax, dword[ind]
        mov qword[r14 + 40], rax
        call vla_sp_restore
ktcc_LBB160_115:
        mov r14, qword[rbp - 96]
ktcc_LBB160_116:
        cmp dword[tok], 125
        jne ktcc_LBB160_118
        lea rdi, [ktcc_L_str_193]
        xor eax, eax
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp tcc_warning
ktcc_LBB160_118:
        test ebx, ebx
        je ktcc_LBB160_120
        call vpop
ktcc_LBB160_120:
        mov rdi, qword[rbp - 72]
        mov rsi, r14
        mov rdx, r12
        mov rcx, r13
        mov r8d, r15d
        mov r9d, ebx
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp block
ktcc_LBB160_121:
        lea rdi, [global_label_stack]
        push 1
        pop rdx
        mov esi, r14d
        call label_push
        mov rbx, rax
ktcc_LBB160_122:
        call vla_sp_restore_root
        test byte[rbx + 8], 1
        mov edi, dword[rbx + 40]
        jne ktcc_LBB160_124
        call gjmp_addr
        jmp ktcc_LBB160_43
ktcc_LBB160_124:
        call gjmp
        cdqe
        mov qword[rbx + 40], rax
        jmp ktcc_LBB160_43
ktcc_LBB160_125:
        push 4
        pop rdi
        jmp ktcc_LBB160_109
ktcc_LBB160_126:
        call gexpr
        call vpop
        jmp ktcc_LBB160_44
ktcc_LBB160_127:
        movups xmm0, dqword[func_vt]
        lea rbx, [rbp - 112]
        movaps dqword[rbx], xmm0
        mov rdi, rbx
        call mk_pointer
        mov edx, dword[func_vc]
        mov rdi, rbx
        mov esi, 306
        call vset
        call indir
        call vswap
        call vstore
        jmp ktcc_LBB160_110
ktcc_LBB160_128:
        lea rdi, [ktcc_L_str_104]
        call expect
ktcc_LBB160_129:
        lea rdi, [ktcc_L_str_188]
        call expect
ktcc_LBB160_130:
        lea rdi, [ktcc_L_str_187]
        jmp ktcc_LBB160_91
ktcc_LBB160_131:
        lea rdi, [ktcc_L_str_186]
        jmp ktcc_LBB160_91
ktcc_LBB160_132:
        lea rdi, [ktcc_L_str_190]
        jmp ktcc_LBB160_91
ktcc_LBB160_133:
        lea rdi, [ktcc_L_str_191]
        call expect
ktcc_LBB160_134:
        mov edi, dword[r14]
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_192]
        mov rsi, rax
        xor eax, eax
        call tcc_error
test_lvalue:
        mov rax, qword[vtop]
        test byte[rax + 17], 1
        je ktcc_LBB161_2
        ret
ktcc_LBB161_2:
        push rbp
        mov rbp, rsp
        lea rdi, [ktcc_L_str_274]
        call expect
type_size:
        mov ecx, dword[rdi]
        mov eax, ecx
        and eax, 15
        cmp eax, 4
        je ktcc_LBB162_14
        cmp eax, 12
        je ktcc_LBB162_15
        cmp eax, 9
        je ktcc_LBB162_15
        cmp eax, 10
        je ktcc_LBB162_8
        cmp eax, 7
        jne ktcc_LBB162_11
        mov rax, qword[rdi + 8]
        mov ecx, dword[rax + 8]
        mov dword[rsi], ecx
ktcc_LBB162_6:
        mov eax, dword[rax + 16]
        ret
ktcc_LBB162_8:
        mov dword[rsi], 16
ktcc_LBB162_9:
        push 16
        jmp ktcc_LBB162_10
ktcc_LBB162_11:
        test cl, 7
        je ktcc_LBB162_17
        cmp eax, 2
        jne ktcc_LBB162_18
        mov dword[rsi], 2
        push 2
        jmp ktcc_LBB162_10
ktcc_LBB162_14:
        test cl, 32
        jne ktcc_LBB162_16
ktcc_LBB162_15:
        mov dword[rsi], 8
        push 8
ktcc_LBB162_10:
        pop rax
        ret
ktcc_LBB162_16:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[rdi + 8]
        lea rdi, [rbx + 24]
        call type_size
        mov ecx, eax
        mov rax, qword[rbx + 16]
        mov edx, ecx
        neg edx
        test rax, rax
        cmovns edx, ecx
        test ecx, ecx
        cmovns edx, ecx
        imul eax, edx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ktcc_LBB162_17:
        mov dword[rsi], 4
        push 4
        jmp ktcc_LBB162_10
ktcc_LBB162_18:
        not ecx
        test cl, 14
        jne ktcc_LBB162_20
        mov dword[rsi], 8
        jmp ktcc_LBB162_9
ktcc_LBB162_20:
        cmp eax, 5
        jne ktcc_LBB162_22
        mov dword[rsi], 4
        mov rax, qword[rdi + 8]
        jmp ktcc_LBB162_6
ktcc_LBB162_22:
        mov dword[rsi], 1
        push 1
        jmp ktcc_LBB162_10
vpushs:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rdx, [rbp - 32]
        mov qword[rdx], rdi
        lea rdi, [size_type]
        push 48
        pop rsi
        call vsetc
        add rsp, 32
        pop rbp
        ret
vla_runtime_type_size:
        test byte[rdi + 2], 2
        jne ktcc_LBB164_1
        push rbp
        mov rbp, rsp
        call type_size
        mov edi, eax
        pop rbp
        jmp vpushi
ktcc_LBB164_1:
        mov rax, qword[rdi + 8]
        mov edx, dword[rax + 16]
        lea rdi, [int_type]
        mov esi, 306
        jmp vset
expr_eq:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call expr_cond
        mov eax, dword[tok]
        cmp eax, 61
        sete cl
        lea edx, [rax - 165]
        cmp edx, 11
        setb dl
        or dl, cl
        jne ktcc_LBB165_4
        lea ecx, [rax - 129]
        cmp ecx, 2
        jb ktcc_LBB165_4
        cmp eax, 252
        je ktcc_LBB165_4
        cmp eax, 222
        jne ktcc_LBB165_8
ktcc_LBB165_4:
        call test_lvalue
        mov ebx, dword[tok]
        call next
        cmp ebx, 61
        jne ktcc_LBB165_6
        call expr_eq
        jmp ktcc_LBB165_7
ktcc_LBB165_6:
        call vdup
        call expr_eq
        and ebx, 127
        mov edi, ebx
        call gen_op
ktcc_LBB165_7:
        add rsp, 8
        pop rbx
        pop rbp
        jmp vstore
ktcc_LBB165_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
parse_type:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        mov rbx, rdi
        lea rsi, [rbp - 40]
        call parse_btype
        test eax, eax
        je ktcc_LBB166_2
        lea rsi, [rbp - 40]
        lea rdx, [rbp - 12]
        push 1
        pop rcx
        mov rdi, rbx
        call type_decl
        add rsp, 40
        pop rbx
        pop rbp
        ret
ktcc_LBB166_2:
        lea rdi, [ktcc_L_str_275]
        call expect
is_compatible_types:
        push rbp
        mov rbp, rsp
        xor edx, edx
        pop rbp
        jmp compare_types
vset:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        movsxd rax, edx
        lea rdx, [rbp - 32]
        mov qword[rdx], rax
        call vsetc
        add rsp, 32
        pop rbp
        ret
kt_inc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
        call test_lvalue
        call vdup
        test r14d, r14d
        je ktcc_LBB169_5
        cmp byte[nocode_wanted], 0
        je ktcc_LBB169_2
        call vdup
        jmp ktcc_LBB169_4
ktcc_LBB169_5:
        add ebx, -163
        mov edi, ebx
        call vpushi
        push 43
        pop rdi
        call gen_op
        pop rbx
        pop r14
        pop rbp
        jmp vstore
ktcc_LBB169_2:
        call gv_dup
ktcc_LBB169_4:
        push 3
        pop r14
        mov edi, r14d
        call vrotb
        mov edi, r14d
        call vrotb
        add ebx, -163
        mov edi, ebx
        call vpushi
        push 43
        pop rdi
        call gen_op
        call vstore
        pop rbx
        pop r14
        pop rbp
        jmp vpop
vswap:
        push rbp
        mov rbp, rsp
        sub rsp, 80
        mov rax, qword[vtop]
        lea rcx, [__vstack+80]
        cmp rax, rcx
        jb ktcc_LBB170_3
        movzx ecx, word[rax + 16]
        mov edx, ecx
        and edx, 63
        cmp dx, 51
        setne dl
        and ecx, 62
        cmp cx, 52
        setne cl
        test dl, cl
        jne ktcc_LBB170_3
        push 1
        pop rdi
        call gv
        mov rax, qword[vtop]
ktcc_LBB170_3:
        push 80
        pop rdx
        lea r8, [rbp - 80]
        mov rcx, rdx
        mov rdi, r8
        mov rsi, rax
        rep movsb
        lea r9, [rax - 80]
        mov rcx, rdx
        mov rdi, rax
        mov rsi, r9
        rep movsb
        mov rcx, rdx
        mov rdi, r9
        mov rsi, r8
        rep movsb
        add rsp, 80
        pop rbp
        ret
label_find:
        mov eax, -256
        add edi, eax
        add eax, dword[tok_ident]
        cmp edi, eax
        jae ktcc_LBB171_1
        push rbp
        mov rbp, rsp
        mov rax, qword[table_ident]
        movsxd rcx, edi
        mov rax, qword[rax + 8*rcx]
        mov rax, qword[rax + 16]
        pop rbp
        ret
ktcc_LBB171_1:
        xor eax, eax
        ret
label_push:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        xor edx, edx
        xor ecx, ecx
        call sym_push2
        mov ecx, ebx
        mov qword[rax + 8], rcx
        mov rcx, qword[table_ident]
        add r14d, -256
        movsxd rdx, r14d
        mov rcx, qword[rcx + 8*rdx]
        add rcx, 16
        lea rdx, [global_label_stack]
        cmp r15, rdx
        je ktcc_LBB172_1
        mov rdx, qword[rcx]
        jmp ktcc_LBB172_4
ktcc_LBB172_1:
        xor edx, edx
ktcc_LBB172_2:
        mov rsi, rcx
        mov rdi, qword[rcx]
        lea rcx, [rdi + 56]
        test rdi, rdi
        jne ktcc_LBB172_2
        mov rcx, rsi
ktcc_LBB172_4:
        mov qword[rax + 56], rdx
        mov qword[rcx], rax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
vpushsym:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        mov rbx, rsi
        lea rdx, [rbp - 48]
        and qword[rdx], 0
        mov esi, 560
        call vsetc
        mov rax, qword[vtop]
        mov qword[rax + 64], rbx
        add rsp, 40
        pop rbx
        pop rbp
        ret
vpush64:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        lea rax, [rbp - 16]
        mov dword[rax], edi
        and qword[rax + 8], 0
        lea rdx, [rbp - 48]
        mov qword[rdx], rsi
        push 48
        pop rsi
        mov rdi, rax
        call vsetc
        add rsp, 48
        pop rbp
        ret
sym_find:
        mov eax, -256
        add edi, eax
        add eax, dword[tok_ident]
        cmp edi, eax
        jae ktcc_LBB175_1
        push rbp
        mov rbp, rsp
        mov rax, qword[table_ident]
        movsxd rcx, edi
        mov rax, qword[rax + 8*rcx]
        mov rax, qword[rax + 32]
        pop rbp
        ret
ktcc_LBB175_1:
        xor eax, eax
        ret
external_global_sym:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call sym_find
        test rax, rax
        jne ktcc_LBB176_2
        mov esi, 128
        or esi, dword[func_old_type]
        mov edi, ebx
        call global_identifier_push
        mov rcx, qword[func_old_type+8]
        mov qword[rax + 32], rcx
        mov qword[rax + 8], 560
ktcc_LBB176_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
put_extern_sym:
        push rbp
        mov rbp, rsp
        push 1
        pop r8
        pop rbp
        jmp put_extern_sym2
gfunc_sret:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov dword[rdx], 1
        mov dword[rcx], 8
        lea rdx, [rbp - 12]
        lea rcx, [rbp - 8]
        lea r8, [rbp - 4]
        call classify_x86_64_arg
        xor ecx, ecx
        cmp eax, 1
        setne cl
        mov eax, ecx
        add rsp, 16
        pop rbp
        ret
gfunc_call:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        xor r15d, r15d
        test edi, edi
        mov eax, 0
        cmovg eax, edi
        imul r13, rax, 80
        lea r14, [rbp - 76]
        lea r12, [rbp - 48]
        mov dword[rbp - 92], 0
        mov dword[rbp - 96], 0
ktcc_LBB179_1:
        mov rax, r13
        add rax, r15
        je ktcc_LBB179_7
        mov ebx, edi
        mov rdi, qword[vtop]
        add rdi, r15
        xor esi, esi
        lea rdx, [rbp - 44]
        mov rcx, r14
        mov r8, r12
        call classify_x86_64_arg
        cmp eax, 2
        je ktcc_LBB179_5
        cmp eax, 3
        jne ktcc_LBB179_6
        mov eax, dword[rbp - 96]
        add eax, dword[rbp - 48]
        mov dword[rbp - 96], eax
        jmp ktcc_LBB179_6
ktcc_LBB179_5:
        mov eax, dword[rbp - 92]
        add eax, dword[rbp - 48]
        mov dword[rbp - 92], eax
ktcc_LBB179_6:
        mov edi, ebx
        add r15, -80
        jmp ktcc_LBB179_1
ktcc_LBB179_7:
        xor ebx, ebx
        xor ecx, ecx
        mov eax, dword[rbp - 96]
        mov r13d, eax
        mov eax, dword[rbp - 92]
        mov r15d, eax
ktcc_LBB179_8:
        cmp ecx, edi
        mov qword[rbp - 64], rbx
        je ktcc_LBB179_67
        mov qword[rbp - 120], rcx
        movsxd r14, ecx
        mov rax, r13
        movsxd r12, edi
        mov r13, r14
        mov rcx, -4294967296
        imul r13, rcx
        mov dword[rbp - 52], 0
        mov ecx, edi
        mov qword[rbp - 72], rcx
        mov qword[rbp - 88], rax
        mov dword[rbp - 100], eax
        mov qword[rbp - 112], r15
ktcc_LBB179_10:
        cmp r14, r12
        jge ktcc_LBB179_27
        cmp dword[rbp - 72], edi
        jne ktcc_LBB179_27
        mov ebx, edi
        mov rax, r13
        sar rax, 32
        imul rdi, rax, 80
        add rdi, qword[vtop]
        xor esi, esi
        lea rdx, [rbp - 44]
        lea rcx, [rbp - 76]
        lea r8, [rbp - 48]
        call classify_x86_64_arg
        cmp eax, 4
        je ktcc_LBB179_20
        cmp eax, 2
        je ktcc_LBB179_16
        cmp eax, 3
        mov edi, ebx
        je ktcc_LBB179_18
        cmp eax, 1
        je ktcc_LBB179_21
        jmp ktcc_LBB179_24
ktcc_LBB179_16:
        mov eax, r15d
        sub eax, dword[rbp - 48]
        cmp r15d, 6
        mov r15d, eax
        mov edi, ebx
        jg ktcc_LBB179_21
        mov ecx, edi
        mov qword[rbp - 72], rcx
        mov r15d, eax
        jmp ktcc_LBB179_26
ktcc_LBB179_18:
        mov ecx, dword[rbp - 100]
        mov eax, ecx
        sub eax, dword[rbp - 48]
        cmp ecx, 8
        mov dword[rbp - 100], eax
        jg ktcc_LBB179_21
        mov ecx, edi
        mov qword[rbp - 72], rcx
        mov dword[rbp - 100], eax
        jmp ktcc_LBB179_26
ktcc_LBB179_20:
        mov edi, ebx
ktcc_LBB179_21:
        cmp dword[rbp - 76], 16
        jne ktcc_LBB179_23
        mov eax, r14d
        jmp ktcc_LBB179_25
ktcc_LBB179_23:
        mov eax, dword[rbp - 52]
        add eax, dword[rbp - 44]
        mov dword[rbp - 52], eax
ktcc_LBB179_24:
        mov eax, edi
ktcc_LBB179_25:
        mov qword[rbp - 72], rax
ktcc_LBB179_26:
        inc r14
        mov rax, -4294967296
        add r13, rax
        jmp ktcc_LBB179_10
ktcc_LBB179_27:
        mov r13d, dword[rbp - 52]
        and r13d, 15
        je ktcc_LBB179_32
        mov r14d, edi
        mov rax, qword[vtop]
        lea rcx, [__vstack+80]
        cmp rax, rcx
        mov r15, qword[rbp - 120]
        jb ktcc_LBB179_31
        movzx eax, word[rax + 16]
        and eax, 63
        cmp ax, 51
        jne ktcc_LBB179_31
        push 1
        pop rdi
        call gv
ktcc_LBB179_31:
        push 16
        pop r12
        sub r12d, r13d
        push 72
        pop rdi
        call o
        mov edi, 60545
        mov esi, r12d
        call oad
        mov rax, qword[rbp - 64]
        add eax, r12d
        mov qword[rbp - 64], rax
        mov edi, r14d
        jmp ktcc_LBB179_56
ktcc_LBB179_32:
        mov r15, qword[rbp - 120]
        jmp ktcc_LBB179_56
ktcc_LBB179_33:
        mov dword[rbp - 52], edi
        mov rax, qword[vtop]
        mov edx, dword[rax]
        mov rcx, qword[rax + 4]
        mov qword[rbp - 136], rcx
        mov ecx, dword[rax + 12]
        mov dword[rbp - 128], ecx
        movzx r8d, word[rax + 16]
        movups xmm0, dqword[rax + 64]
        movups dqword[rbp - 162], xmm0
        movups xmm0, dqword[rax + 50]
        movaps dqword[rbp - 176], xmm0
        movups xmm0, dqword[rax + 34]
        movaps dqword[rbp - 192], xmm0
        movups xmm0, dqword[rax + 18]
        movaps dqword[rbp - 208], xmm0
        mov qword[rbp - 120], r15
        mov ecx, r15d
        neg ecx
        movsxd rcx, ecx
        imul r15, rcx, 80
        lea rsi, [rax + r15]
        push 80
        pop rcx
        mov rdi, rax
        rep movsb
        mov dword[rax + r15], edx
        mov rcx, qword[rbp - 136]
        mov qword[rax + r15 + 4], rcx
        mov ecx, dword[rbp - 128]
        mov dword[rax + r15 + 12], ecx
        mov word[rax + r15 + 16], r8w
        movaps xmm0, dqword[rbp - 208]
        movaps xmm1, dqword[rbp - 192]
        movaps xmm2, dqword[rbp - 176]
        movups dqword[rax + r15 + 18], xmm0
        movups dqword[rax + r15 + 34], xmm1
        movups dqword[rax + r15 + 50], xmm2
        movups xmm0, dqword[rbp - 162]
        movups dqword[rax + r15 + 64], xmm0
        mov rdi, rax
        xor esi, esi
        lea rdx, [rbp - 44]
        lea rcx, [rbp - 76]
        lea r8, [rbp - 48]
        call classify_x86_64_arg
        mov rcx, qword[vtop]
        mov ecx, dword[rcx]
        and ecx, 15
        lea edx, [rcx - 8]
        cmp edx, 2
        jb ktcc_LBB179_39
        cmp ecx, 7
        mov qword[rbp - 88], r12
        je ktcc_LBB179_42
        cmp ecx, 10
        je ktcc_LBB179_100
        cmp eax, 2
        jne ktcc_LBB179_100
        mov r14b, 1
        mov rax, qword[rbp - 112]
        cmp eax, 7
        jl ktcc_LBB179_51
        dec eax
        mov qword[rbp - 112], rax
        push 1
        pop rdi
        call gv
        mov ecx, eax
        and ecx, 7
        or ecx, 80
        xor r14d, r14d
        xor edi, edi
        mov esi, eax
        xor edx, edx
        call orex
        mov rax, qword[rbp - 64]
        add eax, dword[rbp - 44]
        jmp ktcc_LBB179_50
ktcc_LBB179_39:
        cmp eax, 3
        jne ktcc_LBB179_100
        mov r14b, 1
        cmp r12d, 9
        jl ktcc_LBB179_46
        dec r12d
        mov qword[rbp - 88], r12
        push 2
        pop rdi
        call gv
        mov r12d, eax
        push 80
        pop rdi
        call o
        mov edi, 14028646
        call o
        and r12d, 7
        lea edi, [8*r12 + 4]
        call o
        push 36
        pop rdi
        call o
        mov rax, qword[rbp - 64]
        add eax, dword[rbp - 44]
        mov qword[rbp - 64], rax
        xor r14d, r14d
        jmp ktcc_LBB179_51
ktcc_LBB179_42:
        cmp eax, 2
        je ktcc_LBB179_47
        cmp eax, 3
        jne ktcc_LBB179_49
        mov r14b, 1
        cmp r12d, 9
        jl ktcc_LBB179_51
        sub r12d, dword[rbp - 48]
        mov qword[rbp - 88], r12
        jmp ktcc_LBB179_49
ktcc_LBB179_46:
        mov qword[rbp - 88], r12
        jmp ktcc_LBB179_51
ktcc_LBB179_47:
        mov r14b, 1
        mov rax, qword[rbp - 112]
        cmp eax, 7
        jl ktcc_LBB179_51
        sub eax, dword[rbp - 48]
        mov qword[rbp - 112], rax
ktcc_LBB179_49:
        push 72
        pop rdi
        call o
        mov ebx, dword[rbp - 44]
        mov edi, 60545
        mov esi, ebx
        call oad
        push 1
        pop r12
        mov edi, r12d
        call get_reg
        mov r13d, eax
        xor r14d, r14d
        mov edi, r12d
        mov esi, eax
        xor edx, edx
        mov ecx, 137
        call orex
        mov edi, r13d
        and edi, 7
        or edi, 224
        call o
        mov rdi, qword[vtop]
        or r13d, 256
        mov esi, r13d
        xor edx, edx
        call vset
        call vswap
        call vstore
        mov rax, qword[rbp - 64]
        add eax, ebx
ktcc_LBB179_50:
        mov qword[rbp - 64], rax
ktcc_LBB179_51:
        mov rax, qword[vtop]
        mov r12d, dword[rax]
        mov rcx, qword[rax + 4]
        mov qword[rbp - 136], rcx
        mov ecx, dword[rax + 12]
        mov dword[rbp - 128], ecx
        movzx r13d, word[rax + 16]
        movups xmm0, dqword[rax + 64]
        movups dqword[rbp - 162], xmm0
        movups xmm0, dqword[rax + 50]
        movaps dqword[rbp - 176], xmm0
        movups xmm0, dqword[rax + 34]
        movaps dqword[rbp - 192], xmm0
        movups xmm0, dqword[rax + 18]
        movaps dqword[rbp - 208], xmm0
        lea rsi, [rax + r15]
        push 80
        pop rcx
        mov rdi, rax
        rep movsb
        mov dword[rax + r15], r12d
        mov rcx, qword[rbp - 136]
        mov qword[rax + r15 + 4], rcx
        mov ecx, dword[rbp - 128]
        mov dword[rax + r15 + 12], ecx
        mov word[rax + r15 + 16], r13w
        movaps xmm0, dqword[rbp - 208]
        movaps xmm1, dqword[rbp - 192]
        movaps xmm2, dqword[rbp - 176]
        movups dqword[rax + r15 + 18], xmm0
        movups dqword[rax + r15 + 34], xmm1
        movups dqword[rax + r15 + 50], xmm2
        movups xmm0, dqword[rbp - 162]
        movups dqword[rax + r15 + 64], xmm0
        mov r15, qword[rbp - 120]
        lea edi, [r15 + 1]
        test r14b, r14b
        je ktcc_LBB179_53
        mov r15d, edi
        mov edi, dword[rbp - 52]
        jmp ktcc_LBB179_56
ktcc_LBB179_53:
        call vrotb
        mov rax, qword[vtop]
        cmp dword[rax], r12d
        jne ktcc_LBB179_100
        cmp word[rax + 16], r13w
        jne ktcc_LBB179_100
        call vpop
        mov edi, dword[rbp - 52]
        dec edi
        mov rax, qword[rbp - 72]
        dec eax
        mov qword[rbp - 72], rax
ktcc_LBB179_56:
        mov r12, qword[rbp - 88]
        cmp r15d, dword[rbp - 72]
        jl ktcc_LBB179_33
        mov qword[rbp - 88], r12
        mov rcx, qword[rbp - 72]
        mov eax, ecx
        neg eax
        cdqe
        lea r14d, [rcx + 1]
        cmp edi, ecx
        cmovl ecx, edi
        mov dword[rbp - 52], ecx
        imul rbx, rax, 80
        mov dword[rbp - 120], r14d
ktcc_LBB179_58:
        cmp dword[rbp - 72], edi
        jge ktcc_LBB179_65
        mov r12d, edi
        mov rdi, qword[vtop]
        add rdi, rbx
        xor esi, esi
        lea rdx, [rbp - 44]
        lea rcx, [rbp - 76]
        lea r8, [rbp - 48]
        call classify_x86_64_arg
        cmp dword[rbp - 76], 16
        jne ktcc_LBB179_66
        mov r13d, eax
        mov edi, r14d
        call vrotb
        mov rax, qword[vtop]
        mov eax, dword[rax]
        and eax, 15
        cmp eax, 10
        jne ktcc_LBB179_62
        mov edi, 128
        call gv
        mov r13d, dword[rbp - 44]
        mov edi, 15499592
        mov esi, r13d
        call oad
        mov edi, 31963
        call o
        push 36
        pop rdi
        call g
        xor edi, edi
        call g
        jmp ktcc_LBB179_64
ktcc_LBB179_62:
        cmp r13d, 1
        jne ktcc_LBB179_100
        push 72
        pop rdi
        call o
        mov r13d, dword[rbp - 44]
        mov edi, 60545
        mov esi, r13d
        call oad
        push 1
        pop r15
        mov edi, r15d
        call get_reg
        mov r14d, eax
        mov edi, r15d
        mov esi, eax
        xor edx, edx
        mov ecx, 137
        call orex
        mov edi, r14d
        and edi, 7
        or edi, 224
        call o
        mov rdi, qword[vtop]
        or r14d, 256
        mov esi, r14d
        mov r14d, dword[rbp - 120]
        xor edx, edx
        call vset
        call vswap
        call vstore
ktcc_LBB179_64:
        mov rax, qword[rbp - 64]
        add eax, r13d
        mov qword[rbp - 64], rax
        call vpop
        mov edi, r12d
        dec edi
        jmp ktcc_LBB179_58
ktcc_LBB179_65:
        mov rcx, qword[rbp - 72]
        mov edi, dword[rbp - 52]
        mov rbx, qword[rbp - 64]
        mov r15, qword[rbp - 112]
        mov r13, qword[rbp - 88]
        jmp ktcc_LBB179_8
ktcc_LBB179_66:
        mov rcx, qword[rbp - 72]
        mov rbx, qword[rbp - 64]
        mov r15, qword[rbp - 112]
        mov r13, qword[rbp - 88]
        mov edi, r12d
        jmp ktcc_LBB179_8
ktcc_LBB179_67:
        mov r14, rcx
        xor edi, edi
        call save_regs
        cmp r15d, 7
        jge ktcc_LBB179_100
        cmp r13d, 8
        jg ktcc_LBB179_100
        xor ebx, ebx
        test r14d, r14d
        cmovg ebx, r14d
        lea r12, [rbp - 208]
        lea r14, [rbp - 44]
ktcc_LBB179_70:
        sub ebx, 1
        jb ktcc_LBB179_90
        mov rdi, qword[vtop]
        mov rsi, r12
        mov rdx, r14
        lea rcx, [rbp - 76]
        lea r8, [rbp - 48]
        call classify_x86_64_arg
        mov rcx, qword[vtop]
        movups xmm0, dqword[rbp - 208]
        movups dqword[rcx], xmm0
        cmp eax, 2
        je ktcc_LBB179_77
        cmp eax, 3
        jne ktcc_LBB179_89
        mov eax, dword[rbp - 48]
        cmp eax, 1
        je ktcc_LBB179_84
        cmp eax, 2
        jne ktcc_LBB179_100
        mov edi, 4096
        call gv
        mov r14d, r13d
        add r14d, -2
        je ktcc_LBB179_87
        mov edi, 10255
        call o
        lea edi, [8*r14 + 192]
        call o
        mov edi, 10255
        call o
        lea edi, [8*r13 + 185]
        call o
        mov r13d, r14d
        jmp ktcc_LBB179_88
ktcc_LBB179_77:
        mov qword[rbp - 88], r13
        mov r12d, dword[rbp - 48]
        sub r15d, r12d
        push 1
        pop rdi
        call gv
        mov r14d, eax
        mov eax, r15d
        and eax, -2
        mov r13, r15
        cmp eax, 2
        jne ktcc_LBB179_79
        or r15d, 8
        jmp ktcc_LBB179_80
ktcc_LBB179_79:
        movsxd rax, r15d
        lea rcx, [arg_regs]
        movzx r15d, byte[rax + rcx]
ktcc_LBB179_80:
        push 1
        pop rdi
        mov esi, r15d
        mov edx, r14d
        mov ecx, 137
        call orex
        and r14d, 31
        and r15d, 7
        lea edi, [r15 + 8*r14]
        or edi, 192
        call o
        cmp r12d, 2
        jne ktcc_LBB179_83
        mov r15, r13
        lea r14d, [r13 + 1]
        mov eax, r14d
        and eax, -2
        cmp eax, 2
        mov r13, qword[rbp - 88]
        lea r12, [rbp - 208]
        jne ktcc_LBB179_85
        or r14d, 8
        jmp ktcc_LBB179_86
ktcc_LBB179_83:
        mov r15, r13
        mov r13, qword[rbp - 88]
        lea r12, [rbp - 208]
        jmp ktcc_LBB179_88
ktcc_LBB179_84:
        dec r13d
        mov edi, 4096
        mov ecx, r13d
        shl edi, cl
        call gv
        jmp ktcc_LBB179_89
ktcc_LBB179_85:
        movsxd rax, r14d
        lea rcx, [arg_regs]
        movzx r14d, byte[rax + rcx]
ktcc_LBB179_86:
        mov rax, qword[vtop]
        movzx edx, word[rax + 18]
        push 1
        pop rdi
        mov esi, r14d
        mov ecx, 137
        call orex
        mov rax, qword[vtop]
        movzx eax, word[rax + 18]
        and eax, 31
        and r14d, 7
        lea edi, [r14 + 8*rax]
        or edi, 192
        call o
        jmp ktcc_LBB179_88
ktcc_LBB179_87:
        xor r13d, r13d
ktcc_LBB179_88:
        lea r14, [rbp - 44]
ktcc_LBB179_89:
        add qword[vtop], -80
        jmp ktcc_LBB179_70
ktcc_LBB179_90:
        test r15d, r15d
        jne ktcc_LBB179_100
        test r13d, r13d
        mov ebx, dword[rbp - 92]
        jne ktcc_LBB179_100
        xor edi, edi
        call save_regs
        cmp ebx, 3
        jl ktcc_LBB179_95
        mov edi, 13797708
        call o
        cmp ebx, 3
        je ktcc_LBB179_95
        mov edi, 14256460
        call o
ktcc_LBB179_95:
        mov eax, dword[rbp - 96]
        cmp eax, 8
        push 8
        pop rsi
        cmovl esi, eax
        mov edi, 184
        call oad
        xor edi, edi
        call gcall_or_jmp
        mov rbx, qword[rbp - 64]
        test ebx, ebx
        je ktcc_LBB179_99
        movsx eax, bl
        cmp eax, ebx
        jne ktcc_LBB179_98
        mov edi, 12878664
        call o
        mov edi, ebx
        call g
        jmp ktcc_LBB179_99
ktcc_LBB179_98:
        mov edi, 12878152
        mov esi, ebx
        call oad
ktcc_LBB179_99:
        add qword[vtop], -80
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB179_100:
        call abort
vsetc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rax, qword[vtop]
        lea rcx, [__vstack+20480]
        cmp rax, rcx
        jae ktcc_LBB180_5
        mov rbx, rdx
        mov r14d, esi
        mov r15, rdi
        lea rcx, [__vstack+80]
        cmp rax, rcx
        jb ktcc_LBB180_4
        movzx ecx, word[rax + 16]
        mov edx, ecx
        and edx, 63
        cmp dx, 51
        setne dl
        and ecx, 62
        cmp cx, 52
        setne cl
        test dl, cl
        jne ktcc_LBB180_4
        push 1
        pop rdi
        call gv
        mov rax, qword[vtop]
ktcc_LBB180_4:
        lea rcx, [rax + 80]
        mov qword[vtop], rcx
        movups xmm0, dqword[r15]
        movups dqword[rax + 80], xmm0
        mov word[rax + 96], r14w
        mov word[rax + 98], 48
        movaps xmm0, dqword[rbx]
        movaps xmm1, dqword[rbx + 16]
        movaps dqword[rax + 112], xmm0
        movaps dqword[rax + 128], xmm1
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB180_5:
        lea rdi, [ktcc_L_str_277]
        xor eax, eax
        call tcc_error
vstore:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rdi, qword[vtop]
        mov r13d, dword[rdi - 80]
        mov r8d, dword[rdi]
        mov r15d, r13d
        and r13d, 15
        mov ebx, r8d
        and ebx, 15
        sete al
        cmp ebx, 2
        sete cl
        cmp r13d, 1
        sete sil
        cmp r13d, 2
        sete dl
        test r8b, 64
        jne ktcc_LBB181_7
        or cl, al
        and cl, sil
        and dl, al
        or dl, cl
        je ktcc_LBB181_7
        mov eax, r15d
        and eax, 407603
        mov dword[rdi], eax
        mov r12w, 1024
        bt r15d, 11
        jae ktcc_LBB181_4
        lea rdi, [ktcc_L_str_123]
        xor eax, eax
        call tcc_warning
        jmp ktcc_LBB181_4
ktcc_LBB181_7:
        test r15b, 64
        jne ktcc_LBB181_9
        add rdi, -80
        call gen_assign_cast
ktcc_LBB181_9:
        cmp ebx, 7
        jne ktcc_LBB181_10
        cmp byte[nocode_wanted], 0
        je ktcc_LBB181_30
        call vswap
        jmp ktcc_LBB181_13
ktcc_LBB181_10:
        xor r12d, r12d
ktcc_LBB181_4:
        test r15b, 64
        jne ktcc_LBB181_5
        cmp byte[nocode_wanted], 0
        jne ktcc_LBB181_29
        lea eax, [r13 - 11]
        cmp r13d, 15
        push 2
        pop rcx
        mov edx, 4096
        cmovne edx, ecx
        cmp r13d, 10
        mov ecx, 128
        cmovne ecx, edx
        cmp eax, -3
        push 1
        pop rdi
        cmovae edi, ecx
        cmp r13d, 15
        cmove edi, ecx
        call gv
        mov ebx, eax
        mov rsi, qword[vtop]
        movzx eax, word[rsi - 64]
        and eax, 63
        cmp ax, 49
        jne ktcc_LBB181_25
        push 1
        pop rdi
        call get_reg
        mov r14d, eax
        lea rsi, [rbp - 128]
        mov dword[rsi], 4
        mov word[rsi + 16], 306
        mov rax, qword[vtop]
        mov rax, qword[rax - 48]
        mov qword[rsi + 32], rax
        mov edi, r14d
        call kt_load
        or r14d, 256
        mov rsi, qword[vtop]
        mov word[rsi - 64], r14w
ktcc_LBB181_25:
        not r15d
        test r15b, 14
        jne ktcc_LBB181_27
        mov eax, dword[rsi]
        and eax, 15
        xor ecx, ecx
        cmp eax, 14
        sete cl
        lea r14d, [rcx + 2*rcx]
        add r14d, 9
        mov dword[rsi - 80], r14d
        add rsi, -80
        mov edi, ebx
        call kt_store
        call vswap
        mov rax, qword[vtop]
        mov dword[rax], 12
        call gaddrof
        push 8
        pop rdi
        call vpushi
        push 43
        pop rdi
        call gen_op
        mov rax, qword[vtop]
        or word[rax + 16], 256
        call vswap
        mov rax, qword[vtop]
        lea rsi, [rax - 80]
        mov dword[rax - 80], r14d
        movzx edi, word[rax + 18]
        jmp ktcc_LBB181_28
ktcc_LBB181_5:
        call vdup
        mov rdx, qword[vtop]
        lea rax, [rdx - 80]
        lea rsi, [rdx - 160]
        push 80
        pop rcx
        mov rdi, rax
        rep movsb
        mov ebx, r15d
        shr ebx, 19
        and ebx, 63
        mov r12d, r15d
        shr r12d, 25
        and r12d, 63
        and r15d, 524223
        mov dword[rdx - 80], r15d
        push -1
        pop r14
        push -1
        pop r15
        cmp r13d, 11
        jne ktcc_LBB181_14
        mov rdi, rax
        call gen_cast
        mov rax, qword[vtop]
        mov ecx, dword[rax - 80]
        and ecx, -32
        or ecx, 17
        mov dword[rax - 80], ecx
        call vdup
        mov rsi, qword[vtop]
        lea rdi, [rsi - 80]
        add rsi, -160
        push 80
        pop rcx
        rep movsb
        jmp ktcc_LBB181_18
ktcc_LBB181_14:
        call vdup
        mov rsi, qword[vtop]
        lea rdi, [rsi - 80]
        add rsi, -160
        push 80
        pop rcx
        rep movsb
        cmp r13d, 12
        jne ktcc_LBB181_16
        mov rdi, r15
        mov ecx, r12d
        shl rdi, cl
        not rdi
        call vpushll
        jmp ktcc_LBB181_17
ktcc_LBB181_30:
        mov rdi, qword[vtop]
        lea rsi, [rbp - 128]
        call type_size
        mov ebx, eax
        call vswap
        mov rax, qword[vtop]
        push 4
        pop r14
        mov dword[rax], r14d
        call gaddrof
        mov edi, 382
        call vpush_global_sym
        call vswap
        mov rdi, -160
        add rdi, qword[vtop]
        call vpushv
        mov rax, qword[vtop]
        mov dword[rax], r14d
        call gaddrof
        mov edi, ebx
        call vpushi
        push 3
        pop rdi
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gfunc_call
ktcc_LBB181_27:
        add rsi, -80
        mov edi, ebx
ktcc_LBB181_28:
        call kt_store
ktcc_LBB181_29:
        call vswap
        mov rax, qword[vtop]
        lea rcx, [rax - 80]
        mov qword[vtop], rcx
        or word[rax - 64], r12w
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB181_16:
        mov edi, r14d
        mov ecx, r12d
        shl edi, cl
        not edi
        call vpushi
ktcc_LBB181_17:
        push 38
        pop rdi
        call gen_op
ktcc_LBB181_18:
        mov edi, ebx
        call vpushi
        push 1
        pop rdi
        call gen_op
        call vswap
        mov ecx, r12d
        cmp r13d, 12
        jne ktcc_LBB181_20
        shl r15, cl
        not r15
        mov ecx, ebx
        shl r15, cl
        not r15
        mov rdi, r15
        call vpushll
        jmp ktcc_LBB181_21
ktcc_LBB181_20:
        shl r14d, cl
        not r14d
        mov ecx, ebx
        shl r14d, cl
        not r14d
        mov edi, r14d
        call vpushi
ktcc_LBB181_21:
        push 38
        pop rdi
        call gen_op
        push 124
        pop rdi
        call gen_op
        call vstore
ktcc_LBB181_13:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp vpop
get_sym_ref:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rcx
        mov r14, rdx
        mov r15, rsi
        mov r12, rdi
        mov edi, dword[anon_sym]
        lea eax, [rdi + 1]
        mov dword[anon_sym], eax
        mov esi, 256
        or esi, dword[r12]
        call global_identifier_push
        mov r13, rax
        mov rax, qword[r12 + 8]
        mov qword[r13 + 32], rax
        mov qword[r13 + 8], 560
        mov rdi, r13
        mov rsi, r15
        mov rdx, r14
        mov rcx, rbx
        call put_extern_sym
        mov rax, r13
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
global_identifier_push:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edx, esi
        mov ebx, edi
        lea rdi, [global_stack]
        mov esi, ebx
        xor ecx, ecx
        call sym_push2
        cmp ebx, 268435455
        jg ktcc_LBB183_4
        mov rcx, qword[table_ident]
        add ebx, -256
        movsxd rdx, ebx
        mov rcx, qword[rcx + 8*rdx]
        add rcx, 32
ktcc_LBB183_2:
        mov rdx, rcx
        mov rsi, qword[rcx]
        lea rcx, [rsi + 56]
        test rsi, rsi
        jne ktcc_LBB183_2
        and qword[rax + 56], 0
        mov qword[rdx], rax
ktcc_LBB183_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
decl_initializer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov qword[rbp - 56], rdx
        mov qword[rbp - 64], rdi
        mov eax, dword[rdi]
        bt eax, 17
        jb ktcc_LBB184_9
        mov ebx, r8d
        mov r14d, ecx
        mov r13, rsi
        test al, 32
        mov qword[rbp - 80], rsi
        mov dword[rbp - 44], r8d
        jne ktcc_LBB184_15
        and eax, 15
        cmp eax, 7
        jne ktcc_LBB184_29
        test r13, r13
        sete cl
        test r14d, r14d
        setne dl
        mov eax, dword[tok]
        cmp eax, 123
        setne sil
        and sil, dl
        test sil, cl
        jne ktcc_LBB184_31
        cmp eax, 40
        jne ktcc_LBB184_84
        call next
        mov rax, qword[tcc_state]
        cmp dword[rax + 76], 0
        je ktcc_LBB184_87
        xor r15d, r15d
ktcc_LBB184_7:
        cmp dword[tok], 40
        jne ktcc_LBB184_85
        inc r15d
        call next
        jmp ktcc_LBB184_7
ktcc_LBB184_9:
        cmp dword[vlas_in_scope], 0
        jne ktcc_LBB184_13
        mov edi, dword[vla_sp_root_loc]
        cmp edi, -1
        jne ktcc_LBB184_12
        mov edi, dword[loc]
        add edi, -8
        mov dword[loc], edi
        mov dword[vla_sp_root_loc], edi
ktcc_LBB184_12:
        call gen_vla_sp_save
ktcc_LBB184_13:
        lea rsi, [rbp - 160]
        mov rdi, qword[rbp - 64]
        call vla_runtime_type_size
        push 1
        pop rdi
        call gv
        mov r14d, eax
        mov edi, 11080
        call o
        and r14d, 7
        or r14d, 224
        mov edi, r14d
        call o
        mov edi, -253459640
        call o
        call vpop
        mov rbx, qword[rbp - 56]
        mov edi, ebx
        call gen_vla_sp_save
        mov dword[vla_sp_loc], ebx
        inc dword[vlas_in_scope]
ktcc_LBB184_14:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB184_15:
        mov rax, qword[rbp - 64]
        mov rbx, qword[rax + 8]
        mov r12d, dword[rbx + 16]
        lea rdi, [rbx + 24]
        lea rsi, [rbp - 132]
        mov qword[rbp - 96], rdi
        call type_size
        mov dword[rbp - 84], eax
        test r14d, r14d
        sete cl
        mov eax, dword[tok]
        lea edx, [rax - 185]
        cmp edx, 2
        setb dl
        or dl, cl
        cmp eax, 123
        setne cl
        and cl, dl
        mov byte[rbp - 68], cl
        jne ktcc_LBB184_18
        cmp eax, 123
        jne ktcc_LBB184_122
        push 123
        pop rdi
        call skip
        mov eax, dword[tok]
ktcc_LBB184_18:
        cmp eax, 185
        mov dword[rbp - 72], r12d
        mov qword[rbp - 168], rbx
        je ktcc_LBB184_54
        cmp eax, 186
        jne ktcc_LBB184_21
        mov rcx, qword[rbp - 96]
        test byte[rcx], 15
        je ktcc_LBB184_55
ktcc_LBB184_21:
        lea rcx, [rbp - 120]
        and dword[rcx], 0
        xor r15d, r15d
ktcc_LBB184_22:
        cmp eax, 125
        je ktcc_LBB184_52
        test r12d, r12d
        sets byte[rbp - 80]
        mov rdi, qword[rbp - 64]
        mov rsi, r13
        mov rdx, qword[rbp - 56]
        lea rcx, [rbp - 120]
        xor r8d, r8d
        mov ebx, r12d
        mov r12d, dword[rbp - 44]
        mov r9d, r12d
        call decl_designator
        mov r14d, dword[rbp - 120]
        cmp r14d, ebx
        setl al
        or al, byte[rbp - 80]
        je ktcc_LBB184_121
        test r12d, r12d
        sete al
        mov edx, r14d
        sub edx, r15d
        setg cl
        and cl, al
        cmp cl, 1
        mov ebx, dword[rbp - 84]
        jne ktcc_LBB184_26
        mov eax, r15d
        imul eax, ebx
        movsxd rsi, eax
        add rsi, qword[rbp - 56]
        imul edx, ebx
        mov rdi, r13
        call init_putz
ktcc_LBB184_26:
        inc r14d
        cmp r14d, r15d
        cmovg r15d, r14d
        mov dword[rbp - 120], r14d
        mov r12d, dword[rbp - 72]
        cmp r14d, r12d
        setge al
        test byte[rbp - 68], al
        jne ktcc_LBB184_53
        cmp dword[tok], 125
        je ktcc_LBB184_53
        push 44
        pop rdi
        call skip
        mov eax, dword[tok]
        jmp ktcc_LBB184_22
ktcc_LBB184_29:
        cmp dword[tok], 123
        jne ktcc_LBB184_31
        call next
        mov rdi, qword[rbp - 64]
        mov rsi, r13
        mov rdx, qword[rbp - 56]
        mov ecx, r14d
        mov r8d, ebx
        call decl_initializer
        push 125
        pop rdi
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp skip
ktcc_LBB184_31:
        test ebx, ebx
        je ktcc_LBB184_72
        xor ebx, ebx
        xor r14d, r14d
ktcc_LBB184_33:
        test r14d, r14d
        setg al
        test ebx, ebx
        setg cl
        or cl, al
        mov eax, dword[tok]
        je ktcc_LBB184_39
        cmp eax, 40
        je ktcc_LBB184_48
        cmp eax, 41
        je ktcc_LBB184_45
        cmp eax, 123
        je ktcc_LBB184_47
        cmp eax, 125
        je ktcc_LBB184_49
        cmp eax, -1
        je ktcc_LBB184_14
        jmp ktcc_LBB184_51
ktcc_LBB184_39:
        cmp eax, 40
        je ktcc_LBB184_48
        cmp eax, 41
        je ktcc_LBB184_45
        cmp eax, 123
        je ktcc_LBB184_47
        cmp eax, -1
        je ktcc_LBB184_14
        cmp eax, 44
        je ktcc_LBB184_14
        cmp eax, 125
        je ktcc_LBB184_14
        jmp ktcc_LBB184_51
ktcc_LBB184_45:
        mov eax, r14d
        or eax, ebx
        je ktcc_LBB184_14
        dec r14d
        jmp ktcc_LBB184_51
ktcc_LBB184_47:
        inc ebx
        jmp ktcc_LBB184_51
ktcc_LBB184_48:
        inc r14d
        jmp ktcc_LBB184_51
ktcc_LBB184_49:
        mov eax, r14d
        or eax, ebx
        je ktcc_LBB184_14
        dec ebx
ktcc_LBB184_51:
        call next
        jmp ktcc_LBB184_33
ktcc_LBB184_52:
        mov r14d, dword[rbp - 44]
        mov ebx, dword[rbp - 84]
        jmp ktcc_LBB184_76
ktcc_LBB184_53:
        mov r14d, dword[rbp - 44]
        jmp ktcc_LBB184_76
ktcc_LBB184_54:
        mov rcx, qword[rbp - 96]
        mov ecx, dword[rcx]
        and ecx, 15
        cmp ecx, 1
        jne ktcc_LBB184_21
ktcc_LBB184_55:
        mov ebx, dword[rbp - 84]
        mov ecx, ebx
        xor ecx, 1
        mov dword[rbp - 124], ecx
        xor r15d, r15d
ktcc_LBB184_56:
        lea ecx, [rax - 185]
        cmp ecx, 1
        mov r14d, dword[rbp - 44]
        ja ktcc_LBB184_69
        mov edx, dword[tokc]
        mov ecx, edx
        sar ecx, 2
        cmp eax, 185
        cmove ecx, edx
        dec ecx
        mov rdx, r15
        mov r15d, r12d
        mov qword[rbp - 64], rdx
        sub r15d, edx
        cmp ecx, r15d
        cmovl r15d, ecx
        test r12d, r12d
        cmovs r15d, ecx
        test r14d, r14d
        jne ktcc_LBB184_62
        cmp ecx, r15d
        jle ktcc_LBB184_60
        lea rdi, [ktcc_L_str_116]
        xor eax, eax
        call tcc_warning
        mov eax, dword[tok]
ktcc_LBB184_60:
        mov rdx, qword[rbp - 80]
        test rdx, rdx
        setne cl
        xor eax, 185
        or eax, dword[rbp - 124]
        sete al
        test al, cl
        je ktcc_LBB184_63
        mov rax, qword[rdx + 8]
        add rax, qword[rbp - 56]
        movsxd rdi, dword[rbp - 64]
        add rdi, rax
        mov rsi, qword[tokc+8]
        movsxd rdx, r15d
        call memcpy
ktcc_LBB184_62:
        mov rax, qword[rbp - 64]
        add eax, r15d
        mov r15, rax
        call next
        mov eax, dword[tok]
        mov r12d, dword[rbp - 72]
        jmp ktcc_LBB184_56
ktcc_LBB184_63:
        test r15d, r15d
        mov r14d, 0
        cmovg r14d, r15d
        mov r13d, ebx
        imul r13d, dword[rbp - 64]
        xor r12d, r12d
ktcc_LBB184_64:
        cmp r14, r12
        je ktcc_LBB184_62
        cmp dword[tok], 185
        mov rax, qword[tokc+8]
        jne ktcc_LBB184_67
        movzx ecx, byte[rax + r12]
        jmp ktcc_LBB184_68
ktcc_LBB184_67:
        mov ecx, dword[rax + 4*r12]
ktcc_LBB184_68:
        movsxd r13, r13d
        mov rax, qword[rbp - 56]
        lea rdx, [rax + r13]
        mov rdi, qword[rbp - 96]
        mov rsi, qword[rbp - 80]
        xor r8d, r8d
        call init_putv
        inc r12
        add r13d, ebx
        jmp ktcc_LBB184_64
ktcc_LBB184_69:
        test r12d, r12d
        js ktcc_LBB184_73
        cmp r12d, r15d
        jg ktcc_LBB184_73
        mov r13, qword[rbp - 80]
        jmp ktcc_LBB184_76
ktcc_LBB184_72:
        xor r8d, r8d
        cmp r13, 1
        adc r8d, 1
        mov rdi, qword[rbp - 64]
        mov rsi, r13
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp init_putv
ktcc_LBB184_73:
        test r14d, r14d
        mov r13, qword[rbp - 80]
        jne ktcc_LBB184_75
        mov eax, r15d
        imul eax, ebx
        movsxd rdx, eax
        add rdx, qword[rbp - 56]
        mov rdi, qword[rbp - 96]
        mov rsi, r13
        xor ecx, ecx
        xor r8d, r8d
        call init_putv
ktcc_LBB184_75:
        inc r15d
ktcc_LBB184_76:
        cmp byte[rbp - 68], 0
        jne ktcc_LBB184_78
        push 125
        pop rdi
        call skip
ktcc_LBB184_78:
        test r14d, r14d
        jne ktcc_LBB184_82
        test r12d, r12d
        js ktcc_LBB184_82
        mov edx, r12d
        sub edx, r15d
        jle ktcc_LBB184_82
        imul r15d, ebx
        movsxd rax, r15d
        mov rsi, qword[rbp - 56]
        add rsi, rax
        imul edx, ebx
        mov rdi, r13
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp init_putz
ktcc_LBB184_82:
        test r12d, r12d
        jns ktcc_LBB184_14
        movsxd rax, r15d
        mov rcx, qword[rbp - 168]
        mov qword[rcx + 16], rax
        jmp ktcc_LBB184_14
ktcc_LBB184_84:
        xor r15d, r15d
        jmp ktcc_LBB184_93
ktcc_LBB184_85:
        lea rdi, [rbp - 120]
        lea rsi, [rbp - 160]
        call parse_btype
        test eax, eax
        je ktcc_LBB184_124
        lea rdi, [rbp - 120]
        lea rsi, [rbp - 160]
        lea rdx, [rbp - 100]
        push 1
        pop rcx
        call type_decl
        push 41
        pop rdi
        call skip
        jmp ktcc_LBB184_92
ktcc_LBB184_87:
        cmp dword[tok], 40
        jne ktcc_LBB184_89
        push 40
        pop rdi
        call unget_tok
        jmp ktcc_LBB184_91
ktcc_LBB184_89:
        lea rdi, [rbp - 120]
        lea rsi, [rbp - 160]
        call parse_btype
        test eax, eax
        je ktcc_LBB184_124
        lea rdi, [rbp - 120]
        lea rsi, [rbp - 160]
        lea rdx, [rbp - 100]
        push 1
        pop rcx
        call type_decl
        push 41
        pop rdi
        call skip
ktcc_LBB184_91:
        xor r15d, r15d
ktcc_LBB184_92:
        mov eax, dword[tok]
ktcc_LBB184_93:
        test r14d, r14d
        setne cl
        cmp eax, 123
        sete bl
        or bl, cl
        cmp bl, 1
        jne ktcc_LBB184_95
        push 123
        pop rdi
        call skip
ktcc_LBB184_95:
        mov byte[rbp - 72], bl
        xor bl, 1
        mov byte[rbp - 96], bl
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + 8]
        mov rcx, qword[rax + 40]
        lea rdx, [rbp - 160]
        mov qword[rdx], rcx
        mov eax, dword[rax + 16]
        mov dword[rbp - 68], eax
        mov dword[rbp - 100], eax
        xor ebx, ebx
ktcc_LBB184_96:
        cmp dword[tok], 125
        je ktcc_LBB184_113
        mov rdi, qword[rbp - 64]
        mov rsi, r13
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        lea r8, [rbp - 160]
        mov r12, rbx
        mov ebx, dword[rbp - 44]
        mov r9d, ebx
        call decl_designator
        mov r14, qword[rbp - 160]
        mov r13d, dword[r14 + 16]
        test ebx, ebx
        mov rbx, r12
        jne ktcc_LBB184_100
        mov edx, r13d
        sub edx, ebx
        jle ktcc_LBB184_100
        mov esi, ebx
        add rsi, qword[rbp - 56]
        mov rdi, qword[rbp - 80]
        call init_putz
ktcc_LBB184_100:
        lea rdi, [r14 + 24]
        lea rsi, [rbp - 132]
        call type_size
        add eax, r13d
        mov dword[rbp - 120], eax
        cmp eax, ebx
        cmovg ebx, eax
        mov r13, qword[rbp - 80]
        lea r12, [rbp - 128]
ktcc_LBB184_101:
        cmp qword[r14 + 40], 0
        je ktcc_LBB184_109
        and dword[rbp - 128], 0
        lea rdi, [r14 + 24]
        mov rsi, r12
        call type_size
        mov rcx, qword[r14 + 40]
        mov rdx, qword[rcx + 16]
        cmp rdx, qword[r14 + 16]
        jne ktcc_LBB184_110
        mov edx, dword[r14 + 24]
        mov esi, edx
        and esi, 15
        cmp esi, 7
        jne ktcc_LBB184_105
        test eax, eax
        je ktcc_LBB184_110
ktcc_LBB184_105:
        test dl, 64
        je ktcc_LBB184_108
        mov eax, dword[rcx + 24]
        test al, 64
        je ktcc_LBB184_108
        xor eax, edx
        test eax, 33030144
        jne ktcc_LBB184_110
ktcc_LBB184_108:
        mov r14, rcx
        jmp ktcc_LBB184_101
ktcc_LBB184_109:
        xor ecx, ecx
ktcc_LBB184_110:
        mov qword[rbp - 160], rcx
        test rcx, rcx
        sete al
        test byte[rbp - 96], al
        jne ktcc_LBB184_113
        cmp dword[tok], 125
        je ktcc_LBB184_113
        push 44
        pop rdi
        call skip
        jmp ktcc_LBB184_96
ktcc_LBB184_113:
        mov rax, rbx
        cmp dword[rbp - 44], 0
        mov bl, byte[rbp - 72]
        mov edx, dword[rbp - 68]
        jne ktcc_LBB184_116
        sub edx, eax
        jle ktcc_LBB184_116
        mov eax, eax
        mov rsi, qword[rbp - 56]
        add rsi, rax
        mov rdi, r13
        call init_putz
ktcc_LBB184_116:
        test bl, bl
        je ktcc_LBB184_118
        push 125
        pop rdi
        call skip
ktcc_LBB184_118:
        push 41
        pop rbx
ktcc_LBB184_119:
        sub r15d, 1
        jb ktcc_LBB184_14
        mov edi, ebx
        call skip
        jmp ktcc_LBB184_119
ktcc_LBB184_121:
        lea rdi, [ktcc_L_str_117]
ktcc_LBB184_123:
        xor eax, eax
        call tcc_error
ktcc_LBB184_122:
        lea rdi, [ktcc_L_str_115]
        jmp ktcc_LBB184_123
ktcc_LBB184_124:
        lea rdi, [ktcc_L_str_118]
        call expect
pointed_size:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov rdi, qword[rdi + 8]
        add rdi, 24
        lea rsi, [rbp - 4]
        call type_size
        add rsp, 16
        pop rbp
        ret
sym_push:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, edx
        mov r15, rsi
        mov ebx, edi
        lea rax, [local_stack]
        cmp qword[local_stack], 0
        lea rdi, [global_stack]
        cmovne rdi, rax
        mov edx, dword[rsi]
        movsxd rcx, ecx
        mov esi, ebx
        call sym_push2
        mov rcx, qword[r15 + 8]
        mov qword[rax + 32], rcx
        mov ecx, r14d
        mov qword[rax + 8], rcx
        bt ebx, 29
        jb ktcc_LBB186_3
        mov ecx, ebx
        and ecx, -1610612737
        cmp ecx, 268435455
        jg ktcc_LBB186_3
        mov rdx, qword[table_ident]
        add ecx, -256
        movsxd rcx, ecx
        mov rcx, qword[rdx + 8*rcx]
        xor edx, edx
        bt ebx, 30
        setae dl
        mov rsi, qword[rcx + 8*rdx + 24]
        mov qword[rax + 56], rsi
        mov qword[rcx + 8*rdx + 24], rax
ktcc_LBB186_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
weaken_symbol:
        or byte[rdi + 26], 1
        mov rax, qword[rdi + 16]
        test rax, rax
        jle ktcc_LBB187_2
        push rbp
        mov rbp, rsp
        mov rcx, qword[symtab_section]
        mov rcx, qword[rcx + 8]
        imul rax, rax, 24
        mov dl, byte[rcx + rax + 4]
        and dl, 15
        or dl, 32
        mov byte[rcx + rax + 4], dl
        pop rbp
ktcc_LBB187_2:
        ret
apply_visibility:
        mov ecx, dword[rdi + 24]
        mov edx, 1572864
        mov eax, dword[rsi]
        and eax, edx
        and edx, ecx
        je ktcc_LBB188_4
        test eax, eax
        je ktcc_LBB188_2
        cmp edx, eax
        cmovb eax, edx
        jmp ktcc_LBB188_4
ktcc_LBB188_2:
        mov eax, edx
ktcc_LBB188_4:
        and ecx, -1572865
        or ecx, eax
        mov dword[rdi + 24], ecx
        mov rcx, qword[rdi + 16]
        test rcx, rcx
        jle ktcc_LBB188_6
        push rbp
        mov rbp, rsp
        mov rdx, qword[symtab_section]
        mov rdx, qword[rdx + 8]
        shr eax, 19
        imul rcx, rcx, 24
        mov sil, byte[rdx + rcx + 5]
        and sil, -4
        or al, sil
        mov byte[rdx + rcx + 5], al
        pop rbp
ktcc_LBB188_6:
        ret
gen_vla_sp_save:
        push rbp
        mov rbp, rsp
        mov r8d, edi
        push 4
        pop rsi
        push 50
        pop rdx
        mov edi, 137
        xor ecx, ecx
        pop rbp
        jmp gen_modrm64
init_putv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        cmp r8d, 2
        je ktcc_LBB190_5
        cmp r8d, 1
        jne ktcc_LBB190_6
        mov r12b, byte[global_expr]
        mov byte[global_expr], 1
        call expr_const1
        mov byte[global_expr], r12b
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        and eax, 319
        cmp ax, 48
        je ktcc_LBB190_7
        lea rdi, [ktcc_L_str_120]
        jmp ktcc_LBB190_4
ktcc_LBB190_5:
        call expr_eq
        jmp ktcc_LBB190_7
ktcc_LBB190_6:
        mov edi, ecx
        call vpushi
ktcc_LBB190_7:
        movups xmm0, dqword[r15]
        movaps dqword[rbp - 48], xmm0
        and byte[rbp - 47], -9
        lea rdi, [rbp - 48]
        test r14, r14
        je ktcc_LBB190_12
        call gen_assign_cast
        mov r12d, dword[r15]
        lea rsi, [rbx + 16]
        mov eax, r12d
        cmp rsi, qword[r14 + 16]
        jbe ktcc_LBB190_10
        mov rdi, r14
        call section_realloc
        mov eax, dword[r15]
ktcc_LBB190_10:
        mov rdx, qword[vtop]
        test al, 64
        jne ktcc_LBB190_13
        xor r9d, r9d
        push -1
        pop r8
        xor eax, eax
        jmp ktcc_LBB190_14
ktcc_LBB190_12:
        mov esi, 306
        mov edx, ebx
        call vset
        call vswap
        call vstore
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp vpop
ktcc_LBB190_13:
        mov ecx, dword[rdx]
        mov eax, ecx
        shr eax, 19
        shr ecx, 25
        and ecx, 63
        push -1
        pop r8
        shl r8, cl
        and eax, 63
        not r8
        cmp ecx, 32
        setne r9b
ktcc_LBB190_14:
        mov ecx, r12d
        and ecx, 15
        mov rsi, qword[r14 + 8]
        mov edi, dword[rdx + 16]
        bt edi, 9
        jae ktcc_LBB190_18
        and r12d, 7
        dec r12d
        test ecx, ecx
        sete r10b
        cmp r12d, 2
        jb ktcc_LBB190_40
        cmp ecx, 12
        je ktcc_LBB190_40
        and r10b, r9b
        jne ktcc_LBB190_40
ktcc_LBB190_18:
        cmp ecx, 12
        je ktcc_LBB190_30
        cmp ecx, 2
        je ktcc_LBB190_35
        cmp ecx, 4
        je ktcc_LBB190_33
        cmp ecx, 9
        je ktcc_LBB190_26
        cmp ecx, 10
        je ktcc_LBB190_29
        cmp ecx, 11
        je ktcc_LBB190_27
        cmp ecx, 1
        jne ktcc_LBB190_31
        mov rdi, qword[rdx + 32]
        jmp ktcc_LBB190_28
ktcc_LBB190_26:
        movsd xmm0, qword[rdx + 32]
        movsd qword[rsi + rbx], xmm0
        jmp ktcc_LBB190_39
ktcc_LBB190_27:
        xor edi, edi
        cmp qword[rdx + 32], 0
        setne dil
        mov qword[rdx + 32], rdi
ktcc_LBB190_28:
        and edi, r8d
        mov ecx, eax
        shl rdi, cl
        or byte[rsi + rbx], dil
        jmp ktcc_LBB190_39
ktcc_LBB190_29:
        fld tbyte[rdx + 32]
        fstp tbyte[rsi + rbx]
        jmp ktcc_LBB190_39
ktcc_LBB190_30:
        and r8, qword[rdx + 32]
        mov ecx, eax
        shl r8, cl
        jmp ktcc_LBB190_34
ktcc_LBB190_31:
        and r8, qword[rdx + 32]
        mov ecx, eax
        shl r8, cl
        bt edi, 9
        jb ktcc_LBB190_36
        or dword[rsi + rbx], r8d
        jmp ktcc_LBB190_39
ktcc_LBB190_33:
        and r8, qword[rdx + 32]
        mov ecx, eax
        shl r8, cl
        bt edi, 9
        jb ktcc_LBB190_37
ktcc_LBB190_34:
        or qword[rsi + rbx], r8
        jmp ktcc_LBB190_39
ktcc_LBB190_35:
        and r8d, dword[rdx + 32]
        mov ecx, eax
        shl r8, cl
        or word[rsi + rbx], r8w
        jmp ktcc_LBB190_39
ktcc_LBB190_36:
        mov rsi, qword[rdx + 64]
        movsxd r8, r8d
        jmp ktcc_LBB190_38
ktcc_LBB190_37:
        mov rsi, qword[rdx + 64]
ktcc_LBB190_38:
        push 1
        pop rcx
        mov rdi, r14
        mov rdx, rbx
        call greloca
ktcc_LBB190_39:
        add qword[vtop], -80
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB190_40:
        lea rdi, [ktcc_L_str_121]
ktcc_LBB190_4:
        xor eax, eax
        call tcc_error
decl_designator:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 44], r9d
        mov qword[rbp - 56], r8
        mov qword[rbp - 64], rcx
        mov rbx, rdx
        mov qword[rbp - 72], rsi
        mov r12, rdi
        call is_label
        mov r14d, eax
        xor r13d, r13d
        mov dl, 1
        test eax, eax
        jne ktcc_LBB191_16
ktcc_LBB191_1:
        mov eax, dword[tok]
        cmp eax, 91
        jne ktcc_LBB191_14
        mov qword[rbp - 80], rbx
        test byte[r12], 32
        je ktcc_LBB191_42
        mov ebx, edx
        mov r13, qword[r12 + 8]
        call next
        call expr_const
        test eax, eax
        js ktcc_LBB191_41
        mov r14d, eax
        mov rax, qword[r13 + 16]
        test rax, rax
        sets cl
        mov edx, r14d
        cmp rax, rdx
        setg al
        or al, cl
        je ktcc_LBB191_41
        cmp dword[tok], 200
        jne ktcc_LBB191_9
        call next
        call expr_const
        test eax, eax
        js ktcc_LBB191_41
        mov r15d, eax
        mov rcx, qword[r13 + 16]
        test rcx, rcx
        setns al
        mov edx, r15d
        cmp rcx, rdx
        setle cl
        cmp r15d, r14d
        jb ktcc_LBB191_41
        and al, cl
        je ktcc_LBB191_10
        jmp ktcc_LBB191_41
ktcc_LBB191_9:
        mov r15d, r14d
ktcc_LBB191_10:
        push 93
        pop rdi
        call skip
        test bl, 1
        je ktcc_LBB191_12
        mov rax, qword[rbp - 64]
        mov dword[rax], r15d
ktcc_LBB191_12:
        mov r12, qword[r12 + 8]
        add r12, 24
        mov rdi, r12
        lea rsi, [rbp - 48]
        call type_size
        mov r13d, eax
        imul eax, r14d
        cdqe
        mov rbx, qword[rbp - 80]
        add rbx, rax
        xor edx, edx
        sub r15d, r14d
        je ktcc_LBB191_1
        inc r15d
        mov eax, dword[tok]
        jmp ktcc_LBB191_28
ktcc_LBB191_14:
        cmp eax, 46
        jne ktcc_LBB191_23
        mov r15, rbx
        mov ebx, edx
        call next
        mov r14d, dword[tok]
        call next
        mov edx, ebx
        mov rbx, r15
ktcc_LBB191_16:
        mov eax, dword[r12]
        and eax, 15
        cmp eax, 7
        jne ktcc_LBB191_43
        mov rax, qword[r12 + 8]
        or r14d, 536870912
ktcc_LBB191_18:
        mov rax, qword[rax + 40]
        test rax, rax
        je ktcc_LBB191_40
        cmp dword[rax], r14d
        jne ktcc_LBB191_18
        test dl, 1
        je ktcc_LBB191_22
        mov rcx, qword[rbp - 56]
        mov qword[rcx], rax
ktcc_LBB191_22:
        movups xmm0, dqword[rax + 24]
        lea rcx, [rbp - 96]
        movaps dqword[rcx], xmm0
        mov edx, 1689472
        and edx, dword[r12]
        or dword[rcx], edx
        add rbx, qword[rax + 16]
        xor edx, edx
        mov r12, rcx
        jmp ktcc_LBB191_1
ktcc_LBB191_23:
        test dl, 1
        je ktcc_LBB191_27
        test byte[r12], 32
        jne ktcc_LBB191_30
        mov rax, qword[rbp - 56]
        mov rax, qword[rax]
        test rax, rax
        je ktcc_LBB191_45
        movups xmm0, dqword[rax + 24]
        lea rcx, [rbp - 96]
        movaps dqword[rcx], xmm0
        mov edx, 1689472
        and edx, dword[r12]
        or dword[rcx], edx
        add rbx, qword[rax + 16]
        push 1
        pop r15
        mov r12, rcx
        jmp ktcc_LBB191_31
ktcc_LBB191_27:
        push 1
        pop r15
ktcc_LBB191_28:
        cmp eax, 61
        jne ktcc_LBB191_31
        call next
        jmp ktcc_LBB191_31
ktcc_LBB191_30:
        mov rax, qword[rbp - 64]
        mov r14d, dword[rax]
        mov r12, qword[r12 + 8]
        add r12, 24
        lea rsi, [rbp - 48]
        mov rdi, r12
        call type_size
        imul eax, r14d
        cdqe
        add rbx, rax
        push 1
        pop r15
ktcc_LBB191_31:
        mov rdi, r12
        mov r14, qword[rbp - 72]
        mov rsi, r14
        mov rdx, rbx
        xor ecx, ecx
        mov r12d, dword[rbp - 44]
        mov r8d, r12d
        call decl_initializer
        test r12d, r12d
        jne ktcc_LBB191_39
        cmp r15d, 2
        jl ktcc_LBB191_39
        test r14, r14
        je ktcc_LBB191_44
        mov eax, r15d
        imul eax, r13d
        movsxd rsi, eax
        add rsi, rbx
        cmp rsi, qword[r14 + 16]
        jbe ktcc_LBB191_36
        mov rdi, r14
        call section_realloc
ktcc_LBB191_36:
        mov rax, qword[r14 + 8]
        lea r14, [rax + rbx]
        movsxd r12, r13d
        add rbx, r12
        add rbx, rax
        push 1
        pop r13
ktcc_LBB191_37:
        cmp r13d, r15d
        jge ktcc_LBB191_39
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r12
        call memcpy
        inc r13d
        add rbx, r12
        jmp ktcc_LBB191_37
ktcc_LBB191_39:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB191_40:
        lea rdi, [ktcc_L_str_153]
        call expect
ktcc_LBB191_41:
        lea rdi, [ktcc_L_str_151]
        call expect
ktcc_LBB191_42:
        lea rdi, [ktcc_L_str_150]
        call expect
ktcc_LBB191_43:
        lea rdi, [ktcc_L_str_152]
        call expect
ktcc_LBB191_44:
        lea rdi, [ktcc_L_str_156]
        jmp ktcc_LBB191_46
ktcc_LBB191_45:
        lea rdi, [ktcc_L_str_155]
ktcc_LBB191_46:
        xor eax, eax
        call tcc_error
init_putz:
        test rdi, rdi
        je ktcc_LBB192_2
        ret
ktcc_LBB192_2:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edx
        mov r14, rsi
        mov edi, 383
        call vpush_global_sym
        push 50
        pop rdi
        mov esi, r14d
        call vseti
        xor edi, edi
        call vpushi
        movsxd rdi, ebx
        call vpushs
        push 3
        pop rdi
        pop rbx
        pop r14
        pop rbp
        jmp gfunc_call
unget_tok:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        push 48
        pop rdi
        call tcc_malloc
        mov r14, rax
        xorps xmm0, xmm0
        movups dqword[rax], xmm0
        or dword[rax + 16], -1
        mov esi, dword[tok]
        lea rdx, [tokc]
        mov rdi, rax
        call tok_str_add2
        mov rdi, r14
        xor esi, esi
        call tok_str_add
        mov byte[r14 + 40], 1
        mov rax, qword[macro_stack]
        mov qword[r14 + 24], rax
        mov rax, qword[macro_ptr]
        mov qword[r14 + 32], rax
        mov rax, qword[r14]
        mov qword[macro_ptr], rax
        mov qword[macro_stack], r14
        mov dword[tok], ebx
        pop rbx
        pop r14
        pop rbp
        ret
gen_modrm64:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14, rcx
        mov r15d, edx
        mov r12d, esi
        mov ecx, edi
        xor r13d, r13d
        test r12b, 32
        je ktcc_LBB194_2
        xor r13d, r13d
        test byte[r14 + 25], 1
        sete r13b
ktcc_LBB194_2:
        push 1
        pop rdi
        mov esi, r15d
        mov edx, r12d
        call orex
        mov edi, r12d
        mov esi, r15d
        mov rdx, r14
        mov ecx, ebx
        mov r8d, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gen_modrm_impl
gen_modrm_impl:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        shl edi, 3
        and edi, 56
        mov eax, esi
        and eax, 63
        cmp eax, 50
        je ktcc_LBB195_4
        mov r14d, esi
        cmp eax, 48
        jne ktcc_LBB195_7
        mov r12d, r8d
        mov r15, rdx
        or edi, 5
        call o
        mov edi, r14d
        mov rsi, r15
        mov edx, ebx
        test r12d, r12d
        je ktcc_LBB195_3
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp gen_gotpcrel
ktcc_LBB195_4:
        movsx eax, bl
        cmp eax, ebx
        jne ktcc_LBB195_6
        or edi, 69
        call o
        mov edi, ebx
        jmp ktcc_LBB195_9
ktcc_LBB195_7:
        and r14d, 7
        or edi, r14d
        cmp eax, 32
        jb ktcc_LBB195_9
        test ebx, ebx
        je ktcc_LBB195_9
        or edi, 128
        call g
        mov edi, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp gen_le32
ktcc_LBB195_9:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp g
ktcc_LBB195_6:
        or edi, 133
        mov esi, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp oad
ktcc_LBB195_3:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp gen_addrpc32
gen_gotpcrel:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edx
        mov r14d, edi
        mov rdi, qword[cur_text_section]
        movsxd rdx, dword[ind]
        push 9
        pop rcx
        call greloc
        mov rax, qword[cur_text_section]
        mov rax, qword[rax + 96]
        mov rcx, qword[rax]
        mov rax, qword[rax + 8]
        mov qword[rax + rcx - 8], -4
        xor edi, edi
        call gen_le32
        test ebx, ebx
        je ktcc_LBB196_1
        push 1
        pop rdi
        mov esi, r14d
        xor edx, edx
        mov ecx, 129
        call orex
        and r14d, 7
        or r14d, 192
        mov edi, r14d
        call o
        mov edi, ebx
        pop rbx
        pop r14
        pop rbp
        jmp gen_le32
ktcc_LBB196_1:
        pop rbx
        pop r14
        pop rbp
        ret
gen_addrpc32:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edx
        bt edi, 9
        jae ktcc_LBB197_2
        mov rdi, qword[cur_text_section]
        movsxd rdx, dword[ind]
        push 2
        pop rcx
        call greloc
ktcc_LBB197_2:
        add ebx, -4
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp gen_le32
oad:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        call o
        mov eax, dword[ind]
        lea r14d, [rax + 4]
        movsxd rsi, r14d
        mov rdi, qword[cur_text_section]
        cmp qword[rdi + 16], rsi
        jae ktcc_LBB198_2
        call section_realloc
        mov rdi, qword[cur_text_section]
        mov eax, dword[ind]
ktcc_LBB198_2:
        mov rcx, qword[rdi + 8]
        cdqe
        mov dword[rcx + rax], ebx
        mov dword[ind], r14d
        pop rbx
        pop r14
        pop rbp
        ret
gen_le32:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call g
        mov edi, ebx
        sar edi, 8
        call g
        mov edi, ebx
        sar edi, 16
        call g
        sar ebx, 24
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp g
greloc:
        push rbp
        mov rbp, rsp
        xor r8d, r8d
        pop rbp
        jmp greloca
greloca:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, r8
        mov r14d, ecx
        mov r15, rdx
        mov r12, rdi
        test rsi, rsi
        je ktcc_LBB201_1
        mov r13, rsi
        mov r8, qword[rsi + 16]
        test r8, r8
        jne ktcc_LBB201_4
        mov rdi, r13
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call put_extern_sym
        mov r8, qword[r13 + 16]
        jmp ktcc_LBB201_4
ktcc_LBB201_1:
        xor r8d, r8d
ktcc_LBB201_4:
        mov rdi, qword[symtab_section]
        mov rsi, r12
        mov rdx, r15
        mov ecx, r14d
        mov r9, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp put_elf_reloca
put_elf_reloca:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov qword[rbp - 48], r9
        mov r14d, r8d
        mov r15d, ecx
        mov r12, rdx
        mov rbx, rdi
        mov rdi, qword[rsi + 96]
        test rdi, rdi
        jne ktcc_LBB202_2
        mov r13, rsi
        lea rcx, [rsi + 120]
        lea rdx, [ktcc_L_str_119]
        lea rdi, [rbp - 304]
        mov esi, 256
        xor eax, eax
        call snprintf
        mov rdi, qword[tcc_state]
        mov ecx, dword[rbx + 36]
        push 4
        pop rdx
        lea rsi, [rbp - 304]
        call new_section
        mov rdi, rax
        mov dword[rax + 48], 24
        mov qword[rax + 88], rbx
        mov eax, dword[r13 + 28]
        mov dword[rdi + 40], eax
        mov qword[r13 + 96], rdi
ktcc_LBB202_2:
        push 24
        pop rsi
        call section_ptr_add
        mov qword[rax], r12
        shl r14, 32
        mov ecx, r15d
        or rcx, r14
        mov qword[rax + 8], rcx
        mov rcx, qword[rbp - 48]
        mov qword[rax + 16], rcx
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
new_section:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, ecx
        mov r12d, edx
        mov r13, rsi
        mov rbx, rdi
        mov rdi, rsi
        call strlen
        lea rdi, [rax + 128]
        call tcc_mallocz
        mov r14, rax
        lea rdi, [rax + 120]
        mov rsi, r13
        call strcpy
        mov dword[r14 + 32], r12d
        mov dword[r14 + 36], r15d
        push 4
        pop rax
        lea ecx, [r12 - 4]
        cmp ecx, 3
        jb ktcc_LBB203_6
        cmp r12d, 2
        je ktcc_LBB203_6
        cmp r12d, 3
        jne ktcc_LBB203_4
        push 1
        jmp ktcc_LBB203_5
ktcc_LBB203_4:
        push 8
ktcc_LBB203_5:
        pop rax
ktcc_LBB203_6:
        mov dword[r14 + 44], eax
        test r15d, r15d
        js ktcc_LBB203_8
        lea rsi, [rbx + 2984]
        mov eax, dword[rbx + 2984]
        mov dword[r14 + 28], eax
        add rbx, 2976
        mov rdi, rbx
        jmp ktcc_LBB203_9
ktcc_LBB203_8:
        lea rdi, [rbx + 2992]
        add rbx, 3000
        mov rsi, rbx
ktcc_LBB203_9:
        mov rdx, r14
        call dynarray_add
        mov rax, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gen_assign_cast:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 552
        mov r14, qword[vtop]
        mov eax, dword[rdi]
        mov r15d, eax
        and r15d, 15
        mov r13d, dword[r14]
        mov r12d, r13d
        and r12d, 15
        cmp r12d, 3
        setne cl
        cmp r15d, 3
        sete dl
        xor dl, cl
        je ktcc_LBB204_30
        mov rbx, rdi
        bt eax, 11
        jae ktcc_LBB204_3
        lea rdi, [ktcc_L_str_123]
        xor eax, eax
        call tcc_warning
ktcc_LBB204_3:
        cmp r15d, 3
        jb ktcc_LBB204_26
        cmp r15d, 12
        je ktcc_LBB204_26
        cmp r15d, 7
        je ktcc_LBB204_28
        cmp r15d, 4
        jne ktcc_LBB204_25
        mov rdi, qword[vtop]
        call is_null_pointer
        test eax, eax
        jne ktcc_LBB204_25
        cmp r12d, 12
        ja ktcc_LBB204_11
        mov eax, 4103
        bt eax, r12d
        jae ktcc_LBB204_11
        lea rdi, [ktcc_L_str_124]
        jmp ktcc_LBB204_24
ktcc_LBB204_26:
        and r13d, 13
        cmp r13d, 4
        jne ktcc_LBB204_25
        lea rdi, [ktcc_L_str_127]
ktcc_LBB204_24:
        xor eax, eax
        call tcc_warning
        jmp ktcc_LBB204_25
ktcc_LBB204_28:
        movups xmm0, dqword[rbx]
        lea rdi, [rbp - 80]
        movaps dqword[rdi], xmm0
        movups xmm0, dqword[r14]
        lea rsi, [rbp - 64]
        and byte[rdi + 1], -25
        movaps dqword[rsi], xmm0
        and byte[rsi + 1], -25
        call is_compatible_types
        test eax, eax
        je ktcc_LBB204_29
ktcc_LBB204_25:
        mov rdi, rbx
        add rsp, 552
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gen_cast
ktcc_LBB204_11:
        mov r15, qword[rbx + 8]
        add r15, 24
        cmp r12d, 4
        je ktcc_LBB204_16
        cmp r12d, 6
        jne ktcc_LBB204_29
        mov eax, dword[r15]
        and eax, 15
        cmp eax, 3
        je ktcc_LBB204_25
        mov rdi, r15
        mov rsi, r14
        call is_compatible_types
        test eax, eax
        jne ktcc_LBB204_25
        lea rdi, [ktcc_L_str_125]
        jmp ktcc_LBB204_24
ktcc_LBB204_16:
        mov r14, qword[r14 + 8]
        add r14, 24
        mov r12d, dword[r15]
        mov eax, r12d
        and eax, 15
        cmp eax, 3
        je ktcc_LBB204_20
        mov eax, dword[r14]
        and eax, 15
        cmp eax, 3
        je ktcc_LBB204_20
        movups xmm0, dqword[r15]
        lea rdi, [rbp - 80]
        movaps dqword[rdi], xmm0
        movups xmm0, dqword[r14]
        lea rsi, [rbp - 64]
        mov eax, -14353
        and dword[rdi], eax
        movaps dqword[rsi], xmm0
        and dword[rsi], eax
        call is_compatible_types
        test eax, eax
        jne ktcc_LBB204_20
        lea rdi, [ktcc_L_str_125]
        xor eax, eax
        call tcc_warning
        mov r12d, dword[r15]
ktcc_LBB204_20:
        bt r12d, 11
        lea rdi, [ktcc_L_str_126]
        jb ktcc_LBB204_22
        test byte[r14 + 1], 8
        jne ktcc_LBB204_24
ktcc_LBB204_22:
        bt r12d, 12
        jb ktcc_LBB204_25
        test byte[r14 + 1], 16
        jne ktcc_LBB204_24
        jmp ktcc_LBB204_25
ktcc_LBB204_30:
        lea rdi, [ktcc_L_str_122]
        xor eax, eax
        call tcc_error
ktcc_LBB204_29:
        lea r15, [rbp - 592]
        mov rdi, r15
        mov rsi, r14
        xor edx, edx
        call type_to_str
        lea r14, [rbp - 336]
        mov rdi, r14
        mov rsi, rbx
        xor edx, edx
        call type_to_str
        lea rdi, [ktcc_L_str_128]
        mov rsi, r15
        mov rdx, r14
        xor eax, eax
        call tcc_error
type_to_str:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov r14, rdx
        mov r15, rsi
        mov rbx, rdi
        mov r12d, dword[rsi]
        mov byte[rdi], 0
        bt r12d, 11
        jae ktcc_LBB205_2
        lea rdx, [ktcc_L_str_129]
        mov rdi, rbx
        mov esi, 256
        call pstrcat
ktcc_LBB205_2:
        bt r12d, 12
        jae ktcc_LBB205_4
        lea rdx, [ktcc_L_str_130]
        mov rdi, rbx
        mov esi, 256
        call pstrcat
ktcc_LBB205_4:
        mov r13d, r12d
        and r13d, 15
        mov eax, r12d
        not eax
        test ax, 8208
        jne ktcc_LBB205_6
        lea rdx, [ktcc_L_str_131]
        jmp ktcc_LBB205_8
ktcc_LBB205_6:
        bt r12d, 13
        jae ktcc_LBB205_9
        lea rdx, [ktcc_L_str_132]
ktcc_LBB205_8:
        mov rdi, rbx
        mov esi, 256
        call pstrcat
ktcc_LBB205_9:
        test r13d, r13d
        je ktcc_LBB205_45
        cmp r13d, 1
        je ktcc_LBB205_29
        cmp r13d, 2
        je ktcc_LBB205_50
        cmp r13d, 3
        je ktcc_LBB205_49
        cmp r13d, 4
        je ktcc_LBB205_37
        cmp r13d, 5
        je ktcc_LBB205_31
        cmp r13d, 6
        je ktcc_LBB205_24
        cmp r13d, 7
        je ktcc_LBB205_30
        cmp r13d, 8
        je ktcc_LBB205_48
        cmp r13d, 9
        je ktcc_LBB205_46
        cmp r13d, 10
        je ktcc_LBB205_36
        cmp r13d, 13
        je ktcc_LBB205_35
        cmp r13d, 12
        je ktcc_LBB205_47
        cmp r13d, 11
        jne ktcc_LBB205_52
        lea rdx, [ktcc_L_str_134]
        jmp ktcc_LBB205_51
ktcc_LBB205_24:
        mov r15, qword[r15 + 8]
        lea rsi, [r15 + 24]
        mov rdi, rbx
        mov rdx, r14
        call type_to_str
        lea rdx, [ktcc_L_str_70]
        mov rdi, rbx
        mov esi, 256
        call pstrcat
        mov r12, qword[r15 + 40]
        lea r14, [rbp - 304]
        lea r15, [ktcc_L_str_146]
ktcc_LBB205_25:
        test r12, r12
        je ktcc_LBB205_28
        lea rsi, [r12 + 24]
        mov rdi, r14
        xor edx, edx
        call type_to_str
        mov rdi, rbx
        mov esi, 256
        mov rdx, r14
        call pstrcat
        mov r12, qword[r12 + 40]
        test r12, r12
        je ktcc_LBB205_25
        mov rdi, rbx
        mov esi, 256
        mov rdx, r15
        call pstrcat
        jmp ktcc_LBB205_25
ktcc_LBB205_28:
        lea rdx, [ktcc_L_str_73]
        mov rdi, rbx
        mov esi, 256
        call pstrcat
        jmp ktcc_LBB205_56
ktcc_LBB205_29:
        lea rdx, [ktcc_L_str_135]
        jmp ktcc_LBB205_51
ktcc_LBB205_30:
        lea rdx, [ktcc_L_str_143]
        jmp ktcc_LBB205_32
ktcc_LBB205_31:
        lea rdx, [ktcc_L_str_144]
ktcc_LBB205_32:
        mov rdi, rbx
        mov esi, 256
        call pstrcat
        mov rax, qword[r15 + 8]
        mov edi, -1073741825
        and edi, dword[rax]
        cmp edi, 268435455
        jle ktcc_LBB205_34
        lea rdx, [ktcc_L_str_145]
        jmp ktcc_LBB205_51
ktcc_LBB205_34:
        xor esi, esi
        call get_tok_str
        mov rdx, rax
        jmp ktcc_LBB205_51
ktcc_LBB205_35:
        lea rdx, [ktcc_L_str_138]
        jmp ktcc_LBB205_51
ktcc_LBB205_36:
        lea rdx, [ktcc_L_str_142]
        jmp ktcc_LBB205_51
ktcc_LBB205_37:
        mov r15, qword[r15 + 8]
        test r12b, 32
        jne ktcc_LBB205_54
        lea rdx, [ktcc_L_str_148]
        lea rdi, [rbp - 304]
        mov esi, 256
        call pstrcpy
        bt r12d, 11
        jae ktcc_LBB205_40
        lea rdx, [ktcc_L_str_129]
        lea rdi, [rbp - 304]
        mov esi, 256
        call pstrcat
ktcc_LBB205_40:
        bt r12d, 12
        jae ktcc_LBB205_42
        lea rdx, [ktcc_L_str_130]
        lea rdi, [rbp - 304]
        mov esi, 256
        call pstrcat
ktcc_LBB205_42:
        test r14, r14
        je ktcc_LBB205_44
        lea rdi, [rbp - 304]
        mov esi, 256
        mov rdx, r14
        call pstrcat
ktcc_LBB205_44:
        add r15, 24
        lea rdx, [rbp - 304]
        mov rdi, rbx
        mov rsi, r15
        jmp ktcc_LBB205_55
ktcc_LBB205_45:
        lea rdx, [ktcc_L_str_137]
        jmp ktcc_LBB205_51
ktcc_LBB205_46:
        lea rdx, [ktcc_L_str_141]
        jmp ktcc_LBB205_51
ktcc_LBB205_47:
        lea rdx, [ktcc_L_str_139]
        jmp ktcc_LBB205_51
ktcc_LBB205_48:
        lea rdx, [ktcc_L_str_140]
        jmp ktcc_LBB205_51
ktcc_LBB205_49:
        lea rdx, [ktcc_L_str_133]
        jmp ktcc_LBB205_51
ktcc_LBB205_50:
        lea rdx, [ktcc_L_str_136]
ktcc_LBB205_51:
        mov rdi, rbx
        mov esi, 256
        call pstrcat
ktcc_LBB205_52:
        test r14, r14
        je ktcc_LBB205_56
        lea rdx, [ktcc_L_str_149]
        mov rdi, rbx
        mov esi, 256
        call pstrcat
        mov rdi, rbx
        mov esi, 256
        mov rdx, r14
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp pstrcat
ktcc_LBB205_54:
        test r14, r14
        lea rcx, [ktcc_L_str_16]
        cmovne rcx, r14
        mov r8, qword[r15 + 16]
        lea rdx, [ktcc_L_str_147]
        lea r14, [rbp - 304]
        mov esi, 256
        mov rdi, r14
        xor eax, eax
        call snprintf
        add r15, 24
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r14
ktcc_LBB205_55:
        call type_to_str
ktcc_LBB205_56:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
is_label:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[tok]
        cmp ebx, 313
        jl ktcc_LBB206_4
        call next
        cmp dword[tok], 58
        jne ktcc_LBB206_3
        call next
        jmp ktcc_LBB206_5
ktcc_LBB206_3:
        mov edi, ebx
        call unget_tok
ktcc_LBB206_4:
        xor ebx, ebx
ktcc_LBB206_5:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
vpush_global_sym:
        push rbp
        mov rbp, rsp
        call external_global_sym
        lea rdi, [func_old_type]
        mov rsi, rax
        pop rbp
        jmp vpushsym
struct_decl:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov r13d, edx
        mov r12, rsi
        mov r15, rdi
        mov eax, dword[tok]
        mov dword[rbp - 44], eax
        call next
        mov ebx, dword[tok]
        mov eax, ebx
        and eax, -2
        cmp eax, 302
        jne ktcc_LBB208_2
        mov rdi, r12
        call parse_attribute
        call next
        mov ebx, dword[tok]
ktcc_LBB208_2:
        cmp ebx, 123
        jne ktcc_LBB208_4
        mov ecx, dword[anon_sym]
        lea eax, [rcx + 1]
        mov dword[anon_sym], eax
        jmp ktcc_LBB208_11
ktcc_LBB208_4:
        call next
        cmp ebx, 255
        jle ktcc_LBB208_85
        mov ecx, -256
        mov r14, rbx
        lea eax, [rbx + rcx]
        add ecx, dword[tok_ident]
        cmp eax, ecx
        jae ktcc_LBB208_10
        mov rcx, qword[table_ident]
        mov eax, eax
        mov rax, qword[rcx + 8*rax]
        mov rbx, qword[rax + 24]
        test rbx, rbx
        je ktcc_LBB208_10
        mov eax, dword[rbp - 44]
        cmp dword[rbx + 24], eax
        je ktcc_LBB208_12
        lea rdi, [ktcc_L_str_160]
        jmp ktcc_LBB208_9
ktcc_LBB208_10:
        mov rcx, r14
ktcc_LBB208_11:
        lea rsi, [rbp - 64]
        mov eax, dword[rbp - 44]
        mov dword[rsi], eax
        and qword[rsi + 8], 0
        mov r14, rcx
        mov edi, ecx
        or edi, 1073741824
        push -1
        pop rcx
        xor edx, edx
        call sym_push
        mov rbx, rax
        and qword[rax + 8], 0
ktcc_LBB208_12:
        mov dword[r15], r13d
        mov qword[r15 + 8], rbx
        cmp dword[tok], 123
        jne ktcc_LBB208_74
        call next
        cmp qword[rbx + 16], -1
        jne ktcc_LBB208_86
        cmp dword[rbp - 44], 300
        jne ktcc_LBB208_24
        mov r13, rbx
        xor r15d, r15d
        mov r12d, dword[tok]
        lea rbx, [int_type]
        push 48
        pop r14
ktcc_LBB208_16:
        cmp r12d, 312
        jle ktcc_LBB208_82
        mov edi, r12d
        call sym_find
        test rax, rax
        je ktcc_LBB208_19
        cmp qword[local_stack], 0
        je ktcc_LBB208_84
ktcc_LBB208_19:
        call next
        cmp dword[tok], 61
        jne ktcc_LBB208_21
        call next
        call expr_const
        mov r15d, eax
ktcc_LBB208_21:
        mov edi, r12d
        mov rsi, rbx
        mov edx, r14d
        mov ecx, r15d
        call sym_push
        or byte[rax + 25], 1
        cmp dword[tok], 44
        jne ktcc_LBB208_23
        call next
        inc r15d
        mov r12d, dword[tok]
        cmp r12d, 125
        jne ktcc_LBB208_16
ktcc_LBB208_23:
        lea rdi, [int_type]
        lea rsi, [rbp - 48]
        call type_size
        cdqe
        mov qword[r13 + 16], rax
        push 125
        pop rdi
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp skip
ktcc_LBB208_24:
        mov r15, r14
        mov qword[rbp - 112], rbx
        lea r13, [rbx + 40]
        push 1
        pop rax
        mov dword[rbp - 80], 0
        mov qword[rbp - 104], 0
        xor r12d, r12d
        mov qword[rbp - 72], 0
        xor r14d, r14d
        mov qword[rbp - 96], rax
ktcc_LBB208_25:
        cmp dword[tok], 125
        je ktcc_LBB208_73
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 152]
        call parse_btype
ktcc_LBB208_27:
        cmp dword[rbp - 80], 0
        jne ktcc_LBB208_75
        mov dword[rbp - 76], r14d
        and dword[rbp - 84], 0
        movups xmm0, dqword[rbp - 128]
        movaps dqword[rbp - 64], xmm0
        xor ebx, ebx
        cmp dword[tok], 58
        mov r14d, 0
        je ktcc_LBB208_41
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 152]
        lea rdx, [rbp - 84]
        push 3
        pop rcx
        call type_decl
        mov ebx, dword[rbp - 84]
        test ebx, ebx
        jne ktcc_LBB208_33
        mov eax, dword[rbp - 64]
        and eax, 15
        cmp eax, 7
        jne ktcc_LBB208_82
        mov rax, qword[rbp - 120]
        mov eax, dword[rax]
        mov ecx, eax
        shr ecx, 29
        and ecx, 1
        and eax, -1610612737
        cmp eax, 268435456
        setge al
        or al, cl
        jne ktcc_LBB208_33
        mov rax, qword[tcc_state]
        cmp dword[rax + 72], 0
        je ktcc_LBB208_82
ktcc_LBB208_33:
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 48]
        call type_size
        test eax, eax
        js ktcc_LBB208_35
        xor r14d, r14d
        mov eax, dword[rbp - 64]
        jmp ktcc_LBB208_38
ktcc_LBB208_35:
        cmp dword[rbp - 44], 296
        jne ktcc_LBB208_80
        mov eax, dword[rbp - 64]
        test al, 32
        je ktcc_LBB208_80
        push 1
        pop r14
        cmp dword[rbp - 72], 0
        je ktcc_LBB208_80
ktcc_LBB208_38:
        mov ecx, eax
        and ecx, 15
        cmp ecx, 6
        je ktcc_LBB208_79
        and eax, 1920
        jne ktcc_LBB208_79
        cmp dword[tok], 58
        push -1
        pop rax
        mov r15d, eax
        jne ktcc_LBB208_43
ktcc_LBB208_41:
        call next
        call expr_const
        test eax, eax
        js ktcc_LBB208_77
        mov r15d, eax
        test ebx, ebx
        sete al
        test r15d, r15d
        setne cl
        or cl, al
        je ktcc_LBB208_76
ktcc_LBB208_43:
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 48]
        call type_size
        mov edx, dword[rbp - 152]
        mov ecx, edx
        shr ecx, 3
        and ecx, 31
        je ktcc_LBB208_45
        mov edx, dword[rbp - 48]
        cmp edx, ecx
        cmovg ecx, edx
        jmp ktcc_LBB208_47
ktcc_LBB208_45:
        bt edx, 8
        push 1
        pop rcx
        jb ktcc_LBB208_47
        mov rcx, qword[tcc_state]
        mov rcx, qword[rcx + 2936]
        mov edx, dword[rcx]
        mov esi, dword[rbp - 48]
        cmp esi, edx
        mov ecx, edx
        cmovl ecx, esi
        test edx, edx
        cmove ecx, esi
ktcc_LBB208_47:
        mov dword[rbp - 80], r14d
        mov dword[rbp - 48], ecx
        mov dl, 1
        test r15d, r15d
        js ktcc_LBB208_53
        mov esi, dword[rbp - 64]
        mov r14d, esi
        and r14d, 15
        cmp r14d, 12
        ja ktcc_LBB208_83
        mov edi, 6183
        bt edi, r14d
        jae ktcc_LBB208_83
        lea edi, [8*rax]
        cmp r15d, edi
        jg ktcc_LBB208_78
        sete r8b
        test r15d, r15d
        sete r9b
        or r9b, r8b
        je ktcc_LBB208_54
        mov qword[rbp - 104], 0
        jmp ktcc_LBB208_55
ktcc_LBB208_53:
        mov qword[rbp - 104], 0
        mov r14d, dword[rbp - 76]
        jmp ktcc_LBB208_55
ktcc_LBB208_54:
        mov r9, qword[rbp - 104]
        lea edx, [r15 + r9]
        cmp dword[rbp - 44], 297
        mov r8d, 0
        cmove r9d, r8d
        cmp r14d, dword[rbp - 76]
        cmovne r9d, r8d
        cmp edx, edi
        cmovg r9d, r8d
        mov edx, r9d
        shl edx, 19
        lea edi, [r9 + r15]
        shl r15d, 25
        or r15d, esi
        or r15d, edx
        or r15d, 64
        mov dword[rbp - 64], r15d
        test r9d, r9d
        sete dl
        mov esi, edi
        mov qword[rbp - 104], rsi
ktcc_LBB208_55:
        mov r15, rbx
        test r15d, r15d
        je ktcc_LBB208_57
        test dl, dl
        jne ktcc_LBB208_58
        jmp ktcc_LBB208_62
ktcc_LBB208_57:
        mov esi, dword[rbp - 64]
        mov edi, esi
        and edi, 15
        cmp edi, 7
        sete dil
        test dil, dl
        je ktcc_LBB208_64
ktcc_LBB208_58:
        cmp dword[rbp - 44], 296
        jne ktcc_LBB208_60
        mov rdx, qword[rbp - 72]
        add edx, ecx
        dec edx
        mov r12d, ecx
        neg r12d
        and r12d, edx
        test eax, eax
        mov edx, 0
        cmovle eax, edx
        add eax, r12d
        mov qword[rbp - 72], rax
        jmp ktcc_LBB208_61
ktcc_LBB208_60:
        mov rdx, qword[rbp - 72]
        cmp eax, edx
        cmovg edx, eax
        mov qword[rbp - 72], rdx
        xor r12d, r12d
ktcc_LBB208_61:
        mov rax, qword[rbp - 96]
        cmp ecx, eax
        cmovg eax, ecx
        test r15d, r15d
        mov qword[rbp - 96], rax
        je ktcc_LBB208_63
ktcc_LBB208_62:
        mov edi, r15d
        or edi, 536870912
        lea rsi, [rbp - 64]
        xor edx, edx
        mov ecx, r12d
        call sym_push
        mov qword[r13], rax
        add rax, 40
        mov r13, rax
        jmp ktcc_LBB208_69
ktcc_LBB208_63:
        mov esi, dword[rbp - 64]
ktcc_LBB208_64:
        and esi, 15
        cmp esi, 7
        jne ktcc_LBB208_69
        mov r15, qword[rbp - 56]
ktcc_LBB208_66:
        mov r15, qword[r15 + 40]
        test r15, r15
        je ktcc_LBB208_68
        mov edi, dword[r15]
        lea rsi, [r15 + 24]
        mov ecx, dword[r15 + 16]
        add ecx, r12d
        xor edx, edx
        call sym_push
        mov qword[r13], rax
        add rax, 40
        mov r13, rax
        jmp ktcc_LBB208_66
ktcc_LBB208_68:
        mov r15, rbx
ktcc_LBB208_69:
        mov eax, dword[tok]
        cmp eax, -1
        je ktcc_LBB208_72
        cmp eax, 59
        je ktcc_LBB208_72
        push 44
        pop rdi
        call skip
        jmp ktcc_LBB208_27
ktcc_LBB208_72:
        push 59
        pop rdi
        call skip
        jmp ktcc_LBB208_25
ktcc_LBB208_73:
        push 125
        pop rdi
        call skip
        mov rdx, qword[rbp - 96]
        mov rax, qword[rbp - 72]
        add eax, edx
        dec eax
        mov ecx, edx
        neg edx
        and edx, eax
        movsxd rax, edx
        mov rdx, qword[rbp - 112]
        mov qword[rdx + 16], rax
        mov qword[rdx + 8], rcx
ktcc_LBB208_74:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB208_75:
        mov edi, r15d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_163]
        jmp ktcc_LBB208_81
ktcc_LBB208_76:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_167]
        jmp ktcc_LBB208_81
ktcc_LBB208_77:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_166]
        jmp ktcc_LBB208_81
ktcc_LBB208_78:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_169]
        jmp ktcc_LBB208_81
ktcc_LBB208_79:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_165]
        jmp ktcc_LBB208_81
ktcc_LBB208_80:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_164]
ktcc_LBB208_81:
        mov rsi, rax
        xor eax, eax
        call tcc_error
ktcc_LBB208_82:
        lea rdi, [ktcc_L_str_105]
        call expect
ktcc_LBB208_83:
        lea rdi, [ktcc_L_str_168]
ktcc_LBB208_9:
        xor eax, eax
        call tcc_error
ktcc_LBB208_84:
        mov edi, r12d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_162]
        jmp ktcc_LBB208_81
ktcc_LBB208_85:
        lea rdi, [ktcc_L_str_159]
        call expect
ktcc_LBB208_86:
        lea rdi, [ktcc_L_str_161]
        jmp ktcc_LBB208_9
parse_btype_qualify:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
ktcc_LBB209_1:
        mov eax, dword[r14]
        test al, 32
        je ktcc_LBB209_3
        mov rsi, qword[r14 + 8]
        mov ecx, dword[rsi + 16]
        add rsi, 24
        mov edi, 536870912
        xor edx, edx
        call sym_push
        mov qword[r14 + 8], rax
        add rax, 24
        mov r14, rax
        jmp ktcc_LBB209_1
ktcc_LBB209_3:
        or eax, ebx
        mov dword[r14], eax
        pop rbx
        pop r14
        pop rbp
        ret
parse_attribute:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        push 40
        pop r14
        push 41
        pop r15
        lea r12, [ktcc_L_str_174]
ktcc_LBB210_1:
        mov eax, dword[tok]
        and eax, -2
        cmp eax, 302
        jne ktcc_LBB210_65
        call next
        mov edi, r14d
        call skip
        mov edi, r14d
        call skip
ktcc_LBB210_3:
        mov r13d, dword[tok]
        cmp r13d, 41
        je ktcc_LBB210_64
        cmp r13d, 255
        jle ktcc_LBB210_66
        call next
        lea eax, [r13 - 348]
        cmp eax, 3
        jb ktcc_LBB210_39
        lea eax, [r13 - 351]
        cmp eax, 3
        jb ktcc_LBB210_40
        lea eax, [r13 - 336]
        cmp eax, 2
        jb ktcc_LBB210_19
        lea eax, [r13 - 338]
        cmp eax, 2
        jb ktcc_LBB210_33
        lea eax, [r13 - 340]
        cmp eax, 2
        jb ktcc_LBB210_60
        lea eax, [r13 - 342]
        cmp eax, 2
        jb ktcc_LBB210_38
        lea eax, [r13 - 344]
        cmp eax, 2
        jb ktcc_LBB210_21
        lea eax, [r13 - 346]
        cmp eax, 2
        jb ktcc_LBB210_61
        lea eax, [r13 - 363]
        cmp eax, 2
        jb ktcc_LBB210_61
        lea eax, [r13 - 365]
        cmp eax, 2
        jb ktcc_LBB210_23
        cmp r13d, 357
        je ktcc_LBB210_41
        cmp r13d, 361
        je ktcc_LBB210_49
        cmp r13d, 362
        jne ktcc_LBB210_50
        or byte[rbx + 1], 4
        jmp ktcc_LBB210_61
ktcc_LBB210_39:
        and byte[rbx], -8
        jmp ktcc_LBB210_61
ktcc_LBB210_40:
        mov eax, dword[rbx]
        and eax, -8
        inc eax
        mov dword[rbx], eax
        jmp ktcc_LBB210_61
ktcc_LBB210_33:
        mov eax, 128
        cmp dword[tok], 40
        jne ktcc_LBB210_37
        call next
        call expr_const
        test eax, eax
        jle ktcc_LBB210_70
        mov r13d, eax
        lea eax, [r13 - 1]
        and eax, r13d
        jne ktcc_LBB210_70
        mov edi, r15d
        call skip
        shl r13d, 3
        movzx eax, r13b
ktcc_LBB210_37:
        mov ecx, dword[rbx]
        mov edx, -249
        and ecx, edx
        or ecx, eax
        mov dword[rbx], ecx
        jmp ktcc_LBB210_61
ktcc_LBB210_38:
        or byte[rbx + 2], 32
        jmp ktcc_LBB210_61
ktcc_LBB210_23:
        mov edi, r14d
        call skip
        cmp dword[tok], 185
        jne ktcc_LBB210_69
        mov r13, qword[tokc+8]
        mov rdi, r13
        mov rsi, r12
        call strcmp
        test eax, eax
        je ktcc_LBB210_25
        mov rdi, r13
        lea rsi, [ktcc_L_str_175]
        call strcmp
        test eax, eax
        je ktcc_LBB210_27
        mov rdi, r13
        lea rsi, [ktcc_L_str_176]
        call strcmp
        test eax, eax
        je ktcc_LBB210_29
        mov rdi, r13
        lea rsi, [ktcc_L_str_177]
        call strcmp
        test eax, eax
        jne ktcc_LBB210_69
        mov eax, dword[rbx]
        mov ecx, 12582912
        or eax, ecx
        jmp ktcc_LBB210_32
ktcc_LBB210_21:
        mov edi, r14d
        call skip
        cmp dword[tok], 185
        jne ktcc_LBB210_68
        mov rdi, qword[tokc+8]
        mov esi, dword[tokc]
        dec esi
        call tok_alloc
        mov eax, dword[rax + 40]
        mov dword[rbx + 16], eax
        jmp ktcc_LBB210_48
ktcc_LBB210_19:
        mov edi, r14d
        call skip
        cmp dword[tok], 185
        jne ktcc_LBB210_67
        mov rdi, qword[tcc_state]
        mov rsi, qword[tokc+8]
        call find_section
        mov qword[rbx + 8], rax
        jmp ktcc_LBB210_48
ktcc_LBB210_60:
        or byte[rbx + 1], 1
        jmp ktcc_LBB210_61
ktcc_LBB210_41:
        mov edi, r14d
        call skip
        mov edi, dword[tok]
        cmp edi, 360
        je ktcc_LBB210_46
        cmp edi, 359
        je ktcc_LBB210_45
        cmp edi, 358
        jne ktcc_LBB210_47
        mov eax, dword[rbx]
        mov ecx, -1966081
        and eax, ecx
        or eax, 1703936
        jmp ktcc_LBB210_32
ktcc_LBB210_49:
        or byte[rbx + 1], 2
        jmp ktcc_LBB210_61
ktcc_LBB210_50:
        mov rax, qword[tcc_state]
        cmp dword[rax + 92], 0
        je ktcc_LBB210_52
        mov edi, r13d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_180]
        mov rsi, rax
        xor eax, eax
        call tcc_warning
ktcc_LBB210_52:
        mov eax, dword[tok]
        cmp eax, 40
        jne ktcc_LBB210_62
        xor r13d, r13d
        mov eax, r14d
ktcc_LBB210_54:
        cmp eax, 41
        je ktcc_LBB210_57
        cmp eax, 40
        jne ktcc_LBB210_58
        inc r13d
        jmp ktcc_LBB210_58
ktcc_LBB210_57:
        dec r13d
ktcc_LBB210_58:
        call next
        mov eax, dword[tok]
        test r13d, r13d
        je ktcc_LBB210_62
        cmp eax, -1
        jne ktcc_LBB210_54
        jmp ktcc_LBB210_62
ktcc_LBB210_25:
        mov eax, dword[rbx]
        mov ecx, -12582913
        and eax, ecx
        jmp ktcc_LBB210_32
ktcc_LBB210_27:
        mov eax, dword[rbx]
        mov ecx, -12582913
        and eax, ecx
        or eax, 8388608
        jmp ktcc_LBB210_32
ktcc_LBB210_29:
        mov eax, dword[rbx]
        mov ecx, -12582913
        and eax, ecx
        or eax, 4194304
        jmp ktcc_LBB210_32
ktcc_LBB210_45:
        mov eax, dword[rbx]
        mov ecx, -1966081
        and eax, ecx
        or eax, 393216
        jmp ktcc_LBB210_32
ktcc_LBB210_46:
        mov eax, dword[rbx]
        mov ecx, -1966081
        and eax, ecx
        or eax, 131072
ktcc_LBB210_32:
        mov dword[rbx], eax
ktcc_LBB210_48:
        call next
        mov edi, r15d
        call skip
ktcc_LBB210_61:
        mov eax, dword[tok]
ktcc_LBB210_62:
        cmp eax, 44
        jne ktcc_LBB210_64
        call next
        jmp ktcc_LBB210_3
ktcc_LBB210_47:
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_179]
        mov rsi, rax
        xor eax, eax
        call tcc_warning
        jmp ktcc_LBB210_48
ktcc_LBB210_64:
        mov edi, r15d
        call skip
        mov edi, r15d
        call skip
        jmp ktcc_LBB210_1
ktcc_LBB210_65:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB210_66:
        lea rdi, [ktcc_L_str_170]
        call expect
ktcc_LBB210_69:
        lea rdi, [ktcc_L_str_173]
        call expect
ktcc_LBB210_67:
        lea rdi, [ktcc_L_str_171]
        call expect
ktcc_LBB210_68:
        lea rdi, [ktcc_L_str_172]
        call expect
ktcc_LBB210_70:
        lea rdi, [ktcc_L_str_178]
        xor eax, eax
        call tcc_error
find_section:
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
        movsxd r12, dword[rdi + 2984]
        push 1
        pop r13
ktcc_LBB211_1:
        cmp r13, r12
        jge ktcc_LBB211_4
        mov rax, qword[r14 + 2976]
        mov r15, qword[rax + 8*r13]
        lea rsi, [r15 + 120]
        mov rdi, rbx
        call strcmp
        inc r13
        test eax, eax
        jne ktcc_LBB211_1
        mov rax, r15
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB211_4:
        push 1
        pop rdx
        push 2
        pop rcx
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp new_section
post_type:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r13, rsi
        mov rbx, rdi
        mov eax, dword[tok]
        cmp eax, 91
        je ktcc_LBB212_4
        cmp eax, 40
        jne ktcc_LBB212_43
        call next
        and qword[rbp - 104], 0
        mov r15d, dword[tok]
        cmp r15d, 41
        jne ktcc_LBB212_10
        push 2
        pop rax
        mov dword[rbp - 44], eax
        xor r14d, r14d
        jmp ktcc_LBB212_39
ktcc_LBB212_4:
        mov r12, rbx
        call next
        mov eax, dword[tok]
        cmp eax, 288
        jne ktcc_LBB212_6
        call next
        mov eax, dword[tok]
ktcc_LBB212_6:
        xor ebx, ebx
        push -1
        pop r15
        cmp eax, 93
        je ktcc_LBB212_31
        cmp qword[local_stack], 0
        je ktcc_LBB212_25
        test byte[nocode_wanted], 1
        jne ktcc_LBB212_25
        call gexpr
        jmp ktcc_LBB212_26
ktcc_LBB212_10:
        mov qword[rbp - 64], r13
        mov qword[rbp - 72], rbx
        lea rbx, [rbp - 104]
        xor r13d, r13d
        push 3
        pop rax
        mov dword[rbp - 44], eax
        mov dword[rbp - 48], 0
ktcc_LBB212_11:
        cmp r13d, 2
        je ktcc_LBB212_19
        lea rdi, [rbp - 96]
        lea rsi, [rbp - 128]
        call parse_btype
        test eax, eax
        je ktcc_LBB212_17
        mov eax, dword[rbp - 96]
        and eax, 15
        cmp eax, 3
        mov r14d, dword[rbp - 48]
        jne ktcc_LBB212_15
        cmp dword[tok], 41
        je ktcc_LBB212_44
ktcc_LBB212_15:
        lea r15, [rbp - 96]
        mov rdi, r15
        lea rsi, [rbp - 128]
        lea rdx, [rbp - 52]
        push 3
        pop rcx
        call type_decl
        mov eax, dword[rbp - 96]
        and eax, 15
        cmp eax, 3
        je ktcc_LBB212_46
        mov rdi, r15
        lea rsi, [rbp - 76]
        call type_size
        add eax, 7
        cdq
        push 8
        pop rcx
        idiv ecx
        add r14d, eax
        mov dword[rbp - 48], r14d
        mov r12b, 1
        mov r15d, dword[rbp - 52]
        push 1
        jmp ktcc_LBB212_21
ktcc_LBB212_17:
        test r13d, r13d
        jne ktcc_LBB212_47
        mov r15d, dword[tok]
ktcc_LBB212_19:
        mov dword[rbp - 52], r15d
        cmp r15d, 312
        jle ktcc_LBB212_45
        and dword[rbp - 96], 0
        call next
        xor r12d, r12d
        push 2
ktcc_LBB212_21:
        pop r13
        lea r14, [rbp - 96]
        mov rdi, r14
        call convert_parameter_type
        or r15d, 536870912
        mov edi, r15d
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        call sym_push
        mov qword[rbx], rax
        cmp dword[tok], 41
        je ktcc_LBB212_37
        mov r14, rax
        add r14, 40
        push 44
        pop rdi
        call skip
        mov r15d, dword[tok]
        cmp r15d, 200
        sete al
        and r12b, al
        mov rbx, r14
        cmp r12b, 1
        jne ktcc_LBB212_11
        call next
        jmp ktcc_LBB212_38
ktcc_LBB212_25:
        call expr_const
        mov edi, eax
        call vpushi
ktcc_LBB212_26:
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
        and ecx, 831
        cmp cx, 48
        jne ktcc_LBB212_29
        mov r15d, dword[rax + 32]
        test r15d, r15d
        jns ktcc_LBB212_31
        lea rdi, [ktcc_L_str_182]
        jmp ktcc_LBB212_48
ktcc_LBB212_29:
        mov eax, dword[rax]
        and eax, 15
        cmp eax, 12
        ja ktcc_LBB212_50
        mov ebx, 131072
        mov ecx, 4103
        bt ecx, eax
        jae ktcc_LBB212_50
ktcc_LBB212_31:
        push 93
        pop rdi
        call skip
        mov rdi, r12
        mov rsi, r13
        call post_type
        mov r13d, dword[r12]
        cmp r13d, 6
        je ktcc_LBB212_49
        and r13d, 131072
        or r13d, ebx
        mov rbx, r12
        je ktcc_LBB212_34
        lea r14, [int_type]
        lea r12, [rbp - 76]
        mov rdi, r14
        mov rsi, r12
        call type_size
        mov ecx, dword[loc]
        sub ecx, eax
        xor r15d, r15d
        sub r15d, dword[r12]
        and r15d, ecx
        mov dword[loc], r15d
        mov rdi, rbx
        mov rsi, r12
        call vla_runtime_type_size
        push 42
        pop rdi
        call gen_op
        mov rdi, r14
        mov esi, 306
        mov edx, r15d
        call vset
        call vswap
        call vstore
ktcc_LBB212_34:
        cmp r15d, -1
        je ktcc_LBB212_36
        call vpop
ktcc_LBB212_36:
        mov edi, 536870912
        mov rsi, rbx
        xor edx, edx
        mov ecx, r15d
        call sym_push
        test r13d, r13d
        push 36
        pop rdx
        mov ecx, 131076
        cmove ecx, edx
        jmp ktcc_LBB212_42
ktcc_LBB212_37:
        mov dword[rbp - 44], r13d
ktcc_LBB212_38:
        mov rbx, qword[rbp - 72]
        mov r13, qword[rbp - 64]
        mov r14d, dword[rbp - 48]
ktcc_LBB212_39:
        push 41
        pop rdi
        call skip
        and byte[rbx + 1], -9
        cmp dword[tok], 91
        jne ktcc_LBB212_41
        call next
        push 93
        pop rdi
        call skip
        or byte[rbx], 4
ktcc_LBB212_41:
        shl r14d, 11
        movzx eax, r14w
        mov ecx, -63489
        and ecx, dword[r13]
        or ecx, eax
        mov dword[r13], ecx
        mov edi, 536870912
        mov rsi, rbx
        xor edx, edx
        mov ecx, dword[rbp - 44]
        call sym_push
        mov ecx, dword[r13]
        mov dword[rax + 8], ecx
        mov rcx, qword[rbp - 104]
        mov qword[rax + 40], rcx
        push 6
        pop rcx
ktcc_LBB212_42:
        mov dword[rbx], ecx
        mov qword[rbx + 8], rax
ktcc_LBB212_43:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB212_44:
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov rbx, qword[rbp - 72]
        mov r13, qword[rbp - 64]
        jmp ktcc_LBB212_39
ktcc_LBB212_45:
        lea rdi, [ktcc_L_str_105]
        call expect
ktcc_LBB212_46:
        lea rdi, [ktcc_L_str_181]
        jmp ktcc_LBB212_48
ktcc_LBB212_47:
        lea rdi, [ktcc_L_str_160]
        jmp ktcc_LBB212_48
ktcc_LBB212_49:
        lea rdi, [ktcc_L_str_184]
ktcc_LBB212_48:
        xor eax, eax
        call tcc_error
ktcc_LBB212_50:
        lea rdi, [ktcc_L_str_183]
        jmp ktcc_LBB212_48
convert_parameter_type:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        mov ecx, eax
        and ecx, -6177
        mov dword[rdi], ecx
        and eax, 15
        cmp eax, 6
        jne ktcc_LBB213_1
        pop rbp
        jmp mk_pointer
ktcc_LBB213_1:
        pop rbp
        ret
put_stabn:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov esi, edi
        movsxd rcx, edx
        xor edi, edi
        mov edx, eax
        pop rbp
        jmp put_stabs
vla_sp_restore:
        push rbp
        mov rbp, rsp
        cmp dword[vlas_in_scope], 0
        je ktcc_LBB215_1
        mov edi, dword[vla_sp_loc]
        pop rbp
        jmp gen_vla_sp_restore
ktcc_LBB215_1:
        pop rbp
        ret
gjmp_addr:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        sub ebx, dword[ind]
        lea eax, [rbx + 126]
        cmp eax, 255
        ja ktcc_LBB216_2
        add ebx, -2
        mov edi, 235
        call g
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp g
ktcc_LBB216_2:
        add ebx, -5
        mov edi, 233
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp oad
gsym_addr:
        push rbp
        mov rbp, rsp
        mov rax, qword[cur_text_section]
ktcc_LBB217_1:
        test edi, edi
        je ktcc_LBB217_3
        mov rcx, qword[rax + 8]
        movsxd rdx, edi
        mov r8d, esi
        sub r8d, edi
        mov edi, dword[rcx + rdx]
        add r8d, -4
        mov dword[rcx + rdx], r8d
        jmp ktcc_LBB217_1
ktcc_LBB217_3:
        pop rbp
        ret
label_pop:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov qword[rbp - 48], rdi
        mov r15, qword[rdi]
        lea r12, [ktcc_L_str_194]
        mov r14d, -256
ktcc_LBB218_1:
        cmp r15, rbx
        je ktcc_LBB218_7
        mov rax, qword[r15 + 8]
        mov r13, qword[r15 + 48]
        cmp rax, 2
        je ktcc_LBB218_8
        cmp rax, 1
        je ktcc_LBB218_9
        cmp qword[r15 + 16], 0
        je ktcc_LBB218_6
        mov rsi, qword[cur_text_section]
        mov rdx, qword[r15 + 40]
        mov rdi, r15
        push 1
        pop rcx
        call put_extern_sym
        jmp ktcc_LBB218_6
ktcc_LBB218_8:
        mov edi, dword[r15]
        xor esi, esi
        call get_tok_str
        mov rdi, r12
        mov rsi, rax
        xor eax, eax
        call tcc_warning
ktcc_LBB218_6:
        mov rax, qword[r15 + 56]
        mov rcx, qword[table_ident]
        mov edx, dword[r15]
        add edx, r14d
        movsxd rdx, edx
        mov rcx, qword[rcx + 8*rdx]
        mov qword[rcx + 16], rax
        mov rax, qword[sym_free_first]
        mov qword[r15 + 40], rax
        mov qword[sym_free_first], r15
        mov r15, r13
        jmp ktcc_LBB218_1
ktcc_LBB218_7:
        mov rax, qword[rbp - 48]
        mov qword[rax], rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB218_9:
        mov edi, dword[r15]
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_195]
        mov rsi, rax
        xor eax, eax
        call tcc_error
sym_pop:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rdx, qword[sym_free_first]
        mov rcx, qword[table_ident]
ktcc_LBB219_1:
        cmp rax, rsi
        je ktcc_LBB219_6
        mov r8, qword[rax + 48]
        mov r9d, dword[rax]
        bt r9d, 29
        jb ktcc_LBB219_5
        mov r10d, r9d
        and r10d, -1610612737
        cmp r10d, 268435455
        jg ktcc_LBB219_5
        add r10d, -256
        movsxd r10, r10d
        mov r10, qword[rcx + 8*r10]
        xor r11d, r11d
        bt r9d, 30
        setae r11b
        mov r9, qword[rax + 56]
        mov qword[r10 + 8*r11 + 24], r9
ktcc_LBB219_5:
        mov qword[rax + 40], rdx
        mov qword[sym_free_first], rax
        mov rdx, rax
        mov rax, r8
        jmp ktcc_LBB219_1
ktcc_LBB219_6:
        mov qword[rdi], rsi
        pop rbp
        ret
vla_sp_restore_root:
        push rbp
        mov rbp, rsp
        cmp dword[vlas_in_scope], 0
        je ktcc_LBB220_1
        mov edi, dword[vla_sp_root_loc]
        pop rbp
        jmp gen_vla_sp_restore
ktcc_LBB220_1:
        pop rbp
        ret
decl0:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov dword[rbp - 84], esi
        mov dword[rbp - 44], edi
        lea r12, [rbp - 304]
        lea rbx, [rbp - 64]
        lea r15, [rbp - 112]
        mov r13d, -536870913
ktcc_LBB221_1:
        lea rdi, [rbp - 160]
        lea rsi, [rbp - 136]
        call parse_btype
        test eax, eax
        je ktcc_LBB221_4
        mov eax, dword[rbp - 160]
        mov dword[rbp - 48], eax
        and eax, 15
        cmp eax, 5
        jne ktcc_LBB221_12
        cmp dword[tok], 59
        je ktcc_LBB221_16
        jmp ktcc_LBB221_17
ktcc_LBB221_4:
        xor eax, eax
        cmp dword[rbp - 84], 0
        jne ktcc_LBB221_105
        mov ecx, dword[tok]
        cmp ecx, 59
        je ktcc_LBB221_16
        mov edi, dword[rbp - 44]
        cmp edi, 48
        setne dl
        lea esi, [rcx - 310]
        cmp esi, 3
        setae sil
        or sil, dl
        jne ktcc_LBB221_9
        call next
        mov rdi, r12
        call parse_asm_str
        push 41
        pop rdi
        call skip
        cmp dword[tok], 59
        jne ktcc_LBB221_123
        mov rax, qword[text_section]
        mov qword[cur_text_section], rax
        mov eax, dword[rax]
        mov dword[ind], eax
        mov rdi, qword[tcc_state]
        mov rsi, qword[rbp - 296]
        mov edx, dword[rbp - 304]
        dec edx
        call tcc_assemble_inline
        movsxd rax, dword[ind]
        mov rcx, qword[cur_text_section]
        mov qword[rcx], rax
        call next
        mov rdi, r12
        call cstr_free
        jmp ktcc_LBB221_1
ktcc_LBB221_9:
        cmp edi, 50
        je ktcc_LBB221_105
        cmp ecx, 313
        jl ktcc_LBB221_105
        and dword[rbp - 160], 0
        xor eax, eax
        mov dword[rbp - 48], 0
ktcc_LBB221_12:
        cmp eax, 7
        jne ktcc_LBB221_17
        cmp dword[tok], 59
        jne ktcc_LBB221_17
        mov rax, qword[rbp - 152]
        mov eax, dword[rax]
        mov ecx, eax
        shr ecx, 29
        and ecx, 1
        and eax, -1610612737
        cmp eax, 268435456
        setl al
        or al, cl
        jne ktcc_LBB221_16
        lea rdi, [ktcc_L_str_196]
        xor eax, eax
        call tcc_warning
ktcc_LBB221_16:
        call next
        jmp ktcc_LBB221_1
ktcc_LBB221_17:
        mov eax, dword[rbp - 48]
        and eax, 256
        mov dword[rbp - 140], eax
ktcc_LBB221_18:
        movups xmm0, dqword[rbp - 160]
        movaps dqword[rbp - 64], xmm0
        mov rdi, rbx
        lea rsi, [rbp - 136]
        lea rdx, [rbp - 68]
        push 2
        pop rcx
        call type_decl
        mov eax, dword[rbp - 64]
        mov ecx, eax
        and ecx, 15
        cmp ecx, 6
        jne ktcc_LBB221_36
        cmp dword[rbp - 44], 50
        setne cl
        bt eax, 8
        setae al
        or al, cl
        je ktcc_LBB221_112
        mov rbx, qword[rbp - 56]
        cmp qword[rbx + 16], 2
        jne ktcc_LBB221_36
ktcc_LBB221_21:
        mov eax, dword[tok]
        lea ecx, [rax + 1]
        cmp ecx, 60
        ja ktcc_LBB221_23
        mov rdx, 1152956688978935809
        bt rdx, rcx
        jb ktcc_LBB221_36
ktcc_LBB221_23:
        lea ecx, [rax - 310]
        cmp ecx, 3
        jb ktcc_LBB221_36
        cmp eax, 123
        je ktcc_LBB221_36
        lea rdi, [rbp - 176]
        mov rsi, r12
        call parse_btype
        test eax, eax
        je ktcc_LBB221_110
        mov eax, dword[rbp - 176]
        and eax, 15
        cmp eax, 5
        je ktcc_LBB221_28
        cmp eax, 7
        jne ktcc_LBB221_30
ktcc_LBB221_28:
        cmp dword[tok], 59
        jne ktcc_LBB221_30
        jmp ktcc_LBB221_35
ktcc_LBB221_29:
        call next
ktcc_LBB221_30:
        movups xmm0, dqword[rbp - 176]
        movaps dqword[rbp - 112], xmm0
        mov rdi, r15
        mov rsi, r12
        lea rdx, [rbp - 144]
        push 2
        pop rcx
        call type_decl
        mov edi, dword[rbp - 144]
        mov r14, rbx
ktcc_LBB221_31:
        mov r14, qword[r14 + 40]
        test r14, r14
        je ktcc_LBB221_106
        mov eax, dword[r14]
        and eax, r13d
        cmp eax, edi
        jne ktcc_LBB221_31
        test dword[rbp - 112], 1689472
        jne ktcc_LBB221_108
        mov rdi, r15
        call convert_parameter_type
        movaps xmm0, dqword[rbp - 112]
        movups dqword[r14 + 24], xmm0
        cmp dword[tok], 44
        je ktcc_LBB221_29
ktcc_LBB221_35:
        push 59
        pop rdi
        call skip
        jmp ktcc_LBB221_21
ktcc_LBB221_36:
        mov ebx, dword[tok]
        lea eax, [rbx - 310]
        cmp eax, 2
        ja ktcc_LBB221_38
        call next
        mov rdi, r12
        call parse_asm_str
        push 41
        pop rdi
        call skip
        mov rdi, qword[rbp - 296]
        mov esi, dword[rbp - 304]
        dec esi
        call tok_alloc
        mov ebx, dword[rax + 40]
        mov rdi, r12
        call cstr_free
        mov dword[rbp - 116], ebx
        lea rdi, [rbp - 136]
        call parse_attribute
        mov ebx, dword[tok]
        cmp ebx, 123
        je ktcc_LBB221_113
ktcc_LBB221_38:
        mov eax, dword[rbp - 136]
        mov r12d, dword[rbp - 64]
        mov ecx, eax
        shr ecx, 5
        and ecx, 65536
        mov r14d, eax
        shr r14d, 3
        and r14d, 1572864
        or r14d, ecx
        or r14d, r12d
        mov dword[rbp - 64], r14d
        cmp ebx, 123
        je ktcc_LBB221_70
        bt dword[rbp - 48], 9
        jb ktcc_LBB221_42
        mov r15d, r12d
        and r15d, 15
        cmp r15d, 6
        jne ktcc_LBB221_43
        or eax, 65536
        mov dword[rbp - 136], eax
        mov rcx, qword[rbp - 56]
        mov dword[rcx + 8], eax
        xor eax, eax
        jmp ktcc_LBB221_45
ktcc_LBB221_42:
        mov edi, dword[rbp - 68]
        lea rbx, [rbp - 64]
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        call sym_push
        mov ecx, dword[rbp - 136]
        mov dword[rax + 8], ecx
        or byte[rax + 25], 2
        jmp ktcc_LBB221_56
ktcc_LBB221_43:
        xor eax, eax
        test r12b, 32
        jne ktcc_LBB221_45
        mov edi, r14d
        call lvalue_type
ktcc_LBB221_45:
        mov qword[rbp - 80], rax
        xor ecx, ecx
        cmp ebx, 61
        sete dil
        mov eax, r12d
        shr eax, 17
        and eax, 1
        and al, dil
        cmp al, 1
        je ktcc_LBB221_114
        cmp r15d, 6
        sete al
        cmp byte[rbp - 48], 0
        sets dl
        or dl, al
        je ktcc_LBB221_50
ktcc_LBB221_47:
        mov r12d, dword[rbp - 68]
        mov edi, r12d
        call sym_find
        test rax, rax
        je ktcc_LBB221_59
        mov r15, rax
        mov rax, qword[rax + 32]
        cmp rax, qword[func_old_type+8]
        lea rbx, [rbp - 64]
        je ktcc_LBB221_60
        mov dword[rbp - 80], r12d
        mov rdi, r15
        add rdi, 24
        mov rsi, rbx
        call is_compatible_types
        test eax, eax
        lea r12, [rbp - 304]
        jne ktcc_LBB221_62
        jmp ktcc_LBB221_117
ktcc_LBB221_50:
        test r12b, 32
        je ktcc_LBB221_53
        cmp ebx, 61
        sete al
        cmp dword[rbp - 44], 48
        setne sil
        bt r12d, 8
        setae dl
        or dl, al
        or dl, sil
        jne ktcc_LBB221_53
        mov rax, qword[rbp - 56]
        cmp qword[rax + 16], 0
        js ktcc_LBB221_47
ktcc_LBB221_53:
        or r14d, dword[rbp - 140]
        bt r14d, 8
        push 48
        pop r15
        mov r9d, dword[rbp - 44]
        cmovae r15d, r9d
        mov dword[rbp - 64], r14d
        cmp ebx, 61
        jne ktcc_LBB221_55
        mov ebx, edi
        call next
        mov edi, ebx
        xor ecx, ecx
        mov r9d, dword[rbp - 44]
ktcc_LBB221_55:
        mov cl, dil
        mov rdx, qword[rbp - 80]
        or edx, r15d
        mov r8d, dword[rbp - 68]
        lea rbx, [rbp - 64]
        mov rdi, rbx
        lea rsi, [rbp - 136]
        call decl_initializer_alloc
ktcc_LBB221_56:
        lea r12, [rbp - 304]
ktcc_LBB221_57:
        cmp dword[tok], 44
        jne ktcc_LBB221_90
        call next
        and byte[rbp - 136], 7
        lea r15, [rbp - 112]
        jmp ktcc_LBB221_18
ktcc_LBB221_59:
        mov rdx, qword[rbp - 80]
        or edx, 560
        mov edi, r12d
        lea rbx, [rbp - 64]
        mov rsi, rbx
        xor ecx, ecx
        call sym_push
        mov r15, rax
        or byte[rax + 24], -128
        mov r14d, dword[rbp - 64]
        jmp ktcc_LBB221_61
ktcc_LBB221_60:
        mov rax, qword[rbp - 56]
        mov qword[r15 + 32], rax
        mov rax, qword[rbp - 80]
        or eax, 560
        mov qword[r15 + 8], rax
        or byte[r15 + 24], -128
ktcc_LBB221_61:
        lea r12, [rbp - 304]
ktcc_LBB221_62:
        bt r14d, 16
        jae ktcc_LBB221_64
        mov rdi, r15
        call weaken_symbol
        mov r14d, dword[rbp - 64]
ktcc_LBB221_64:
        test r14d, 1572864
        je ktcc_LBB221_66
        mov rdi, r15
        mov rsi, rbx
        call apply_visibility
ktcc_LBB221_66:
        mov eax, dword[rbp - 116]
        mov dword[r15 + 4], eax
        mov edi, dword[rbp - 120]
        test edi, edi
        je ktcc_LBB221_57
        call sym_find
        test rax, rax
        je ktcc_LBB221_115
        mov rax, qword[rax + 16]
        test rax, rax
        je ktcc_LBB221_115
        mov rcx, qword[symtab_section]
        mov rcx, qword[rcx + 8]
        shl rax, 4
        movzx edx, word[rcx + rax + 14]
        mov dword[rbp - 276], edx
        mov edx, dword[rcx + rax + 4]
        mov ecx, dword[rcx + rax + 8]
        mov rdi, r15
        mov rsi, r12
        xor r8d, r8d
        call put_extern_sym2
        jmp ktcc_LBB221_57
ktcc_LBB221_70:
        cmp dword[rbp - 44], 50
        je ktcc_LBB221_120
        mov eax, r12d
        and eax, 15
        cmp eax, 6
        jne ktcc_LBB221_121
        mov rbx, qword[rbp - 56]
        mov rax, rbx
ktcc_LBB221_73:
        mov rax, qword[rax + 40]
        test rax, rax
        je ktcc_LBB221_75
        test dword[rax], -536870913
        jne ktcc_LBB221_73
        jmp ktcc_LBB221_111
ktcc_LBB221_75:
        not r12d
        test r12w, 1152
        jne ktcc_LBB221_77
        and r14d, -394
        or r14d, 256
        mov dword[rbp - 64], r14d
ktcc_LBB221_77:
        mov r12d, dword[rbp - 68]
        mov edi, r12d
        call sym_find
        test rax, rax
        je ktcc_LBB221_92
        mov r15, rax
        mov eax, dword[r15 + 24]
        and eax, 15
        cmp eax, 6
        jne ktcc_LBB221_118
        mov rdi, r15
        mov rcx, qword[r15 + 32]
        mov eax, dword[rcx + 8]
        bt eax, 16
        jae ktcc_LBB221_122
        mov edx, eax
        and edx, 7
        je ktcc_LBB221_83
        mov esi, dword[rbx + 8]
        test sil, 7
        jne ktcc_LBB221_83
        or esi, edx
        mov dword[rbx + 8], esi
        mov eax, dword[rcx + 8]
ktcc_LBB221_83:
        mov dword[rbp - 48], r12d
        bt eax, 9
        jae ktcc_LBB221_85
        mov rax, qword[rbp - 56]
        or dword[rax + 8], 512
ktcc_LBB221_85:
        mov r12, rdi
        add r15, 24
        mov ecx, dword[r15]
        mov edx, r14d
        and edx, -385
        or edx, 256
        test cx, 256
        cmove edx, r14d
        mov ebx, ecx
        mov esi, 1572864
        and ebx, esi
        mov eax, edx
        and eax, esi
        mov esi, 0
        cmovne ebx, esi
        or ebx, edx
        test cx, 256
        jne ktcc_LBB221_87
        test eax, eax
        jne ktcc_LBB221_88
ktcc_LBB221_87:
        mov dword[rbp - 64], ebx
ktcc_LBB221_88:
        mov rdi, r15
        lea rsi, [rbp - 64]
        call is_compatible_types
        test eax, eax
        mov rdi, r12
        mov r12d, dword[rbp - 48]
        je ktcc_LBB221_118
        mov rax, qword[rbp - 56]
        and dword[rax + 8], -65537
        movaps xmm0, dqword[rbp - 64]
        movups dqword[r15], xmm0
        jmp ktcc_LBB221_93
ktcc_LBB221_90:
        cmp dword[rbp - 84], 0
        lea r15, [rbp - 112]
        jne ktcc_LBB221_104
        push 59
        pop rdi
        call skip
        jmp ktcc_LBB221_1
ktcc_LBB221_92:
        mov edi, r12d
        mov esi, r14d
        call global_identifier_push
        mov rdi, rax
        mov rax, qword[rbp - 56]
        mov qword[rdi + 32], rax
        mov ebx, dword[rbp - 64]
ktcc_LBB221_93:
        not ebx
        test bx, 1280
        lea r12, [rbp - 304]
        lea r15, [rbp - 112]
        jne ktcc_LBB221_101
        mov rax, qword[kt_file]
        lea r14, [rax + 60]
        test rax, rax
        lea rax, [ktcc_L_str_16]
        cmove r14, rax
        mov r15, rdi
        mov rdi, r14
        call strlen
        lea rdi, [rax + 64]
        call tcc_malloc
        mov rbx, rax
        lea rdi, [rax + 56]
        mov rsi, r14
        call strcpy
        mov qword[rbx + 48], r15
        xorps xmm0, xmm0
        movups dqword[rbx], xmm0
        or dword[rbx + 16], -1
        xor r14d, r14d
ktcc_LBB221_95:
        cmp dword[tok], -1
        je ktcc_LBB221_109
        mov rdi, rbx
        call tok_str_add_tok
        mov r15d, dword[tok]
        call next
        cmp r15d, 125
        je ktcc_LBB221_99
        cmp r15d, 123
        jne ktcc_LBB221_95
        inc r14d
        jmp ktcc_LBB221_95
ktcc_LBB221_99:
        dec r14d
        lea r15, [rbp - 112]
        jne ktcc_LBB221_95
        mov rdi, rbx
        push -1
        pop rsi
        call tok_str_add
        mov rdi, rbx
        xor esi, esi
        call tok_str_add
        mov rsi, qword[tcc_state]
        lea rdi, [rsi + 2960]
        add rsi, 2968
        mov rdx, rbx
        call dynarray_add
        lea rbx, [rbp - 64]
        jmp ktcc_LBB221_1
ktcc_LBB221_101:
        mov rax, qword[rbp - 128]
        mov qword[cur_text_section], rax
        test rax, rax
        jne ktcc_LBB221_103
        mov rax, qword[text_section]
        mov qword[cur_text_section], rax
ktcc_LBB221_103:
        mov qword[rdi + 8], 560
        call gen_function
        lea rbx, [rbp - 64]
        jmp ktcc_LBB221_1
ktcc_LBB221_104:
        push 1
        pop rax
ktcc_LBB221_105:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB221_106:
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_246]
ktcc_LBB221_107:
        mov rsi, rax
        xor eax, eax
        call tcc_error
ktcc_LBB221_108:
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_247]
        jmp ktcc_LBB221_107
ktcc_LBB221_109:
        lea rdi, [ktcc_L_str_202]
ktcc_LBB221_116:
        xor eax, eax
        call tcc_error
ktcc_LBB221_110:
        lea rdi, [ktcc_L_str_245]
        call expect
ktcc_LBB221_111:
        lea rdi, [ktcc_L_str_105]
        call expect
ktcc_LBB221_112:
        lea rdi, [ktcc_L_str_197]
        jmp ktcc_LBB221_116
ktcc_LBB221_113:
        lea rdi, [ktcc_L_str_198]
        call expect
ktcc_LBB221_114:
        lea rdi, [ktcc_L_str_203]
        jmp ktcc_LBB221_116
ktcc_LBB221_115:
        lea rdi, [ktcc_L_str_204]
        jmp ktcc_LBB221_116
ktcc_LBB221_117:
        mov edi, dword[rbp - 80]
        jmp ktcc_LBB221_119
ktcc_LBB221_118:
        mov edi, r12d
ktcc_LBB221_119:
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_67]
        jmp ktcc_LBB221_107
ktcc_LBB221_120:
        lea rdi, [ktcc_L_str_199]
        jmp ktcc_LBB221_116
ktcc_LBB221_121:
        lea rdi, [ktcc_L_str_200]
        call expect
ktcc_LBB221_122:
        mov edi, r12d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_201]
        jmp ktcc_LBB221_107
ktcc_LBB221_123:
        lea rdi, [ktcc_L_str_205]
        call expect
gtst:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14d, edi
        mov r15, qword[vtop]
        movzx eax, word[r15 + 16]
        mov ecx, eax
        and ecx, 63
        cmp cx, 51
        jne ktcc_LBB222_6
        mov rax, qword[r15 + 32]
        bt eax, 8
        jae ktcc_LBB222_5
        and rax, -257
        mov qword[r15 + 32], rax
        xor ecx, ecx
        cmp rax, 149
        sete cl
        cmp r14d, ecx
        jne ktcc_LBB222_4
        mov edi, 1658
        call o
        jmp ktcc_LBB222_5
ktcc_LBB222_6:
        mov ecx, eax
        and ecx, 62
        cmp cx, 52
        jne ktcc_LBB222_13
        and eax, 1
        cmp r14d, eax
        jne ktcc_LBB222_12
        mov eax, dword[r15 + 32]
        test eax, eax
        je ktcc_LBB222_13
        mov rcx, qword[cur_text_section]
        mov rcx, qword[rcx + 8]
ktcc_LBB222_10:
        mov edx, eax
        mov eax, dword[rcx + rdx]
        test eax, eax
        jne ktcc_LBB222_10
        mov dword[rcx + rdx], ebx
        mov ebx, dword[r15 + 32]
        jmp ktcc_LBB222_13
ktcc_LBB222_4:
        push 15
        pop rdi
        call g
        mov edi, 138
        mov esi, ebx
        call oad
        mov ebx, eax
ktcc_LBB222_5:
        push 15
        pop rdi
        call g
        mov rax, qword[vtop]
        mov edi, dword[rax + 32]
        add edi, -16
        xor edi, r14d
        mov esi, ebx
        call oad
        mov ebx, eax
        mov r15, qword[vtop]
ktcc_LBB222_13:
        add r15, -80
        mov qword[vtop], r15
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB222_12:
        mov edi, ebx
        call gjmp
        mov ebx, eax
        mov r15, qword[vtop]
        mov edi, dword[r15 + 32]
        call gsym
        jmp ktcc_LBB222_13
asm_instr:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2408
        call next
        mov eax, -276
        add eax, dword[tok]
        cmp eax, 2
        ja ktcc_LBB223_2
        call next
ktcc_LBB223_2:
        lea rdi, [rbp - 168]
        call parse_asm_str
        and dword[rbp - 48], 0
        lea rdi, [rbp - 104]
        mov dword[rbp - 44], 0
        push 8
        pop rdx
        xor esi, esi
        call memset
        mov eax, dword[tok]
        mov dword[rbp - 108], eax
        cmp eax, 58
        jne ktcc_LBB223_15
        call next
        lea rdi, [rbp - 2448]
        lea rbx, [rbp - 48]
        push 1
        pop rdx
        mov rsi, rbx
        call parse_asm_operands
        mov eax, dword[rbx]
        mov dword[rbp - 44], eax
        cmp dword[tok], 58
        jne ktcc_LBB223_15
        call next
        cmp dword[tok], 41
        je ktcc_LBB223_15
        lea rdi, [rbp - 2448]
        lea rsi, [rbp - 48]
        xor edx, edx
        call parse_asm_operands
        cmp dword[tok], 58
        jne ktcc_LBB223_15
        lea r14, [ktcc_L_str_259]
        lea r15, [ktcc_L_str_260]
ktcc_LBB223_7:
        call next
        cmp dword[tok], 185
        jne ktcc_LBB223_195
        mov rbx, qword[tokc+8]
        mov rdi, rbx
        mov rsi, r14
        call strcmp
        test eax, eax
        je ktcc_LBB223_14
        mov rdi, rbx
        mov rsi, r15
        call strcmp
        test eax, eax
        je ktcc_LBB223_14
        mov rdi, rbx
        call strlen
        mov rdi, rbx
        mov esi, eax
        call tok_alloc
        mov eax, dword[rax + 40]
        lea ecx, [rax - 445]
        cmp ecx, 8
        jb ktcc_LBB223_13
        lea ecx, [rax - 437]
        cmp ecx, 8
        jb ktcc_LBB223_13
        add eax, -453
        mov ecx, eax
        cmp eax, 8
        jae ktcc_LBB223_198
ktcc_LBB223_13:
        mov eax, ecx
        mov byte[rbp + rax - 104], 1
ktcc_LBB223_14:
        call next
        cmp dword[tok], 44
        je ktcc_LBB223_7
ktcc_LBB223_15:
        push 41
        pop rdi
        call skip
        cmp dword[tok], 59
        jne ktcc_LBB223_196
        xor ebx, ebx
        xor edi, edi
        call save_regs
        mov r14d, dword[rbp - 48]
        test r14d, r14d
        mov r11d, 0
        cmovg r11d, r14d
        imul rax, r11, 72
ktcc_LBB223_17:
        cmp rax, rbx
        je ktcc_LBB223_19
        or qword[rbp + rbx - 2408], -1
        or dword[rbp + rbx - 2396], -1
        and qword[rbp + rbx - 2388], 0
        add rbx, 72
        jmp ktcc_LBB223_17
ktcc_LBB223_19:
        mov qword[rbp - 120], rax
        movsxd rax, dword[rbp - 44]
        mov qword[rbp - 136], rax
        xor r10d, r10d
        push 1
        pop r8
        push 4
        pop r9
        push 3
        pop r15
        push 2
        pop r13
        mov r12, 2305852217623576576
        mov qword[rbp - 128], r11
ktcc_LBB223_20:
        cmp r10, r11
        je ktcc_LBB223_51
        imul rax, r10, 72
        add rax, rbp
        add rax, -2448
        mov qword[rbp - 88], rax
        mov rbx, qword[rax + 8]
        lea rax, [rbx + 1]
ktcc_LBB223_22:
        movzx edx, byte[rbx]
        cmp rdx, 61
        ja ktcc_LBB223_25
        bt r12, rdx
        jae ktcc_LBB223_25
        inc rbx
        inc rax
        jmp ktcc_LBB223_22
ktcc_LBB223_25:
        movsx ecx, dl
        add ecx, -48
        cmp ecx, 10
        setb cl
        cmp dl, 91
        sete sil
        or sil, cl
        je ktcc_LBB223_30
        mov r13d, r8d
        lea rdi, [rbp - 2448]
        mov r15, r14
        mov esi, r14d
        mov rdx, rbx
        xor ecx, ecx
        mov r14, r10
        call find_constraint
        mov r10, r14
        cmp r14, qword[rbp - 136]
        jl ktcc_LBB223_186
        mov ecx, eax
        cmp r10, rcx
        jbe ktcc_LBB223_186
        mov rdx, qword[rbp - 88]
        mov dword[rdx + 40], eax
        cdqe
        imul rax, rax, 72
        cmp dword[rbp + rax - 2404], 0
        mov r11, qword[rbp - 128]
        jns ktcc_LBB223_187
        mov r8d, r13d
        add rax, rbp
        add rax, -2404
        mov dword[rax], r10d
        push 5
        pop rcx
        push 4
        pop r9
        mov r14, r15
        push 3
        pop r15
        push 2
        pop r13
        jmp ktcc_LBB223_50
ktcc_LBB223_30:
        xor ecx, ecx
ktcc_LBB223_31:
        test dl, dl
        je ktcc_LBB223_49
        movzx esi, dl
        lea edi, [rsi - 97]
        cmp edi, 4
        jb ktcc_LBB223_43
        lea edi, [rsi - 77]
        cmp edi, 2
        jb ktcc_LBB223_44
        cmp esi, 65
        je ktcc_LBB223_46
        cmp esi, 68
        je ktcc_LBB223_43
        cmp esi, 73
        je ktcc_LBB223_44
        cmp esi, 114
        je ktcc_LBB223_48
        cmp esi, 103
        je ktcc_LBB223_44
        cmp esi, 105
        je ktcc_LBB223_44
        cmp esi, 109
        je ktcc_LBB223_44
        cmp esi, 113
        je ktcc_LBB223_47
        cmp esi, 83
        jne ktcc_LBB223_184
ktcc_LBB223_43:
        mov edx, r8d
        jmp ktcc_LBB223_45
ktcc_LBB223_44:
        mov edx, r9d
ktcc_LBB223_45:
        cmp edx, ecx
        cmovg ecx, edx
        mov dl, byte[rax]
        inc rax
        jmp ktcc_LBB223_31
ktcc_LBB223_46:
        xor edx, edx
        jmp ktcc_LBB223_45
ktcc_LBB223_47:
        mov edx, r13d
        jmp ktcc_LBB223_45
ktcc_LBB223_48:
        mov edx, r15d
        jmp ktcc_LBB223_45
ktcc_LBB223_49:
        mov rdx, qword[rbp - 88]
ktcc_LBB223_50:
        mov dword[rdx + 48], ecx
        inc r10
        jmp ktcc_LBB223_20
ktcc_LBB223_51:
        xor eax, eax
        mov rbx, qword[rbp - 120]
ktcc_LBB223_52:
        cmp r11, rax
        je ktcc_LBB223_54
        mov dword[rbp + 4*rax - 288], eax
        inc rax
        jmp ktcc_LBB223_52
ktcc_LBB223_54:
        lea eax, [r14 - 1]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        push 1
        pop rdx
ktcc_LBB223_55:
        cmp rcx, rax
        je ktcc_LBB223_62
        mov rsi, rdx
ktcc_LBB223_57:
        cmp r14d, esi
        jle ktcc_LBB223_61
        movsxd rdi, dword[rbp + 4*rcx - 288]
        imul r9, rdi, 72
        movsxd r8, dword[rbp + 4*rsi - 288]
        imul r10, r8, 72
        mov r10d, dword[rbp + r10 - 2400]
        cmp r10d, dword[rbp + r9 - 2400]
        jge ktcc_LBB223_60
        mov dword[rbp + 4*rcx - 288], r8d
        mov dword[rbp + 4*rsi - 288], edi
ktcc_LBB223_60:
        inc rsi
        jmp ktcc_LBB223_57
ktcc_LBB223_61:
        inc rcx
        inc rdx
        jmp ktcc_LBB223_55
ktcc_LBB223_62:
        xor eax, eax
ktcc_LBB223_63:
        cmp rax, 8
        je ktcc_LBB223_65
        xor ecx, ecx
        cmp byte[rbp + rax - 104], 0
        setne cl
        lea ecx, [rcx + 2*rcx]
        mov byte[rbp + rax - 80], cl
        inc rax
        jmp ktcc_LBB223_63
ktcc_LBB223_65:
        mov word[rbp - 76], 771
        xor ecx, ecx
        push 3
        pop r9
        mov r13, 4294967296
ktcc_LBB223_66:
        cmp rcx, r11
        je ktcc_LBB223_121
        movsxd rsi, dword[rbp + 4*rcx - 288]
        imul rax, rsi, 72
        cmp dword[rbp + rax - 2408], 0
        jns ktcc_LBB223_119
        lea r15, [rax + rbp]
        add r15, -2448
        movsxd r8, dword[r15 + 44]
        xor edi, edi
        cmp esi, dword[rbp - 44]
        setge dil
        inc edi
        test r8, r8
        cmovns edi, r9d
        mov rbx, qword[r15 + 8]
        movzx r11d, byte[rbp - 80]
        movzx r10d, byte[rbp - 78]
        mov rdx, rbx
ktcc_LBB223_69:
        movzx eax, byte[rdx]
        inc rdx
        lea r12d, [rax - 77]
        cmp r12d, 2
        jb ktcc_LBB223_90
        cmp eax, 38
        je ktcc_LBB223_99
        cmp eax, 43
        je ktcc_LBB223_98
        xor r12d, r12d
        cmp eax, 61
        je ktcc_LBB223_69
        cmp eax, 65
        je ktcc_LBB223_110
        cmp eax, 68
        je ktcc_LBB223_100
        cmp eax, 73
        je ktcc_LBB223_90
        cmp eax, 83
        je ktcc_LBB223_106
        cmp eax, 97
        je ktcc_LBB223_114
        cmp eax, 98
        je ktcc_LBB223_109
        cmp eax, 99
        je ktcc_LBB223_101
        cmp eax, 100
        je ktcc_LBB223_111
        cmp eax, 103
        je ktcc_LBB223_91
        cmp eax, 105
        je ktcc_LBB223_107
        cmp eax, 109
        je ktcc_LBB223_91
        cmp eax, 113
        je ktcc_LBB223_102
        cmp eax, 114
        jne ktcc_LBB223_192
        xor r12d, r12d
ktcc_LBB223_87:
        cmp r12, 8
        je ktcc_LBB223_69
        movzx eax, byte[rbp + r12 - 80]
        test edi, eax
        je ktcc_LBB223_115
        inc r12
        jmp ktcc_LBB223_87
ktcc_LBB223_90:
        mov rax, qword[r15 + 32]
        movzx eax, word[rax + 16]
        and eax, 831
        jmp ktcc_LBB223_108
ktcc_LBB223_91:
        cmp esi, dword[rbp - 44]
        jl ktcc_LBB223_93
        cmp al, 109
        jne ktcc_LBB223_117
ktcc_LBB223_93:
        mov rax, qword[r15 + 32]
        movzx eax, word[rax + 16]
        and eax, 63
        cmp ax, 49
        jne ktcc_LBB223_117
        xor eax, eax
ktcc_LBB223_95:
        cmp rax, 8
        je ktcc_LBB223_69
        mov r12b, byte[rbp + rax - 80]
        test r12b, 2
        je ktcc_LBB223_116
        inc rax
        jmp ktcc_LBB223_95
ktcc_LBB223_98:
        mov dword[r15 + 64], 1
ktcc_LBB223_99:
        mov edi, r9d
        cmp esi, dword[rbp - 44]
        jl ktcc_LBB223_69
        jmp ktcc_LBB223_189
ktcc_LBB223_100:
        push 7
        jmp ktcc_LBB223_112
ktcc_LBB223_101:
        push 1
        jmp ktcc_LBB223_112
ktcc_LBB223_102:
        xor r12d, r12d
ktcc_LBB223_103:
        cmp r12, 4
        je ktcc_LBB223_69
        movzx eax, byte[rbp + r12 - 80]
        test edi, eax
        je ktcc_LBB223_115
        inc r12
        jmp ktcc_LBB223_103
ktcc_LBB223_106:
        push 6
        jmp ktcc_LBB223_112
ktcc_LBB223_107:
        mov rax, qword[r15 + 32]
        movzx eax, word[rax + 16]
        and eax, 319
ktcc_LBB223_108:
        cmp ax, 48
        jne ktcc_LBB223_69
        jmp ktcc_LBB223_117
ktcc_LBB223_109:
        mov r12d, r9d
        jmp ktcc_LBB223_114
ktcc_LBB223_110:
        mov eax, r11d
        or eax, r10d
        test edi, eax
        jne ktcc_LBB223_69
        jmp ktcc_LBB223_120
ktcc_LBB223_111:
        push 2
ktcc_LBB223_112:
        pop rax
        mov r12d, eax
ktcc_LBB223_114:
        mov eax, r12d
        movzx eax, byte[rbp + rax - 80]
        test edi, eax
        jne ktcc_LBB223_69
ktcc_LBB223_115:
        and dword[r15 + 56], 0
        mov dword[r15 + 52], r12d
        mov eax, r12d
        or byte[rbp + rax - 80], dil
        jmp ktcc_LBB223_117
ktcc_LBB223_116:
        or r12b, 2
        mov byte[rbp + rax - 80], r12b
        mov dword[r15 + 52], eax
        mov dword[r15 + 60], 1
ktcc_LBB223_117:
        test r8d, r8d
        mov r11, qword[rbp - 128]
        mov rbx, qword[rbp - 120]
        js ktcc_LBB223_119
        imul rax, r8, 72
        mov rdx, qword[r15 + 52]
        mov qword[rbp + rax - 2396], rdx
ktcc_LBB223_119:
        inc rcx
        jmp ktcc_LBB223_66
ktcc_LBB223_120:
        mov qword[r15 + 52], r13
        or r11d, edi
        mov byte[rbp - 80], r11b
        or r10d, edi
        mov byte[rbp - 78], r10b
        jmp ktcc_LBB223_117
ktcc_LBB223_121:
        xor eax, eax
        push -1
        pop r12
ktcc_LBB223_122:
        cmp rbx, rax
        je ktcc_LBB223_131
        cmp dword[rbp + rax - 2396], 0
        js ktcc_LBB223_126
        mov rcx, qword[rbp + rax - 2416]
        movzx ecx, word[rcx + 16]
        and ecx, 63
        cmp cx, 49
        jne ktcc_LBB223_126
        cmp dword[rbp + rax - 2388], 0
        je ktcc_LBB223_127
ktcc_LBB223_126:
        add rax, 72
        jmp ktcc_LBB223_122
ktcc_LBB223_127:
        xor r12d, r12d
ktcc_LBB223_128:
        cmp r12, 8
        je ktcc_LBB223_190
        test byte[rbp + r12 - 80], 1
        je ktcc_LBB223_131
        inc r12
        jmp ktcc_LBB223_128
ktcc_LBB223_131:
        cmp dword[rbp - 108], 58
        jne ktcc_LBB223_178
        mov qword[rbp - 88], r12
        lea r15, [rbp - 80]
        mov rdi, r15
        call cstr_new
        mov r12, qword[rbp - 160]
ktcc_LBB223_133:
        lea rdx, [r12 + 1]
        mov qword[rbp - 96], rdx
        movsx ebx, byte[r12]
        cmp ebx, 37
        jne ktcc_LBB223_151
        movzx r13d, byte[rdx]
        lea eax, [r13 - 98]
        cmp eax, 21
        ja ktcc_LBB223_153
        mov ecx, 2101315
        bt ecx, eax
        jae ktcc_LBB223_153
        add r12, 2
        mov qword[rbp - 96], r12
        mov rdx, r12
ktcc_LBB223_137:
        lea rdi, [rbp - 2448]
        mov esi, r14d
        lea rcx, [rbp - 96]
        call find_constraint
        test eax, eax
        js ktcc_LBB223_188
        mov eax, eax
        imul rsi, rax, 72
        mov rax, qword[rbp + rsi - 2416]
        movzx ecx, word[rax + 16]
        mov edx, dword[rbp + rsi - 2396]
        test edx, edx
        js ktcc_LBB223_141
        and ecx, 63
        cmp cx, 49
        mov ecx, edx
        jne ktcc_LBB223_141
        add rsi, rbp
        add rsi, -2448
        mov ecx, edx
        or ecx, 256
        cmp dword[rsi + 60], 0
        cmove ecx, edx
ktcc_LBB223_141:
        mov ebx, dword[rax + 32]
        movzx r12d, cx
        mov edi, r12d
        and edi, 63
        cmp edi, 50
        je ktcc_LBB223_155
        cmp edi, 48
        jne ktcc_LBB223_156
        mov r15, qword[rax + 64]
        bt r12d, 8
        jb ktcc_LBB223_147
        cmp r13d, 99
        je ktcc_LBB223_147
        cmp r13d, 110
        je ktcc_LBB223_147
        lea rdi, [rbp - 80]
        push 36
        pop rsi
        call cstr_ccat
ktcc_LBB223_147:
        bt r12d, 9
        lea r12, [rbp - 288]
        jae ktcc_LBB223_150
        mov edi, dword[r15]
        xor esi, esi
        call get_tok_str
        lea r15, [rbp - 80]
        mov rdi, r15
        mov rsi, rax
        push -1
        pop rdx
        call cstr_cat
        test rbx, rbx
        je ktcc_LBB223_175
        mov rdi, r15
        push 43
        pop rsi
        call cstr_ccat
ktcc_LBB223_150:
        mov rdi, r12
        push 64
        pop rsi
        lea rdx, [ktcc_L_str_81]
        mov ecx, ebx
        xor eax, eax
        call snprintf
        lea r15, [rbp - 80]
        jmp ktcc_LBB223_174
ktcc_LBB223_151:
        mov r12, rdx
ktcc_LBB223_152:
        mov rdi, r15
        mov esi, ebx
        call cstr_ccat
        test bl, bl
        jne ktcc_LBB223_133
        jmp ktcc_LBB223_179
ktcc_LBB223_153:
        cmp r13d, 37
        mov r13d, 0
        jne ktcc_LBB223_137
        add r12, 2
        mov qword[rbp - 96], r12
        jmp ktcc_LBB223_152
ktcc_LBB223_155:
        lea r12, [rbp - 288]
        mov rdi, r12
        push 64
        pop rsi
        lea rdx, [ktcc_L_str_269]
        mov ecx, ebx
        xor eax, eax
        call snprintf
        jmp ktcc_LBB223_174
ktcc_LBB223_156:
        bt r12d, 8
        jb ktcc_LBB223_163
        cmp edi, 48
        jae ktcc_LBB223_194
        cmp r13d, 119
        lea r12, [rbp - 288]
        je ktcc_LBB223_170
        cmp r13d, 104
        je ktcc_LBB223_165
        cmp r13d, 113
        je ktcc_LBB223_171
        cmp r13d, 98
        jne ktcc_LBB223_167
        mov eax, 429
        jmp ktcc_LBB223_166
ktcc_LBB223_163:
        cmp edi, 48
        jae ktcc_LBB223_194
        add edi, 445
        xor esi, esi
        call get_tok_str
        lea r12, [rbp - 288]
        mov rdi, r12
        push 64
        pop rsi
        lea rdx, [ktcc_L_str_271]
        jmp ktcc_LBB223_173
ktcc_LBB223_165:
        mov eax, 433
ktcc_LBB223_166:
        cmp edi, 4
        jb ktcc_LBB223_172
        jmp ktcc_LBB223_197
ktcc_LBB223_167:
        mov eax, dword[rax]
        xor ecx, ecx
        cmp edi, 4
        setae cl
        and eax, 15
        xor edx, edx
        cmp eax, 12
        sete dl
        cmp eax, 2
        lea edx, [4*rdx + 4]
        cmove edx, eax
        cmp eax, 1
        lea eax, [rcx + 2*rcx + 1]
        cmovne eax, edx
        cmp eax, 1
        je ktcc_LBB223_176
        cmp eax, 8
        je ktcc_LBB223_171
        cmp eax, 2
        jne ktcc_LBB223_177
ktcc_LBB223_170:
        mov eax, 437
        jmp ktcc_LBB223_172
ktcc_LBB223_171:
        mov eax, 453
ktcc_LBB223_172:
        add eax, edi
        mov edi, eax
        xor esi, esi
        call get_tok_str
        mov rdi, r12
        push 64
        pop rsi
        lea rdx, [ktcc_L_str_273]
ktcc_LBB223_173:
        mov rcx, rax
        xor eax, eax
        call snprintf
ktcc_LBB223_174:
        mov rdi, r15
        mov rsi, r12
        push -1
        pop rdx
        call cstr_cat
ktcc_LBB223_175:
        mov r12, qword[rbp - 96]
        jmp ktcc_LBB223_133
ktcc_LBB223_176:
        mov eax, 429
        jmp ktcc_LBB223_172
ktcc_LBB223_177:
        mov eax, 445
        jmp ktcc_LBB223_172
ktcc_LBB223_178:
        movups xmm0, dqword[rbp - 168]
        movups xmm1, dqword[rbp - 152]
        movaps dqword[rbp - 64], xmm1
        movaps dqword[rbp - 80], xmm0
        mov rbx, r11
        jmp ktcc_LBB223_180
ktcc_LBB223_179:
        lea rdi, [rbp - 168]
        call cstr_free
        mov r14d, dword[rbp - 48]
        xor ebx, ebx
        test r14d, r14d
        cmovg ebx, r14d
        mov r12, qword[rbp - 88]
ktcc_LBB223_180:
        lea rdi, [rbp - 2448]
        xor r13d, r13d
        lea r8, [rbp - 104]
        mov esi, r14d
        mov r15d, dword[rbp - 44]
        mov edx, r15d
        xor ecx, ecx
        mov r9d, r12d
        call asm_gen_code
        mov rdi, qword[tcc_state]
        mov rsi, qword[rbp - 72]
        mov edx, dword[rbp - 80]
        dec edx
        call tcc_assemble_inline
        call next
        push 1
        pop rcx
        lea rdi, [rbp - 2448]
        mov esi, r14d
        mov edx, r15d
        lea r8, [rbp - 104]
        mov r9d, r12d
        call asm_gen_code
        imul rbx, rbx, 72
ktcc_LBB223_181:
        cmp rbx, r13
        je ktcc_LBB223_183
        mov rdi, qword[rbp + r13 - 2440]
        call free
        call vpop
        add r13, 72
        jmp ktcc_LBB223_181
ktcc_LBB223_183:
        lea rdi, [rbp - 80]
        call cstr_free
        add rsp, 2408
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB223_184:
        movsx esi, dl
        lea rdi, [ktcc_L_str_267]
        jmp ktcc_LBB223_185
ktcc_LBB223_186:
        lea rdi, [ktcc_L_str_262]
        mov esi, r10d
        jmp ktcc_LBB223_193
ktcc_LBB223_187:
        lea rdi, [ktcc_L_str_263]
        jmp ktcc_LBB223_191
ktcc_LBB223_188:
        lea rdi, [ktcc_L_str_268]
        jmp ktcc_LBB223_191
ktcc_LBB223_189:
        lea rdi, [ktcc_L_str_264]
        mov esi, eax
ktcc_LBB223_185:
        xor eax, eax
        call tcc_error
ktcc_LBB223_190:
        lea rdi, [ktcc_L_str_266]
        jmp ktcc_LBB223_191
ktcc_LBB223_192:
        lea rdi, [ktcc_L_str_265]
ktcc_LBB223_193:
        mov rdx, rbx
        xor eax, eax
        call tcc_error
ktcc_LBB223_194:
        lea rdi, [ktcc_L_str_270]
ktcc_LBB223_191:
        xor eax, eax
        call tcc_error
ktcc_LBB223_195:
        lea rdi, [ktcc_L_str_206]
        call expect
ktcc_LBB223_196:
        lea rdi, [ktcc_L_str_205]
        call expect
ktcc_LBB223_197:
        lea rdi, [ktcc_L_str_272]
        jmp ktcc_LBB223_191
ktcc_LBB223_198:
        lea rdi, [ktcc_L_str_261]
        mov rsi, rbx
        xor eax, eax
        call tcc_error
gen_vla_sp_restore:
        push rbp
        mov rbp, rsp
        mov r8d, edi
        push 4
        pop rsi
        push 50
        pop rdx
        mov edi, 139
        xor ecx, ecx
        pop rbp
        jmp gen_modrm64
decl:
        push rbp
        mov rbp, rsp
        xor esi, esi
        pop rbp
        jmp decl0
gen_function:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 568
        mov r14, rdi
        mov al, byte[nocode_wanted]
        mov byte[rbp - 41], al
        mov byte[nocode_wanted], 0
        mov rsi, qword[cur_text_section]
        mov rax, qword[rsi]
        mov dword[ind], eax
        movsxd rdx, eax
        xor ecx, ecx
        call put_extern_sym
        mov edi, dword[r14]
        xor esi, esi
        call get_tok_str
        mov qword[funcname], rax
        or dword[vla_sp_loc], -1
        mov ecx, dword[ind]
        or dword[vla_sp_root_loc], -1
        mov dword[func_ind], ecx
        mov rcx, qword[tcc_state]
        cmp dword[rcx + 108], 0
        je ktcc_LBB226_2
        mov r8d, dword[r14 + 24]
        shr r8d, 3
        and r8d, 32
        or r8d, 70
        lea rdx, [ktcc_L_str_248]
        lea rbx, [rbp - 608]
        mov esi, 512
        mov rdi, rbx
        mov rcx, rax
        xor eax, eax
        call snprintf
        mov rax, qword[kt_file]
        mov edx, dword[rax + 32]
        mov r8d, dword[r14 + 16]
        push 36
        pop rsi
        mov rdi, rbx
        xor ecx, ecx
        call put_stabs_r
        mov rax, qword[kt_file]
        mov esi, dword[rax + 32]
        push 68
        pop rdi
        xor edx, edx
        call put_stabn
        and dword[last_ind], 0
        and dword[last_line_num], 0
ktcc_LBB226_2:
        lea rdi, [local_stack]
        xor r12d, r12d
        mov esi, 536870912
        xor edx, edx
        xor ecx, ecx
        call sym_push2
        and dword[loc], 0
        mov eax, dword[ind]
        add eax, 11
        mov dword[ind], eax
        cdqe
        mov qword[func_sub_sp_offset], rax
        mov qword[rbp - 80], r14
        mov r14, qword[r14 + 32]
        cmp qword[r14 + 16], 3
        jne ktcc_LBB226_18
        push 16
        pop rax
        mov qword[rbp - 72], rax
        mov qword[rbp - 64], 0
        lea r13, [rbp - 608]
        lea rbx, [rbp - 48]
        xor r15d, r15d
ktcc_LBB226_4:
        mov r14, qword[r14 + 40]
        test r14, r14
        je ktcc_LBB226_12
        lea rdi, [r14 + 24]
        xor esi, esi
        lea rdx, [rbp - 52]
        mov rcx, r13
        mov r8, rbx
        call classify_x86_64_arg
        cmp eax, 3
        jne ktcc_LBB226_6
        add r15d, dword[rbp - 48]
        cmp r15d, 9
        jl ktcc_LBB226_4
        push 8
        pop r15
        jmp ktcc_LBB226_7
ktcc_LBB226_6:
        cmp eax, 2
        jne ktcc_LBB226_7
        mov rax, qword[rbp - 64]
        add eax, dword[rbp - 48]
        mov qword[rbp - 64], rax
        cmp eax, 9
        jl ktcc_LBB226_4
        push 8
        pop rax
        mov qword[rbp - 64], rax
ktcc_LBB226_7:
        mov eax, dword[rbp - 608]
        mov rcx, qword[rbp - 72]
        add ecx, eax
        dec ecx
        neg eax
        and eax, ecx
        add eax, dword[rbp - 52]
        mov qword[rbp - 72], rax
        jmp ktcc_LBB226_4
ktcc_LBB226_12:
        add dword[loc], -16
        mov edi, 15746503
        call o
        mov rdi, qword[rbp - 64]
        shl edi, 3
        call gen_le32
        mov edi, 16008647
        call o
        shl r15d, 4
        add r15d, 48
        mov edi, r15d
        call gen_le32
        mov edi, 16270791
        call o
        mov rdi, qword[rbp - 72]
        call gen_le32
        push 7
        pop rbx
        push 50
        pop r14
ktcc_LBB226_13:
        cmp ebx, -1
        je ktcc_LBB226_14
        add dword[loc], -16
        mov edi, 14028646
        call o
        mov ecx, dword[loc]
        mov edi, ebx
        mov esi, r14d
        xor edx, edx
        call gen_modrm
        mov edi, 8767304
        call o
        mov edi, dword[loc]
        add edi, 8
        call gen_le32
        xor edi, edi
        call gen_le32
        dec ebx
        jmp ktcc_LBB226_13
ktcc_LBB226_14:
        push 5
        pop rbx
        mov r14, qword[rbp - 80]
ktcc_LBB226_15:
        cmp ebx, -1
        je ktcc_LBB226_17
        mov edi, ebx
        call push_arg_reg
        dec ebx
        jmp ktcc_LBB226_15
ktcc_LBB226_17:
        mov r14, qword[r14 + 32]
ktcc_LBB226_18:
        movups xmm0, dqword[r14 + 24]
        movups dqword[func_vt], xmm0
        lea rdi, [func_vt]
        lea rdx, [rbp - 52]
        lea rcx, [rbp - 608]
        lea r8, [rbp - 48]
        xor esi, esi
        call classify_x86_64_arg
        cmp eax, 1
        jne ktcc_LBB226_20
        xor edi, edi
        call push_arg_reg
        mov eax, dword[loc]
        mov dword[func_vc], eax
        push 1
        pop r12
ktcc_LBB226_20:
        mov rax, qword[rbp - 80]
        add rax, 24
        mov qword[rbp - 96], rax
        push 16
        pop rax
        mov qword[rbp - 64], rax
        lea r15, [rbp - 608]
        xor r13d, r13d
        xor ebx, ebx
ktcc_LBB226_21:
        mov r14, qword[r14 + 40]
        test r14, r14
        je ktcc_LBB226_40
        lea rdi, [r14 + 24]
        mov qword[rbp - 72], rdi
        xor esi, esi
        lea rdx, [rbp - 52]
        mov rcx, r15
        lea r8, [rbp - 48]
        call classify_x86_64_arg
        cmp eax, 1
        je ktcc_LBB226_32
        cmp eax, 2
        je ktcc_LBB226_33
        cmp eax, 4
        je ktcc_LBB226_32
        cmp eax, 3
        jne ktcc_LBB226_26
        mov r15d, dword[rbp - 48]
        lea eax, [r15 + rbx]
        cmp eax, 8
        jg ktcc_LBB226_38
        mov qword[rbp - 88], r12
        lea eax, [8*r15]
        mov ecx, dword[loc]
        sub ecx, eax
        mov dword[loc], ecx
        test r15d, r15d
        mov eax, 0
        cmovle r15d, eax
        mov r13d, ecx
ktcc_LBB226_29:
        sub r15d, 1
        jb ktcc_LBB226_30
        mov edi, 14028646
        mov r12, rcx
        call o
        mov edi, ebx
        push 50
        pop rsi
        xor edx, edx
        mov ecx, r13d
        call gen_modrm
        mov rcx, r12
        inc ebx
        add r13d, 8
        jmp ktcc_LBB226_29
ktcc_LBB226_32:
        mov ecx, dword[rbp - 608]
        mov rax, qword[rbp - 64]
        add eax, ecx
        dec eax
        neg ecx
        and ecx, eax
        mov eax, dword[rbp - 52]
        add eax, ecx
        mov qword[rbp - 64], rax
        jmp ktcc_LBB226_39
ktcc_LBB226_33:
        mov r15d, dword[rbp - 48]
        lea eax, [r15 + r12]
        cmp eax, 6
        jg ktcc_LBB226_38
        mov qword[rbp - 88], r14
        lea eax, [8*r15]
        mov ecx, dword[loc]
        sub ecx, eax
        mov dword[loc], ecx
        test r15d, r15d
        mov eax, 0
        cmovle r15d, eax
        mov r13d, ecx
ktcc_LBB226_35:
        sub r15d, 1
        jb ktcc_LBB226_36
        movsxd r12, r12d
        lea rax, [arg_regs]
        movzx esi, byte[r12 + rax]
        mov edi, 137
        push 50
        pop rdx
        mov r14, r12
        mov r12, rcx
        xor ecx, ecx
        mov r8d, r13d
        call gen_modrm64
        mov rcx, r12
        mov r12, r14
        inc r12d
        add r13d, 8
        jmp ktcc_LBB226_35
ktcc_LBB226_38:
        mov ecx, dword[rbp - 608]
        mov rax, qword[rbp - 64]
        add eax, ecx
        dec eax
        neg ecx
        and ecx, eax
        mov eax, dword[rbp - 52]
        add eax, ecx
        mov qword[rbp - 64], rax
        lea r15, [rbp - 608]
        jmp ktcc_LBB226_39
ktcc_LBB226_26:
        mov rcx, r13
        jmp ktcc_LBB226_39
ktcc_LBB226_36:
        lea r15, [rbp - 608]
        mov r14, qword[rbp - 88]
        jmp ktcc_LBB226_39
ktcc_LBB226_30:
        lea r15, [rbp - 608]
        mov r12, qword[rbp - 88]
ktcc_LBB226_39:
        mov rsi, qword[rbp - 72]
        mov edi, dword[r14]
        mov eax, -536870913
        and edi, eax
        mov edx, 306
        mov r13, rcx
        call sym_push
        jmp ktcc_LBB226_21
ktcc_LBB226_40:
        and dword[rsym], 0
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call block
        mov edi, dword[rsym]
        call gsym
        mov edi, 201
        call o
        mov edi, 195
        call o
        push 15
        pop rbx
        sub ebx, dword[loc]
        and ebx, -16
        movsxd r14, dword[ind]
        mov eax, dword[func_sub_sp_offset]
        add eax, -11
        mov dword[ind], eax
        mov edi, -443987883
        call o
        mov edi, 15499592
        call o
        mov edi, ebx
        call gen_le32
        mov dword[ind], r14d
        mov rax, qword[cur_text_section]
        mov qword[rax], r14
        lea rdi, [global_label_stack]
        xor esi, esi
        call label_pop
        and qword[scope_stack_bottom], 0
        lea rdi, [local_stack]
        xor esi, esi
        call sym_pop
        mov ebx, dword[ind]
        sub ebx, dword[func_ind]
        movsxd rax, ebx
        mov rcx, qword[symtab_section]
        mov r14, qword[rbp - 80]
        imul rdx, qword[r14 + 16], 24
        mov rcx, qword[rcx + 8]
        mov qword[rcx + rdx + 16], rax
        test byte[r14 + 26], 1
        je ktcc_LBB226_42
        mov rdi, r14
        call weaken_symbol
ktcc_LBB226_42:
        mov rdi, r14
        mov rsi, qword[rbp - 96]
        call apply_visibility
        mov rax, qword[tcc_state]
        cmp dword[rax + 108], 0
        je ktcc_LBB226_44
        push 36
        pop rdi
        xor esi, esi
        mov edx, ebx
        call put_stabn
ktcc_LBB226_44:
        and qword[cur_text_section], 0
        lea rax, [ktcc_L_str_16]
        and dword[ind], 0
        mov qword[funcname], rax
        mov dword[func_vt], 3
        mov al, byte[rbp - 41]
        and al, 1
        mov byte[nocode_wanted], al
        call check_vstack
        add rsp, 568
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
put_extern_sym2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 296
        mov r14, rdi
        xor r13d, r13d
        mov r9d, 0
        test rsi, rsi
        je ktcc_LBB227_4
        cmp rsi, 1
        jne ktcc_LBB227_3
        mov r9d, 65521
        jmp ktcc_LBB227_4
ktcc_LBB227_3:
        mov r9d, dword[rsi + 28]
ktcc_LBB227_4:
        mov eax, dword[r14 + 24]
        mov esi, eax
        and esi, 15
        xor edi, edi
        cmp esi, 3
        setne dil
        cmp esi, 6
        push 2
        pop rbx
        cmovne ebx, edi
        mov esi, eax
        shr esi, 12
        and esi, 16
        add esi, 16
        bt eax, 8
        cmovae r13d, esi
        mov rax, qword[r14 + 16]
        test rax, rax
        je ktcc_LBB227_5
        mov rsi, qword[symtab_section]
        mov rsi, qword[rsi + 8]
        imul rax, rax, 24
        mov qword[rsi + rax + 8], rdx
        mov qword[rsi + rax + 16], rcx
        mov word[rsi + rax + 6], r9w
        jmp ktcc_LBB227_12
ktcc_LBB227_5:
        mov dword[rbp - 44], r9d
        mov qword[rbp - 56], rdx
        mov qword[rbp - 64], rcx
        mov edi, dword[r14]
        xor esi, esi
        mov r12d, r8d
        call get_tok_str
        mov ecx, dword[r14 + 24]
        mov r15d, ecx
        shr r15d, 19
        and r15d, 3
        bt ecx, 8
        mov ecx, 0
        cmovb r15d, ecx
        test r12d, r12d
        je ktcc_LBB227_8
        mov rcx, qword[tcc_state]
        cmp dword[rcx + 68], 0
        je ktcc_LBB227_8
        lea rdi, [rbp - 319]
        mov byte[rdi - 1], 95
        mov esi, 255
        mov rdx, rax
        call pstrcpy
        lea rax, [rbp - 320]
ktcc_LBB227_8:
        mov edi, dword[r14 + 4]
        test edi, edi
        je ktcc_LBB227_10
        xor esi, esi
        call get_tok_str
ktcc_LBB227_10:
        or r13d, ebx
        mov rdi, qword[symtab_section]
        mov qword[rsp], rax
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rbp - 64]
        mov ecx, r13d
        mov r8d, r15d
        mov r9d, dword[rbp - 44]
        call add_elf_sym
        cdqe
        mov qword[r14 + 16], rax
ktcc_LBB227_12:
        add rsp, 296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
parse_asm_str:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        push 40
        pop rdi
        call skip
        cmp dword[tok], 185
        jne ktcc_LBB228_5
        mov rdi, rbx
        call cstr_new
        push -1
        pop r14
ktcc_LBB228_2:
        cmp dword[tok], 185
        jne ktcc_LBB228_4
        mov rsi, qword[tokc+8]
        mov rdi, rbx
        mov edx, r14d
        call cstr_cat
        call next
        jmp ktcc_LBB228_2
ktcc_LBB228_4:
        mov rdi, rbx
        xor esi, esi
        pop rbx
        pop r14
        pop rbp
        jmp cstr_ccat
ktcc_LBB228_5:
        lea rdi, [ktcc_L_str_206]
        call expect
tcc_assemble_inline:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        mov r12d, dword[parse_flags]
        mov r13, qword[macro_ptr]
        lea rsi, [ktcc_L_str_207]
        call tcc_open_bf
        mov edi, 1088
        add rdi, qword[kt_file]
        movsxd rdx, ebx
        mov rsi, r14
        call memcpy
        and qword[macro_ptr], 0
        mov rdi, r15
        xor esi, esi
        call tcc_assemble_internal
        call tcc_close
        mov dword[parse_flags], r12d
        mov qword[macro_ptr], r13
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tcc_assemble_internal:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 600
        mov rbx, rdi
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        movzx eax, byte[rax]
        mov dword[kt_ch], eax
        mov dword[tok_flags], 3
        cmp esi, 1
        push 73
        pop rax
        sbb eax, 0
        mov dword[parse_flags], eax
        call next
        lea rax, [rbx + 3072]
        mov qword[rbp - 72], rax
ktcc_LBB230_1:
        push 1
        pop r13
        lea r15, [rbp - 640]
        push 10
        pop r14
        mov r12d, dword[tok]
        cmp r12d, -1
        je ktcc_LBB230_354
        or byte[parse_flags], 4
ktcc_LBB230_3:
        cmp r12d, 35
        je ktcc_LBB230_14
        lea eax, [r12 - 398]
        cmp eax, 30
        jbe ktcc_LBB230_17
        cmp r12d, 190
        jne ktcc_LBB230_8
        mov rdi, qword[tokc+8]
        mov qword[rbp - 640], rdi
        mov rsi, r15
        mov edx, r14d
        call strtoul
        mov rcx, qword[rbp - 640]
        cmp byte[rcx], 0
        jne ktcc_LBB230_362
        mov edi, eax
        call asm_get_local_label_name
        mov rdi, rbx
        mov esi, eax
        mov edx, r13d
        call asm_new_label
        call next
        push 58
        pop rdi
        call skip
        jmp ktcc_LBB230_13
ktcc_LBB230_8:
        cmp r12d, 256
        jl ktcc_LBB230_250
        call next
        mov eax, dword[tok]
        cmp eax, 61
        je ktcc_LBB230_12
        cmp eax, 58
        jne ktcc_LBB230_65
        mov rdi, rbx
        mov esi, r12d
        xor edx, edx
        call asm_new_label
        call next
        jmp ktcc_LBB230_13
ktcc_LBB230_12:
        call next
        mov rdi, rbx
        call asm_int_expr
        mov rdi, rbx
        mov esi, r12d
        xor edx, edx
        mov ecx, 65521
        mov r8d, eax
        call asm_new_label1
ktcc_LBB230_13:
        mov r12d, dword[tok]
        jmp ktcc_LBB230_3
ktcc_LBB230_14:
        push 35
        pop rax
ktcc_LBB230_15:
        cmp eax, 10
        je ktcc_LBB230_250
        call next
        mov eax, dword[tok]
        jmp ktcc_LBB230_15
ktcc_LBB230_17:
        mov r14, qword[cur_text_section]
        lea eax, [r12 - 400]
        cmp eax, 4
        jb ktcc_LBB230_123
        lea eax, [r12 - 408]
        cmp eax, 4
        jb ktcc_LBB230_44
        lea eax, [r12 - 404]
        cmp eax, 3
        jb ktcc_LBB230_52
        lea eax, [r12 - 415]
        cmp eax, 3
        jb ktcc_LBB230_131
        lea eax, [r12 - 426]
        cmp eax, 2
        jb ktcc_LBB230_148
        cmp r12d, 398
        je ktcc_LBB230_172
        cmp r12d, 399
        je ktcc_LBB230_147
        cmp r12d, 407
        je ktcc_LBB230_170
        cmp r12d, 412
        je ktcc_LBB230_207
        cmp r12d, 413
        je ktcc_LBB230_209
        cmp r12d, 414
        je ktcc_LBB230_194
        cmp r12d, 418
        je ktcc_LBB230_205
        cmp r12d, 419
        je ktcc_LBB230_185
        cmp r12d, 420
        je ktcc_LBB230_190
        cmp r12d, 422
        je ktcc_LBB230_200
        cmp r12d, 423
        je ktcc_LBB230_59
        cmp r12d, 424
        je ktcc_LBB230_236
        cmp r12d, 425
        je ktcc_LBB230_147
        cmp r12d, 428
        jne ktcc_LBB230_383
        call next
        mov byte[rbp - 640], 0
ktcc_LBB230_37:
        mov edi, dword[tok]
        cmp edi, 185
        je ktcc_LBB230_42
        cmp edi, 10
        je ktcc_LBB230_248
        cmp edi, 44
        je ktcc_LBB230_242
        cmp edi, 59
        je ktcc_LBB230_248
        xor esi, esi
        call get_tok_str
        mov rdx, rax
        jmp ktcc_LBB230_43
ktcc_LBB230_42:
        mov rdx, qword[tokc+8]
ktcc_LBB230_43:
        mov rdi, r15
        mov esi, 256
        call pstrcat
        call next
        jmp ktcc_LBB230_37
ktcc_LBB230_44:
        call next
        mov r14d, dword[tok]
        mov edi, r14d
        call label_find
        test rax, rax
        jne ktcc_LBB230_46
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        xor edx, edx
        call label_push
        mov dword[rax + 24], 3
ktcc_LBB230_46:
        mov ecx, dword[rax + 24]
        cmp r12d, 411
        jne ktcc_LBB230_48
        or ecx, 1048576
        jmp ktcc_LBB230_50
ktcc_LBB230_48:
        and ecx, -257
        mov dword[rax + 24], ecx
        cmp r12d, 410
        jne ktcc_LBB230_51
        or ecx, 65536
ktcc_LBB230_50:
        mov dword[rax + 24], ecx
ktcc_LBB230_51:
        call next
        mov r15d, dword[tok]
        cmp r15d, 44
        je ktcc_LBB230_44
        jmp ktcc_LBB230_251
ktcc_LBB230_52:
        call next
        mov r15d, dword[tok]
ktcc_LBB230_53:
        cmp r15d, 185
        jne ktcc_LBB230_363
        cmp r12d, 406
        sete al
        mov r14, qword[tokc+8]
        mov r15d, dword[tokc]
        test r15d, r15d
        setg cl
        and cl, al
        movzx eax, cl
        sub r15d, eax
        test r15d, r15d
        mov eax, 0
        cmovle r15d, eax
        xor r13d, r13d
ktcc_LBB230_55:
        cmp r15, r13
        je ktcc_LBB230_57
        movzx edi, byte[r14 + r13]
        call g
        inc r13
        jmp ktcc_LBB230_55
ktcc_LBB230_57:
        call next
        mov r15d, dword[tok]
        cmp r15d, 185
        je ktcc_LBB230_53
        cmp r15d, 44
        jne ktcc_LBB230_251
        jmp ktcc_LBB230_52
ktcc_LBB230_59:
        call next
        mov rdi, qword[tokc+8]
        mov qword[rbp - 640], rdi
        cmp dword[tok], 190
        jne ktcc_LBB230_366
        lea rsi, [rbp - 640]
        xor edx, edx
        call strtoul
        mov r15, rax
        mov rax, qword[rbp - 640]
        cmp byte[rax], 0
        jne ktcc_LBB230_366
        call next
        cmp dword[r14 + 32], 8
        jne ktcc_LBB230_63
        add dword[ind], 8
        jmp ktcc_LBB230_64
ktcc_LBB230_63:
        mov edi, r15d
        call gen_le32
        shr r15, 32
        mov edi, r15d
        call gen_le32
ktcc_LBB230_64:
        mov r15d, dword[tok]
        cmp r15d, 44
        je ktcc_LBB230_59
        jmp ktcc_LBB230_251
ktcc_LBB230_65:
        lea eax, [r12 - 987]
        cmp eax, 8
        ja ktcc_LBB230_67
        push 59
        pop rdi
        call unget_tok
ktcc_LBB230_67:
        mov dword[rbp - 52], 0
        mov r14, r15
        lea r15, [segment_prefixes]
ktcc_LBB230_68:
        mov eax, dword[tok]
        cmp eax, 10
        je ktcc_LBB230_78
        cmp eax, 59
        je ktcc_LBB230_78
        cmp r13d, 4
        je ktcc_LBB230_365
        mov rdi, rbx
        mov rsi, r14
        call parse_operand
        mov eax, dword[tok]
        cmp eax, 58
        jne ktcc_LBB230_76
        cmp dword[r14], 512
        jne ktcc_LBB230_370
        cmp dword[rbp - 52], 0
        jne ktcc_LBB230_370
        movsx rax, byte[r14 + 4]
        movzx eax, byte[rax + r15]
        mov dword[rbp - 52], eax
        call next
        mov rdi, rbx
        mov rsi, r14
        call parse_operand
        test byte[r14 + 3], 64
        je ktcc_LBB230_369
        mov eax, dword[tok]
ktcc_LBB230_76:
        cmp eax, 44
        jne ktcc_LBB230_79
        add r14, 24
        call next
        inc r13d
        jmp ktcc_LBB230_68
ktcc_LBB230_78:
        dec r13d
ktcc_LBB230_79:
        lea eax, [r12 + 1]
        mov dword[rbp - 44], eax
        mov esi, r13d
        lea r15, [asm_instrs]
        push 1
        pop r10
        lea r11, [reg_to_size]
        push 14
        pop r14
ktcc_LBB230_80:
        movzx edx, word[r15]
        test edx, edx
        je ktcc_LBB230_149
        movzx eax, word[r15 + 4]
        bt eax, 11
        mov dword[rbp - 48], eax
        mov qword[rbp - 64], rdx
        jb ktcc_LBB230_88
        bt eax, 9
        jb ktcc_LBB230_90
        test al, al
        js ktcc_LBB230_91
        test al, 64
        jne ktcc_LBB230_109
        test al, 2
        jne ktcc_LBB230_111
        bt eax, 12
        jb ktcc_LBB230_112
        cmp r12d, edx
        je ktcc_LBB230_110
        jmp ktcc_LBB230_114
ktcc_LBB230_88:
        mov ecx, r12d
        sub ecx, edx
        xor edi, edi
        mov eax, ecx
        xor edx, edx
        push 6
        pop r8
        div r8d
        cmp ecx, 47
        ja ktcc_LBB230_114
        test edx, edx
        je ktcc_LBB230_94
        jmp ktcc_LBB230_114
ktcc_LBB230_90:
        mov eax, r12d
        sub eax, edx
        setae cl
        add edx, 40
        jmp ktcc_LBB230_92
ktcc_LBB230_91:
        mov eax, r12d
        sub eax, edx
        setae cl
        add edx, 35
ktcc_LBB230_92:
        cmp r12d, edx
        setb dl
        and dl, cl
        cmp dl, 1
        jne ktcc_LBB230_114
        xor edx, edx
        push 5
        pop rcx
        div ecx
        mov edi, edx
ktcc_LBB230_94:
        movzx eax, byte[r15 + 6]
        cmp r13d, eax
        jne ktcc_LBB230_114
        lea rax, [rbp - 640]
        xor edx, edx
ktcc_LBB230_96:
        cmp rsi, rdx
        je ktcc_LBB230_115
        movzx r8d, byte[r15 + rdx + 7]
        mov ecx, r8d
        and ecx, 31
        cmp ecx, 23
        je ktcc_LBB230_107
        cmp ecx, 27
        je ktcc_LBB230_103
        cmp ecx, 25
        je ktcc_LBB230_105
        cmp ecx, 26
        je ktcc_LBB230_104
        cmp ecx, 24
        jne ktcc_LBB230_106
        push 15
        pop r9
        jmp ktcc_LBB230_108
ktcc_LBB230_103:
        mov r9d, 24576
        jmp ktcc_LBB230_108
ktcc_LBB230_104:
        mov r9d, 57344
        jmp ktcc_LBB230_108
ktcc_LBB230_105:
        mov r9d, r14d
        jmp ktcc_LBB230_108
ktcc_LBB230_106:
        mov r9d, r10d
        shl r9d, cl
        jmp ktcc_LBB230_108
ktcc_LBB230_107:
        mov r9d, 59392
ktcc_LBB230_108:
        mov ecx, r9d
        or ecx, 1073741824
        test r8b, r8b
        cmovns ecx, r9d
        mov dword[rbp + 4*rdx - 112], ecx
        inc rdx
        test dword[rax], ecx
        lea rax, [rax + 24]
        jne ktcc_LBB230_96
        jmp ktcc_LBB230_114
ktcc_LBB230_109:
        cmp r12d, edx
        setae al
        lea ecx, [rdx + 30]
        cmp r12d, ecx
        setb cl
        test al, cl
        je ktcc_LBB230_114
ktcc_LBB230_110:
        xor edi, edi
        jmp ktcc_LBB230_94
ktcc_LBB230_111:
        mov edi, r12d
        sub edi, edx
        setae al
        lea ecx, [rdx + 5]
        cmp r12d, ecx
        setb cl
        and cl, al
        cmp cl, 1
        je ktcc_LBB230_94
        jmp ktcc_LBB230_114
ktcc_LBB230_112:
        cmp r12d, edx
        setae al
        lea ecx, [rdx + 4]
        cmp r12d, ecx
        setb cl
        and cl, al
        cmp cl, 1
        jne ktcc_LBB230_114
        mov edi, dword[rbp - 44]
        sub edi, dword[rbp - 64]
        jmp ktcc_LBB230_94
ktcc_LBB230_114:
        add r15, 10
        jmp ktcc_LBB230_80
ktcc_LBB230_115:
        mov r8d, edi
        cmp edi, 4
        jne ktcc_LBB230_140
        lea rax, [rbp - 640]
        xor ecx, ecx
        push 4
        pop r8
ktcc_LBB230_117:
        cmp r8d, 4
        jne ktcc_LBB230_135
        cmp rcx, rsi
        jae ktcc_LBB230_135
        mov edx, dword[rax]
        push 4
        pop r8
        and rdx, 15
        je ktcc_LBB230_122
        test byte[rbp + 4*rcx - 110], 12
        jne ktcc_LBB230_122
        movzx r8d, byte[rdx + r11]
ktcc_LBB230_122:
        inc rcx
        add rax, 24
        jmp ktcc_LBB230_117
ktcc_LBB230_123:
        call next
        mov rdi, rbx
        call asm_int_expr
        cmp r12d, 400
        je ktcc_LBB230_127
        cmp r12d, 401
        jne ktcc_LBB230_153
        cmp eax, 31
        jae ktcc_LBB230_378
        mov ecx, eax
        push 1
        pop rax
        shl eax, cl
ktcc_LBB230_127:
        test eax, eax
        js ktcc_LBB230_373
        lea ecx, [rax - 1]
        and ecx, eax
        jne ktcc_LBB230_373
        mov ecx, dword[ind]
        lea edx, [rax + rcx]
        dec edx
        mov r15d, eax
        neg r15d
        and r15d, edx
        sub r15d, ecx
        cmp dword[r14 + 44], eax
        jge ktcc_LBB230_154
        mov dword[r14 + 44], eax
        jmp ktcc_LBB230_154
ktcc_LBB230_131:
        call next
        mov eax, dword[tok]
        cmp eax, 10
        je ktcc_LBB230_146
        cmp eax, 59
        je ktcc_LBB230_146
        mov rdi, rbx
        call asm_int_expr
        mov r14d, eax
        call next
        test r14d, r14d
        je ktcc_LBB230_146
        mov edi, r12d
        xor esi, esi
        call get_tok_str
        mov rdi, r15
        lea rsi, [ktcc_L_str_217]
        mov rdx, rax
        mov ecx, r14d
        xor eax, eax
        call sprintf
        jmp ktcc_LBB230_249
ktcc_LBB230_135:
        cmp r8d, 4
        jne ktcc_LBB230_140
        cmp r12d, 659
        je ktcc_LBB230_138
        cmp r12d, 655
        jne ktcc_LBB230_375
ktcc_LBB230_138:
        test byte[rbp - 639], -46
        je ktcc_LBB230_375
        bt dword[rbp - 48], 8
        push 102
        pop rdi
        push 2
        pop rax
        mov r14d, eax
        mov dword[rbp - 44], eax
        jb ktcc_LBB230_157
        jmp ktcc_LBB230_158
ktcc_LBB230_140:
        push 102
        pop rdi
        mov r14d, r10d
        mov dword[rbp - 44], r8d
        cmp r8d, 1
        je ktcc_LBB230_157
        bt dword[rbp - 48], 8
        jb ktcc_LBB230_156
        cmp dword[rbp - 44], 3
        jne ktcc_LBB230_158
        cmp r12d, 659
        je ktcc_LBB230_145
        push 72
        pop rdi
        push 3
        pop r14
        cmp r12d, 655
        jne ktcc_LBB230_157
ktcc_LBB230_145:
        test byte[rbp - 640], 8
        push 72
        pop rdi
        push 3
        pop rax
        mov r14d, eax
        mov dword[rbp - 44], eax
        je ktcc_LBB230_157
        jmp ktcc_LBB230_158
ktcc_LBB230_146:
        mov edi, r12d
        xor esi, esi
        call get_tok_str
        mov rdi, r15
        lea rsi, [ktcc_L_str_71]
        mov rdx, rax
        xor eax, eax
        call sprintf
        jmp ktcc_LBB230_249
ktcc_LBB230_147:
        xor r12d, r12d
        mov dword[rbp - 48], 0
        push 2
        jmp ktcc_LBB230_173
ktcc_LBB230_148:
        mov r12b, 1
        mov dword[rbp - 48], 0
        push 4
        jmp ktcc_LBB230_173
ktcc_LBB230_149:
        lea eax, [r12 - 953]
        cmp eax, 88
        ja ktcc_LBB230_376
        mov eax, eax
        lea rcx, [op0_codes]
        movzx r14d, word[rcx + 2*rax]
        cmp r14d, 256
        jb ktcc_LBB230_152
        mov edi, r14d
        shr edi, 8
        call g
ktcc_LBB230_152:
        mov edi, r14d
        call g
        jmp ktcc_LBB230_250
ktcc_LBB230_153:
        mov r15d, eax
ktcc_LBB230_154:
        xor r12d, r12d
        cmp dword[tok], 44
        jne ktcc_LBB230_202
        call next
        mov rdi, rbx
        call asm_int_expr
        mov r12d, eax
        jmp ktcc_LBB230_202
ktcc_LBB230_156:
        mov r14d, dword[rbp - 44]
ktcc_LBB230_157:
        call g
        mov dword[rbp - 44], r14d
ktcc_LBB230_158:
        mov r14d, dword[rbp - 48]
        test r14b, 32
        je ktcc_LBB230_160
        mov edi, 155
        call g
ktcc_LBB230_160:
        mov edi, dword[rbp - 52]
        test edi, edi
        je ktcc_LBB230_162
        call g
ktcc_LBB230_162:
        movzx ecx, word[r15 + 2]
        mov eax, ecx
        and eax, -3
        cmp ax, 105
        sete al
        cmp r13d, 2
        sete dl
        and dl, al
        cmp dl, 1
        jne ktcc_LBB230_164
        lea rdx, [rbp - 592]
        mov rax, qword[rdx - 8]
        mov qword[rdx + 16], rax
        movups xmm0, dqword[rdx - 24]
        movups dqword[rdx], xmm0
        mov eax, dword[rbp - 108]
        mov dword[rbp - 104], eax
        push 3
        pop rdx
        mov eax, ecx
        mov r8, qword[rbp - 64]
        jmp ktcc_LBB230_262
ktcc_LBB230_164:
        xor edx, edx
        cmp ecx, 205
        mov r8, qword[rbp - 64]
        jne ktcc_LBB230_167
        cmp dword[rbp - 632], 3
        jne ktcc_LBB230_167
        mov eax, 204
        cmp qword[rbp - 624], 0
        je ktcc_LBB230_262
ktcc_LBB230_167:
        mov eax, ecx
        and eax, -2
        cmp ax, 6
        jne ktcc_LBB230_220
        movsx esi, byte[rbp - 636]
        lea eax, [8*rsi]
        cmp esi, 4
        jl ktcc_LBB230_237
        add eax, ecx
        add eax, 3962
        jmp ktcc_LBB230_262
ktcc_LBB230_170:
        mov byte[rbp - 640], 0
        call next
        mov edi, dword[tok]
        cmp edi, 185
        jne ktcc_LBB230_222
        mov rdx, qword[tokc+8]
        jmp ktcc_LBB230_223
ktcc_LBB230_172:
        mov al, 1
        mov dword[rbp - 48], eax
        xor r12d, r12d
        push 1
ktcc_LBB230_173:
        pop r13
        call next
ktcc_LBB230_175:
        mov rdi, rbx
        mov rsi, r15
        call asm_expr_sum
        cmp dword[r14 + 32], 8
        jne ktcc_LBB230_177
        add dword[ind], r13d
        jmp ktcc_LBB230_183
ktcc_LBB230_177:
        test r12b, r12b
        je ktcc_LBB230_179
        mov rdi, r15
        call gen_expr32
        jmp ktcc_LBB230_183
ktcc_LBB230_179:
        cmp qword[rbp - 632], 0
        jne ktcc_LBB230_368
        mov edi, dword[rbp - 640]
        cmp byte[rbp - 48], 0
        je ktcc_LBB230_182
        call g
        jmp ktcc_LBB230_183
ktcc_LBB230_182:
        call gen_le16
ktcc_LBB230_183:
        mov r15d, dword[tok]
        cmp r15d, 44
        jne ktcc_LBB230_251
        call next
        lea r15, [rbp - 640]
        jmp ktcc_LBB230_175
ktcc_LBB230_185:
        call next
        mov rdi, rbx
        call asm_int_expr
        test eax, eax
        js ktcc_LBB230_380
        mov r14d, eax
        xor r12d, r12d
        cmp dword[tok], 44
        push 1
        pop r15
        mov eax, 0
        jne ktcc_LBB230_255
        call next
        mov rdi, rbx
        call asm_int_expr
        test eax, eax
        js ktcc_LBB230_386
        mov r15d, eax
        cmp eax, 8
        push 8
        pop rax
        cmovae r15d, eax
        cmp dword[tok], 44
        jne ktcc_LBB230_254
        call next
        mov rdi, rbx
        call asm_int_expr
        jmp ktcc_LBB230_255
ktcc_LBB230_190:
        call next
        mov rdi, rbx
        call asm_int_expr
        mov r14d, eax
        xorps xmm0, xmm0
        movups dqword[rbp - 640], xmm0
        or dword[rbp - 624], -1
ktcc_LBB230_191:
        call next
        mov eax, dword[tok]
        cmp eax, 421
        je ktcc_LBB230_216
        cmp eax, -1
        je ktcc_LBB230_371
        mov rdi, r15
        call tok_str_add_tok
        jmp ktcc_LBB230_191
ktcc_LBB230_194:
        call next
        mov r15d, dword[tok]
        mov edi, r15d
        call label_find
        mov r14, rax
        test rax, rax
        jne ktcc_LBB230_196
        mov rdi, qword[rbp - 72]
        mov esi, r15d
        xor edx, edx
        call label_push
        mov r14, rax
        mov dword[rax + 24], 3
ktcc_LBB230_196:
        call next
        push 44
        pop rdi
        call skip
        mov edi, dword[tok]
        cmp edi, 37
        je ktcc_LBB230_225
        cmp edi, 64
        je ktcc_LBB230_225
        cmp edi, 185
        jne ktcc_LBB230_226
        mov r15, qword[tokc+8]
        jmp ktcc_LBB230_227
ktcc_LBB230_200:
        call next
        mov rdi, rbx
        call asm_int_expr
        mov r15d, eax
        sub r15d, dword[ind]
        jb ktcc_LBB230_379
        xor r12d, r12d
ktcc_LBB230_202:
        cmp dword[r14 + 32], 8
        mov eax, dword[ind]
        je ktcc_LBB230_204
        cdqe
        mov qword[r14], rax
        movsxd r13, r15d
        mov rdi, r14
        mov rsi, r13
        call section_ptr_add
        mov rdi, rax
        mov esi, r12d
        mov rdx, r13
        call memset
        mov eax, dword[ind]
ktcc_LBB230_204:
        add eax, r15d
        mov dword[ind], eax
        jmp ktcc_LBB230_250
ktcc_LBB230_205:
        call next
        mov rax, qword[last_text_section]
        test rax, rax
        je ktcc_LBB230_381
        mov rcx, qword[cur_text_section]
        movsxd rdx, dword[ind]
        mov qword[rcx], rdx
        mov qword[cur_text_section], rax
        mov eax, dword[rax]
        mov dword[ind], eax
        mov qword[last_text_section], rcx
        jmp ktcc_LBB230_250
ktcc_LBB230_207:
        mov byte[rbp - 640], 0
        call next
        mov edi, dword[tok]
        cmp edi, 185
        jne ktcc_LBB230_232
        mov rdx, qword[tokc+8]
        jmp ktcc_LBB230_233
ktcc_LBB230_209:
        call next
        mov r14d, dword[tok]
        mov edi, r14d
        call label_find
        test rax, rax
        je ktcc_LBB230_382
        cmp dword[rbx + 92], 0
        je ktcc_LBB230_212
        mov edi, r14d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_221]
        mov rsi, rax
        xor eax, eax
        call tcc_warning
ktcc_LBB230_212:
        call next
        push 44
        pop rdi
        call skip
ktcc_LBB230_213:
        mov r15d, dword[tok]
        cmp r15d, -1
        je ktcc_LBB230_251
        cmp r15d, 10
        je ktcc_LBB230_251
        call next
        jmp ktcc_LBB230_213
ktcc_LBB230_216:
        call next
        mov rdi, r15
        push -1
        pop rsi
        call tok_str_add
        mov rdi, r15
        xor esi, esi
        call tok_str_add
        mov rax, qword[kt_file]
        mov r12d, dword[rax + 32]
        mov r13, qword[macro_ptr]
        mov rcx, r15
        mov r15d, dword[tok]
        movaps xmm0, dqword[tokc]
        movaps dqword[rbp - 112], xmm0
        movaps xmm0, dqword[tokc+16]
        movaps dqword[rbp - 96], xmm0
        mov byte[rbp - 600], 0
        mov rax, qword[macro_stack]
        mov qword[rbp - 616], rax
        mov qword[rbp - 608], r13
        mov rax, qword[rbp - 640]
        mov qword[macro_ptr], rax
        mov qword[macro_stack], rcx
ktcc_LBB230_217:
        test r14d, r14d
        jle ktcc_LBB230_219
        dec r14d
        mov esi, dword[parse_flags]
        and esi, 1
        mov rdi, rbx
        call tcc_assemble_internal
        mov rax, qword[rbp - 640]
        mov qword[macro_ptr], rax
        jmp ktcc_LBB230_217
ktcc_LBB230_219:
        call end_macro
        mov rax, qword[kt_file]
        mov dword[rax + 32], r12d
        mov qword[macro_ptr], r13
        mov dword[tok], r15d
        movaps xmm0, dqword[rbp - 112]
        movaps xmm1, dqword[rbp - 96]
        movaps dqword[tokc], xmm0
        movaps dqword[tokc+16], xmm1
        jmp ktcc_LBB230_251
ktcc_LBB230_220:
        cmp cx, 5
        ja ktcc_LBB230_238
        lea eax, [r12 - 521]
        cdq
        push 5
        jmp ktcc_LBB230_240
ktcc_LBB230_222:
        xor esi, esi
        call get_tok_str
        mov rdx, rax
ktcc_LBB230_223:
        mov rdi, r15
        mov esi, 512
        call pstrcat
        cmp dword[rbx + 92], 0
        je ktcc_LBB230_236
        lea rdi, [ktcc_L_str_218]
        jmp ktcc_LBB230_235
ktcc_LBB230_225:
        call next
        mov edi, dword[tok]
ktcc_LBB230_226:
        xor esi, esi
        call get_tok_str
        mov r15, rax
ktcc_LBB230_227:
        mov rdi, r15
        lea rsi, [ktcc_L_str_222]
        call strcmp
        test eax, eax
        je ktcc_LBB230_231
        mov rdi, r15
        lea rsi, [ktcc_L_str_223]
        call strcmp
        test eax, eax
        je ktcc_LBB230_231
        cmp dword[rbx + 92], 0
        je ktcc_LBB230_236
        mov edi, dword[r14]
        xor esi, esi
        call get_tok_str
        mov edx, dword[r14 + 24]
        lea rdi, [ktcc_L_str_224]
        mov rsi, rax
        mov rcx, r15
        xor eax, eax
        call tcc_warning
        jmp ktcc_LBB230_236
ktcc_LBB230_231:
        mov eax, dword[r14 + 24]
        and eax, -16
        or eax, 6
        mov dword[r14 + 24], eax
        jmp ktcc_LBB230_236
ktcc_LBB230_232:
        xor esi, esi
        call get_tok_str
        mov rdx, rax
ktcc_LBB230_233:
        mov rdi, r15
        mov esi, 256
        call pstrcat
        cmp dword[rbx + 92], 0
        je ktcc_LBB230_236
        lea rdi, [ktcc_L_str_219]
ktcc_LBB230_235:
        mov rsi, r15
        xor eax, eax
        call tcc_warning
ktcc_LBB230_236:
        call next
        jmp ktcc_LBB230_250
ktcc_LBB230_237:
        or eax, ecx
        jmp ktcc_LBB230_262
ktcc_LBB230_238:
        mov eax, r14d
        and eax, 2064
        cmp ax, 2048
        jne ktcc_LBB230_261
        mov eax, r12d
        sub eax, r8d
        cdq
        push 6
ktcc_LBB230_240:
        pop rsi
        idiv esi
        lea eax, [rcx + 8*rax]
        mov edx, r13d
        jmp ktcc_LBB230_262
ktcc_LBB230_242:
        call next
        cmp dword[tok], 185
        jne ktcc_LBB230_363
        call next
        cmp dword[tok], 44
        jne ktcc_LBB230_248
        call next
        mov eax, dword[tok]
        cmp eax, 64
        je ktcc_LBB230_246
        cmp eax, 37
        jne ktcc_LBB230_247
ktcc_LBB230_246:
        call next
ktcc_LBB230_247:
        call next
ktcc_LBB230_248:
        mov rax, qword[cur_text_section]
        mov qword[last_text_section], rax
ktcc_LBB230_249:
        mov rdi, rbx
        mov rsi, r15
        call use_section
ktcc_LBB230_250:
        mov r15d, dword[tok]
ktcc_LBB230_251:
        cmp r15d, 10
        je ktcc_LBB230_253
        cmp r15d, 59
        jne ktcc_LBB230_367
ktcc_LBB230_253:
        and byte[parse_flags], -5
        call next
        jmp ktcc_LBB230_1
ktcc_LBB230_254:
        xor eax, eax
ktcc_LBB230_255:
        mov byte[rbp - 640], al
        mov byte[rbp - 639], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rbp - 638], cl
        shr eax, 24
        mov byte[rbp - 637], al
        and dword[rbp - 636], 0
        mov r15d, r15d
ktcc_LBB230_256:
        cmp r12d, r14d
        je ktcc_LBB230_250
        xor r13d, r13d
ktcc_LBB230_258:
        cmp r15, r13
        je ktcc_LBB230_260
        movzx edi, byte[rbp + r13 - 640]
        call g
        inc r13
        jmp ktcc_LBB230_258
ktcc_LBB230_260:
        inc r12d
        jmp ktcc_LBB230_256
ktcc_LBB230_261:
        mov edx, r13d
        mov eax, ecx
ktcc_LBB230_262:
        mov r13d, edx
        test r14b, 8
        jne ktcc_LBB230_264
        mov esi, dword[rbp - 44]
        jmp ktcc_LBB230_269
ktcc_LBB230_264:
        lea rdx, [rbp - 660]
        xor esi, esi
ktcc_LBB230_265:
        cmp r13, rsi
        je ktcc_LBB230_268
        movzx edi, word[rbp + 4*rsi - 112]
        inc rsi
        add rdx, 24
        test di, 1039
        je ktcc_LBB230_265
        movsx edx, byte[rdx]
        add eax, edx
ktcc_LBB230_268:
        lea edx, [rax + 7]
        cmp ecx, 176
        cmovne edx, eax
        mov esi, dword[rbp - 44]
        test esi, esi
        cmovle edx, eax
        mov eax, edx
ktcc_LBB230_269:
        mov ecx, r14d
        and ecx, 2
        shr ecx, 1
        test esi, esi
        setg dl
        and dl, cl
        movzx edi, dl
        add edi, eax
        test r14b, 64
        je ktcc_LBB230_271
        mov eax, r12d
        sub eax, r8d
        cdqe
        lea rcx, [test_bits]
        movzx eax, byte[rax + rcx]
        add edi, eax
ktcc_LBB230_271:
        mov al, 1
        mov dword[rbp - 52], eax
        bt r14d, 10
        jae ktcc_LBB230_280
        mov rax, qword[rbp - 624]
        test rax, rax
        je ktcc_LBB230_276
        mov rcx, qword[cur_text_section]
        movsxd rcx, dword[rcx + 28]
        cmp qword[rax + 8], rcx
        jne ktcc_LBB230_276
        mov ecx, dword[rbp - 632]
        add ecx, dword[rax + 40]
        sub ecx, dword[ind]
        lea eax, [rcx + 126]
        cmp eax, 255
        ja ktcc_LBB230_276
        add ecx, -2
        mov dword[rbp - 632], ecx
        mov dword[rbp - 52], 0
        jmp ktcc_LBB230_280
ktcc_LBB230_276:
        test r14b, 1
        je ktcc_LBB230_374
        mov al, 1
        mov dword[rbp - 52], eax
        cmp edi, 235
        jne ktcc_LBB230_279
        mov r15, r8
        mov edi, 233
        jmp ktcc_LBB230_282
ktcc_LBB230_279:
        add edi, 3856
ktcc_LBB230_280:
        mov r15, r8
        cmp edi, 256
        jb ktcc_LBB230_282
        mov r14d, edi
        sar edi, 8
        call g
        mov edi, r14d
        mov r14d, dword[rbp - 48]
ktcc_LBB230_282:
        call g
        test r14b, r14b
        js ktcc_LBB230_286
        bt r14d, 9
        jb ktcc_LBB230_287
        bt r14d, 11
        jb ktcc_LBB230_288
        mov eax, r14d
        shr eax, 13
        jmp ktcc_LBB230_291
ktcc_LBB230_286:
        sub r12d, r15d
        mov eax, r12d
        cdq
        push 5
        pop rcx
        idiv ecx
        add r12d, -30
        cmp r12d, 5
        push 7
        pop rcx
        cmovb eax, ecx
        jmp ktcc_LBB230_291
ktcc_LBB230_287:
        sub r12d, r15d
        mov eax, r12d
        cdq
        push 5
        jmp ktcc_LBB230_289
ktcc_LBB230_288:
        sub r12d, r15d
        mov eax, r12d
        cdq
        push 6
ktcc_LBB230_289:
        pop rcx
        idiv ecx
ktcc_LBB230_291:
        test r14b, 16
        mov r14d, dword[rbp - 44]
        je ktcc_LBB230_327
        xor ecx, ecx
ktcc_LBB230_293:
        cmp r13, rcx
        je ktcc_LBB230_296
        test byte[rbp + 4*rcx - 109], 64
        jne ktcc_LBB230_301
        inc rcx
        jmp ktcc_LBB230_293
ktcc_LBB230_296:
        xor ecx, ecx
ktcc_LBB230_297:
        cmp r13d, ecx
        je ktcc_LBB230_300
        test dword[rbp + 4*rcx - 112], 2097215
        jne ktcc_LBB230_301
        inc rcx
        jmp ktcc_LBB230_297
ktcc_LBB230_300:
        mov ecx, r13d
ktcc_LBB230_301:
        mov ecx, ecx
        lea rdx, [rbp - 636]
        xor esi, esi
ktcc_LBB230_302:
        cmp r13, rsi
        je ktcc_LBB230_307
        cmp rcx, rsi
        je ktcc_LBB230_305
        movzx edi, word[rbp + 4*rsi - 112]
        test di, 1023
        jne ktcc_LBB230_306
ktcc_LBB230_305:
        inc rsi
        add rdx, 24
        jmp ktcc_LBB230_302
ktcc_LBB230_306:
        movsx eax, byte[rdx]
ktcc_LBB230_307:
        movsxd rcx, ecx
        imul rcx, rcx, 24
        lea r15, [rcx + rbp]
        add r15, -640
        test byte[r15], 63
        je ktcc_LBB230_309
        movsx ecx, byte[r15 + 4]
        lea edi, [rcx + 8*rax]
        add edi, 192
        jmp ktcc_LBB230_324
ktcc_LBB230_309:
        movsx edi, byte[r15 + 4]
        cmp edi, -1
        je ktcc_LBB230_313
        mov ecx, dword[r15 + 8]
        test ecx, ecx
        je ktcc_LBB230_315
        movsx edx, cl
        cmp edx, ecx
        jne ktcc_LBB230_317
        mov rdx, qword[r15 + 16]
        jmp ktcc_LBB230_316
ktcc_LBB230_313:
        xor r8d, r8d
        cmp byte[r15 + 5], -1
        mov esi, 0
        mov ecx, 0
        push 5
        pop rdx
        mov r9d, edx
        jne ktcc_LBB230_320
        lea edi, [8*rax + 5]
        call g
        jmp ktcc_LBB230_326
ktcc_LBB230_315:
        mov rdx, qword[r15 + 16]
        test rdx, rdx
        setne cl
        cmp dil, 5
        sete sil
        xor r8d, r8d
        or sil, cl
        mov esi, 0
        mov ecx, 0
        mov r9d, edi
        je ktcc_LBB230_320
ktcc_LBB230_316:
        test rdx, rdx
        je ktcc_LBB230_318
ktcc_LBB230_317:
        mov ecx, 128
        mov sil, 1
        xor r8d, r8d
        jmp ktcc_LBB230_319
ktcc_LBB230_318:
        mov r8b, 1
        xor esi, esi
        push 64
        pop rcx
ktcc_LBB230_319:
        mov r9d, edi
ktcc_LBB230_320:
        mov qword[rbp - 120], r9
        mov dword[rbp - 76], esi
        mov dword[rbp - 64], r8d
        mov r12b, byte[r15 + 5]
        cmp r12b, -1
        push 4
        pop r14
        mov dword[rbp - 80], edi
        cmove r14d, edi
        lea edi, [rcx + 8*rax]
        add edi, r14d
        call g
        cmp r14b, 4
        jne ktcc_LBB230_322
        cmp r12b, -1
        movzx eax, r12b
        push 4
        pop rcx
        cmove eax, ecx
        movsx eax, al
        movzx ecx, byte[r15 + 6]
        shl ecx, 6
        mov rdx, qword[rbp - 120]
        lea edi, [rdx + 8*rax]
        add edi, ecx
        call g
ktcc_LBB230_322:
        cmp byte[rbp - 64], 0
        mov r14d, dword[rbp - 44]
        je ktcc_LBB230_325
        mov edi, dword[r15 + 8]
ktcc_LBB230_324:
        call g
ktcc_LBB230_327:
        test r14d, r14d
        mov r12d, 8192
        mov eax, 2048
        cmove r12d, eax
        lea r15, [rbp - 632]
        xor r14d, r14d
ktcc_LBB230_328:
        cmp r13, r14
        je ktcc_LBB230_250
        mov ecx, dword[rbp + 4*r14 - 112]
        test ecx, 1112064
        je ktcc_LBB230_333
        mov edx, ecx
        and edx, -34817
        xor eax, eax
        cmp ecx, 32768
        setae al
        shl eax, 14
        mov esi, 16384
        add eax, esi
        cmp dword[rbp - 44], 2
        cmove eax, esi
        cmovb eax, r12d
        cmp edx, 24576
        cmovne eax, ecx
        test ax, 6144
        je ktcc_LBB230_338
        cmp qword[r15 + 8], 0
        jne ktcc_LBB230_364
ktcc_LBB230_332:
        mov edi, dword[r15]
        jmp ktcc_LBB230_336
ktcc_LBB230_333:
        test word[rbp - 48], 1025
        je ktcc_LBB230_337
        and ecx, 12
        je ktcc_LBB230_337
        movsx edi, byte[r15 - 4]
        add edi, 224
ktcc_LBB230_336:
        call g
ktcc_LBB230_337:
        inc r14
        add r15, 24
        jmp ktcc_LBB230_328
ktcc_LBB230_338:
        bt eax, 13
        jb ktcc_LBB230_344
        test word[rbp - 48], 1025
        je ktcc_LBB230_346
        cmp byte[rbp - 52], 0
        je ktcc_LBB230_332
        mov rsi, qword[r15 + 8]
        test rsi, rsi
        je ktcc_LBB230_353
        mov rax, qword[cur_text_section]
        movsxd rax, dword[rax + 28]
        cmp qword[rsi + 8], rax
        jne ktcc_LBB230_351
        mov edi, dword[r15]
        add edi, dword[rsi + 40]
        sub edi, dword[ind]
        add edi, -4
        call gen_le32
        jmp ktcc_LBB230_337
ktcc_LBB230_344:
        cmp qword[r15 + 8], 0
        jne ktcc_LBB230_364
        mov edi, dword[r15]
        call gen_le16
        jmp ktcc_LBB230_337
ktcc_LBB230_346:
        test ax, ax
        js ktcc_LBB230_348
        mov rdi, r15
        call gen_expr32
        jmp ktcc_LBB230_337
ktcc_LBB230_348:
        mov rsi, qword[r15 + 8]
        mov edi, dword[r15]
        test rsi, rsi
        je ktcc_LBB230_350
        mov qword[rbp - 64], rdi
        mov rdi, qword[cur_text_section]
        movsxd rdx, dword[ind]
        push 1
        pop rcx
        call greloc
        mov rdi, qword[rbp - 64]
ktcc_LBB230_350:
        call gen_le64
        jmp ktcc_LBB230_337
ktcc_LBB230_351:
        cmp dword[rsi + 24], 3
        jne ktcc_LBB230_353
        mov dword[rsi + 24], 6
        and qword[rsi + 32], 0
ktcc_LBB230_353:
        mov edx, dword[r15]
        mov edi, 512
        call gen_addrpc32
        jmp ktcc_LBB230_337
ktcc_LBB230_325:
        cmp byte[rbp - 80], -1
        setne al
        mov ecx, dword[rbp - 76]
        xor cl, 1
        test al, cl
        jne ktcc_LBB230_327
ktcc_LBB230_326:
        add r15, 8
        mov rdi, r15
        call gen_expr32
        jmp ktcc_LBB230_327
ktcc_LBB230_354:
        mov r14, qword[rbx + 3072]
        push 1
        pop r15
        mov r12d, -256
ktcc_LBB230_355:
        test r14, r14
        je ktcc_LBB230_361
        mov rax, qword[r14 + 8]
        mov r13, qword[r14 + 48]
        test rax, rax
        je ktcc_LBB230_360
        mov rsi, r15
        cmp rax, 65521
        je ktcc_LBB230_359
        mov rcx, qword[rbx + 2976]
        mov rsi, qword[rcx + 8*rax]
ktcc_LBB230_359:
        mov rdx, qword[r14 + 40]
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        call put_extern_sym2
ktcc_LBB230_360:
        mov rax, qword[table_ident]
        mov ecx, dword[r14]
        add ecx, r12d
        movsxd rcx, ecx
        mov rax, qword[rax + 8*rcx]
        and qword[rax + 16], 0
        mov rax, qword[sym_free_first]
        mov qword[r14 + 40], rax
        mov qword[sym_free_first], r14
        mov r14, r13
        jmp ktcc_LBB230_355
ktcc_LBB230_361:
        mov rax, qword[rbp - 72]
        and qword[rax], 0
        add rsp, 600
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB230_362:
        lea rdi, [ktcc_L_str_208]
        call expect
ktcc_LBB230_363:
        lea rdi, [ktcc_L_str_206]
        call expect
ktcc_LBB230_364:
        lea rdi, [ktcc_L_str_241]
        jmp ktcc_LBB230_372
ktcc_LBB230_365:
        lea rdi, [ktcc_L_str_234]
        jmp ktcc_LBB230_372
ktcc_LBB230_366:
        lea rdi, [ktcc_L_str_211]
        jmp ktcc_LBB230_372
ktcc_LBB230_367:
        lea rdi, [ktcc_L_str_209]
        call expect
ktcc_LBB230_368:
        lea rdi, [ktcc_L_str_212]
        call expect
ktcc_LBB230_369:
        lea rdi, [ktcc_L_str_236]
        jmp ktcc_LBB230_372
ktcc_LBB230_370:
        lea rdi, [ktcc_L_str_235]
        jmp ktcc_LBB230_372
ktcc_LBB230_371:
        lea rdi, [ktcc_L_str_215]
ktcc_LBB230_372:
        xor eax, eax
        call tcc_error
ktcc_LBB230_373:
        lea rdi, [ktcc_L_str_178]
        jmp ktcc_LBB230_372
ktcc_LBB230_374:
        lea rdi, [ktcc_L_str_240]
        jmp ktcc_LBB230_372
ktcc_LBB230_375:
        lea rdi, [ktcc_L_str_239]
        jmp ktcc_LBB230_372
ktcc_LBB230_376:
        mov edi, r12d
        xor esi, esi
        call get_tok_str
        cmp r12d, 1165
        ja ktcc_LBB230_384
        lea rdi, [ktcc_L_str_237]
        jmp ktcc_LBB230_385
ktcc_LBB230_378:
        lea rdi, [ktcc_L_str_210]
        jmp ktcc_LBB230_372
ktcc_LBB230_379:
        lea rdi, [ktcc_L_str_216]
        jmp ktcc_LBB230_372
ktcc_LBB230_380:
        lea rdi, [ktcc_L_str_213]
        jmp ktcc_LBB230_372
ktcc_LBB230_381:
        lea rdi, [ktcc_L_str_225]
        jmp ktcc_LBB230_372
ktcc_LBB230_382:
        mov edi, r14d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_220]
        jmp ktcc_LBB230_385
ktcc_LBB230_383:
        mov edi, r12d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_226]
        jmp ktcc_LBB230_385
ktcc_LBB230_384:
        lea rdi, [ktcc_L_str_238]
ktcc_LBB230_385:
        mov rsi, rax
        xor eax, eax
        call tcc_error
ktcc_LBB230_386:
        lea rdi, [ktcc_L_str_214]
        jmp ktcc_LBB230_372
asm_new_label:
        push rbp
        mov rbp, rsp
        mov rax, qword[cur_text_section]
        mov ecx, dword[rax + 28]
        mov r8d, dword[ind]
        pop rbp
        jmp asm_new_label1
asm_get_local_label_name:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 72
        mov ecx, edi
        lea rdx, [ktcc_L_str_232]
        lea rbx, [rbp - 80]
        push 64
        pop rsi
        mov rdi, rbx
        xor eax, eax
        call snprintf
        mov rdi, rbx
        call strlen
        mov rdi, rbx
        mov esi, eax
        call tok_alloc
        mov eax, dword[rax + 40]
        add rsp, 72
        pop rbx
        pop rbp
        ret
asm_int_expr:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        lea rbx, [rbp - 24]
        mov rsi, rbx
        call asm_expr_sum
        cmp qword[rbx + 8], 0
        jne ktcc_LBB233_2
        mov eax, dword[rbp - 24]
        add rsp, 24
        pop rbx
        pop rbp
        ret
ktcc_LBB233_2:
        lea rdi, [ktcc_L_str_212]
        call expect
asm_new_label1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14d, ecx
        mov r13d, edx
        mov r15d, esi
        mov r12, rdi
        mov edi, esi
        call label_find
        test rax, rax
        je ktcc_LBB234_3
        cmp qword[rax + 8], 0
        je ktcc_LBB234_4
        test r13d, r13d
        je ktcc_LBB234_5
ktcc_LBB234_3:
        add r12, 3072
        mov rdi, r12
        mov esi, r15d
        xor edx, edx
        call label_push
        mov dword[rax + 24], 259
ktcc_LBB234_4:
        movsxd rcx, r14d
        mov qword[rax + 8], rcx
        movsxd rcx, ebx
        mov qword[rax + 40], rcx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB234_5:
        mov edi, r15d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_233]
        mov rsi, rax
        xor eax, eax
        call tcc_error
gen_expr32:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rsi, qword[rdi + 8]
        mov ebx, dword[rdi]
        test rsi, rsi
        je ktcc_LBB235_2
        mov rdi, qword[cur_text_section]
        movsxd rdx, dword[ind]
        push 10
        pop rcx
        call greloc
ktcc_LBB235_2:
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp gen_le32
gen_le16:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call g
        sar ebx, 8
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp g
use_section:
        push rbp
        mov rbp, rsp
        call find_section
        movsxd rcx, dword[ind]
        mov rdx, qword[cur_text_section]
        mov qword[rdx], rcx
        mov qword[cur_text_section], rax
        mov eax, dword[rax]
        mov dword[ind], eax
        pop rbp
        ret
asm_expr_sum:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, rsi
        mov r14, rdi
        call asm_expr_logic
        lea r15, [rbp - 48]
ktcc_LBB238_1:
        mov r12d, dword[tok]
        cmp r12d, 45
        je ktcc_LBB238_3
        cmp r12d, 43
        jne ktcc_LBB238_15
ktcc_LBB238_3:
        call next
        mov rdi, r14
        mov rsi, r15
        call asm_expr_logic
        cmp r12d, 43
        jne ktcc_LBB238_7
        mov rcx, qword[rbx + 8]
        test rcx, rcx
        setne dl
        mov rax, qword[rbp - 40]
        test rax, rax
        setne sil
        test dl, sil
        jne ktcc_LBB238_14
        test rax, rax
        setne dl
        mov esi, dword[rbp - 48]
        add dword[rbx], esi
        test rcx, rcx
        sete cl
        test cl, dl
        je ktcc_LBB238_1
        jmp ktcc_LBB238_6
ktcc_LBB238_7:
        mov eax, dword[rbx]
        sub eax, dword[rbp - 48]
        mov dword[rbx], eax
        mov rdx, qword[rbx + 8]
        mov rcx, qword[rbp - 40]
        test rcx, rcx
        je ktcc_LBB238_1
        test rdx, rdx
        je ktcc_LBB238_14
        cmp rdx, rcx
        je ktcc_LBB238_10
        mov rsi, qword[rdx + 8]
        test rsi, rsi
        je ktcc_LBB238_14
        cmp rsi, qword[rcx + 8]
        jne ktcc_LBB238_14
        mov edx, dword[rdx + 40]
        sub edx, dword[rcx + 40]
        add eax, edx
        mov dword[rbx], eax
ktcc_LBB238_10:
        xor eax, eax
ktcc_LBB238_6:
        mov qword[rbx + 8], rax
        jmp ktcc_LBB238_1
ktcc_LBB238_15:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB238_14:
        lea rdi, [ktcc_L_str_227]
        xor eax, eax
        call tcc_error
asm_expr_logic:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, rsi
        mov r14, rdi
        call asm_expr_prod
        lea r15, [rbp - 48]
ktcc_LBB239_1:
        mov r12d, dword[tok]
        cmp r12d, 38
        je ktcc_LBB239_4
        cmp r12d, 124
        je ktcc_LBB239_4
        cmp r12d, 94
        jne ktcc_LBB239_11
ktcc_LBB239_4:
        call next
        mov rdi, r14
        mov rsi, r15
        call asm_expr_prod
        mov rax, qword[rbp - 40]
        or rax, qword[rbx + 8]
        jne ktcc_LBB239_12
        mov ecx, dword[rbp - 48]
        mov eax, dword[rbx]
        cmp r12d, 124
        je ktcc_LBB239_8
        cmp r12d, 38
        jne ktcc_LBB239_9
        and eax, ecx
        jmp ktcc_LBB239_10
ktcc_LBB239_8:
        or eax, ecx
        jmp ktcc_LBB239_10
ktcc_LBB239_9:
        xor eax, ecx
ktcc_LBB239_10:
        mov dword[rbx], eax
        jmp ktcc_LBB239_1
ktcc_LBB239_11:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB239_12:
        lea rdi, [ktcc_L_str_227]
        xor eax, eax
        call tcc_error
asm_expr_prod:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rsi
        mov r14, rdi
        call asm_expr_unary
        mov r12, 145272973819910
        lea r15, [rbp - 56]
ktcc_LBB240_1:
        mov r13d, dword[tok]
        cmp r13, 47
        ja ktcc_LBB240_17
        bt r12, r13
        jae ktcc_LBB240_17
        call next
        mov rdi, r14
        mov rsi, r15
        call asm_expr_unary
        mov rax, qword[rbp - 48]
        or rax, qword[rbx + 8]
        jne ktcc_LBB240_18
        mov ecx, dword[rbp - 56]
        cmp r13d, 1
        je ktcc_LBB240_13
        cmp r13d, 37
        je ktcc_LBB240_9
        cmp r13d, 47
        je ktcc_LBB240_11
        cmp r13d, 42
        jne ktcc_LBB240_14
        imul ecx, dword[rbx]
        jmp ktcc_LBB240_16
ktcc_LBB240_9:
        test ecx, ecx
        je ktcc_LBB240_20
        mov eax, dword[rbx]
        xor edx, edx
        div ecx
        mov ecx, edx
        jmp ktcc_LBB240_16
ktcc_LBB240_11:
        test ecx, ecx
        je ktcc_LBB240_20
        mov eax, dword[rbx]
        xor edx, edx
        div ecx
        jmp ktcc_LBB240_15
ktcc_LBB240_13:
        mov eax, dword[rbx]
        shl eax, cl
        jmp ktcc_LBB240_15
ktcc_LBB240_14:
        mov eax, dword[rbx]
        shr eax, cl
ktcc_LBB240_15:
        mov ecx, eax
ktcc_LBB240_16:
        mov dword[rbx], ecx
        jmp ktcc_LBB240_1
ktcc_LBB240_17:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB240_18:
        lea rdi, [ktcc_L_str_227]
        jmp ktcc_LBB240_19
ktcc_LBB240_20:
        lea rdi, [ktcc_L_str_228]
ktcc_LBB240_19:
        xor eax, eax
        call tcc_error
asm_expr_unary:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rsi
        mov r15d, dword[tok]
        lea eax, [r15 - 179]
        cmp eax, 2
        jb ktcc_LBB241_18
        mov r14, rdi
        cmp r15d, 40
        je ktcc_LBB241_28
        cmp r15d, 43
        je ktcc_LBB241_27
        cmp r15d, 45
        je ktcc_LBB241_15
        cmp r15d, 46
        je ktcc_LBB241_19
        cmp r15d, 126
        je ktcc_LBB241_15
        cmp r15d, 190
        jne ktcc_LBB241_20
        mov rdi, qword[tokc+8]
        lea r13, [rbp - 56]
        mov qword[r13], rdi
        xor r15d, r15d
        mov rsi, r13
        xor edx, edx
        call strtoul
        mov r12, qword[r13]
        movzx ecx, byte[r12]
        test ecx, ecx
        je ktcc_LBB241_31
        cmp ecx, 102
        je ktcc_LBB241_10
        cmp ecx, 98
        jne ktcc_LBB241_40
ktcc_LBB241_10:
        mov qword[rbp - 48], rax
        mov rdi, rax
        call asm_get_local_label_name
        mov r13d, eax
        mov edi, eax
        call label_find
        mov r15, rax
        cmp byte[r12], 98
        jne ktcc_LBB241_32
        test r15, r15
        je ktcc_LBB241_14
        xor r12d, r12d
        cmp qword[r15 + 8], 0
        jne ktcc_LBB241_36
        mov r15, qword[r15 + 56]
        test r15, r15
        jne ktcc_LBB241_36
ktcc_LBB241_14:
        lea rdi, [ktcc_L_str_229]
        mov rsi, qword[rbp - 48]
        xor eax, eax
        call tcc_error
ktcc_LBB241_15:
        call next
        mov rdi, r14
        mov rsi, rbx
        call asm_expr_unary
        cmp qword[rbx + 8], 0
        jne ktcc_LBB241_38
        mov eax, dword[rbx]
        cmp r15d, 45
        jne ktcc_LBB241_29
        neg eax
        jmp ktcc_LBB241_30
ktcc_LBB241_18:
        mov eax, dword[tokc]
        mov dword[rbx], eax
        and qword[rbx + 8], 0
        jmp ktcc_LBB241_26
ktcc_LBB241_19:
        and dword[rbx], 0
        lea rax, [sym_dot]
        mov qword[rbx + 8], rax
        mov dword[sym_dot+24], 259
        mov rax, qword[cur_text_section]
        movsxd rax, dword[rax + 28]
        mov qword[sym_dot+8], rax
        movsxd rax, dword[ind]
        mov qword[sym_dot+40], rax
        jmp ktcc_LBB241_26
ktcc_LBB241_20:
        cmp r15d, 256
        jl ktcc_LBB241_39
        mov edi, r15d
        call label_find
        test rax, rax
        jne ktcc_LBB241_23
        add r14, 3072
        mov rdi, r14
        mov esi, r15d
        xor edx, edx
        call label_push
        mov dword[rax + 24], 3
ktcc_LBB241_23:
        xor ecx, ecx
        cmp qword[rax + 8], 65521
        jne ktcc_LBB241_25
        mov ecx, dword[rax + 40]
        xor eax, eax
ktcc_LBB241_25:
        mov dword[rbx], ecx
        mov qword[rbx + 8], rax
ktcc_LBB241_26:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp next
ktcc_LBB241_27:
        call next
        mov rdi, r14
        mov rsi, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp asm_expr_unary
ktcc_LBB241_28:
        call next
        mov rdi, r14
        mov rsi, rbx
        call asm_expr_sum
        push 41
        pop rdi
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp skip
ktcc_LBB241_29:
        not eax
ktcc_LBB241_30:
        mov dword[rbx], eax
        jmp ktcc_LBB241_37
ktcc_LBB241_31:
        mov r12d, eax
        jmp ktcc_LBB241_36
ktcc_LBB241_32:
        test r15, r15
        je ktcc_LBB241_34
        cmp qword[r15 + 8], 0
        je ktcc_LBB241_35
ktcc_LBB241_34:
        add r14, 3072
        xor r12d, r12d
        mov rdi, r14
        mov esi, r13d
        xor edx, edx
        call label_push
        mov r15, rax
        mov dword[rax + 24], 259
        jmp ktcc_LBB241_36
ktcc_LBB241_35:
        xor r12d, r12d
ktcc_LBB241_36:
        mov dword[rbx], r12d
        mov qword[rbx + 8], r15
        call next
ktcc_LBB241_37:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB241_38:
        lea rdi, [ktcc_L_str_227]
ktcc_LBB241_41:
        xor eax, eax
        call tcc_error
ktcc_LBB241_39:
        lea rsi, [tokc]
        mov edi, r15d
        call get_tok_str
        lea rdi, [ktcc_L_str_231]
        mov rsi, rax
        xor eax, eax
        call tcc_error
ktcc_LBB241_40:
        lea rdi, [ktcc_L_str_230]
        jmp ktcc_LBB241_41
parse_operand:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, rsi
        mov r14, rdi
        mov eax, dword[tok]
        xor r12d, r12d
        cmp eax, 42
        jne ktcc_LBB242_2
        call next
        mov r12d, 2097152
        mov eax, dword[tok]
ktcc_LBB242_2:
        cmp eax, 36
        je ktcc_LBB242_28
        cmp eax, 37
        jne ktcc_LBB242_30
        call next
        mov eax, dword[tok]
        lea edx, [rax - 429]
        cmp edx, 71
        ja ktcc_LBB242_13
        mov ecx, edx
        shr ecx, 3
        push 1
        pop rax
        shl eax, cl
        mov dword[rbx], eax
        mov ecx, edx
        and cl, 7
        mov byte[rbx + 4], cl
        test dl, 103
        je ktcc_LBB242_6
        cmp ax, 2
        je ktcc_LBB242_11
        cmp eax, 1
        jne ktcc_LBB242_18
        cmp cl, 1
        jne ktcc_LBB242_18
        mov dword[rbx], 262145
        jmp ktcc_LBB242_18
ktcc_LBB242_28:
        call next
        lea r15, [rbp - 48]
        mov rdi, r14
        mov rsi, r15
        call asm_expr_sum
        mov dword[rbx], 32768
        mov eax, dword[r15]
        mov dword[rbx + 8], eax
        mov rcx, qword[r15 + 8]
        mov qword[rbx + 16], rcx
        test rcx, rcx
        jne ktcc_LBB242_55
        xor ecx, ecx
        cmp eax, 256
        setb cl
        shl ecx, 11
        movsx edx, al
        xor esi, esi
        cmp edx, eax
        sete sil
        shl esi, 12
        or esi, ecx
        xor ecx, ecx
        cmp eax, 65536
        setb cl
        shl ecx, 13
        lea eax, [rcx + rsi]
        add eax, 49152
        mov dword[rbx], eax
        jmp ktcc_LBB242_55
ktcc_LBB242_30:
        mov dword[rbx], 1073741824
        or word[rbx + 4], -1
        mov byte[rbx + 6], 0
        cmp dword[tok], 40
        jne ktcc_LBB242_31
        call next
        cmp dword[tok], 37
        jne ktcc_LBB242_34
        push 40
        pop rdi
        call unget_tok
        and dword[rbx + 8], 0
        xor eax, eax
        jmp ktcc_LBB242_36
ktcc_LBB242_13:
        lea ecx, [rax - 501]
        cmp ecx, 7
        ja ktcc_LBB242_15
        mov dword[rbx], 256
        mov al, byte[tok]
        add al, 11
        jmp ktcc_LBB242_17
ktcc_LBB242_31:
        lea r15, [rbp - 48]
        mov rdi, r14
        mov rsi, r15
        call asm_expr_sum
        mov eax, dword[r15]
        mov dword[rbx + 8], eax
        mov rax, qword[r15 + 8]
        jmp ktcc_LBB242_36
ktcc_LBB242_15:
        lea ecx, [rax - 509]
        cmp ecx, 5
        ja ktcc_LBB242_19
        mov dword[rbx], 512
        mov al, byte[tok]
        add al, 3
ktcc_LBB242_17:
        mov byte[rbx + 4], al
        jmp ktcc_LBB242_18
ktcc_LBB242_34:
        lea rsi, [rbp - 48]
        mov rdi, r14
        call asm_expr_sum
        cmp dword[tok], 41
        jne ktcc_LBB242_56
        call next
        mov eax, dword[rbp - 48]
        mov dword[rbx + 8], eax
        mov rax, qword[rbp - 40]
ktcc_LBB242_36:
        mov qword[rbx + 16], rax
        cmp dword[tok], 40
        jne ktcc_LBB242_52
        call next
        cmp dword[tok], 44
        je ktcc_LBB242_39
        call asm_parse_reg
        mov byte[rbx + 4], al
        cmp dword[tok], 44
        jne ktcc_LBB242_51
ktcc_LBB242_39:
        call next
        cmp dword[tok], 44
        je ktcc_LBB242_41
        call asm_parse_reg
        mov byte[rbx + 5], al
        cmp dword[tok], 44
        jne ktcc_LBB242_51
ktcc_LBB242_41:
        call next
        mov rdi, r14
        call asm_int_expr
        cmp eax, 1
        je ktcc_LBB242_42
        cmp eax, 8
        je ktcc_LBB242_47
        cmp eax, 4
        je ktcc_LBB242_49
        cmp eax, 2
        jne ktcc_LBB242_48
        mov al, 1
        jmp ktcc_LBB242_50
ktcc_LBB242_6:
        or eax, 65536
        mov dword[rbx], eax
        jmp ktcc_LBB242_18
ktcc_LBB242_19:
        cmp eax, 515
        jne ktcc_LBB242_27
        mov dword[rbx], 1024
        mov byte[rbx + 4], 0
        call next
        cmp dword[tok], 40
        jne ktcc_LBB242_25
        call next
        cmp dword[tok], 190
        jne ktcc_LBB242_27
        mov rcx, qword[tokc+8]
        movsx eax, byte[rcx]
        add eax, -48
        cmp eax, 7
        ja ktcc_LBB242_27
        cmp byte[rcx + 1], 0
        jne ktcc_LBB242_27
        mov byte[rbx + 4], al
        call next
        push 41
        pop rdi
        call skip
ktcc_LBB242_25:
        cmp byte[rbx + 4], 0
        jne ktcc_LBB242_55
        or byte[rbx + 2], 2
        jmp ktcc_LBB242_55
ktcc_LBB242_11:
        cmp cl, 2
        jne ktcc_LBB242_18
        mov dword[rbx], 524290
ktcc_LBB242_18:
        call next
        jmp ktcc_LBB242_55
ktcc_LBB242_49:
        mov al, 2
        jmp ktcc_LBB242_50
ktcc_LBB242_42:
        xor eax, eax
        jmp ktcc_LBB242_50
ktcc_LBB242_47:
        mov al, 3
ktcc_LBB242_50:
        mov byte[rbx + 6], al
ktcc_LBB242_51:
        push 41
        pop rdi
        call skip
ktcc_LBB242_52:
        cmp byte[rbx + 4], -1
        jne ktcc_LBB242_55
        cmp byte[rbx + 5], -1
        jne ktcc_LBB242_55
        or byte[rbx + 2], 16
ktcc_LBB242_55:
        or dword[rbx], r12d
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB242_27:
        lea rdi, [ktcc_L_str_242]
        xor eax, eax
        call tcc_error
ktcc_LBB242_56:
        lea rdi, [ktcc_L_str_73]
        call expect
ktcc_LBB242_48:
        lea rdi, [ktcc_L_str_244]
        call expect
asm_parse_reg:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp dword[tok], 37
        jne ktcc_LBB243_4
        call next
        mov eax, dword[tok]
        lea ebx, [rax - 445]
        cmp ebx, 8
        jb ktcc_LBB243_3
        add eax, -453
        mov ebx, eax
        cmp eax, 8
        jae ktcc_LBB243_4
ktcc_LBB243_3:
        call next
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ktcc_LBB243_4:
        lea rdi, [ktcc_L_str_243]
        call expect
check_vstack:
        mov rcx, qword[pvtop]
        mov rax, qword[vtop]
        cmp rcx, rax
        jne ktcc_LBB244_2
        ret
ktcc_LBB244_2:
        push rbp
        mov rbp, rsp
        sub rax, rcx
        push 80
        pop rcx
        cqo
        idiv rcx
        lea rdi, [ktcc_L_str_249]
        mov rsi, rax
        xor eax, eax
        call tcc_error
put_stabs_r:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, r8d
        call put_stabs
        mov rdi, qword[symtab_section]
        push 10
        pop rcx
        xor esi, esi
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp put_elf_reloc
put_elf_reloc:
        push rbp
        mov rbp, rsp
        xor r9d, r9d
        pop rbp
        jmp put_elf_reloca
classify_x86_64_arg:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, r8
        mov r13, rcx
        mov r15, rdx
        mov rbx, rsi
        mov r12, rdi
        test byte[rdi], 96
        je ktcc_LBB247_2
        push 8
        pop rax
        mov dword[r15], eax
        mov dword[r13], eax
        mov dword[r14], 1
        mov r15d, dword[r12]
ktcc_LBB247_13:
        push 2
        jmp ktcc_LBB247_4
ktcc_LBB247_2:
        lea rsi, [rbp - 44]
        mov rdi, r12
        call type_size
        lea ecx, [rax + 7]
        and ecx, -8
        mov dword[r15], ecx
        lea rcx, [rbp - 44]
        mov ecx, dword[rcx]
        add ecx, 7
        and ecx, -8
        mov dword[r13], ecx
        xor r15d, r15d
        cmp eax, 16
        jle ktcc_LBB247_8
        push 1
ktcc_LBB247_4:
        pop rax
ktcc_LBB247_5:
        test rbx, rbx
        je ktcc_LBB247_7
        and qword[rbx + 8], 0
        mov dword[rbx], r15d
ktcc_LBB247_7:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB247_8:
        mov r13, rax
        mov rdi, r12
        call classify_x86_64_inner
        cmp eax, 4
        je ktcc_LBB247_16
        cmp eax, 3
        je ktcc_LBB247_14
        cmp eax, 2
        jne ktcc_LBB247_5
        cmp r13d, 9
        jl ktcc_LBB247_19
        mov dword[r14], 2
        push 14
        pop r15
        jmp ktcc_LBB247_13
ktcc_LBB247_14:
        cmp r13d, 9
        jl ktcc_LBB247_17
        mov dword[r14], 2
        push 15
        pop r15
        jmp ktcc_LBB247_18
ktcc_LBB247_16:
        mov dword[r14], 1
        push 10
        pop r15
        push 4
        jmp ktcc_LBB247_4
ktcc_LBB247_17:
        mov dword[r14], 1
        xor r15d, r15d
        cmp r13d, 5
        setge r15b
        or r15d, 8
ktcc_LBB247_18:
        push 3
        jmp ktcc_LBB247_4
ktcc_LBB247_19:
        mov dword[r14], 1
        xor eax, eax
        cmp r13d, 5
        push 12
        pop r15
        cmovl r15d, eax
        jmp ktcc_LBB247_13
gen_modrm:
        push rbp
        mov rbp, rsp
        xor r8d, r8d
        pop rbp
        jmp gen_modrm_impl
push_arg_reg:
        push rbp
        mov rbp, rsp
        mov r8d, dword[loc]
        add r8d, -8
        mov dword[loc], r8d
        movsxd rax, edi
        lea rcx, [arg_regs]
        movzx esi, byte[rax + rcx]
        push 50
        pop rdx
        mov edi, 137
        xor ecx, ecx
        pop rbp
        jmp gen_modrm64
classify_x86_64_inner:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov eax, dword[rdi]
        and eax, 15
        cmp eax, 3
        jb ktcc_LBB250_8
        lea ecx, [rax - 4]
        cmp ecx, 3
        jb ktcc_LBB250_8
        lea ecx, [rax - 8]
        cmp ecx, 2
        jb ktcc_LBB250_11
        lea ecx, [rax - 11]
        cmp ecx, 2
        jb ktcc_LBB250_8
        cmp eax, 3
        je ktcc_LBB250_22
        cmp eax, 7
        je ktcc_LBB250_12
        cmp eax, 10
        jne ktcc_LBB250_23
        push 4
        jmp ktcc_LBB250_9
ktcc_LBB250_8:
        push 2
ktcc_LBB250_9:
        pop rbx
ktcc_LBB250_10:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB250_11:
        push 3
        jmp ktcc_LBB250_9
ktcc_LBB250_12:
        mov r14, qword[rdi + 8]
        xor ecx, ecx
        push 1
        pop r15
        push 2
        pop r12
ktcc_LBB250_13:
        mov ebx, ecx
ktcc_LBB250_14:
        mov r14, qword[r14 + 40]
        test r14, r14
        je ktcc_LBB250_10
        lea rdi, [r14 + 24]
        call classify_x86_64_inner
        cmp ebx, eax
        je ktcc_LBB250_14
        test ebx, ebx
        je ktcc_LBB250_21
        test eax, eax
        je ktcc_LBB250_14
        cmp ebx, 1
        sete cl
        cmp eax, 1
        sete dl
        or dl, cl
        mov ecx, r15d
        jne ktcc_LBB250_13
        cmp ebx, 2
        sete cl
        cmp eax, 2
        sete dl
        or dl, cl
        mov ecx, r12d
        jne ktcc_LBB250_13
        xor ecx, ecx
        cmp eax, 4
        setne cl
        cmp ebx, 4
        lea ecx, [rcx + rcx + 1]
        cmove ecx, r15d
        jmp ktcc_LBB250_13
ktcc_LBB250_21:
        mov ecx, eax
        jmp ktcc_LBB250_13
ktcc_LBB250_22:
        xor ebx, ebx
        jmp ktcc_LBB250_10
ktcc_LBB250_23:
        call abort
add_elf_sym:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r10, rsi
        cmp ecx, 16
        jb ktcc_LBB251_18
        mov rsi, qword[rbp + 16]
        mov qword[rbp - 56], rsi
        mov r13, rdx
        mov dword[rbp - 44], r8d
        mov r14, r10
        mov r12d, ecx
        mov r15, rdi
        mov ebx, r9d
        call find_elf_sym
        mov r9d, ebx
        mov rdi, r15
        mov ecx, r12d
        mov r10, r14
        mov r8d, dword[rbp - 44]
        mov rdx, r13
        test eax, eax
        je ktcc_LBB251_18
        mov r14d, eax
        mov r11, qword[rdi + 8]
        cdqe
        imul rsi, rax, 24
        lea rax, [r11 + rsi]
        movzx r15d, word[r11 + rsi + 6]
        test r15w, r15w
        je ktcc_LBB251_3
        movzx esi, byte[rax + 5]
        mov r11d, esi
        and r11d, 3
        je ktcc_LBB251_6
        test r8d, r8d
        je ktcc_LBB251_9
        cmp r8d, r11d
        cmovb r11d, r8d
        jmp ktcc_LBB251_9
ktcc_LBB251_18:
        mov rsi, r10
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp put_elf_sym
ktcc_LBB251_3:
        mov r11d, r8d
        jmp ktcc_LBB251_4
ktcc_LBB251_6:
        mov r11d, r8d
ktcc_LBB251_9:
        mov bl, byte[rax + 4]
        and esi, -4
        movzx r11d, r11b
        or r11d, esi
        mov byte[rax + 5], r11b
        test r9d, r9d
        je ktcc_LBB251_17
        mov esi, ecx
        shr esi, 4
        shr bl, 4
        cmp esi, 1
        jne ktcc_LBB251_12
        cmp bl, 2
        jne ktcc_LBB251_12
ktcc_LBB251_4:
        mov byte[rax + 4], cl
        mov word[rax + 6], r9w
        mov qword[rax + 8], r10
        mov qword[rax + 16], rdx
        mov byte[rax + 5], r11b
ktcc_LBB251_17:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB251_12:
        cmp esi, 2
        sete sil
        dec bl
        cmp bl, 2
        setb bl
        and bl, sil
        dec r8d
        cmp r8d, 2
        setb sil
        or sil, bl
        jne ktcc_LBB251_17
        cmp r15w, -14
        jne ktcc_LBB251_15
        cmp r9d, 65280
        setl r8b
        cmp r9d, 65522
        sete sil
        or sil, r8b
        jne ktcc_LBB251_4
ktcc_LBB251_15:
        mov rax, qword[tcc_state]
        cmp rdi, qword[rax + 3048]
        je ktcc_LBB251_17
        lea rdi, [ktcc_L_str_250]
        mov rsi, qword[rbp - 56]
        xor eax, eax
        call tcc_error_noabort
        jmp ktcc_LBB251_17
find_elf_sym:
        mov rax, qword[rdi + 104]
        test rax, rax
        je ktcc_LBB252_5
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
        mov r12, qword[rax + 8]
        movsxd r15, dword[r12]
        mov rdi, rsi
        call elf_hash
        xor edx, edx
        div r15
        shl rdx, 32
        mov rax, 8589934592
        add rax, rdx
        sar rax, 30
        add rax, r12
        lea r13d, [r15 + 2]
ktcc_LBB252_2:
        movsxd r15, dword[rax]
        test r15, r15
        je ktcc_LBB252_7
        imul rax, r15, 24
        mov rcx, qword[r14 + 8]
        mov rdx, qword[r14 + 88]
        mov esi, dword[rcx + rax]
        add rsi, qword[rdx + 8]
        mov rdi, rbx
        call strcmp
        test eax, eax
        je ktcc_LBB252_8
        lea eax, [r15 + r13]
        cdqe
        lea rax, [r12 + 4*rax]
        jmp ktcc_LBB252_2
ktcc_LBB252_5:
        xor eax, eax
        ret
ktcc_LBB252_7:
        xor eax, eax
        jmp ktcc_LBB252_9
ktcc_LBB252_8:
        mov eax, r15d
ktcc_LBB252_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tcc_error_noabort:
        push rbp
        mov rbp, rsp
        sub rsp, 208
        mov r10, rdi
        test al, al
        je ktcc_LBB253_2
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
ktcc_LBB253_2:
        lea rax, [rbp - 208]
        mov qword[rax + 8], rsi
        mov qword[rax + 16], rdx
        mov qword[rax + 24], rcx
        mov qword[rax + 32], r8
        mov qword[rax + 40], r9
        mov rdi, qword[tcc_state]
        lea rcx, [rbp - 32]
        mov qword[rcx + 16], rax
        lea rax, [rbp + 16]
        mov qword[rcx + 8], rax
        mov rax, 206158430216
        mov qword[rcx], rax
        xor esi, esi
        mov rdx, r10
        call error1
        add rsp, 208
        pop rbp
        ret
put_elf_sym:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 56], r9d
        mov dword[rbp - 48], r8d
        mov r15d, ecx
        mov r12, rdx
        mov rbx, rsi
        mov r14, rdi
        mov r13, qword[rbp + 16]
        push 24
        pop rsi
        call section_ptr_add
        mov rsi, r13
        mov r13, rax
        test rsi, rsi
        je ktcc_LBB254_1
        mov rdi, qword[r14 + 88]
        call put_elf_str
        jmp ktcc_LBB254_3
ktcc_LBB254_1:
        xor eax, eax
ktcc_LBB254_3:
        mov dword[r13], eax
        mov qword[r13 + 8], rbx
        mov qword[r13 + 16], r12
        mov esi, r15d
        mov byte[r13 + 4], sil
        mov eax, dword[rbp - 48]
        mov byte[r13 + 5], al
        mov eax, dword[rbp - 56]
        mov word[r13 + 6], ax
        sub r13, qword[r14 + 8]
        mov rax, r13
        cqo
        push 24
        pop rcx
        idiv rcx
        mov qword[rbp - 64], rax
        mov r15, qword[r14 + 104]
        test r15, r15
        je ktcc_LBB254_13
        mov r13d, esi
        push 4
        pop rsi
        mov rdi, r15
        call section_ptr_add
        mov r12, rax
        mov rbx, qword[r15 + 8]
        cmp r13d, 16
        jae ktcc_LBB254_5
        and dword[r12], 0
        inc dword[rbx + 4]
        jmp ktcc_LBB254_13
ktcc_LBB254_5:
        movsxd r13, dword[rbx]
        mov rdi, qword[rbp + 16]
        call elf_hash
        xor edx, edx
        div r13
        shl rdx, 32
        mov rax, 8589934592
        add rax, rdx
        sar rax, 30
        mov ecx, dword[rbx + rax]
        mov dword[r12], ecx
        mov rcx, qword[rbp - 64]
        mov dword[rbx + rax], ecx
        inc dword[rbx + 4]
        mov eax, dword[r15 + 80]
        inc eax
        mov dword[r15 + 80], eax
        lea ebx, [2*r13]
        cmp eax, ebx
        jle ktcc_LBB254_13
        mov rax, qword[r14]
        mov rcx, qword[r14 + 88]
        mov rcx, qword[rcx + 8]
        mov qword[rbp - 48], rcx
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov r15, rax
        mov rax, qword[r14 + 104]
        and qword[rax], 0
        mov rdi, qword[r14 + 104]
        lea esi, [rbx + r15]
        add esi, 2
        shl rsi, 2
        call section_ptr_add
        mov r13, rax
        mov dword[rax], ebx
        mov qword[rbp - 56], r15
        mov dword[rax + 4], r15d
        lea r12, [rax + 8]
        mov ebx, ebx
        lea rdx, [4*rbx + 4]
        mov rdi, r12
        xor esi, esi
        call memset
        mov r14, qword[r14 + 8]
        mov qword[rbp - 72], rbx
        lea rbx, [4*rbx]
        add rbx, r13
        add r14, 28
        push 3
        pop r13
ktcc_LBB254_7:
        lea r15, [r13 - 2]
        cmp r15d, dword[rbp - 56]
        jge ktcc_LBB254_13
        cmp byte[r14], 16
        jae ktcc_LBB254_9
        and dword[rbx + 4*r13], 0
        jmp ktcc_LBB254_11
ktcc_LBB254_9:
        mov edi, dword[r14 - 4]
        add rdi, qword[rbp - 48]
        call elf_hash
        xor edx, edx
        div qword[rbp - 72]
        movsxd rax, edx
        mov ecx, dword[r12 + 4*rax]
        mov dword[rbx + 4*r13], ecx
        mov dword[r12 + 4*rax], r15d
ktcc_LBB254_11:
        inc r13
        add r14, 24
        jmp ktcc_LBB254_7
ktcc_LBB254_13:
        mov rax, qword[rbp - 64]
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
elf_hash:
        push rbp
        mov rbp, rsp
        xor eax, eax
ktcc_LBB255_1:
        movzx ecx, byte[rdi]
        test rcx, rcx
        je ktcc_LBB255_3
        shl rax, 4
        inc rdi
        add rax, rcx
        mov ecx, eax
        and ecx, -268435456
        mov edx, ecx
        shr edx, 24
        xor rdx, rax
        not rcx
        and rcx, rdx
        mov rax, rcx
        jmp ktcc_LBB255_1
ktcc_LBB255_3:
        pop rbp
        ret
error1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2088
        mov r13, rcx
        mov qword[rbp - 72], rdx
        mov r14d, esi
        mov rbx, rdi
        mov byte[rbp - 2128], 0
        lea r12, [kt_file]
ktcc_LBB256_1:
        mov r12, qword[r12]
        test r12, r12
        je ktcc_LBB256_11
        cmp byte[r12 + 60], 58
        jne ktcc_LBB256_4
        add r12, 24
        jmp ktcc_LBB256_1
ktcc_LBB256_11:
        lea rdx, [ktcc_L_str_254]
        lea rdi, [rbp - 2128]
        xor eax, eax
        call strcat_printf
        jmp ktcc_LBB256_12
ktcc_LBB256_4:
        mov qword[rbp - 64], r13
        mov dword[rbp - 44], r14d
        lea rax, [r12 + 60]
        mov qword[rbp - 56], rax
        lea r14, [rbx + 312]
        lea r13, [ktcc_L_str_251]
        lea r15, [rbp - 2128]
ktcc_LBB256_5:
        cmp r14, qword[rbx + 568]
        jae ktcc_LBB256_7
        mov rcx, qword[r14]
        mov r8d, dword[rcx + 32]
        add rcx, 60
        mov rdi, r15
        mov rdx, r13
        xor eax, eax
        call strcat_printf
        add r14, 8
        jmp ktcc_LBB256_5
ktcc_LBB256_7:
        mov r8d, dword[r12 + 32]
        test r8d, r8d
        jle ktcc_LBB256_10
        lea rdx, [ktcc_L_str_252]
        lea rdi, [rbp - 2128]
        mov rcx, qword[rbp - 56]
        xor eax, eax
        call strcat_printf
        jmp ktcc_LBB256_9
ktcc_LBB256_10:
        lea rdx, [ktcc_L_str_253]
        lea rdi, [rbp - 2128]
        mov rcx, qword[rbp - 56]
        xor eax, eax
        call strcat_printf
ktcc_LBB256_9:
        mov r14d, dword[rbp - 44]
        mov r13, qword[rbp - 64]
ktcc_LBB256_12:
        test r14d, r14d
        lea rax, [ktcc_L_str_256]
        lea rdx, [ktcc_L_str_255]
        cmove rdx, rax
        lea r15, [rbp - 2128]
        mov rdi, r15
        xor eax, eax
        call strcat_printf
        mov rdi, r15
        mov rsi, qword[rbp - 72]
        mov rdx, r13
        call strcat_vprintf
        mov rax, qword[rbx + 248]
        test rax, rax
        je ktcc_LBB256_13
        mov rdi, qword[rbx + 240]
        lea rsi, [rbp - 2128]
        call rax
        jmp ktcc_LBB256_17
ktcc_LBB256_13:
        mov rdi, qword[rbx + 272]
        test rdi, rdi
        je ktcc_LBB256_15
        lea rsi, [ktcc_L_str_74]
        xor eax, eax
        call fprintf
ktcc_LBB256_15:
        lea rsi, [ktcc_L_str_257]
        push 2
        pop rdi
        lea rdx, [rbp - 2128]
        xor eax, eax
        call fprintf
ktcc_LBB256_17:
        test r14d, r14d
        je ktcc_LBB256_19
        cmp dword[rbx + 96], 0
        je ktcc_LBB256_20
ktcc_LBB256_19:
        inc dword[rbx + 264]
ktcc_LBB256_20:
        add rsp, 2088
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
strcat_printf:
        push rbp
        mov rbp, rsp
        sub rsp, 208
        lea rsi, [rbp - 208]
        mov qword[rsi + 24], rcx
        mov qword[rsi + 32], r8
        mov qword[rsi + 40], r9
        test al, al
        je ktcc_LBB257_2
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
ktcc_LBB257_2:
        lea rax, [rbp - 32]
        mov qword[rax + 16], rsi
        lea rcx, [rbp + 16]
        mov qword[rax + 8], rcx
        mov rcx, 206158430232
        mov qword[rax], rcx
        mov rsi, rdx
        mov rdx, rax
        call strcat_vprintf
        add rsp, 208
        pop rbp
        ret
strcat_vprintf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        call strlen
        cdqe
        add r15, rax
        mov ecx, 2048
        sub ecx, eax
        movsxd rsi, ecx
        mov rdi, r15
        mov rdx, r14
        mov rcx, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp vsnprintf
gcall_or_jmp:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        mov rsi, qword[vtop]
        movzx eax, word[rsi + 16]
        mov ecx, eax
        and ecx, 319
        cmp ecx, 48
        jne ktcc_LBB259_7
        bt eax, 9
        jb ktcc_LBB259_3
        mov ecx, 2147483644
        add rcx, qword[rsi + 32]
        shr rcx, 32
        jne ktcc_LBB259_7
ktcc_LBB259_3:
        bt eax, 9
        jb ktcc_LBB259_4
        mov rdi, qword[symtab_section]
        mov rsi, qword[cur_text_section]
        mov eax, dword[ind]
        inc eax
        movsxd rdx, eax
        push 2
        pop rcx
        xor r8d, r8d
        call put_elf_reloc
        jmp ktcc_LBB259_6
ktcc_LBB259_7:
        push 11
        pop rdi
        call kt_load
        push 65
        pop rdi
        call o
        mov edi, 255
        call o
        shl ebx, 4
        add ebx, 211
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp o
ktcc_LBB259_4:
        mov rdi, qword[cur_text_section]
        mov rsi, qword[rsi + 64]
        mov eax, dword[ind]
        inc eax
        movsxd rdx, eax
        push 4
        pop rcx
        call greloc
ktcc_LBB259_6:
        or ebx, 232
        mov rax, qword[vtop]
        mov esi, dword[rax + 32]
        add esi, -4
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp oad
kt_load:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r12, rsi
        mov ebx, edi
        movzx r15d, word[rsi + 16]
        mov r14d, dword[rsi]
        mov rdx, qword[rsi + 32]
        mov eax, r15d
        and eax, 831
        cmp eax, 816
        mov qword[rbp - 48], rdx
        jne ktcc_LBB260_7
        mov rcx, qword[r12 + 64]
        test byte[rcx + 25], 1
        jne ktcc_LBB260_7
        mov eax, r14d
        and eax, 15
        cmp eax, 15
        ja ktcc_LBB260_3
        mov edx, 34560
        bt edx, eax
        mov r13d, ebx
        jae ktcc_LBB260_6
        push 1
        pop rdi
        call get_reg
        mov r13d, eax
        mov rcx, qword[r12 + 64]
ktcc_LBB260_6:
        mov esi, r13d
        or esi, 32
        mov edi, 139
        mov edx, r15d
        xor r8d, r8d
        call gen_modrm64
        or r13d, 288
        mov r15d, r13d
ktcc_LBB260_7:
        mov r13d, r14d
        and r13d, -14337
        mov edx, r15d
        and edx, 63
        bt r15d, 8
        jb ktcc_LBB260_8
        cmp edx, 51
        je ktcc_LBB260_42
        cmp edx, 50
        je ktcc_LBB260_40
        cmp edx, 48
        jne ktcc_LBB260_45
        bt r15d, 9
        jb ktcc_LBB260_36
        mov edi, r13d
        call is64_type
        mov ecx, ebx
        and ecx, 7
        or ecx, 184
        test eax, eax
        je ktcc_LBB260_39
        push 1
        pop rdi
        mov esi, ebx
        xor edx, edx
        call orex
        mov rdi, qword[r12 + 32]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gen_le64
ktcc_LBB260_8:
        cmp edx, 49
        jne ktcc_LBB260_12
        mov dword[rbp - 128], 4
        mov word[rbp - 112], 306
        movsxd rax, dword[rbp - 48]
        mov qword[rbp - 96], rax
        mov eax, 33552376
        bt rax, rbx
        mov r15d, ebx
        jae ktcc_LBB260_11
        push 1
        pop rdi
        call get_reg
        mov r15d, eax
ktcc_LBB260_11:
        lea rsi, [rbp - 128]
        mov edi, r15d
        call kt_load
ktcc_LBB260_12:
        mov eax, r14d
        and eax, 15
        cmp eax, 10
        je ktcc_LBB260_13
        cmp eax, 9
        je ktcc_LBB260_17
        cmp eax, 8
        jne ktcc_LBB260_18
        and ebx, 7
        mov ecx, 7212902
        jmp ktcc_LBB260_19
ktcc_LBB260_40:
        push 1
        pop rdi
        xor esi, esi
        mov edx, ebx
        mov ecx, 141
        call orex
        mov rdx, qword[r12 + 64]
        push 50
        pop rsi
        mov edi, ebx
        mov rcx, qword[rbp - 48]
        jmp ktcc_LBB260_41
ktcc_LBB260_17:
        and ebx, 7
        mov ecx, 8261619
        jmp ktcc_LBB260_19
ktcc_LBB260_42:
        xor edi, edi
        mov esi, ebx
        xor edx, edx
        xor ecx, ecx
        call orex
        mov r12, qword[rbp - 48]
        mov r14d, r12d
        and r14d, -257
        xor esi, esi
        cmp r14d, 149
        sete sil
        mov r15d, ebx
        and r15d, 7
        lea edi, [r15 + 184]
        call oad
        bt r12d, 8
        jae ktcc_LBB260_44
        mov edi, ebx
        and edi, 8
        shl edi, 5
        add edi, 890
        call o
        mov r12d, r14d
ktcc_LBB260_44:
        push 15
        pop rcx
        xor edi, edi
        mov esi, ebx
        xor edx, edx
        call orex
        mov edi, r12d
        call o
        or r15d, 192
        mov edi, r15d
ktcc_LBB260_56:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp o
ktcc_LBB260_13:
        push 5
        pop rbx
        mov ecx, 219
ktcc_LBB260_19:
        mov r14, qword[rbp - 48]
        xor edi, edi
        mov esi, r15d
        mov edx, ebx
        call orex
        mov rdx, qword[r12 + 64]
        mov edi, ebx
        mov esi, r15d
        mov ecx, r14d
ktcc_LBB260_41:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gen_modrm
ktcc_LBB260_45:
        mov eax, r15d
        and eax, 62
        cmp eax, 52
        jne ktcc_LBB260_46
        and r15d, 1
        xor edi, edi
        mov esi, ebx
        xor edx, edx
        xor ecx, ecx
        call orex
        mov r12d, ebx
        and r12d, 7
        or r12d, 184
        mov edi, r12d
        mov esi, r15d
        call oad
        mov edi, ebx
        and edi, 8
        shl edi, 5
        add edi, 1515
        call o
        mov rdi, qword[rbp - 48]
        call gsym
        xor edi, edi
        mov esi, ebx
        xor edx, edx
        xor ecx, ecx
        call orex
        xor r15d, 1
        mov edi, r12d
        mov esi, r15d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp oad
ktcc_LBB260_18:
        and r14d, -1703809
        mov ecx, 48655
        cmp r14d, 1
        je ktcc_LBB260_19
        cmp r14d, 2
        je ktcc_LBB260_25
        cmp r14d, 11
        je ktcc_LBB260_19
        cmp r14d, 18
        je ktcc_LBB260_26
        cmp r14d, 17
        jne ktcc_LBB260_27
        mov ecx, 46607
        jmp ktcc_LBB260_19
ktcc_LBB260_36:
        mov rax, qword[r12 + 64]
        mov ecx, ebx
        and ecx, 7
        test byte[rax + 25], 1
        lea r13d, [8*rcx + 5]
        push 1
        pop rdi
        jne ktcc_LBB260_63
        xor esi, esi
        mov edx, ebx
        mov ecx, 139
        call orex
        mov edi, r13d
        call o
        mov rsi, qword[r12 + 64]
        mov edi, ebx
        mov rdx, qword[rbp - 48]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gen_gotpcrel
ktcc_LBB260_46:
        cmp edx, ebx
        jne ktcc_LBB260_47
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB260_63:
        xor esi, esi
        mov edx, ebx
        mov ecx, 141
        call orex
        mov edi, r13d
        call o
        mov rsi, qword[r12 + 64]
        mov edi, r15d
        mov rdx, qword[rbp - 48]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gen_addrpc32
ktcc_LBB260_47:
        mov eax, ebx
        and eax, -8
        cmp eax, 16
        jne ktcc_LBB260_57
        cmp edx, 24
        jne ktcc_LBB260_50
        mov edi, -266052387
        call o
        mov edi, 1052658
        call o
        and ebx, 7
        lea edi, [8*rbx + 68]
        call o
        mov edi, 61476
        jmp ktcc_LBB260_56
ktcc_LBB260_3:
        mov r13d, ebx
        jmp ktcc_LBB260_6
ktcc_LBB260_39:
        xor edi, edi
        mov esi, ebx
        xor edx, edx
        call orex
        mov rdi, qword[rbp - 48]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gen_le32
ktcc_LBB260_25:
        mov ecx, 48911
        jmp ktcc_LBB260_19
ktcc_LBB260_26:
        mov ecx, 46863
        jmp ktcc_LBB260_19
ktcc_LBB260_27:
        cmp eax, 12
        ja ktcc_LBB260_62
        mov ecx, 4209
        bt ecx, eax
        jae ktcc_LBB260_62
        mov edi, r13d
        call is64_type
        test eax, eax
        je ktcc_LBB260_30
        mov rcx, qword[r12 + 64]
        mov edi, 139
        mov esi, ebx
        mov edx, r15d
        mov r8, qword[rbp - 48]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gen_modrm64
ktcc_LBB260_57:
        cmp ebx, 24
        jne ktcc_LBB260_60
        and r15d, 56
        cmp r15d, 16
        jne ktcc_LBB260_62
        mov edi, 1118194
        call o
        push 68
        pop rdi
        call o
        mov edi, 61476
        call o
        mov edi, -266058531
        jmp ktcc_LBB260_56
ktcc_LBB260_50:
        mov eax, r15d
        and eax, 56
        cmp eax, 16
        jne ktcc_LBB260_62
        and r14d, 15
        mov edi, 1052659
        cmp r14d, 8
        je ktcc_LBB260_54
        cmp r14d, 9
        jne ktcc_LBB260_62
        mov edi, 1052658
ktcc_LBB260_54:
        call o
        and r15d, 7
        lea edi, [r15 + 8*rbx]
        jmp ktcc_LBB260_55
ktcc_LBB260_60:
        push 1
        pop rdi
        mov esi, ebx
        mov ecx, 137
        call orex
        and ebx, 7
        and r15d, 31
        lea edi, [rbx + 8*r15]
ktcc_LBB260_55:
        or edi, 192
        jmp ktcc_LBB260_56
ktcc_LBB260_30:
        mov ecx, 139
        jmp ktcc_LBB260_19
ktcc_LBB260_62:
        call abort
get_reg:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rax, qword[vtop]
        xor ebx, ebx
        lea rcx, [reg_classes]
        lea rdx, [__vstack+80]
ktcc_LBB261_1:
        cmp rbx, 25
        je ktcc_LBB261_2
        test dword[rcx + 4*rbx], edi
        je ktcc_LBB261_15
        mov rsi, rdx
ktcc_LBB261_12:
        cmp rsi, rax
        ja ktcc_LBB261_9
        movzx r8d, word[rsi + 16]
        and r8d, 63
        cmp rbx, r8
        je ktcc_LBB261_15
        movzx r8d, word[rsi + 18]
        and r8d, 63
        add rsi, 80
        cmp rbx, r8
        jne ktcc_LBB261_12
ktcc_LBB261_15:
        inc rbx
        jmp ktcc_LBB261_1
ktcc_LBB261_2:
        lea rdx, [__vstack+80]
        push -1
        pop rbx
ktcc_LBB261_3:
        cmp rdx, rax
        ja ktcc_LBB261_9
        movzx esi, word[rdx + 18]
        and esi, 63
        cmp si, 47
        ja ktcc_LBB261_6
        test dword[rcx + 4*rsi], edi
        jne ktcc_LBB261_8
ktcc_LBB261_6:
        movzx esi, word[rdx + 16]
        and esi, 63
        cmp si, 47
        ja ktcc_LBB261_16
        test dword[rcx + 4*rsi], edi
        jne ktcc_LBB261_8
ktcc_LBB261_16:
        add rdx, 80
        jmp ktcc_LBB261_3
ktcc_LBB261_8:
        movzx ebx, si
        mov edi, ebx
        call save_reg
ktcc_LBB261_9:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
is64_type:
        push rbp
        mov rbp, rsp
        and edi, 15
        mov eax, edi
        or eax, 2
        cmp eax, 6
        jne ktcc_LBB262_2
        push 1
        pop rax
        jmp ktcc_LBB262_3
ktcc_LBB262_2:
        xor eax, eax
        cmp edi, 12
        sete al
ktcc_LBB262_3:
        pop rbp
        ret
save_reg:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r15d, edi
        lea r13, [__vstack+80]
        xor r14d, r14d
        push 1
        pop rbx
        xor ecx, ecx
ktcc_LBB263_1:
        cmp r13, qword[vtop]
        ja ktcc_LBB263_18
        movzx eax, word[r13 + 16]
        movzx edx, ax
        mov r12d, edx
        and r12d, 63
        cmp r15d, r12d
        jne ktcc_LBB263_3
ktcc_LBB263_5:
        test ecx, ecx
        jne ktcc_LBB263_13
        bt edx, 8
        jb ktcc_LBB263_9
        mov eax, dword[r13]
        and eax, 15
        cmp eax, 15
        ja ktcc_LBB263_9
        mov ecx, 38656
        bt ecx, eax
        mov r15, r13
        jb ktcc_LBB263_10
ktcc_LBB263_9:
        lea r15, [char_pointer_type]
ktcc_LBB263_10:
        mov rdi, r15
        lea rsi, [rbp - 44]
        call type_size
        mov ecx, dword[loc]
        xor edx, edx
        sub edx, dword[rbp - 44]
        sub ecx, eax
        and edx, ecx
        mov dword[loc], edx
        mov eax, dword[r15]
        mov dword[rbp - 128], eax
        mov word[rbp - 112], 306
        movsxd rax, edx
        mov qword[rbp - 96], rax
        mov edi, r12d
        lea rsi, [rbp - 128]
        call kt_store
        cmp r12d, 24
        jne ktcc_LBB263_12
        mov edi, 55517
        call o
ktcc_LBB263_12:
        mov r14d, dword[loc]
        movzx eax, word[r13 + 16]
        mov r15d, r12d
ktcc_LBB263_13:
        bt eax, 8
        jb ktcc_LBB263_14
        mov edi, dword[r13]
        call lvalue_type
        or eax, 50
        jmp ktcc_LBB263_16
ktcc_LBB263_3:
        mov esi, dword[r13]
        and esi, 15
        cmp esi, 12
        jne ktcc_LBB263_17
        movzx esi, word[r13 + 18]
        and esi, 63
        cmp r15d, esi
        je ktcc_LBB263_5
        jmp ktcc_LBB263_17
ktcc_LBB263_14:
        and eax, 32704
        or eax, 49
ktcc_LBB263_16:
        mov word[r13 + 16], ax
        mov word[r13 + 18], 48
        movsxd rax, r14d
        mov qword[r13 + 32], rax
        mov ecx, ebx
ktcc_LBB263_17:
        add r13, 80
        jmp ktcc_LBB263_1
ktcc_LBB263_18:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kt_store:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, rsi
        mov r14d, edi
        mov r13d, dword[rsi]
        mov eax, dword[rsi + 32]
        mov dword[rbp - 44], eax
        movzx ebx, word[rsi + 16]
        and r13d, 15
        mov eax, ebx
        and eax, 575
        xor r12d, r12d
        cmp eax, 560
        jne ktcc_LBB264_2
        mov edi, 1936204
        call o
        mov rsi, qword[r15 + 64]
        mov edx, dword[r15 + 32]
        push 11
        pop rdi
        call gen_gotpcrel
        mov edi, r13d
        call is64_type
        lea r12d, [8*rax + 65]
ktcc_LBB264_2:
        and ebx, 63
        cmp r13d, 2
        je ktcc_LBB264_13
        cmp r13d, 10
        je ktcc_LBB264_9
        cmp r13d, 9
        je ktcc_LBB264_8
        cmp r13d, 8
        jne ktcc_LBB264_10
        push 102
        pop rdi
        call o
        mov edi, r12d
        call o
        mov edi, 32271
        jmp ktcc_LBB264_7
ktcc_LBB264_9:
        mov edi, 49369
        call o
        mov edi, r12d
        call o
        mov edi, 219
        call o
        push 7
        pop r14
        jmp ktcc_LBB264_17
ktcc_LBB264_8:
        push 102
        pop rdi
        call o
        mov edi, r12d
        call o
        mov edi, 54799
ktcc_LBB264_7:
        call o
        and r14d, 7
        jmp ktcc_LBB264_17
ktcc_LBB264_13:
        push 102
        pop rdi
        call o
        mov edi, r12d
        call o
        jmp ktcc_LBB264_14
ktcc_LBB264_10:
        mov edi, r12d
        call o
        cmp r13d, 11
        je ktcc_LBB264_12
        cmp r13d, 1
        jne ktcc_LBB264_14
ktcc_LBB264_12:
        xor edi, edi
        xor esi, esi
        mov edx, r14d
        mov ecx, 136
        jmp ktcc_LBB264_16
ktcc_LBB264_14:
        mov edi, r13d
        call is64_type
        test eax, eax
        je ktcc_LBB264_15
        test r12d, r12d
        je ktcc_LBB264_24
        mov edi, 137
        call o
        jmp ktcc_LBB264_23
ktcc_LBB264_15:
        xor edi, edi
        xor esi, esi
        mov edx, r14d
        mov ecx, 137
ktcc_LBB264_16:
        call orex
ktcc_LBB264_17:
        test r12d, r12d
        je ktcc_LBB264_18
ktcc_LBB264_23:
        lea edi, [8*r14 + 3]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp o
ktcc_LBB264_18:
        mov eax, ebx
        or eax, 2
        cmp eax, 50
        je ktcc_LBB264_20
        test byte[r15 + 17], 1
        jne ktcc_LBB264_20
ktcc_LBB264_26:
        cmp ebx, r14d
        jne ktcc_LBB264_29
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB264_20:
        movzx esi, word[r15 + 16]
        mov rdx, qword[r15 + 64]
        mov edi, r14d
        mov ecx, dword[rbp - 44]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gen_modrm
ktcc_LBB264_24:
        mov eax, ebx
        or eax, 2
        cmp eax, 50
        je ktcc_LBB264_28
        test byte[r15 + 17], 1
        je ktcc_LBB264_26
ktcc_LBB264_28:
        movzx edx, word[r15 + 16]
        mov rcx, qword[r15 + 64]
        mov edi, 137
        mov esi, r14d
        mov r8d, dword[rbp - 44]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gen_modrm64
ktcc_LBB264_29:
        call abort
parse_asm_operands:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp dword[tok], 58
        je ktcc_LBB265_16
        mov r14d, edx
        mov r15, rdi
        mov qword[rbp - 48], rsi
        movsxd r12, dword[rsi]
        imul rax, r12, 72
        add r15, rax
        lea r13d, [r12 + 1]
        push 41
        pop rbx
ktcc_LBB265_2:
        cmp r12, 30
        jge ktcc_LBB265_17
        and dword[r15], 0
        mov eax, dword[tok]
        cmp eax, 91
        jne ktcc_LBB265_6
        call next
        mov eax, dword[tok]
        cmp eax, 255
        jle ktcc_LBB265_18
        mov dword[r15], eax
        call next
        push 93
        pop rdi
        call skip
        mov eax, dword[tok]
ktcc_LBB265_6:
        cmp eax, 185
        jne ktcc_LBB265_19
        movsxd rdi, dword[tokc]
        call tcc_malloc
        mov qword[r15 + 8], rax
        mov rsi, qword[tokc+8]
        mov rdi, rax
        call strcpy
        call next
        push 40
        pop rdi
        call skip
        call gexpr
        test r14d, r14d
        je ktcc_LBB265_9
        call test_lvalue
        jmp ktcc_LBB265_13
ktcc_LBB265_9:
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        bt eax, 8
        jae ktcc_LBB265_13
        and eax, 63
        cmp eax, 49
        setne cl
        cmp eax, 48
        setae al
        test cl, al
        jne ktcc_LBB265_13
        mov rdi, qword[r15 + 8]
        push 109
        pop rsi
        call strchr
        test rax, rax
        jne ktcc_LBB265_13
        push 1
        pop rdi
        call gv
ktcc_LBB265_13:
        mov rax, qword[vtop]
        mov qword[r15 + 32], rax
        mov edi, ebx
        call skip
        cmp dword[tok], 44
        jne ktcc_LBB265_15
        call next
        add r15, 72
        inc r13d
        inc r12
        jmp ktcc_LBB265_2
ktcc_LBB265_15:
        mov rax, qword[rbp - 48]
        mov dword[rax], r13d
ktcc_LBB265_16:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB265_17:
        lea rdi, [ktcc_L_str_258]
        xor eax, eax
        call tcc_error
ktcc_LBB265_19:
        lea rdi, [ktcc_L_str_206]
        call expect
ktcc_LBB265_18:
        lea rdi, [ktcc_L_str_105]
        call expect
asm_gen_code:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov dword[rbp - 44], r9d
        mov r13d, ecx
        mov r12d, edx
        mov r14d, esi
        mov rbx, rdi
        lea rdi, [rbp - 52]
        push 8
        pop rdx
        mov rsi, r8
        call memcpy
        xor eax, eax
        test r14d, r14d
        cmovle r14d, eax
        imul rcx, r14, 72
ktcc_LBB266_1:
        cmp rcx, rax
        je ktcc_LBB266_5
        movsxd rdx, dword[rbx + rax + 52]
        test rdx, rdx
        js ktcc_LBB266_4
        mov byte[rbp + rdx - 52], 1
ktcc_LBB266_4:
        add rax, 72
        jmp ktcc_LBB266_1
ktcc_LBB266_5:
        xor r15d, r15d
        test r13d, r13d
        je ktcc_LBB266_6
        test r12d, r12d
        cmovle r12d, r15d
        imul r12, r12, 72
        push 80
        pop r13
        push 2
        pop r14
        mov qword[rbp - 64], r12
ktcc_LBB266_24:
        cmp r12, r15
        je ktcc_LBB266_25
        mov edi, dword[rbx + r15 + 52]
        test edi, edi
        js ktcc_LBB266_37
        mov rsi, qword[rbx + r15 + 32]
        movzx eax, word[rsi + 16]
        and eax, 63
        cmp ax, 49
        jne ktcc_LBB266_34
        cmp dword[rbx + r15 + 60], 0
        jne ktcc_LBB266_37
        mov rcx, r13
        lea rdx, [rbp - 144]
        mov rdi, rdx
        rep movsb
        mov r13d, dword[rbp - 128]
        and r13d, -64
        lea eax, [r13 + 50]
        mov word[rbp - 128], ax
        mov r12d, dword[rbp - 44]
        mov edi, r12d
        mov rsi, rdx
        call kt_load
        or r13d, r12d
        mov r12, qword[rbp - 64]
        mov word[rbp - 128], r13w
        push 80
        pop r13
        mov edi, dword[rbx + r15 + 52]
        lea rsi, [rbp - 144]
        jmp ktcc_LBB266_36
ktcc_LBB266_34:
        call kt_store
        cmp dword[rbx + r15 + 56], 0
        je ktcc_LBB266_37
        mov rsi, qword[rbx + r15 + 32]
        mov rcx, r13
        lea rax, [rbp - 144]
        mov rdi, rax
        rep movsb
        add qword[rbp - 112], 4
        mov edi, r14d
        mov rsi, rax
ktcc_LBB266_36:
        call kt_store
ktcc_LBB266_37:
        add r15, 72
        jmp ktcc_LBB266_24
ktcc_LBB266_25:
        lea rbx, [asm_gen_code.reg_saved]
ktcc_LBB266_26:
        test r14d, r14d
        js ktcc_LBB266_38
        mov eax, r14d
        movzx edi, byte[rax + rbx]
        cmp byte[rbp + rdi - 52], 0
        je ktcc_LBB266_29
        add edi, 88
        call g
ktcc_LBB266_29:
        dec r14d
        jmp ktcc_LBB266_26
ktcc_LBB266_6:
        lea r13, [asm_gen_code.reg_saved]
ktcc_LBB266_7:
        cmp r15, 3
        je ktcc_LBB266_8
        movzx edi, byte[r15 + r13]
        cmp byte[rbp + rdi - 52], 0
        je ktcc_LBB266_16
        add edi, 80
        call g
ktcc_LBB266_16:
        inc r15
        jmp ktcc_LBB266_7
ktcc_LBB266_8:
        movsxd r13, r12d
        add rbx, 64
        xor r15d, r15d
        lea r12, [rbp - 144]
ktcc_LBB266_9:
        cmp r14, r15
        je ktcc_LBB266_38
        mov eax, dword[rbx - 12]
        test eax, eax
        js ktcc_LBB266_22
        mov rsi, qword[rbx - 32]
        movzx ecx, word[rsi + 16]
        and ecx, 63
        cmp cx, 49
        jne ktcc_LBB266_17
        cmp dword[rbx - 4], 0
        je ktcc_LBB266_17
        push 80
        pop rcx
        mov rdi, r12
        rep movsb
        mov ecx, dword[rbp - 128]
        and ecx, -64
        or ecx, 50
        mov word[rbp - 128], cx
        mov edi, eax
        jmp ktcc_LBB266_21
ktcc_LBB266_17:
        cmp r15, r13
        jge ktcc_LBB266_19
        cmp dword[rbx], 0
        je ktcc_LBB266_22
ktcc_LBB266_19:
        mov edi, eax
        call kt_load
        cmp dword[rbx - 8], 0
        je ktcc_LBB266_22
        mov rsi, qword[rbx - 32]
        push 80
        pop rcx
        mov rdi, r12
        rep movsb
        add qword[rbp - 112], 4
        push 2
        pop rdi
ktcc_LBB266_21:
        mov rsi, r12
        call kt_load
ktcc_LBB266_22:
        inc r15
        add rbx, 72
        jmp ktcc_LBB266_9
ktcc_LBB266_38:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
find_constraint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rcx
        mov r15, rdx
        mov r14d, esi
        movsx ecx, byte[rdx]
        mov eax, ecx
        add eax, -58
        cmp eax, -10
        jae ktcc_LBB267_1
        push -1
        pop r12
        cmp cl, 91
        jne ktcc_LBB267_12
        mov r13, rdi
        inc r15
        push 93
        pop rsi
        mov rdi, r15
        call strchr
        test rax, rax
        je ktcc_LBB267_12
        mov qword[rbp - 48], rax
        mov esi, eax
        sub esi, r15d
        mov rdi, r15
        call tok_alloc
        xor ecx, ecx
        test r14d, r14d
        cmovle r14d, ecx
ktcc_LBB267_8:
        cmp r14d, ecx
        je ktcc_LBB267_11
        movsxd rdx, ecx
        imul rdx, rdx, 72
        mov edx, dword[r13 + rdx]
        cmp edx, dword[rax + 40]
        je ktcc_LBB267_10
        inc ecx
        jmp ktcc_LBB267_8
ktcc_LBB267_1:
        xor eax, eax
ktcc_LBB267_2:
        movsx ecx, cl
        lea edx, [rcx - 58]
        cmp edx, -10
        jb ktcc_LBB267_4
        imul eax, eax, 10
        add eax, ecx
        add eax, -48
        mov cl, byte[r15 + 1]
        inc r15
        jmp ktcc_LBB267_2
ktcc_LBB267_4:
        cmp eax, r14d
        push -1
        pop r12
        cmovb r12d, eax
        jmp ktcc_LBB267_12
ktcc_LBB267_10:
        mov r12d, ecx
ktcc_LBB267_11:
        mov r15, qword[rbp - 48]
        inc r15
ktcc_LBB267_12:
        test rbx, rbx
        je ktcc_LBB267_14
        mov qword[rbx], r15
ktcc_LBB267_14:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
expr_land_const:
        push rbp
        mov rbp, rsp
        call expr_or
ktcc_LBB268_1:
        cmp dword[tok], 160
        jne ktcc_LBB268_3
        call next
        call expr_or
        mov edi, 160
        call gen_op
        jmp ktcc_LBB268_1
ktcc_LBB268_3:
        pop rbp
        ret
compare_types:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ecx, dword[rdi]
        test edx, edx
        mov eax, -1689473
        mov edx, -1695617
        cmove edx, eax
        mov r8d, ecx
        and r8d, edx
        and edx, dword[rsi]
        and ecx, 15
        mov r9d, -1697665
        mov eax, r8d
        and eax, r9d
        and r9d, edx
        cmp ecx, 1
        cmove eax, r8d
        cmove r9d, edx
        cmp eax, r9d
        jne ktcc_LBB269_1
        and eax, 15
        cmp eax, 7
        je ktcc_LBB269_6
        push 1
        pop rbx
        cmp eax, 6
        je ktcc_LBB269_7
        cmp eax, 4
        jne ktcc_LBB269_18
        mov rdi, qword[rdi + 8]
        add rdi, 24
        mov rsi, qword[rsi + 8]
        add rsi, 24
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp is_compatible_types
ktcc_LBB269_7:
        mov r15, qword[rdi + 8]
        mov r14, qword[rsi + 8]
        lea rdi, [r15 + 24]
        lea rsi, [r14 + 24]
        call is_compatible_types
        test eax, eax
        je ktcc_LBB269_1
        mov eax, dword[r14 + 8]
        xor eax, dword[r15 + 8]
        test al, 7
        je ktcc_LBB269_9
ktcc_LBB269_1:
        xor ebx, ebx
ktcc_LBB269_18:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB269_6:
        mov rax, qword[rdi + 8]
        xor ebx, ebx
        cmp rax, qword[rsi + 8]
ktcc_LBB269_17:
        sete bl
        jmp ktcc_LBB269_18
ktcc_LBB269_9:
        mov rax, qword[r15 + 16]
        cmp rax, 2
        je ktcc_LBB269_18
        mov rcx, qword[r14 + 16]
        cmp rcx, 2
        je ktcc_LBB269_18
        cmp rax, rcx
        jne ktcc_LBB269_1
ktcc_LBB269_12:
        test r15, r15
        je ktcc_LBB269_16
        test r14, r14
        je ktcc_LBB269_1
        lea rdi, [r15 + 24]
        lea rsi, [r14 + 24]
        mov edx, ebx
        call compare_types
        test eax, eax
        je ktcc_LBB269_1
        mov r15, qword[r15 + 40]
        mov r14, qword[r14 + 40]
        jmp ktcc_LBB269_12
ktcc_LBB269_16:
        xor ebx, ebx
        test r14, r14
        jmp ktcc_LBB269_17
vrotb:
        push rbp
        mov rbp, rsp
        sub rsp, 80
        mov rax, qword[vtop]
        push 1
        pop r8
        sub r8d, edi
        movsxd rcx, r8d
        imul rsi, rcx, 80
        add rsi, rax
        push 80
        pop rdx
        lea rdi, [rbp - 80]
ktcc_LBB270_1:
        mov rcx, rdx
        rep movsb
        test r8d, r8d
        je ktcc_LBB270_3
        movsxd rcx, r8d
        imul rdi, rcx, 80
        add rdi, rax
        inc r8d
        movsxd rcx, r8d
        imul rsi, rcx, 80
        add rsi, rax
        jmp ktcc_LBB270_1
ktcc_LBB270_3:
        push 80
        pop rcx
        lea rsi, [rbp - 80]
        mov rdi, rax
        rep movsb
        add rsp, 80
        pop rbp
        ret
vpushv:
        mov rsi, rdi
        mov rdi, qword[vtop]
        lea rax, [__vstack+20480]
        cmp rdi, rax
        jae ktcc_LBB271_2
        add rdi, 80
        mov qword[vtop], rdi
        push 80
        pop rcx
        rep movsb
        ret
ktcc_LBB271_2:
        push rbp
        mov rbp, rsp
        lea rdi, [ktcc_L_str_277]
        xor eax, eax
        call tcc_error
vpushll:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        push 12
        pop rdi
        pop rbp
        jmp vpush64
check_comparison_pointer_types:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        call is_null_pointer
        test eax, eax
        jne ktcc_LBB273_22
        mov rdi, r14
        call is_null_pointer
        test eax, eax
        je ktcc_LBB273_2
ktcc_LBB273_22:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB273_2:
        mov ecx, dword[r15]
        and ecx, 15
        mov eax, dword[r14]
        and eax, 15
        cmp ecx, 12
        ja ktcc_LBB273_4
        mov edx, 4103
        bt edx, ecx
        jae ktcc_LBB273_4
        cmp ebx, 45
        jne ktcc_LBB273_18
ktcc_LBB273_6:
        cmp ecx, 6
        je ktcc_LBB273_9
        cmp ecx, 4
        jne ktcc_LBB273_21
        mov r15, qword[r15 + 8]
        add r15, 24
ktcc_LBB273_9:
        cmp eax, 6
        je ktcc_LBB273_12
        cmp eax, 4
        jne ktcc_LBB273_21
        mov r14, qword[r14 + 8]
        add r14, 24
ktcc_LBB273_12:
        mov eax, dword[r15]
        and eax, 15
        cmp eax, 3
        je ktcc_LBB273_22
        mov eax, dword[r14]
        and eax, 15
        cmp eax, 3
        je ktcc_LBB273_22
        movups xmm0, dqword[r15]
        lea rdi, [rbp - 64]
        movaps dqword[rdi], xmm0
        movups xmm0, dqword[r14]
        lea rsi, [rbp - 48]
        mov eax, -14353
        and dword[rdi], eax
        movaps dqword[rsi], xmm0
        and dword[rsi], eax
        call is_compatible_types
        test eax, eax
        jne ktcc_LBB273_22
        cmp ebx, 45
        je ktcc_LBB273_21
        lea rdi, [ktcc_L_str_284]
        jmp ktcc_LBB273_20
ktcc_LBB273_4:
        cmp eax, 3
        setb dl
        cmp eax, 12
        sete sil
        cmp ebx, 45
        je ktcc_LBB273_6
        or dl, sil
        je ktcc_LBB273_6
ktcc_LBB273_18:
        cmp ebx, 160
        jae ktcc_LBB273_22
        lea rdi, [ktcc_L_str_282]
ktcc_LBB273_20:
        xor eax, eax
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp tcc_warning
ktcc_LBB273_21:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_283]
        mov rsi, rax
        xor eax, eax
        call tcc_error
vla_runtime_pointed_size:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov rdi, qword[rdi + 8]
        add rdi, 24
        lea rsi, [rbp - 4]
        call vla_runtime_type_size
        add rsp, 16
        pop rbp
        ret
vrott:
        push rbp
        mov rbp, rsp
        sub rsp, 80
        mov edx, edi
        mov rax, qword[vtop]
        push 80
        pop r8
        lea rdi, [rbp - 80]
        mov rcx, r8
        mov rsi, rax
        rep movsb
        lea r10d, [rdx - 1]
        mov rdi, rax
ktcc_LBB275_1:
        sub r10, 1
        jb ktcc_LBB275_3
        lea r9, [rdi - 80]
        mov rcx, r8
        mov rsi, r9
        rep movsb
        mov rdi, r9
        jmp ktcc_LBB275_1
ktcc_LBB275_3:
        push 1
        pop rcx
        sub ecx, edx
        movsxd rcx, ecx
        imul rcx, rcx, 80
        add rax, rcx
        push 80
        pop rcx
        lea rsi, [rbp - 80]
        mov rdi, rax
        rep movsb
        add rsp, 80
        pop rbp
        ret
        align 16
ktcc_LCPI276_0:
        dd 43
        dd 124
        dd 94
        dd 1
gen_opic:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edi
        mov rsi, qword[vtop]
        mov r11d, dword[rsi - 80]
        movzx r8d, word[rsi - 64]
        mov eax, 831
        and r8d, eax
        movzx edx, word[rsi + 16]
        and edx, eax
        cmp dx, 48
        sete al
        cmp r8w, 48
        jne ktcc_LBB276_2
        mov r14, qword[rsi - 48]
        jmp ktcc_LBB276_3
ktcc_LBB276_2:
        xor r14d, r14d
ktcc_LBB276_3:
        mov r10d, dword[rsi]
        mov r9d, r11d
        and r9d, 15
        cmp dx, 48
        jne ktcc_LBB276_5
        mov rcx, qword[rsi + 32]
        jmp ktcc_LBB276_6
ktcc_LBB276_5:
        xor ecx, ecx
ktcc_LBB276_6:
        mov r15d, r10d
        and r15d, 15
        xor edi, edi
        cmp r9d, 12
        sete r9b
        je ktcc_LBB276_8
        mov r12d, r14d
        and r14d, -2147483648
        neg r14
        xor r13d, r13d
        test r11b, 16
        cmove r13, r14
        or r13, r12
        mov r14, r13
ktcc_LBB276_8:
        cmp r15d, 12
        je ktcc_LBB276_10
        mov r11d, ecx
        and ecx, -2147483648
        neg rcx
        xor r12d, r12d
        test r10b, 16
        cmove r12, rcx
        or r12, r11
        mov rcx, r12
ktcc_LBB276_10:
        mov r10d, edx
        xor r10d, 48
        movzx r11d, r8w
        xor r11d, 48
        or r11w, r10w
        jne ktcc_LBB276_36
        lea eax, [rbx - 176]
        cmp eax, 3
        jb ktcc_LBB276_53
        mov dil, r9b
        shl edi, 5
        or edi, 31
        cmp ebx, 1
        je ktcc_LBB276_128
        cmp ebx, 2
        je ktcc_LBB276_126
        cmp ebx, 37
        je ktcc_LBB276_53
        cmp ebx, 38
        je ktcc_LBB276_118
        cmp ebx, 42
        je ktcc_LBB276_127
        cmp ebx, 201
        je ktcc_LBB276_122
        cmp ebx, 45
        je ktcc_LBB276_116
        cmp ebx, 47
        je ktcc_LBB276_53
        cmp ebx, 94
        je ktcc_LBB276_113
        cmp ebx, 124
        je ktcc_LBB276_107
        cmp ebx, 146
        je ktcc_LBB276_120
        cmp ebx, 147
        je ktcc_LBB276_110
        cmp ebx, 148
        je ktcc_LBB276_108
        cmp ebx, 149
        je ktcc_LBB276_123
        cmp ebx, 150
        je ktcc_LBB276_111
        cmp ebx, 151
        je ktcc_LBB276_125
        cmp ebx, 156
        je ktcc_LBB276_115
        cmp ebx, 157
        je ktcc_LBB276_121
        cmp ebx, 158
        je ktcc_LBB276_119
        cmp ebx, 159
        je ktcc_LBB276_109
        cmp ebx, 160
        je ktcc_LBB276_114
        cmp ebx, 161
        je ktcc_LBB276_112
        cmp ebx, 43
        jne ktcc_LBB276_71
        add rcx, r14
        jmp ktcc_LBB276_131
ktcc_LBB276_36:
        cmp r8w, 48
        jne ktcc_LBB276_42
        lea esi, [rbx - 38]
        cmp esi, 56
        ja ktcc_LBB276_39
        mov rdi, 72057594037927985
        bt rdi, rsi
        jb ktcc_LBB276_40
ktcc_LBB276_39:
        cmp ebx, 124
        jne ktcc_LBB276_62
ktcc_LBB276_40:
        call vswap
        mov al, 1
        cmp byte[const_wanted], 0
        mov rcx, r14
        je ktcc_LBB276_64
        mov rcx, r14
        jmp ktcc_LBB276_92
ktcc_LBB276_42:
        cmp dx, 48
        sete al
        mov sil, byte[const_wanted]
        not sil
        test sil, al
        je ktcc_LBB276_63
ktcc_LBB276_43:
        test rcx, rcx
        je ktcc_LBB276_59
        cmp ebx, 124
        jne ktcc_LBB276_46
        cmp rcx, -1
        je ktcc_LBB276_61
ktcc_LBB276_46:
        cmp ebx, 124
        jne ktcc_LBB276_49
        cmp r15d, 12
        je ktcc_LBB276_49
        mov eax, 4294967295
        cmp rcx, rax
        je ktcc_LBB276_61
ktcc_LBB276_49:
        cmp rcx, 1
        jne ktcc_LBB276_92
        cmp ebx, 177
        je ktcc_LBB276_52
        cmp ebx, 37
        jne ktcc_LBB276_165
ktcc_LBB276_52:
        mov rax, qword[vtop]
        and qword[rax + 32], 0
        jmp ktcc_LBB276_61
ktcc_LBB276_53:
        test rcx, rcx
        je ktcc_LBB276_70
        cmp ebx, 37
        je ktcc_LBB276_132
        cmp ebx, 176
        je ktcc_LBB276_129
        cmp ebx, 177
        jne ktcc_LBB276_133
        mov rax, r14
        xor edx, edx
        div rcx
        jmp ktcc_LBB276_58
ktcc_LBB276_59:
        cmp ebx, 38
        je ktcc_LBB276_61
        cmp ebx, 42
        jne ktcc_LBB276_91
ktcc_LBB276_61:
        call vswap
        jmp ktcc_LBB276_151
ktcc_LBB276_62:
        cmp byte[const_wanted], 0
        je ktcc_LBB276_64
ktcc_LBB276_63:
        cmp dx, 48
        jne ktcc_LBB276_71
        jmp ktcc_LBB276_92
ktcc_LBB276_64:
        test r14, r14
        je ktcc_LBB276_67
        cmp ebx, 2
        jne ktcc_LBB276_69
        cmp r14, -1
        jne ktcc_LBB276_69
        jmp ktcc_LBB276_151
ktcc_LBB276_67:
        lea edx, [rbx - 1]
        cmp edx, 2
        jb ktcc_LBB276_151
        cmp ebx, 201
        je ktcc_LBB276_151
ktcc_LBB276_69:
        test al, al
        jne ktcc_LBB276_43
        jmp ktcc_LBB276_71
ktcc_LBB276_70:
        cmp byte[const_wanted], 1
        je ktcc_LBB276_166
ktcc_LBB276_71:
        mov r12, qword[vtop]
        cmp byte[nocode_wanted], 0
        je ktcc_LBB276_73
        add r12, -80
        mov qword[vtop], r12
        jmp ktcc_LBB276_152
ktcc_LBB276_73:
        mov edi, dword[r12 - 80]
        call is64_type
        mov r14d, eax
        xor r15d, r15d
        lea eax, [rbx - 176]
        cmp eax, 2
        jb ktcc_LBB276_135
        movzx eax, word[r12 + 16]
        and eax, 831
        cmp ebx, 1
        je ktcc_LBB276_140
        cmp ebx, 2
        je ktcc_LBB276_144
        cmp ebx, 37
        je ktcc_LBB276_134
        cmp ebx, 38
        je ktcc_LBB276_153
        cmp ebx, 42
        je ktcc_LBB276_142
        cmp ebx, 43
        je ktcc_LBB276_156
        cmp ebx, 45
        je ktcc_LBB276_136
        cmp ebx, 47
        je ktcc_LBB276_134
        cmp ebx, 94
        je ktcc_LBB276_154
        cmp ebx, 124
        je ktcc_LBB276_145
        cmp ebx, 178
        je ktcc_LBB276_134
        cmp ebx, 201
        je ktcc_LBB276_146
        cmp ebx, 196
        je ktcc_LBB276_141
        cmp ebx, 197
        je ktcc_LBB276_136
        cmp ebx, 198
        je ktcc_LBB276_143
        cmp ebx, 195
        je ktcc_LBB276_156
        push 56
        jmp ktcc_LBB276_155
ktcc_LBB276_91:
        xor ecx, ecx
ktcc_LBB276_92:
        cmp ebx, 42
        setne al
        cmp ebx, 47
        setne dl
        mov esi, ebx
        and esi, -3
        cmp esi, 176
        setne sil
        and sil, dl
        test al, sil
        jne ktcc_LBB276_94
        cmp rcx, 1
        je ktcc_LBB276_151
ktcc_LBB276_94:
        movd xmm0, ebx
        pshufd xmm0, xmm0, 0
        cmp ebx, 45
        sete al
        cmp ebx, 201
        sete dl
        cmp ebx, 2
        pcmpeqd xmm0, dqword[ktcc_LCPI276_0]
        sete sil
        movmskps edi, xmm0
        test edi, edi
        setne dil
        or sil, al
        or sil, dl
        or sil, dil
        cmp sil, 1
        jne ktcc_LBB276_96
        test rcx, rcx
        je ktcc_LBB276_151
ktcc_LBB276_96:
        cmp ebx, 38
        jne ktcc_LBB276_98
        cmp rcx, -1
        je ktcc_LBB276_151
ktcc_LBB276_98:
        cmp ebx, 42
        je ktcc_LBB276_103
        cmp ebx, 43
        je ktcc_LBB276_137
        cmp ebx, 45
        je ktcc_LBB276_137
        cmp ebx, 178
        je ktcc_LBB276_103
        cmp ebx, 176
        jne ktcc_LBB276_71
ktcc_LBB276_103:
        lea rax, [rcx - 1]
        mov rdx, rcx
        xor rdx, rax
        cmp rdx, rax
        jbe ktcc_LBB276_71
        push -1
        pop rax
ktcc_LBB276_105:
        test rcx, rcx
        je ktcc_LBB276_139
        shr rcx, 1
        inc rax
        jmp ktcc_LBB276_105
ktcc_LBB276_107:
        or rcx, r14
        jmp ktcc_LBB276_131
ktcc_LBB276_108:
        xor eax, eax
        cmp r14, rcx
        sete al
        jmp ktcc_LBB276_130
ktcc_LBB276_109:
        xor eax, eax
        cmp r14, rcx
        setg al
        jmp ktcc_LBB276_130
ktcc_LBB276_110:
        xor eax, eax
        cmp r14, rcx
        setae al
        jmp ktcc_LBB276_130
ktcc_LBB276_111:
        xor eax, eax
        cmp r14, rcx
        setbe al
        jmp ktcc_LBB276_130
ktcc_LBB276_112:
        xor eax, eax
        or r14, rcx
        jmp ktcc_LBB276_124
ktcc_LBB276_113:
        xor rcx, r14
        jmp ktcc_LBB276_131
ktcc_LBB276_114:
        test r14, r14
        setne al
        test rcx, rcx
        setne cl
        and cl, al
        movzx ecx, cl
        jmp ktcc_LBB276_131
ktcc_LBB276_115:
        xor eax, eax
        cmp r14, rcx
        setl al
        jmp ktcc_LBB276_130
ktcc_LBB276_116:
        sub r14, rcx
        jmp ktcc_LBB276_117
ktcc_LBB276_118:
        and rcx, r14
        jmp ktcc_LBB276_131
ktcc_LBB276_119:
        xor eax, eax
        cmp r14, rcx
        setle al
        jmp ktcc_LBB276_130
ktcc_LBB276_120:
        xor eax, eax
        cmp r14, rcx
        setb al
        jmp ktcc_LBB276_130
ktcc_LBB276_121:
        xor eax, eax
        cmp r14, rcx
        setge al
        jmp ktcc_LBB276_130
ktcc_LBB276_122:
        and ecx, edi
        shr r14, cl
        jmp ktcc_LBB276_117
ktcc_LBB276_123:
        xor eax, eax
        cmp r14, rcx
ktcc_LBB276_124:
        setne al
        jmp ktcc_LBB276_130
ktcc_LBB276_125:
        xor eax, eax
        cmp r14, rcx
        seta al
        jmp ktcc_LBB276_130
ktcc_LBB276_126:
        and ecx, edi
        sar r14, cl
        jmp ktcc_LBB276_117
ktcc_LBB276_127:
        imul rcx, r14
        jmp ktcc_LBB276_131
ktcc_LBB276_128:
        and ecx, edi
        shl r14, cl
ktcc_LBB276_117:
        mov rcx, r14
        jmp ktcc_LBB276_131
ktcc_LBB276_129:
        mov rax, r14
        xor edx, edx
        div rcx
ktcc_LBB276_130:
        mov rcx, rax
ktcc_LBB276_131:
        mov qword[rsi - 48], rcx
        add rsi, -80
        mov qword[vtop], rsi
        jmp ktcc_LBB276_152
ktcc_LBB276_132:
        mov rax, r14
        neg rax
        cmovs rax, r14
        mov rdi, rcx
        neg rdi
        cmovs rdi, rcx
        xor edx, edx
        div rdi
        mov rdx, rax
        neg rdx
        mov rdi, rcx
        xor rdi, r14
        cmovs rdx, rax
        imul rdx, rcx
        add rdx, r14
        jmp ktcc_LBB276_58
ktcc_LBB276_133:
        mov rax, r14
        neg rax
        cmovs rax, r14
        mov rdi, rcx
        neg rdi
        cmovs rdi, rcx
        xor edx, edx
        div rdi
        mov rdx, rax
        neg rdx
        xor rcx, r14
        cmovns rdx, rax
ktcc_LBB276_58:
        mov rcx, rdx
        jmp ktcc_LBB276_131
ktcc_LBB276_134:
        mov r15b, 1
ktcc_LBB276_135:
        push 4
        pop rdi
        push 8
        pop rsi
        call gv2
        mov rax, qword[vtop]
        movzx r12d, word[rax + 16]
        add rax, -80
        mov qword[vtop], rax
        push 2
        pop rdi
        call save_reg
        test r15b, r15b
        mov eax, 153
        mov ecx, 53809
        cmovne ecx, eax
        mov edi, r14d
        xor esi, esi
        xor edx, edx
        call orex
        mov edi, r14d
        mov esi, r12d
        xor edx, edx
        mov ecx, 247
        call orex
        movzx eax, r15b
        and r12d, 7
        lea edi, [r12 + 8*rax]
        add edi, 240
        call o
        cmp ebx, 177
        sete al
        cmp ebx, 37
        sete cl
        or cl, al
        movzx eax, cl
        add eax, eax
        mov rcx, qword[vtop]
        mov word[rcx + 16], ax
        jmp ktcc_LBB276_152
ktcc_LBB276_136:
        push 40
        jmp ktcc_LBB276_155
ktcc_LBB276_137:
        mov rax, qword[vtop]
        movzx edx, word[rax - 64]
        mov esi, edx
        and esi, 831
        cmp esi, 560
        setne sil
        and edx, 319
        cmp edx, 50
        setne dl
        test sil, dl
        jne ktcc_LBB276_71
        mov rdx, rcx
        neg rdx
        cmp ebx, 45
        cmovne rdx, rcx
        lea rcx, [rax - 80]
        mov qword[vtop], rcx
        add qword[rax - 48], rdx
        jmp ktcc_LBB276_152
ktcc_LBB276_139:
        cmp ebx, 178
        push 2
        pop rcx
        mov edx, 201
        cmove edx, ecx
        cmp ebx, 42
        mov rcx, qword[vtop]
        mov qword[rcx + 32], rax
        push 1
        pop rbx
        cmovne ebx, edx
        jmp ktcc_LBB276_71
ktcc_LBB276_140:
        mov r15d, 224
        jmp ktcc_LBB276_147
ktcc_LBB276_141:
        push 16
        jmp ktcc_LBB276_155
ktcc_LBB276_142:
        push 1
        pop rdi
        mov esi, edi
        call gv2
        mov rax, qword[vtop]
        movzx ebx, word[rax - 64]
        movzx r15d, word[rax + 16]
        mov edi, r14d
        mov esi, r15d
        mov edx, ebx
        mov ecx, 44815
        call orex
        and r15d, 7
        and ebx, 31
        lea edi, [r15 + 8*rbx]
        or edi, 192
        jmp ktcc_LBB276_150
ktcc_LBB276_143:
        push 24
        jmp ktcc_LBB276_155
ktcc_LBB276_144:
        mov r15d, 248
        jmp ktcc_LBB276_147
ktcc_LBB276_145:
        push 8
        jmp ktcc_LBB276_155
ktcc_LBB276_146:
        mov r15d, 232
ktcc_LBB276_147:
        cmp ax, 48
        jne ktcc_LBB276_149
        call vswap
        push 1
        pop rdi
        call gv
        mov ebx, eax
        call vswap
        mov edi, r14d
        mov esi, ebx
        xor edx, edx
        mov ecx, 193
        call orex
        and ebx, 7
        or ebx, r15d
        mov edi, ebx
        call o
        mov rax, qword[vtop]
        shl r14d, 5
        or r14d, 31
        and r14d, dword[rax + 32]
        mov edi, r14d
        call g
        jmp ktcc_LBB276_151
ktcc_LBB276_149:
        push 1
        pop rdi
        push 8
        pop rsi
        call gv2
        mov rax, qword[vtop]
        movzx ebx, word[rax - 64]
        mov edi, r14d
        mov esi, ebx
        xor edx, edx
        mov ecx, 211
        call orex
        and ebx, 7
        or ebx, r15d
        mov edi, ebx
ktcc_LBB276_150:
        call o
ktcc_LBB276_151:
        add qword[vtop], -80
ktcc_LBB276_152:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB276_153:
        push 32
        jmp ktcc_LBB276_155
ktcc_LBB276_154:
        push 48
ktcc_LBB276_155:
        pop r15
ktcc_LBB276_156:
        cmp ax, 48
        jne ktcc_LBB276_161
        test r14d, r14d
        je ktcc_LBB276_159
        mov rax, qword[r12 + 32]
        movsxd rcx, eax
        cmp rcx, rax
        jne ktcc_LBB276_161
ktcc_LBB276_159:
        call vswap
        push 1
        pop rdi
        call gv
        mov r13d, eax
        call vswap
        mov rax, qword[vtop]
        mov r12d, dword[rax + 32]
        movsx eax, r12b
        mov ecx, r13d
        and ecx, 7
        add r15d, ecx
        add r15d, 192
        mov edi, r14d
        mov esi, r13d
        xor edx, edx
        cmp eax, r12d
        jne ktcc_LBB276_162
        mov ecx, 131
        call orex
        mov edi, r15d
        call o
        mov edi, r12d
        call g
        jmp ktcc_LBB276_163
ktcc_LBB276_161:
        push 1
        pop rdi
        mov esi, edi
        call gv2
        mov rax, qword[vtop]
        movzx r12d, word[rax - 64]
        movzx r13d, word[rax + 16]
        or r15d, 1
        mov edi, r14d
        mov esi, r12d
        mov edx, r13d
        mov ecx, r15d
        call orex
        and r12d, 7
        and r13d, 31
        lea edi, [r12 + 8*r13]
        or edi, 192
        call o
        jmp ktcc_LBB276_163
ktcc_LBB276_162:
        mov ecx, 129
        call orex
        mov edi, r15d
        mov esi, r12d
        call oad
ktcc_LBB276_163:
        mov rax, qword[vtop]
        lea rcx, [rax - 80]
        mov qword[vtop], rcx
        lea ecx, [rbx - 146]
        cmp ecx, 13
        ja ktcc_LBB276_152
        mov word[rax - 64], 51
        mov ecx, ebx
        mov qword[rax - 48], rcx
        jmp ktcc_LBB276_152
ktcc_LBB276_165:
        push 1
        pop rcx
        jmp ktcc_LBB276_92
ktcc_LBB276_166:
        lea rdi, [ktcc_L_str_285]
        xor eax, eax
        call tcc_error
gv2:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov ebx, edi
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        mov ecx, eax
        and ecx, 63
        cmp cx, 51
        sete cl
        and eax, 62
        cmp ax, 52
        sete al
        or al, cl
        cmp edi, esi
        seta cl
        or cl, al
        je ktcc_LBB277_1
        mov edi, r14d
        call gv
        call vswap
        mov edi, ebx
        call gv
        call vswap
        mov rax, qword[vtop]
        mov eax, dword[rax + 16]
        not eax
        test al, 48
        jne ktcc_LBB277_4
        mov edi, r14d
        pop rbx
        pop r14
        pop rbp
        jmp gv
ktcc_LBB277_1:
        call vswap
        mov edi, ebx
        call gv
        call vswap
        mov edi, r14d
        call gv
        mov rax, qword[vtop]
        mov eax, dword[rax - 64]
        not eax
        test al, 48
        jne ktcc_LBB277_4
        call vswap
        mov edi, ebx
        call gv
        pop rbx
        pop r14
        pop rbp
        jmp vswap
ktcc_LBB277_4:
        pop rbx
        pop r14
        pop rbp
        ret
ieee_finite:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        lea rsi, [rbp - 16]
        movsd qword[rsi], xmm0
        lea rbx, [rbp - 32]
        push 8
        pop rdx
        mov rdi, rbx
        call memcpy
        mov eax, -2146435073
        or eax, dword[rbx + 4]
        inc eax
        shr eax, 31
        add rsp, 24
        pop rbx
        pop rbp
        ret
force_charshort_cast:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, edi
        and eax, 15
        xor ecx, ecx
        cmp eax, 1
        setne cl
        lea ecx, [8*rcx + 8]
        test dil, 16
        jne ktcc_LBB279_2
        push 32
        pop rbx
        sub ebx, ecx
        mov edi, ebx
        call vpushi
        push 1
        pop rdi
        call gen_op
        mov rax, qword[vtop]
        and dword[rax], -17
        push 2
        jmp ktcc_LBB279_3
ktcc_LBB279_2:
        push -1
        pop rbx
        shl ebx, cl
        not ebx
        push 38
ktcc_LBB279_3:
        pop r14
        mov edi, ebx
        call vpushi
        mov edi, r14d
        pop rbx
        pop r14
        pop rbp
        jmp gen_op
gen_cvt_ftof:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, edi
        mov rax, qword[vtop]
        mov eax, dword[rax]
        and eax, 15
        and r14d, 15
        cmp eax, 9
        je ktcc_LBB280_8
        cmp eax, 8
        jne ktcc_LBB280_12
        push 2
        pop rdi
        call gv
        cmp r14d, 10
        je ktcc_LBB280_6
        cmp r14d, 9
        jne ktcc_LBB280_17
        mov edi, 5135
        call o
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        and eax, 7
        lea edi, [rax + 8*rax]
        mov ebx, 192
        or edi, ebx
        call o
        mov edi, 23055
        jmp ktcc_LBB280_5
ktcc_LBB280_8:
        push 2
        pop rdi
        call gv
        cmp r14d, 10
        je ktcc_LBB280_11
        cmp r14d, 8
        jne ktcc_LBB280_17
        mov edi, 1314662
        call o
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        and eax, 7
        lea edi, [rax + 8*rax]
        mov ebx, 192
        or edi, ebx
        call o
        mov edi, 5902182
ktcc_LBB280_5:
        call o
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        and eax, 7
        lea edi, [rax + 8*rax]
        or edi, ebx
        pop rbx
        pop r14
        pop rbp
        jmp o
ktcc_LBB280_12:
        mov edi, 128
        call gv
        push 2
        pop rdi
        call get_reg
        mov ebx, eax
        cmp r14d, 8
        je ktcc_LBB280_15
        cmp r14d, 9
        jne ktcc_LBB280_17
        mov edi, -266052387
        call o
        mov edi, 1052658
        jmp ktcc_LBB280_16
ktcc_LBB280_6:
        mov edi, 128
        call save_reg
        mov edi, 1118195
        call o
        mov rax, qword[vtop]
        mov eax, dword[rax + 16]
        and eax, 7
        lea edi, [8*rax + 68]
        call o
        mov edi, 61476
        call o
        mov edi, -266058535
        jmp ktcc_LBB280_7
ktcc_LBB280_11:
        mov edi, 128
        call save_reg
        mov edi, 1118194
        call o
        mov rax, qword[vtop]
        mov eax, dword[rax + 16]
        and eax, 7
        lea edi, [8*rax + 68]
        call o
        mov edi, 61476
        call o
        mov edi, -266058531
ktcc_LBB280_7:
        call o
        mov rax, qword[vtop]
        mov word[rax + 16], 24
        jmp ktcc_LBB280_17
ktcc_LBB280_15:
        mov edi, -266052391
        call o
        mov edi, 1052659
ktcc_LBB280_16:
        call o
        mov eax, ebx
        and eax, 7
        lea edi, [8*rax + 68]
        call o
        mov edi, 61476
        call o
        mov rax, qword[vtop]
        mov word[rax + 16], bx
ktcc_LBB280_17:
        pop rbx
        pop r14
        pop rbp
        ret
lexpand:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rax, qword[vtop]
        mov ebx, 8208
        and ebx, dword[rax]
        push 1
        pop rdi
        call gv
        call vdup
        mov rax, qword[vtop]
        movzx ecx, word[rax - 62]
        mov word[rax + 16], cx
        mov cx, 48
        mov word[rax + 18], cx
        mov word[rax - 62], cx
        mov dword[rax], ebx
        mov dword[rax - 80], ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
lbuild:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        push 1
        pop rdi
        mov esi, edi
        call gv2
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
        mov word[rax - 62], cx
        mov dword[rax - 80], ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp vpop
parse_print_comment:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, esi
        mov rbx, rdi
        mov rax, qword[kt_file]
        mov ecx, dword[rax + 32]
        sub ecx, dword[rax + 36]
        test ecx, ecx
        jle ktcc_LBB283_2
        push 10
        pop rdi
        call fputc
        mov rsi, qword[kt_file]
        inc dword[rsi + 36]
        mov rdi, qword[tcc_state]
        call pp_line
ktcc_LBB283_2:
        test r14d, r14d
        lea rax, [ktcc_L_str_294]
        lea rdi, [ktcc_L_str_295]
        cmovne rdi, rax
        call fputs
        xor r15d, r15d
ktcc_LBB283_3:
        movzx edi, byte[rbx]
        cmp edi, 92
        jne ktcc_LBB283_5
        mov rax, qword[kt_file]
        mov qword[rax], rbx
        call handle_eob
        mov edi, eax
        mov rax, qword[kt_file]
        mov rbx, qword[rax]
ktcc_LBB283_5:
        cmp edi, 42
        je ktcc_LBB283_9
        cmp edi, -1
        je ktcc_LBB283_7
        test r14d, r14d
        jne ktcc_LBB283_13
        cmp edi, 47
        jne ktcc_LBB283_13
        test r15d, r15d
        jne ktcc_LBB283_17
ktcc_LBB283_13:
        xor r15d, r15d
        cmp edi, 10
        jne ktcc_LBB283_16
        test r14d, r14d
        jne ktcc_LBB283_18
        mov rax, qword[kt_file]
        inc dword[rax + 32]
        jmp ktcc_LBB283_16
ktcc_LBB283_9:
        inc r15d
ktcc_LBB283_16:
        call fputc
        inc rbx
        jmp ktcc_LBB283_3
ktcc_LBB283_7:
        test r14d, r14d
        jne ktcc_LBB283_18
        lea rdi, [ktcc_L_str_296]
        xor eax, eax
        call tcc_error
ktcc_LBB283_17:
        push 47
        pop rdi
        call fputc
        inc rbx
        mov rax, qword[kt_file]
        mov ecx, dword[rax + 32]
        mov dword[rax + 36], ecx
ktcc_LBB283_18:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tcc_split_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14, rcx
        mov qword[rbp - 56], rdx
        mov qword[rbp - 48], rsi
        mov r15, rdi
        lea r12, [rbp - 88]
        push -1
        pop r13
ktcc_LBB284_1:
        mov rdi, r12
        call cstr_new
        mov rbx, r14
ktcc_LBB284_2:
        movzx eax, byte[rbx]
        cmp eax, 123
        je ktcc_LBB284_6
        test eax, eax
        je ktcc_LBB284_11
        cmp eax, 58
        je ktcc_LBB284_11
        jmp ktcc_LBB284_5
ktcc_LBB284_6:
        mov cl, byte[rbx + 1]
        test cl, cl
        je ktcc_LBB284_5
        cmp byte[rbx + 2], 125
        jne ktcc_LBB284_5
        add rbx, 2
        cmp cl, 66
        jne ktcc_LBB284_10
        mov rsi, qword[r15 + 32]
        mov rdi, r12
        mov edx, r13d
        call cstr_cat
        jmp ktcc_LBB284_10
ktcc_LBB284_5:
        movsx esi, al
        mov rdi, r12
        call cstr_ccat
ktcc_LBB284_10:
        inc rbx
        jmp ktcc_LBB284_2
ktcc_LBB284_11:
        mov rdi, r12
        xor esi, esi
        call cstr_ccat
        mov rdi, qword[rbp - 80]
        call tcc_strdup
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 56]
        mov rdx, rax
        call dynarray_add
        mov rdi, r12
        call cstr_free
        lea r14, [rbx + 1]
        cmp byte[rbx], 0
        jne ktcc_LBB284_1
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
new_symtab:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, r8
        mov r12, rcx
        mov r13d, edx
        mov r15, rdi
        push 2
        pop rdx
        mov ecx, r13d
        call new_section
        mov rbx, rax
        mov dword[rax + 48], 24
        push 3
        pop rdx
        mov rdi, r15
        mov rsi, r12
        mov ecx, r13d
        call new_section
        mov r12, rax
        lea rsi, [ktcc_L_str_16]
        mov rdi, rax
        call put_elf_str
        mov qword[rbx + 88], r12
        and qword[rsp], 0
        mov rdi, rbx
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call put_elf_sym
        push 5
        pop rdx
        mov rdi, r15
        mov rsi, r14
        mov ecx, -2147483648
        call new_section
        mov dword[rax + 48], 4
        mov qword[rbx + 104], rax
        mov qword[rax + 88], rbx
        push 16
        pop rsi
        mov rdi, rax
        call section_ptr_add
        mov rcx, 4294967297
        mov qword[rax], rcx
        lea rdi, [rax + 8]
        push 8
        pop rdx
        xor esi, esi
        call memset
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
dynarray_reset:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        mov r15, qword[rdi]
        mov eax, dword[rsi]
ktcc_LBB286_1:
        test eax, eax
        je ktcc_LBB286_5
        mov rdi, qword[r15]
        test rdi, rdi
        je ktcc_LBB286_4
        call free
        mov eax, dword[r14]
ktcc_LBB286_4:
        add r15, 8
        dec eax
        mov dword[r14], eax
        jmp ktcc_LBB286_1
ktcc_LBB286_5:
        mov rdi, qword[rbx]
        call free
        and qword[rbx], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
free_defines:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov r14, qword[define_stack]
ktcc_LBB287_1:
        cmp r14, rbx
        je ktcc_LBB287_8
        mov rdi, qword[r14 + 16]
        mov r15, qword[r14 + 48]
        test rdi, rdi
        je ktcc_LBB287_4
        call tok_str_free
ktcc_LBB287_4:
        movsxd rax, dword[r14]
        cmp rax, 256
        jl ktcc_LBB287_7
        cmp eax, dword[tok_ident]
        jge ktcc_LBB287_7
        mov rcx, qword[table_ident]
        mov rax, qword[rcx + 8*rax - 2048]
        and qword[rax + 8], 0
ktcc_LBB287_7:
        mov rax, qword[sym_free_first]
        mov qword[r14 + 40], rax
        mov qword[sym_free_first], r14
        mov r14, r15
        jmp ktcc_LBB287_1
ktcc_LBB287_8:
        mov qword[define_stack], rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tal_delete:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
ktcc_LBB288_1:
        test rbx, rbx
        je ktcc_LBB288_2
        mov rdi, qword[rbx + 16]
        mov r14, qword[rbx + 40]
        call free
        mov rdi, rbx
        call free
        mov rbx, r14
        jmp ktcc_LBB288_1
ktcc_LBB288_2:
        pop rbx
        pop r14
        pop rbp
        ret
write64le:
        push rbp
        mov rbp, rsp
        mov qword[rdi], rsi
        pop rbp
        ret
build_got:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rsi, [ktcc_L_str_347]
        push 1
        pop rdx
        push 3
        pop rcx
        call new_section
        mov qword[rbx + 3008], rax
        mov dword[rax + 48], 4
        mov rdi, qword[symtab_section]
        mov rax, qword[rbx + 3008]
        mov r9d, dword[rax + 28]
        lea rax, [ktcc_L_str_348]
        mov qword[rsp], rax
        push 4
        pop rdx
        push 17
        pop rcx
        xor esi, esi
        xor r8d, r8d
        call add_elf_sym
        mov rdi, qword[rbx + 3008]
        push 24
        pop rsi
        call section_ptr_add
        xorps xmm0, xmm0
        movups dqword[rax], xmm0
        and qword[rax + 16], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
ktcc_L_str:
        db 116,99,99,58,32,105,110,116,101,114,110,97,108,32,99,111,109,112,105,108,101,114,32,101,114,114,111,114,10,0
ktcc_L_str_1:
        db 40,110,117,108,108,41,0
ktcc_L_str_2:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
ktcc_L_str_3:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
ktcc_L_str_4:
        db 116,99,99,58,32,114,101,97,100,32,102,97,105,108,101,100,10,0
ktcc_L_str_5:
        db 101,109,112,116,121,32,99,104,97,114,97,99,116,101,114,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_6:
        db 109,117,108,116,105,45,99,104,97,114,97,99,116,101,114,32,99,104,97,114,97,99,116,101,114,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_7:
        db 58,112,97,115,116,101,58,0
ktcc_L_str_8:
        db 112,97,115,116,105,110,103,32,60,37,46,42,115,62,32,97,110,100,32,60,37,115,62,32,100,111,101,115,32,110,111,116,32,103,105,118,101,32,97,32,118,97,108,105,100,32,112,114,101,112,114,111,99,101,115,115,105,110,103,32,116,111,107,101,110,0
ktcc_L_str_9:
        db 95,95,83,84,68,67,95,72,79,83,84,69,68,95,95,0
ktcc_L_str_10:
        db 48,0
ktcc_L_str_11:
        db 95,95,117,110,105,120,95,95,0
ktcc_L_str_12:
        db 95,95,117,110,105,120,0
ktcc_L_str_13:
        db 117,110,105,120,0
ktcc_L_str_14:
        db 95,95,75,79,76,73,66,82,73,79,83,54,52,95,95,0
ktcc_L_str_15:
        db 49,0
ktcc_L_str_16:
        db 1 dup 0
ktcc_L_str_17:
        db 116,111,111,32,109,97,110,121,32,115,111,117,114,99,101,32,102,105,108,101,115,0
ktcc_L_str_18:
        db 111,73,68,85,0
ktcc_L_str_19:
        db 109,105,115,115,105,110,103,32,97,114,103,117,109,101,110,116,32,102,111,114,32,39,37,115,39,0
ktcc_L_str_20:
        db 45,118,0
ktcc_L_str_21:
        db 45,87,97,108,108,0
ktcc_L_str_22:
        db 45,87,101,114,114,111,114,0
ktcc_L_str_23:
        db 45,119,0
ktcc_L_str_24:
        db 45,104,0
ktcc_L_str_25:
        db 45,45,104,101,108,112,0
ktcc_L_str_26:
        db 117,110,115,117,112,112,111,114,116,101,100,32,111,112,116,105,111,110,32,39,37,115,39,0
ktcc_L_str_27:
        db 84,105,110,121,67,67,32,48,46,57,46,50,54,32,102,111,114,32,75,111,108,105,98,114,105,79,83,54,52,32,120,56,54,45,54,52,13,10,116,99,99,32,91,45,73,32,100,105,114,93,32,91,45,68,32,110,97,109,101,61,118,97,108,117,101,93,32,91,45,85,32,110,97,109,101,93,32,91,45,111,32,111,117,116,112,117,116,93,32,102,105,108,101,46,99,32,46,46,46,13,10,116,99,99,32,45,111,32,47,104,101,108,108,111,46,98,105,110,32,47,107,111,108,105,98,114,105,111,115,47,100,101,118,101,108,111,112,47,116,99,99,47,104,101,108,108,111,46,99,13,10,0
ktcc_L_str_28:
        db 46,98,105,110,0
ktcc_L_str_29:
        db 47,75,79,76,73,66,82,73,79,83,47,68,69,86,69,76,79,80,47,84,67,67,47,73,78,67,76,85,68,69,0
ktcc_L_str_30:
        db 111,117,116,112,117,116,32,119,111,117,108,100,32,114,101,112,108,97,99,101,32,116,104,101,32,105,110,112,117,116,0
ktcc_L_str_31:
        db 99,97,110,110,111,116,32,111,112,101,110,32,39,37,115,39,0
        align 16
runtime_source:
        db 47,42,32,84,104,105,115,32,115,111,117,114,99,101,32,105,115,32,99,111,109,112,105,108,101,100,32,98,121,32,116,104,101,32,103,117,101,115,116,32,99,111,109,112,105,108,101,114,32,116,111,103,101,116,104,101,114,32,119,105,116,104,32,116,104,101,32,105,110,112,117,116,115,46,32,42,47,10,116,121,112,101,100,101,102,32,117,110,115,105,103,110,101,100,32,108,111,110,103,32,115,105,122,101,95,116,59,10,108,111,110,103,32,107,54,52,95,99,97,108,108,40,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,41,59,10,118,111,105,100,32,101,120,105,116,40,105,110,116,32,115,116,97,116,117,115,41,32,123,32,107,54,52,95,99,97,108,108,40,48,44,115,116,97,116,117,115,44,48,44,48,44,48,41,59,32,102,111,114,32,40,59,59,41,32,123,125,32,125,10,118,111,105,100,32,42,109,97,108,108,111,99,40,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,108,111,110,103,32,112,61,107,54,52,95,99,97,108,108,40,49,48,44,52,56,44,110,44,48,44,48,41,59,10,32,32,32,32,114,101,116,117,114,110,32,112,62,48,63,40,118,111,105,100,32,42,41,112,58,48,59,10,125,10,118,111,105,100,32,102,114,101,101,40,118,111,105,100,32,42,112,41,32,123,32,105,102,32,40,112,41,32,107,54,52,95,99,97,108,108,40,49,48,44,52,57,44,40,108,111,110,103,41,112,44,48,44,48,41,59,32,125,10,118,111,105,100,32,42,114,101,97,108,108,111,99,40,118,111,105,100,32,42,112,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,108,111,110,103,32,118,61,107,54,52,95,99,97,108,108,40,49,48,44,53,48,44,40,108,111,110,103,41,112,44,110,44,48,41,59,10,32,32,32,32,114,101,116,117,114,110,32,118,62,48,63,40,118,111,105,100,32,42,41,118,58,48,59,10,125,10,118,111,105,100,32,42,109,101,109,115,101,116,40,118,111,105,100,32,42,100,115,116,44,105,110,116,32,99,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,99,104,97,114,32,42,100,61,100,115,116,59,10,32,32,32,32,119,104,105,108,101,40,110,45,45,41,32,42,100,43,43,61,99,59,10,32,32,32,32,114,101,116,117,114,110,32,100,115,116,59,10,125,10,118,111,105,100,32,42,109,101,109,99,112,121,40,118,111,105,100,32,42,100,115,116,44,99,111,110,115,116,32,118,111,105,100,32,42,115,114,99,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,99,104,97,114,32,42,100,61,100,115,116,59,10,32,32,32,32,99,111,110,115,116,32,99,104,97,114,32,42,115,61,115,114,99,59,10,32,32,32,32,119,104,105,108,101,40,110,45,45,41,32,42,100,43,43,61,42,115,43,43,59,10,32,32,32,32,114,101,116,117,114,110,32,100,115,116,59,10,125,10,118,111,105,100,32,42,109,101,109,109,111,118,101,40,118,111,105,100,32,42,100,115,116,44,99,111,110,115,116,32,118,111,105,100,32,42,115,114,99,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,99,104,97,114,32,42,100,61,100,115,116,59,10,32,32,32,32,99,111,110,115,116,32,99,104,97,114,32,42,115,61,115,114,99,59,10,32,32,32,32,105,102,32,40,100,60,115,41,32,114,101,116,117,114,110,32,109,101,109,99,112,121,40,100,44,115,44,110,41,59,10,32,32,32,32,119,104,105,108,101,40,110,41,32,123,110,45,45,59,100,91,110,93,61,115,91,110,93,59,125,10,32,32,32,32,114,101,116,117,114,110,32,100,115,116,59,10,125,10,115,105,122,101,95,116,32,115,116,114,108,101,110,40,99,111,110,115,116,32,99,104,97,114,32,42,115,41,32,123,115,105,122,101,95,116,32,110,61,48,59,119,104,105,108,101,40,115,91,110,93,41,32,110,43,43,59,114,101,116,117,114,110,32,110,59,125,10,105,110,116,32,115,116,114,99,109,112,40,99,111,110,115,116,32,99,104,97,114,32,42,97,44,99,111,110,115,116,32,99,104,97,114,32,42,98,41,32,123,10,32,32,32,32,119,104,105,108,101,40,42,97,38,38,42,97,61,61,42,98,41,32,123,97,43,43,59,98,43,43,59,125,10,32,32,32,32,114,101,116,117,114,110,32,40,117,110,115,105,103,110,101,100,32,99,104,97,114,41,42,97,45,40,117,110,115,105,103,110,101,100,32,99,104,97,114,41,42,98,59,10,125,10,99,104,97,114,32,42,115,116,114,99,112,121,40,99,104,97,114,32,42,100,44,99,111,110,115,116,32,99,104,97,114,32,42,115,41,32,123,114,101,116,117,114,110,32,109,101,109,99,112,121,40,100,44,115,44,115,116,114,108,101,110,40,115,41,43,49,41,59,125,10,105,110,116,32,107,54,52,95,119,114,105,116,101,40,99,111,110,115,116,32,99,104,97,114,32,42,112,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,119,104,105,108,101,40,110,41,32,123,10,32,32,32,32,32,32,32,32,108,111,110,103,32,114,61,107,54,52,95,99,97,108,108,40,49,52,44,49,44,40,108,111,110,103,41,112,44,110,62,53,49,50,63,53,49,50,58,110,44,48,41,59,10,32,32,32,32,32,32,32,32,105,102,40,114,60,61,48,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,112,43,61,114,59,110,45,61,114,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,105,110,116,32,112,117,116,99,104,97,114,40,105,110,116,32,99,104,41,32,123,10,32,32,32,32,99,104,97,114,32,99,61,99,104,59,10,32,32,32,32,114,101,116,117,114,110,32,107,54,52,95,119,114,105,116,101,40,38,99,44,49,41,63,45,49,58,99,104,59,10,125,10,105,110,116,32,112,117,116,115,40,99,111,110,115,116,32,99,104,97,114,32,42,115,41,32,123,105,102,40,107,54,52,95,119,114,105,116,101,40,115,44,115,116,114,108,101,110,40,115,41,41,41,32,114,101,116,117,114,110,32,45,49,59,114,101,116,117,114,110,32,107,54,52,95,119,114,105,116,101,40,34,92,114,92,110,34,44,50,41,59,125,10,105,110,116,32,109,97,105,110,40,105,110,116,32,97,114,103,99,44,99,104,97,114,32,42,42,97,114,103,118,41,59,10,105,110,116,32,95,95,107,54,52,95,115,116,97,114,116,40,99,104,97,114,32,42,97,114,103,115,41,32,123,10,32,32,32,32,99,104,97,114,32,42,97,114,103,118,91,49,51,48,93,44,112,97,116,104,91,52,48,57,54,93,59,10,32,32,32,32,105,110,116,32,97,114,103,99,61,49,59,10,32,32,32,32,105,102,32,40,107,54,52,95,99,97,108,108,40,49,48,44,51,49,44,40,108,111,110,103,41,112,97,116,104,44,115,105,122,101,111,102,40,112,97,116,104,41,44,48,41,60,48,41,32,112,97,116,104,91,48,93,61,48,59,10,32,32,32,32,97,114,103,118,91,48,93,61,112,97,116,104,59,10,32,32,32,32,119,104,105,108,101,40,97,114,103,115,38,38,42,97,114,103,115,38,38,97,114,103,99,60,49,50,57,41,32,123,10,32,32,32,32,32,32,32,32,119,104,105,108,101,40,42,97,114,103,115,61,61,39,32,39,124,124,42,97,114,103,115,61,61,39,92,116,39,41,32,97,114,103,115,43,43,59,10,32,32,32,32,32,32,32,32,105,102,40,33,42,97,114,103,115,41,32,98,114,101,97,107,59,10,32,32,32,32,32,32,32,32,105,110,116,32,113,117,111,116,101,100,61,48,59,10,32,32,32,32,32,32,32,32,99,104,97,114,32,42,100,61,97,114,103,115,59,10,32,32,32,32,32,32,32,32,97,114,103,118,91,97,114,103,99,43,43,93,61,100,59,10,32,32,32,32,32,32,32,32,119,104,105,108,101,40,42,97,114,103,115,38,38,40,113,117,111,116,101,100,124,124,40,42,97,114,103,115,33,61,39,32,39,38,38,42,97,114,103,115,33,61,39,92,116,39,41,41,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,42,97,114,103,115,61,61,39,34,39,41,32,113,117,111,116,101,100,61,33,113,117,111,116,101,100,59,10,32,32,32,32,32,32,32,32,32,32,32,32,101,108,115,101,32,42,100,43,43,61,42,97,114,103,115,59,10,32,32,32,32,32,32,32,32,32,32,32,32,97,114,103,115,43,43,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,32,40,42,97,114,103,115,41,32,97,114,103,115,43,43,59,10,32,32,32,32,32,32,32,32,42,100,61,48,59,10,32,32,32,32,125,10,32,32,32,32,97,114,103,118,91,97,114,103,99,93,61,48,59,10,32,32,32,32,114,101,116,117,114,110,32,109,97,105,110,40,97,114,103,99,44,97,114,103,118,41,59,10,125,10,10,118,111,105,100,32,97,98,111,114,116,40,118,111,105,100,41,32,123,32,101,120,105,116,40,49,41,59,32,125,10,116,121,112,101,100,101,102,32,108,111,110,103,32,105,110,116,112,116,114,95,116,59,10,101,110,117,109,32,95,95,118,97,95,97,114,103,95,116,121,112,101,32,123,10,32,32,32,32,95,95,118,97,95,103,101,110,95,114,101,103,44,32,95,95,118,97,95,102,108,111,97,116,95,114,101,103,44,32,95,95,118,97,95,115,116,97,99,107,10,125,59,10,10,47,47,84,104,105,115,32,115,104,111,117,108,100,32,98,101,32,105,110,32,115,121,110,99,32,119,105,116,104,32,116,104,101,32,100,101,99,108,97,114,97,116,105,111,110,32,111,110,32,111,117,114,32,105,110,99,108,117,100,101,47,115,116,100,97,114,103,46,104,10,47,42,32,71,67,67,32,99,111,109,112,97,116,105,98,108,101,32,100,101,102,105,110,105,116,105,111,110,32,111,102,32,118,97,95,108,105,115,116,46,32,42,47,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,123,10,32,32,32,32,117,110,115,105,103,110,101,100,32,105,110,116,32,103,112,95,111,102,102,115,101,116,59,10,32,32,32,32,117,110,115,105,103,110,101,100,32,105,110,116,32,102,112,95,111,102,102,115,101,116,59,10,32,32,32,32,117,110,105,111,110,32,123,10,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,105,110,116,32,111,118,101,114,102,108,111,119,95,111,102,102,115,101,116,59,10,32,32,32,32,32,32,32,32,99,104,97,114,32,42,111,118,101,114,102,108,111,119,95,97,114,103,95,97,114,101,97,59,10,32,32,32,32,125,59,10,32,32,32,32,99,104,97,114,32,42,114,101,103,95,115,97,118,101,95,97,114,101,97,59,10,125,32,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,59,10,10,35,117,110,100,101,102,32,95,95,118,97,95,115,116,97,114,116,10,35,117,110,100,101,102,32,95,95,118,97,95,97,114,103,10,35,117,110,100,101,102,32,95,95,118,97,95,99,111,112,121,10,35,117,110,100,101,102,32,95,95,118,97,95,101,110,100,10,10,118,111,105,100,32,95,95,118,97,95,115,116,97,114,116,40,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,32,42,97,112,44,32,118,111,105,100,32,42,102,112,41,10,123,10,32,32,32,32,109,101,109,115,101,116,40,97,112,44,32,48,44,32,115,105,122,101,111,102,40,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,41,41,59,10,32,32,32,32,42,97,112,32,61,32,42,40,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,32,42,41,40,40,99,104,97,114,32,42,41,102,112,32,45,32,49,54,41,59,10,32,32,32,32,97,112,45,62,111,118,101,114,102,108,111,119,95,97,114,103,95,97,114,101,97,32,61,32,40,99,104,97,114,32,42,41,102,112,32,43,32,97,112,45,62,111,118,101,114,102,108,111,119,95,111,102,102,115,101,116,59,10,32,32,32,32,97,112,45,62,114,101,103,95,115,97,118,101,95,97,114,101,97,32,61,32,40,99,104,97,114,32,42,41,102,112,32,45,32,49,55,54,32,45,32,49,54,59,10,125,10,10,118,111,105,100,32,42,95,95,118,97,95,97,114,103,40,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,32,42,97,112,44,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,101,110,117,109,32,95,95,118,97,95,97,114,103,95,116,121,112,101,32,97,114,103,95,116,121,112,101,44,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,110,116,32,115,105,122,101,44,32,105,110,116,32,97,108,105,103,110,41,10,123,10,32,32,32,32,115,105,122,101,32,61,32,40,115,105,122,101,32,43,32,55,41,32,38,32,126,55,59,10,32,32,32,32,97,108,105,103,110,32,61,32,40,97,108,105,103,110,32,43,32,55,41,32,38,32,126,55,59,10,32,32,32,32,115,119,105,116,99,104,32,40,97,114,103,95,116,121,112,101,41,32,123,10,32,32,32,32,99,97,115,101,32,95,95,118,97,95,103,101,110,95,114,101,103,58,10,32,32,32,32,32,32,32,32,105,102,32,40,97,112,45,62,103,112,95,111,102,102,115,101,116,32,43,32,115,105,122,101,32,60,61,32,52,56,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,97,112,45,62,103,112,95,111,102,102,115,101,116,32,43,61,32,115,105,122,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,97,112,45,62,114,101,103,95,115,97,118,101,95,97,114,101,97,32,43,32,97,112,45,62,103,112,95,111,102,102,115,101,116,32,45,32,115,105,122,101,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,103,111,116,111,32,117,115,101,95,111,118,101,114,102,108,111,119,95,97,114,101,97,59,10,10,32,32,32,32,99,97,115,101,32,95,95,118,97,95,102,108,111,97,116,95,114,101,103,58,10,32,32,32,32,32,32,32,32,105,102,32,40,97,112,45,62,102,112,95,111,102,102,115,101,116,32,60,32,49,50,56,32,43,32,52,56,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,97,112,45,62,102,112,95,111,102,102,115,101,116,32,43,61,32,49,54,59,10,32,32,32,32,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,97,112,45,62,114,101,103,95,115,97,118,101,95,97,114,101,97,32,43,32,97,112,45,62,102,112,95,111,102,102,115,101,116,32,45,32,49,54,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,115,105,122,101,32,61,32,56,59,10,32,32,32,32,32,32,32,32,103,111,116,111,32,117,115,101,95,111,118,101,114,102,108,111,119,95,97,114,101,97,59,10,10,32,32,32,32,99,97,115,101,32,95,95,118,97,95,115,116,97,99,107,58,10,32,32,32,32,117,115,101,95,111,118,101,114,102,108,111,119,95,97,114,101,97,58,10,32,32,32,32,32,32,32,32,97,112,45,62,111,118,101,114,102,108,111,119,95,97,114,103,95,97,114,101,97,32,43,61,32,115,105,122,101,59,10,32,32,32,32,32,32,32,32,97,112,45,62,111,118,101,114,102,108,111,119,95,97,114,103,95,97,114,101,97,32,61,32,40,99,104,97,114,42,41,40,40,105,110,116,112,116,114,95,116,41,40,97,112,45,62,111,118,101,114,102,108,111,119,95,97,114,103,95,97,114,101,97,32,43,32,97,108,105,103,110,32,45,32,49,41,32,38,32,45,40,105,110,116,112,116,114,95,116,41,97,108,105,103,110,41,59,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,97,112,45,62,111,118,101,114,102,108,111,119,95,97,114,103,95,97,114,101,97,32,45,32,115,105,122,101,59,10,10,32,32,32,32,100,101,102,97,117,108,116,58,10,35,105,102,110,100,101,102,32,95,95,84,73,78,89,67,95,95,10,32,32,32,32,32,32,32,32,102,112,114,105,110,116,102,40,115,116,100,101,114,114,44,32,34,117,110,107,110,111,119,110,32,65,66,73,32,116,121,112,101,32,102,111,114,32,95,95,118,97,95,97,114,103,92,110,34,41,59,10,35,101,110,100,105,102,10,32,32,32,32,32,32,32,32,97,98,111,114,116,40,41,59,10,32,32,32,32,125,10,125,10,10,10,10,105,110,116,32,112,114,105,110,116,102,40,99,111,110,115,116,32,99,104,97,114,32,42,102,109,116,44,32,46,46,46,41,32,123,10,32,32,32,32,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,32,97,112,59,10,32,32,32,32,95,95,118,97,95,115,116,97,114,116,40,38,97,112,44,32,95,95,98,117,105,108,116,105,110,95,102,114,97,109,101,95,97,100,100,114,101,115,115,40,48,41,41,59,10,32,32,32,32,105,110,116,32,99,111,117,110,116,61,48,59,10,32,32,32,32,119,104,105,108,101,40,42,102,109,116,41,32,123,10,32,32,32,32,32,32,32,32,99,111,110,115,116,32,99,104,97,114,32,42,115,116,114,61,102,109,116,59,10,32,32,32,32,32,32,32,32,119,104,105,108,101,32,40,42,102,109,116,32,38,38,32,42,102,109,116,33,61,39,37,39,41,32,102,109,116,43,43,59,10,32,32,32,32,32,32,32,32,105,102,32,40,102,109,116,33,61,115,116,114,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,107,54,52,95,119,114,105,116,101,40,115,116,114,44,102,109,116,45,115,116,114,41,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,99,111,117,110,116,43,61,102,109,116,45,115,116,114,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,32,40,33,42,102,109,116,41,32,98,114,101,97,107,59,10,32,32,32,32,32,32,32,32,102,109,116,43,43,59,10,32,32,32,32,32,32,32,32,99,104,97,114,32,112,97,100,61,42,102,109,116,61,61,39,48,39,63,39,48,39,58,39,32,39,59,10,32,32,32,32,32,32,32,32,105,110,116,32,119,105,100,116,104,61,48,44,119,105,100,101,61,48,59,10,32,32,32,32,32,32,32,32,119,104,105,108,101,40,42,102,109,116,62,61,39,48,39,38,38,42,102,109,116,60,61,39,57,39,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,119,105,100,116,104,61,119,105,100,116,104,42,49,48,43,42,102,109,116,43,43,45,39,48,39,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,119,105,100,116,104,62,52,48,57,54,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,119,104,105,108,101,40,42,102,109,116,61,61,39,108,39,124,124,42,102,109,116,61,61,39,122,39,41,32,123,119,105,100,101,61,49,59,102,109,116,43,43,59,125,10,32,32,32,32,32,32,32,32,105,102,40,33,42,102,109,116,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,99,104,97,114,32,99,61,42,102,109,116,43,43,44,98,117,102,91,51,50,93,44,42,101,110,100,61,98,117,102,43,115,105,122,101,111,102,40,98,117,102,41,59,10,32,32,32,32,32,32,32,32,105,110,116,32,110,59,10,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,108,111,110,103,32,118,61,48,59,10,32,32,32,32,32,32,32,32,105,102,40,99,33,61,39,37,39,41,32,118,61,42,40,117,110,115,105,103,110,101,100,32,108,111,110,103,42,41,95,95,118,97,95,97,114,103,40,38,97,112,44,95,95,118,97,95,103,101,110,95,114,101,103,44,56,44,56,41,59,10,32,32,32,32,32,32,32,32,105,102,40,99,61,61,39,115,39,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,115,116,114,61,118,63,40,99,104,97,114,42,41,118,58,34,40,110,117,108,108,41,34,59,10,32,32,32,32,32,32,32,32,32,32,32,32,110,61,115,116,114,108,101,110,40,115,116,114,41,59,10,32,32,32,32,32,32,32,32,125,32,101,108,115,101,32,105,102,40,99,61,61,39,37,39,124,124,99,61,61,39,99,39,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,42,45,45,101,110,100,61,99,61,61,39,37,39,63,39,37,39,58,118,59,10,32,32,32,32,32,32,32,32,32,32,32,32,115,116,114,61,101,110,100,59,110,61,49,59,10,32,32,32,32,32,32,32,32,125,32,101,108,115,101,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,110,116,32,110,101,103,61,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,98,97,115,101,61,49,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,61,61,39,100,39,124,124,99,61,61,39,105,39,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,108,111,110,103,32,115,105,103,110,101,100,95,118,97,108,117,101,61,119,105,100,101,63,40,108,111,110,103,41,118,58,40,105,110,116,41,118,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,110,101,103,61,115,105,103,110,101,100,95,118,97,108,117,101,60,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,118,61,110,101,103,63,48,85,76,45,40,117,110,115,105,103,110,101,100,32,108,111,110,103,41,115,105,103,110,101,100,95,118,97,108,117,101,58,40,117,110,115,105,103,110,101,100,32,108,111,110,103,41,115,105,103,110,101,100,95,118,97,108,117,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,32,101,108,115,101,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,61,61,39,112,39,41,32,119,105,100,101,61,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,33,119,105,100,101,41,32,118,61,40,117,110,115,105,103,110,101,100,41,118,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,61,61,39,120,39,124,124,99,61,61,39,88,39,124,124,99,61,61,39,112,39,41,32,98,97,115,101,61,49,54,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,101,108,115,101,32,105,102,32,40,99,61,61,39,111,39,41,32,98,97,115,101,61,56,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,101,108,115,101,32,105,102,32,40,99,33,61,39,117,39,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,100,111,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,42,45,45,101,110,100,61,40,99,61,61,39,88,39,63,34,48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,34,58,34,48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,34,41,91,118,37,98,97,115,101,93,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,118,47,61,98,97,115,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,32,119,104,105,108,101,40,118,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,110,101,103,41,32,42,45,45,101,110,100,61,39,45,39,59,10,32,32,32,32,32,32,32,32,32,32,32,32,115,116,114,61,101,110,100,59,110,61,98,117,102,43,115,105,122,101,111,102,40,98,117,102,41,45,101,110,100,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,119,104,105,108,101,40,119,105,100,116,104,45,45,62,110,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,112,117,116,99,104,97,114,40,112,97,100,41,60,48,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,99,111,117,110,116,43,43,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,40,107,54,52,95,119,114,105,116,101,40,115,116,114,44,110,41,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,99,111,117,110,116,43,61,110,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,99,111,117,110,116,59,10,125,10,0
ktcc_L_str_32:
        db 117,110,107,110,111,119,110,32,101,115,99,97,112,101,32,115,101,113,117,101,110,99,101,58,32,39,92,37,99,39,0
ktcc_L_str_33:
        db 117,110,107,110,111,119,110,32,101,115,99,97,112,101,32,115,101,113,117,101,110,99,101,58,32,39,92,120,37,120,39,0
ktcc_L_str_34:
        db 109,101,109,111,114,121,32,102,117,108,108,32,40,114,101,97,108,108,111,99,41,0
ktcc_L_str_35:
        db 37,108,108,117,0
ktcc_L_str_36:
        db 60,102,108,111,97,116,62,0
ktcc_L_str_37:
        db 60,100,111,117,98,108,101,62,0
ktcc_L_str_38:
        db 60,108,111,110,103,32,100,111,117,98,108,101,62,0
ktcc_L_str_39:
        db 60,108,105,110,101,110,117,109,98,101,114,62,0
ktcc_L_str_40:
        db 46,46,46,0
ktcc_L_str_41:
        db 60,60,61,0
ktcc_L_str_42:
        db 62,62,61,0
        align 16
tok_two_chars:
        db 60,61,158,62,61,157,33,61,149,38,38,160,124,124,161,43,43,164,45,45,162,61,61,148,60,60,1,62,62,2,43,61,171,45,61,173,42,61,170,47,61,175,37,61,165,38,61,166,94,61,222,124,61,252,45,62,199,46,46,168,35,35,202,0
ktcc_L_str_43:
        db 60,37,48,50,120,62,0
ktcc_L_str_44:
        db 76,46,37,117,0
ktcc_L_str_45:
        db 109,105,115,115,105,110,103,32,35,101,110,100,105,102,0
ktcc_L_str_46:
        db 117,110,114,101,99,111,103,110,105,122,101,100,32,99,104,97,114,97,99,116,101,114,32,92,120,37,48,50,120,0
ktcc_L_str_47:
        db 115,116,114,97,121,32,39,92,39,32,105,110,32,112,114,111,103,114,97,109,0
ktcc_L_str_48:
        db 39,35,105,110,99,108,117,100,101,39,32,101,120,112,101,99,116,115,32,34,70,73,76,69,78,65,77,69,34,32,111,114,32,60,70,73,76,69,78,65,77,69,62,0
ktcc_L_str_49:
        db 35,105,110,99,108,117,100,101,32,114,101,99,117,114,115,105,111,110,32,116,111,111,32,100,101,101,112,0
ktcc_L_str_50:
        db 47,0
ktcc_L_str_51:
        db 105,110,99,108,117,100,101,32,102,105,108,101,32,39,37,115,39,32,110,111,116,32,102,111,117,110,100,0
ktcc_L_str_52:
        db 105,110,118,97,108,105,100,32,97,114,103,117,109,101,110,116,32,102,111,114,32,39,35,105,102,37,115,100,101,102,39,0
ktcc_L_str_53:
        db 110,0
ktcc_L_str_54:
        db 109,101,109,111,114,121,32,102,117,108,108,32,40,105,102,100,101,102,41,0
ktcc_L_str_55:
        db 35,101,108,115,101,32,119,105,116,104,111,117,116,32,109,97,116,99,104,105,110,103,32,35,105,102,0
ktcc_L_str_56:
        db 35,101,108,115,101,32,97,102,116,101,114,32,35,101,108,115,101,0
ktcc_L_str_57:
        db 35,101,108,105,102,32,119,105,116,104,111,117,116,32,109,97,116,99,104,105,110,103,32,35,105,102,0
ktcc_L_str_58:
        db 35,101,108,105,102,32,97,102,116,101,114,32,35,101,108,115,101,0
ktcc_L_str_59:
        db 35,101,110,100,105,102,32,119,105,116,104,111,117,116,32,109,97,116,99,104,105,110,103,32,35,105,102,0
ktcc_L_str_60:
        db 119,114,111,110,103,32,35,108,105,110,101,32,102,111,114,109,97,116,0
ktcc_L_str_61:
        db 35,101,114,114,111,114,32,37,115,0
ktcc_L_str_62:
        db 35,119,97,114,110,105,110,103,32,37,115,0
ktcc_L_str_63:
        db 73,103,110,111,114,105,110,103,32,117,110,107,110,111,119,110,32,112,114,101,112,114,111,99,101,115,115,105,110,103,32,100,105,114,101,99,116,105,118,101,32,35,37,115,0
ktcc_L_str_64:
        db 105,110,118,97,108,105,100,32,109,97,99,114,111,32,110,97,109,101,32,39,37,115,39,0
ktcc_L_str_65:
        db 98,97,100,32,109,97,99,114,111,32,112,97,114,97,109,101,116,101,114,32,108,105,115,116,0
ktcc_L_str_66:
        db 39,35,35,39,32,99,97,110,110,111,116,32,97,112,112,101,97,114,32,97,116,32,101,105,116,104,101,114,32,101,110,100,32,111,102,32,109,97,99,114,111,0
ktcc_L_str_67:
        db 105,110,99,111,109,112,97,116,105,98,108,101,32,116,121,112,101,115,32,102,111,114,32,114,101,100,101,102,105,110,105,116,105,111,110,32,111,102,32,39,37,115,39,0
ktcc_L_str_68:
        db 37,115,32,114,101,100,101,102,105,110,101,100,0
ktcc_L_str_69:
        db 47,47,32,35,100,101,102,105,110,101,32,37,115,0
ktcc_L_str_70:
        db 40,0
ktcc_L_str_71:
        db 37,115,0
ktcc_L_str_72:
        db 44,0
ktcc_L_str_73:
        db 41,0
ktcc_L_str_74:
        db 10,0
ktcc_L_str_75:
        db 35,108,105,110,101,32,37,100,32,34,37,115,34,10,0
ktcc_L_str_76:
        db 35,32,37,100,32,34,37,115,34,37,115,10,0
ktcc_L_str_79:
        db 37,115,32,0
ktcc_L_str_80:
        db 47,47,32,35,117,110,100,101,102,32,37,115,10,0
ktcc_L_str_81:
        db 37,100,0
ktcc_L_str_82:
        db 37,115,32,37,50,100,32,37,100,0
        align 16
ab_month_name:
        db 74,97,110,0
        db 70,101,98,0
        db 77,97,114,0
        db 65,112,114,0
        db 77,97,121,0
        db 74,117,110,0
        db 74,117,108,0
        db 65,117,103,0
        db 83,101,112,0
        db 79,99,116,0
        db 78,111,118,0
        db 68,101,99,0
ktcc_L_str_83:
        db 37,48,50,100,58,37,48,50,100,58,37,48,50,100,0
ktcc_L_str_84:
        db 109,97,99,114,111,32,39,37,115,39,32,117,115,101,100,32,119,105,116,104,32,116,111,111,32,109,97,110,121,32,97,114,103,115,0
ktcc_L_str_85:
        db 109,97,99,114,111,32,39,37,115,39,32,117,115,101,100,32,119,105,116,104,32,116,111,111,32,102,101,119,32,97,114,103,115,0
ktcc_L_str_86:
        db 37,115,32,101,120,112,101,99,116,101,100,0
ktcc_L_str_87:
        db 109,97,99,114,111,32,112,97,114,97,109,101,116,101,114,32,97,102,116,101,114,32,39,35,39,0
ktcc_L_str_88:
        db 110,117,109,98,101,114,32,116,111,111,32,108,111,110,103,0
ktcc_L_str_89:
        db 105,110,118,97,108,105,100,32,100,105,103,105,116,0
ktcc_L_str_90:
        db 101,120,112,111,110,101,110,116,0
ktcc_L_str_91:
        db 101,120,112,111,110,101,110,116,32,100,105,103,105,116,115,0
ktcc_L_str_92:
        db 105,110,116,101,103,101,114,32,99,111,110,115,116,97,110,116,32,111,118,101,114,102,108,111,119,0
ktcc_L_str_93:
        db 116,104,114,101,101,32,39,108,39,115,32,105,110,32,105,110,116,101,103,101,114,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_94:
        db 105,110,99,111,114,114,101,99,116,32,105,110,116,101,103,101,114,32,115,117,102,102,105,120,58,32,37,115,0
ktcc_L_str_95:
        db 116,119,111,32,39,117,39,115,32,105,110,32,105,110,116,101,103,101,114,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_96:
        db 105,110,118,97,108,105,100,32,110,117,109,98,101,114,10,0
ktcc_L_str_97:
        db 99,111,110,115,116,97,110,116,32,101,120,112,114,101,115,115,105,111,110,0
ktcc_L_str_98:
        db 101,120,112,101,99,116,101,100,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_99:
        db 112,111,105,110,116,101,114,32,110,111,116,32,97,99,99,101,112,116,101,100,32,102,111,114,32,117,110,97,114,121,32,112,108,117,115,0
ktcc_L_str_100:
        db 115,105,122,101,111,102,32,97,112,112,108,105,101,100,32,116,111,32,97,110,32,105,110,99,111,109,112,108,101,116,101,32,116,121,112,101,0
ktcc_L_str_101:
        db 37,115,32,111,110,108,121,32,116,97,107,101,115,32,112,111,115,105,116,105,118,101,32,105,110,116,101,103,101,114,115,0
ktcc_L_str_102:
        db 95,95,98,117,105,108,116,105,110,95,114,101,116,117,114,110,95,97,100,100,114,101,115,115,0
ktcc_L_str_103:
        db 95,95,98,117,105,108,116,105,110,95,102,114,97,109,101,95,97,100,100,114,101,115,115,0
ktcc_L_str_104:
        db 108,97,98,101,108,32,105,100,101,110,116,105,102,105,101,114,0
ktcc_L_str_105:
        db 105,100,101,110,116,105,102,105,101,114,0
ktcc_L_str_106:
        db 39,37,115,39,32,117,110,100,101,99,108,97,114,101,100,0
ktcc_L_str_107:
        db 105,109,112,108,105,99,105,116,32,100,101,99,108,97,114,97,116,105,111,110,32,111,102,32,102,117,110,99,116,105,111,110,32,39,37,115,39,0
ktcc_L_str_108:
        db 115,116,114,117,99,116,32,111,114,32,117,110,105,111,110,0
ktcc_L_str_109:
        db 102,105,101,108,100,32,110,97,109,101,0
ktcc_L_str_110:
        db 102,105,101,108,100,32,110,111,116,32,102,111,117,110,100,58,32,37,115,0
ktcc_L_str_111:
        db 102,117,110,99,116,105,111,110,32,112,111,105,110,116,101,114,0
ktcc_L_str_112:
        db 116,111,111,32,102,101,119,32,97,114,103,117,109,101,110,116,115,32,116,111,32,102,117,110,99,116,105,111,110,0
ktcc_L_str_113:
        db 117,110,107,110,111,119,110,32,116,121,112,101,32,115,105,122,101,0
ktcc_L_str_114:
        db 117,110,101,120,112,101,99,116,101,100,32,101,110,100,32,111,102,32,102,105,108,101,32,105,110,32,105,110,105,116,105,97,108,105,122,101,114,0
ktcc_L_str_115:
        db 99,104,97,114,97,99,116,101,114,32,97,114,114,97,121,32,105,110,105,116,105,97,108,105,122,101,114,32,109,117,115,116,32,98,101,32,97,32,108,105,116,101,114,97,108,44,32,111,112,116,105,111,110,97,108,108,121,32,101,110,99,108,111,115,101,100,32,105,110,32,98,114,97,99,101,115,0
ktcc_L_str_116:
        db 105,110,105,116,105,97,108,105,122,101,114,45,115,116,114,105,110,103,32,102,111,114,32,97,114,114,97,121,32,105,115,32,116,111,111,32,108,111,110,103,0
ktcc_L_str_117:
        db 105,110,100,101,120,32,116,111,111,32,108,97,114,103,101,0
ktcc_L_str_118:
        db 99,97,115,116,0
ktcc_L_str_119:
        db 46,114,101,108,97,37,115,0
ktcc_L_str_120:
        db 105,110,105,116,105,97,108,105,122,101,114,32,101,108,101,109,101,110,116,32,105,115,32,110,111,116,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_121:
        db 105,110,105,116,105,97,108,105,122,101,114,32,101,108,101,109,101,110,116,32,105,115,32,110,111,116,32,99,111,109,112,117,116,97,98,108,101,32,97,116,32,108,111,97,100,32,116,105,109,101,0
ktcc_L_str_122:
        db 99,97,110,110,111,116,32,99,97,115,116,32,102,114,111,109,47,116,111,32,118,111,105,100,0
ktcc_L_str_123:
        db 97,115,115,105,103,110,109,101,110,116,32,111,102,32,114,101,97,100,45,111,110,108,121,32,108,111,99,97,116,105,111,110,0
ktcc_L_str_124:
        db 97,115,115,105,103,110,109,101,110,116,32,109,97,107,101,115,32,112,111,105,110,116,101,114,32,102,114,111,109,32,105,110,116,101,103,101,114,32,119,105,116,104,111,117,116,32,97,32,99,97,115,116,0
ktcc_L_str_125:
        db 97,115,115,105,103,110,109,101,110,116,32,102,114,111,109,32,105,110,99,111,109,112,97,116,105,98,108,101,32,112,111,105,110,116,101,114,32,116,121,112,101,0
ktcc_L_str_126:
        db 97,115,115,105,103,110,109,101,110,116,32,100,105,115,99,97,114,100,115,32,113,117,97,108,105,102,105,101,114,115,32,102,114,111,109,32,112,111,105,110,116,101,114,32,116,97,114,103,101,116,32,116,121,112,101,0
ktcc_L_str_127:
        db 97,115,115,105,103,110,109,101,110,116,32,109,97,107,101,115,32,105,110,116,101,103,101,114,32,102,114,111,109,32,112,111,105,110,116,101,114,32,119,105,116,104,111,117,116,32,97,32,99,97,115,116,0
ktcc_L_str_128:
        db 99,97,110,110,111,116,32,99,97,115,116,32,39,37,115,39,32,116,111,32,39,37,115,39,0
ktcc_L_str_129:
        db 99,111,110,115,116,32,0
ktcc_L_str_130:
        db 118,111,108,97,116,105,108,101,32,0
ktcc_L_str_131:
        db 117,110,115,105,103,110,101,100,32,0
ktcc_L_str_132:
        db 115,105,103,110,101,100,32,0
ktcc_L_str_133:
        db 118,111,105,100,0
ktcc_L_str_134:
        db 95,66,111,111,108,0
ktcc_L_str_135:
        db 99,104,97,114,0
ktcc_L_str_136:
        db 115,104,111,114,116,0
ktcc_L_str_137:
        db 105,110,116,0
ktcc_L_str_138:
        db 108,111,110,103,0
ktcc_L_str_139:
        db 108,111,110,103,32,108,111,110,103,0
ktcc_L_str_140:
        db 102,108,111,97,116,0
ktcc_L_str_141:
        db 100,111,117,98,108,101,0
ktcc_L_str_142:
        db 108,111,110,103,32,100,111,117,98,108,101,0
ktcc_L_str_143:
        db 115,116,114,117,99,116,32,0
ktcc_L_str_144:
        db 101,110,117,109,32,0
ktcc_L_str_145:
        db 60,97,110,111,110,121,109,111,117,115,62,0
ktcc_L_str_146:
        db 44,32,0
ktcc_L_str_147:
        db 37,115,91,37,108,100,93,0
ktcc_L_str_148:
        db 42,0
ktcc_L_str_149:
        db 32,0
ktcc_L_str_150:
        db 97,114,114,97,121,32,116,121,112,101,0
ktcc_L_str_151:
        db 105,110,118,97,108,105,100,32,105,110,100,101,120,0
ktcc_L_str_152:
        db 115,116,114,117,99,116,47,117,110,105,111,110,32,116,121,112,101,0
ktcc_L_str_153:
        db 102,105,101,108,100,0
ktcc_L_str_155:
        db 116,111,111,32,109,97,110,121,32,102,105,101,108,100,32,105,110,105,116,0
ktcc_L_str_156:
        db 114,97,110,103,101,32,105,110,105,116,32,110,111,116,32,115,117,112,112,111,114,116,101,100,32,121,101,116,32,102,111,114,32,100,121,110,97,109,105,99,32,115,116,111,114,97,103,101,0
ktcc_L_str_157:
        db 116,111,111,32,109,97,110,121,32,98,97,115,105,99,32,116,121,112,101,115,0
ktcc_L_str_158:
        db 115,105,103,110,101,100,32,97,110,100,32,117,110,115,105,103,110,101,100,32,109,111,100,105,102,105,101,114,0
ktcc_L_str_159:
        db 115,116,114,117,99,116,47,117,110,105,111,110,47,101,110,117,109,32,110,97,109,101,0
ktcc_L_str_160:
        db 105,110,118,97,108,105,100,32,116,121,112,101,0
ktcc_L_str_161:
        db 115,116,114,117,99,116,47,117,110,105,111,110,47,101,110,117,109,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
ktcc_L_str_162:
        db 114,101,100,101,102,105,110,105,116,105,111,110,32,111,102,32,101,110,117,109,101,114,97,116,111,114,32,39,37,115,39,0
ktcc_L_str_163:
        db 102,108,101,120,105,98,108,101,32,97,114,114,97,121,32,109,101,109,98,101,114,32,39,37,115,39,32,110,111,116,32,97,116,32,116,104,101,32,101,110,100,32,111,102,32,115,116,114,117,99,116,0
ktcc_L_str_164:
        db 102,105,101,108,100,32,39,37,115,39,32,104,97,115,32,105,110,99,111,109,112,108,101,116,101,32,116,121,112,101,0
ktcc_L_str_165:
        db 105,110,118,97,108,105,100,32,116,121,112,101,32,102,111,114,32,39,37,115,39,0
ktcc_L_str_166:
        db 110,101,103,97,116,105,118,101,32,119,105,100,116,104,32,105,110,32,98,105,116,45,102,105,101,108,100,32,39,37,115,39,0
ktcc_L_str_167:
        db 122,101,114,111,32,119,105,100,116,104,32,102,111,114,32,98,105,116,45,102,105,101,108,100,32,39,37,115,39,0
ktcc_L_str_168:
        db 98,105,116,102,105,101,108,100,115,32,109,117,115,116,32,104,97,118,101,32,115,99,97,108,97,114,32,116,121,112,101,0
ktcc_L_str_169:
        db 119,105,100,116,104,32,111,102,32,39,37,115,39,32,101,120,99,101,101,100,115,32,105,116,115,32,116,121,112,101,0
ktcc_L_str_170:
        db 97,116,116,114,105,98,117,116,101,32,110,97,109,101,0
ktcc_L_str_171:
        db 115,101,99,116,105,111,110,32,110,97,109,101,0
ktcc_L_str_172:
        db 97,108,105,97,115,40,34,116,97,114,103,101,116,34,41,0
ktcc_L_str_173:
        db 118,105,115,105,98,105,108,105,116,121,40,34,100,101,102,97,117,108,116,124,104,105,100,100,101,110,124,105,110,116,101,114,110,97,108,124,112,114,111,116,101,99,116,101,100,34,41,0
ktcc_L_str_174:
        db 100,101,102,97,117,108,116,0
ktcc_L_str_175:
        db 104,105,100,100,101,110,0
ktcc_L_str_176:
        db 105,110,116,101,114,110,97,108,0
ktcc_L_str_177:
        db 112,114,111,116,101,99,116,101,100,0
ktcc_L_str_178:
        db 97,108,105,103,110,109,101,110,116,32,109,117,115,116,32,98,101,32,97,32,112,111,115,105,116,105,118,101,32,112,111,119,101,114,32,111,102,32,116,119,111,0
ktcc_L_str_179:
        db 95,95,109,111,100,101,95,95,40,37,115,41,32,110,111,116,32,115,117,112,112,111,114,116,101,100,10,0
ktcc_L_str_180:
        db 39,37,115,39,32,97,116,116,114,105,98,117,116,101,32,105,103,110,111,114,101,100,0
ktcc_L_str_181:
        db 112,97,114,97,109,101,116,101,114,32,100,101,99,108,97,114,101,100,32,97,115,32,118,111,105,100,0
ktcc_L_str_182:
        db 105,110,118,97,108,105,100,32,97,114,114,97,121,32,115,105,122,101,0
ktcc_L_str_183:
        db 115,105,122,101,32,111,102,32,118,97,114,105,97,98,108,101,32,108,101,110,103,116,104,32,97,114,114,97,121,32,115,104,111,117,108,100,32,98,101,32,97,110,32,105,110,116,101,103,101,114,0
ktcc_L_str_184:
        db 100,101,99,108,97,114,97,116,105,111,110,32,111,102,32,97,110,32,97,114,114,97,121,32,111,102,32,102,117,110,99,116,105,111,110,115,0
ktcc_L_str_185:
        db 117,110,115,117,112,112,111,114,116,101,100,32,101,120,112,114,101,115,115,105,111,110,32,116,121,112,101,0
ktcc_L_str_186:
        db 99,97,110,110,111,116,32,98,114,101,97,107,0
ktcc_L_str_187:
        db 99,97,110,110,111,116,32,99,111,110,116,105,110,117,101,0
ktcc_L_str_188:
        db 115,119,105,116,99,104,0
ktcc_L_str_189:
        db 101,109,112,116,121,32,99,97,115,101,32,114,97,110,103,101,0
ktcc_L_str_190:
        db 116,111,111,32,109,97,110,121,32,39,100,101,102,97,117,108,116,39,0
ktcc_L_str_191:
        db 112,111,105,110,116,101,114,0
ktcc_L_str_192:
        db 100,117,112,108,105,99,97,116,101,32,108,97,98,101,108,32,39,37,115,39,0
ktcc_L_str_193:
        db 100,101,112,114,101,99,97,116,101,100,32,117,115,101,32,111,102,32,108,97,98,101,108,32,97,116,32,101,110,100,32,111,102,32,99,111,109,112,111,117,110,100,32,115,116,97,116,101,109,101,110,116,0
ktcc_L_str_194:
        db 108,97,98,101,108,32,39,37,115,39,32,100,101,99,108,97,114,101,100,32,98,117,116,32,110,111,116,32,117,115,101,100,0
ktcc_L_str_195:
        db 108,97,98,101,108,32,39,37,115,39,32,117,115,101,100,32,98,117,116,32,110,111,116,32,100,101,102,105,110,101,100,0
ktcc_L_str_196:
        db 117,110,110,97,109,101,100,32,115,116,114,117,99,116,47,117,110,105,111,110,32,116,104,97,116,32,100,101,102,105,110,101,115,32,110,111,32,105,110,115,116,97,110,99,101,115,0
ktcc_L_str_197:
        db 102,117,110,99,116,105,111,110,32,119,105,116,104,111,117,116,32,102,105,108,101,32,115,99,111,112,101,32,99,97,110,110,111,116,32,98,101,32,115,116,97,116,105,99,0
ktcc_L_str_198:
        db 59,0
ktcc_L_str_199:
        db 99,97,110,110,111,116,32,117,115,101,32,108,111,99,97,108,32,102,117,110,99,116,105,111,110,115,0
ktcc_L_str_200:
        db 102,117,110,99,116,105,111,110,32,100,101,102,105,110,105,116,105,111,110,0
ktcc_L_str_201:
        db 114,101,100,101,102,105,110,105,116,105,111,110,32,111,102,32,39,37,115,39,0
ktcc_L_str_202:
        db 117,110,101,120,112,101,99,116,101,100,32,101,110,100,32,111,102,32,102,105,108,101,0
ktcc_L_str_203:
        db 86,97,114,105,97,98,108,101,32,108,101,110,103,116,104,32,97,114,114,97,121,32,99,97,110,110,111,116,32,98,101,32,105,110,105,116,105,97,108,105,122,101,100,0
ktcc_L_str_204:
        db 117,110,115,117,112,112,111,114,116,101,100,32,102,111,114,119,97,114,100,32,95,95,97,108,105,97,115,95,95,32,97,116,116,114,105,98,117,116,101,0
ktcc_L_str_205:
        db 39,59,39,0
ktcc_L_str_206:
        db 115,116,114,105,110,103,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_207:
        db 58,97,115,109,58,0
ktcc_L_str_208:
        db 39,58,39,0
ktcc_L_str_209:
        db 101,110,100,32,111,102,32,108,105,110,101,0
ktcc_L_str_210:
        db 105,110,118,97,108,105,100,32,112,50,97,108,105,103,110,44,32,109,117,115,116,32,98,101,32,98,101,116,119,101,101,110,32,48,32,97,110,100,32,51,48,0
ktcc_L_str_211:
        db 54,52,32,98,105,116,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_212:
        db 99,111,110,115,116,97,110,116,0
ktcc_L_str_213:
        db 114,101,112,101,97,116,32,60,32,48,59,32,46,102,105,108,108,32,105,103,110,111,114,101,100,0
ktcc_L_str_214:
        db 115,105,122,101,32,60,32,48,59,32,46,102,105,108,108,32,105,103,110,111,114,101,100,0
ktcc_L_str_215:
        db 119,101,32,97,116,32,101,110,100,32,111,102,32,102,105,108,101,44,32,46,101,110,100,114,32,110,111,116,32,102,111,117,110,100,0
ktcc_L_str_216:
        db 97,116,116,101,109,112,116,32,116,111,32,46,111,114,103,32,98,97,99,107,119,97,114,100,115,0
ktcc_L_str_217:
        db 37,115,37,100,0
ktcc_L_str_218:
        db 105,103,110,111,114,105,110,103,32,46,102,105,108,101,32,37,115,0
ktcc_L_str_219:
        db 105,103,110,111,114,105,110,103,32,46,105,100,101,110,116,32,37,115,0
ktcc_L_str_220:
        db 108,97,98,101,108,32,110,111,116,32,102,111,117,110,100,58,32,37,115,0
ktcc_L_str_221:
        db 105,103,110,111,114,105,110,103,32,46,115,105,122,101,32,37,115,44,42,0
ktcc_L_str_222:
        db 102,117,110,99,116,105,111,110,0
ktcc_L_str_223:
        db 83,84,84,95,70,85,78,67,0
ktcc_L_str_224:
        db 99,104,97,110,103,101,32,116,121,112,101,32,111,102,32,39,37,115,39,32,102,114,111,109,32,48,120,37,120,32,116,111,32,39,37,115,39,32,105,103,110,111,114,101,100,0
ktcc_L_str_225:
        db 110,111,32,112,114,101,118,105,111,117,115,32,115,101,99,116,105,111,110,32,114,101,102,101,114,101,110,99,101,100,0
ktcc_L_str_226:
        db 117,110,107,110,111,119,110,32,97,115,115,101,109,98,108,101,114,32,100,105,114,101,99,116,105,118,101,32,39,46,37,115,39,0
ktcc_L_str_227:
        db 105,110,118,97,108,105,100,32,111,112,101,114,97,116,105,111,110,32,119,105,116,104,32,108,97,98,101,108,0
ktcc_L_str_228:
        db 100,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,0
ktcc_L_str_229:
        db 108,111,99,97,108,32,108,97,98,101,108,32,39,37,100,39,32,110,111,116,32,102,111,117,110,100,32,98,97,99,107,119,97,114,100,0
ktcc_L_str_230:
        db 105,110,118,97,108,105,100,32,110,117,109,98,101,114,32,115,121,110,116,97,120,0
ktcc_L_str_231:
        db 98,97,100,32,101,120,112,114,101,115,115,105,111,110,32,115,121,110,116,97,120,32,91,37,115,93,0
ktcc_L_str_232:
        db 76,46,46,37,117,0
ktcc_L_str_233:
        db 97,115,115,101,109,98,108,101,114,32,108,97,98,101,108,32,39,37,115,39,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
ktcc_L_str_234:
        db 105,110,99,111,114,114,101,99,116,32,110,117,109,98,101,114,32,111,102,32,111,112,101,114,97,110,100,115,0
ktcc_L_str_235:
        db 105,110,99,111,114,114,101,99,116,32,112,114,101,102,105,120,0
segment_prefixes:
        db 38,46,54,62,100,101
ktcc_L_str_236:
        db 115,101,103,109,101,110,116,32,112,114,101,102,105,120,32,109,117,115,116,32,98,101,32,102,111,108,108,111,119,101,100,32,98,121,32,109,101,109,111,114,121,32,114,101,102,101,114,101,110,99,101,0
        align 16
asm_instrs:
        dw 895
        dw 166
        dw 4098
        db 0
        db 3 dup 0
        dw 900
        dw 166
        dw 4098
        db 0
        db 3 dup 0
        dw 905
        dw 108
        dw 4098
        db 0
        db 3 dup 0
        dw 909
        dw 110
        dw 4098
        db 0
        db 3 dup 0
        dw 913
        dw 172
        dw 4098
        db 0
        db 3 dup 0
        dw 918
        dw 172
        dw 4098
        db 0
        db 3 dup 0
        dw 923
        dw 164
        dw 4098
        db 0
        db 3 dup 0
        dw 928
        dw 164
        dw 4098
        db 0
        db 3 dup 0
        dw 933
        dw 174
        dw 4098
        db 0
        db 3 dup 0
        dw 938
        dw 174
        dw 4098
        db 0
        db 3 dup 0
        dw 943
        dw 170
        dw 4098
        db 0
        db 3 dup 0
        dw 948
        dw 170
        dw 4098
        db 0
        db 3 dup 0
        dw 809
        dw 4028
        dw 4112
        db 2
        db 153,25,0
        dw 813
        dw 4029
        dw 4112
        db 2
        db 153,25,0
        dw 817
        dw 4003
        dw 4112
        db 2
        db 25,153,0
        dw 817
        dw 4026
        dw 36880
        db 2
        db 11,153,0
        dw 821
        dw 4011
        dw 4112
        db 2
        db 25,153,0
        dw 821
        dw 4026
        dw 45072
        db 2
        db 11,153,0
        dw 825
        dw 4019
        dw 4112
        db 2
        db 25,153,0
        dw 825
        dw 4026
        dw 53264
        db 2
        db 11,153,0
        dw 829
        dw 4027
        dw 4112
        db 2
        db 25,153,0
        dw 829
        dw 4026
        dw 61456
        db 2
        db 11,153,0
        dw 516
        dw 160
        dw 4098
        db 2
        db 20,16,0
        dw 516
        dw 162
        dw 4098
        db 2
        db 16,20,0
        dw 516
        dw 136
        dw 4114
        db 2
        db 24,152,0
        dw 516
        dw 138
        dw 4114
        db 2
        db 152,24,0
        dw 516
        dw 176
        dw 4106
        db 2
        db 23,24,0
        dw 516
        dw 198
        dw 4114
        db 2
        db 23,152,0
        dw 517
        dw 140
        dw 4112
        db 2
        db 9,152,0
        dw 517
        dw 142
        dw 4112
        db 2
        db 152,9,0
        dw 517
        dw 3872
        dw 4112
        db 2
        db 6,3,0
        dw 517
        dw 3873
        dw 4112
        db 2
        db 8,3,0
        dw 517
        dw 3876
        dw 4112
        db 2
        db 7,3,0
        dw 517
        dw 3874
        dw 4112
        db 2
        db 3,6,0
        dw 517
        dw 3875
        dw 4112
        db 2
        db 3,8,0
        dw 517
        dw 3878
        dw 4112
        db 2
        db 3,7,0
        dw 673
        dw 4030
        dw 16
        db 2
        db 128,2,0
        dw 672
        dw 4030
        dw 272
        db 2
        db 128,1,0
        dw 674
        dw 4031
        dw 16
        db 2
        db 129,2,0
        dw 675
        dw 18531
        dw 16
        db 2
        db 130,24,0
        dw 668
        dw 4022
        dw 20
        db 2
        db 128,25,0
        dw 671
        dw 4023
        dw 16
        db 2
        db 129,2,0
        dw 652
        dw 80
        dw 4104
        db 1
        db 3,0,0
        dw 652
        dw 255
        dw 53264
        db 1
        db 131,0,0
        dw 652
        dw 104
        dw 4096
        db 1
        db 14,0,0
        dw 652
        dw 6
        dw 4096
        db 1
        db 9,0,0
        dw 1042
        dw 106
        dw 2
        db 1
        db 12,0,0
        dw 656
        dw 88
        dw 4104
        db 1
        db 25,0,0
        dw 656
        dw 143
        dw 4112
        db 1
        db 153,0,0
        dw 656
        dw 7
        dw 4096
        db 1
        db 9,0,0
        dw 602
        dw 144
        dw 4104
        db 2
        db 24,16,0
        dw 602
        dw 144
        dw 4104
        db 2
        db 16,24,0
        dw 601
        dw 134
        dw 4114
        db 2
        db 24,152,0
        dw 601
        dw 134
        dw 4114
        db 2
        db 152,24,0
        dw 660
        dw 228
        dw 6
        db 2
        db 11,16,0
        dw 660
        dw 228
        dw 6
        db 1
        db 11,0,0
        dw 660
        dw 236
        dw 6
        db 2
        db 19,16,0
        dw 660
        dw 236
        dw 6
        db 1
        db 19,0,0
        dw 664
        dw 230
        dw 6
        db 2
        db 16,11,0
        dw 664
        dw 230
        dw 6
        db 1
        db 11,0,0
        dw 664
        dw 238
        dw 6
        db 2
        db 16,19,0
        dw 664
        dw 238
        dw 6
        db 1
        db 19,0,0
        dw 676
        dw 141
        dw 4112
        db 2
        db 128,24,0
        dw 680
        dw 196
        dw 16
        db 2
        db 128,2,0
        dw 681
        dw 197
        dw 16
        db 2
        db 128,2,0
        dw 682
        dw 4018
        dw 16
        db 2
        db 128,2,0
        dw 683
        dw 4020
        dw 16
        db 2
        db 128,2,0
        dw 684
        dw 4021
        dw 16
        db 2
        db 128,2,0
        dw 521
        dw 0
        dw 4626
        db 2
        db 24,152,0
        dw 521
        dw 2
        dw 4626
        db 2
        db 152,24,0
        dw 521
        dw 4
        dw 4610
        db 2
        db 27,16,0
        dw 521
        dw 128
        dw 4626
        db 2
        db 27,152,0
        dw 522
        dw 131
        dw 4624
        db 2
        db 12,152,0
        dw 606
        dw 132
        dw 4114
        db 2
        db 152,24,0
        dw 606
        dw 132
        dw 4114
        db 2
        db 24,152,0
        dw 606
        dw 168
        dw 4098
        db 2
        db 27,16,0
        dw 606
        dw 246
        dw 4114
        db 2
        db 27,152,0
        dw 562
        dw 64
        dw 4104
        db 1
        db 25,0,0
        dw 561
        dw 254
        dw 4114
        db 1
        db 152,0,0
        dw 567
        dw 72
        dw 4104
        db 1
        db 25,0,0
        dw 566
        dw 254
        dw 12306
        db 1
        db 152,0,0
        dw 571
        dw 246
        dw 20498
        db 1
        db 152,0,0
        dw 576
        dw 246
        dw 28690
        db 1
        db 152,0,0
        dw 581
        dw 246
        dw 36882
        db 1
        db 152,0,0
        dw 586
        dw 246
        dw 45074
        db 1
        db 152,0,0
        dw 587
        dw 4015
        dw 4112
        db 2
        db 152,24,0
        dw 587
        dw 107
        dw 4112
        db 3
        db 12,153,25
        dw 587
        dw 107
        dw 4112
        db 2
        db 12,25,0
        dw 587
        dw 105
        dw 4112
        db 3
        db 26,153,25
        dw 587
        dw 105
        dw 4112
        db 2
        db 26,25,0
        dw 591
        dw 246
        dw 53266
        db 1
        db 152,0,0
        dw 591
        dw 246
        dw 53266
        db 2
        db 152,16,0
        dw 596
        dw 246
        dw 61458
        db 1
        db 152,0,0
        dw 596
        dw 246
        dw 61458
        db 2
        db 152,16,0
        dw 611
        dw 192
        dw 4242
        db 2
        db 11,152,0
        dw 611
        dw 210
        dw 4242
        db 2
        db 18,152,0
        dw 611
        dw 208
        dw 4242
        db 1
        db 152,0,0
        dw 646
        dw 4004
        dw 4112
        db 3
        db 11,25,153
        dw 646
        dw 4005
        dw 4112
        db 3
        db 18,25,153
        dw 646
        dw 4005
        dw 4112
        db 2
        db 25,153,0
        dw 649
        dw 4012
        dw 4112
        db 3
        db 11,25,153
        dw 649
        dw 4013
        dw 4112
        db 3
        db 18,25,153
        dw 649
        dw 4013
        dw 4112
        db 2
        db 25,153,0
        dw 685
        dw 255
        dw 16400
        db 1
        db 21,0,0
        dw 685
        dw 232
        dw 1
        db 1
        db 20,0,0
        dw 686
        dw 255
        dw 32784
        db 1
        db 21,0,0
        dw 686
        dw 255
        dw 5
        db 1
        db 25,0,0
        dw 686
        dw 235
        dw 1025
        db 1
        db 20,0,0
        dw 687
        dw 255
        dw 24576
        db 1
        db 128,0,0
        dw 688
        dw 255
        dw 40960
        db 1
        db 128,0,0
        dw 256
        dw 205
        dw 0
        db 1
        db 11,0,0
        dw 719
        dw 3984
        dw 80
        db 1
        db 128,0,0
        dw 749
        dw 3984
        dw 80
        db 1
        db 128,0,0
        dw 1043
        dw 200
        dw 0
        db 2
        db 13,11,0
        dw 1005
        dw 194
        dw 0
        db 1
        db 13,0,0
        dw 1006
        dw 202
        dw 0
        db 1
        db 13,0,0
        dw 689
        dw 112
        dw 1089
        db 1
        db 20,0,0
        dw 1044
        dw 224
        dw 1024
        db 1
        db 20,0,0
        dw 1045
        dw 224
        dw 1024
        db 1
        db 20,0,0
        dw 1046
        dw 225
        dw 1024
        db 1
        db 20,0,0
        dw 1047
        dw 225
        dw 1024
        db 1
        db 20,0,0
        dw 1048
        dw 226
        dw 1024
        db 1
        db 20,0,0
        dw 1049
        dw 227
        dw 1024
        db 1
        db 20,0,0
        dw 855
        dw 55513
        dw 0
        db 0
        db 3 dup 0
        dw 837
        dw 55488
        dw 2056
        db 1
        db 10,0,0
        dw 837
        dw 55488
        dw 2056
        db 2
        db 10,17,0
        dw 837
        dw 57025
        dw 2048
        db 0
        db 3 dup 0
        dw 838
        dw 57024
        dw 2056
        db 1
        db 10,0,0
        dw 838
        dw 57024
        dw 2056
        db 2
        db 10,17,0
        dw 838
        dw 57024
        dw 2056
        db 2
        db 17,10,0
        dw 838
        dw 57025
        dw 2048
        db 0
        db 3 dup 0
        dw 839
        dw 216
        dw 2064
        db 1
        db 128,0,0
        dw 840
        dw 218
        dw 2064
        db 1
        db 128,0,0
        dw 841
        dw 220
        dw 2064
        db 1
        db 128,0,0
        dw 842
        dw 222
        dw 2064
        db 1
        db 128,0,0
        dw 1050
        dw 55744
        dw 8
        db 1
        db 10,0,0
        dw 1051
        dw 55744
        dw 8
        db 1
        db 10,0,0
        dw 1052
        dw 217
        dw 16
        db 1
        db 128,0,0
        dw 1051
        dw 221
        dw 16
        db 1
        db 128,0,0
        dw 1053
        dw 219
        dw 16
        db 1
        db 128,0,0
        dw 1054
        dw 223
        dw 40976
        db 1
        db 128,0,0
        dw 1055
        dw 223
        dw 40976
        db 1
        db 128,0,0
        dw 1056
        dw 219
        dw 40976
        db 1
        db 128,0,0
        dw 1057
        dw 223
        dw 32784
        db 1
        db 128,0,0
        dw 1058
        dw 56784
        dw 8
        db 1
        db 10,0,0
        dw 1059
        dw 56784
        dw 8
        db 1
        db 10,0,0
        dw 1060
        dw 217
        dw 16400
        db 1
        db 128,0,0
        dw 1061
        dw 217
        dw 24592
        db 1
        db 128,0,0
        dw 1059
        dw 221
        dw 16400
        db 1
        db 128,0,0
        dw 1062
        dw 221
        dw 24592
        db 1
        db 128,0,0
        dw 1063
        dw 223
        dw 16400
        db 1
        db 128,0,0
        dw 1064
        dw 223
        dw 24592
        db 1
        db 128,0,0
        dw 1065
        dw 219
        dw 16400
        db 1
        db 128,0,0
        dw 1066
        dw 219
        dw 24592
        db 1
        db 128,0,0
        dw 1067
        dw 56792
        dw 8
        db 1
        db 10,0,0
        dw 1068
        dw 223
        dw 57360
        db 1
        db 128,0,0
        dw 1069
        dw 223
        dw 57360
        db 1
        db 128,0,0
        dw 1070
        dw 219
        dw 57360
        db 1
        db 128,0,0
        dw 1071
        dw 223
        dw 49168
        db 1
        db 128,0,0
        dw 1039
        dw 55752
        dw 8
        db 1
        db 10,0,0
        dw 1072
        dw 56800
        dw 8
        db 1
        db 10,0,0
        dw 1073
        dw 56808
        dw 8
        db 1
        db 10,0,0
        dw 1074
        dw 56291
        dw 32
        db 0
        db 3 dup 0
        dw 1075
        dw 217
        dw 40976
        db 1
        db 128,0,0
        dw 1076
        dw 217
        dw 57360
        db 1
        db 128,0,0
        dw 1077
        dw 217
        dw 57392
        db 1
        db 128,0,0
        dw 1040
        dw 57312
        dw 0
        db 1
        db 16,0,0
        dw 1040
        dw 221
        dw 57360
        db 1
        db 128,0,0
        dw 1078
        dw 57312
        dw 32
        db 1
        db 16,0,0
        dw 1078
        dw 57312
        dw 32
        db 0
        db 3 dup 0
        dw 1078
        dw 221
        dw 57392
        db 1
        db 128,0,0
        dw 1079
        dw 56290
        dw 32
        db 0
        db 3 dup 0
        dw 1080
        dw 217
        dw 49168
        db 1
        db 128,0,0
        dw 1081
        dw 217
        dw 49200
        db 1
        db 128,0,0
        dw 1082
        dw 217
        dw 32784
        db 1
        db 128,0,0
        dw 1083
        dw 221
        dw 49168
        db 1
        db 128,0,0
        dw 1084
        dw 221
        dw 49200
        db 1
        db 128,0,0
        dw 1085
        dw 221
        dw 32784
        db 1
        db 128,0,0
        dw 1086
        dw 56768
        dw 32776
        db 1
        db 10,0,0
        dw 1087
        dw 57280
        dw 32776
        db 1
        db 10,0,0
        dw 1088
        dw 4014
        dw 16
        db 1
        db 128,0,0
        dw 1089
        dw 4014
        dw 8208
        db 1
        db 128,0,0
        dw 1090
        dw 99
        dw 16
        db 2
        db 1,129,0
        dw 1091
        dw 3842
        dw 16
        db 2
        db 130,2,0
        dw 1092
        dw 3841
        dw 16400
        db 1
        db 128,0,0
        dw 1093
        dw 3841
        dw 24592
        db 1
        db 128,0,0
        dw 1094
        dw 3840
        dw 16400
        db 1
        db 152,0,0
        dw 1095
        dw 3841
        dw 49168
        db 1
        db 152,0,0
        dw 833
        dw 3843
        dw 20
        db 2
        db 152,24,0
        dw 1096
        dw 3840
        dw 24592
        db 1
        db 152,0,0
        dw 1097
        dw 3841
        dw 16
        db 1
        db 128,0,0
        dw 1098
        dw 3841
        dw 8208
        db 1
        db 128,0,0
        dw 1099
        dw 3840
        dw 16
        db 1
        db 152,0,0
        dw 1100
        dw 3841
        dw 32784
        db 1
        db 152,0,0
        dw 1101
        dw 3840
        dw 8208
        db 1
        db 129,0,0
        dw 1102
        dw 3840
        dw 32784
        db 1
        db 152,0,0
        dw 1103
        dw 3840
        dw 40976
        db 1
        db 152,0,0
        dw 1104
        dw 4040
        dw 8
        db 1
        db 2,0,0
        dw 885
        dw 4032
        dw 22
        db 2
        db 24,152,0
        dw 890
        dw 4016
        dw 22
        db 2
        db 24,152,0
        dw 1105
        dw 3841
        dw 57360
        db 1
        db 128,0,0
        dw 1106
        dw 98
        dw 16
        db 2
        db 2,128,0
        dw 1107
        dw 98
        dw 272
        db 2
        db 1,128,0
        dw 1108
        dw 4039
        dw 8208
        db 1
        db 128,0,0
        dw 779
        dw 3904
        dw 80
        db 2
        db 130,2,0
        dw 780
        dw 3905
        dw 80
        db 2
        db 130,2,0
        dw 782
        dw 3906
        dw 80
        db 2
        db 130,2,0
        dw 785
        dw 3907
        dw 80
        db 2
        db 130,2,0
        dw 788
        dw 3908
        dw 80
        db 2
        db 130,2,0
        dw 790
        dw 3909
        dw 80
        db 2
        db 130,2,0
        dw 792
        dw 3910
        dw 80
        db 2
        db 130,2,0
        dw 794
        dw 3911
        dw 80
        db 2
        db 130,2,0
        dw 1109
        dw 56000
        dw 8
        db 2
        db 10,17,0
        dw 1110
        dw 56008
        dw 8
        db 2
        db 10,17,0
        dw 1111
        dw 56016
        dw 8
        db 2
        db 10,17,0
        dw 1112
        dw 56024
        dw 8
        db 2
        db 10,17,0
        dw 1113
        dw 56256
        dw 8
        db 2
        db 10,17,0
        dw 1114
        dw 56264
        dw 8
        db 2
        db 10,17,0
        dw 1115
        dw 56272
        dw 8
        db 2
        db 10,17,0
        dw 1116
        dw 56280
        dw 8
        db 2
        db 10,17,0
        dw 1117
        dw 56296
        dw 8
        db 2
        db 10,17,0
        dw 1118
        dw 56304
        dw 8
        db 2
        db 10,17,0
        dw 1119
        dw 57320
        dw 8
        db 2
        db 10,17,0
        dw 1120
        dw 57328
        dw 8
        db 2
        db 10,17,0
        dw 1121
        dw 3950
        dw 16
        db 2
        db 130,4,0
        dw 1121
        dw 3966
        dw 16
        db 2
        db 4,130,0
        dw 519
        dw 3951
        dw 16
        db 2
        db 132,4,0
        dw 519
        dw 3967
        dw 16
        db 2
        db 4,132,0
        dw 1122
        dw 3947
        dw 16
        db 2
        db 132,4,0
        dw 1123
        dw 3939
        dw 16
        db 2
        db 132,4,0
        dw 1124
        dw 3943
        dw 16
        db 2
        db 132,4,0
        dw 1125
        dw 4092
        dw 16
        db 2
        db 132,4,0
        dw 1126
        dw 4093
        dw 16
        db 2
        db 132,4,0
        dw 1127
        dw 4094
        dw 16
        db 2
        db 132,4,0
        dw 1128
        dw 4076
        dw 16
        db 2
        db 132,4,0
        dw 1129
        dw 4077
        dw 16
        db 2
        db 132,4,0
        dw 1130
        dw 4060
        dw 16
        db 2
        db 132,4,0
        dw 1131
        dw 4061
        dw 16
        db 2
        db 132,4,0
        dw 1132
        dw 4059
        dw 16
        db 2
        db 132,4,0
        dw 1133
        dw 4063
        dw 16
        db 2
        db 132,4,0
        dw 1134
        dw 3956
        dw 16
        db 2
        db 132,4,0
        dw 1135
        dw 3957
        dw 16
        db 2
        db 132,4,0
        dw 1136
        dw 3958
        dw 16
        db 2
        db 132,4,0
        dw 1137
        dw 3940
        dw 16
        db 2
        db 132,4,0
        dw 1138
        dw 3941
        dw 16
        db 2
        db 132,4,0
        dw 1139
        dw 3942
        dw 16
        db 2
        db 132,4,0
        dw 1140
        dw 4085
        dw 16
        db 2
        db 132,4,0
        dw 1141
        dw 4069
        dw 16
        db 2
        db 132,4,0
        dw 1142
        dw 4053
        dw 16
        db 2
        db 132,4,0
        dw 1143
        dw 4075
        dw 16
        db 2
        db 132,4,0
        dw 1144
        dw 4081
        dw 16
        db 2
        db 132,4,0
        dw 1144
        dw 3953
        dw 49168
        db 2
        db 11,4,0
        dw 1145
        dw 4082
        dw 16
        db 2
        db 132,4,0
        dw 1145
        dw 3954
        dw 49168
        db 2
        db 11,4,0
        dw 1146
        dw 4083
        dw 16
        db 2
        db 132,4,0
        dw 1146
        dw 3955
        dw 49168
        db 2
        db 11,4,0
        dw 1147
        dw 4065
        dw 16
        db 2
        db 132,4,0
        dw 1147
        dw 3953
        dw 32784
        db 2
        db 11,4,0
        dw 1148
        dw 4066
        dw 16
        db 2
        db 132,4,0
        dw 1148
        dw 3954
        dw 32784
        db 2
        db 11,4,0
        dw 1149
        dw 4049
        dw 16
        db 2
        db 132,4,0
        dw 1149
        dw 3953
        dw 16400
        db 2
        db 11,4,0
        dw 1150
        dw 4050
        dw 16
        db 2
        db 132,4,0
        dw 1150
        dw 3954
        dw 16400
        db 2
        db 11,4,0
        dw 1151
        dw 4051
        dw 16
        db 2
        db 132,4,0
        dw 1151
        dw 3955
        dw 16400
        db 2
        db 11,4,0
        dw 1152
        dw 4088
        dw 16
        db 2
        db 132,4,0
        dw 1153
        dw 4089
        dw 16
        db 2
        db 132,4,0
        dw 1154
        dw 4090
        dw 16
        db 2
        db 132,4,0
        dw 1155
        dw 4072
        dw 16
        db 2
        db 132,4,0
        dw 1156
        dw 4073
        dw 16
        db 2
        db 132,4,0
        dw 1157
        dw 4056
        dw 16
        db 2
        db 132,4,0
        dw 1158
        dw 4057
        dw 16
        db 2
        db 132,4,0
        dw 1159
        dw 3944
        dw 16
        db 2
        db 132,4,0
        dw 1160
        dw 3945
        dw 16
        db 2
        db 132,4,0
        dw 1161
        dw 3946
        dw 16
        db 2
        db 132,4,0
        dw 1162
        dw 3936
        dw 16
        db 2
        db 132,4,0
        dw 1163
        dw 3937
        dw 16
        db 2
        db 132,4,0
        dw 1164
        dw 3938
        dw 16
        db 2
        db 132,4,0
        dw 1165
        dw 4079
        dw 16
        db 2
        db 132,4,0
        dw 1166
        dw 3856
        dw 16
        db 2
        db 130,5,0
        dw 1166
        dw 3857
        dw 16
        db 2
        db 5,130,0
        dw 1167
        dw 3880
        dw 16
        db 2
        db 130,5,0
        dw 1167
        dw 3881
        dw 16
        db 2
        db 5,130,0
        dw 1168
        dw 3862
        dw 16
        db 2
        db 130,5,0
        dw 1168
        dw 3863
        dw 16
        db 2
        db 5,130,0
        dw 1169
        dw 3928
        dw 16
        db 2
        db 133,5,0
        dw 1170
        dw 3882
        dw 16
        db 2
        db 132,5,0
        dw 1171
        dw 3885
        dw 16
        db 2
        db 133,4,0
        dw 1172
        dw 3884
        dw 16
        db 2
        db 133,4,0
        dw 1173
        dw 3934
        dw 16
        db 2
        db 133,5,0
        dw 1174
        dw 3935
        dw 16
        db 2
        db 133,5,0
        dw 1175
        dw 3933
        dw 16
        db 2
        db 133,5,0
        dw 1176
        dw 3929
        dw 16
        db 2
        db 133,5,0
        dw 1177
        dw 4064
        dw 16
        db 2
        db 133,5,0
        dw 1178
        dw 4067
        dw 16
        db 2
        db 133,5,0
        dw 1179
        dw 4078
        dw 16
        db 2
        db 132,4,0
        dw 1180
        dw 4062
        dw 16
        db 2
        db 132,4,0
        dw 1181
        dw 4074
        dw 16
        db 2
        db 132,4,0
        dw 1182
        dw 4058
        dw 16
        db 2
        db 132,4,0
        dw 1183
        dw 3923
        dw 16
        db 2
        db 133,5,0
        dw 1184
        dw 3922
        dw 16
        db 2
        db 133,5,0
        dw 1185
        dw 3921
        dw 16
        db 2
        db 133,5,0
        dw 1186
        dw 3932
        dw 16
        db 2
        db 133,5,0
        db 10 dup 0
        align 16
op0_codes:
        dw 248
        dw 252
        dw 250
        dw 3846
        dw 245
        dw 159
        dw 158
        dw 156
        dw 157
        dw 156
        dw 157
        dw 249
        dw 253
        dw 251
        dw 55
        dw 63
        dw 39
        dw 47
        dw 54538
        dw 54282
        dw 26264
        dw 26265
        dw 152
        dw 153
        dw 26264
        dw 152
        dw 26265
        dw 153
        dw 18585
        dw 204
        dw 206
        dw 207
        dw 4010
        dw 244
        dw 155
        dw 144
        dw 215
        dw 240
        dw 243
        dw 243
        dw 243
        dw 242
        dw 242
        dw 3848
        dw 3849
        dw 4002
        dw 3888
        dw 3889
        dw 3890
        dw 3891
        dw 3851
        dw 201
        dw 195
        dw 203
        dw 56041
        dw 55780
        dw 55781
        dw 55784
        dw 55785
        dw 55786
        dw 55787
        dw 55788
        dw 55789
        dw 55790
        dw 55792
        dw 55793
        dw 55794
        dw 55795
        dw 55796
        dw 55797
        dw 55798
        dw 55799
        dw 55800
        dw 55801
        dw 55802
        dw 55803
        dw 55804
        dw 55805
        dw 55806
        dw 55807
        dw 55776
        dw 55777
        dw 56291
        dw 56290
        dw 55760
        dw 155
        dw 55753
        dw 57312
        dw 3959
ktcc_L_str_237:
        db 98,97,100,32,111,112,101,114,97,110,100,32,119,105,116,104,32,111,112,99,111,100,101,32,39,37,115,39,0
ktcc_L_str_238:
        db 117,110,107,110,111,119,110,32,111,112,99,111,100,101,32,39,37,115,39,0
reg_to_size:
        db 0,0,1,0,2,0,0,0,3
ktcc_L_str_239:
        db 99,97,110,110,111,116,32,105,110,102,101,114,32,111,112,99,111,100,101,32,115,117,102,102,105,120,0
        align 16
test_bits:
        db 0,1,2,2,2,3,3,3,4,4,5,5,6,6,7,7,8,9,10,10,11,11,12,12,13,13,14,14,15,15
ktcc_L_str_240:
        db 105,110,118,97,108,105,100,32,100,105,115,112,108,97,99,101,109,101,110,116,0
ktcc_L_str_241:
        db 99,97,110,110,111,116,32,114,101,108,111,99,97,116,101,0
ktcc_L_str_242:
        db 117,110,107,110,111,119,110,32,114,101,103,105,115,116,101,114,0
ktcc_L_str_243:
        db 114,101,103,105,115,116,101,114,0
ktcc_L_str_244:
        db 49,44,32,50,44,32,52,32,111,114,32,56,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_245:
        db 100,101,99,108,97,114,97,116,105,111,110,32,108,105,115,116,0
ktcc_L_str_246:
        db 100,101,99,108,97,114,97,116,105,111,110,32,102,111,114,32,112,97,114,97,109,101,116,101,114,32,39,37,115,39,32,98,117,116,32,110,111,32,115,117,99,104,32,112,97,114,97,109,101,116,101,114,0
ktcc_L_str_247:
        db 115,116,111,114,97,103,101,32,99,108,97,115,115,32,115,112,101,99,105,102,105,101,100,32,102,111,114,32,39,37,115,39,0
ktcc_L_str_248:
        db 37,115,58,37,99,49,0
arg_regs:
        db 7,6,2,1,8,9
ktcc_L_str_249:
        db 105,110,116,101,114,110,97,108,32,99,111,109,112,105,108,101,114,32,101,114,114,111,114,58,32,118,115,116,97,99,107,32,108,101,97,107,32,40,37,100,41,0
ktcc_L_str_250:
        db 39,37,115,39,32,100,101,102,105,110,101,100,32,116,119,105,99,101,46,46,46,32,109,97,121,32,98,101,32,45,102,99,111,109,109,111,110,32,105,115,32,110,101,101,100,101,100,63,0
ktcc_L_str_251:
        db 73,110,32,102,105,108,101,32,105,110,99,108,117,100,101,100,32,102,114,111,109,32,37,115,58,37,100,58,10,0
ktcc_L_str_252:
        db 37,115,58,37,100,58,32,0
ktcc_L_str_253:
        db 37,115,58,32,0
ktcc_L_str_254:
        db 116,99,99,58,32,0
ktcc_L_str_255:
        db 119,97,114,110,105,110,103,58,32,0
ktcc_L_str_256:
        db 101,114,114,111,114,58,32,0
ktcc_L_str_257:
        db 37,115,10,0
        align 16
reg_classes:
        dd 5
        dd 9
        dd 17
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 256
        dd 512
        dd 1024
        dd 2048
        dd 0
        dd 0
        dd 0
        dd 0
        dd 4098
        dd 8194
        dd 16386
        dd 32770
        dd 65538
        dd 131074
        dd 262144
        dd 524288
        dd 128
ktcc_L_str_258:
        db 116,111,111,32,109,97,110,121,32,97,115,109,32,111,112,101,114,97,110,100,115,0
ktcc_L_str_259:
        db 109,101,109,111,114,121,0
ktcc_L_str_260:
        db 99,99,0
ktcc_L_str_261:
        db 105,110,118,97,108,105,100,32,99,108,111,98,98,101,114,32,114,101,103,105,115,116,101,114,32,39,37,115,39,0
ktcc_L_str_262:
        db 105,110,118,97,108,105,100,32,114,101,102,101,114,101,110,99,101,32,105,110,32,99,111,110,115,116,114,97,105,110,116,32,37,100,32,40,39,37,115,39,41,0
ktcc_L_str_263:
        db 99,97,110,110,111,116,32,114,101,102,101,114,101,110,99,101,32,116,119,105,99,101,32,116,104,101,32,115,97,109,101,32,111,112,101,114,97,110,100,0
ktcc_L_str_264:
        db 39,37,99,39,32,109,111,100,105,102,105,101,114,32,99,97,110,32,111,110,108,121,32,98,101,32,97,112,112,108,105,101,100,32,116,111,32,111,117,116,112,117,116,115,0
ktcc_L_str_265:
        db 97,115,109,32,99,111,110,115,116,114,97,105,110,116,32,37,100,32,40,39,37,115,39,41,32,99,111,117,108,100,32,110,111,116,32,98,101,32,115,97,116,105,115,102,105,101,100,0
ktcc_L_str_266:
        db 99,111,117,108,100,32,110,111,116,32,102,105,110,100,32,102,114,101,101,32,111,117,116,112,117,116,32,114,101,103,105,115,116,101,114,32,102,111,114,32,114,101,108,111,97,100,105,110,103,0
ktcc_L_str_267:
        db 117,110,107,110,111,119,110,32,99,111,110,115,116,114,97,105,110,116,32,39,37,99,39,0
ktcc_L_str_268:
        db 105,110,118,97,108,105,100,32,111,112,101,114,97,110,100,32,114,101,102,101,114,101,110,99,101,32,97,102,116,101,114,32,37,37,0
ktcc_L_str_269:
        db 37,100,40,37,37,101,98,112,41,0
ktcc_L_str_270:
        db 105,110,116,101,114,110,97,108,32,99,111,109,112,105,108,101,114,32,101,114,114,111,114,0
ktcc_L_str_271:
        db 40,37,37,37,115,41,0
ktcc_L_str_272:
        db 99,97,110,110,111,116,32,117,115,101,32,98,121,116,101,32,114,101,103,105,115,116,101,114,0
ktcc_L_str_273:
        db 37,37,37,115,0
asm_gen_code.reg_saved:
        db 3,6,7
ktcc_L_str_274:
        db 108,118,97,108,117,101,0
ktcc_L_str_275:
        db 116,121,112,101,0
ktcc_L_str_276:
        db 116,111,111,32,109,97,110,121,32,97,114,103,117,109,101,110,116,115,32,116,111,32,102,117,110,99,116,105,111,110,0
ktcc_L_str_277:
        db 109,101,109,111,114,121,32,102,117,108,108,32,40,118,115,116,97,99,107,41,0
ktcc_L_str_278:
        db 99,97,110,110,111,116,32,117,115,101,32,112,111,105,110,116,101,114,115,32,104,101,114,101,0
ktcc_L_str_279:
        db 117,110,107,110,111,119,110,32,97,114,114,97,121,32,101,108,101,109,101,110,116,32,115,105,122,101,0
ktcc_L_str_280:
        db 105,110,118,97,108,105,100,32,111,112,101,114,97,110,100,115,32,102,111,114,32,98,105,110,97,114,121,32,111,112,101,114,97,116,105,111,110,0
ktcc_L_str_281:
        db 99,111,109,112,97,114,105,115,111,110,32,111,102,32,115,116,114,117,99,116,0
ktcc_L_str_282:
        db 99,111,109,112,97,114,105,115,111,110,32,98,101,116,119,101,101,110,32,112,111,105,110,116,101,114,32,97,110,100,32,105,110,116,101,103,101,114,0
ktcc_L_str_283:
        db 105,110,118,97,108,105,100,32,111,112,101,114,97,110,100,115,32,116,111,32,98,105,110,97,114,121,32,37,115,0
ktcc_L_str_284:
        db 99,111,109,112,97,114,105,115,111,110,32,111,102,32,100,105,115,116,105,110,99,116,32,112,111,105,110,116,101,114,32,116,121,112,101,115,32,108,97,99,107,115,32,97,32,99,97,115,116,0
ktcc_L_str_285:
        db 100,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,32,105,110,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_286:
        db 110,111,110,112,111,114,116,97,98,108,101,32,99,111,110,118,101,114,115,105,111,110,32,102,114,111,109,32,112,111,105,110,116,101,114,32,116,111,32,99,104,97,114,47,115,104,111,114,116,0
ktcc_L_str_287:
        db 39,37,99,39,32,101,120,112,101,99,116,101,100,32,40,103,111,116,32,34,37,115,34,41,0
ktcc_L_str_288:
        db 35,101,110,100,105,102,0
ktcc_L_str_289:
        db 117,110,98,97,108,97,110,99,101,100,32,35,112,114,97,103,109,97,32,112,111,112,95,109,97,99,114,111,0
ktcc_L_str_290:
        db 35,79,78,67,69,35,0
ktcc_L_str_291:
        db 111,117,116,32,111,102,32,112,97,99,107,32,115,116,97,99,107,0
ktcc_L_str_292:
        db 35,112,114,97,103,109,97,32,37,115,32,105,115,32,105,103,110,111,114,101,100,0
ktcc_L_str_293:
        db 109,97,108,102,111,114,109,101,100,32,35,112,114,97,103,109,97,32,100,105,114,101,99,116,105,118,101,0
ktcc_L_str_294:
        db 47,47,0
ktcc_L_str_295:
        db 47,42,0
ktcc_L_str_296:
        db 117,110,101,120,112,101,99,116,101,100,32,101,110,100,32,111,102,32,102,105,108,101,32,105,110,32,99,111,109,109,101,110,116,0
ktcc_L_str_297:
        db 109,101,109,111,114,121,32,102,117,108,108,32,40,115,121,109,98,111,108,115,41,0
ktcc_L_str_298:
        db 109,105,115,115,105,110,103,32,116,101,114,109,105,110,97,116,105,110,103,32,37,99,32,99,104,97,114,97,99,116,101,114,0
ktcc_L_str_299:
        db 39,10,39,32,97,102,116,101,114,32,39,13,39,0
ktcc_L_str_300:
        db 109,101,109,111,114,121,32,102,117,108,108,32,40,109,97,108,108,111,99,41,0
ktcc_L_str_301:
        db 46,0
ktcc_L_str_302:
        db 95,95,84,73,78,89,67,95,95,0
ktcc_L_str_303:
        db 95,95,83,84,68,67,95,95,0
ktcc_L_str_304:
        db 95,95,83,84,68,67,95,86,69,82,83,73,79,78,95,95,0
ktcc_L_str_305:
        db 49,57,57,57,48,49,76,0
ktcc_L_str_306:
        db 95,95,120,56,54,95,54,52,95,95,0
ktcc_L_str_307:
        db 95,95,83,73,90,69,95,84,89,80,69,95,95,0
ktcc_L_str_308:
        db 117,110,115,105,103,110,101,100,32,108,111,110,103,0
ktcc_L_str_309:
        db 95,95,80,84,82,68,73,70,70,95,84,89,80,69,95,95,0
ktcc_L_str_310:
        db 95,95,87,67,72,65,82,95,84,89,80,69,95,95,0
ktcc_L_str_311:
        db 95,95,87,73,78,84,95,84,89,80,69,95,95,0
ktcc_L_str_312:
        db 117,110,115,105,103,110,101,100,32,105,110,116,0
ktcc_L_str_313:
        db 95,95,82,69,68,73,82,69,67,84,40,110,97,109,101,44,32,112,114,111,116,111,44,32,97,108,105,97,115,41,0
ktcc_L_str_314:
        db 110,97,109,101,32,112,114,111,116,111,32,95,95,97,115,109,95,95,32,40,35,97,108,105,97,115,41,0
ktcc_L_str_315:
        db 95,95,82,69,68,73,82,69,67,84,95,78,84,72,40,110,97,109,101,44,32,112,114,111,116,111,44,32,97,108,105,97,115,41,0
ktcc_L_str_316:
        db 110,97,109,101,32,112,114,111,116,111,32,95,95,97,115,109,95,95,32,40,35,97,108,105,97,115,41,32,95,95,84,72,82,79,87,0
ktcc_L_str_317:
        db 47,117,115,114,47,108,105,98,54,52,0
ktcc_L_str_318:
        db 46,116,101,120,116,0
ktcc_L_str_319:
        db 46,100,97,116,97,0
ktcc_L_str_320:
        db 46,98,115,115,0
ktcc_L_str_321:
        db 46,115,121,109,116,97,98,0
ktcc_L_str_322:
        db 46,115,116,114,116,97,98,0
ktcc_L_str_323:
        db 46,104,97,115,104,116,97,98,0
ktcc_L_str_324:
        db 46,100,121,110,115,121,109,116,97,98,0
ktcc_L_str_325:
        db 46,100,121,110,115,116,114,116,97,98,0
ktcc_L_str_326:
        db 46,100,121,110,104,97,115,104,116,97,98,0
        align 16
tcc_keywords:
        db 105,110,116,0,118,111,105,100,0,99,104,97,114,0,105,102,0,101,108,115,101,0,119,104,105,108,101,0,98,114,101,97,107,0,114,101,116,117,114,110,0,102,111,114,0,101,120,116,101,114,110,0,115,116,97,116,105,99,0,117,110,115,105,103,110,101,100,0,103,111,116,111,0,100,111,0,99,111,110,116,105,110,117,101,0,115,119,105,116,99,104,0,99,97,115,101,0,99,111,110,115,116,0,95,95,99,111,110,115,116,0,95,95,99,111,110,115,116,95,95,0,118,111,108,97,116,105,108,101,0,95,95,118,111,108,97,116,105,108,101,0,95,95,118,111,108,97,116,105,108,101,95,95,0,108,111,110,103,0,114,101,103,105,115,116,101,114,0,115,105,103,110,101,100,0,95,95,115,105,103,110,101,100,0,95,95,115,105,103,110,101,100,95,95,0,97,117,116,111,0,105,110,108,105,110,101,0,95,95,105,110,108,105,110,101,0,95,95,105,110,108,105,110,101,95,95,0,114,101,115,116,114,105,99,116,0,95,95,114,101,115,116,114,105,99,116,0,95,95,114,101,115,116,114,105,99,116,95,95,0,95,95,101,120,116,101,110,115,105,111,110,95,95,0,102,108,111,97,116,0,100,111,117,98,108,101,0,95,66,111,111,108,0,115,104,111,114,116,0,115,116,114,117,99,116,0,117,110,105,111,110,0,116,121,112,101,100,101,102,0,100,101,102,97,117,108,116,0,101,110,117,109,0,115,105,122,101,111,102,0,95,95,97,116,116,114,105,98,117,116,101,0,95,95,97,116,116,114,105,98,117,116,101,95,95,0,95,95,97,108,105,103,110,111,102,0,95,95,97,108,105,103,110,111,102,95,95,0,116,121,112,101,111,102,0,95,95,116,121,112,101,111,102,0,95,95,116,121,112,101,111,102,95,95,0,95,95,108,97,98,101,108,95,95,0,97,115,109,0,95,95,97,115,109,0,95,95,97,115,109,95,95,0,100,101,102,105,110,101,0,105,110,99,108,117,100,101,0,105,110,99,108,117,100,101,95,110,101,120,116,0,105,102,100,101,102,0,105,102,110,100,101,102,0,101,108,105,102,0,101,110,100,105,102,0,100,101,102,105,110,101,100,0,117,110,100,101,102,0,101,114,114,111,114,0,119,97,114,110,105,110,103,0,108,105,110,101,0,112,114,97,103,109,97,0,95,95,76,73,78,69,95,95,0,95,95,70,73,76,69,95,95,0,95,95,68,65,84,69,95,95,0,95,95,84,73,77,69,95,95,0,95,95,70,85,78,67,84,73,79,78,95,95,0,95,95,86,65,95,65,82,71,83,95,95,0,95,95,102,117,110,99,95,95,0,95,95,110,97,110,95,95,0,95,95,115,110,97,110,95,95,0,95,95,105,110,102,95,95,0,115,101,99,116,105,111,110,0,95,95,115,101,99,116,105,111,110,95,95,0,97,108,105,103,110,101,100,0,95,95,97,108,105,103,110,101,100,95,95,0,112,97,99,107,101,100,0,95,95,112,97,99,107,101,100,95,95,0,119,101,97,107,0,95,95,119,101,97,107,95,95,0,97,108,105,97,115,0,95,95,97,108,105,97,115,95,95,0,117,110,117,115,101,100,0,95,95,117,110,117,115,101,100,95,95,0,99,100,101,99,108,0,95,95,99,100,101,99,108,0,95,95,99,100,101,99,108,95,95,0,115,116,100,99,97,108,108,0,95,95,115,116,100,99,97,108,108,0,95,95,115,116,100,99,97,108,108,95,95,0,102,97,115,116,99,97,108,108,0,95,95,102,97,115,116,99,97,108,108,0,95,95,102,97,115,116,99,97,108,108,95,95,0,95,95,109,111,100,101,95,95,0,95,95,68,73,95,95,0,95,95,72,73,95,95,0,95,95,83,73,95,95,0,100,108,108,101,120,112,111,114,116,0,100,108,108,105,109,112,111,114,116,0,110,111,114,101,116,117,114,110,0,95,95,110,111,114,101,116,117,114,110,95,95,0,118,105,115,105,98,105,108,105,116,121,0,95,95,118,105,115,105,98,105,108,105,116,121,95,95,0,95,95,98,117,105,108,116,105,110,95,116,121,112,101,115,95,99,111,109,112,97,116,105,98,108,101,95,112,0,95,95,98,117,105,108,116,105,110,95,99,111,110,115,116,97,110,116,95,112,0,95,95,98,117,105,108,116,105,110,95,102,114,97,109,101,95,97,100,100,114,101,115,115,0,95,95,98,117,105,108,116,105,110,95,114,101,116,117,114,110,95,97,100,100,114,101,115,115,0,95,95,98,117,105,108,116,105,110,95,101,120,112,101,99,116,0,95,95,98,117,105,108,116,105,110,95,118,97,95,97,114,103,95,116,121,112,101,115,0,114,101,103,112,97,114,109,0,95,95,114,101,103,112,97,114,109,95,95,0,112,97,99,107,0,99,111,109,109,101,110,116,0,108,105,98,0,112,117,115,104,95,109,97,99,114,111,0,112,111,112,95,109,97,99,114,111,0,111,110,99,101,0,109,101,109,99,112,121,0,109,101,109,109,111,118,101,0,109,101,109,115,101,116,0,95,95,100,105,118,100,105,51,0,95,95,109,111,100,100,105,51,0,95,95,117,100,105,118,100,105,51,0,95,95,117,109,111,100,100,105,51,0,95,95,97,115,104,114,100,105,51,0,95,95,108,115,104,114,100,105,51,0,95,95,97,115,104,108,100,105,51,0,95,95,102,108,111,97,116,117,110,100,105,115,102,0,95,95,102,108,111,97,116,117,110,100,105,100,102,0,95,95,102,108,111,97,116,117,110,100,105,120,102,0,95,95,102,105,120,117,110,115,120,102,100,105,0,95,95,102,105,120,117,110,115,115,102,100,105,0,95,95,102,105,120,117,110,115,100,102,100,105,0,97,108,108,111,99,97,0,46,98,121,116,101,0,46,119,111,114,100,0,46,97,108,105,103,110,0,46,112,50,97,108,105,103,110,0,46,115,107,105,112,0,46,115,112,97,99,101,0,46,115,116,114,105,110,103,0,46,97,115,99,105,122,0,46,97,115,99,105,105,0,46,102,105,108,101,0,46,103,108,111,98,108,0,46,103,108,111,98,97,108,0,46,119,101,97,107,0,46,104,105,100,100,101,110,0,46,105,100,101,110,116,0,46,115,105,122,101,0,46,116,121,112,101,0,46,116,101,120,116,0,46,100,97,116,97,0,46,98,115,115,0,46,112,114,101,118,105,111,117,115,0,46,102,105,108,108,0,46,114,101,112,116,0,46,101,110,100,114,0,46,111,114,103,0,46,113,117,97,100,0,46,99,111,100,101,54,52,0,46,115,104,111,114,116,0,46,108,111,110,103,0,46,105,110,116,0,46,115,101,99,116,105,111,110,0,97,108,0,99,108,0,100,108,0,98,108,0,97,104,0,99,104,0,100,104,0,98,104,0,97,120,0,99,120,0,100,120,0,98,120,0,115,112,0,98,112,0,115,105,0,100,105,0,101,97,120,0,101,99,120,0,101,100,120,0,101,98,120,0,101,115,112,0,101,98,112,0,101,115,105,0,101,100,105,0,114,97,120,0,114,99,120,0,114,100,120,0,114,98,120,0,114,115,112,0,114,98,112,0,114,115,105,0,114,100,105,0,109,109,48,0,109,109,49,0,109,109,50,0,109,109,51,0,109,109,52,0,109,109,53,0,109,109,54,0,109,109,55,0,120,109,109,48,0,120,109,109,49,0,120,109,109,50,0,120,109,109,51,0,120,109,109,52,0,120,109,109,53,0,120,109,109,54,0,120,109,109,55,0,99,114,48,0,99,114,49,0,99,114,50,0,99,114,51,0,99,114,52,0,99,114,53,0,99,114,54,0,99,114,55,0,116,114,48,0,116,114,49,0,116,114,50,0,116,114,51,0,116,114,52,0,116,114,53,0,116,114,54,0,116,114,55,0,100,98,48,0,100,98,49,0,100,98,50,0,100,98,51,0,100,98,52,0,100,98,53,0,100,98,54,0,100,98,55,0,100,114,48,0,100,114,49,0,100,114,50,0,100,114,51,0,100,114,52,0,100,114,53,0,100,114,54,0,100,114,55,0,101,115,0,99,115,0,115,115,0,100,115,0,102,115,0,103,115,0,115,116,0,109,111,118,98,0,109,111,118,119,0,109,111,118,108,0,109,111,118,113,0,109,111,118,0,97,100,100,98,0,97,100,100,119,0,97,100,100,108,0,97,100,100,113,0,97,100,100,0,111,114,98,0,111,114,119,0,111,114,108,0,111,114,113,0,111,114,0,97,100,99,98,0,97,100,99,119,0,97,100,99,108,0,97,100,99,113,0,97,100,99,0,115,98,98,98,0,115,98,98,119,0,115,98,98,108,0,115,98,98,113,0,115,98,98,0,97,110,100,98,0,97,110,100,119,0,97,110,100,108,0,97,110,100,113,0,97,110,100,0,115,117,98,98,0,115,117,98,119,0,115,117,98,108,0,115,117,98,113,0,115,117,98,0,120,111,114,98,0,120,111,114,119,0,120,111,114,108,0,120,111,114,113,0,120,111,114,0,99,109,112,98,0,99,109,112,119,0,99,109,112,108,0,99,109,112,113,0,99,109,112,0,105,110,99,98,0,105,110,99,119,0,105,110,99,108,0,105,110,99,113,0,105,110,99,0,100,101,99,98,0,100,101,99,119,0,100,101,99,108,0,100,101,99,113,0,100,101,99,0,110,111,116,98,0,110,111,116,119,0,110,111,116,108,0,110,111,116,113,0,110,111,116,0,110,101,103,98,0,110,101,103,119,0,110,101,103,108,0,110,101,103,113,0,110,101,103,0,109,117,108,98,0,109,117,108,119,0,109,117,108,108,0,109,117,108,113,0,109,117,108,0,105,109,117,108,98,0,105,109,117,108,119,0,105,109,117,108,108,0,105,109,117,108,113,0,105,109,117,108,0,100,105,118,98,0,100,105,118,119,0,100,105,118,108,0,100,105,118,113,0,100,105,118,0,105,100,105,118,98,0,105,100,105,118,119,0,105,100,105,118,108,0,105,100,105,118,113,0,105,100,105,118,0,120,99,104,103,98,0,120,99,104,103,119,0,120,99,104,103,108,0,120,99,104,103,113,0,120,99,104,103,0,116,101,115,116,98,0,116,101,115,116,119,0,116,101,115,116,108,0,116,101,115,116,113,0,116,101,115,116,0,114,111,108,98,0,114,111,108,119,0,114,111,108,108,0,114,111,108,113,0,114,111,108,0,114,111,114,98,0,114,111,114,119,0,114,111,114,108,0,114,111,114,113,0,114,111,114,0,114,99,108,98,0,114,99,108,119,0,114,99,108,108,0,114,99,108,113,0,114,99,108,0,114,99,114,98,0,114,99,114,119,0,114,99,114,108,0,114,99,114,113,0,114,99,114,0,115,104,108,98,0,115,104,108,119,0,115,104,108,108,0,115,104,108,113,0,115,104,108,0,115,104,114,98,0,115,104,114,119,0,115,104,114,108,0,115,104,114,113,0,115,104,114,0,115,97,114,98,0,115,97,114,119,0,115,97,114,108,0,115,97,114,113,0,115,97,114,0,115,104,108,100,119,0,115,104,108,100,108,0,115,104,108,100,0,115,104,114,100,119,0,115,104,114,100,108,0,115,104,114,100,0,112,117,115,104,119,0,112,117,115,104,108,0,112,117,115,104,113,0,112,117,115,104,0,112,111,112,119,0,112,111,112,108,0,112,111,112,113,0,112,111,112,0,105,110,98,0,105,110,119,0,105,110,108,0,105,110,0,111,117,116,98,0,111,117,116,119,0,111,117,116,108,0,111,117,116,0,109,111,118,122,98,119,0,109,111,118,122,98,108,0,109,111,118,122,98,0,109,111,118,122,119,108,0,109,111,118,115,98,119,0,109,111,118,115,98,108,0,109,111,118,115,119,108,0,109,111,118,115,108,113,0,108,101,97,119,0,108,101,97,108,0,108,101,97,113,0,108,101,97,0,108,101,115,0,108,100,115,0,108,115,115,0,108,102,115,0,108,103,115,0,99,97,108,108,0,106,109,112,0,108,99,97,108,108,0,108,106,109,112,0,106,111,0,106,110,111,0,106,98,0,106,99,0,106,110,97,101,0,106,110,98,0,106,110,99,0,106,97,101,0,106,101,0,106,122,0,106,110,101,0,106,110,122,0,106,98,101,0,106,110,97,0,106,110,98,101,0,106,97,0,106,115,0,106,110,115,0,106,112,0,106,112,101,0,106,110,112,0,106,112,111,0,106,108,0,106,110,103,101,0,106,110,108,0,106,103,101,0,106,108,101,0,106,110,103,0,106,110,108,101,0,106,103,0,115,101,116,111,0,115,101,116,110,111,0,115,101,116,98,0,115,101,116,99,0,115,101,116,110,97,101,0,115,101,116,110,98,0,115,101,116,110,99,0,115,101,116,97,101,0,115,101,116,101,0,115,101,116,122,0,115,101,116,110,101,0,115,101,116,110,122,0,115,101,116,98,101,0,115,101,116,110,97,0,115,101,116,110,98,101,0,115,101,116,97,0,115,101,116,115,0,115,101,116,110,115,0,115,101,116,112,0,115,101,116,112,101,0,115,101,116,110,112,0,115,101,116,112,111,0,115,101,116,108,0,115,101,116,110,103,101,0,115,101,116,110,108,0,115,101,116,103,101,0,115,101,116,108,101,0,115,101,116,110,103,0,115,101,116,110,108,101,0,115,101,116,103,0,115,101,116,111,98,0,115,101,116,110,111,98,0,115,101,116,98,98,0,115,101,116,99,98,0,115,101,116,110,97,101,98,0,115,101,116,110,98,98,0,115,101,116,110,99,98,0,115,101,116,97,101,98,0,115,101,116,101,98,0,115,101,116,122,98,0,115,101,116,110,101,98,0,115,101,116,110,122,98,0,115,101,116,98,101,98,0,115,101,116,110,97,98,0,115,101,116,110,98,101,98,0,115,101,116,97,98,0,115,101,116,115,98,0,115,101,116,110,115,98,0,115,101,116,112,98,0,115,101,116,112,101,98,0,115,101,116,110,112,98,0,115,101,116,112,111,98,0,115,101,116,108,98,0,115,101,116,110,103,101,98,0,115,101,116,110,108,98,0,115,101,116,103,101,98,0,115,101,116,108,101,98,0,115,101,116,110,103,98,0,115,101,116,110,108,101,98,0,115,101,116,103,98,0,99,109,111,118,111,0,99,109,111,118,110,111,0,99,109,111,118,98,0,99,109,111,118,99,0,99,109,111,118,110,97,101,0,99,109,111,118,110,98,0,99,109,111,118,110,99,0,99,109,111,118,97,101,0,99,109,111,118,101,0,99,109,111,118,122,0,99,109,111,118,110,101,0,99,109,111,118,110,122,0,99,109,111,118,98,101,0,99,109,111,118,110,97,0,99,109,111,118,110,98,101,0,99,109,111,118,97,0,99,109,111,118,115,0,99,109,111,118,110,115,0,99,109,111,118,112,0,99,109,111,118,112,101,0,99,109,111,118,110,112,0,99,109,111,118,112,111,0,99,109,111,118,108,0,99,109,111,118,110,103,101,0,99,109,111,118,110,108,0,99,109,111,118,103,101,0,99,109,111,118,108,101,0,99,109,111,118,110,103,0,99,109,111,118,110,108,101,0,99,109,111,118,103,0,98,115,102,119,0,98,115,102,108,0,98,115,102,113,0,98,115,102,0,98,115,114,119,0,98,115,114,108,0,98,115,114,113,0,98,115,114,0,98,116,119,0,98,116,108,0,98,116,113,0,98,116,0,98,116,115,119,0,98,116,115,108,0,98,116,115,113,0,98,116,115,0,98,116,114,119,0,98,116,114,108,0,98,116,114,113,0,98,116,114,0,98,116,99,119,0,98,116,99,108,0,98,116,99,113,0,98,116,99,0,108,115,108,119,0,108,115,108,108,0,108,115,108,113,0,108,115,108,0,102,97,100,100,0,102,97,100,100,112,0,102,97,100,100,115,0,102,105,97,100,100,108,0,102,97,100,100,108,0,102,105,97,100,100,115,0,102,109,117,108,0,102,109,117,108,112,0,102,109,117,108,115,0,102,105,109,117,108,108,0,102,109,117,108,108,0,102,105,109,117,108,115,0,102,99,111,109,0,102,99,111,109,95,49,0,102,99,111,109,115,0,102,105,99,111,109,108,0,102,99,111,109,108,0,102,105,99,111,109,115,0,102,99,111,109,112,0,102,99,111,109,112,112,0,102,99,111,109,112,115,0,102,105,99,111,109,112,108,0,102,99,111,109,112,108,0,102,105,99,111,109,112,115,0,102,115,117,98,0,102,115,117,98,112,0,102,115,117,98,115,0,102,105,115,117,98,108,0,102,115,117,98,108,0,102,105,115,117,98,115,0,102,115,117,98,114,0,102,115,117,98,114,112,0,102,115,117,98,114,115,0,102,105,115,117,98,114,108,0,102,115,117,98,114,108,0,102,105,115,117,98,114,115,0,102,100,105,118,0,102,100,105,118,112,0,102,100,105,118,115,0,102,105,100,105,118,108,0,102,100,105,118,108,0,102,105,100,105,118,115,0,102,100,105,118,114,0,102,100,105,118,114,112,0,102,100,105,118,114,115,0,102,105,100,105,118,114,108,0,102,100,105,118,114,108,0,102,105,100,105,118,114,115,0,120,97,100,100,98,0,120,97,100,100,119,0,120,97,100,100,108,0,120,97,100,100,113,0,120,97,100,100,0,99,109,112,120,99,104,103,98,0,99,109,112,120,99,104,103,119,0,99,109,112,120,99,104,103,108,0,99,109,112,120,99,104,103,113,0,99,109,112,120,99,104,103,0,99,109,112,115,98,0,99,109,112,115,119,0,99,109,112,115,108,0,99,109,112,115,113,0,99,109,112,115,0,115,99,109,112,98,0,115,99,109,112,119,0,115,99,109,112,108,0,115,99,109,112,113,0,115,99,109,112,0,105,110,115,98,0,105,110,115,119,0,105,110,115,108,0,105,110,115,0,111,117,116,115,98,0,111,117,116,115,119,0,111,117,116,115,108,0,111,117,116,115,0,108,111,100,115,98,0,108,111,100,115,119,0,108,111,100,115,108,0,108,111,100,115,113,0,108,111,100,115,0,115,108,111,100,98,0,115,108,111,100,119,0,115,108,111,100,108,0,115,108,111,100,113,0,115,108,111,100,0,109,111,118,115,98,0,109,111,118,115,119,0,109,111,118,115,108,0,109,111,118,115,113,0,109,111,118,115,0,115,109,111,118,98,0,115,109,111,118,119,0,115,109,111,118,108,0,115,109,111,118,113,0,115,109,111,118,0,115,99,97,115,98,0,115,99,97,115,119,0,115,99,97,115,108,0,115,99,97,115,113,0,115,99,97,115,0,115,115,99,97,98,0,115,115,99,97,119,0,115,115,99,97,108,0,115,115,99,97,113,0,115,115,99,97,0,115,116,111,115,98,0,115,116,111,115,119,0,115,116,111,115,108,0,115,116,111,115,113,0,115,116,111,115,0,115,115,116,111,98,0,115,115,116,111,119,0,115,115,116,111,108,0,115,115,116,111,113,0,115,115,116,111,0,99,108,99,0,99,108,100,0,99,108,105,0,99,108,116,115,0,99,109,99,0,108,97,104,102,0,115,97,104,102,0,112,117,115,104,102,108,0,112,111,112,102,108,0,112,117,115,104,102,0,112,111,112,102,0,115,116,99,0,115,116,100,0,115,116,105,0,97,97,97,0,97,97,115,0,100,97,97,0,100,97,115,0,97,97,100,0,97,97,109,0,99,98,119,0,99,119,100,0,99,119,100,101,0,99,100,113,0,99,98,116,119,0,99,119,116,108,0,99,119,116,100,0,99,108,116,100,0,99,113,116,111,0,105,110,116,51,0,105,110,116,111,0,105,114,101,116,0,114,115,109,0,104,108,116,0,119,97,105,116,0,110,111,112,0,120,108,97,116,0,108,111,99,107,0,114,101,112,0,114,101,112,101,0,114,101,112,122,0,114,101,112,110,101,0,114,101,112,110,122,0,105,110,118,100,0,119,98,105,110,118,100,0,99,112,117,105,100,0,119,114,109,115,114,0,114,100,116,115,99,0,114,100,109,115,114,0,114,100,112,109,99,0,117,100,50,0,108,101,97,118,101,0,114,101,116,0,108,114,101,116,0,102,117,99,111,109,112,112,0,102,116,115,116,0,102,120,97,109,0,102,108,100,49,0,102,108,100,108,50,116,0,102,108,100,108,50,101,0,102,108,100,112,105,0,102,108,100,108,103,50,0,102,108,100,108,110,50,0,102,108,100,122,0,102,50,120,109,49,0,102,121,108,50,120,0,102,112,116,97,110,0,102,112,97,116,97,110,0,102,120,116,114,97,99,116,0,102,112,114,101,109,49,0,102,100,101,99,115,116,112,0,102,105,110,99,115,116,112,0,102,112,114,101,109,0,102,121,108,50,120,112,49,0,102,115,113,114,116,0,102,115,105,110,99,111,115,0,102,114,110,100,105,110,116,0,102,115,99,97,108,101,0,102,115,105,110,0,102,99,111,115,0,102,99,104,115,0,102,97,98,115,0,102,110,105,110,105,116,0,102,110,99,108,101,120,0,102,110,111,112,0,102,119,97,105,116,0,102,120,99,104,0,102,110,115,116,115,119,0,101,109,109,115,0,112,117,115,104,98,0,101,110,116,101,114,0,108,111,111,112,110,101,0,108,111,111,112,110,122,0,108,111,111,112,101,0,108,111,111,112,122,0,108,111,111,112,0,106,101,99,120,122,0,102,108,100,0,102,108,100,108,0,102,108,100,115,0,102,105,108,100,108,0,102,105,108,100,113,0,102,105,108,100,108,108,0,102,108,100,116,0,102,98,108,100,0,102,115,116,0,102,115,116,108,0,102,115,116,115,0,102,115,116,112,115,0,102,115,116,112,108,0,102,105,115,116,0,102,105,115,116,112,0,102,105,115,116,108,0,102,105,115,116,112,108,0,102,115,116,112,0,102,105,115,116,112,113,0,102,105,115,116,112,108,108,0,102,115,116,112,116,0,102,98,115,116,112,0,102,117,99,111,109,0,102,117,99,111,109,112,0,102,105,110,105,116,0,102,108,100,99,119,0,102,110,115,116,99,119,0,102,115,116,99,119,0,102,115,116,115,119,0,102,99,108,101,120,0,102,110,115,116,101,110,118,0,102,115,116,101,110,118,0,102,108,100,101,110,118,0,102,110,115,97,118,101,0,102,115,97,118,101,0,102,114,115,116,111,114,0,102,102,114,101,101,0,102,102,114,101,101,112,0,102,120,115,97,118,101,0,102,120,114,115,116,111,114,0,97,114,112,108,0,108,97,114,0,108,103,100,116,0,108,105,100,116,0,108,108,100,116,0,108,109,115,119,0,108,116,114,0,115,103,100,116,0,115,105,100,116,0,115,108,100,116,0,115,109,115,119,0,115,116,114,0,118,101,114,114,0,118,101,114,119,0,98,115,119,97,112,0,105,110,118,108,112,103,0,98,111,117,110,100,108,0,98,111,117,110,100,119,0,99,109,112,120,99,104,103,56,98,0,102,99,109,111,118,98,0,102,99,109,111,118,101,0,102,99,109,111,118,98,101,0,102,99,109,111,118,117,0,102,99,109,111,118,110,98,0,102,99,109,111,118,110,101,0,102,99,109,111,118,110,98,101,0,102,99,109,111,118,110,117,0,102,117,99,111,109,105,0,102,99,111,109,105,0,102,117,99,111,109,105,112,0,102,99,111,109,105,112,0,109,111,118,100,0,112,97,99,107,115,115,100,119,0,112,97,99,107,115,115,119,98,0,112,97,99,107,117,115,119,98,0,112,97,100,100,98,0,112,97,100,100,119,0,112,97,100,100,100,0,112,97,100,100,115,98,0,112,97,100,100,115,119,0,112,97,100,100,117,115,98,0,112,97,100,100,117,115,119,0,112,97,110,100,0,112,97,110,100,110,0,112,99,109,112,101,113,98,0,112,99,109,112,101,113,119,0,112,99,109,112,101,113,100,0,112,99,109,112,103,116,98,0,112,99,109,112,103,116,119,0,112,99,109,112,103,116,100,0,112,109,97,100,100,119,100,0,112,109,117,108,104,119,0,112,109,117,108,108,119,0,112,111,114,0,112,115,108,108,119,0,112,115,108,108,100,0,112,115,108,108,113,0,112,115,114,97,119,0,112,115,114,97,100,0,112,115,114,108,119,0,112,115,114,108,100,0,112,115,114,108,113,0,112,115,117,98,98,0,112,115,117,98,119,0,112,115,117,98,100,0,112,115,117,98,115,98,0,112,115,117,98,115,119,0,112,115,117,98,117,115,98,0,112,115,117,98,117,115,119,0,112,117,110,112,99,107,104,98,119,0,112,117,110,112,99,107,104,119,100,0,112,117,110,112,99,107,104,100,113,0,112,117,110,112,99,107,108,98,119,0,112,117,110,112,99,107,108,119,100,0,112,117,110,112,99,107,108,100,113,0,112,120,111,114,0,109,111,118,117,112,115,0,109,111,118,97,112,115,0,109,111,118,104,112,115,0,97,100,100,112,115,0,99,118,116,112,105,50,112,115,0,99,118,116,112,115,50,112,105,0,99,118,116,116,112,115,50,112,105,0,100,105,118,112,115,0,109,97,120,112,115,0,109,105,110,112,115,0,109,117,108,112,115,0,112,97,118,103,98,0,112,97,118,103,119,0,112,109,97,120,115,119,0,112,109,97,120,117,98,0,112,109,105,110,115,119,0,112,109,105,110,117,98,0,114,99,112,115,115,0,114,115,113,114,116,112,115,0,115,113,114,116,112,115,0,115,117,98,112,115,0,0
ktcc_L_str_327:
        db 60,100,101,102,105,110,101,62,0
ktcc_L_str_328:
        db 117,110,116,101,114,109,105,110,97,116,101,100,32,113,117,111,116,101,0
ktcc_L_str_329:
        db 99,97,110,110,111,116,32,114,101,97,100,32,119,111,114,107,105,110,103,32,100,105,114,101,99,116,111,114,121,0
ktcc_L_str_330:
        db 112,97,116,104,32,116,111,111,32,108,111,110,103,0
ktcc_L_str_331:
        db 45,0
ktcc_L_str_332:
        db 60,115,116,100,105,110,62,0
ktcc_L_str_333:
        db 37,115,32,37,42,115,37,115,10,0
ktcc_L_str_334:
        db 110,102,0
ktcc_L_str_335:
        db 45,62,0
ktcc_L_str_336:
        db 100,101,99,108,97,114,97,116,105,111,110,0
ktcc_L_str_337:
        db 60,115,116,114,105,110,103,62,0
ktcc_L_str_338:
        db 107,54,52,95,99,97,108,108,0
ktcc_L_str_339:
        db 119,114,105,116,97,98,108,101,32,101,120,101,99,117,116,97,98,108,101,32,115,101,99,116,105,111,110,32,39,37,115,39,0
ktcc_L_str_340:
        db 98,97,100,32,115,101,99,116,105,111,110,32,97,108,105,103,110,109,101,110,116,0
ktcc_L_str_341:
        db 105,109,97,103,101,32,116,111,111,32,108,97,114,103,101,32,102,111,114,32,75,54,52,65,80,80,48,49,0
ktcc_L_str_342:
        db 105,110,105,116,105,97,108,105,122,101,100,32,100,97,116,97,32,101,120,99,101,101,100,115,32,102,105,108,101,32,105,109,97,103,101,0
ktcc_L_str_343:
        db 95,95,107,54,52,95,115,116,97,114,116,0
ktcc_L_str_344:
        db 98,97,100,32,101,110,116,114,121,32,112,111,105,110,116,0
ktcc_L_str_345:
        db 99,97,110,110,111,116,32,115,97,118,101,32,39,37,115,39,0
ktcc_L_str_346:
        db 84,67,67,58,32,37,115,32,40,37,117,32,98,121,116,101,115,41,13,10,0
ktcc_L_str_347:
        db 46,103,111,116,0
ktcc_L_str_348:
        db 95,71,76,79,66,65,76,95,79,70,70,83,69,84,95,84,65,66,76,69,95,0
ktcc_L_str_349:
        db 46,112,108,116,0
ktcc_L_str_350:
        db 95,102,112,95,104,119,0
ktcc_L_str_351:
        db 117,110,100,101,102,105,110,101,100,32,115,121,109,98,111,108,32,39,37,115,39,0
ktcc_L_str_352:
        db 105,110,116,101,114,110,97,108,32,101,114,114,111,114,58,32,114,101,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,0
align 16
ktcc_initial:
ktcc_initial_end:
align 8
ktcc_constructors:
ktcc_constructors_end:
virtual at tool_bss
        align 16
bins:
        rb 192
        align 4
localtime.tm:
        rb 24
        align 8
tokcstr:
        rb 32
        align 16
tokc:
        rb 32
        align 4
tok:
        rb 4
        align 8
tcc_state:
        rb 8
        align 8
kt_file:
        rb 8
        align 8
cstr_alloc:
        rb 8
        align 8
cstr_buf:
        rb 32
        align 4
tok_ident:
        rb 4
        align 8
table_ident:
        rb 8
        align 4
parse_flags:
        rb 4
        align 16
isidnum_table:
        rb 257
        align 4
tok_flags:
        rb 4
        align 16
hash_ident:
        rb 131072
        align 4
kt_ch:
        rb 4
        align 4
total_bytes:
        rb 4
        align 4
total_lines:
        rb 4
        align 8
macro_ptr:
        rb 8
        align 8
define_stack:
        rb 8
        align 8
tokstr_buf:
        rb 48
        align 8
local_stack:
        rb 8
        align 8
scope_stack_bottom:
        rb 8
        align 8
sym_free_first:
        rb 8
        align 8
sym_pools:
        rb 8
        align 4
nb_sym_pools:
        rb 4
        align 8
tokstr_alloc:
        rb 8
        align 8
macro_stack:
        rb 8
        align 16
token_buf:
        rb 1025
        align 8
vtop:
        rb 8
        align 4
const_wanted:
        rb 1
        align 4
nocode_wanted:
        rb 1
        align 16
__vstack:
        rb 20560
        align 4
unary.in_sizeof:
        rb 4
        align 8
funcname:
        rb 8
        align 8
data_section:
        rb 8
        align 4
global_expr:
        rb 1
        align 8
global_label_stack:
        rb 8
        align 8
func_old_type:
        rb 16
        align 8
text_section:
        rb 8
        align 8
char_pointer_type:
        rb 16
        align 4
loc:
        rb 4
        align 8
int_type:
        rb 16
        align 4
anon_sym:
        rb 4
        align 8
global_stack:
        rb 8
        align 8
bss_section:
        rb 8
        align 8
symtab_section:
        rb 8
        align 4
vlas_in_scope:
        rb 4
        align 4
vla_sp_root_loc:
        rb 4
        align 4
vla_sp_loc:
        rb 4
        align 8
cur_text_section:
        rb 8
        align 4
ind:
        rb 4
        align 4
last_line_num:
        rb 4
        align 4
last_ind:
        rb 4
        align 4
func_ind:
        rb 4
        align 8
local_label_stack:
        rb 8
        align 8
func_vt:
        rb 16
        align 4
func_vc:
        rb 4
        align 4
rsym:
        rb 4
        align 8
last_text_section:
        rb 8
        align 8
sym_dot:
        rb 64
        align 8
func_sub_sp_offset:
        rb 8
        align 8
pvtop:
        rb 8
        align 8
size_type:
        rb 16
        align 8
toksym_alloc:
        rb 8
        align 8
strtab_section:
        rb 8
align 16
ktcc_rw:
        rb ktcc_initial_end - ktcc_initial
end virtual
