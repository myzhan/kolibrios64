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
        lea rdi, [ktcc_L_str_37]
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
        lea rdi, [ktcc_L_str_38]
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
        lea rdi, [ktcc_L_str_305]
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
        lea rsi, [ktcc_L_str_45]
        jmp ktcc_LBB46_32
ktcc_LBB46_17:
        mov rdx, qword[rbx]
        lea rsi, [ktcc_L_str_40]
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
        lea rsi, [ktcc_L_str_42]
        jmp ktcc_LBB46_30
ktcc_LBB46_21:
        lea rsi, [ktcc_L_str_47]
        jmp ktcc_LBB46_32
ktcc_LBB46_22:
        lea rdi, [cstr_buf]
        lea rsi, [ktcc_L_str_44]
        jmp ktcc_LBB46_30
ktcc_LBB46_23:
        lea rdi, [cstr_buf]
        lea rsi, [ktcc_L_str_43]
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
        lea rsi, [ktcc_L_str_41]
ktcc_LBB46_30:
        xor edx, edx
        call cstr_cat
        jmp ktcc_LBB46_48
ktcc_LBB46_31:
        lea rsi, [ktcc_L_str_46]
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
        lea rsi, [ktcc_L_str_48]
        jmp ktcc_LBB46_56
ktcc_LBB46_54:
        cmp r14d, 268435456
        jb ktcc_LBB46_58
        add r14d, -268435456
        lea rsi, [ktcc_L_str_49]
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
        lea rbx, [ktcc_L_str_58]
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
        lea rdi, [ktcc_L_str_67]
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
        lea rdi, [ktcc_L_str_68]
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
        lea rdx, [ktcc_L_str_55]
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
        lea rsi, [ktcc_L_str_295]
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
        lea rdi, [ktcc_L_str_294]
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
        lea rdi, [ktcc_L_str_297]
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
        lea rdi, [ktcc_L_str_293]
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
        lea rdi, [ktcc_L_str_59]
        jmp ktcc_LBB49_439
ktcc_LBB49_429:
        lea rdi, [ktcc_L_str_56]
ktcc_LBB49_430:
        lea rsi, [rbp - 1120]
        jmp ktcc_LBB49_431
ktcc_LBB49_432:
        lea rdi, [ktcc_L_str_57]
        mov rsi, rbx
ktcc_LBB49_431:
        xor eax, eax
        call tcc_error
ktcc_LBB49_433:
        lea rdi, [ktcc_L_str_50]
        jmp ktcc_LBB49_439
ktcc_LBB49_434:
        lea rdi, [ktcc_L_str_62]
        jmp ktcc_LBB49_439
ktcc_LBB49_435:
        lea rdi, [ktcc_L_str_63]
        jmp ktcc_LBB49_439
ktcc_LBB49_436:
        lea rdi, [ktcc_L_str_60]
        jmp ktcc_LBB49_439
ktcc_LBB49_437:
        lea rdi, [ktcc_L_str_61]
        jmp ktcc_LBB49_439
ktcc_LBB49_438:
        lea rdi, [ktcc_L_str_53]
ktcc_LBB49_439:
        xor eax, eax
        call tcc_error
ktcc_LBB49_440:
        lea rdi, [ktcc_L_str_66]
        jmp ktcc_LBB49_430
ktcc_LBB49_441:
        lea rdi, [ktcc_L_str_54]
        jmp ktcc_LBB49_439
ktcc_LBB49_442:
        lea rdi, [ktcc_L_str_65]
        jmp ktcc_LBB49_439
ktcc_LBB49_443:
        lea rdi, [ktcc_L_str_298]
        jmp ktcc_LBB49_439
ktcc_LBB49_444:
        lea rdi, [ktcc_L_str_51]
        mov esi, r13d
        xor eax, eax
        call tcc_error
ktcc_LBB49_445:
        lea rdi, [ktcc_L_str_64]
        jmp ktcc_LBB49_439
ktcc_LBB49_446:
        lea rdi, [ktcc_L_str_296]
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
        sub rsp, 4920
        mov dword[rbp - 108], esi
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
        mov r15, rax
        push 1
        pop rax
        mov qword[rbp - 144], rax
        test r15, r15
        je ktcc_LBB60_27
        mov qword[tcc_state], r15
        mov rdi, qword[r15 + 32]
        call free
        lea rdi, [ktcc_L_str_306]
        call tcc_strdup
        mov qword[r15 + 32], rax
        and dword[r15 + 56], 0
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
        lea r14, [cstr_buf]
        mov rdi, r14
        call cstr_new
        mov rdi, r14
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
        lea rax, [r15 + 312]
        mov qword[r15 + 568], rax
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
        lea rsi, [ktcc_L_str_86]
        lea r14, [rbp - 4944]
        mov rdi, r14
        mov edx, 926
        xor eax, eax
        call sprintf
        lea rsi, [ktcc_L_str_307]
        mov rdi, r15
        mov rdx, r14
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_308]
        mov rdi, r15
        xor edx, edx
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_309]
        lea rdx, [ktcc_L_str_310]
        mov rdi, r15
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_9]
        mov rdi, r15
        xor edx, edx
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_311]
        mov rdi, r15
        xor edx, edx
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_11]
        mov rdi, r15
        xor edx, edx
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_12]
        mov rdi, r15
        xor edx, edx
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_13]
        mov rdi, r15
        xor edx, edx
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_312]
        lea rdx, [ktcc_L_str_313]
        mov rdi, r15
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_314]
        lea rdx, [ktcc_L_str_143]
        mov rdi, r15
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_315]
        lea rdx, [ktcc_L_str_142]
        mov rdi, r15
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_316]
        lea rdx, [ktcc_L_str_317]
        mov rdi, r15
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_318]
        lea rdx, [ktcc_L_str_319]
        mov rdi, r15
        call tcc_define_symbol
        lea rsi, [ktcc_L_str_320]
        lea rdx, [ktcc_L_str_321]
        mov rdi, r15
        call tcc_define_symbol
        lea rsi, [r15 + 224]
        lea rdx, [r15 + 232]
        lea rcx, [ktcc_L_str_322]
        mov rdi, r15
        call tcc_split_path
        lea rdi, [r15 + 2976]
        lea rsi, [r15 + 2984]
        xor edx, edx
        call dynarray_add
        lea rsi, [ktcc_L_str_323]
        push 6
        pop rcx
        mov rdi, r15
        push 1
        pop r12
        mov edx, r12d
        call new_section
        mov qword[text_section], rax
        lea rsi, [ktcc_L_str_324]
        push 3
        pop r14
        mov rdi, r15
        mov edx, r12d
        mov ecx, r14d
        call new_section
        mov qword[data_section], rax
        lea rsi, [ktcc_L_str_325]
        push 8
        pop rdx
        mov rdi, r15
        mov ecx, r14d
        call new_section
        mov qword[bss_section], rax
        lea rsi, [ktcc_L_str_326]
        lea rcx, [ktcc_L_str_327]
        lea r8, [ktcc_L_str_328]
        mov rdi, r15
        xor edx, edx
        call new_symtab
        mov qword[symtab_section], rax
        mov rcx, qword[rax + 88]
        mov qword[strtab_section], rcx
        mov qword[r15 + 3064], rax
        lea rsi, [ktcc_L_str_329]
        lea rcx, [ktcc_L_str_330]
        lea r8, [ktcc_L_str_331]
        mov rdi, r15
        mov edx, -2147483648
        call new_symtab
        mov qword[r15 + 3048], rax
        mov dword[r15 + 28], r12d
        mov dword[r15 + 12], r12d
        mov dword[r15 + 104], r12d
ktcc_LBB60_27:
        mov dword[r15 + 56], 4
        mov dword[r15 + 8], 1
        lea r14, [ktcc_L_str_9]
        mov rdi, r14
        call tcc_undefine_symbol
        lea rdx, [ktcc_L_str_10]
        mov rdi, r15
        mov rsi, r14
        call tcc_define_symbol
        lea rdi, [ktcc_L_str_11]
        call tcc_undefine_symbol
        lea rdi, [ktcc_L_str_12]
        call tcc_undefine_symbol
        lea rdi, [ktcc_L_str_13]
        call tcc_undefine_symbol
        lea rsi, [ktcc_L_str_14]
        lea rdx, [ktcc_L_str_15]
        mov rdi, r15
        call tcc_define_symbol
        test rbx, rbx
        lea rdi, [ktcc_L_str_16]
        cmovne rdi, rbx
        call tcc_strdup
        lea rbx, [rbp - 184]
        mov qword[rbx], rax
        lea rax, [r15 + 176]
        mov qword[rbp - 48], rax
        mov qword[rbp - 56], r15
        lea rax, [r15 + 184]
        mov qword[rbp - 64], rax
        xor r13d, r13d
        lea r12, [ktcc_L_str_17]
        mov qword[rbp - 120], 0
ktcc_LBB60_28:
        mov rdi, rbx
        call argument
        mov r15d, r13d
        test rax, rax
        je ktcc_LBB60_60
        mov r14, rax
        cmp dword[rbp - 108], 0
        je ktcc_LBB60_32
        mov rdi, r14
        mov rsi, r12
        push 7
        pop rdx
        call strncmp
        test eax, eax
        je ktcc_LBB60_37
        mov rdi, r14
        lea rsi, [ktcc_L_str_18]
        push 7
        pop rdx
        call strncmp
        test eax, eax
        je ktcc_LBB60_37
ktcc_LBB60_32:
        cmp byte[r14], 45
        jne ktcc_LBB60_38
        mov rbx, r12
        movsx r12d, byte[r14 + 1]
        test r12d, r12d
        je ktcc_LBB60_40
        lea rdi, [ktcc_L_str_21]
        mov esi, r12d
        call strchr
        test rax, rax
        je ktcc_LBB60_40
        cmp byte[r14 + 2], 0
        je ktcc_LBB60_46
        mov r15, r14
        add r15, 2
        jmp ktcc_LBB60_49
ktcc_LBB60_37:
        mov rax, r14
        add rax, 7
        mov qword[rbp - 120], rax
        cmp byte[r14 + 7], 0
        jne ktcc_LBB60_28
        jmp ktcc_LBB60_407
ktcc_LBB60_38:
        cmp r13d, 64
        jae ktcc_LBB60_411
        inc r13d
        mov qword[rbp + 8*r15 - 848], r14
        jmp ktcc_LBB60_28
ktcc_LBB60_40:
        mov rdi, r14
        lea rsi, [ktcc_L_str_23]
        call strcmp
        test eax, eax
        mov r12, rbx
        je ktcc_LBB60_45
        mov rdi, r14
        lea rsi, [ktcc_L_str_24]
        call strcmp
        test eax, eax
        mov r15, qword[rbp - 56]
        lea rbx, [rbp - 184]
        je ktcc_LBB60_56
        mov rdi, r14
        lea rsi, [ktcc_L_str_25]
        call strcmp
        test eax, eax
        je ktcc_LBB60_57
        mov rdi, r14
        lea rsi, [ktcc_L_str_26]
        call strcmp
        test eax, eax
        jne ktcc_LBB60_392
        mov dword[r15 + 100], 1
        jmp ktcc_LBB60_28
ktcc_LBB60_45:
        mov rax, qword[rbp - 56]
        inc dword[rax]
        lea rbx, [rbp - 184]
        jmp ktcc_LBB60_28
ktcc_LBB60_46:
        lea rdi, [rbp - 184]
        call argument
        test rax, rax
        je ktcc_LBB60_412
        mov r15, rax
        cmp byte[rax], 0
        je ktcc_LBB60_412
        mov r12b, byte[r14 + 1]
ktcc_LBB60_49:
        cmp r12b, 111
        mov rax, qword[rbp - 120]
        cmove rax, r15
        mov qword[rbp - 120], rax
        cmp r12b, 73
        jne ktcc_LBB60_51
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        mov rcx, r15
        call tcc_split_path
        mov r12b, byte[r14 + 1]
ktcc_LBB60_51:
        cmp r12b, 85
        jne ktcc_LBB60_53
        mov rdi, r15
        call tcc_undefine_symbol
        mov r12b, byte[r14 + 1]
ktcc_LBB60_53:
        cmp r12b, 68
        mov r12, rbx
        lea rbx, [rbp - 184]
        jne ktcc_LBB60_28
        mov rdi, r15
        push 61
        pop rsi
        call strchr
        test rax, rax
        je ktcc_LBB60_58
        mov rdx, rax
        inc rdx
        mov byte[rax], 0
        jmp ktcc_LBB60_59
ktcc_LBB60_56:
        mov dword[r15 + 104], 1
        jmp ktcc_LBB60_28
ktcc_LBB60_57:
        mov dword[r15 + 96], 1
        jmp ktcc_LBB60_28
ktcc_LBB60_58:
        xor edx, edx
ktcc_LBB60_59:
        mov rdi, qword[rbp - 56]
        mov rsi, r15
        call tcc_define_symbol
        jmp ktcc_LBB60_28
ktcc_LBB60_60:
        test r13d, r13d
        je ktcc_LBB60_394
        mov qword[rbp - 168], r15
        cmp qword[rbp - 120], 0
        mov r15, qword[rbp - 56]
        jne ktcc_LBB60_66
        mov rbx, qword[rbp - 848]
        mov rdi, rbx
        call strlen
        lea rdi, [rax + 5]
        call tcc_malloc
        mov r14, rax
        mov rdi, rax
        mov rsi, rbx
        call strcpy
        push 46
        pop rsi
        mov rdi, r14
        call strrchr
        mov rbx, rax
        push 47
        pop rsi
        mov qword[rbp - 120], r14
        mov rdi, r14
        call strrchr
        test rbx, rbx
        je ktcc_LBB60_65
        test rax, rax
        sete cl
        cmp rax, rbx
        setb al
        or al, cl
        cmp al, 1
        jne ktcc_LBB60_65
        mov byte[rbx], 0
ktcc_LBB60_65:
        lea rsi, [ktcc_L_str_32]
        mov rdi, qword[rbp - 120]
        call strcat
ktcc_LBB60_66:
        cmp dword[rbp - 108], 0
        sete al
        cmp r13d, 1
        sete cl
        or cl, al
        je ktcc_LBB60_417
        lea rsi, [compiler_main.dest_path]
        mov rdi, qword[rbp - 120]
        call canonical
        lea rsi, [r15 + 192]
        mov rdx, r15
        add rdx, 200
        lea rcx, [ktcc_L_str_34]
        mov rdi, r15
        call tcc_split_path
        xor eax, eax
ktcc_LBB60_68:
        cmp rax, qword[rbp - 168]
        je ktcc_LBB60_250
        mov qword[rbp - 160], rax
        mov rbx, qword[rbp + 8*rax - 848]
        mov rdi, rbx
        lea r14, [compiler_main.input_path]
        mov rsi, r14
        call canonical
        lea rdi, [compiler_main.dest_path]
        mov rsi, r14
        call strcmp
        test eax, eax
        je ktcc_LBB60_409
        cmp dword[rbp - 108], 0
        je ktcc_LBB60_246
        mov rdi, rbx
        xor eax, eax
        call open
        test eax, eax
        js ktcc_LBB60_410
        mov r14d, eax
        xorps xmm0, xmm0
        movaps dqword[rbp - 208], xmm0
        lea rbx, [rbp - 4944]
        lea r15, [rbp - 208]
ktcc_LBB60_73:
        mov edx, 4096
        mov edi, r14d
        mov rsi, rbx
        call read
        test rax, rax
        je ktcc_LBB60_76
        mov ecx, dword[rbp - 200]
        add rcx, rax
        cmp rcx, 1048577
        jge ktcc_LBB60_400
        mov rdi, r15
        mov rsi, rbx
        mov edx, eax
        call cmm_copy
        jmp ktcc_LBB60_73
ktcc_LBB60_76:
        mov edi, r14d
        call close
        mov ebx, dword[rbp - 200]
        test rbx, rbx
        je ktcc_LBB60_405
        mov r15, qword[rbp - 208]
        mov rdi, r15
        call strlen
        cmp rax, rbx
        jne ktcc_LBB60_405
        and qword[rbp - 176], 0
        and dword[rbp - 76], 0
        mov rax, r15
ktcc_LBB60_79:
        movzx ecx, byte[rax]
        cmp ecx, 34
        je ktcc_LBB60_83
        cmp ecx, 39
        je ktcc_LBB60_83
        cmp ecx, 47
        je ktcc_LBB60_84
        test ecx, ecx
        je ktcc_LBB60_98
        jmp ktcc_LBB60_89
ktcc_LBB60_83:
        mov rdi, rax
        call cmm_skip_literal
        jmp ktcc_LBB60_79
ktcc_LBB60_84:
        movzx ecx, byte[rax + 1]
        cmp ecx, 42
        je ktcc_LBB60_90
        cmp ecx, 47
        jne ktcc_LBB60_89
ktcc_LBB60_86:
        movzx ecx, cl
        test cl, cl
        je ktcc_LBB60_79
        cmp ecx, 10
        je ktcc_LBB60_79
        mov byte[rax], 32
        mov cl, byte[rax + 1]
        inc rax
        jmp ktcc_LBB60_86
ktcc_LBB60_89:
        inc rax
        jmp ktcc_LBB60_79
ktcc_LBB60_90:
        mov word[rax], 8224
        add rax, 4
ktcc_LBB60_91:
        movzx ecx, byte[rax - 2]
        cmp ecx, 10
        je ktcc_LBB60_96
        cmp ecx, 42
        je ktcc_LBB60_94
        test ecx, ecx
        jne ktcc_LBB60_95
        jmp ktcc_LBB60_399
ktcc_LBB60_94:
        cmp byte[rax - 1], 47
        je ktcc_LBB60_97
ktcc_LBB60_95:
        mov byte[rax - 2], 32
ktcc_LBB60_96:
        inc rax
        jmp ktcc_LBB60_91
ktcc_LBB60_97:
        mov word[rax - 2], 8224
        jmp ktcc_LBB60_79
ktcc_LBB60_98:
        xorps xmm0, xmm0
        movaps dqword[rbp - 96], xmm0
        lea rbx, [rbp - 96]
        mov rdi, rbx
        lea rsi, [cmm_bindings]
        call cmm_put
        mov rdi, rbx
        lea rsi, [ktcc_L_str_79]
        call cmm_put
        mov dword[rbp - 48], 0
        mov qword[rbp - 64], r15
ktcc_LBB60_99:
        mov rdi, r15
        call cmm_skip
        mov r14, rax
        movzx eax, byte[rax]
        cmp eax, 34
        je ktcc_LBB60_126
        cmp eax, 39
        je ktcc_LBB60_126
        test eax, eax
        je ktcc_LBB60_136
        cmp eax, 123
        je ktcc_LBB60_128
        cmp eax, 125
        je ktcc_LBB60_127
        movsx edi, al
        call cmm_letter
        test eax, eax
        je ktcc_LBB60_130
        mov rdi, r14
        call cmm_name_end
        mov r15, rax
        cmp dword[rbp - 48], 0
        jne ktcc_LBB60_99
        mov rdi, r14
        lea rsi, [ktcc_L_str_363]
        call cmm_word
        test eax, eax
        je ktcc_LBB60_110
        mov rdi, r15
        call cmm_skip
        mov rbx, rax
        mov rdi, rax
        call cmm_name_end
        mov r12, rax
        movsx edi, byte[rbx]
        call cmm_letter
        test eax, eax
        je ktcc_LBB60_110
        mov rdi, r12
        call cmm_skip
        cmp byte[rax], 123
        jne ktcc_LBB60_110
        lea r13, [rbp - 96]
        mov rdi, r13
        lea rsi, [ktcc_L_str_364]
        call cmm_put
        sub r12d, ebx
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call cmm_copy
        mov rdi, r13
        lea rsi, [ktcc_L_str_154]
        call cmm_put
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call cmm_copy
        mov rdi, r13
        lea rsi, [ktcc_L_str_365]
        call cmm_put
ktcc_LBB60_110:
        mov rdi, r14
        call cmm_scalar
        test eax, eax
        je ktcc_LBB60_99
        mov rdi, r15
        call cmm_skip
        mov r13, rax
        movsx edi, byte[rax]
        call cmm_letter
        test eax, eax
        je ktcc_LBB60_99
        mov rdi, r13
        call cmm_name_end
        mov rdi, rax
        call cmm_skip
        cmp byte[rax], 40
        jne ktcc_LBB60_99
        mov qword[rbp - 104], rax
        mov rbx, rax
ktcc_LBB60_114:
        inc rbx
        mov rdi, rbx
        call cmm_skip
        mov rbx, rax
        movsx r12d, byte[rax]
        mov edi, r12d
        call cmm_ident
        test eax, eax
        jne ktcc_LBB60_114
        movzx eax, r12b
        cmp eax, 42
        je ktcc_LBB60_114
        cmp eax, 44
        je ktcc_LBB60_114
        cmp eax, 41
        jne ktcc_LBB60_99
        lea rdi, [rbx + 1]
        mov qword[rbp - 72], rdi
ktcc_LBB60_119:
        call cmm_skip
        mov r12, rax
        mov rdi, rax
        call cmm_scalar
        test eax, eax
        jne ktcc_LBB60_121
        mov rdi, r12
        call cmm_object_type
        test rax, rax
        je ktcc_LBB60_131
ktcc_LBB60_121:
        mov rdi, r12
        call cmm_name_end
        mov rdi, rax
        call cmm_skip
        mov r12, rax
        movsx edi, byte[rax]
        call cmm_letter
        test eax, eax
        je ktcc_LBB60_99
        mov rdi, r12
        call cmm_name_end
        mov rdi, rax
        call cmm_skip
        mov rdi, rax
        mov al, byte[rax]
        cmp al, 61
        jne ktcc_LBB60_125
        inc rdi
        call cmm_skip
        mov r12, rax
        movsx edi, byte[rax]
        call cmm_ident
        test eax, eax
        je ktcc_LBB60_99
        mov rdi, r12
        call cmm_name_end
        mov rdi, rax
        call cmm_skip
        mov rdi, rax
        mov al, byte[rax]
ktcc_LBB60_125:
        inc rdi
        cmp al, 59
        jne ktcc_LBB60_99
        jmp ktcc_LBB60_119
ktcc_LBB60_126:
        mov rdi, r14
        call cmm_skip_literal
        mov r15, rax
        jmp ktcc_LBB60_99
ktcc_LBB60_127:
        push -1
        pop rax
        jmp ktcc_LBB60_129
ktcc_LBB60_128:
        push 1
        pop rax
ktcc_LBB60_129:
        add dword[rbp - 48], eax
ktcc_LBB60_130:
        inc r14
        mov r15, r14
        jmp ktcc_LBB60_99
ktcc_LBB60_131:
        cmp byte[r12], 123
        jne ktcc_LBB60_99
        mov rdi, r13
        lea rsi, [ktcc_L_str_366]
        call cmm_word
        test eax, eax
        jne ktcc_LBB60_134
        lea r15, [rbp - 96]
        mov rdi, r15
        mov rsi, r14
        mov rdx, qword[rbp - 104]
        mov rcx, rbx
        call cmm_signature
        mov rdi, r15
        lea rsi, [ktcc_L_str_365]
        call cmm_put
ktcc_LBB60_134:
        mov r15, qword[rbp - 72]
        mov rdi, r15
        call cmm_skip
        cmp r12, rax
        je ktcc_LBB60_99
        mov r15, qword[rbp - 72]
        lea rdi, [r15 + 1]
        not rbx
        add r12, rbx
        mov rsi, r15
        mov rdx, r12
        call memmove
        mov byte[r15], 123
        jmp ktcc_LBB60_99
ktcc_LBB60_136:
        lea rdi, [rbp - 96]
        lea rsi, [ktcc_L_str_339]
        call cmm_put
        mov al, 1
        mov dword[rbp - 48], eax
        mov dword[rbp - 104], 0
        mov dword[rbp - 152], 0
        mov dword[rbp - 72], 0
        mov qword[rbp - 128], 0
ktcc_LBB60_137:
        mov r12, qword[rbp - 64]
ktcc_LBB60_138:
        mov r14, r12
ktcc_LBB60_139:
        xor r13d, r13d
ktcc_LBB60_140:
        lea r15, [r14 + r13]
        movzx ebx, byte[r14 + r13]
        cmp rbx, 39
        ja ktcc_LBB60_146
        mov rax, 4294976000
        bt rax, rbx
        jae ktcc_LBB60_143
        lea rdi, [rbp - 96]
        mov rsi, r15
        push 1
        pop rdx
        call cmm_copy
        inc r13
        jmp ktcc_LBB60_140
ktcc_LBB60_143:
        mov rax, 566935683072
        bt rax, rbx
        jb ktcc_LBB60_155
        cmp rbx, 10
        jne ktcc_LBB60_146
        add r14, r13
        inc r14
        lea rdi, [rbp - 96]
        mov rsi, r15
        push 1
        pop rdx
        call cmm_copy
        mov al, 1
        mov dword[rbp - 48], eax
        jmp ktcc_LBB60_139
ktcc_LBB60_146:
        test ebx, ebx
        je ktcc_LBB60_245
        cmp ebx, 35
        setne al
        mov edx, dword[rbp - 48]
        not dl
        or al, dl
        test al, 1
        jne ktcc_LBB60_169
        lea rbx, [r14 + r13]
        inc rbx
        mov rdi, rbx
        call cmm_space
        mov r14, rax
        mov rdi, rax
        lea rsi, [ktcc_L_str_376]
        call cmm_word
        test eax, eax
        je ktcc_LBB60_154
        add r14, 7
        mov rdi, r14
        call cmm_space
        cmp byte[rax], 34
        jne ktcc_LBB60_154
        mov r14, rax
        mov qword[rbp - 136], rbx
        lea rdi, [rax + 1]
        push 34
        pop rsi
        call strchr
        test rax, rax
        je ktcc_LBB60_416
        mov qword[rbp - 64], rax
        mov r13, rax
        sub r13, r14
        add r14, -2
        add r13, 2
        lea rbx, [ktcc_L_str_378]
        push 3
        pop r12
ktcc_LBB60_152:
        add r14, 3
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r12
        call strncmp
        add r13, -3
        test eax, eax
        je ktcc_LBB60_152
        mov rdi, r14
        lea rsi, [ktcc_L_str_379]
        push 4
        pop rdx
        call strncmp
        test eax, eax
        mov rbx, qword[rbp - 136]
        je ktcc_LBB60_195
ktcc_LBB60_154:
        lea rdi, [rbp - 96]
        mov rsi, r15
        push 1
        pop rdx
        call cmm_copy
        mov dword[rbp - 48], 0
        mov r12, rbx
        jmp ktcc_LBB60_138
ktcc_LBB60_155:
        add r14, r13
        inc r14
        lea rdi, [rbp - 96]
        mov rsi, r15
        push 1
        pop rdx
        call cmm_copy
        lea r12, [ktcc_L_str_375]
ktcc_LBB60_156:
        movzx eax, byte[r14]
        test eax, eax
        je ktcc_LBB60_166
        cmp al, bl
        je ktcc_LBB60_166
        cmp eax, 10
        je ktcc_LBB60_164
        cmp eax, 13
        je ktcc_LBB60_165
        cmp eax, 92
        jne ktcc_LBB60_163
        cmp byte[r14 + 1], 0
        je ktcc_LBB60_163
        lea rdi, [rbp - 96]
        mov rsi, r14
        push 2
        pop rdx
        call cmm_copy
        add r14, 2
        jmp ktcc_LBB60_156
ktcc_LBB60_163:
        lea r15, [r14 + 1]
        lea rdi, [rbp - 96]
        mov rsi, r14
        push 1
        pop rdx
        call cmm_copy
        mov r14, r15
        jmp ktcc_LBB60_156
ktcc_LBB60_164:
        lea rdi, [rbp - 96]
        mov rsi, r12
        call cmm_put
ktcc_LBB60_165:
        inc r14
        jmp ktcc_LBB60_156
ktcc_LBB60_166:
        test eax, eax
        je ktcc_LBB60_406
        lea r12, [r14 + 1]
        lea rdi, [rbp - 96]
        mov rsi, r14
ktcc_LBB60_168:
        push 1
        pop rdx
        call cmm_copy
        mov dword[rbp - 48], 0
        jmp ktcc_LBB60_138
ktcc_LBB60_169:
        movsxd rsi, dword[rbp - 104]
        cmp ebx, 35
        jne ktcc_LBB60_179
        mov qword[rbp - 64], rsi
        movsx edi, byte[r14 + r13 + 1]
        call cmm_letter
        test eax, eax
        je ktcc_LBB60_184
        lea rdi, [r14 + r13]
        inc rdi
        mov qword[rbp - 64], rdi
        call cmm_name_end
        mov rbx, rax
        mov rdi, rax
        call cmm_space
        mov qword[rbp - 136], rax
        mov r15, r14
        not r15
        mov r12, rbx
        lea rax, [rbx + r15]
        sub rax, r13
        mov qword[rbp - 48], rax
        lea rbx, [rbp - 176]
ktcc_LBB60_172:
        mov rbx, qword[rbx]
        test rbx, rbx
        je ktcc_LBB60_244
        mov eax, dword[rbx + 24]
        mov rcx, r12
        sub rcx, rax
        add rcx, r15
        cmp rcx, r13
        jne ktcc_LBB60_172
        mov rdi, qword[rbx + 16]
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 48]
        call memcmp
        test eax, eax
        jne ktcc_LBB60_172
        cmp qword[rbx + 8], 0
        jne ktcc_LBB60_244
        mov rax, qword[rbp - 136]
        movzx eax, byte[rax]
        cmp eax, 46
        je ktcc_LBB60_244
        cmp eax, 91
        je ktcc_LBB60_244
        lea rbx, [rbp - 96]
        mov rdi, rbx
        lea rsi, [ktcc_L_str_348]
        call cmm_put
        not r14d
        add r14d, r12d
        sub r14d, r13d
        mov rdi, rbx
        mov rsi, qword[rbp - 64]
        mov edx, r14d
        call cmm_copy
        mov rdi, rbx
        lea rsi, [ktcc_L_str_78]
        jmp ktcc_LBB60_209
ktcc_LBB60_179:
        cmp bl, 64
        jne ktcc_LBB60_181
        mov qword[rbp - 64], rsi
        lea r12, [r14 + r13]
        inc r12
        movsx edi, byte[r12]
        call cmm_letter
        mov dword[rbp - 48], 0
        jmp ktcc_LBB60_183
ktcc_LBB60_181:
        mov ecx, edx
        cmp ebx, 58
        setne al
        or cl, al
        test cl, 1
        jne ktcc_LBB60_189
        mov qword[rbp - 64], rsi
        lea r12, [r14 + r13]
        inc r12
        movsx edi, byte[r12]
        call cmm_letter
        mov dword[rbp - 48], 0
        push 58
        pop rcx
        mov ebx, ecx
ktcc_LBB60_183:
        test eax, eax
        jne ktcc_LBB60_138
ktcc_LBB60_184:
        mov edi, ebx
        call cmm_letter
        test eax, eax
        je ktcc_LBB60_241
        lea r14, [cmm_translate.types]
        xor ebx, ebx
ktcc_LBB60_186:
        cmp rbx, 4
        je ktcc_LBB60_201
        mov rsi, qword[r14]
        mov rdi, r15
        call cmm_word
        test eax, eax
        jne ktcc_LBB60_202
        inc rbx
        add r14, 16
        jmp ktcc_LBB60_186
ktcc_LBB60_189:
        cmp bl, 40
        je ktcc_LBB60_233
        movzx eax, bl
        cmp eax, 41
        je ktcc_LBB60_215
        cmp eax, 91
        je ktcc_LBB60_228
        cmp eax, 125
        je ktcc_LBB60_225
        cmp eax, 123
        jne ktcc_LBB60_230
        mov rax, qword[rbp - 128]
        inc eax
        jmp ktcc_LBB60_227
ktcc_LBB60_195:
        xor ebx, ebx
ktcc_LBB60_196:
        cmp rbx, 112
        je ktcc_LBB60_404
        lea rax, [cmm_include.supported]
        mov r12, qword[rbx + rax]
        mov rdi, r12
        call strlen
        cmp rax, r13
        jne ktcc_LBB60_199
        mov rdi, r14
        mov rsi, r12
        mov rdx, r13
        call memcmp
        test eax, eax
        je ktcc_LBB60_200
ktcc_LBB60_199:
        add rbx, 8
        jmp ktcc_LBB60_196
ktcc_LBB60_200:
        mov r12, qword[rbp - 64]
        inc r12
        mov dword[rbp - 48], 0
        cmp r15, r12
        mov rbx, qword[rbp - 136]
        jne ktcc_LBB60_138
        jmp ktcc_LBB60_154
ktcc_LBB60_201:
        push 4
        pop rax
        mov ebx, eax
ktcc_LBB60_202:
        cmp dword[rbp - 72], 0
        jne ktcc_LBB60_210
        mov rdi, r15
        lea rsi, [ktcc_L_str_353]
        call cmm_word
        test eax, eax
        jne ktcc_LBB60_207
        mov rdi, r15
        lea rsi, [ktcc_L_str_354]
        call cmm_word
        test eax, eax
        jne ktcc_LBB60_207
        mov rdi, r15
        lea rsi, [ktcc_L_str_355]
        call cmm_word
        test eax, eax
        jne ktcc_LBB60_207
        mov rdi, r15
        lea rsi, [ktcc_L_str_356]
        call cmm_word
        test eax, eax
        je ktcc_LBB60_210
ktcc_LBB60_207:
        mov rdi, r15
        call cmm_name_end
        mov rdi, rax
        call cmm_skip
        cmp byte[rax], 40
        jne ktcc_LBB60_210
        mov eax, dword[rbp - 76]
        inc eax
        mov dword[rbp - 72], eax
        lea rbx, [rbp - 96]
        mov rdi, rbx
        mov rsi, r15
        lea rdx, [rbp - 176]
        mov rcx, qword[rbp - 128]
        lea r8, [rbp - 76]
        call cmm_token
        mov r12, rax
        mov rdi, rbx
        lea rsi, [ktcc_L_str_75]
ktcc_LBB60_209:
        call cmm_put
        mov dword[rbp - 48], 0
        jmp ktcc_LBB60_138
ktcc_LBB60_210:
        cmp ebx, 4
        jne ktcc_LBB60_212
        lea rdi, [rbp - 96]
        mov rsi, r15
        lea rdx, [rbp - 176]
        mov rcx, qword[rbp - 128]
        lea r8, [rbp - 76]
        call cmm_token
        mov r12, rax
        mov dword[rbp - 48], 0
        jmp ktcc_LBB60_138
ktcc_LBB60_212:
        mov ebx, ebx
        shl rbx, 4
        lea rax, [cmm_translate.types]
        mov rdi, qword[rbx + rax]
        call strlen
        add r15, rax
        mov rdi, r15
        call cmm_space
        cmp byte[rax], 91
        jne ktcc_LBB60_419
        mov ecx, dword[rbp - 104]
        cmp ecx, 128
        je ktcc_LBB60_418
        mov r12, rax
        lea rax, [cmm_translate.types]
        add rbx, rax
        inc ecx
        mov dword[rbp - 104], ecx
        mov rax, qword[rbp - 64]
        mov byte[rbp + rax - 336], 1
        lea r14, [rbp - 96]
        mov rdi, r14
        lea rsi, [ktcc_L_str_358]
        call cmm_put
        mov rsi, qword[rbx + 8]
        mov rdi, r14
        call cmm_put
        mov rdi, r14
        lea rsi, [ktcc_L_str_359]
        call cmm_put
        inc r12
        mov dword[rbp - 48], 0
        jmp ktcc_LBB60_138
ktcc_LBB60_215:
        mov ebx, dword[rbp - 76]
        mov ecx, dword[rbp - 72]
        cmp ebx, ecx
        setne al
        test ecx, ecx
        sete cl
        or cl, al
        jne ktcc_LBB60_223
        cmp dword[rbp - 152], 0
        je ktcc_LBB60_218
        lea rdi, [rbp - 96]
        lea rsi, [ktcc_L_str_78]
        call cmm_put
ktcc_LBB60_218:
        lea rdi, [r14 + r13]
        inc rdi
        call cmm_skip
        movzx ecx, byte[rax]
        cmp ecx, 124
        je ktcc_LBB60_220
        cmp ecx, 38
        jne ktcc_LBB60_222
ktcc_LBB60_220:
        cmp byte[rax + 1], cl
        jne ktcc_LBB60_222
        add rax, 2
        mov rdi, rax
        call cmm_skip
        mov dword[rbp - 152], 0
        cmp byte[rax], 40
        je ktcc_LBB60_223
ktcc_LBB60_222:
        lea rdi, [rbp - 96]
        lea rsi, [ktcc_L_str_78]
        call cmm_put
        mov dword[rbp - 152], 0
        mov dword[rbp - 72], 0
ktcc_LBB60_223:
        test ebx, ebx
        je ktcc_LBB60_241
        dec ebx
        mov dword[rbp - 76], ebx
        jmp ktcc_LBB60_241
ktcc_LBB60_225:
        mov rsi, qword[rbp - 128]
        test esi, esi
        je ktcc_LBB60_240
        lea ebx, [rsi - 1]
        lea rdi, [rbp - 176]
        call cmm_pop_objects
        mov eax, ebx
ktcc_LBB60_227:
        mov qword[rbp - 128], rax
        jmp ktcc_LBB60_241
ktcc_LBB60_228:
        mov eax, dword[rbp - 104]
        cmp eax, 128
        je ktcc_LBB60_418
        inc eax
        mov dword[rbp - 104], eax
        mov byte[rbp + rsi - 336], 0
        jmp ktcc_LBB60_241
ktcc_LBB60_230:
        cmp bl, 93
        sete al
        mov edx, dword[rbp - 104]
        test edx, edx
        setne cl
        and cl, al
        cmp cl, 1
        jne ktcc_LBB60_239
        dec edx
        mov dword[rbp - 104], edx
        movsxd rax, edx
        cmp byte[rbp + rax - 336], 0
        je ktcc_LBB60_242
        lea rdi, [rbp - 96]
        lea rsi, [ktcc_L_str_352]
        call cmm_put
        jmp ktcc_LBB60_243
ktcc_LBB60_233:
        inc dword[rbp - 76]
        lea r12, [r14 + r13]
        inc r12
        lea rdi, [rbp - 96]
        mov rsi, r15
        push 1
        pop rdx
        call cmm_copy
        mov dword[rbp - 48], 0
        mov eax, dword[rbp - 72]
        cmp dword[rbp - 76], eax
        jne ktcc_LBB60_138
        mov rdi, r12
        call cmm_skip
        mov dword[rbp - 48], 0
        cmp byte[rax], 33
        jne ktcc_LBB60_138
        inc rax
        mov rdi, rax
        call cmm_skip
        mov rbx, rax
        mov rdi, rax
        call cmm_name_end
        mov rdi, rax
        call cmm_skip
        mov r14, rax
        movsx edi, byte[rbx]
        call cmm_letter
        mov dword[rbp - 48], 0
        test eax, eax
        je ktcc_LBB60_138
        mov dword[rbp - 48], 0
        cmp byte[r14], 61
        jne ktcc_LBB60_138
        mov dword[rbp - 48], 0
        cmp byte[r14 + 1], 61
        je ktcc_LBB60_138
        lea rdi, [rbp - 96]
        lea rsi, [ktcc_L_str_350]
        call cmm_put
        mov dword[rbp - 48], 0
        push 1
        pop rax
        mov dword[rbp - 152], eax
        mov r12, rbx
        jmp ktcc_LBB60_138
ktcc_LBB60_239:
        mov qword[rbp - 64], rsi
        movsx ebx, bl
        jmp ktcc_LBB60_184
ktcc_LBB60_240:
        mov qword[rbp - 128], 0
ktcc_LBB60_241:
        lea r12, [r14 + r13]
        inc r12
        lea rdi, [rbp - 96]
        mov rsi, r15
        jmp ktcc_LBB60_168
ktcc_LBB60_242:
        lea rdi, [rbp - 96]
        mov rsi, r15
        push 1
        pop rdx
        call cmm_copy
ktcc_LBB60_243:
        lea r12, [r14 + r13]
        inc r12
        mov dword[rbp - 48], 0
        jmp ktcc_LBB60_138
ktcc_LBB60_244:
        lea rdi, [rbp - 96]
        lea rsi, [ktcc_L_str_349]
        call cmm_put
        mov dword[rbp - 48], 0
        jmp ktcc_LBB60_137
ktcc_LBB60_245:
        lea rdi, [rbp - 176]
        xor esi, esi
        call cmm_pop_objects
        lea rdi, [rbp - 96]
        lea rsi, [ktcc_L_str_360]
        call cmm_put
        mov rbx, qword[rbp - 96]
        mov rdi, qword[rbp - 208]
        call free
        mov r15, qword[rbp - 56]
        mov rdi, r15
        mov rsi, rbx
        call tcc_compile_string
        mov r14d, eax
        mov rdi, rbx
        call free
        test r14d, r14d
        jne ktcc_LBB60_398
        jmp ktcc_LBB60_249
ktcc_LBB60_246:
        mov rdi, r15
        mov rsi, rbx
        call tcc_open
        test eax, eax
        js ktcc_LBB60_410
        mov rdi, r15
        call tcc_compile
        test eax, eax
        jne ktcc_LBB60_398
        call tcc_close
ktcc_LBB60_249:
        mov rax, qword[rbp - 160]
        inc rax
        jmp ktcc_LBB60_68
ktcc_LBB60_250:
        lea rsi, [runtime_source]
        mov rdi, r15
        call tcc_compile_string
        test eax, eax
        jne ktcc_LBB60_398
        mov r14, 4299161600
        mov rdi, qword[symtab_section]
        lea rsi, [r14 + 104]
        lea rax, [ktcc_L_str_433]
        mov qword[rsp], rax
        push 18
        pop rbx
        xor edx, edx
        mov ecx, ebx
        xor r8d, r8d
        mov r9d, 65521
        call add_elf_sym
        mov rdi, qword[symtab_section]
        lea rsi, [r14 + 118]
        lea rax, [ktcc_L_str_434]
        mov qword[rsp], rax
        xor edx, edx
        mov ecx, ebx
        xor r8d, r8d
        mov r9d, 65521
        call add_elf_sym
        mov rdi, qword[symtab_section]
        lea rsi, [r14 + 144]
        lea rax, [ktcc_L_str_435]
        mov qword[rsp], rax
        xor edx, edx
        mov ecx, ebx
        xor r8d, r8d
        mov r9d, 65521
        call add_elf_sym
        mov rax, qword[symtab_section]
        mov rdx, qword[rax + 8]
        mov rsi, qword[bss_section]
        mov r8, rdx
ktcc_LBB60_252:
        mov rcx, qword[rax]
        lea r9, [rdx + rcx]
        add r8, 24
ktcc_LBB60_253:
        cmp r8, r9
        jae ktcc_LBB60_256
        lea rdi, [r8 + 24]
        cmp word[r8 + 6], -14
        mov r8, rdi
        jne ktcc_LBB60_253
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
        jmp ktcc_LBB60_252
ktcc_LBB60_256:
        mov rsi, rdx
ktcc_LBB60_257:
        add rcx, rdx
        mov rdx, rsi
ktcc_LBB60_258:
        lea rsi, [rdx + 24]
        cmp rsi, rcx
        jae ktcc_LBB60_261
        cmp word[rdx + 30], 0
        mov rdx, rsi
        je ktcc_LBB60_258
        mov byte[rsi + 5], 2
        mov rcx, qword[rax]
        mov rdx, qword[rax + 8]
        jmp ktcc_LBB60_257
ktcc_LBB60_261:
        push 1
        pop rbx
ktcc_LBB60_262:
        movsxd r11, dword[r15 + 2984]
        cmp rbx, r11
        jge ktcc_LBB60_308
        mov rax, qword[r15 + 2976]
        mov r13, qword[rax + 8*rbx]
        cmp dword[r13 + 32], 4
        jne ktcc_LBB60_265
        mov rax, qword[r13 + 88]
        cmp rax, qword[symtab_section]
        je ktcc_LBB60_266
ktcc_LBB60_265:
        inc rbx
        jmp ktcc_LBB60_262
ktcc_LBB60_266:
        mov rax, qword[r13 + 8]
        mov rdx, rax
        mov qword[rbp - 128], rbx
        mov qword[rbp - 72], r13
ktcc_LBB60_267:
        add rax, qword[r13]
        cmp rdx, rax
        jae ktcc_LBB60_265
        mov r14, qword[rdx + 8]
        cmp r14d, 42
        ja ktcc_LBB60_307
        mov r15d, r14d
        mov rax, 6597073961496
        bt rax, r15
        jae ktcc_LBB60_307
        mov rax, qword[symtab_section]
        mov r12, r14
        sar r12, 32
        imul rcx, r12, 24
        mov rax, qword[rax + 8]
        add rax, rcx
        cmp r14d, 4
        jne ktcc_LBB60_273
        test byte[rax + 5], 3
        je ktcc_LBB60_273
        mov rax, -4294967296
        and r14, rax
        or r14, 2
        mov qword[rdx + 8], r14
        jmp ktcc_LBB60_307
ktcc_LBB60_273:
        mov qword[rbp - 64], rcx
        mov rcx, qword[rbp - 56]
        cmp qword[rcx + 3008], 0
        mov qword[rbp - 48], rdx
        jne ktcc_LBB60_275
        mov rdi, qword[rbp - 56]
        call build_got
        mov rdx, qword[rbp - 48]
        mov rax, qword[symtab_section]
        mov rax, qword[rax + 8]
        add rax, qword[rbp - 64]
ktcc_LBB60_275:
        cmp r14d, 42
        ja ktcc_LBB60_307
        mov rcx, 6597069767192
        bt rcx, r15
        jae ktcc_LBB60_307
        cmp r14d, 4
        sete byte[rbp - 160]
        mov rcx, qword[rax + 16]
        mov qword[rbp - 168], rcx
        movzx eax, byte[rax + 4]
        mov dword[rbp - 104], eax
        mov rdi, qword[rbp - 56]
        cmp qword[rdi + 3008], 0
        jne ktcc_LBB60_279
        call build_got
        mov rdx, qword[rbp - 48]
ktcc_LBB60_279:
        mov r15, r14
        shr r15, 32
        cmp r14d, 4
        jne ktcc_LBB60_285
        mov r13, qword[rbp - 56]
        cmp qword[r13 + 3016], 0
        jne ktcc_LBB60_282
        mov rdi, r13
        lea rsi, [ktcc_L_str_448]
        push 1
        pop rdx
        push 6
        pop rcx
        call new_section
        mov rdx, qword[rbp - 48]
        mov qword[r13 + 3016], rax
        mov dword[rax + 48], 4
ktcc_LBB60_282:
        cmp dword[r13 + 3032], r15d
        jle ktcc_LBB60_288
        mov rax, qword[r13 + 3024]
        shl r12, 4
        mov rcx, qword[rax + r12 + 8]
        test rcx, rcx
        mov r13, qword[rbp - 72]
        jne ktcc_LBB60_306
        add r12, rax
        jmp ktcc_LBB60_292
ktcc_LBB60_285:
        mov rax, qword[rbp - 56]
        cmp dword[rax + 3032], r15d
        jle ktcc_LBB60_288
        mov rax, qword[rax + 3024]
        shl r12, 4
        cmp qword[rax + r12], 0
        mov r13, qword[rbp - 72]
        jne ktcc_LBB60_307
        add r12, rax
        jmp ktcc_LBB60_291
ktcc_LBB60_288:
        push 1
        pop rax
ktcc_LBB60_289:
        mov r13d, eax
        lea eax, [2*r13]
        cmp r13d, r15d
        jle ktcc_LBB60_289
        mov rbx, qword[rbp - 56]
        mov rdi, qword[rbx + 3024]
        movsxd rsi, r13d
        shl rsi, 4
        call tcc_realloc
        mov qword[rbx + 3024], rax
        movsxd rdi, dword[rbx + 3032]
        mov ecx, r13d
        sub ecx, edi
        shl rdi, 4
        add rdi, rax
        movsxd rdx, ecx
        shl rdx, 4
        xor esi, esi
        call memset
        shl r12, 4
        add r12, qword[rbx + 3024]
        mov dword[rbx + 3032], r13d
        cmp r14d, 4
        mov r13, qword[rbp - 72]
        je ktcc_LBB60_292
ktcc_LBB60_291:
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 3008]
        mov rax, qword[rax]
        mov qword[r12], rax
ktcc_LBB60_292:
        mov rax, qword[symtab_section]
        mov rcx, qword[rax + 8]
        mov rax, qword[rax + 88]
        mov rdx, qword[rbp - 64]
        lea r8, [rcx + rdx]
        mov r10d, dword[rcx + rdx]
        add r10, qword[rax + 8]
        mov rsi, qword[rcx + rdx + 8]
        cmp r14d, 4
        jne ktcc_LBB60_297
        mov rbx, qword[rbp - 56]
        mov rdi, qword[rbx + 3016]
        cmp qword[rdi], 0
        mov qword[rbp - 152], r10
        mov qword[rbp - 144], r8
        mov qword[rbp - 136], rsi
        mov qword[rbp - 64], rdi
        jne ktcc_LBB60_295
        mov rdi, qword[rbp - 64]
        push 16
        pop rsi
        call section_ptr_add
        mov rdi, qword[rbp - 64]
        mov rcx, 2737907098465089023
        mov qword[rax], rcx
        mov dword[rax + 8], 16
ktcc_LBB60_295:
        mov rax, qword[rbx + 3008]
        mov rax, qword[rax + 96]
        test rax, rax
        je ktcc_LBB60_298
        mov rax, qword[rax]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov rbx, rax
        jmp ktcc_LBB60_299
ktcc_LBB60_297:
        xor eax, eax
        mov cl, byte[rbp - 160]
        jmp ktcc_LBB60_301
ktcc_LBB60_298:
        xor ebx, ebx
ktcc_LBB60_299:
        mov rax, qword[rdi]
        mov qword[r12 + 8], rax
        mov rdi, qword[rbp - 64]
        push 16
        pop rsi
        call section_ptr_add
        mov rdi, qword[rbp - 64]
        mov word[rax], 9727
        mov rcx, qword[rbp - 56]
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
        mov r8, qword[rbp - 144]
        cmp word[r8 + 6], 0
        mov eax, 0
        mov cl, byte[rbp - 160]
        mov r10, qword[rbp - 152]
        mov rsi, qword[rbp - 136]
        jne ktcc_LBB60_301
        mov rsi, qword[rdi]
        add rsi, -16
ktcc_LBB60_301:
        mov al, cl
        or eax, 6
        mov rbx, qword[rbp - 56]
        mov rdi, qword[rbx + 3056]
        test rdi, rdi
        je ktcc_LBB60_303
        movzx r9d, word[r8 + 6]
        mov qword[rsp], r10
        mov rdx, qword[rbp - 168]
        mov ecx, dword[rbp - 104]
        xor r8d, r8d
        mov r15d, eax
        call put_elf_sym
        mov rsi, qword[rbx + 3008]
        mov rdi, qword[rbx + 3056]
        mov rdx, qword[rsi]
        mov ecx, r15d
        mov r8d, eax
        jmp ktcc_LBB60_304
ktcc_LBB60_303:
        mov rdi, qword[symtab_section]
        mov rsi, qword[rbx + 3008]
        mov rdx, qword[rsi]
        mov ecx, eax
        mov r8d, r15d
ktcc_LBB60_304:
        call put_elf_reloc
        mov rdi, qword[rbx + 3008]
        push 8
        pop rsi
        call section_ptr_add
        and dword[rax], 0
        cmp r14d, 4
        mov rbx, qword[rbp - 128]
        mov rdx, qword[rbp - 48]
        jne ktcc_LBB60_307
        mov rcx, qword[r12 + 8]
ktcc_LBB60_306:
        add qword[rdx + 16], rcx
ktcc_LBB60_307:
        add rdx, 24
        mov rax, qword[r13 + 8]
        mov r15, qword[rbp - 56]
        jmp ktcc_LBB60_267
ktcc_LBB60_308:
        xor r8d, r8d
        mov ebx, 160
        mov rax, 4299161600
        add rax, 2097152
        push 1
        pop rcx
        push 16
        pop rdx
        xor edi, edi
        mov qword[rbp - 48], 0
        push 2
        pop r12
ktcc_LBB60_309:
        cmp edi, 3
        je ktcc_LBB60_324
        test edi, edi
        mov r9, rax
        mov rsi, 4299161600
        cmove r9, rsi
        mov r10, rcx
ktcc_LBB60_311:
        movsxd rsi, r11d
        cmp r10, rsi
        jge ktcc_LBB60_323
        mov rsi, qword[r15 + 2976]
        mov rsi, qword[rsi + 8*r10]
        mov r14d, dword[rsi + 36]
        test r14b, 2
        jne ktcc_LBB60_314
        mov r14, r8
        jmp ktcc_LBB60_322
ktcc_LBB60_314:
        mov r15d, r14d
        and r15d, 1
        cmp dword[rsi + 32], 8
        cmove r15d, r12d
        cmp r15d, edi
        jne ktcc_LBB60_321
        not r14d
        test r14b, 5
        je ktcc_LBB60_403
        mov r14d, dword[rsi + 44]
        cmp r14d, 17
        mov r11d, edx
        cmovae r11d, r14d
        cmp r14d, 2097152
        mov r15, qword[rbp - 56]
        ja ktcc_LBB60_401
        movsxd r11, r11d
        lea r14, [r11 + 4194303]
        test r14, r11
        jne ktcc_LBB60_401
        test edi, edi
        mov r14, r8
        cmove r14, rbx
        add r14, r11
        dec r14
        neg r11
        and r11, r14
        mov r14, qword[rsi]
        add r14, r11
        test edi, edi
        cmove rbx, r14
        cmove r14, r8
        add r11, r9
        mov qword[rsi + 64], r11
        cmp rbx, 2097152
        ja ktcc_LBB60_402
        cmp r14, 2027520
        ja ktcc_LBB60_402
        mov r11d, dword[r15 + 2984]
        jmp ktcc_LBB60_322
ktcc_LBB60_321:
        mov r14, r8
        mov r15, qword[rbp - 56]
ktcc_LBB60_322:
        inc r10
        mov r8, r14
        jmp ktcc_LBB60_311
ktcc_LBB60_323:
        cmp edi, 1
        mov rsi, qword[rbp - 48]
        cmove rsi, r8
        mov qword[rbp - 48], rsi
        inc edi
        jmp ktcc_LBB60_309
ktcc_LBB60_324:
        add rbx, 15
        mov rcx, rbx
        and rcx, -16
        mov rax, qword[rbp - 48]
        mov qword[rbp - 64], rcx
        add rax, rcx
        mov qword[rbp - 72], rax
        cmp rax, 2097152
        ja ktcc_LBB60_422
        mov r12, qword[symtab_section]
        mov r15, qword[r12 + 8]
        lea r14, [r15 + 24]
ktcc_LBB60_326:
        mov rax, qword[r12]
        add rax, r15
        cmp r14, rax
        jae ktcc_LBB60_338
        movzx eax, word[r14 + 6]
        test rax, rax
        je ktcc_LBB60_330
        cmp ax, -257
        ja ktcc_LBB60_337
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rcx + 2976]
        mov rax, qword[rcx + 8*rax]
        mov rax, qword[rax + 64]
        add qword[r14 + 8], rax
        jmp ktcc_LBB60_337
ktcc_LBB60_330:
        mov rax, qword[strtab_section]
        mov r13d, dword[r14]
        add r13, qword[rax + 8]
        mov rax, qword[rbp - 56]
        mov r15, qword[rax + 3056]
        test r15, r15
        je ktcc_LBB60_333
        mov rdi, r15
        mov rsi, r13
        call find_elf_sym
        test eax, eax
        je ktcc_LBB60_333
        mov rcx, qword[r15 + 8]
        cdqe
        imul rax, rax, 24
        mov rax, qword[rcx + rax + 8]
        mov qword[r14 + 8], rax
        jmp ktcc_LBB60_337
ktcc_LBB60_333:
        mov rdi, r13
        lea rsi, [ktcc_L_str_449]
        call strcmp
        test eax, eax
        je ktcc_LBB60_337
        mov al, byte[r14 + 4]
        and al, -16
        cmp al, 32
        jne ktcc_LBB60_336
        and qword[r14 + 8], 0
        jmp ktcc_LBB60_337
ktcc_LBB60_336:
        lea rdi, [ktcc_L_str_450]
        mov rsi, r13
        xor eax, eax
        call tcc_error_noabort
        mov r12, qword[symtab_section]
ktcc_LBB60_337:
        mov r15, qword[r12 + 8]
        add r14, 24
        jmp ktcc_LBB60_326
ktcc_LBB60_338:
        mov rax, qword[rbp - 56]
        cmp dword[rax + 264], 0
        jne ktcc_LBB60_421
        lea rsi, [ktcc_L_str_440]
        mov rdi, r12
        call find_elf_sym
        test eax, eax
        mov r12, 4299161600
        je ktcc_LBB60_420
        cdqe
        imul rax, rax, 24
        mov rcx, qword[r15 + rax + 8]
        lea rdx, [r12 - 1]
        cmp rcx, rdx
        jbe ktcc_LBB60_420
        mov rdx, qword[rbp - 64]
        add rdx, r12
        cmp rcx, rdx
        jae ktcc_LBB60_420
        lea r14, [r15 + rax]
        add r14, 8
        mov rdi, qword[rbp - 72]
        call tcc_mallocz
        mov r15, rax
        call startup_template
        mov edx, 160
        mov rdi, r15
        mov rsi, rax
        call memcpy
        lea rdi, [r15 + 24]
        mov rsi, qword[r14]
        call write64le
        mov rdx, qword[rbp - 64]
        mov rsi, r15
        mov byte[r15 + 32], dl
        mov byte[rsi + 33], bh
        mov eax, ebx
        shr eax, 16
        mov byte[r15 + 34], al
        shr ebx, 24
        mov byte[r15 + 35], bl
        mov rcx, qword[rbp - 48]
        mov byte[r15 + 36], cl
        mov byte[rsi + 37], ch
        mov eax, ecx
        shr eax, 16
        mov byte[r15 + 38], al
        shr ecx, 24
        mov qword[rbp - 48], r15
        mov byte[r15 + 39], cl
        mov rax, -4294967296
        lea rcx, [rax + rdx]
        add rcx, -6291456
        mov qword[rbp - 168], rcx
        push 1
        pop r14
        add r12, 2097151
        add rax, -4194304
        mov qword[rbp - 104], rax
        mov rcx, qword[rbp - 56]
        mov qword[rbp - 160], r12
ktcc_LBB60_343:
        movsxd rax, dword[rcx + 2984]
        cmp r14, rax
        jge ktcc_LBB60_383
        mov rax, qword[rcx + 2976]
        mov rbx, qword[rax + 8*r14]
        test byte[rbx + 36], 2
        je ktcc_LBB60_382
        cmp dword[rbx + 32], 8
        je ktcc_LBB60_382
        cmp qword[rbx], 0
        je ktcc_LBB60_382
        mov r15, qword[rbx + 96]
        test r15, r15
        je ktcc_LBB60_381
        mov qword[rbp - 64], r14
        mov rax, qword[r15 + 8]
        mov r14, rax
        mov r12, rax
ktcc_LBB60_349:
        add rax, qword[r15]
        cmp r12, rax
        jae ktcc_LBB60_379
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
        ja ktcc_LBB60_358
        mov r11d, r9d
        mov r13, 6597069767168
        bt r13, r11
        jb ktcc_LBB60_355
        mov r13d, 3072
        bt r13, r11
        jae ktcc_LBB60_356
        mov rax, qword[rbp - 56]
        cmp dword[rax + 56], 3
        jne ktcc_LBB60_373
        mov qword[r14 + 8], 8
        movsxd rax, dword[rdi]
        add rax, rsi
        mov qword[r14 + 16], rax
        add r14, 24
        jmp ktcc_LBB60_373
ktcc_LBB60_355:
        mov eax, dword[rdi]
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rsi + 3008]
        mov rsi, qword[rsi + 3024]
        mov edx, dword[rdx + 64]
        sub edx, r8d
        shl rcx, 4
        add edx, dword[rsi + rcx]
        add eax, edx
        add eax, -4
        mov dword[rdi], eax
        jmp ktcc_LBB60_378
ktcc_LBB60_356:
        cmp r11, 22
        jne ktcc_LBB60_358
        add esi, dword[rdi]
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 3008]
        sub esi, dword[rax + 64]
        mov dword[rdi], esi
        jmp ktcc_LBB60_378
ktcc_LBB60_358:
        lea r11d, [r9 - 6]
        cmp r11d, 2
        jb ktcc_LBB60_366
        cmp r9d, 4
        je ktcc_LBB60_367
        cmp r9d, 2
        je ktcc_LBB60_368
        cmp r9d, 3
        je ktcc_LBB60_374
        cmp r9d, 1
        jne ktcc_LBB60_378
        mov rax, qword[rbp - 56]
        cmp dword[rax + 56], 3
        jne ktcc_LBB60_376
        mov rax, qword[rax + 3040]
        movsxd rax, dword[rax + 4*rcx]
        mov qword[r14], rdx
        test rax, rax
        je ktcc_LBB60_375
        shl rax, 32
        inc rax
        mov qword[r14 + 8], rax
        mov rax, qword[r12 + 16]
        jmp ktcc_LBB60_371
ktcc_LBB60_366:
        mov rsi, rax
        jmp ktcc_LBB60_377
ktcc_LBB60_367:
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 3016]
        add r10, qword[rax + 64]
        mov rsi, r10
        jmp ktcc_LBB60_372
ktcc_LBB60_368:
        mov rax, qword[rbp - 56]
        cmp dword[rax + 56], 3
        jne ktcc_LBB60_372
        mov rax, qword[rax + 3040]
        movsxd rax, dword[rax + 4*rcx]
        test rax, rax
        je ktcc_LBB60_372
        mov qword[r14], rdx
        shl rax, 32
        or rax, 2
        mov qword[r14 + 8], rax
        movsxd rax, dword[rdi]
ktcc_LBB60_371:
        mov qword[r14 + 16], rax
        add r14, 24
        jmp ktcc_LBB60_378
ktcc_LBB60_372:
        sub rsi, r8
        lea rax, [rsi - 2147483648]
        mov rcx, -4294967296
        cmp rax, rcx
        jb ktcc_LBB60_415
ktcc_LBB60_373:
        add dword[rdi], esi
        jmp ktcc_LBB60_378
ktcc_LBB60_374:
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 3024]
        shl rcx, 4
        mov eax, dword[rax + rcx]
        add dword[rdi], eax
        jmp ktcc_LBB60_378
ktcc_LBB60_375:
        mov qword[r14 + 8], 8
        mov rax, qword[rdi]
        add rax, rsi
        mov qword[r14 + 16], rax
        add r14, 24
ktcc_LBB60_376:
        add rsi, qword[rdi]
ktcc_LBB60_377:
        call write64le
ktcc_LBB60_378:
        add r12, 24
        mov rax, qword[r15 + 8]
        jmp ktcc_LBB60_349
ktcc_LBB60_379:
        test byte[r15 + 36], 2
        mov r14, qword[rbp - 64]
        je ktcc_LBB60_381
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 3056]
        mov qword[r15 + 88], rax
ktcc_LBB60_381:
        mov rdi, qword[rbx + 64]
        mov r12, qword[rbp - 160]
        cmp rdi, r12
        mov rax, qword[rbp - 104]
        cmova rax, qword[rbp - 168]
        add rdi, qword[rbp - 48]
        add rdi, rax
        mov rdx, qword[rbx]
        mov rsi, qword[rbx + 8]
        call memcpy
        mov rcx, qword[rbp - 56]
ktcc_LBB60_382:
        inc r14
        jmp ktcc_LBB60_343
ktcc_LBB60_383:
        cmp dword[rcx + 264], 0
        jne ktcc_LBB60_421
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, qword[rbp - 120]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne ktcc_LBB60_389
        push 11
        pop r14
        push 7
        pop r12
        mov rax, qword[rbp - 72]
        mov r13d, eax
ktcc_LBB60_386:
        test r13d, r13d
        je ktcc_LBB60_390
        mov eax, 16384
        cmp r13d, eax
        mov r15d, 16384
        cmovb r15d, r13d
        mov rdi, r14
        mov rsi, r12
        mov rbx, qword[rbp - 48]
        mov rdx, rbx
        mov rcx, r15
        xor r8d, r8d
        call native_call
        sub r13d, r15d
        add rbx, r15
        mov qword[rbp - 48], rbx
        test rax, rax
        je ktcc_LBB60_386
ktcc_LBB60_388:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
ktcc_LBB60_389:
        lea rdi, [ktcc_L_str_442]
        mov rsi, qword[rbp - 120]
        jmp ktcc_LBB60_414
ktcc_LBB60_390:
        mov qword[rbp - 144], 0
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne ktcc_LBB60_388
        cmp dword[rbp - 108], 0
        lea rax, [ktcc_L_str_445]
        lea rsi, [ktcc_L_str_444]
        cmove rsi, rax
        lea rdi, [ktcc_L_str_443]
        mov rdx, qword[rbp - 120]
        mov rcx, qword[rbp - 72]
        xor eax, eax
        call printf
        jmp ktcc_LBB60_398
ktcc_LBB60_392:
        lea rsi, [ktcc_L_str_27]
        mov rdi, r14
        call strcmp
        test eax, eax
        je ktcc_LBB60_394
        lea rsi, [ktcc_L_str_28]
        mov rdi, r14
        call strcmp
        test eax, eax
        jne ktcc_LBB60_423
ktcc_LBB60_394:
        cmp dword[rbp - 108], 0
        je ktcc_LBB60_396
        lea rdi, [ktcc_L_str_30]
        jmp ktcc_LBB60_397
ktcc_LBB60_396:
        lea rdi, [ktcc_L_str_31]
ktcc_LBB60_397:
        mov qword[rbp - 144], 0
        xor eax, eax
        call printf
ktcc_LBB60_398:
        mov rax, qword[rbp - 144]
        add rsp, 4920
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB60_399:
        lea rdi, [ktcc_L_str_361]
ktcc_LBB60_408:
        xor eax, eax
        call tcc_error
ktcc_LBB60_400:
        lea rdi, [ktcc_L_str_337]
        jmp ktcc_LBB60_408
ktcc_LBB60_401:
        lea rdi, [ktcc_L_str_437]
        jmp ktcc_LBB60_408
ktcc_LBB60_402:
        lea rdi, [ktcc_L_str_438]
        jmp ktcc_LBB60_408
ktcc_LBB60_403:
        add rsi, 120
        lea rdi, [ktcc_L_str_436]
        jmp ktcc_LBB60_414
ktcc_LBB60_404:
        lea rdi, [ktcc_L_str_394]
        jmp ktcc_LBB60_408
ktcc_LBB60_405:
        lea rdi, [ktcc_L_str_338]
        jmp ktcc_LBB60_408
ktcc_LBB60_406:
        lea rdi, [ktcc_L_str_362]
        jmp ktcc_LBB60_408
ktcc_LBB60_407:
        lea rdi, [ktcc_L_str_19]
        jmp ktcc_LBB60_408
ktcc_LBB60_409:
        lea rdi, [ktcc_L_str_35]
        jmp ktcc_LBB60_408
ktcc_LBB60_410:
        lea rdi, [ktcc_L_str_36]
        mov rsi, rbx
        jmp ktcc_LBB60_414
ktcc_LBB60_411:
        lea rdi, [ktcc_L_str_20]
        jmp ktcc_LBB60_408
ktcc_LBB60_412:
        lea rdi, [ktcc_L_str_22]
ktcc_LBB60_413:
        mov rsi, r14
ktcc_LBB60_414:
        xor eax, eax
        call tcc_error
ktcc_LBB60_415:
        lea rdi, [ktcc_L_str_451]
        jmp ktcc_LBB60_408
ktcc_LBB60_416:
        lea rdi, [ktcc_L_str_377]
        jmp ktcc_LBB60_408
ktcc_LBB60_417:
        lea rdi, [ktcc_L_str_33]
        jmp ktcc_LBB60_408
ktcc_LBB60_418:
        lea rdi, [ktcc_L_str_351]
        jmp ktcc_LBB60_408
ktcc_LBB60_419:
        lea rdi, [ktcc_L_str_357]
        jmp ktcc_LBB60_408
ktcc_LBB60_420:
        lea rdi, [ktcc_L_str_441]
        jmp ktcc_LBB60_408
ktcc_LBB60_421:
        push 1
        pop rdi
        call kexit
ktcc_LBB60_422:
        lea rdi, [ktcc_L_str_439]
        jmp ktcc_LBB60_408
ktcc_LBB60_423:
        lea rdi, [ktcc_L_str_29]
        jmp ktcc_LBB60_413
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
        lea rsi, [ktcc_L_str_332]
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
        lea rdi, [ktcc_L_str_333]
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
        lea rdi, [ktcc_L_str_335]
        jmp ktcc_LBB65_32
ktcc_LBB65_31:
        lea rdi, [ktcc_L_str_334]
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
        lea rsi, [ktcc_L_str_426]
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
        lea r14, [ktcc_L_str_427]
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
        lea rax, [ktcc_L_str_429]
        lea rsi, [ktcc_L_str_430]
        cmovs rsi, rax
        mov rdx, qword[rbx + 568]
        sub rdx, rbx
        add rdx, -312
        shr rdx, 3
        lea rdi, [ktcc_L_str_428]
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
        lea rdx, [ktcc_L_str_55]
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
        lea rdi, [ktcc_L_str_431]
        call expect
tcc_compile_string:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call strlen
        mov r15, rax
        lea rsi, [ktcc_L_str_432]
        mov rdi, r14
        mov edx, r15d
        call tcc_open_bf
        mov edi, 1088
        add rdi, qword[kt_file]
        movsxd rdx, r15d
        mov rsi, rbx
        call memcpy
        mov rdi, r14
        call tcc_compile
        mov ebx, eax
        call tcc_close
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cstr_wccat:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, edi
        mov ebx, dword[tokcstr]
        add ebx, 4
        cmp ebx, dword[tokcstr+16]
        jle ktcc_LBB69_2
        lea rdi, [tokcstr]
        mov esi, ebx
        call cstr_realloc
ktcc_LBB69_2:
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
ktcc_LBB70_1:
        mov r14d, eax
        lea eax, [r14 + r14]
        cmp r14d, esi
        jl ktcc_LBB70_1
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
ktcc_LBB71_1:
        mov r13, rax
        mov rcx, qword[rax + 16]
        cmp rcx, rbx
        jbe ktcc_LBB71_3
        xor eax, eax
        jmp ktcc_LBB71_4
ktcc_LBB71_3:
        mov rax, qword[r13 + 8]
        add rax, rcx
        cmp rbx, rax
        setb al
ktcc_LBB71_4:
        test rbx, rbx
        je ktcc_LBB71_6
        test al, al
        je ktcc_LBB71_17
ktcc_LBB71_6:
        cmp r14, qword[r13]
        jbe ktcc_LBB71_7
ktcc_LBB71_17:
        test al, al
        jne ktcc_LBB71_18
        mov rax, qword[r13 + 40]
        test rax, rax
        jne ktcc_LBB71_1
        jmp ktcc_LBB71_21
ktcc_LBB71_7:
        mov rdx, qword[r13 + 24]
        lea rsi, [rdx + r12]
        add rsi, 8
        add rcx, qword[r13 + 8]
        cmp rsi, rcx
        jb ktcc_LBB71_8
        test al, al
        jne ktcc_LBB71_13
        mov rax, qword[r13 + 40]
        test rax, rax
        jne ktcc_LBB71_1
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
        jmp ktcc_LBB71_1
ktcc_LBB71_18:
        dec qword[r13 + 32]
        mov rdi, r14
        call tcc_malloc
        jmp ktcc_LBB71_19
ktcc_LBB71_21:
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
ktcc_LBB71_8:
        mov qword[rdx], r12
        mov r14, qword[r13 + 24]
        lea rcx, [r14 + r12]
        add rcx, 8
        add r14, 8
        mov qword[r13 + 24], rcx
        test al, al
        je ktcc_LBB71_11
        mov rdx, qword[rbx - 8]
        mov rdi, r14
        jmp ktcc_LBB71_10
ktcc_LBB71_13:
        dec qword[r13 + 32]
        mov rdi, qword[rbp - 48]
        xor esi, esi
        mov rdx, r14
        call tal_realloc_impl
ktcc_LBB71_19:
        mov r14, rax
        mov rdx, qword[rbx - 8]
        mov rdi, rax
ktcc_LBB71_10:
        mov rsi, rbx
        call memcpy
ktcc_LBB71_12:
        mov rax, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB71_11:
        inc qword[r13 + 32]
        jmp ktcc_LBB71_12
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
        je ktcc_LBB72_2
        mov qword[rbx], r14
ktcc_LBB72_2:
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
        je ktcc_LBB73_2
        add rsp, 8
        pop rbx
        pop rbp
        ret
ktcc_LBB73_2:
        lea rdi, [ktcc_L_str_39]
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
        ja ktcc_LBB75_3
        mov rcx, 288230376151711777
        bt rcx, rax
        jae ktcc_LBB75_3
        push 92
        pop rsi
        mov rdi, r14
        call cstr_ccat
ktcc_LBB75_7:
        mov rdi, r14
        mov esi, ebx
        pop rbx
        pop r14
        pop rbp
        jmp cstr_ccat
ktcc_LBB75_3:
        lea eax, [rbx - 32]
        cmp eax, 95
        jb ktcc_LBB75_7
        push 92
        pop rsi
        mov rdi, r14
        call cstr_ccat
        cmp ebx, 10
        jne ktcc_LBB75_6
        push 110
        pop rbx
        jmp ktcc_LBB75_7
ktcc_LBB75_6:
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
        jmp ktcc_LBB75_7
handle_stray1:
        push rbp
        mov rbp, rsp
        mov rax, qword[kt_file]
        mov qword[rax], rdi
        mov rax, qword[kt_file]
        cmp rdi, qword[rax + 8]
        jb ktcc_LBB76_3
        call handle_eob
        cmp eax, 92
        jne ktcc_LBB76_7
        mov rax, qword[kt_file]
        mov rdi, qword[rax]
ktcc_LBB76_3:
        movzx eax, byte[rdi]
        mov dword[kt_ch], eax
        call handle_stray_noerror
        test eax, eax
        je ktcc_LBB76_6
        test byte[parse_flags], 32
        je ktcc_LBB76_8
        mov rax, qword[kt_file]
        mov rcx, qword[rax]
        lea rdx, [rcx - 1]
        mov qword[rax], rdx
        mov byte[rcx - 1], 92
ktcc_LBB76_6:
        mov rax, qword[kt_file]
        mov rax, qword[rax]
        movzx eax, byte[rax]
ktcc_LBB76_7:
        pop rbp
        ret
ktcc_LBB76_8:
        lea rdi, [ktcc_L_str_52]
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
        jne ktcc_LBB77_2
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
ktcc_LBB77_2:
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
        jne ktcc_LBB78_2
        mov rax, qword[tcc_state]
        cmp dword[rax + 3120], 0
        je ktcc_LBB78_2
        push 1
        pop rsi
        pop rbp
        jmp parse_print_comment
ktcc_LBB78_6:
        inc rdi
        jmp ktcc_LBB78_2
ktcc_LBB78_14:
        movzx eax, byte[rdi + 1]
        inc rdi
        cmp eax, 92
        jne ktcc_LBB78_11
        mov qword[rcx], rdi
        call handle_eob
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
        jmp ktcc_LBB78_11
ktcc_LBB78_2:
        movzx eax, byte[rdi]
ktcc_LBB78_3:
        cmp eax, 92
        jne ktcc_LBB78_4
        mov rax, qword[kt_file]
        mov qword[rax], rdi
        call handle_eob
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
        cmp eax, 92
        jne ktcc_LBB78_3
        movzx eax, byte[rdi + 1]
        inc rdi
        cmp eax, 92
        jne ktcc_LBB78_10
        mov qword[rcx], rdi
        call handle_eob
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
ktcc_LBB78_10:
        cmp eax, 13
        je ktcc_LBB78_14
ktcc_LBB78_11:
        cmp eax, 10
        jne ktcc_LBB78_2
        inc dword[rcx + 32]
        lea rax, [rdi + 1]
        cmp byte[rdi + 1], 92
        mov rdi, rax
        jne ktcc_LBB78_2
        mov qword[rcx], rax
        call handle_eob
        mov rax, qword[kt_file]
        mov rdi, qword[rax]
        jmp ktcc_LBB78_2
ktcc_LBB78_4:
        cmp eax, -1
        je ktcc_LBB78_16
        cmp eax, 10
        jne ktcc_LBB78_6
ktcc_LBB78_16:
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
        jge ktcc_LBB79_4
        mov r15d, edx
        mov r14, rsi
        mov rbx, rdi
        lea r13d, [rax - 256]
        test r13w, 511
        jne ktcc_LBB79_3
        mov rdi, qword[table_ident]
        lea rsi, [8*rax + 2048]
        call tcc_realloc
        mov qword[table_ident], rax
ktcc_LBB79_3:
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
ktcc_LBB79_4:
        lea rdi, [ktcc_L_str_302]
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
ktcc_LBB80_1:
        cmp rdx, rcx
        je ktcc_LBB80_3
        imul esi, eax, 33
        shr eax, 27
        add eax, esi
        movzx esi, byte[r14 + rcx]
        add eax, esi
        inc rcx
        jmp ktcc_LBB80_1
ktcc_LBB80_3:
        and eax, 16383
        lea rcx, [hash_ident]
        lea rdi, [rcx + 8*rax]
        movsxd r15, ebx
ktcc_LBB80_4:
        mov r12, qword[rdi]
        test r12, r12
        je ktcc_LBB80_8
        mov rdi, r12
        cmp dword[r12 + 44], ebx
        jne ktcc_LBB80_4
        lea rdi, [r12 + 48]
        mov rsi, r14
        mov rdx, r15
        call memcmp
        mov rdi, r12
        test eax, eax
        jne ktcc_LBB80_4
        mov rax, r12
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB80_8:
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
ktcc_LBB81_1:
        movzx esi, byte[r13]
        cmp ebx, esi
        je ktcc_LBB81_28
        cmp esi, 10
        je ktcc_LBB81_10
        cmp esi, 13
        je ktcc_LBB81_7
        cmp esi, 92
        jne ktcc_LBB81_11
        mov rax, qword[kt_file]
        mov qword[rax], r13
        call handle_eob
        mov rcx, qword[kt_file]
        mov r13, qword[rcx]
        cmp eax, 92
        je ktcc_LBB81_17
        cmp eax, -1
        jne ktcc_LBB81_1
        jmp ktcc_LBB81_29
ktcc_LBB81_7:
        movzx eax, byte[r13 + 1]
        inc r13
        cmp eax, 92
        jne ktcc_LBB81_9
        mov rax, qword[kt_file]
        mov qword[rax], r13
        call handle_eob
        mov rcx, qword[kt_file]
        mov r13, qword[rcx]
ktcc_LBB81_9:
        cmp eax, 10
        jne ktcc_LBB81_15
ktcc_LBB81_10:
        mov rax, qword[kt_file]
        inc dword[rax + 32]
        mov esi, r15d
ktcc_LBB81_11:
        test r14, r14
        je ktcc_LBB81_14
        mov rdi, r14
ktcc_LBB81_13:
        call cstr_ccat
ktcc_LBB81_14:
        inc r13
        jmp ktcc_LBB81_1
ktcc_LBB81_15:
        test r14, r14
        je ktcc_LBB81_1
        mov rdi, r14
        push 13
        pop rsi
        call cstr_ccat
        jmp ktcc_LBB81_1
ktcc_LBB81_17:
        movzx r12d, byte[r13 + 1]
        inc r13
        cmp r12d, 92
        jne ktcc_LBB81_19
        mov qword[rcx], r13
        call handle_eob
        mov r12d, eax
        mov rcx, qword[kt_file]
        mov r13, qword[rcx]
ktcc_LBB81_19:
        cmp r12d, 10
        je ktcc_LBB81_27
        cmp r12d, 13
        je ktcc_LBB81_24
        cmp r12d, -1
        je ktcc_LBB81_29
        test r14, r14
        je ktcc_LBB81_14
        mov rdi, r14
        push 92
        pop rsi
        call cstr_ccat
        mov rdi, r14
        mov esi, r12d
        jmp ktcc_LBB81_13
ktcc_LBB81_24:
        movzx eax, byte[r13 + 1]
        inc r13
        cmp eax, 92
        jne ktcc_LBB81_26
        mov qword[rcx], r13
        call handle_eob
        mov rcx, qword[kt_file]
        mov r13, qword[rcx]
ktcc_LBB81_26:
        cmp eax, 10
        jne ktcc_LBB81_30
ktcc_LBB81_27:
        inc dword[rcx + 32]
        jmp ktcc_LBB81_14
ktcc_LBB81_28:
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
ktcc_LBB81_29:
        lea rdi, [ktcc_L_str_303]
        mov esi, ebx
        xor eax, eax
        call tcc_error
ktcc_LBB81_30:
        lea rdi, [ktcc_L_str_304]
        call expect
parse_comment:
        push rbp
        mov rbp, rsp
        inc rdi
        test esi, esi
        jne ktcc_LBB82_2
        mov rax, qword[tcc_state]
        cmp dword[rax + 3120], 0
        je ktcc_LBB82_2
        xor esi, esi
        pop rbp
        jmp parse_print_comment
ktcc_LBB82_2:
        movzx ecx, byte[rdi]
        cmp ecx, 10
        je ktcc_LBB82_3
        cmp ecx, 42
        je ktcc_LBB82_3
        cmp ecx, 92
        jne ktcc_LBB82_9
ktcc_LBB82_3:
        mov rax, rdi
ktcc_LBB82_4:
        cmp cl, 42
        je ktcc_LBB82_13
        movzx ecx, cl
        cmp ecx, 10
        jne ktcc_LBB82_31
        mov rcx, qword[kt_file]
        inc dword[rcx + 32]
        inc rax
        mov rdi, rax
        jmp ktcc_LBB82_2
ktcc_LBB82_13:
        inc rax
        mov rdi, rax
ktcc_LBB82_14:
        movzx eax, byte[rdi]
        cmp eax, 42
        je ktcc_LBB82_18
        cmp eax, 92
        jne ktcc_LBB82_16
        mov rax, qword[kt_file]
        mov qword[rax], rdi
        call handle_eob
        cmp eax, -1
        je ktcc_LBB82_33
ktcc_LBB82_29:
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
ktcc_LBB82_30:
        cmp eax, 92
        jne ktcc_LBB82_14
        movzx eax, byte[rdi + 1]
        inc rdi
        cmp eax, 92
        jne ktcc_LBB82_22
        mov qword[rcx], rdi
        call handle_eob
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
ktcc_LBB82_22:
        cmp eax, 13
        je ktcc_LBB82_24
        cmp eax, 10
        jne ktcc_LBB82_2
        jmp ktcc_LBB82_27
ktcc_LBB82_24:
        movzx eax, byte[rdi + 1]
        inc rdi
        cmp eax, 92
        jne ktcc_LBB82_26
        mov qword[rcx], rdi
        call handle_eob
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
ktcc_LBB82_26:
        cmp eax, 10
        jne ktcc_LBB82_30
ktcc_LBB82_27:
        inc dword[rcx + 32]
        movzx eax, byte[rdi + 1]
        inc rdi
        cmp eax, 92
        jne ktcc_LBB82_30
        mov qword[rcx], rdi
        call handle_eob
        jmp ktcc_LBB82_29
ktcc_LBB82_18:
        inc rdi
        jmp ktcc_LBB82_14
ktcc_LBB82_31:
        mov rcx, qword[kt_file]
        mov qword[rcx], rax
        call handle_eob
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
        cmp eax, 92
        je ktcc_LBB82_34
        cmp eax, -1
        jne ktcc_LBB82_2
        jmp ktcc_LBB82_33
ktcc_LBB82_9:
        lea rax, [rdi + 1]
        movzx ecx, byte[rdi + 1]
        cmp ecx, 10
        je ktcc_LBB82_4
        cmp ecx, 42
        je ktcc_LBB82_4
        cmp ecx, 92
        je ktcc_LBB82_4
        add rdi, 2
        jmp ktcc_LBB82_2
ktcc_LBB82_34:
        inc rdi
        jmp ktcc_LBB82_2
ktcc_LBB82_16:
        cmp eax, 47
        jne ktcc_LBB82_2
        inc rdi
        mov rax, rdi
        pop rbp
        ret
ktcc_LBB82_33:
        lea rdi, [ktcc_L_str_301]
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
        jb ktcc_LBB83_5
        mov edi, dword[rbx + 16]
        cmp edi, -1
        je ktcc_LBB83_2
        lea rsi, [rbx + 1088]
        mov edx, 8192
        call read
        xor ecx, ecx
        test eax, eax
        cmovg ecx, eax
        jmp ktcc_LBB83_4
ktcc_LBB83_2:
        xor ecx, ecx
ktcc_LBB83_4:
        add dword[total_bytes], ecx
        lea rax, [rbx + 1088]
        mov qword[rbx], rax
        mov ecx, ecx
        add rcx, rbx
        add rcx, 1088
        mov qword[rbx + 8], rcx
        mov byte[rcx], 92
ktcc_LBB83_5:
        cmp rax, rcx
        jae ktcc_LBB83_7
        movzx eax, byte[rax]
        jmp ktcc_LBB83_8
ktcc_LBB83_7:
        mov qword[rbx], rcx
        push -1
        pop rax
ktcc_LBB83_8:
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
ktcc_LBB84_1:
        cmp dword[kt_ch], 92
        jne ktcc_LBB84_2
        call inp
        mov eax, dword[kt_ch]
        cmp eax, 10
        je ktcc_LBB84_7
        cmp eax, 13
        jne ktcc_LBB84_3
        call inp
        cmp dword[kt_ch], 10
        jne ktcc_LBB84_3
ktcc_LBB84_7:
        mov rax, qword[kt_file]
        inc dword[rax + 32]
        call inp
        jmp ktcc_LBB84_1
ktcc_LBB84_2:
        xor ebx, ebx
ktcc_LBB84_3:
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
        jne ktcc_LBB85_2
        push rbp
        mov rbp, rsp
        call handle_eob
        mov dword[kt_ch], eax
        pop rbp
ktcc_LBB85_2:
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
ktcc_LBB86_1:
        mov eax, dword[r15]
        test eax, eax
        je ktcc_LBB86_2
        mov rcx, qword[r14 + 2888]
        dec eax
        cdqe
        mov r15, qword[rcx + 8*rax]
        lea rdi, [r15 + 8]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je ktcc_LBB86_3
        add r15, 4
        jmp ktcc_LBB86_1
ktcc_LBB86_2:
        xor r15d, r15d
ktcc_LBB86_3:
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
        jne ktcc_LBB87_2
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
ktcc_LBB87_2:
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
ktcc_LBB88_1:
        movzx ecx, byte[rdi]
        test ecx, ecx
        je ktcc_LBB88_3
        imul edx, eax, 33
        shr eax, 27
        add eax, edx
        add eax, ecx
        inc rdi
        jmp ktcc_LBB88_1
ktcc_LBB88_3:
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
        je ktcc_LBB89_2
        xor edi, edi
        mov rsi, r13
        call put_elf_str
        mov ebx, eax
ktcc_LBB89_2:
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
        jbe ktcc_LBB90_2
        mov rdi, rbx
        mov rsi, r15
        call section_realloc
ktcc_LBB90_2:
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
ktcc_LBB92_1:
        mov r14, rax
        add rax, rax
        cmp r14, rsi
        jb ktcc_LBB92_1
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
ktcc_LBB93_1:
        call next_nomacro_spc
        movsxd rax, dword[tok]
        cmp rax, 255
        jg ktcc_LBB93_3
        test byte[rax + rbx + 1], 1
        jne ktcc_LBB93_1
ktcc_LBB93_3:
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
        jle ktcc_LBB94_45
        mov dword[rbp - 60], edi
        and qword[rbp - 72], 0
        mov eax, dword[parse_flags]
        mov dword[rbp - 56], eax
        or eax, 16
        mov dword[parse_flags], eax
        call next_nomacro_spc
        cmp dword[tok], 40
        mov eax, dword[parse_flags]
        jne ktcc_LBB94_4
        and eax, -9
        mov dword[parse_flags], eax
        mov byte[isidnum_table+47], 0
        call next_nomacro
        mov r15d, dword[tok]
        cmp r15d, 41
        jne ktcc_LBB94_33
ktcc_LBB94_3:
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
        jmp ktcc_LBB94_5
ktcc_LBB94_4:
        mov dword[rbp - 48], 0
ktcc_LBB94_5:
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
ktcc_LBB94_6:
        mov ebx, dword[tok]
        mov eax, r14d
        cmp ebx, 35
        je ktcc_LBB94_14
        cmp ebx, 202
        je ktcc_LBB94_11
        cmp ebx, -1
        je ktcc_LBB94_17
        cmp ebx, 10
        je ktcc_LBB94_17
        mov edi, ebx
        lea rsi, [rbp - 44]
        call check_space
        test eax, eax
        je ktcc_LBB94_15
        jmp ktcc_LBB94_16
ktcc_LBB94_11:
        mov ecx, dword[rbp - 44]
        cmp ecx, 1
        je ktcc_LBB94_13
        mov eax, r15d
        cmp ecx, 2
        jne ktcc_LBB94_14
        jmp ktcc_LBB94_43
ktcc_LBB94_13:
        dec dword[tokstr_buf+8]
        mov eax, r15d
ktcc_LBB94_14:
        mov dword[rbp - 44], eax
ktcc_LBB94_15:
        mov rdi, r12
        mov esi, ebx
        mov rdx, r13
        call tok_str_add2
ktcc_LBB94_16:
        call next_nomacro_spc
        jmp ktcc_LBB94_6
ktcc_LBB94_17:
        mov eax, dword[rbp - 56]
        mov dword[parse_flags], eax
        mov ebx, dword[rbp - 44]
        cmp ebx, 1
        jne ktcc_LBB94_19
        dec dword[tokstr_buf+8]
ktcc_LBB94_19:
        lea rdi, [tokstr_buf]
        xor esi, esi
        call tok_str_add
        cmp ebx, 3
        je ktcc_LBB94_43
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
        je ktcc_LBB94_32
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rsi, [ktcc_L_str_74]
        mov rdi, r15
        mov rdx, rax
        xor eax, eax
        call fprintf
        cmp dword[r14 + 24], 1
        jne ktcc_LBB94_27
        mov qword[rbp - 56], r14
        mov r13, qword[r14 + 40]
        lea rsi, [ktcc_L_str_75]
        mov rdi, r15
        xor eax, eax
        call fprintf
        test r13, r13
        je ktcc_LBB94_26
        mov r14d, -536870913
        lea rbx, [ktcc_L_str_76]
        lea r12, [ktcc_L_str_77]
ktcc_LBB94_24:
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
        je ktcc_LBB94_26
        mov rdi, r15
        mov rsi, r12
        xor eax, eax
        call fprintf
        jmp ktcc_LBB94_24
ktcc_LBB94_26:
        lea rsi, [ktcc_L_str_78]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov r14, qword[rbp - 56]
ktcc_LBB94_27:
        mov r14, qword[r14 + 16]
        lea rax, [rbp - 80]
        mov qword[rax], r14
        mov rax, qword[tcc_state]
        mov rbx, qword[rax + 288]
        lea rsi, [ktcc_L_str_84]
        lea rdx, [ktcc_L_str_16]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea r15, [rbp - 64]
        lea r12, [rbp - 112]
        lea r13, [ktcc_L_str_76]
ktcc_LBB94_28:
        test r14, r14
        je ktcc_LBB94_31
        mov rdi, r15
        lea rsi, [rbp - 80]
        mov rdx, r12
        call TOK_GET
        mov edi, dword[rbp - 64]
        test edi, edi
        je ktcc_LBB94_31
        mov rsi, r12
        call get_tok_str
        mov rdi, rbx
        mov rsi, r13
        mov rdx, rax
        xor eax, eax
        call fprintf
        mov r14, qword[rbp - 80]
        jmp ktcc_LBB94_28
ktcc_LBB94_31:
        lea rsi, [ktcc_L_str_79]
        mov rdi, rbx
        xor eax, eax
        call fprintf
ktcc_LBB94_32:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB94_33:
        lea r13, [rbp - 72]
        lea r14, [define_stack]
ktcc_LBB94_34:
        call next_nomacro
        cmp r15d, 200
        jne ktcc_LBB94_36
        mov r15d, 331
        mov r12b, 1
        push 1
        pop rdx
        jmp ktcc_LBB94_39
ktcc_LBB94_36:
        xor edx, edx
        cmp dword[tok], 200
        sete r12b
        jne ktcc_LBB94_38
        call next_nomacro
        push 1
        pop rdx
ktcc_LBB94_38:
        cmp r15d, 255
        jle ktcc_LBB94_42
ktcc_LBB94_39:
        or r15d, 536870912
        mov rdi, r14
        mov esi, r15d
        xor ecx, ecx
        call sym_push2
        mov rbx, rax
        mov qword[r13], rax
        mov eax, dword[tok]
        cmp eax, 41
        je ktcc_LBB94_3
        cmp eax, 44
        setne al
        or r12b, al
        jne ktcc_LBB94_42
        add rbx, 40
        call next_nomacro
        mov r15d, dword[tok]
        mov r13, rbx
        jmp ktcc_LBB94_34
ktcc_LBB94_42:
        lea rdi, [ktcc_L_str_70]
        jmp ktcc_LBB94_44
ktcc_LBB94_43:
        lea rdi, [ktcc_L_str_71]
ktcc_LBB94_44:
        xor eax, eax
        call tcc_error
ktcc_LBB94_45:
        lea rsi, [tokc]
        call get_tok_str
        lea rdi, [ktcc_L_str_69]
        mov rsi, rax
        xor eax, eax
        call tcc_error
define_find:
        mov eax, -256
        add edi, eax
        add eax, dword[tok_ident]
        cmp edi, eax
        jae ktcc_LBB95_1
        push rbp
        mov rbp, rsp
        mov rax, qword[table_ident]
        movsxd rcx, edi
        mov rax, qword[rax + 8*rcx]
        mov rax, qword[rax + 8]
        pop rbp
        ret
ktcc_LBB95_1:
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
        je ktcc_LBB96_2
        mov edi, dword[r15]
        xor esi, esi
        call get_tok_str
        lea rsi, [ktcc_L_str_85]
        mov rdi, r14
        mov rdx, rax
        xor eax, eax
        call fprintf
ktcc_LBB96_2:
        cmp ebx, 256
        jl ktcc_LBB96_5
        cmp ebx, dword[tok_ident]
        jge ktcc_LBB96_5
        mov rax, qword[table_ident]
        mov rax, qword[rax + 8*rbx - 2048]
        and qword[rax + 8], 0
ktcc_LBB96_5:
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
ktcc_LBB97_1:
        mov eax, dword[kt_ch]
        inc eax
        test byte[rax + rbx], 1
        je ktcc_LBB97_3
        call minp
        jmp ktcc_LBB97_1
ktcc_LBB97_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
minp:
        push rbp
        mov rbp, rsp
        call inp
        cmp dword[kt_ch], 92
        jne ktcc_LBB98_2
        call handle_stray_noerror
        test eax, eax
        jne ktcc_LBB98_3
ktcc_LBB98_2:
        pop rbp
        ret
ktcc_LBB98_3:
        lea rdi, [ktcc_L_str_52]
        xor eax, eax
        call tcc_error
        align 8
ktcc_LCPI99_0:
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
ktcc_LBB99_1:
        test byte[parse_flags], 16
        jne ktcc_LBB99_3
        call next_nomacro
        jmp ktcc_LBB99_4
ktcc_LBB99_3:
        call next_nomacro_spc
ktcc_LBB99_4:
        cmp qword[macro_ptr], 0
        mov r12d, dword[tok]
        je ktcc_LBB99_8
        lea eax, [r12 - 203]
        cmp eax, 2
        jb ktcc_LBB99_1
        test r12d, r12d
        jne ktcc_LBB99_14
        call end_macro
        jmp ktcc_LBB99_1
ktcc_LBB99_8:
        cmp r12d, 256
        jl ktcc_LBB99_12
        test byte[parse_flags], 1
        je ktcc_LBB99_12
        mov edi, r12d
        call define_find
        test rax, rax
        je ktcc_LBB99_12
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
        jmp ktcc_LBB99_1
ktcc_LBB99_12:
        cmp r12d, 191
        je ktcc_LBB99_16
        cmp r12d, 190
        jne ktcc_LBB99_129
        jmp ktcc_LBB99_18
ktcc_LBB99_14:
        cmp r12d, 190
        je ktcc_LBB99_18
        cmp r12d, 191
        jne ktcc_LBB99_129
ktcc_LBB99_16:
        test byte[parse_flags], 64
        je ktcc_LBB99_129
        mov rdi, qword[tokc+8]
        mov esi, dword[tokc]
        dec esi
        call parse_string
        jmp ktcc_LBB99_129
ktcc_LBB99_18:
        test byte[parse_flags], 2
        je ktcc_LBB99_129
        mov rdi, qword[tokc+8]
        movzx ecx, byte[rdi]
        lea r12, [rdi + 2]
        movsx r13d, byte[rdi + 1]
        mov byte[token_buf], cl
        lea rax, [token_buf+1]
        cmp ecx, 46
        je ktcc_LBB99_106
        push 10
        pop r11
        cmp ecx, 48
        jne ktcc_LBB99_24
        mov esi, r13d
        and sil, -33
        mov dl, 1
        xor ecx, ecx
        cmp sil, 88
        je ktcc_LBB99_25
        mov r8d, r13d
        and r8d, 223
        mov esi, 0
        cmp r8d, 66
        jne ktcc_LBB99_27
        push 2
        pop r11
        mov cl, 1
        xor edx, edx
        jmp ktcc_LBB99_26
ktcc_LBB99_24:
        xor ecx, ecx
        mov dl, 1
        xor esi, esi
        jmp ktcc_LBB99_27
ktcc_LBB99_25:
        push 16
        pop r11
ktcc_LBB99_26:
        mov esi, ecx
        mov ecx, edx
        movsx r13d, byte[rdi + 2]
        add rdi, 3
        lea rax, [token_buf]
        xor edx, edx
        mov r12, rdi
ktcc_LBB99_27:
        lea rdi, [token_buf+1024]
ktcc_LBB99_28:
        lea r8d, [r13 - 97]
        cmp r8d, 5
        ja ktcc_LBB99_30
        lea r8d, [r13 - 87]
        jmp ktcc_LBB99_33
ktcc_LBB99_30:
        lea r8d, [r13 - 65]
        cmp r8d, 5
        ja ktcc_LBB99_32
        lea r8d, [r13 - 55]
        jmp ktcc_LBB99_33
ktcc_LBB99_32:
        lea r8d, [r13 - 48]
        cmp r8d, 9
        ja ktcc_LBB99_36
ktcc_LBB99_33:
        cmp r8d, r11d
        jae ktcc_LBB99_40
        cmp rax, rdi
        jae ktcc_LBB99_130
        mov byte[rax], r13b
        inc rax
        movsx r13d, byte[r12]
        inc r12
        jmp ktcc_LBB99_28
ktcc_LBB99_36:
        cmp r13d, 46
        jne ktcc_LBB99_40
        mov sil, 1
        test dl, dl
        je ktcc_LBB99_45
        cmp rax, rdi
        jae ktcc_LBB99_130
        mov byte[rax], 46
        jmp ktcc_LBB99_105
ktcc_LBB99_40:
        mov edi, r13d
        and edi, -33
        cmp edi, 69
        sete r8b
        test dl, r8b
        jne ktcc_LBB99_43
        or sil, cl
        cmp sil, 1
        jne ktcc_LBB99_57
        cmp edi, 80
        jne ktcc_LBB99_57
ktcc_LBB99_43:
        test dl, dl
        jne ktcc_LBB99_109
        xor esi, esi
ktcc_LBB99_45:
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
ktcc_LBB99_46:
        movsx eax, byte[r14]
        test eax, eax
        je ktcc_LBB99_50
        push -55
        pop rdx
        cmp al, 65
        jge ktcc_LBB99_49
        push -48
        pop rdx
ktcc_LBB99_49:
        inc r14
        cmp al, 97
        push -87
        pop rcx
        cmovge edx, ecx
        add edx, eax
        lea rdi, [rbp - 48]
        mov esi, r15d
        call bn_lshift
        jmp ktcc_LBB99_46
ktcc_LBB99_50:
        xor r14d, r14d
        cmp byte[rbp - 56], 0
        je ktcc_LBB99_80
        xor r14d, r14d
        lea r12, [rbp - 48]
ktcc_LBB99_52:
        movsx r13d, byte[rbx - 1]
        lea eax, [r13 - 97]
        push -87
        pop rdx
        cmp al, 6
        jb ktcc_LBB99_55
        lea eax, [r13 - 65]
        push -55
        pop rdx
        cmp al, 6
        jb ktcc_LBB99_55
        lea eax, [r13 - 48]
        push -48
        pop rdx
        cmp al, 9
        ja ktcc_LBB99_79
ktcc_LBB99_55:
        add edx, r13d
        cmp edx, dword[rbp - 64]
        jge ktcc_LBB99_99
        mov rdi, r12
        mov esi, r15d
        call bn_lshift
        add r14d, r15d
        inc rbx
        jmp ktcc_LBB99_52
ktcc_LBB99_57:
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
ktcc_LBB99_58:
        movsx r9d, byte[rcx]
        test r9d, r9d
        je ktcc_LBB99_64
        mov r8d, edx
        cmp r9b, 65
        jge ktcc_LBB99_61
        mov r8d, esi
ktcc_LBB99_61:
        cmp r9b, 97
        cmovge r8d, edi
        add r8d, r9d
        cmp r8d, r11d
        jge ktcc_LBB99_99
        inc rcx
        mov r9, rax
        imul r9, r11
        movsxd r8, r8d
        add r8, r9
        cmp r8, rax
        mov rax, r8
        jae ktcc_LBB99_58
ktcc_LBB99_63:
        lea rdi, [ktcc_L_str_97]
        jmp ktcc_LBB99_101
ktcc_LBB99_64:
        xor edx, edx
        push 1
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        mov rdi, r12
ktcc_LBB99_65:
        lea r10d, [r13 - 97]
        lea r9d, [r13 - 32]
        cmp r10d, 26
        cmovae r9d, r13d
        cmp r9d, 85
        je ktcc_LBB99_71
        cmp r9d, 76
        jne ktcc_LBB99_73
        cmp edx, 2
        jge ktcc_LBB99_100
        test edx, edx
        je ktcc_LBB99_70
        movsx r8d, byte[rdi - 1]
        cmp r13d, r8d
        jne ktcc_LBB99_103
ktcc_LBB99_70:
        inc edx
        mov r8d, esi
        jmp ktcc_LBB99_72
ktcc_LBB99_71:
        test ecx, ecx
        mov ecx, esi
        jne ktcc_LBB99_102
ktcc_LBB99_72:
        movsx r13d, byte[rdi]
        inc rdi
        jmp ktcc_LBB99_65
ktcc_LBB99_73:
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
        jne ktcc_LBB99_76
        test dl, dl
        cmove rsi, rax
        cmp r11d, 10
        je ktcc_LBB99_97
        mov rcx, rsi
        shr rcx, 31
        je ktcc_LBB99_97
ktcc_LBB99_76:
        lea ecx, [2*rdi + 182]
ktcc_LBB99_77:
        mov dword[tok], ecx
ktcc_LBB99_78:
        mov qword[tokc], rax
        jmp ktcc_LBB99_128
ktcc_LBB99_79:
        mov r12, rbx
ktcc_LBB99_80:
        and r13d, -33
        cmp r13d, 80
        jne ktcc_LBB99_104
        movzx eax, byte[r12]
        cmp eax, 43
        je ktcc_LBB99_84
        cmp eax, 45
        jne ktcc_LBB99_85
        push -1
        pop rax
        mov dword[rbp - 52], eax
ktcc_LBB99_84:
        mov al, byte[r12 + 1]
        add r12, 2
        jmp ktcc_LBB99_86
ktcc_LBB99_85:
        inc r12
ktcc_LBB99_86:
        lea ecx, [rax - 58]
        cmp cl, -10
        jb ktcc_LBB99_132
        xor edi, edi
ktcc_LBB99_88:
        movsx r13d, al
        lea eax, [r13 - 48]
        cmp al, 9
        ja ktcc_LBB99_90
        imul eax, edi, 10
        lea edi, [rax + r13]
        add edi, -48
        mov al, byte[r12]
        inc r12
        jmp ktcc_LBB99_88
ktcc_LBB99_90:
        imul edi, dword[rbp - 52]
        sub edi, r14d
        mov eax, dword[rbp - 44]
        cvtsi2sd xmm1, rax
        mulsd xmm1, qword[ktcc_LCPI99_0]
        mov eax, dword[rbp - 48]
        cvtsi2sd xmm0, rax
        addsd xmm0, xmm1
        call ldexp
        lea ecx, [r13 - 97]
        lea eax, [r13 - 32]
        cmp ecx, 26
        cmovae eax, r13d
        cmp eax, 76
        je ktcc_LBB99_94
        cmp eax, 70
        jne ktcc_LBB99_96
        movsx r13d, byte[r12]
        mov dword[tok], 187
        cvtsd2ss xmm0, xmm0
        jmp ktcc_LBB99_93
ktcc_LBB99_94:
        movsx r13d, byte[r12]
        mov dword[tok], 189
        movsd qword[rbp - 72], xmm0
        fld qword[rbp - 72]
        jmp ktcc_LBB99_95
ktcc_LBB99_96:
        mov dword[tok], 188
        jmp ktcc_LBB99_127
ktcc_LBB99_97:
        shr rsi, 31
        je ktcc_LBB99_78
        mov ecx, 183
        test dl, dl
        jne ktcc_LBB99_63
        jmp ktcc_LBB99_77
ktcc_LBB99_99:
        lea rdi, [ktcc_L_str_94]
        jmp ktcc_LBB99_101
ktcc_LBB99_100:
        lea rdi, [ktcc_L_str_98]
        jmp ktcc_LBB99_101
ktcc_LBB99_102:
        lea rdi, [ktcc_L_str_100]
        jmp ktcc_LBB99_101
ktcc_LBB99_103:
        lea rdi, [ktcc_L_str_99]
        mov rsi, r12
        xor eax, eax
        call tcc_error
ktcc_LBB99_104:
        lea rdi, [ktcc_L_str_95]
        call expect
ktcc_LBB99_105:
        inc rax
        movsx r13d, byte[r12]
        inc r12
ktcc_LBB99_106:
        lea ecx, [r13 - 48]
        cmp ecx, 9
        ja ktcc_LBB99_109
        lea rcx, [token_buf+1024]
        cmp rax, rcx
        jae ktcc_LBB99_130
        mov byte[rax], r13b
        jmp ktcc_LBB99_105
ktcc_LBB99_109:
        mov ecx, r13d
        and ecx, -33
        cmp ecx, 69
        jne ktcc_LBB99_115
        lea rcx, [token_buf+1024]
        cmp rax, rcx
        jae ktcc_LBB99_130
        lea rdx, [rax + 1]
        mov byte[rax], r13b
        movzx esi, byte[r12]
        cmp esi, 45
        je ktcc_LBB99_113
        cmp esi, 43
        jne ktcc_LBB99_116
ktcc_LBB99_113:
        cmp rdx, rcx
        jae ktcc_LBB99_130
        mov byte[rax + 1], sil
        add rax, 2
        mov sil, byte[r12 + 1]
        add r12, 2
        mov rdx, rax
        jmp ktcc_LBB99_117
ktcc_LBB99_115:
        mov rdx, rax
        jmp ktcc_LBB99_122
ktcc_LBB99_116:
        inc r12
ktcc_LBB99_117:
        lea eax, [rsi - 58]
        cmp al, -10
        jb ktcc_LBB99_132
ktcc_LBB99_118:
        lea eax, [rsi - 48]
        cmp al, 9
        ja ktcc_LBB99_121
        cmp rdx, rcx
        jae ktcc_LBB99_130
        mov byte[rdx], sil
        inc rdx
        mov sil, byte[r12]
        inc r12
        jmp ktcc_LBB99_118
ktcc_LBB99_121:
        movsx r13d, sil
ktcc_LBB99_122:
        mov byte[rdx], 0
        lea ecx, [r13 - 97]
        lea eax, [r13 - 32]
        cmp ecx, 26
        cmovae eax, r13d
        cmp eax, 76
        je ktcc_LBB99_125
        cmp eax, 70
        jne ktcc_LBB99_126
        movsx r13d, byte[r12]
        mov dword[tok], 187
        lea rdi, [token_buf]
        xor esi, esi
        call strtof
ktcc_LBB99_93:
        movss dword[tokc], xmm0
        jmp ktcc_LBB99_128
ktcc_LBB99_125:
        movsx r13d, byte[r12]
        mov dword[tok], 189
        lea rdi, [token_buf]
        xor esi, esi
        call strtold
ktcc_LBB99_95:
        fstp tbyte[tokc]
        jmp ktcc_LBB99_128
ktcc_LBB99_126:
        mov dword[tok], 188
        lea rdi, [token_buf]
        xor esi, esi
        call strtod
ktcc_LBB99_127:
        movsd qword[tokc], xmm0
ktcc_LBB99_128:
        test r13d, r13d
        jne ktcc_LBB99_131
ktcc_LBB99_129:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB99_130:
        lea rdi, [ktcc_L_str_93]
ktcc_LBB99_101:
        xor eax, eax
        call tcc_error
ktcc_LBB99_131:
        lea rdi, [ktcc_L_str_101]
        jmp ktcc_LBB99_101
ktcc_LBB99_132:
        lea rdi, [ktcc_L_str_96]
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
        jle ktcc_LBB100_2
        movsxd rdi, eax
        add rdi, rbx
        mov esi, r15d
        mov rdx, r14
        call pstrcpy
ktcc_LBB100_2:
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
        jle ktcc_LBB101_6
        push rbp
        mov rbp, rsp
        mov ecx, esi
        lea rsi, [rax + rcx]
        dec rsi
        mov rcx, rax
ktcc_LBB101_2:
        cmp rcx, rsi
        jae ktcc_LBB101_5
        mov dil, byte[rdx]
        test dil, dil
        je ktcc_LBB101_5
        inc rdx
        mov byte[rcx], dil
        inc rcx
        jmp ktcc_LBB101_2
ktcc_LBB101_5:
        mov byte[rcx], 0
        pop rbp
ktcc_LBB101_6:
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
ktcc_LBB102_1:
        mov eax, dword[tok]
        cmp eax, -1
        je ktcc_LBB102_13
        cmp eax, 10
        je ktcc_LBB102_13
        call next
        mov eax, dword[tok]
        cmp eax, 320
        jne ktcc_LBB102_9
        call next_nomacro
        mov r15d, dword[tok]
        mov edi, r15d
        cmp r15d, 40
        jne ktcc_LBB102_6
        call next_nomacro
        mov edi, dword[tok]
ktcc_LBB102_6:
        call define_find
        mov r14, rax
        cmp r15d, 40
        jne ktcc_LBB102_8
        call next_nomacro
ktcc_LBB102_8:
        xor eax, eax
        test r14, r14
        setne al
        mov dword[tok], 181
        jmp ktcc_LBB102_11
ktcc_LBB102_9:
        cmp eax, 256
        jl ktcc_LBB102_12
        mov dword[tok], 181
        xor eax, eax
ktcc_LBB102_11:
        mov qword[tokc], rax
ktcc_LBB102_12:
        mov rdi, rbx
        call tok_str_add_tok
        jmp ktcc_LBB102_1
ktcc_LBB102_13:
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
        je ktcc_LBB103_5
        mov r12, qword[kt_file]
        lea rbx, [tok]
        lea r14, [macro_ptr]
        lea r15, [tokc]
ktcc_LBB103_2:
        mov eax, dword[rax]
        mov dword[tok], eax
        test eax, eax
        je ktcc_LBB103_6
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        call TOK_GET
        cmp dword[tok], 192
        jne ktcc_LBB103_6
        mov eax, dword[tokc]
        mov dword[r12 + 32], eax
        mov rax, qword[macro_ptr]
        jmp ktcc_LBB103_2
ktcc_LBB103_6:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB103_5:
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
        jb ktcc_LBB104_8
        lea rax, [rcx + 4]
        push 2
        pop rdi
        lea r9d, [r8 - 183]
        cmp r9d, 2
        jb ktcc_LBB104_11
        lea r9d, [r8 - 185]
        cmp r9d, 2
        jb ktcc_LBB104_9
        lea r9d, [r8 - 190]
        cmp r9d, 2
        jb ktcc_LBB104_9
        cmp r8d, 192
        je ktcc_LBB104_8
        cmp r8d, 188
        je ktcc_LBB104_11
        cmp r8d, 189
        je ktcc_LBB104_10
        cmp r8d, 187
        jne ktcc_LBB104_14
ktcc_LBB104_8:
        mov eax, dword[rcx + 4]
        add rcx, 8
        mov dword[rdx], eax
        mov rax, rcx
        jmp ktcc_LBB104_14
ktcc_LBB104_9:
        lea rax, [rcx + 8]
        movsxd rdi, dword[rcx + 4]
        mov dword[rdx], edi
        mov qword[rdx + 8], rax
        and qword[rdx + 16], 0
        add rdi, 3
        and rdi, -4
        lea rax, [rcx + rdi]
        add rax, 8
        jmp ktcc_LBB104_14
ktcc_LBB104_10:
        push 4
        pop rdi
ktcc_LBB104_11:
        push rbp
        mov rbp, rsp
        shl edi, 2
        xor ecx, ecx
ktcc_LBB104_12:
        mov r8d, dword[rax + rcx]
        mov dword[rdx + rcx], r8d
        add rcx, 4
        cmp edi, ecx
        jne ktcc_LBB104_12
        add rax, rcx
        pop rbp
ktcc_LBB104_14:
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
        je ktcc_LBB105_1
ktcc_LBB105_7:
        mov rax, qword[sym_free_first]
        test rax, rax
        je ktcc_LBB105_8
ktcc_LBB105_11:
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
ktcc_LBB105_1:
        mov rcx, qword[scope_stack_bottom]
        bt r15d, 29
        setae sil
        mov edx, r15d
        and edx, -1610612737
        cmp edx, 268435456
        setl dl
        and dl, sil
ktcc_LBB105_2:
        mov rax, qword[rax]
        test rax, rax
        je ktcc_LBB105_7
        cmp rax, rcx
        je ktcc_LBB105_7
        test dl, dl
        je ktcc_LBB105_6
        cmp dword[rax], r15d
        je ktcc_LBB105_12
ktcc_LBB105_6:
        add rax, 48
        jmp ktcc_LBB105_2
ktcc_LBB105_8:
        mov edi, 8192
        call tcc_malloc
        mov r13, rax
        lea rdi, [sym_pools]
        lea rsi, [nb_sym_pools]
        mov rdx, rax
        call dynarray_add
        xor ecx, ecx
        mov rax, qword[sym_free_first]
ktcc_LBB105_9:
        cmp ecx, 8192
        je ktcc_LBB105_11
        mov qword[r13 + rcx + 40], rax
        lea rax, [rcx + r13]
        add rcx, 64
        jmp ktcc_LBB105_9
ktcc_LBB105_12:
        mov edi, r15d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_72]
        mov rsi, rax
        xor eax, eax
        call tcc_error
check_space:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp edi, 255
        jg ktcc_LBB106_3
        movsxd rcx, edi
        lea rdx, [isidnum_table]
        test byte[rcx + rdx + 1], 1
        je ktcc_LBB106_3
        push 1
        pop rax
        cmp dword[rsi], 0
        jne ktcc_LBB106_4
ktcc_LBB106_3:
        mov dword[rsi], eax
        xor eax, eax
ktcc_LBB106_4:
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
        jge ktcc_LBB107_2
        mov rax, qword[rbx]
        jmp ktcc_LBB107_3
ktcc_LBB107_2:
        lea esi, [r12 + 5]
        mov rdi, rbx
        mov r13, rdx
        call tok_str_realloc
        mov rdx, r13
ktcc_LBB107_3:
        lea r13d, [r12 + 1]
        mov dword[rax + 4*r12], r15d
        lea ecx, [r15 - 179]
        cmp ecx, 4
        jb ktcc_LBB107_11
        lea ecx, [r15 - 183]
        cmp ecx, 2
        jb ktcc_LBB107_15
        lea ecx, [r15 - 185]
        cmp ecx, 2
        jb ktcc_LBB107_12
        lea ecx, [r15 - 190]
        cmp ecx, 2
        jb ktcc_LBB107_12
        cmp r15d, 192
        je ktcc_LBB107_11
        cmp r15d, 188
        je ktcc_LBB107_15
        cmp r15d, 189
        je ktcc_LBB107_16
        cmp r15d, 187
        jne ktcc_LBB107_18
ktcc_LBB107_11:
        mov ecx, dword[rdx]
        add r12d, 2
        movsxd rdx, r13d
        jmp ktcc_LBB107_17
ktcc_LBB107_12:
        movsxd rcx, dword[rdx]
        mov rsi, rcx
        add rsi, 3
        shr rsi, 2
        movsxd r14, r13d
        lea r13, [r14 + rsi]
        inc r13
        movsxd rsi, dword[rbx + 12]
        cmp r13, rsi
        jb ktcc_LBB107_14
        lea esi, [r13 + 1]
        mov rdi, rbx
        mov r15, rdx
        call tok_str_realloc
        mov rdx, r15
        mov ecx, dword[r15]
ktcc_LBB107_14:
        mov dword[rax + 4*r14], ecx
        add r12d, 2
        movsxd rcx, r12d
        lea rdi, [rax + 4*rcx]
        mov rsi, qword[rdx + 8]
        movsxd rdx, dword[rdx]
        call memcpy
        jmp ktcc_LBB107_18
ktcc_LBB107_15:
        mov ecx, dword[rdx]
        lea edi, [r12 + 2]
        movsxd rsi, r13d
        mov dword[rax + 4*rsi], ecx
        mov ecx, dword[rdx + 4]
        add r12d, 3
        movsxd rdx, edi
        jmp ktcc_LBB107_17
ktcc_LBB107_16:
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
ktcc_LBB107_17:
        mov dword[rax + 4*rdx], ecx
        mov r13d, r12d
ktcc_LBB107_18:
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
        jge ktcc_LBB108_2
        mov rax, qword[rbx]
        lea r15d, [r12 + 1]
        jmp ktcc_LBB108_3
ktcc_LBB108_2:
        lea r15d, [r12 + 1]
        mov rdi, rbx
        mov esi, r15d
        call tok_str_realloc
ktcc_LBB108_3:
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
        je ktcc_LBB109_9
        mov edi, ebx
        call define_find
        test rax, rax
        je ktcc_LBB109_9
        mov qword[rbp - 56], r13
        mov rax, qword[rax + 16]
        mov rcx, qword[r15]
        lea rdx, [rbp - 72]
        mov qword[rdx], rax
        lea rax, [rbp - 64]
        mov qword[rax], rcx
        lea r12, [rbp - 44]
        lea r13, [rbp - 112]
ktcc_LBB109_3:
        mov rax, qword[rbp - 72]
        cmp dword[rax], 0
        mov rax, qword[rbp - 64]
        mov eax, dword[rax]
        je ktcc_LBB109_7
        test eax, eax
        je ktcc_LBB109_6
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
        je ktcc_LBB109_3
ktcc_LBB109_6:
        mov r13, qword[rbp - 56]
        jmp ktcc_LBB109_8
ktcc_LBB109_7:
        test eax, eax
        mov r13, qword[rbp - 56]
        je ktcc_LBB109_9
ktcc_LBB109_8:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_73]
        mov rsi, rax
        xor eax, eax
        call tcc_warning
ktcc_LBB109_9:
        lea rdi, [define_stack]
        xor r12d, r12d
        mov esi, ebx
        mov edx, dword[rbp - 48]
        xor ecx, ecx
        call sym_push2
        mov r14, rax
        test r15, r15
        je ktcc_LBB109_11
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
ktcc_LBB109_11:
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
ktcc_LBB110_1:
        mov r14d, eax
        lea eax, [r14 + r14]
        cmp r14d, esi
        jl ktcc_LBB110_1
        mov rax, qword[rbx]
        cmp r14d, ecx
        jle ktcc_LBB110_4
        movsxd rdx, r14d
        shl rdx, 2
        lea rdi, [tokstr_alloc]
        mov rsi, rax
        call tal_realloc_impl
        mov dword[rbx + 12], r14d
        mov qword[rbx], rax
ktcc_LBB110_4:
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
        je ktcc_LBB111_7
        mov rax, rdi
        mov rdi, qword[tcc_state]
        cmp qword[rdi + 288], 0
        je ktcc_LBB111_7
        mov cl, byte[rdi + 284]
        test cl, cl
        je ktcc_LBB111_7
        mov eax, dword[rax]
        cmp eax, 256
        jl ktcc_LBB111_7
        cmp eax, dword[tok_ident]
        jge ktcc_LBB111_7
        mov rsi, qword[kt_file]
        test rsi, rsi
        sete al
        cmp cl, 68
        setne cl
        push 1
        pop rbx
        or cl, al
        jne ktcc_LBB111_7
        dec dword[rsi + 32]
        call pp_line
        mov rax, qword[kt_file]
        mov ecx, dword[rax + 32]
        inc ecx
        mov dword[rax + 32], ecx
        mov dword[rax + 36], ecx
ktcc_LBB111_7:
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
        je ktcc_LBB112_9
        mov edx, dword[rbx + 32]
        mov ecx, dword[rbx + 36]
        mov r15d, edx
        sub r15d, ecx
        mov eax, dword[rax + 280]
        cmp eax, 1
        je ktcc_LBB112_3
        test ecx, ecx
        setne cl
        cmp r15d, 8
        setl sil
        and sil, cl
        cmp sil, 1
        jne ktcc_LBB112_6
ktcc_LBB112_3:
        lea r14, [ktcc_L_str_79]
ktcc_LBB112_4:
        test r15d, r15d
        jle ktcc_LBB112_9
        mov rdi, r14
        call fputs
        dec r15d
        jmp ktcc_LBB112_4
ktcc_LBB112_6:
        lea rcx, [rbx + 60]
        cmp eax, 2
        jne ktcc_LBB112_8
        lea rsi, [ktcc_L_str_80]
        xor eax, eax
        call fprintf
        jmp ktcc_LBB112_9
ktcc_LBB112_8:
        lea rsi, [ktcc_L_str_81]
        lea r8, [ktcc_L_str_16]
        xor eax, eax
        call fprintf
ktcc_LBB112_9:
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
        jne ktcc_LBB113_2
        mov byte[rbx + 40], 3
        jmp ktcc_LBB113_3
ktcc_LBB113_2:
        mov rdi, qword[rbx]
        call tok_str_free
        cmp byte[rbx + 40], 1
        jne ktcc_LBB113_3
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp free
ktcc_LBB113_3:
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
        je ktcc_LBB114_3
        cmp eax, 326
        jne ktcc_LBB114_7
        mov rax, qword[kt_file]
        mov ecx, dword[rax + 32]
        lea rdx, [ktcc_L_str_86]
        lea rbx, [rbp - 288]
        push 32
        pop rsi
        mov rdi, rbx
        xor eax, eax
        call snprintf
        mov r14d, 190
        jmp ktcc_LBB114_5
ktcc_LBB114_3:
        mov rbx, qword[kt_file]
        add rbx, 60
ktcc_LBB114_4:
        mov r14d, 185
ktcc_LBB114_5:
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
ktcc_LBB114_6:
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB114_7:
        and eax, -2
        cmp eax, 328
        jne ktcc_LBB114_10
        lea rbx, [rbp - 328]
        mov rdi, rbx
        call time
        mov rdi, rbx
        call localtime
        cmp dword[tok], 328
        jne ktcc_LBB114_44
        movsxd rax, dword[localtime.tm+16]
        lea rcx, [ab_month_name]
        lea rcx, [rcx + 4*rax]
        mov r8d, dword[localtime.tm+12]
        mov r9d, 1900
        add r9d, dword[localtime.tm+20]
        lea rdx, [ktcc_L_str_87]
        lea rbx, [rbp - 288]
        push 32
        pop rsi
        mov rdi, rbx
        xor eax, eax
        call snprintf
        jmp ktcc_LBB114_4
ktcc_LBB114_10:
        mov rbx, rdx
        mov r15d, dword[parse_flags]
        mov rax, qword[rdx + 16]
        mov qword[rbp - 56], rax
        cmp dword[rdx + 24], 1
        jne ktcc_LBB114_48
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
        jne ktcc_LBB114_45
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
ktcc_LBB114_13:
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 60]
        xor edx, edx
        call next_argstream
        mov eax, dword[tok]
        cmp rax, 32
        ja ktcc_LBB114_15
        mov cl, 1
        bt r13, rax
        jb ktcc_LBB114_16
ktcc_LBB114_15:
        xor ecx, ecx
ktcc_LBB114_16:
        cmp eax, 10
        sete dl
        or dl, cl
        jne ktcc_LBB114_13
        cmp eax, 41
        sete al
ktcc_LBB114_18:
        mov rcx, qword[rbp - 128]
        or rcx, rbx
        sete cl
        test cl, al
        jne ktcc_LBB114_54
        test rbx, rbx
        je ktcc_LBB114_94
        xorps xmm0, xmm0
        movups dqword[rbp - 376], xmm0
        or dword[rbp - 360], -1
        and dword[rbp - 64], 0
        xor r12d, r12d
ktcc_LBB114_21:
        mov r13d, dword[tok]
        test r12d, r12d
        jg ktcc_LBB114_24
        cmp r13d, 44
        je ktcc_LBB114_31
        cmp r13d, 41
        je ktcc_LBB114_38
ktcc_LBB114_24:
        lea eax, [r13 + 1]
        cmp eax, 2
        jb ktcc_LBB114_38
        cmp r13d, 10
        je ktcc_LBB114_30
        cmp r13d, 41
        je ktcc_LBB114_29
        cmp r13d, 40
        jne ktcc_LBB114_35
        inc r12d
        push 40
        jmp ktcc_LBB114_33
ktcc_LBB114_29:
        dec r12d
        push 41
        jmp ktcc_LBB114_33
ktcc_LBB114_30:
        mov dword[tok], 32
        push 32
        jmp ktcc_LBB114_33
ktcc_LBB114_31:
        cmp dword[rbx + 24], 0
        je ktcc_LBB114_38
        push 44
ktcc_LBB114_33:
        pop rax
        mov r13d, eax
ktcc_LBB114_35:
        mov edi, r13d
        mov rsi, r15
        call check_space
        test eax, eax
        jne ktcc_LBB114_37
        mov rdi, r14
        mov esi, r13d
        lea rdx, [tokc]
        call tok_str_add2
ktcc_LBB114_37:
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 60]
        xor edx, edx
        call next_argstream
        jmp ktcc_LBB114_21
ktcc_LBB114_38:
        test r12d, r12d
        jne ktcc_LBB114_95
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
        jne ktcc_LBB114_42
        test rbx, rbx
        je ktcc_LBB114_53
        mov al, 1
        cmp dword[rbx + 24], 0
        jne ktcc_LBB114_18
        jmp ktcc_LBB114_96
ktcc_LBB114_42:
        cmp eax, 44
        je ktcc_LBB114_13
        lea rdi, [ktcc_L_str_77]
        call expect
ktcc_LBB114_44:
        mov ecx, dword[localtime.tm+8]
        mov r8d, dword[localtime.tm+4]
        mov r9d, dword[localtime.tm]
        lea rdx, [ktcc_L_str_88]
        lea rbx, [rbp - 288]
        push 32
        pop rsi
        mov rdi, rbx
        xor eax, eax
        call snprintf
        jmp ktcc_LBB114_4
ktcc_LBB114_45:
        mov r13d, r15d
        mov dword[parse_flags], r15d
        mov esi, dword[tok]
        mov rdi, r12
        call tok_str_add
        test byte[parse_flags], 16
        mov rbx, qword[rbp - 288]
        jne ktcc_LBB114_50
ktcc_LBB114_46:
        mov rdi, rbx
        call tok_str_free
        mov r15d, r13d
ktcc_LBB114_47:
        cmp dword[rbp - 132], 40
        mov rbx, qword[rbp - 112]
        jne ktcc_LBB114_6
ktcc_LBB114_48:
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
        je ktcc_LBB114_6
        mov rdi, qword[rbp - 56]
        call tok_str_free
        jmp ktcc_LBB114_6
ktcc_LBB114_50:
        mov r14d, dword[rbp - 280]
        xor r15d, r15d
        test r14d, r14d
        cmovle r14d, r15d
ktcc_LBB114_51:
        cmp r14, r15
        je ktcc_LBB114_46
        mov esi, dword[rbx + 4*r15]
        mov rdi, r12
        call tok_str_add
        inc r15
        jmp ktcc_LBB114_51
ktcc_LBB114_53:
        mov rax, qword[rbp - 128]
        mov qword[rbp - 96], rax
ktcc_LBB114_54:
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
ktcc_LBB114_55:
        mov dword[rbp - 136], ecx
        mov dword[rbp - 56], r15d
        mov rsi, rbx
        mov rdx, r14
        mov r12, rdi
        call TOK_GET
        mov r15d, dword[rbp - 44]
        cmp r15d, 35
        je ktcc_LBB114_70
        test r15d, r15d
        je ktcc_LBB114_90
        cmp r15d, 256
        jl ktcc_LBB114_85
        mov rdi, qword[rbp - 96]
        mov esi, r15d
        call sym_find2
        test rax, rax
        mov ebx, dword[rbp - 56]
        je ktcc_LBB114_88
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
        jne ktcc_LBB114_64
        mov ecx, ebx
        xor ecx, 202
        mov esi, dword[rbp - 136]
        xor esi, 44
        or esi, ecx
        lea rbx, [rbp - 192]
        jne ktcc_LBB114_66
        cmp dword[rax + 24], 0
        je ktcc_LBB114_66
        cmp dword[rdx], 0
        je ktcc_LBB114_89
        mov rax, qword[rbp - 120]
        dec eax
        mov dword[rbp - 184], eax
        mov ebx, dword[rbp - 56]
ktcc_LBB114_64:
        lea rdi, [rbp - 192]
        mov rsi, qword[rbp - 80]
        xor ecx, ecx
        call macro_subst
        jmp ktcc_LBB114_68
ktcc_LBB114_65:
        mov rdi, rbx
        mov rdx, r14
        call tok_str_add2
ktcc_LBB114_66:
        lea rdi, [rbp - 140]
        mov rsi, r12
        mov rdx, r14
        call TOK_GET
        mov esi, dword[rbp - 140]
        test esi, esi
        jne ktcc_LBB114_65
ktcc_LBB114_67:
        mov ebx, dword[rbp - 56]
ktcc_LBB114_68:
        mov ecx, ebx
        mov rax, qword[rbp - 120]
        cmp dword[rbp - 184], eax
        mov r12d, ebx
        lea rbx, [rbp - 72]
        lea rdi, [rbp - 44]
        jne ktcc_LBB114_55
        lea rdi, [rbp - 192]
        mov esi, 203
        call tok_str_add
        lea rdi, [rbp - 44]
        mov ecx, r12d
        jmp ktcc_LBB114_55
ktcc_LBB114_70:
        mov rdi, r12
        mov rsi, rbx
        mov rdx, r14
        call TOK_GET
        mov r15d, dword[rbp - 44]
        test r15d, r15d
        je ktcc_LBB114_93
        mov rdi, qword[rbp - 96]
        mov esi, r15d
        call sym_find2
        test rax, rax
        je ktcc_LBB114_93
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
ktcc_LBB114_73:
        cmp dword[rax], 0
        je ktcc_LBB114_84
        lea rdi, [rbp - 44]
        mov rsi, r12
        mov rdx, r14
        call TOK_GET
        mov r15d, dword[rbp - 44]
        lea eax, [r15 - 205]
        cmp eax, -3
        ja ktcc_LBB114_76
        mov edi, r15d
        lea rsi, [rbp - 88]
        call check_space
        test eax, eax
        je ktcc_LBB114_77
ktcc_LBB114_76:
        mov rax, qword[rbp - 104]
        jmp ktcc_LBB114_73
ktcc_LBB114_77:
        mov edi, r15d
        mov rsi, r14
        call get_tok_str
        mov rbx, rax
ktcc_LBB114_78:
        movsx esi, byte[rbx]
        test esi, esi
        je ktcc_LBB114_76
        cmp r15d, 191
        jne ktcc_LBB114_82
        cmp sil, 39
        je ktcc_LBB114_82
        mov rdi, r13
        call add_char
        jmp ktcc_LBB114_83
ktcc_LBB114_82:
        mov rdi, r13
        call cstr_ccat
ktcc_LBB114_83:
        inc rbx
        jmp ktcc_LBB114_78
ktcc_LBB114_84:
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
        jmp ktcc_LBB114_86
ktcc_LBB114_85:
        lea rdi, [rbp - 192]
        mov esi, r15d
        mov rdx, r14
        call tok_str_add2
ktcc_LBB114_86:
        mov ecx, dword[rbp - 56]
ktcc_LBB114_87:
        lea rbx, [rbp - 72]
        lea rdi, [rbp - 44]
        jmp ktcc_LBB114_55
ktcc_LBB114_88:
        lea rdi, [rbp - 192]
        mov esi, r15d
        call tok_str_add
        mov ecx, ebx
        jmp ktcc_LBB114_87
ktcc_LBB114_89:
        mov rax, qword[rbp - 120]
        add eax, -2
        mov dword[rbp - 184], eax
        jmp ktcc_LBB114_67
ktcc_LBB114_90:
        lea rbx, [rbp - 192]
        mov rdi, rbx
        xor esi, esi
        call tok_str_add
        mov rax, qword[rbx]
        mov qword[rbp - 56], rax
        mov r12, qword[rbp - 200]
        mov r15d, dword[rbp - 84]
        mov r14, qword[rbp - 96]
ktcc_LBB114_91:
        test r14, r14
        je ktcc_LBB114_47
        mov rdi, qword[r14 + 16]
        mov rbx, qword[r14 + 48]
        call tok_str_free
        mov rax, qword[sym_free_first]
        mov qword[r14 + 40], rax
        mov qword[sym_free_first], r14
        mov r14, rbx
        jmp ktcc_LBB114_91
ktcc_LBB114_93:
        lea rdi, [ktcc_L_str_92]
        call expect
ktcc_LBB114_94:
        mov rax, qword[rbp - 112]
        mov edi, dword[rax]
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_89]
        jmp ktcc_LBB114_97
ktcc_LBB114_95:
        lea rdi, [ktcc_L_str_78]
        call expect
ktcc_LBB114_96:
        mov rax, qword[rbp - 112]
        mov edi, dword[rax]
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_90]
ktcc_LBB114_97:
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
        je ktcc_LBB116_5
ktcc_LBB116_1:
        mov rax, qword[rdi + 16]
        cmp rax, rsi
        ja ktcc_LBB116_6
        mov rcx, qword[rdi + 8]
        add rcx, rax
        cmp rsi, rcx
        jb ktcc_LBB116_3
ktcc_LBB116_6:
        mov rdi, qword[rdi + 40]
        test rdi, rdi
        jne ktcc_LBB116_1
        mov rdi, rsi
        pop rbp
        jmp free
ktcc_LBB116_3:
        dec qword[rdi + 32]
        jne ktcc_LBB116_5
        mov qword[rdi + 24], rax
ktcc_LBB116_5:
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
ktcc_LBB117_1:
        mov r13, qword[macro_ptr]
        test r13, r13
        je ktcc_LBB117_15
        mov esi, dword[r13]
        test rbx, rbx
        je ktcc_LBB117_8
ktcc_LBB117_3:
        add r13, 4
        cmp esi, 32
        ja ktcc_LBB117_6
        mov eax, esi
        bt r12, rax
        jae ktcc_LBB117_6
        mov rdi, rbx
        call tok_str_add
        mov esi, dword[r13]
        jmp ktcc_LBB117_3
ktcc_LBB117_6:
        test r14d, r14d
        je ktcc_LBB117_30
        test esi, esi
        jne ktcc_LBB117_30
        jmp ktcc_LBB117_10
ktcc_LBB117_8:
        test r14d, r14d
        je ktcc_LBB117_29
        test esi, esi
        jne ktcc_LBB117_29
ktcc_LBB117_10:
        call end_macro
        mov rax, r15
ktcc_LBB117_11:
        mov rax, qword[rax]
        test rax, rax
        je ktcc_LBB117_1
        cmp dword[rax], 0
        jne ktcc_LBB117_14
        add rax, 48
        jmp ktcc_LBB117_11
ktcc_LBB117_14:
        and dword[rax], 0
        jmp ktcc_LBB117_1
ktcc_LBB117_15:
        call handle_eob
        mov dword[kt_ch], eax
        test rbx, rbx
        je ktcc_LBB117_29
        mov esi, eax
        push 32
        pop r14
ktcc_LBB117_17:
        lea eax, [rsi - 9]
        cmp eax, 5
        jae ktcc_LBB117_18
ktcc_LBB117_28:
        mov rdi, rbx
        call tok_str_add
        call minp
        mov esi, dword[kt_ch]
        jmp ktcc_LBB117_17
ktcc_LBB117_18:
        cmp esi, 32
        je ktcc_LBB117_28
        cmp esi, 47
        jne ktcc_LBB117_30
        mov rax, qword[kt_file]
        mov rdi, qword[rax]
        movzx eax, byte[rdi + 1]
        inc rdi
        cmp eax, 92
        jne ktcc_LBB117_22
        call handle_stray1
        mov rcx, qword[kt_file]
        mov rdi, qword[rcx]
ktcc_LBB117_22:
        cmp eax, 42
        je ktcc_LBB117_25
        cmp eax, 47
        jne ktcc_LBB117_24
        xor esi, esi
        call parse_line_comment
        jmp ktcc_LBB117_27
ktcc_LBB117_25:
        xor esi, esi
        call parse_comment
ktcc_LBB117_27:
        dec rax
        mov rcx, qword[kt_file]
        mov qword[rcx], rax
        mov dword[kt_ch], 32
        mov esi, r14d
        jmp ktcc_LBB117_28
ktcc_LBB117_29:
        call next_nomacro_spc
        mov esi, dword[tok]
        jmp ktcc_LBB117_30
ktcc_LBB117_24:
        mov esi, dword[kt_ch]
ktcc_LBB117_30:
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
        lea rdi, [ktcc_L_str_91]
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
        jne ktcc_LBB119_2
        mov r15, rdi
ktcc_LBB119_23:
        mov qword[rbp - 56], 0
        jmp ktcc_LBB119_25
ktcc_LBB119_2:
        mov rbx, rdx
        lea r14, [rbp - 64]
        mov qword[r14], rdx
        lea r15, [rbp - 44]
        lea r12, [rbp - 192]
ktcc_LBB119_3:
        mov rdi, r15
        mov rsi, r14
        mov rdx, r12
        call TOK_GET
        mov eax, dword[rbp - 44]
        cmp eax, 202
        je ktcc_LBB119_6
        test eax, eax
        jne ktcc_LBB119_3
        mov qword[rbp - 56], 0
        mov r15, qword[rbp - 80]
        jmp ktcc_LBB119_25
ktcc_LBB119_6:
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
ktcc_LBB119_7:
        mov r15, qword[rbp - 80]
ktcc_LBB119_8:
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
        je ktcc_LBB119_8
        test r13d, r13d
        je ktcc_LBB119_22
        mov r15d, dword[rbp - 152]
        mov esi, dword[rbp - 56]
ktcc_LBB119_11:
        mov rax, qword[rbp - 64]
        cmp dword[rax], 202
        jne ktcc_LBB119_21
        test esi, esi
        cmovns r15d, esi
ktcc_LBB119_13:
        mov ecx, dword[rax + 4]
        add rax, 4
        cmp ecx, 204
        je ktcc_LBB119_13
        test ecx, ecx
        je ktcc_LBB119_19
        cmp ecx, 58
        je ktcc_LBB119_19
        cmp ecx, 202
        jne ktcc_LBB119_17
ktcc_LBB119_19:
        mov qword[rbp - 64], rax
        mov eax, r13d
ktcc_LBB119_20:
        mov r13d, eax
        jmp ktcc_LBB119_11
ktcc_LBB119_17:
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
        je ktcc_LBB119_20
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
        jmp ktcc_LBB119_20
ktcc_LBB119_21:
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
        jmp ktcc_LBB119_7
ktcc_LBB119_22:
        lea rbx, [rbp - 160]
        mov rdi, rbx
        xor esi, esi
        call tok_str_add
        mov rax, qword[rbx]
        test rax, rax
        je ktcc_LBB119_23
        mov qword[rbp - 56], rax
        mov qword[rbp - 88], rax
ktcc_LBB119_25:
        mov r12b, 1
        lea r14, [rbp - 160]
        lea r13, [rbp - 224]
ktcc_LBB119_26:
        lea rdi, [rbp - 44]
        lea rsi, [rbp - 88]
        lea rdx, [rbp - 192]
        call TOK_GET
        mov ebx, dword[rbp - 44]
        test ebx, ebx
        je ktcc_LBB119_46
        cmp ebx, 256
        setl al
        not r12b
        or r12b, al
        test r12b, 1
        jne ktcc_LBB119_41
        mov edi, ebx
        call define_find
        test rax, rax
        je ktcc_LBB119_43
        mov r12, rax
        mov r15, qword[rbp - 104]
        mov rdi, qword[r15]
        mov esi, ebx
        call sym_find2
        test rax, rax
        je ktcc_LBB119_31
        mov r15, qword[rbp - 80]
        mov rdi, r15
        mov esi, 204
        xor edx, edx
        call tok_str_add2
        jmp ktcc_LBB119_43
ktcc_LBB119_41:
        cmp ebx, 92
        jne ktcc_LBB119_43
        test byte[parse_flags], 32
        je ktcc_LBB119_49
ktcc_LBB119_43:
        mov edi, ebx
        lea rsi, [rbp - 68]
        call check_space
        test eax, eax
        jne ktcc_LBB119_45
        mov rdi, r15
        mov esi, ebx
        lea rdx, [rbp - 192]
        call tok_str_add2
ktcc_LBB119_45:
        cmp ebx, 204
        setne r12b
        jmp ktcc_LBB119_26
ktcc_LBB119_31:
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
        je ktcc_LBB119_46
        mov rax, qword[macro_ptr]
        mov qword[rbp - 88], rax
        call end_macro
        movsxd rcx, dword[rbx + 8]
        test rcx, rcx
        mov r15, rbx
        je ktcc_LBB119_33
        mov rax, qword[r15]
        lea rbx, [rax + 4*rcx]
        mov qword[rbp - 224], rax
        and dword[rbp - 64], 0
        lea r12, [rbp - 64]
ktcc_LBB119_35:
        cmp rax, rbx
        jae ktcc_LBB119_37
        mov rdi, r12
        mov rsi, r13
        mov rdx, r14
        call TOK_GET
        mov rax, qword[rbp - 224]
        jmp ktcc_LBB119_35
ktcc_LBB119_37:
        mov ecx, dword[rbp - 64]
        cmp rcx, 32
        ja ktcc_LBB119_39
        mov rax, 4294973952
        bt rax, rcx
        push 1
        pop rax
        jb ktcc_LBB119_40
ktcc_LBB119_39:
        xor eax, eax
        cmp ecx, 13
        sete al
        jmp ktcc_LBB119_40
ktcc_LBB119_33:
        xor eax, eax
ktcc_LBB119_40:
        mov dword[rbp - 68], eax
        mov r12b, 1
        jmp ktcc_LBB119_26
ktcc_LBB119_46:
        mov rdi, qword[rbp - 56]
        test rdi, rdi
        je ktcc_LBB119_48
        call tok_str_free
ktcc_LBB119_48:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB119_49:
        lea rdi, [ktcc_L_str_52]
        xor eax, eax
        call tcc_error
sym_find2:
        push rbp
        mov rbp, rsp
        mov rax, rdi
ktcc_LBB120_1:
        test rax, rax
        je ktcc_LBB120_2
        mov ecx, dword[rax]
        cmp ecx, esi
        je ktcc_LBB120_3
        cmp ecx, -1
        je ktcc_LBB120_2
        mov rax, qword[rax + 48]
        jmp ktcc_LBB120_1
ktcc_LBB120_2:
        xor eax, eax
ktcc_LBB120_3:
        pop rbp
        ret
bn_lshift:
        push rbp
        mov rbp, rsp
        push 32
        pop rax
        sub eax, esi
        xor r8d, r8d
ktcc_LBB121_1:
        cmp r8, 2
        je ktcc_LBB121_3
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
        jmp ktcc_LBB121_1
ktcc_LBB121_3:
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
        je ktcc_LBB122_2
        movsxd rcx, eax
        mov dword[rbx + 16], eax
        lea rdx, [rbp - 48]
        mov qword[rdx], rcx
        mov rdi, rbx
        mov esi, 192
        call tok_str_add2
ktcc_LBB122_2:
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
        jne ktcc_LBB123_2
        mov ebx, dword[rax + 32]
        call vpop
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ktcc_LBB123_2:
        lea rdi, [ktcc_L_str_102]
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
        jne ktcc_LBB125_3
        test byte[nocode_wanted], 1
        jne ktcc_LBB125_3
        mov edi, 55517
        call o
        mov rbx, qword[vtop]
        jmp ktcc_LBB125_5
ktcc_LBB125_3:
        and eax, 62
        cmp ax, 52
        jne ktcc_LBB125_5
        mov edi, dword[rbx + 32]
        call gsym
ktcc_LBB125_5:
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
        jne ktcc_LBB126_40
        call next
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
        and ecx, 831
        cmp cx, 48
        jne ktcc_LBB126_6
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
        je ktcc_LBB126_19
        cmp dword[tok], 58
        je ktcc_LBB126_5
        call vpop
        call gexpr
ktcc_LBB126_5:
        push 58
        pop rdi
        call skip
        mov byte[nocode_wanted], 1
        call expr_cond
        call vpop
        and r14b, 1
        mov byte[nocode_wanted], r14b
        jmp ktcc_LBB126_40
ktcc_LBB126_6:
        lea rcx, [__vstack+80]
        push 2
        pop r15
        cmp rax, rcx
        je ktcc_LBB126_8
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
ktcc_LBB126_8:
        cmp dword[tok], 58
        jne ktcc_LBB126_10
        call gv_dup
        push 1
        pop rdi
        xor esi, esi
        call gvtst
        mov r14d, eax
        jmp ktcc_LBB126_11
ktcc_LBB126_10:
        push 1
        pop rdi
        xor esi, esi
        call gvtst
        mov r14d, eax
        call gexpr
ktcc_LBB126_11:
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
        ja ktcc_LBB126_41
        mov edx, 34560
        bt edx, eax
        jae ktcc_LBB126_41
ktcc_LBB126_13:
        cmp eax, 10
        sete dl
        cmp ecx, 10
        sete sil
        or sil, dl
        cmp sil, 1
        jne ktcc_LBB126_17
        mov dword[rbp - 64], 10
        push 10
ktcc_LBB126_15:
        pop r12
ktcc_LBB126_16:
        mov ebx, dword[rbp - 44]
        jmp ktcc_LBB126_24
ktcc_LBB126_17:
        cmp eax, 9
        sete al
        cmp ecx, 9
        sete cl
        or cl, al
        cmp cl, 1
        mov ebx, dword[rbp - 44]
        jne ktcc_LBB126_22
        mov dword[rbp - 64], 9
        push 9
        jmp ktcc_LBB126_23
ktcc_LBB126_19:
        call vpop
        cmp dword[tok], 58
        je ktcc_LBB126_21
        mov byte[nocode_wanted], 1
        call gexpr
        call vpop
        and r14b, 1
        mov byte[nocode_wanted], r14b
ktcc_LBB126_21:
        push 58
        pop rdi
        call skip
        call expr_cond
        jmp ktcc_LBB126_40
ktcc_LBB126_22:
        mov dword[rbp - 64], 8
        push 8
ktcc_LBB126_23:
        pop r12
ktcc_LBB126_24:
        test byte[r14 + 17], 1
        je ktcc_LBB126_26
        test byte[rbp - 143], 1
        jne ktcc_LBB126_27
ktcc_LBB126_26:
        xor r13d, r13d
        jmp ktcc_LBB126_28
ktcc_LBB126_27:
        mov eax, r12d
        and eax, 15
        cmp eax, 7
        sete r13b
ktcc_LBB126_28:
        lea rdi, [rbp - 64]
        call gen_cast
        mov rdi, qword[vtop]
        test r13b, r13b
        je ktcc_LBB126_30
        call mk_pointer
        jmp ktcc_LBB126_31
ktcc_LBB126_30:
        mov eax, dword[rdi]
        and eax, 15
        cmp eax, 7
        jne ktcc_LBB126_32
ktcc_LBB126_31:
        call gaddrof
ktcc_LBB126_32:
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
        je ktcc_LBB126_34
        call mk_pointer
        jmp ktcc_LBB126_35
ktcc_LBB126_34:
        mov eax, dword[rdi]
        and eax, 15
        cmp eax, 7
        jne ktcc_LBB126_36
ktcc_LBB126_35:
        call gaddrof
ktcc_LBB126_36:
        mov edi, r12d
        call gv
        cmp r14d, eax
        je ktcc_LBB126_38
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
ktcc_LBB126_38:
        mov rax, qword[vtop]
        mov word[rax + 16], r14w
        mov edi, r15d
        call gsym
        test r13b, r13b
        je ktcc_LBB126_40
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp indir
ktcc_LBB126_40:
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB126_41:
        cmp ecx, 15
        ja ktcc_LBB126_43
        mov edx, 34560
        bt edx, ecx
        jb ktcc_LBB126_13
ktcc_LBB126_43:
        cmp eax, 12
        sete dl
        cmp ecx, 12
        sete sil
        or sil, dl
        cmp sil, 1
        jne ktcc_LBB126_46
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
ktcc_LBB126_45:
        mov dword[rbp - 64], r12d
        jmp ktcc_LBB126_16
ktcc_LBB126_46:
        lea r13, [r14 + 4]
        cmp eax, 4
        sete dl
        cmp ecx, 4
        sete sil
        or sil, dl
        cmp sil, 1
        jne ktcc_LBB126_49
        mov rdi, r14
        call is_null_pointer
        test eax, eax
        je ktcc_LBB126_54
        mov r12d, ebx
        mov dword[rbp - 64], ebx
        mov rax, qword[rbp - 80]
        mov qword[rbp - 60], rax
        mov eax, dword[rbp - 72]
        mov dword[rbp - 52], eax
        jmp ktcc_LBB126_16
ktcc_LBB126_49:
        cmp eax, 6
        sete dl
        cmp ecx, 6
        sete sil
        or sil, dl
        cmp sil, 1
        jne ktcc_LBB126_52
        lea rcx, [rbp - 60]
        cmp eax, 6
        jne ktcc_LBB126_55
ktcc_LBB126_51:
        mov r12d, ebx
        mov dword[rbp - 64], ebx
        mov eax, dword[rbp - 72]
        mov dword[rcx + 8], eax
        mov rax, qword[rbp - 80]
        jmp ktcc_LBB126_56
ktcc_LBB126_52:
        cmp eax, 7
        sete dl
        cmp ecx, 7
        sete sil
        or sil, dl
        cmp sil, 1
        jne ktcc_LBB126_57
        lea rcx, [rbp - 60]
        cmp eax, 7
        je ktcc_LBB126_51
        jmp ktcc_LBB126_55
ktcc_LBB126_54:
        lea rdi, [rbp - 160]
        call is_null_pointer
        lea rcx, [rbp - 60]
        test eax, eax
        je ktcc_LBB126_51
ktcc_LBB126_55:
        mov dword[rbp - 64], r12d
        mov eax, dword[r13 + 8]
        mov dword[rcx + 8], eax
        mov rax, qword[r13]
ktcc_LBB126_56:
        mov qword[rcx], rax
        jmp ktcc_LBB126_16
ktcc_LBB126_57:
        cmp eax, 3
        sete al
        cmp ecx, 3
        sete cl
        or cl, al
        cmp cl, 1
        jne ktcc_LBB126_59
        mov dword[rbp - 64], 3
        push 3
        jmp ktcc_LBB126_15
ktcc_LBB126_59:
        and ebx, 31
        cmp ebx, 16
        sete al
        and r12d, 31
        cmp r12d, 16
        sete cl
        or cl, al
        movzx r12d, cl
        shl r12d, 4
        jmp ktcc_LBB126_45
expr_lor:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        call expr_land
        cmp dword[tok], 161
        jne ktcc_LBB127_6
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        and eax, 831
        cmp ax, 48
        jne ktcc_LBB127_7
        lea rbx, [rbp - 40]
        mov dword[rbx], 11
        and dword[rbp - 24], 0
        call next
        mov rdi, rbx
        call gen_cast
        mov rax, qword[vtop]
        cmp qword[rax + 32], 0
        je ktcc_LBB127_4
        mov bl, byte[nocode_wanted]
        mov byte[nocode_wanted], 1
        call expr_lor
        call vpop
        mov byte[nocode_wanted], bl
        jmp ktcc_LBB127_5
ktcc_LBB127_7:
        push 1
        pop rdi
        call save_regs
        xor ebx, ebx
ktcc_LBB127_8:
        xor edi, edi
        mov esi, ebx
        call gvtst
        mov ebx, eax
        cmp dword[tok], 161
        jne ktcc_LBB127_10
        call next
        call expr_land
        jmp ktcc_LBB127_8
ktcc_LBB127_10:
        push 52
        pop rdi
        mov esi, ebx
        add rsp, 40
        pop rbx
        pop rbp
        jmp vseti
ktcc_LBB127_4:
        call vpop
        call expr_lor
        lea rdi, [rbp - 40]
        call gen_cast
ktcc_LBB127_5:
        lea rdi, [rbp - 24]
        call gen_cast
ktcc_LBB127_6:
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
ktcc_LCPI129_0:
        dq 6881500230622117888
        align 4
ktcc_LCPI129_1:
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
        jae ktcc_LBB129_2
        and eax, 64511
        mov word[r15 + 16], ax
        mov edi, dword[r15]
        call force_charshort_cast
        mov r15, qword[vtop]
ktcc_LBB129_2:
        mov ecx, dword[r15]
        test cl, 64
        je ktcc_LBB129_5
        test byte[nocode_wanted], 1
        jne ktcc_LBB129_5
        push 1
        pop rdi
        call gv
        mov r15, qword[vtop]
        mov ecx, dword[r15]
ktcc_LBB129_5:
        mov qword[rbp - 56], rbx
        mov eax, dword[rbx]
        mov r14d, eax
        and r14d, 31
        mov ebx, ecx
        and ebx, 31
        cmp ebx, r14d
        jne ktcc_LBB129_9
        and eax, 15
        cmp eax, 4
        jne ktcc_LBB129_46
        movzx ebx, word[r15 + 16]
        bt ebx, 8
        jb ktcc_LBB129_46
        and ebx, 36607
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 8]
        mov edi, dword[rax + 24]
        call lvalue_type
        and eax, 28672
        or eax, ebx
        mov word[r15 + 16], ax
        jmp ktcc_LBB129_46
ktcc_LBB129_9:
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
        jne ktcc_LBB129_13
        cmp ebx, 9
        je ktcc_LBB129_19
        cmp ebx, 8
        jne ktcc_LBB129_21
        fld dword[r15 + 32]
        jmp ktcc_LBB129_20
ktcc_LBB129_13:
        cmp r14d, 11
        jne ktcc_LBB129_16
        cmp r9w, 560
        jne ktcc_LBB129_16
        mov word[r15 + 16], 48
        mov qword[r15 + 32], 1
        jmp ktcc_LBB129_46
ktcc_LBB129_16:
        cmp byte[nocode_wanted], 0
        jne ktcc_LBB129_46
        or r8b, dil
        and dl, r8b
        cmp dl, 1
        jne ktcc_LBB129_32
        mov edi, r14d
        call gen_cvt_ftof
        jmp ktcc_LBB129_46
ktcc_LBB129_19:
        fld qword[r15 + 32]
ktcc_LBB129_20:
        fstp tbyte[r15 + 32]
ktcc_LBB129_21:
        cmp r12d, 15
        ja ktcc_LBB129_28
        mov edi, 34560
        bt edi, r12d
        jae ktcc_LBB129_28
        cmp esi, 3
        jb ktcc_LBB129_42
        cmp r13d, 15
        je ktcc_LBB129_42
        and ecx, 16
        shr ecx, 4
        cmp r13d, 12
        jne ktcc_LBB129_30
        mov rax, qword[r15 + 32]
        test rax, rax
        setns dl
        or dl, cl
        cmp dl, 1
        jne ktcc_LBB129_38
        mov qword[rbp - 96], rax
        xor ecx, ecx
        test rax, rax
        sets cl
        fild qword[rbp - 96]
        lea rax, [ktcc_LCPI129_0]
        fadd dword[rax + 4*rcx]
        jmp ktcc_LBB129_41
ktcc_LBB129_28:
        cmp r14d, 28
        setne sil
        xor dl, 1
        or sil, dl
        jne ktcc_LBB129_36
        fld tbyte[r15 + 32]
        fld dword[ktcc_LCPI129_1]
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
        jmp ktcc_LBB129_59
ktcc_LBB129_30:
        mov rax, qword[r15 + 32]
        test rax, -2147483648
        sete dl
        or dl, cl
        cmp dl, 1
        jne ktcc_LBB129_39
        mov eax, eax
        mov qword[rbp - 80], rax
        fild qword[rbp - 80]
        jmp ktcc_LBB129_41
ktcc_LBB129_32:
        cmp r12d, 15
        ja ktcc_LBB129_63
        mov eax, 34560
        bt eax, r12d
        jae ktcc_LBB129_63
        cmp ebx, 28
        jne ktcc_LBB129_47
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
        jmp ktcc_LBB129_46
ktcc_LBB129_36:
        cmp r14d, 11
        setne sil
        or sil, dl
        jne ktcc_LBB129_52
        fld tbyte[r15 + 32]
        fldz
        fucomip st1
        fstp st0
        setp al
        setne cl
        or cl, al
        movzx eax, cl
ktcc_LBB129_59:
        mov qword[r15 + 32], rax
        jmp ktcc_LBB129_46
ktcc_LBB129_38:
        xor ecx, ecx
        neg rax
        mov qword[rbp - 104], rax
        sets cl
        fild qword[rbp - 104]
        lea rax, [ktcc_LCPI129_0]
        fadd dword[rax + 4*rcx]
        jmp ktcc_LBB129_40
ktcc_LBB129_39:
        neg eax
        mov qword[rbp - 88], rax
        fild qword[rbp - 88]
ktcc_LBB129_40:
        fchs
ktcc_LBB129_41:
        fstp tbyte[r15 + 32]
ktcc_LBB129_42:
        cmp r14d, 9
        je ktcc_LBB129_45
        cmp r14d, 8
        jne ktcc_LBB129_46
        fld tbyte[r15 + 32]
        fstp dword[r15 + 32]
        jmp ktcc_LBB129_46
ktcc_LBB129_45:
        fld tbyte[r15 + 32]
        fstp qword[r15 + 32]
ktcc_LBB129_46:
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
ktcc_LBB129_47:
        cmp r12d, 10
        jne ktcc_LBB129_60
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
        je ktcc_LBB129_51
        and ecx, 31
        mov r15d, 2360539
        cmp ecx, 16
        jne ktcc_LBB129_51
        push 106
        pop rdi
        call o
        xor edi, edi
        call g
        mov r14d, 281314120
        mov rax, qword[vtop]
        mov r15d, 2370783
ktcc_LBB129_51:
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
        jmp ktcc_LBB129_46
ktcc_LBB129_52:
        cmp r13d, 15
        ja ktcc_LBB129_72
        mov edx, 34560
        bt edx, r13d
        jae ktcc_LBB129_72
        fld tbyte[r15 + 32]
        fld dword[ktcc_LCPI129_1]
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
ktcc_LBB129_55:
        mov qword[r15 + 32], rcx
ktcc_LBB129_56:
        cmp r14d, 28
        je ktcc_LBB129_46
        cmp r14d, 11
        jne ktcc_LBB129_67
        xor eax, eax
        cmp qword[r15 + 32], 0
        setne al
        jmp ktcc_LBB129_59
ktcc_LBB129_60:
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
        jne ktcc_LBB129_62
        push 72
        pop rdi
        call o
ktcc_LBB129_62:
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
        jmp ktcc_LBB129_46
ktcc_LBB129_63:
        cmp r13d, 15
        ja ktcc_LBB129_78
        mov eax, 34560
        bt eax, r13d
        jae ktcc_LBB129_78
        cmp r14d, 11
        jne ktcc_LBB129_70
ktcc_LBB129_66:
        xor edi, edi
        call vpushi
        mov edi, 149
        call gen_op
        jmp ktcc_LBB129_46
ktcc_LBB129_67:
        mov ecx, eax
        and ecx, 23
        cmp ecx, 4
        je ktcc_LBB129_46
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
        jne ktcc_LBB129_46
        shr ecx, 1
        inc ecx
        and ecx, edx
        neg rcx
        or rcx, rdx
        mov qword[r15 + 32], rcx
        jmp ktcc_LBB129_46
ktcc_LBB129_70:
        xor ebx, ebx
        cmp r12d, 12
        cmove ebx, r14d
        cmp r14d, 16
        cmove ebx, r14d
        cmp ebx, 28
        jne ktcc_LBB129_76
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
        jmp ktcc_LBB129_46
ktcc_LBB129_72:
        cmp ebx, 28
        je ktcc_LBB129_56
        test cl, 16
        jne ktcc_LBB129_90
        and ecx, 7
        cmp ecx, 4
        je ktcc_LBB129_56
        mov rcx, qword[r15 + 32]
        mov edx, ecx
        and ecx, -2147483648
        neg rcx
        or rcx, rdx
        jmp ktcc_LBB129_55
ktcc_LBB129_76:
        cmp r13d, 10
        jne ktcc_LBB129_84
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
        jmp ktcc_LBB129_86
ktcc_LBB129_78:
        cmp r12d, 12
        ja ktcc_LBB129_91
        mov eax, 4176
        bt eax, r12d
        jae ktcc_LBB129_91
        cmp r13d, 12
        ja ktcc_LBB129_82
        bt eax, r13d
        jb ktcc_LBB129_46
ktcc_LBB129_82:
        push 1
        pop rdi
        call gv
        cmp ebx, 16
        je ktcc_LBB129_46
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
        jmp ktcc_LBB129_46
ktcc_LBB129_84:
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
        je ktcc_LBB129_87
        cmp r13d, 9
        jne ktcc_LBB129_99
ktcc_LBB129_86:
        mov edi, 242
ktcc_LBB129_87:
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
        jne ktcc_LBB129_46
        mov rcx, qword[rbp - 56]
        test byte[rcx], 31
        je ktcc_LBB129_46
        and dword[rax], 0
        mov rdi, qword[rbp - 56]
        call gen_cast
        jmp ktcc_LBB129_46
ktcc_LBB129_90:
        and dword[r15 + 36], 0
        jmp ktcc_LBB129_56
ktcc_LBB129_91:
        cmp r14d, 11
        je ktcc_LBB129_66
        lea eax, [r12 - 1]
        cmp eax, 2
        jae ktcc_LBB129_96
        cmp ebx, 4
        jne ktcc_LBB129_95
        and dword[r15], 0
        lea rdi, [ktcc_L_str_291]
        xor eax, eax
        call tcc_warning
ktcc_LBB129_95:
        mov edi, r14d
        call force_charshort_cast
        jmp ktcc_LBB129_46
ktcc_LBB129_96:
        test r12d, r12d
        jne ktcc_LBB129_46
        cmp ebx, 12
        jne ktcc_LBB129_46
        call lexpand
        call vpop
        jmp ktcc_LBB129_46
ktcc_LBB129_99:
        call abort
gexpr:
        push rbp
        mov rbp, rsp
ktcc_LBB130_1:
        call expr_eq
        cmp dword[tok], 44
        jne ktcc_LBB130_3
        call vpop
        call next
        jmp ktcc_LBB130_1
ktcc_LBB130_3:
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
        jne ktcc_LBB131_1
        add rsp, 8
        pop rbx
        pop rbp
        jmp next
ktcc_LBB131_1:
        lea rsi, [tokc]
        call get_tok_str
        lea rdi, [ktcc_L_str_292]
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
        jne ktcc_LBB132_9
        and eax, 15
        cmp eax, 15
        ja ktcc_LBB132_11
        mov ecx, 34560
        bt ecx, eax
        jae ktcc_LBB132_11
        movzx ecx, word[r15 + 16]
        mov eax, ecx
        and eax, 319
        cmp ax, 48
        jne ktcc_LBB132_12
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
        jne ktcc_LBB132_6
        movzx eax, word[r15 + 40]
        mov dword[r15 + 40], eax
        and dword[r15 + 44], 0
ktcc_LBB132_6:
        movsxd rsi, r14d
        call section_ptr_add
        mov ecx, r14d
        sar ecx, 2
        mov rdi, qword[vtop]
        xor edx, edx
        test ecx, ecx
        cmovle ecx, edx
ktcc_LBB132_7:
        cmp rcx, rdx
        je ktcc_LBB132_10
        mov esi, dword[rdi + 4*rdx + 32]
        mov dword[rax + 4*rdx], esi
        inc rdx
        jmp ktcc_LBB132_7
ktcc_LBB132_9:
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
ktcc_LBB132_10:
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
        jmp ktcc_LBB132_12
ktcc_LBB132_11:
        movzx ecx, word[r15 + 16]
ktcc_LBB132_12:
        mov r14d, ecx
        and r14d, 63
        cmp ebx, 4
        jne ktcc_LBB132_14
        push 16
        pop r12
        jmp ktcc_LBB132_15
ktcc_LBB132_14:
        mov eax, ebx
        and eax, 2
        cmp eax, 1
        push 2
        pop rax
        sbb eax, 0
        cmp ebx, 4096
        mov r12d, 8192
        cmovne r12d, eax
ktcc_LBB132_15:
        cmp r14w, 48
        setae al
        shr ecx, 8
        and ecx, 1
        or cl, al
        jne ktcc_LBB132_20
        mov ecx, r14d
        lea rax, [reg_classes]
        test dword[rax + 4*rcx], ebx
        je ktcc_LBB132_20
        mov ecx, dword[r15]
        and ecx, 15
        cmp ecx, 15
        je ktcc_LBB132_19
        cmp ecx, 14
        jne ktcc_LBB132_36
ktcc_LBB132_19:
        movzx ecx, word[r15 + 18]
        test dword[rax + 4*rcx], r12d
        jne ktcc_LBB132_36
ktcc_LBB132_20:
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
        jne ktcc_LBB132_24
        xor eax, eax
        cmp ecx, 14
        sete cl
        cmp r14d, 47
        jg ktcc_LBB132_28
        test byte[rsi + 17], 1
        jne ktcc_LBB132_28
        mov edi, r14d
        call kt_load
        call vdup
        mov rax, qword[vtop]
        mov word[rax - 64], r14w
        movzx ecx, word[rax - 62]
        mov word[rax + 16], cx
        jmp ktcc_LBB132_29
ktcc_LBB132_24:
        movzx eax, word[rsi + 16]
        mov edx, eax
        shr edx, 8
        add ecx, -11
        cmp ecx, -3
        setb cl
        and cl, dl
        cmp cl, 1
        jne ktcc_LBB132_30
        test al, 64
        jne ktcc_LBB132_31
        bt eax, 12
        jb ktcc_LBB132_32
        bt eax, 13
        push 2
        pop rcx
        cmovae ecx, r13d
        jmp ktcc_LBB132_34
ktcc_LBB132_28:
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
ktcc_LBB132_29:
        mov edi, r12d
        call get_reg
        mov ebx, eax
        mov rsi, qword[vtop]
        mov edi, eax
        call kt_load
        call vpop
        mov r15, qword[vtop]
        mov word[r15 + 18], bx
        jmp ktcc_LBB132_35
ktcc_LBB132_30:
        mov edi, r14d
        call kt_load
        mov r15, qword[vtop]
        jmp ktcc_LBB132_36
ktcc_LBB132_31:
        push 4
        jmp ktcc_LBB132_33
ktcc_LBB132_32:
        push 1
ktcc_LBB132_33:
        pop rcx
ktcc_LBB132_34:
        shr eax, 10
        and eax, 16
        or eax, ecx
        mov dword[rsi], eax
        mov edi, r14d
        call kt_load
        mov r15, qword[vtop]
ktcc_LBB132_35:
        mov dword[r15], r13d
ktcc_LBB132_36:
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
ktcc_LBB133_1:
        cmp r14, rbx
        ja ktcc_LBB133_5
        movzx edi, word[r14 + 16]
        and edi, 63
        cmp di, 47
        ja ktcc_LBB133_4
        call save_reg
ktcc_LBB133_4:
        add r14, 80
        jmp ktcc_LBB133_1
ktcc_LBB133_5:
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
        jb ktcc_LBB134_5
        cmp eax, 15
        je ktcc_LBB134_5
        cmp eax, 12
        jne ktcc_LBB134_3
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
ktcc_LBB134_5:
        cmp eax, 10
        mov eax, 128
        push 2
        pop r14
        cmove r14d, eax
ktcc_LBB134_6:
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
        je ktcc_LBB134_8
        mov rax, qword[vtop]
        mov word[rax + 16], bx
ktcc_LBB134_8:
        add rsp, 80
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB134_3:
        push 1
        pop r14
        xor ebx, ebx
        jmp ktcc_LBB134_6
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
        ja ktcc_LBB135_2
        xor edi, edi
        call vpushi
        mov edi, 149
        call gen_op
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
ktcc_LBB135_2:
        and ecx, 831
        cmp cx, 48
        jne ktcc_LBB135_6
        xor ecx, ecx
        cmp qword[rax + 32], 0
        setne cl
        cmp r14d, ecx
        je ktcc_LBB135_5
        mov edi, ebx
        call gjmp
        mov ebx, eax
        mov rax, qword[vtop]
ktcc_LBB135_5:
        add rax, -80
        mov qword[vtop], rax
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
ktcc_LBB135_6:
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
        jne ktcc_LBB138_8
        mov ecx, dword[rdi]
        and ecx, 15
        cmp ecx, 12
        je ktcc_LBB138_6
        cmp ecx, 4
        je ktcc_LBB138_7
        test ecx, ecx
        jne ktcc_LBB138_8
        cmp dword[rdi + 32], 0
        je ktcc_LBB138_5
        jmp ktcc_LBB138_8
ktcc_LBB138_7:
        xor eax, eax
        cmp qword[rdi + 32], 0
        sete al
        jmp ktcc_LBB138_8
ktcc_LBB138_6:
        cmp qword[rdi + 32], 0
        jne ktcc_LBB138_8
ktcc_LBB138_5:
        push 1
        pop rax
ktcc_LBB138_8:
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
        je ktcc_LBB140_3
        test byte[nocode_wanted], 1
        jne ktcc_LBB140_3
        push 1
        pop rdi
        call gv
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
ktcc_LBB140_3:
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
        je ktcc_LBB141_3
        cmp eax, 6
        je ktcc_LBB141_8
        lea rdi, [ktcc_L_str_196]
        call expect
ktcc_LBB141_3:
        test byte[rbx + 17], 1
        je ktcc_LBB141_6
        test byte[nocode_wanted], 1
        jne ktcc_LBB141_6
        push 1
        pop rdi
        call gv
        mov rbx, qword[vtop]
ktcc_LBB141_6:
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
        jne ktcc_LBB141_8
        call lvalue_type
        or word[rbx + 16], ax
ktcc_LBB141_8:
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
        jne ktcc_LBB142_6
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        and eax, 831
        cmp ax, 48
        jne ktcc_LBB142_7
        lea rbx, [rbp - 48]
        mov dword[rbx], 11
        and dword[rbp - 32], 0
        call next
        mov rdi, rbx
        call gen_cast
        mov rax, qword[vtop]
        cmp qword[rax + 32], 0
        je ktcc_LBB142_4
        call vpop
        call expr_land
        lea rdi, [rbp - 48]
        call gen_cast
        jmp ktcc_LBB142_5
ktcc_LBB142_7:
        push 1
        pop rbx
        mov edi, ebx
        call save_regs
        xor r14d, r14d
ktcc_LBB142_8:
        mov edi, ebx
        mov esi, r14d
        call gvtst
        mov r14d, eax
        cmp dword[tok], 160
        jne ktcc_LBB142_10
        call next
        call expr_or
        jmp ktcc_LBB142_8
ktcc_LBB142_10:
        push 53
        pop rdi
        mov esi, r14d
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        jmp vseti
ktcc_LBB142_4:
        mov bl, byte[nocode_wanted]
        mov byte[nocode_wanted], 1
        call expr_land
        call vpop
        mov byte[nocode_wanted], bl
ktcc_LBB142_5:
        lea rdi, [rbp - 32]
        call gen_cast
ktcc_LBB142_6:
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
ktcc_LBB144_1:
        cmp dword[tok], 124
        jne ktcc_LBB144_3
        call next
        call expr_xor
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB144_1
ktcc_LBB144_3:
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
ktcc_LBB145_1:
        cmp dword[tok], 94
        jne ktcc_LBB145_3
        call next
        call expr_and
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB145_1
ktcc_LBB145_3:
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
        jne ktcc_LBB146_3
        lea rdi, [rsi - 80]
        lea r8d, [r14 - 146]
        cmp r8d, 15
        ja ktcc_LBB146_17
        mov edx, r14d
        call check_comparison_pointer_types
        jmp ktcc_LBB146_9
ktcc_LBB146_3:
        cmp edx, 15
        ja ktcc_LBB146_28
        mov esi, 34560
        bt esi, edx
        jae ktcc_LBB146_28
ktcc_LBB146_5:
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
        ja ktcc_LBB146_8
        cmp r14d, 47
        ja ktcc_LBB146_150
        mov eax, r14d
        mov rcx, 189115999977472
        bt rcx, rax
        jae ktcc_LBB146_150
ktcc_LBB146_8:
        test r13b, 16
        je ktcc_LBB146_39
ktcc_LBB146_9:
        cmp r14d, 2
        je ktcc_LBB146_36
        cmp r14d, 37
        je ktcc_LBB146_38
        cmp r14d, 159
        je ktcc_LBB146_37
        cmp r14d, 156
        je ktcc_LBB146_33
        cmp r14d, 157
        je ktcc_LBB146_35
        cmp r14d, 158
        je ktcc_LBB146_34
        cmp r14d, 47
        jne ktcc_LBB146_39
        mov r14d, 176
        jmp ktcc_LBB146_39
ktcc_LBB146_17:
        mov r8d, ecx
        xor r8d, 4
        xor edx, 4
        or edx, r8d
        jne ktcc_LBB146_21
        cmp r14d, 45
        jne ktcc_LBB146_147
        push 45
        pop rdx
        call check_comparison_pointer_types
        mov rax, qword[vtop]
        lea rdi, [rax - 80]
        test byte[rax - 78], 2
        jne ktcc_LBB146_61
        call pointed_size
        mov edi, eax
        call vpushi
        jmp ktcc_LBB146_62
ktcc_LBB146_21:
        cmp r14d, 43
        je ktcc_LBB146_23
        cmp r14d, 45
        jne ktcc_LBB146_147
ktcc_LBB146_23:
        cmp ecx, 4
        jne ktcc_LBB146_25
        call vswap
        mov rsi, qword[vtop]
        mov eax, dword[rsi - 80]
ktcc_LBB146_25:
        movups xmm0, dqword[rsi - 80]
        add rsi, -80
        movaps dqword[rbp - 80], xmm0
        and byte[rbp - 80], -33
        mov rdi, rsi
        bt eax, 17
        jb ktcc_LBB146_59
        call pointed_size
        test eax, eax
        js ktcc_LBB146_149
        mov edi, eax
        call vpushll
        jmp ktcc_LBB146_60
ktcc_LBB146_28:
        cmp ecx, 15
        ja ktcc_LBB146_30
        mov esi, 34560
        bt esi, ecx
        jb ktcc_LBB146_5
ktcc_LBB146_30:
        lea esi, [r14 - 1]
        cmp esi, 2
        jb ktcc_LBB146_32
        cmp r14d, 201
        jne ktcc_LBB146_140
ktcc_LBB146_32:
        xor r13d, r13d
        cmp edx, 12
        cmove r13d, edx
        and eax, 31
        lea ecx, [r13 + 16]
        cmp eax, ecx
        cmove r13d, ecx
        jmp ktcc_LBB146_8
ktcc_LBB146_33:
        mov r14d, 146
        jmp ktcc_LBB146_39
ktcc_LBB146_34:
        mov r14d, 150
        jmp ktcc_LBB146_39
ktcc_LBB146_35:
        mov r14d, 147
        jmp ktcc_LBB146_39
ktcc_LBB146_36:
        mov r14d, 201
        jmp ktcc_LBB146_39
ktcc_LBB146_37:
        mov r14d, 151
        jmp ktcc_LBB146_39
ktcc_LBB146_38:
        mov r14d, 177
ktcc_LBB146_39:
        call vswap
        lea rdi, [rbp - 80]
        mov dword[rdi], r13d
        call gen_cast
        call vswap
        lea eax, [r14 - 1]
        cmp eax, 2
        jb ktcc_LBB146_41
        cmp r14d, 201
        jne ktcc_LBB146_42
ktcc_LBB146_41:
        and dword[rbp - 80], 0
ktcc_LBB146_42:
        lea rdi, [rbp - 80]
        call gen_cast
        mov eax, r13d
        and eax, 15
        cmp eax, 15
        ja ktcc_LBB146_49
        mov ecx, 34560
        bt ecx, eax
        jae ktcc_LBB146_49
        mov r15, qword[vtop]
        movzx ecx, word[r15 - 64]
        mov eax, 831
        and ecx, eax
        cmp cx, 48
        jne ktcc_LBB146_65
        movzx ecx, word[r15 + 16]
        and ecx, eax
        cmp cx, 48
        jne ktcc_LBB146_65
        mov eax, dword[r15 - 80]
        cmp eax, 9
        je ktcc_LBB146_50
        cmp eax, 8
        jne ktcc_LBB146_51
        fld dword[r15 - 48]
        fld dword[r15 + 32]
        jmp ktcc_LBB146_52
ktcc_LBB146_49:
        mov edi, r14d
        call gen_opic
        mov rsi, qword[vtop]
        jmp ktcc_LBB146_67
ktcc_LBB146_50:
        fld qword[r15 - 48]
        fld qword[r15 + 32]
        jmp ktcc_LBB146_52
ktcc_LBB146_51:
        fld tbyte[r15 - 48]
        fld tbyte[r15 + 32]
ktcc_LBB146_52:
        fstp tbyte[rbp - 52]
        fld st0
        fstp tbyte[rbp - 64]
        fstp qword[rbp - 96]
        movsd xmm0, qword[rbp - 96]
        call ieee_finite
        test eax, eax
        je ktcc_LBB146_65
        fld tbyte[rbp - 52]
        fstp qword[rbp - 88]
        movsd xmm0, qword[rbp - 88]
        call ieee_finite
        test eax, eax
        je ktcc_LBB146_65
        cmp r14d, 42
        je ktcc_LBB146_105
        cmp r14d, 47
        fld tbyte[rbp - 64]
        je ktcc_LBB146_63
        cmp r14d, 45
        je ktcc_LBB146_104
        fstp st0
        cmp r14d, 43
        jne ktcc_LBB146_65
        fld tbyte[rbp - 64]
        fld tbyte[rbp - 52]
        faddp st1, st0
        jmp ktcc_LBB146_129
ktcc_LBB146_59:
        call vla_runtime_pointed_size
ktcc_LBB146_60:
        push 42
        pop rdi
        call gen_op
        mov edi, r14d
        call gen_opic
        mov rsi, qword[vtop]
        movaps xmm0, dqword[rbp - 80]
        movups dqword[rsi], xmm0
        jmp ktcc_LBB146_136
ktcc_LBB146_61:
        call vla_runtime_pointed_size
ktcc_LBB146_62:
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
        jmp ktcc_LBB146_136
ktcc_LBB146_63:
        fldz
        fld tbyte[rbp - 52]
        fucomi st1
        fstp st1
        jne ktcc_LBB146_128
        jp ktcc_LBB146_128
        fstp st0
        fstp st0
        cmp byte[const_wanted], 1
        je ktcc_LBB146_152
ktcc_LBB146_65:
        mov rsi, qword[vtop]
        cmp byte[nocode_wanted], 0
        je ktcc_LBB146_68
        add rsi, -80
        mov qword[vtop], rsi
ktcc_LBB146_67:
        add r14d, -146
        cmp r14d, 14
        jb ktcc_LBB146_110
        jmp ktcc_LBB146_135
ktcc_LBB146_68:
        mov eax, dword[rsi]
        and eax, 15
        cmp eax, 10
        mov r15d, 128
        cmovne r15d, ebx
        movzx eax, word[rsi - 64]
        and eax, 319
        cmp ax, 48
        jne ktcc_LBB146_70
        call vswap
        mov edi, r15d
        call gv
        call vswap
        mov rsi, qword[vtop]
ktcc_LBB146_70:
        movzx eax, word[rsi + 16]
        and eax, 319
        cmp ax, 48
        jne ktcc_LBB146_72
        mov edi, r15d
        call gv
        mov rsi, qword[vtop]
ktcc_LBB146_72:
        xor ecx, ecx
        mov r12b, 1
        test byte[rsi - 63], 1
        je ktcc_LBB146_76
        test byte[rsi + 17], 1
        je ktcc_LBB146_75
        call vswap
        mov edi, r15d
        call gv
        call vswap
        xor ecx, ecx
        mov rsi, qword[vtop]
        test byte[rsi - 63], 1
        je ktcc_LBB146_76
ktcc_LBB146_75:
        call vswap
        push 1
        pop rcx
        xor r12d, r12d
        mov rsi, qword[vtop]
ktcc_LBB146_76:
        mov r15d, dword[rsi]
        and r15d, 15
        lea ebx, [r14 - 146]
        cmp r15d, 10
        jne ktcc_LBB146_83
        mov dword[rbp - 52], ecx
        push 24
        pop rdi
        call kt_load
        cmp ebx, 13
        ja ktcc_LBB146_94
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
        je ktcc_LBB146_80
        mov edi, 51673
        call o
ktcc_LBB146_80:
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
        je ktcc_LBB146_106
        cmp r14d, 148
        jne ktcc_LBB146_107
        mov edi, 4580480
        call o
        mov r14d, 148
        mov edi, 4258944
        jmp ktcc_LBB146_108
ktcc_LBB146_83:
        cmp ebx, 13
        ja ktcc_LBB146_98
        movzx r13d, word[rsi + 16]
        mov r15, qword[rsi + 32]
        mov eax, r13d
        and eax, 63
        cmp eax, 49
        jne ktcc_LBB146_86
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
ktcc_LBB146_86:
        mov eax, r14d
        and eax, 158
        cmp eax, 148
        je ktcc_LBB146_89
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
        je ktcc_LBB146_89
        push 2
        pop rdi
        call gv
        call vswap
ktcc_LBB146_89:
        push 2
        pop rbx
        mov rax, qword[vtop]
        test byte[rax - 63], 1
        jne ktcc_LBB146_148
        mov eax, dword[rax]
        and eax, 15
        cmp eax, 9
        jne ktcc_LBB146_92
        push 102
        pop rdi
        call o
ktcc_LBB146_92:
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
        jb ktcc_LBB146_102
        and eax, 7
        mov ecx, dword[rcx - 64]
        and ecx, 31
        lea edi, [rax + 8*rcx]
        or edi, 192
        call o
        jmp ktcc_LBB146_103
ktcc_LBB146_94:
        cmp r14d, 42
        je ktcc_LBB146_113
        cmp r14d, 47
        push 2
        pop rbx
        je ktcc_LBB146_111
        mov r15d, 193
        cmp r14d, 45
        jne ktcc_LBB146_114
        movzx eax, r12b
        lea r15d, [8*rax + 225]
        jmp ktcc_LBB146_114
ktcc_LBB146_98:
        cmp r14d, 42
        mov ebx, r12d
        je ktcc_LBB146_115
        cmp r14d, 47
        je ktcc_LBB146_112
        cmp r14d, 45
        jne ktcc_LBB146_116
        push 92
        jmp ktcc_LBB146_117
ktcc_LBB146_102:
        movzx edi, word[rcx - 64]
        mov rdx, qword[rcx + 64]
        mov esi, r13d
        mov ecx, r15d
        call gen_modrm
ktcc_LBB146_103:
        mov rax, qword[vtop]
        lea rsi, [rax - 80]
        mov qword[vtop], rsi
        mov word[rax - 64], 51
        or r14d, 256
        jmp ktcc_LBB146_109
ktcc_LBB146_104:
        fld tbyte[rbp - 52]
        fsubp st1, st0
        jmp ktcc_LBB146_129
ktcc_LBB146_105:
        fld tbyte[rbp - 64]
        fld tbyte[rbp - 52]
        fmulp st1, st0
        jmp ktcc_LBB146_129
ktcc_LBB146_106:
        mov edi, 4580480
        call o
        mov r14d, 149
        mov edi, 4256896
        jmp ktcc_LBB146_108
ktcc_LBB146_107:
        add r14d, -157
        xor edi, edi
        cmp r14d, 2
        setae dil
        shl edi, 22
        or edi, 378102
        mov r14d, 148
ktcc_LBB146_108:
        call o
        mov rax, qword[vtop]
        lea rsi, [rax - 80]
        mov qword[vtop], rsi
        mov word[rax - 64], 51
ktcc_LBB146_109:
        mov qword[rax - 48], r14
ktcc_LBB146_110:
        and dword[rsi], 0
        jmp ktcc_LBB146_136
ktcc_LBB146_111:
        movzx eax, r12b
        lea r15d, [8*rax + 241]
        jmp ktcc_LBB146_114
ktcc_LBB146_112:
        push 94
        jmp ktcc_LBB146_117
ktcc_LBB146_113:
        mov r15d, 201
        push 2
        pop rbx
ktcc_LBB146_114:
        mov edi, 222
        call o
        mov edi, r15d
        call o
        jmp ktcc_LBB146_134
ktcc_LBB146_115:
        push 89
        jmp ktcc_LBB146_117
ktcc_LBB146_116:
        push 88
ktcc_LBB146_117:
        pop rax
        mov dword[rbp - 52], eax
        mov r12, qword[rsi + 32]
        movzx r14d, word[rsi + 16]
        mov eax, r14d
        and eax, 63
        cmp eax, 49
        jne ktcc_LBB146_120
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
ktcc_LBB146_120:
        test byte[rsi - 63], 1
        jne ktcc_LBB146_148
        test bl, bl
        jne ktcc_LBB146_124
        test byte[rsi + 17], 1
        je ktcc_LBB146_148
        push 2
        pop rdi
        call gv
        call vswap
ktcc_LBB146_124:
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
        jb ktcc_LBB146_126
        and eax, 7
        mov ecx, dword[rcx - 64]
        and ecx, 31
        lea edi, [rax + 8*rcx]
        or edi, 192
        call o
        jmp ktcc_LBB146_127
ktcc_LBB146_126:
        movzx edi, word[rcx - 64]
        mov rdx, qword[rcx + 64]
        mov esi, r14d
        mov ecx, r12d
        call gen_modrm
ktcc_LBB146_127:
        push 2
        pop rbx
        jmp ktcc_LBB146_134
ktcc_LBB146_128:
        fdivp st1, st0
ktcc_LBB146_129:
        mov eax, dword[r15 - 80]
        cmp eax, 9
        je ktcc_LBB146_132
        cmp eax, 8
        jne ktcc_LBB146_133
        fstp dword[r15 - 48]
        jmp ktcc_LBB146_134
ktcc_LBB146_132:
        fstp qword[r15 - 48]
        jmp ktcc_LBB146_134
ktcc_LBB146_133:
        fstp tbyte[r15 - 48]
ktcc_LBB146_134:
        mov rsi, qword[vtop]
        add rsi, -80
        mov qword[vtop], rsi
ktcc_LBB146_135:
        mov dword[rsi], r13d
ktcc_LBB146_136:
        test byte[rsi + 17], 1
        je ktcc_LBB146_139
        test byte[nocode_wanted], 1
        jne ktcc_LBB146_139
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
ktcc_LBB146_139:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB146_140:
        cmp edx, 12
        sete sil
        cmp ecx, 12
        sete r8b
        or r8b, sil
        cmp r8b, 1
        jne ktcc_LBB146_143
        and eax, 31
        cmp eax, 28
        sete al
        and edi, 31
        cmp edi, 28
        sete cl
        or cl, al
        jne ktcc_LBB146_9
        push 12
        pop r13
        jmp ktcc_LBB146_39
ktcc_LBB146_143:
        cmp edx, 7
        je ktcc_LBB146_153
        cmp ecx, 7
        je ktcc_LBB146_153
        and eax, 31
        cmp eax, 16
        sete al
        and edi, 31
        cmp edi, 16
        sete cl
        xor r13d, r13d
        or cl, al
        je ktcc_LBB146_39
        push 16
        pop r13
        jmp ktcc_LBB146_9
ktcc_LBB146_147:
        lea rdi, [ktcc_L_str_283]
        jmp ktcc_LBB146_151
ktcc_LBB146_148:
        call abort
ktcc_LBB146_149:
        lea rdi, [ktcc_L_str_284]
        jmp ktcc_LBB146_151
ktcc_LBB146_150:
        lea rdi, [ktcc_L_str_285]
ktcc_LBB146_151:
        xor eax, eax
        call tcc_error
ktcc_LBB146_152:
        lea rdi, [ktcc_L_str_290]
        jmp ktcc_LBB146_151
ktcc_LBB146_153:
        lea rdi, [ktcc_L_str_286]
        jmp ktcc_LBB146_151
expr_and:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call expr_cmpeq
        push 38
        pop rbx
ktcc_LBB147_1:
        cmp dword[tok], 38
        jne ktcc_LBB147_3
        call next
        call expr_cmpeq
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB147_1
ktcc_LBB147_3:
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
ktcc_LBB148_1:
        mov ebx, dword[tok]
        mov eax, ebx
        and eax, -2
        cmp eax, 148
        jne ktcc_LBB148_3
        call next
        call expr_cmp
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB148_1
ktcc_LBB148_3:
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
ktcc_LBB149_1:
        mov ebx, dword[tok]
        lea eax, [rbx - 150]
        cmp eax, 10
        setae al
        mov ecx, ebx
        and ecx, -2
        cmp ecx, 146
        setne cl
        test al, cl
        jne ktcc_LBB149_3
        call next
        call expr_shift
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB149_1
ktcc_LBB149_3:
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
ktcc_LBB150_1:
        mov ebx, dword[tok]
        lea eax, [rbx - 1]
        cmp eax, 1
        ja ktcc_LBB150_3
        call next
        call expr_sum
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB150_1
ktcc_LBB150_3:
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
ktcc_LBB151_1:
        mov ebx, dword[tok]
        cmp ebx, 45
        je ktcc_LBB151_3
        cmp ebx, 43
        jne ktcc_LBB151_4
ktcc_LBB151_3:
        call next
        call expr_prod
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB151_1
ktcc_LBB151_4:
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
ktcc_LBB152_1:
        mov ebx, dword[tok]
        cmp rbx, 47
        ja ktcc_LBB152_4
        bt r14, rbx
        jae ktcc_LBB152_4
        call next
        call unary
        mov edi, ebx
        call gen_op
        jmp ktcc_LBB152_1
ktcc_LBB152_4:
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
ktcc_LBB153_1:
        mov ebx, dword[tok]
        cmp ebx, 291
        jne ktcc_LBB153_3
        call next
        jmp ktcc_LBB153_1
ktcc_LBB153_3:
        lea eax, [rbx - 179]
        cmp eax, 3
        jb ktcc_LBB153_36
        lea eax, [rbx - 304]
        cmp eax, 2
        jb ktcc_LBB153_37
        lea eax, [rbx - 369]
        cmp eax, 2
        jb ktcc_LBB153_43
        cmp ebx, 33
        je ktcc_LBB153_70
        cmp ebx, 38
        je ktcc_LBB153_98
        cmp ebx, 40
        je ktcc_LBB153_83
        cmp ebx, 42
        je ktcc_LBB153_52
        cmp ebx, 43
        je ktcc_LBB153_58
        cmp ebx, 45
        je ktcc_LBB153_93
        cmp ebx, 126
        je ktcc_LBB153_92
        cmp ebx, 160
        je ktcc_LBB153_88
        cmp ebx, 162
        je ktcc_LBB153_42
        cmp ebx, 164
        je ktcc_LBB153_42
        cmp ebx, 182
        je ktcc_LBB153_55
        cmp ebx, 183
        je ktcc_LBB153_68
        cmp ebx, 184
        je ktcc_LBB153_51
        cmp ebx, 185
        je ktcc_LBB153_80
        cmp ebx, 186
        je ktcc_LBB153_75
        cmp ebx, 187
        je ktcc_LBB153_72
        cmp ebx, 188
        je ktcc_LBB153_76
        cmp ebx, 189
        je ktcc_LBB153_56
        cmp ebx, 301
        je ktcc_LBB153_37
        cmp ebx, 330
        je ktcc_LBB153_41
        cmp ebx, 332
        je ktcc_LBB153_41
        cmp ebx, 333
        je ktcc_LBB153_73
        cmp ebx, 334
        je ktcc_LBB153_54
        cmp ebx, 335
        je ktcc_LBB153_69
        cmp ebx, 367
        je ktcc_LBB153_57
        cmp ebx, 368
        je ktcc_LBB153_62
        cmp ebx, 371
        je ktcc_LBB153_63
        cmp ebx, 372
        jne ktcc_LBB153_101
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
        jmp ktcc_LBB153_35
ktcc_LBB153_36:
        mov edi, dword[tokc]
        call vpushi
        jmp ktcc_LBB153_79
ktcc_LBB153_37:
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
        jne ktcc_LBB153_49
        test byte[rbp - 62], 2
        jne ktcc_LBB153_110
        test eax, eax
        js ktcc_LBB153_210
        mov edi, eax
        jmp ktcc_LBB153_50
ktcc_LBB153_41:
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
        jmp ktcc_LBB153_79
ktcc_LBB153_42:
        call next
        call unary
        xor edi, edi
        mov esi, ebx
        call kt_inc
        jmp ktcc_LBB153_135
ktcc_LBB153_43:
        call next
        push 40
        pop rdi
        call skip
        cmp dword[tok], 181
        jne ktcc_LBB153_207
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
ktcc_LBB153_45:
        sub r15d, 1
        jb ktcc_LBB153_47
        mov rdi, qword[vtop]
        call mk_pointer
        call indir
        jmp ktcc_LBB153_45
ktcc_LBB153_47:
        cmp ebx, 370
        jne ktcc_LBB153_135
        push 8
        pop rdi
        call vpushi
        push 43
        pop rdi
        call gen_op
        mov rdi, qword[vtop]
        call mk_pointer
        jmp ktcc_LBB153_53
ktcc_LBB153_49:
        movsxd rdi, dword[rbp - 44]
ktcc_LBB153_50:
        call vpushs
        jmp ktcc_LBB153_111
ktcc_LBB153_51:
        push 28
        jmp ktcc_LBB153_77
ktcc_LBB153_52:
        call next
        call unary
ktcc_LBB153_53:
        call indir
        jmp ktcc_LBB153_135
ktcc_LBB153_54:
        mov rsi, 9218868437227405312
        inc rsi
        push 9
        pop rdi
        jmp ktcc_LBB153_74
ktcc_LBB153_55:
        push 16
        jmp ktcc_LBB153_77
ktcc_LBB153_56:
        push 10
        jmp ktcc_LBB153_77
ktcc_LBB153_57:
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
        jmp ktcc_LBB153_35
ktcc_LBB153_58:
        call next
        call unary
        mov rax, qword[vtop]
        mov eax, dword[rax]
        and eax, 15
        lea ecx, [rax - 8]
        cmp ecx, 3
        jb ktcc_LBB153_135
        cmp eax, 15
        je ktcc_LBB153_135
        cmp eax, 4
        je ktcc_LBB153_212
        xor edi, edi
        call vpushi
        push 43
        jmp ktcc_LBB153_134
ktcc_LBB153_62:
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
ktcc_LBB153_35:
        call vpushi
        jmp ktcc_LBB153_135
ktcc_LBB153_63:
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
ktcc_LBB153_64:
        cmp dword[tok], 161
        jne ktcc_LBB153_66
        call next
        call expr_land_const
        mov edi, 161
        call gen_op
        jmp ktcc_LBB153_64
ktcc_LBB153_66:
        call vpop
        and bl, 1
        mov byte[nocode_wanted], bl
ktcc_LBB153_67:
        push 41
        pop rdi
        call skip
        jmp ktcc_LBB153_135
ktcc_LBB153_68:
        push 12
        jmp ktcc_LBB153_77
ktcc_LBB153_69:
        push 9
        pop rdi
        mov rsi, 9218868437227405312
        jmp ktcc_LBB153_74
ktcc_LBB153_70:
        call next
        call unary
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
        mov edx, ecx
        and edx, 831
        cmp edx, 48
        jne ktcc_LBB153_112
        lea rdi, [rbp - 192]
        mov dword[rdi], 11
        call gen_cast
        mov rax, qword[vtop]
        xor ecx, ecx
        cmp qword[rax + 32], 0
        sete cl
        mov qword[rax + 32], rcx
        jmp ktcc_LBB153_135
ktcc_LBB153_72:
        push 8
        jmp ktcc_LBB153_77
ktcc_LBB153_73:
        push 9
        pop rdi
        mov rsi, 9221120237041090560
ktcc_LBB153_74:
        call vpush64
        jmp ktcc_LBB153_79
ktcc_LBB153_75:
        xor eax, eax
        jmp ktcc_LBB153_81
ktcc_LBB153_76:
        push 9
ktcc_LBB153_77:
        pop rdi
        call vpush_tokc
ktcc_LBB153_79:
        call next
ktcc_LBB153_135:
        lea r14, [rbp - 192]
ktcc_LBB153_136:
        push 1
        pop r12
        mov r13d, 6144
ktcc_LBB153_137:
        mov esi, dword[tok]
        cmp esi, 40
        je ktcc_LBB153_156
        cmp esi, 46
        je ktcc_LBB153_147
        cmp esi, 91
        je ktcc_LBB153_145
        cmp esi, 162
        je ktcc_LBB153_144
        cmp esi, 199
        je ktcc_LBB153_146
        cmp esi, 188
        je ktcc_LBB153_147
        cmp esi, 164
        jne ktcc_LBB153_128
ktcc_LBB153_144:
        mov edi, r12d
        call kt_inc
        call next
        jmp ktcc_LBB153_137
ktcc_LBB153_145:
        call next
        call gexpr
        push 43
        pop rdi
        call gen_op
        call indir
        push 93
        pop rdi
        call skip
        jmp ktcc_LBB153_137
ktcc_LBB153_146:
        call indir
ktcc_LBB153_147:
        mov rax, qword[vtop]
        mov r15d, dword[rax]
        and r15d, r13d
        call test_lvalue
        call gaddrof
        mov rax, qword[vtop]
        mov eax, dword[rax]
        and eax, 15
        cmp eax, 7
        jne ktcc_LBB153_204
        cmp dword[tok], 188
        je ktcc_LBB153_202
        call next
        mov edi, dword[tok]
        lea eax, [rdi - 181]
        cmp eax, 1
        jbe ktcc_LBB153_202
        mov rax, qword[vtop]
        mov rbx, qword[rax + 8]
        mov ecx, edi
        or ecx, 536870912
        mov dword[tok], ecx
ktcc_LBB153_151:
        mov rbx, qword[rbx + 40]
        test rbx, rbx
        je ktcc_LBB153_199
        cmp dword[rbx], ecx
        jne ktcc_LBB153_151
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
        jne ktcc_LBB153_155
        mov edi, r15d
        call lvalue_type
        or word[r14 + 16], ax
ktcc_LBB153_155:
        call next
        lea r14, [rbp - 192]
        jmp ktcc_LBB153_137
ktcc_LBB153_156:
        mov rax, qword[vtop]
        mov ecx, dword[rax]
        mov edx, ecx
        and edx, 15
        cmp edx, 6
        jne ktcc_LBB153_158
        and byte[rax + 17], -2
        jmp ktcc_LBB153_160
ktcc_LBB153_158:
        and ecx, 47
        cmp ecx, 4
        jne ktcc_LBB153_205
        mov rcx, qword[rax + 8]
        movups xmm0, dqword[rcx + 24]
        movups dqword[rax], xmm0
        mov ecx, dword[rax]
        and ecx, 15
        cmp ecx, 6
        jne ktcc_LBB153_205
ktcc_LBB153_160:
        mov rbx, qword[rax + 8]
        call next
        mov r15, qword[rbx + 40]
        mov word[rbp - 174], 48
        lea r13, [rbx + 24]
        mov eax, dword[rbx + 24]
        and eax, 15
        cmp eax, 7
        mov qword[rbp - 104], r13
        jne ktcc_LBB153_163
        mov rdi, r13
        mov rsi, r14
        lea rdx, [rbp - 220]
        lea rcx, [rbp - 68]
        call gfunc_sret
        test eax, eax
        jne ktcc_LBB153_164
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
        jmp ktcc_LBB153_172
ktcc_LBB153_163:
        movups xmm0, dqword[r13]
        movaps dqword[rbp - 192], xmm0
ktcc_LBB153_164:
        mov ecx, dword[rbp - 192]
        mov eax, ecx
        and eax, 15
        lea edx, [rax - 8]
        cmp edx, 3
        jb ktcc_LBB153_167
        cmp eax, 14
        je ktcc_LBB153_169
        cmp eax, 15
        jne ktcc_LBB153_170
ktcc_LBB153_167:
        xor edx, edx
        cmp ecx, 10
        sete dl
        lea ecx, [8*rdx + 16]
        mov word[rbp - 176], cx
        cmp eax, 15
        jne ktcc_LBB153_171
        mov word[rbp - 174], 17
        jmp ktcc_LBB153_171
ktcc_LBB153_169:
        mov word[rbp - 174], 2
ktcc_LBB153_170:
        and word[rbp - 176], 0
        xor ecx, ecx
ktcc_LBB153_171:
        and qword[rbp - 160], 0
        movzx r14d, cx
        xor r13d, r13d
        mov al, 1
        mov dword[rbp - 48], eax
ktcc_LBB153_172:
        cmp dword[tok], 41
        jne ktcc_LBB153_176
ktcc_LBB153_173:
        test r15, r15
        jne ktcc_LBB153_206
        push 41
        pop rdi
        call skip
        cmp byte[nocode_wanted], 0
        lea r15, [rbp - 160]
        je ktcc_LBB153_189
        inc r13d
        movsxd rax, r13d
        neg rax
        imul rax, rax, 80
        add qword[vtop], rax
        jmp ktcc_LBB153_190
ktcc_LBB153_176:
        call expr_eq
        mov eax, dword[rbx + 16]
        cmp eax, 2
        je ktcc_LBB153_178
        cmp eax, 3
        setne al
        test r15, r15
        setne cl
        or cl, al
        jne ktcc_LBB153_184
ktcc_LBB153_178:
        mov rax, qword[vtop]
        mov eax, dword[rax]
        mov edx, eax
        and edx, 15
        push 9
        pop rcx
        cmp edx, 8
        je ktcc_LBB153_181
        test al, 64
        je ktcc_LBB153_182
        and eax, 31
        mov ecx, eax
ktcc_LBB153_181:
        mov dword[rbp - 96], ecx
        lea rdi, [rbp - 96]
        call gen_cast
ktcc_LBB153_182:
        inc r13d
        test r15, r15
        jne ktcc_LBB153_186
        xor r15d, r15d
        jmp ktcc_LBB153_187
ktcc_LBB153_184:
        test r15, r15
        je ktcc_LBB153_203
        movups xmm0, dqword[r15 + 24]
        movaps dqword[rbp - 96], xmm0
        and byte[rbp - 95], -9
        lea rdi, [rbp - 96]
        call gen_assign_cast
        inc r13d
ktcc_LBB153_186:
        mov r15, qword[r15 + 40]
ktcc_LBB153_187:
        cmp dword[tok], 41
        je ktcc_LBB153_173
        push 44
        pop rdi
        call skip
        jmp ktcc_LBB153_176
ktcc_LBB153_189:
        mov edi, r13d
        call gfunc_call
ktcc_LBB153_190:
        mov eax, dword[rbp - 48]
        xor al, 1
        mov dword[rbp - 48], eax
        movzx r13d, al
        add r13d, r14d
        add r13d, r12d
        movzx ebx, word[rbp - 174]
ktcc_LBB153_191:
        cmp r13d, r14d
        jle ktcc_LBB153_193
        dec r13d
        lea rdi, [rbp - 192]
        mov esi, r13d
        mov rdx, r15
        call vsetc
        mov rax, qword[vtop]
        mov word[rax + 18], bx
        jmp ktcc_LBB153_191
ktcc_LBB153_193:
        mov rdi, qword[rbp - 104]
        mov eax, dword[rdi]
        and eax, 15
        cmp eax, 7
        setne al
        mov ecx, dword[rbp - 48]
        or cl, al
        lea r14, [rbp - 192]
        jne ktcc_LBB153_136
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
ktcc_LBB153_195:
        mov rdi, r14
        mov esi, 306
        mov edx, r13d
        call vset
        call vswap
        call vstore
        add qword[vtop], -80
        add r13d, ebx
        dec r12d
        jne ktcc_LBB153_195
        mov rdi, qword[rbp - 104]
        mov esi, 306
        mov edx, r15d
        call vset
        jmp ktcc_LBB153_136
ktcc_LBB153_80:
        push 1
        pop rax
ktcc_LBB153_81:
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
ktcc_LBB153_82:
        xor r8d, r8d
        xor r9d, r9d
        call decl_initializer_alloc
        jmp ktcc_LBB153_135
ktcc_LBB153_83:
        call next
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 216]
        call parse_btype
        test eax, eax
        je ktcc_LBB153_117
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
        jne ktcc_LBB153_126
        movzx eax, byte[global_expr]
        xor eax, 1
        lea ebx, [2*rax + 48]
        mov edi, dword[rbp - 64]
        test dil, 32
        jne ktcc_LBB153_87
        call lvalue_type
        or ebx, eax
ktcc_LBB153_87:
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
        jmp ktcc_LBB153_82
ktcc_LBB153_88:
        call next
        mov r14d, dword[tok]
        cmp r14d, 312
        jle ktcc_LBB153_208
        mov edi, r14d
        call label_find
        test rax, rax
        je ktcc_LBB153_122
        mov rbx, rax
        cmp qword[rax + 8], 2
        jne ktcc_LBB153_123
        mov qword[rbx + 8], 1
        jmp ktcc_LBB153_123
ktcc_LBB153_92:
        call next
        call unary
        push -1
        pop rdi
        call vpushi
        push 94
        jmp ktcc_LBB153_134
ktcc_LBB153_93:
        call next
        call unary
        mov rdi, qword[vtop]
        mov ebx, dword[rdi]
        and ebx, 15
        cmp ebx, 15
        ja ktcc_LBB153_132
        mov eax, 34560
        bt eax, ebx
        jae ktcc_LBB153_132
        call vpush
        mov rax, qword[vtop]
        cmp ebx, 9
        je ktcc_LBB153_129
        cmp ebx, 8
        jne ktcc_LBB153_130
        mov dword[rax + 32], -2147483648
        jmp ktcc_LBB153_133
ktcc_LBB153_98:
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
        jne ktcc_LBB153_100
        call test_lvalue
        mov rdi, qword[vtop]
ktcc_LBB153_100:
        call mk_pointer
        call gaddrof
        jmp ktcc_LBB153_135
ktcc_LBB153_101:
        call next
        cmp ebx, 312
        jle ktcc_LBB153_209
        mov edi, ebx
        call sym_find
        mov r14, rax
        test rax, rax
        jne ktcc_LBB153_107
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        cmp dword[tok], 40
        jne ktcc_LBB153_211
        mov rcx, qword[tcc_state]
        cmp dword[rcx + 104], 0
        je ktcc_LBB153_106
        lea rdi, [ktcc_L_str_112]
        mov rsi, rax
        xor eax, eax
        call tcc_warning
ktcc_LBB153_106:
        mov edi, ebx
        call external_global_sym
        mov r14, rax
ktcc_LBB153_107:
        lea rbx, [r14 + 24]
        mov eax, 1295
        and eax, dword[r14 + 24]
        cmp eax, 1286
        jne ktcc_LBB153_114
        mov r15d, 560
        cmp qword[r14 + 16], 0
        jne ktcc_LBB153_115
        mov rsi, qword[text_section]
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        call put_extern_sym
        jmp ktcc_LBB153_115
ktcc_LBB153_110:
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 44]
        call vla_runtime_type_size
ktcc_LBB153_111:
        mov rax, qword[vtop]
        or dword[rax], 16
        jmp ktcc_LBB153_135
ktcc_LBB153_112:
        and ecx, 63
        cmp ecx, 51
        jne ktcc_LBB153_131
        xor byte[rax + 32], 1
        jmp ktcc_LBB153_135
ktcc_LBB153_114:
        mov r15d, dword[r14 + 8]
ktcc_LBB153_115:
        mov edx, dword[r14 + 16]
        mov rdi, rbx
        mov esi, r15d
        call vset
        mov rax, qword[vtop]
        test byte[rax + 17], 2
        je ktcc_LBB153_135
        mov qword[rax + 64], r14
        and qword[rax + 32], 0
        jmp ktcc_LBB153_135
ktcc_LBB153_117:
        cmp dword[tok], 123
        jne ktcc_LBB153_197
        cmp byte[const_wanted], 1
        je ktcc_LBB153_213
        cmp byte[nocode_wanted], 0
        jne ktcc_LBB153_121
        xor edi, edi
        call save_regs
ktcc_LBB153_121:
        push 1
        pop r9
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call block
        jmp ktcc_LBB153_67
ktcc_LBB153_122:
        lea rdi, [global_label_stack]
        push 1
        pop rdx
        mov esi, r14d
        call label_push
        mov rbx, rax
ktcc_LBB153_123:
        lea r14, [rbx + 24]
        cmp dword[rbx + 24], 0
        jne ktcc_LBB153_125
        mov dword[r14], 3
        mov rdi, r14
        call mk_pointer
        or byte[r14 + 1], 1
ktcc_LBB153_125:
        mov rdi, r14
        mov rsi, rbx
        call vpushsym
        jmp ktcc_LBB153_79
ktcc_LBB153_126:
        test r14d, r14d
        je ktcc_LBB153_198
        lea rdi, [rbp - 64]
        call vpush
ktcc_LBB153_128:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB153_129:
        mov rcx, -9223372036854775808
        mov qword[rax + 32], rcx
        jmp ktcc_LBB153_133
ktcc_LBB153_130:
        fldz
        fchs
        fstp tbyte[rax + 32]
        jmp ktcc_LBB153_133
ktcc_LBB153_131:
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
        jmp ktcc_LBB153_135
ktcc_LBB153_132:
        xor edi, edi
        call vpushi
ktcc_LBB153_133:
        call vswap
        push 45
ktcc_LBB153_134:
        pop rdi
        call gen_op
        jmp ktcc_LBB153_135
ktcc_LBB153_197:
        call gexpr
        jmp ktcc_LBB153_67
ktcc_LBB153_198:
        call unary
        lea rdi, [rbp - 64]
        call gen_cast
        jmp ktcc_LBB153_135
ktcc_LBB153_199:
        and edi, -536870913
        lea rsi, [tokc]
        call get_tok_str
        lea rdi, [ktcc_L_str_115]
ktcc_LBB153_200:
        mov rsi, rax
ktcc_LBB153_201:
        xor eax, eax
        call tcc_error
ktcc_LBB153_202:
        lea rdi, [ktcc_L_str_114]
        call expect
ktcc_LBB153_203:
        lea rdi, [ktcc_L_str_281]
        jmp ktcc_LBB153_214
ktcc_LBB153_204:
        lea rdi, [ktcc_L_str_113]
        call expect
ktcc_LBB153_205:
        lea rdi, [ktcc_L_str_116]
        call expect
ktcc_LBB153_206:
        lea rdi, [ktcc_L_str_117]
ktcc_LBB153_214:
        xor eax, eax
        call tcc_error
ktcc_LBB153_207:
        cmp ebx, 370
        lea rax, [ktcc_L_str_107]
        lea rsi, [ktcc_L_str_108]
        cmove rsi, rax
        lea rdi, [ktcc_L_str_106]
        jmp ktcc_LBB153_201
ktcc_LBB153_208:
        lea rdi, [ktcc_L_str_109]
        call expect
ktcc_LBB153_209:
        lea rdi, [ktcc_L_str_110]
        call expect
ktcc_LBB153_210:
        lea rdi, [ktcc_L_str_105]
        jmp ktcc_LBB153_214
ktcc_LBB153_211:
        lea rdi, [ktcc_L_str_111]
        jmp ktcc_LBB153_200
ktcc_LBB153_212:
        lea rdi, [ktcc_L_str_104]
        jmp ktcc_LBB153_214
ktcc_LBB153_213:
        lea rdi, [ktcc_L_str_103]
        jmp ktcc_LBB153_214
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
        jne ktcc_LBB156_4
        mov rax, qword[rbx + 8]
        mov rcx, qword[rax + 40]
        test rcx, rcx
        je ktcc_LBB156_4
ktcc_LBB156_2:
        mov rax, rcx
        mov rcx, qword[rcx + 40]
        test rcx, rcx
        jne ktcc_LBB156_2
        test byte[rax + 24], 32
        jne ktcc_LBB156_23
ktcc_LBB156_4:
        xor r15d, r15d
ktcc_LBB156_5:
        lea rsi, [rbp - 48]
        mov rdi, rbx
        call type_size
        xorps xmm0, xmm0
        movups dqword[rbp - 192], xmm0
        or dword[rbp - 176], -1
        test eax, eax
        mov dword[rbp - 76], r12d
        js ktcc_LBB156_8
        mov r13d, eax
        mov qword[rbp - 104], 0
        test r12d, r12d
        je ktcc_LBB156_24
        mov dword[rbp - 72], 0
        mov dword[rbp - 68], 0
        test r15, r15
        je ktcc_LBB156_27
ktcc_LBB156_8:
        cmp r12d, 2
        je ktcc_LBB156_20
        test r12d, r12d
        je ktcc_LBB156_83
        mov r12, r15
        xor r15d, r15d
        lea r14, [rbp - 192]
ktcc_LBB156_11:
        mov eax, dword[tok]
        test r15d, r15d
        jg ktcc_LBB156_14
        cmp eax, 44
        je ktcc_LBB156_26
        cmp eax, 59
        je ktcc_LBB156_26
ktcc_LBB156_14:
        test eax, eax
        js ktcc_LBB156_81
        mov rdi, r14
        call tok_str_add_tok
        mov eax, dword[tok]
        cmp eax, 125
        je ktcc_LBB156_18
        cmp eax, 123
        jne ktcc_LBB156_19
        inc r15d
        jmp ktcc_LBB156_19
ktcc_LBB156_18:
        dec r15d
        test r15d, r15d
        jle ktcc_LBB156_25
ktcc_LBB156_19:
        call next
        jmp ktcc_LBB156_11
ktcc_LBB156_20:
        mov r12, r15
        mov r15d, -185
        lea r14, [rbp - 192]
ktcc_LBB156_21:
        mov eax, dword[tok]
        add eax, r15d
        cmp eax, 1
        ja ktcc_LBB156_26
        mov rdi, r14
        call tok_str_add_tok
        call next
        jmp ktcc_LBB156_21
ktcc_LBB156_23:
        mov rcx, qword[rax + 32]
        mov r15, qword[rcx + 16]
        sar r15, 63
        and r15, rax
        jmp ktcc_LBB156_5
ktcc_LBB156_24:
        mov dword[rbp - 72], 0
        mov dword[rbp - 68], 0
        jmp ktcc_LBB156_27
ktcc_LBB156_25:
        call next
ktcc_LBB156_26:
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
        js ktcc_LBB156_83
ktcc_LBB156_27:
        test r15, r15
        je ktcc_LBB156_30
        mov rax, qword[r15 + 32]
        mov r14, qword[rax + 16]
        test r14, r14
        jle ktcc_LBB156_30
        lea rdi, [r15 + 24]
        call pointed_size
        imul r14d, eax
        add r14d, r13d
        mov r13d, r14d
ktcc_LBB156_30:
        mov rax, qword[rbp - 88]
        mov ecx, dword[rax]
        mov eax, ecx
        shr eax, 3
        and eax, 31
        mov edi, dword[rbp - 44]
        je ktcc_LBB156_32
        mov ecx, dword[rbp - 48]
        cmp eax, ecx
        cmovg ecx, eax
        jmp ktcc_LBB156_34
ktcc_LBB156_32:
        bt ecx, 8
        jae ktcc_LBB156_35
        push 1
        pop rcx
ktcc_LBB156_34:
        mov dword[rbp - 48], ecx
ktcc_LBB156_35:
        mov eax, dword[rbp - 52]
        and eax, 63
        cmp eax, 50
        jne ktcc_LBB156_39
        mov eax, dword[loc]
        xor r14d, r14d
        sub r14d, dword[rbp - 48]
        sub eax, r13d
        and r14d, eax
        mov dword[loc], r14d
        test edi, edi
        je ktcc_LBB156_45
        mov rsi, rbx
        mov edx, dword[rbp - 52]
        mov ecx, r14d
        call sym_push
        jmp ktcc_LBB156_38
ktcc_LBB156_39:
        test edi, edi
        sete al
        cmp dword[rbp - 80], 48
        setne cl
        or cl, al
        jne ktcc_LBB156_44
        call sym_find
        test rax, rax
        je ktcc_LBB156_46
        mov qword[rbp - 64], rax
        lea r14, [rax + 24]
        mov rdi, r14
        mov rsi, rbx
        call is_compatible_types
        test eax, eax
        je ktcc_LBB156_84
        mov eax, dword[r14]
        test al, al
        mov edi, dword[rbp - 44]
        js ktcc_LBB156_47
        test r12d, r12d
        jne ktcc_LBB156_51
        jmp ktcc_LBB156_79
ktcc_LBB156_44:
        mov qword[rbp - 64], 0
        jmp ktcc_LBB156_51
ktcc_LBB156_45:
        mov rdi, rbx
        mov esi, dword[rbp - 52]
        mov edx, r14d
        call vset
ktcc_LBB156_38:
        xor r12d, r12d
        jmp ktcc_LBB156_73
ktcc_LBB156_46:
        mov qword[rbp - 64], 0
        mov edi, dword[rbp - 44]
        jmp ktcc_LBB156_51
ktcc_LBB156_47:
        mov ecx, eax
        and ecx, -129
        mov dword[r14], ecx
        test al, 32
        je ktcc_LBB156_51
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + 32]
        cmp qword[rax + 16], 0
        jns ktcc_LBB156_51
        mov rcx, qword[rbx + 8]
        mov rcx, qword[rcx + 16]
        test rcx, rcx
        js ktcc_LBB156_51
        mov qword[rax + 16], rcx
ktcc_LBB156_51:
        mov rax, qword[rbp - 88]
        mov r12, qword[rax + 8]
        test r12, r12
        jne ktcc_LBB156_57
        cmp dword[rbp - 76], 0
        je ktcc_LBB156_54
        lea rax, [data_section]
        jmp ktcc_LBB156_56
ktcc_LBB156_54:
        mov rax, qword[tcc_state]
        cmp dword[rax + 12], 0
        je ktcc_LBB156_80
        lea rax, [bss_section]
ktcc_LBB156_56:
        mov r12, qword[rax]
        test r12, r12
        je ktcc_LBB156_80
ktcc_LBB156_57:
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
        je ktcc_LBB156_60
        cmp qword[r12 + 16], rsi
        jae ktcc_LBB156_60
        mov rdi, r12
        call section_realloc
        mov edi, dword[rbp - 44]
ktcc_LBB156_60:
        cmp r15d, dword[r12 + 44]
        jle ktcc_LBB156_62
        mov dword[r12 + 44], r15d
ktcc_LBB156_62:
        xor edx, edx
        mov r15, qword[rbp - 96]
ktcc_LBB156_63:
        test edi, edi
        je ktcc_LBB156_68
        cmp dword[rbp - 80], 48
        sete al
        cmp qword[rbp - 64], 0
        setne cl
        test al, cl
        jne ktcc_LBB156_66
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
ktcc_LBB156_66:
        test dl, dl
        je ktcc_LBB156_69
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
        jmp ktcc_LBB156_70
ktcc_LBB156_68:
        movsxd rdx, r14d
        movsxd rcx, r13d
        mov rdi, rbx
        mov rsi, r12
        call get_sym_ref
        mov r13, rax
        mov rdi, rbx
        mov rsi, rax
        call vpushsym
        jmp ktcc_LBB156_70
ktcc_LBB156_69:
        movsxd rdx, r14d
        movsxd rcx, r13d
        mov r13, qword[rbp - 64]
        mov rdi, r13
        mov rsi, r12
        call put_extern_sym
ktcc_LBB156_70:
        test byte[rbx + 2], 1
        je ktcc_LBB156_72
        mov rdi, r13
        call weaken_symbol
ktcc_LBB156_72:
        mov rdi, r13
        mov rsi, rbx
        call apply_visibility
ktcc_LBB156_73:
        cmp dword[rbp - 76], 0
        jne ktcc_LBB156_75
        test byte[rbx + 2], 2
        je ktcc_LBB156_79
ktcc_LBB156_75:
        movsxd rdx, r14d
        push 1
        pop rcx
        mov rdi, rbx
        mov rsi, r12
        xor r8d, r8d
        call decl_initializer
        cmp qword[rbp - 192], 0
        je ktcc_LBB156_77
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
ktcc_LBB156_77:
        test r15, r15
        je ktcc_LBB156_79
        mov rax, qword[r15 + 32]
        or qword[rax + 16], -1
ktcc_LBB156_79:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB156_80:
        xor r12d, r12d
        mov dl, 1
        xor r14d, r14d
        jmp ktcc_LBB156_63
ktcc_LBB156_81:
        lea rdi, [ktcc_L_str_119]
ktcc_LBB156_82:
        xor eax, eax
        call tcc_error
ktcc_LBB156_83:
        lea rdi, [ktcc_L_str_118]
        jmp ktcc_LBB156_82
ktcc_LBB156_84:
        mov edi, dword[rbp - 44]
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_72]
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
ktcc_LBB157_1:
        mov edi, dword[tok]
        cmp edi, 291
        je ktcc_LBB157_26
        lea eax, [rdi - 273]
        cmp eax, 3
        jb ktcc_LBB157_27
        lea eax, [rdi - 276]
        cmp eax, 3
        jb ktcc_LBB157_31
        lea eax, [rdi - 281]
        cmp eax, 3
        jb ktcc_LBB157_34
        lea eax, [rdi - 285]
        cmp eax, 3
        jb ktcc_LBB157_28
        lea eax, [rdi - 288]
        cmp eax, 3
        jb ktcc_LBB157_33
        lea eax, [rdi - 306]
        cmp eax, 3
        jb ktcc_LBB157_29
        lea eax, [rdi - 296]
        cmp eax, 2
        jb ktcc_LBB157_36
        lea eax, [rdi - 302]
        cmp eax, 2
        jb ktcc_LBB157_39
        cmp edi, 256
        je ktcc_LBB157_51
        cmp edi, 257
        je ktcc_LBB157_44
        cmp edi, 258
        je ktcc_LBB157_67
        cmp edi, 265
        je ktcc_LBB157_47
        cmp edi, 266
        je ktcc_LBB157_45
        cmp edi, 267
        je ktcc_LBB157_79
        cmp edi, 279
        je ktcc_LBB157_48
        cmp edi, 280
        je ktcc_LBB157_33
        cmp edi, 284
        je ktcc_LBB157_33
        cmp edi, 292
        je ktcc_LBB157_68
        cmp edi, 293
        je ktcc_LBB157_65
        cmp edi, 294
        je ktcc_LBB157_46
        cmp edi, 295
        je ktcc_LBB157_52
        cmp edi, 298
        je ktcc_LBB157_50
        cmp edi, 300
        jne ktcc_LBB157_53
        lea rdi, [rbp - 80]
        mov rsi, qword[rbp - 64]
        push 5
        jmp ktcc_LBB157_37
ktcc_LBB157_26:
        call next
        jmp ktcc_LBB157_1
ktcc_LBB157_27:
        mov rbx, qword[rbp - 48]
        mov dword[rbx], r12d
        mov rdi, rbx
        mov esi, 2048
        jmp ktcc_LBB157_32
ktcc_LBB157_28:
        or r12d, 1024
        jmp ktcc_LBB157_33
ktcc_LBB157_29:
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
        je ktcc_LBB157_41
        mov rdi, rbx
        mov rsi, r14
        lea rdx, [rbp - 84]
        mov ecx, r13d
        call type_decl
        jmp ktcc_LBB157_42
ktcc_LBB157_31:
        mov rbx, qword[rbp - 48]
        mov dword[rbx], r12d
        mov rdi, rbx
        mov esi, 4096
ktcc_LBB157_32:
        call parse_btype_qualify
        mov r12d, dword[rbx]
ktcc_LBB157_33:
        call next
        mov r15d, r13d
        jmp ktcc_LBB157_1
ktcc_LBB157_34:
        mov eax, r12d
        not eax
        test ax, 8208
        je ktcc_LBB157_87
        or r12d, 8192
        jmp ktcc_LBB157_81
ktcc_LBB157_36:
        lea rdi, [rbp - 80]
        mov rsi, qword[rbp - 64]
        push 7
ktcc_LBB157_37:
        pop rdx
        call struct_decl
        mov r14, qword[rbp - 48]
        jmp ktcc_LBB157_43
ktcc_LBB157_39:
        mov rbx, qword[rbp - 64]
        mov rdi, rbx
        call parse_attribute
        mov eax, dword[rbx]
        shr eax, 17
        mov r15d, r13d
        and eax, 15
        je ktcc_LBB157_1
        dec eax
        and r12d, -16
        or r12d, eax
        mov r15d, r13d
        jmp ktcc_LBB157_1
ktcc_LBB157_41:
        mov bl, byte[nocode_wanted]
        mov byte[nocode_wanted], 1
        call gexpr
        mov rax, qword[vtop]
        movups xmm0, dqword[rax]
        movaps dqword[rbp - 80], xmm0
        call vpop
        mov byte[nocode_wanted], bl
ktcc_LBB157_42:
        mov r14, qword[rbp - 48]
        push 41
        pop rdi
        call skip
        and dword[rbp - 80], -1688961
ktcc_LBB157_43:
        mov ebx, dword[rbp - 80]
        mov rax, qword[rbp - 72]
        mov qword[r14 + 8], rax
        jmp ktcc_LBB157_71
ktcc_LBB157_44:
        push 3
        jmp ktcc_LBB157_69
ktcc_LBB157_45:
        or r12d, 256
        jmp ktcc_LBB157_33
ktcc_LBB157_46:
        push 11
        jmp ktcc_LBB157_69
ktcc_LBB157_47:
        or r12d, 128
        jmp ktcc_LBB157_33
ktcc_LBB157_48:
        call next
        mov eax, r12d
        and eax, 15
        cmp eax, 13
        je ktcc_LBB157_83
        push 13
        pop rbx
        cmp eax, 9
        je ktcc_LBB157_66
        jmp ktcc_LBB157_71
ktcc_LBB157_50:
        or r12d, 512
        jmp ktcc_LBB157_33
ktcc_LBB157_51:
        xor ebx, ebx
        jmp ktcc_LBB157_70
ktcc_LBB157_52:
        push 2
        jmp ktcc_LBB157_69
ktcc_LBB157_53:
        test r14d, r14d
        jne ktcc_LBB157_84
        call sym_find
        test rax, rax
        je ktcc_LBB157_84
        mov r14, rax
        mov eax, dword[rax + 24]
        bt eax, 9
        jae ktcc_LBB157_84
        and eax, -513
        mov ebx, r12d
        and ebx, -6145
        or ebx, eax
        mov r15, qword[rbp - 48]
        mov dword[r15], ebx
        mov rax, qword[r14 + 32]
        mov qword[r15 + 8], rax
        and r12d, 6144
        je ktcc_LBB157_58
        mov rdi, r15
        mov esi, r12d
        call parse_btype_qualify
        mov ebx, dword[r15]
ktcc_LBB157_58:
        mov rax, qword[r14 + 8]
        test rax, rax
        je ktcc_LBB157_64
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rdx]
        test cl, -8
        jne ktcc_LBB157_61
        and eax, 248
        or ecx, eax
        mov dword[rdx], ecx
        mov eax, dword[r14 + 8]
ktcc_LBB157_61:
        test cl, 7
        jne ktcc_LBB157_63
        and eax, 7
        or eax, ecx
        mov dword[rdx], eax
        mov ecx, eax
        mov eax, dword[r14 + 8]
ktcc_LBB157_63:
        and eax, 256
        or eax, ecx
        mov dword[rdx], eax
ktcc_LBB157_64:
        call next
        mov r15d, r13d
        mov r14d, r13d
        mov r12d, ebx
        jmp ktcc_LBB157_1
ktcc_LBB157_65:
        call next
        mov eax, r12d
        and eax, 15
        push 9
        pop rbx
        cmp eax, 13
        jne ktcc_LBB157_71
ktcc_LBB157_66:
        and r12d, -16
        or r12d, 10
        mov r15d, r13d
        jmp ktcc_LBB157_1
ktcc_LBB157_67:
        mov ebx, r13d
        jmp ktcc_LBB157_70
ktcc_LBB157_68:
        push 8
ktcc_LBB157_69:
        pop rbx
ktcc_LBB157_70:
        call next
ktcc_LBB157_71:
        cmp dword[rbp - 52], 0
        jne ktcc_LBB157_85
        mov eax, ebx
        and eax, 15
        cmp eax, 13
        ja ktcc_LBB157_75
        mov ecx, 12292
        bt ecx, eax
        jae ktcc_LBB157_75
        xor eax, eax
        jmp ktcc_LBB157_76
ktcc_LBB157_75:
        mov al, 1
ktcc_LBB157_76:
        or r12d, ebx
        test ebx, ebx
        je ktcc_LBB157_78
        bt r12d, 9
        setae cl
        and al, cl
        mov dword[rbp - 52], 0
        mov r15d, r13d
        mov r14d, r13d
        cmp al, 1
        jne ktcc_LBB157_1
ktcc_LBB157_78:
        mov dword[rbp - 52], r13d
        jmp ktcc_LBB157_82
ktcc_LBB157_79:
        mov eax, r12d
        and eax, 8208
        cmp eax, 8192
        je ktcc_LBB157_87
        or r12d, 8208
ktcc_LBB157_81:
        call next
ktcc_LBB157_82:
        mov r15d, r13d
        mov r14d, r13d
        jmp ktcc_LBB157_1
ktcc_LBB157_83:
        and r12d, -4
        mov r15d, r13d
        jmp ktcc_LBB157_1
ktcc_LBB157_84:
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
ktcc_LBB157_85:
        lea rdi, [ktcc_L_str_162]
        jmp ktcc_LBB157_86
ktcc_LBB157_87:
        lea rdi, [ktcc_L_str_163]
ktcc_LBB157_86:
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
ktcc_LBB158_1:
        mov eax, dword[tok]
        cmp eax, 42
        jne ktcc_LBB158_10
        xor ebx, ebx
ktcc_LBB158_3:
        call next
        mov eax, dword[tok]
        add eax, r13d
        cmp eax, 17
        ja ktcc_LBB158_9
        bt r15d, eax
        jb ktcc_LBB158_3
        bt r12d, eax
        jb ktcc_LBB158_30
        bt r14d, eax
        jae ktcc_LBB158_9
        mov eax, 4096
        jmp ktcc_LBB158_8
ktcc_LBB158_30:
        mov eax, 2048
ktcc_LBB158_8:
        or ebx, eax
        jmp ktcc_LBB158_3
ktcc_LBB158_9:
        mov r12d, r14d
        mov r14, qword[rbp - 64]
        mov rdi, r14
        call mk_pointer
        or dword[r14], ebx
        mov r14d, r12d
        push 7
        pop r12
        jmp ktcc_LBB158_1
ktcc_LBB158_10:
        mov ecx, eax
        and ecx, -2
        cmp ecx, 302
        mov r12, qword[rbp - 88]
        jne ktcc_LBB158_12
        mov rdi, r12
        call parse_attribute
        mov eax, dword[tok]
ktcc_LBB158_12:
        and dword[rbp - 80], 0
        cmp eax, 40
        mov r15, qword[rbp - 64]
        jne ktcc_LBB158_16
        call next
        mov eax, dword[tok]
        and eax, -2
        cmp eax, 302
        jne ktcc_LBB158_15
        mov rdi, r12
        call parse_attribute
ktcc_LBB158_15:
        lea rdi, [rbp - 80]
        mov rsi, r12
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rbp - 44]
        call type_decl
        push 41
        pop rdi
        call skip
        jmp ktcc_LBB158_20
ktcc_LBB158_16:
        cmp eax, 256
        setl cl
        mov esi, dword[rbp - 44]
        cmp esi, 2
        setb dl
        or dl, cl
        je ktcc_LBB158_17
        test sil, 1
        je ktcc_LBB158_31
        mov rax, qword[rbp - 56]
        and dword[rax], 0
        jmp ktcc_LBB158_20
ktcc_LBB158_17:
        mov rcx, qword[rbp - 56]
        mov dword[rcx], eax
        call next
ktcc_LBB158_20:
        mov eax, dword[r15]
        mov ebx, eax
        and ebx, 1689472
        mov ecx, eax
        and ecx, -1689473
        mov dword[r15], ecx
        bt eax, 8
        jb ktcc_LBB158_21
        mov rdi, r15
        mov rsi, r12
        call post_type
        jmp ktcc_LBB158_23
ktcc_LBB158_21:
        mov r14b, byte[nocode_wanted]
        mov byte[nocode_wanted], 1
        mov rdi, r15
        mov rsi, r12
        call post_type
        mov byte[nocode_wanted], r14b
ktcc_LBB158_23:
        or dword[r15], ebx
        mov eax, dword[tok]
        and eax, -2
        cmp eax, 302
        jne ktcc_LBB158_25
        mov rdi, r12
        call parse_attribute
ktcc_LBB158_25:
        cmp dword[rbp - 80], 0
        je ktcc_LBB158_29
        lea rax, [rbp - 80]
ktcc_LBB158_27:
        mov rcx, qword[rax + 8]
        lea rax, [rcx + 24]
        cmp dword[rcx + 24], 0
        jne ktcc_LBB158_27
        movups xmm0, dqword[r15]
        movups dqword[rax], xmm0
        movups xmm0, dqword[rbp - 80]
        movups dqword[r15], xmm0
ktcc_LBB158_29:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB158_31:
        lea rdi, [ktcc_L_str_110]
        call expect
lvalue_type:
        push rbp
        mov rbp, rsp
        mov ecx, edi
        and ecx, 15
        mov eax, 4352
        cmp ecx, 1
        je ktcc_LBB159_4
        cmp ecx, 11
        je ktcc_LBB159_4
        mov eax, 256
        cmp ecx, 2
        jne ktcc_LBB159_5
        mov eax, 8448
ktcc_LBB159_4:
        and edi, 16
        shl edi, 10
        or edi, eax
        mov eax, edi
ktcc_LBB159_5:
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
        je ktcc_LBB161_4
        mov rax, qword[kt_file]
        mov esi, dword[rax + 32]
        mov edx, dword[ind]
        cmp dword[last_line_num], esi
        jne ktcc_LBB161_3
        cmp dword[last_ind], edx
        je ktcc_LBB161_4
ktcc_LBB161_3:
        sub edx, dword[func_ind]
        push 68
        pop rdi
        call put_stabn
        mov eax, dword[ind]
        mov dword[last_ind], eax
        mov rax, qword[kt_file]
        mov eax, dword[rax + 32]
        mov dword[last_line_num], eax
ktcc_LBB161_4:
        test ebx, ebx
        je ktcc_LBB161_6
        xor edi, edi
        call vpushi
        mov rax, qword[vtop]
        mov dword[rax], 3
ktcc_LBB161_6:
        mov eax, dword[tok]
        lea ecx, [rax - 310]
        cmp ecx, 3
        jb ktcc_LBB161_21
        cmp eax, 123
        je ktcc_LBB161_27
        cmp eax, 299
        je ktcc_LBB161_22
        cmp eax, 261
        je ktcc_LBB161_72
        cmp eax, 262
        je ktcc_LBB161_41
        cmp eax, 263
        je ktcc_LBB161_75
        cmp eax, 264
        je ktcc_LBB161_54
        cmp eax, 268
        je ktcc_LBB161_69
        mov dword[rbp - 44], r15d
        cmp eax, 269
        je ktcc_LBB161_68
        cmp eax, 270
        je ktcc_LBB161_25
        cmp eax, 271
        je ktcc_LBB161_51
        cmp eax, 272
        je ktcc_LBB161_45
        cmp eax, 259
        jne ktcc_LBB161_64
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
        jne ktcc_LBB161_97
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
        jmp ktcc_LBB161_98
ktcc_LBB161_21:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp asm_instr
ktcc_LBB161_22:
        call next
        push 58
        pop rdi
        call skip
        test r13, r13
        je ktcc_LBB161_129
        cmp dword[r13], 0
        jne ktcc_LBB161_132
        mov eax, dword[ind]
        mov dword[r13], eax
        xor ebx, ebx
        jmp ktcc_LBB161_116
ktcc_LBB161_25:
        test r14, r14
        je ktcc_LBB161_130
        call vla_sp_restore_root
        mov edi, dword[r14]
        call gjmp
        mov dword[r14], eax
        jmp ktcc_LBB161_43
ktcc_LBB161_27:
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
        jne ktcc_LBB161_32
        mov qword[rbp - 96], r14
        lea r14, [local_label_stack]
        push 2
        pop r12
ktcc_LBB161_29:
        call next
        mov esi, dword[tok]
        cmp esi, 312
        jle ktcc_LBB161_128
        mov rdi, r14
        mov edx, r12d
        call label_push
        call next
        cmp dword[tok], 44
        je ktcc_LBB161_29
        push 59
        pop rdi
        call skip
        mov r12d, dword[tok]
        mov r14, qword[rbp - 96]
ktcc_LBB161_32:
        mov dword[rbp - 44], r15d
        push 125
        pop r15
        mov dword[rbp - 48], ebx
ktcc_LBB161_33:
        cmp r12d, 125
        je ktcc_LBB161_85
        cmp r12d, 313
        jl ktcc_LBB161_36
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
        je ktcc_LBB161_37
ktcc_LBB161_36:
        push 50
        pop rdi
        call decl
ktcc_LBB161_37:
        cmp dword[tok], 125
        mov r12d, r15d
        je ktcc_LBB161_33
        test ebx, ebx
        je ktcc_LBB161_40
        call vpop
ktcc_LBB161_40:
        mov rdi, qword[rbp - 72]
        mov rsi, r14
        mov rdx, qword[rbp - 64]
        mov rcx, r13
        mov r8d, dword[rbp - 44]
        mov r9d, ebx
        call block
        mov r12d, dword[tok]
        jmp ktcc_LBB161_33
ktcc_LBB161_41:
        mov rbx, qword[rbp - 72]
        test rbx, rbx
        je ktcc_LBB161_131
        mov edi, dword[rbx]
        call gjmp
        mov dword[rbx], eax
ktcc_LBB161_43:
        call next
ktcc_LBB161_44:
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
ktcc_LBB161_45:
        test r12, r12
        je ktcc_LBB161_129
        call next
        call expr_const
        mov ebx, eax
        cmp dword[tok], 200
        mov r15d, eax
        jne ktcc_LBB161_49
        call next
        call expr_const
        mov r15d, eax
        cmp eax, ebx
        jge ktcc_LBB161_49
        lea rdi, [ktcc_L_str_194]
        xor eax, eax
        call tcc_warning
ktcc_LBB161_49:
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
        jne ktcc_LBB161_103
        mov edi, 148
        call gen_op
        xor esi, esi
        jmp ktcc_LBB161_104
ktcc_LBB161_51:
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
        jne ktcc_LBB161_53
        mov esi, dword[ind]
        mov dword[rbp - 52], esi
ktcc_LBB161_53:
        mov edi, dword[rbp - 88]
        call gsym_addr
        mov edi, dword[rbp - 112]
        call gsym
        jmp ktcc_LBB161_112
ktcc_LBB161_54:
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
        je ktcc_LBB161_57
        push 50
        pop rdi
        push 1
        pop rsi
        call decl0
        test eax, eax
        jne ktcc_LBB161_57
        call gexpr
        call vpop
ktcc_LBB161_57:
        push 59
        pop rdi
        call skip
        mov r15d, dword[ind]
        call vla_sp_restore
        and dword[rbp - 112], 0
        and dword[rbp - 88], 0
        cmp dword[tok], 59
        je ktcc_LBB161_59
        call gexpr
        push 1
        pop rdi
        xor esi, esi
        call gvtst
        mov dword[rbp - 112], eax
ktcc_LBB161_59:
        push 59
        pop rdi
        call skip
        cmp dword[tok], 41
        je ktcc_LBB161_61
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
ktcc_LBB161_61:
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
        jne ktcc_LBB161_63
        mov edi, r15d
        call gjmp_addr
ktcc_LBB161_63:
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
        jmp ktcc_LBB161_112
ktcc_LBB161_64:
        call is_label
        mov dword[rbp - 88], eax
        test eax, eax
        je ktcc_LBB161_105
        mov r15d, eax
        mov qword[rbp - 96], r14
        mov edi, eax
        call label_find
        test rax, rax
        je ktcc_LBB161_113
        mov r14, rax
        cmp qword[rax + 8], 0
        je ktcc_LBB161_134
        mov edi, dword[r14 + 40]
        call gsym
        and qword[r14 + 8], 0
        jmp ktcc_LBB161_114
ktcc_LBB161_68:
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
        jmp ktcc_LBB161_112
ktcc_LBB161_69:
        call next
        mov r14d, dword[tok]
        cmp r14d, 42
        jne ktcc_LBB161_99
        call next
        call gexpr
        mov rax, qword[vtop]
        mov eax, dword[rax]
        and eax, 15
        cmp eax, 4
        jne ktcc_LBB161_133
        push 1
        pop rdi
        call gcall_or_jmp
        add qword[vtop], -80
        jmp ktcc_LBB161_44
ktcc_LBB161_72:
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
        jne ktcc_LBB161_74
        mov edi, ebx
        call gjmp_addr
ktcc_LBB161_74:
        mov edi, dword[rbp - 112]
        call gsym
        mov edi, dword[rbp - 88]
        mov esi, ebx
        call gsym_addr
        jmp ktcc_LBB161_112
ktcc_LBB161_75:
        call next
        cmp dword[tok], 59
        je ktcc_LBB161_111
        call gexpr
        lea rdi, [func_vt]
        call gen_assign_cast
        mov eax, dword[func_vt]
        mov ecx, eax
        and ecx, 15
        lea edx, [rcx - 8]
        cmp edx, 3
        jb ktcc_LBB161_108
        cmp ecx, 15
        je ktcc_LBB161_108
        cmp ecx, 7
        jne ktcc_LBB161_125
        lea rdi, [func_vt]
        lea rsi, [rbp - 88]
        lea rdx, [rbp - 52]
        lea rcx, [rbp - 148]
        call gfunc_sret
        test eax, eax
        je ktcc_LBB161_127
        lea rdi, [func_vt]
        lea rsi, [rbp - 124]
        call type_size
        mov rcx, qword[vtop]
        cmp word[rcx + 16], 306
        mov ebx, dword[rbp - 52]
        lea edx, [rbx - 1]
        jne ktcc_LBB161_82
        movsxd rsi, edx
        test qword[rcx + 32], rsi
        je ktcc_LBB161_84
ktcc_LBB161_82:
        test dword[rbp - 124], edx
        je ktcc_LBB161_84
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
ktcc_LBB161_84:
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
        jmp ktcc_LBB161_109
ktcc_LBB161_85:
        lea rdi, [local_label_stack]
        mov rsi, qword[rbp - 136]
        call label_pop
        test ebx, ebx
        mov ebx, dword[rbp - 120]
        mov rsi, qword[rbp - 144]
        je ktcc_LBB161_92
        mov rax, qword[vtop]
        mov ecx, dword[rax]
        and ecx, 15
        add ecx, -5
        cmp ecx, 2
        ja ktcc_LBB161_92
        mov rax, qword[rax + 8]
ktcc_LBB161_88:
        test rax, rax
        je ktcc_LBB161_92
        mov rax, qword[rax + 48]
        cmp rax, rsi
        jne ktcc_LBB161_88
        lea rdi, [ktcc_L_str_190]
ktcc_LBB161_91:
        xor eax, eax
        call tcc_error
ktcc_LBB161_92:
        mov rax, qword[scope_stack_bottom]
        mov rax, qword[rax + 40]
        mov qword[scope_stack_bottom], rax
        lea rdi, [local_stack]
        call sym_pop
        cmp dword[vlas_in_scope], ebx
        jle ktcc_LBB161_96
        test ebx, ebx
        mov eax, dword[rbp - 116]
        jne ktcc_LBB161_95
        mov eax, dword[vla_sp_root_loc]
ktcc_LBB161_95:
        mov dword[vla_sp_loc], eax
        call vla_sp_restore
ktcc_LBB161_96:
        mov dword[vlas_in_scope], ebx
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp next
ktcc_LBB161_97:
        mov edi, dword[rbp - 64]
ktcc_LBB161_98:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gsym
ktcc_LBB161_99:
        cmp r14d, 313
        jl ktcc_LBB161_128
        mov edi, r14d
        call label_find
        test rax, rax
        je ktcc_LBB161_121
        mov rbx, rax
        cmp qword[rax + 8], 2
        jne ktcc_LBB161_122
        mov qword[rbx + 8], 1
        jmp ktcc_LBB161_122
ktcc_LBB161_103:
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
ktcc_LBB161_104:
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
        jmp ktcc_LBB161_115
ktcc_LBB161_105:
        cmp dword[tok], 59
        je ktcc_LBB161_44
        test ebx, ebx
        je ktcc_LBB161_126
        call vpop
        call gexpr
        jmp ktcc_LBB161_44
ktcc_LBB161_108:
        cmp eax, 10
        mov eax, 128
        mov edi, 4096
        cmove edi, eax
ktcc_LBB161_109:
        call gv
ktcc_LBB161_110:
        add qword[vtop], -80
ktcc_LBB161_111:
        push 59
        pop rdi
        call skip
        mov edi, dword[rsym]
        call gjmp
        mov dword[rsym], eax
ktcc_LBB161_112:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB161_113:
        lea rdi, [global_label_stack]
        mov esi, r15d
        xor edx, edx
        call label_push
        mov r14, rax
ktcc_LBB161_114:
        mov r15d, dword[rbp - 44]
        movsxd rax, dword[ind]
        mov qword[r14 + 40], rax
        call vla_sp_restore
ktcc_LBB161_115:
        mov r14, qword[rbp - 96]
ktcc_LBB161_116:
        cmp dword[tok], 125
        jne ktcc_LBB161_118
        lea rdi, [ktcc_L_str_198]
        xor eax, eax
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp tcc_warning
ktcc_LBB161_118:
        test ebx, ebx
        je ktcc_LBB161_120
        call vpop
ktcc_LBB161_120:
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
ktcc_LBB161_121:
        lea rdi, [global_label_stack]
        push 1
        pop rdx
        mov esi, r14d
        call label_push
        mov rbx, rax
ktcc_LBB161_122:
        call vla_sp_restore_root
        test byte[rbx + 8], 1
        mov edi, dword[rbx + 40]
        jne ktcc_LBB161_124
        call gjmp_addr
        jmp ktcc_LBB161_43
ktcc_LBB161_124:
        call gjmp
        cdqe
        mov qword[rbx + 40], rax
        jmp ktcc_LBB161_43
ktcc_LBB161_125:
        push 4
        pop rdi
        jmp ktcc_LBB161_109
ktcc_LBB161_126:
        call gexpr
        call vpop
        jmp ktcc_LBB161_44
ktcc_LBB161_127:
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
        jmp ktcc_LBB161_110
ktcc_LBB161_128:
        lea rdi, [ktcc_L_str_109]
        call expect
ktcc_LBB161_129:
        lea rdi, [ktcc_L_str_193]
        call expect
ktcc_LBB161_130:
        lea rdi, [ktcc_L_str_192]
        jmp ktcc_LBB161_91
ktcc_LBB161_131:
        lea rdi, [ktcc_L_str_191]
        jmp ktcc_LBB161_91
ktcc_LBB161_132:
        lea rdi, [ktcc_L_str_195]
        jmp ktcc_LBB161_91
ktcc_LBB161_133:
        lea rdi, [ktcc_L_str_196]
        call expect
ktcc_LBB161_134:
        mov edi, dword[r14]
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_197]
        mov rsi, rax
        xor eax, eax
        call tcc_error
test_lvalue:
        mov rax, qword[vtop]
        test byte[rax + 17], 1
        je ktcc_LBB162_2
        ret
ktcc_LBB162_2:
        push rbp
        mov rbp, rsp
        lea rdi, [ktcc_L_str_279]
        call expect
type_size:
        mov ecx, dword[rdi]
        mov eax, ecx
        and eax, 15
        cmp eax, 4
        je ktcc_LBB163_14
        cmp eax, 12
        je ktcc_LBB163_15
        cmp eax, 9
        je ktcc_LBB163_15
        cmp eax, 10
        je ktcc_LBB163_8
        cmp eax, 7
        jne ktcc_LBB163_11
        mov rax, qword[rdi + 8]
        mov ecx, dword[rax + 8]
        mov dword[rsi], ecx
ktcc_LBB163_6:
        mov eax, dword[rax + 16]
        ret
ktcc_LBB163_8:
        mov dword[rsi], 16
ktcc_LBB163_9:
        push 16
        jmp ktcc_LBB163_10
ktcc_LBB163_11:
        test cl, 7
        je ktcc_LBB163_17
        cmp eax, 2
        jne ktcc_LBB163_18
        mov dword[rsi], 2
        push 2
        jmp ktcc_LBB163_10
ktcc_LBB163_14:
        test cl, 32
        jne ktcc_LBB163_16
ktcc_LBB163_15:
        mov dword[rsi], 8
        push 8
ktcc_LBB163_10:
        pop rax
        ret
ktcc_LBB163_16:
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
ktcc_LBB163_17:
        mov dword[rsi], 4
        push 4
        jmp ktcc_LBB163_10
ktcc_LBB163_18:
        not ecx
        test cl, 14
        jne ktcc_LBB163_20
        mov dword[rsi], 8
        jmp ktcc_LBB163_9
ktcc_LBB163_20:
        cmp eax, 5
        jne ktcc_LBB163_22
        mov dword[rsi], 4
        mov rax, qword[rdi + 8]
        jmp ktcc_LBB163_6
ktcc_LBB163_22:
        mov dword[rsi], 1
        push 1
        jmp ktcc_LBB163_10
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
        jne ktcc_LBB165_1
        push rbp
        mov rbp, rsp
        call type_size
        mov edi, eax
        pop rbp
        jmp vpushi
ktcc_LBB165_1:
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
        jne ktcc_LBB166_4
        lea ecx, [rax - 129]
        cmp ecx, 2
        jb ktcc_LBB166_4
        cmp eax, 252
        je ktcc_LBB166_4
        cmp eax, 222
        jne ktcc_LBB166_8
ktcc_LBB166_4:
        call test_lvalue
        mov ebx, dword[tok]
        call next
        cmp ebx, 61
        jne ktcc_LBB166_6
        call expr_eq
        jmp ktcc_LBB166_7
ktcc_LBB166_6:
        call vdup
        call expr_eq
        and ebx, 127
        mov edi, ebx
        call gen_op
ktcc_LBB166_7:
        add rsp, 8
        pop rbx
        pop rbp
        jmp vstore
ktcc_LBB166_8:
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
        je ktcc_LBB167_2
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
ktcc_LBB167_2:
        lea rdi, [ktcc_L_str_280]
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
        je ktcc_LBB170_5
        cmp byte[nocode_wanted], 0
        je ktcc_LBB170_2
        call vdup
        jmp ktcc_LBB170_4
ktcc_LBB170_5:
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
ktcc_LBB170_2:
        call gv_dup
ktcc_LBB170_4:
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
        jb ktcc_LBB171_3
        movzx ecx, word[rax + 16]
        mov edx, ecx
        and edx, 63
        cmp dx, 51
        setne dl
        and ecx, 62
        cmp cx, 52
        setne cl
        test dl, cl
        jne ktcc_LBB171_3
        push 1
        pop rdi
        call gv
        mov rax, qword[vtop]
ktcc_LBB171_3:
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
        jae ktcc_LBB172_1
        push rbp
        mov rbp, rsp
        mov rax, qword[table_ident]
        movsxd rcx, edi
        mov rax, qword[rax + 8*rcx]
        mov rax, qword[rax + 16]
        pop rbp
        ret
ktcc_LBB172_1:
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
        je ktcc_LBB173_1
        mov rdx, qword[rcx]
        jmp ktcc_LBB173_4
ktcc_LBB173_1:
        xor edx, edx
ktcc_LBB173_2:
        mov rsi, rcx
        mov rdi, qword[rcx]
        lea rcx, [rdi + 56]
        test rdi, rdi
        jne ktcc_LBB173_2
        mov rcx, rsi
ktcc_LBB173_4:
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
        jae ktcc_LBB176_1
        push rbp
        mov rbp, rsp
        mov rax, qword[table_ident]
        movsxd rcx, edi
        mov rax, qword[rax + 8*rcx]
        mov rax, qword[rax + 32]
        pop rbp
        ret
ktcc_LBB176_1:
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
        jne ktcc_LBB177_2
        mov esi, 128
        or esi, dword[func_old_type]
        mov edi, ebx
        call global_identifier_push
        mov rcx, qword[func_old_type+8]
        mov qword[rax + 32], rcx
        mov qword[rax + 8], 560
ktcc_LBB177_2:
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
ktcc_LBB180_1:
        mov rax, r13
        add rax, r15
        je ktcc_LBB180_7
        mov ebx, edi
        mov rdi, qword[vtop]
        add rdi, r15
        xor esi, esi
        lea rdx, [rbp - 44]
        mov rcx, r14
        mov r8, r12
        call classify_x86_64_arg
        cmp eax, 2
        je ktcc_LBB180_5
        cmp eax, 3
        jne ktcc_LBB180_6
        mov eax, dword[rbp - 96]
        add eax, dword[rbp - 48]
        mov dword[rbp - 96], eax
        jmp ktcc_LBB180_6
ktcc_LBB180_5:
        mov eax, dword[rbp - 92]
        add eax, dword[rbp - 48]
        mov dword[rbp - 92], eax
ktcc_LBB180_6:
        mov edi, ebx
        add r15, -80
        jmp ktcc_LBB180_1
ktcc_LBB180_7:
        xor ebx, ebx
        xor ecx, ecx
        mov eax, dword[rbp - 96]
        mov r13d, eax
        mov eax, dword[rbp - 92]
        mov r15d, eax
ktcc_LBB180_8:
        cmp ecx, edi
        mov qword[rbp - 64], rbx
        je ktcc_LBB180_67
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
ktcc_LBB180_10:
        cmp r14, r12
        jge ktcc_LBB180_27
        cmp dword[rbp - 72], edi
        jne ktcc_LBB180_27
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
        je ktcc_LBB180_20
        cmp eax, 2
        je ktcc_LBB180_16
        cmp eax, 3
        mov edi, ebx
        je ktcc_LBB180_18
        cmp eax, 1
        je ktcc_LBB180_21
        jmp ktcc_LBB180_24
ktcc_LBB180_16:
        mov eax, r15d
        sub eax, dword[rbp - 48]
        cmp r15d, 6
        mov r15d, eax
        mov edi, ebx
        jg ktcc_LBB180_21
        mov ecx, edi
        mov qword[rbp - 72], rcx
        mov r15d, eax
        jmp ktcc_LBB180_26
ktcc_LBB180_18:
        mov ecx, dword[rbp - 100]
        mov eax, ecx
        sub eax, dword[rbp - 48]
        cmp ecx, 8
        mov dword[rbp - 100], eax
        jg ktcc_LBB180_21
        mov ecx, edi
        mov qword[rbp - 72], rcx
        mov dword[rbp - 100], eax
        jmp ktcc_LBB180_26
ktcc_LBB180_20:
        mov edi, ebx
ktcc_LBB180_21:
        cmp dword[rbp - 76], 16
        jne ktcc_LBB180_23
        mov eax, r14d
        jmp ktcc_LBB180_25
ktcc_LBB180_23:
        mov eax, dword[rbp - 52]
        add eax, dword[rbp - 44]
        mov dword[rbp - 52], eax
ktcc_LBB180_24:
        mov eax, edi
ktcc_LBB180_25:
        mov qword[rbp - 72], rax
ktcc_LBB180_26:
        inc r14
        mov rax, -4294967296
        add r13, rax
        jmp ktcc_LBB180_10
ktcc_LBB180_27:
        mov r13d, dword[rbp - 52]
        and r13d, 15
        je ktcc_LBB180_32
        mov r14d, edi
        mov rax, qword[vtop]
        lea rcx, [__vstack+80]
        cmp rax, rcx
        mov r15, qword[rbp - 120]
        jb ktcc_LBB180_31
        movzx eax, word[rax + 16]
        and eax, 63
        cmp ax, 51
        jne ktcc_LBB180_31
        push 1
        pop rdi
        call gv
ktcc_LBB180_31:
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
        jmp ktcc_LBB180_56
ktcc_LBB180_32:
        mov r15, qword[rbp - 120]
        jmp ktcc_LBB180_56
ktcc_LBB180_33:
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
        jb ktcc_LBB180_39
        cmp ecx, 7
        mov qword[rbp - 88], r12
        je ktcc_LBB180_42
        cmp ecx, 10
        je ktcc_LBB180_100
        cmp eax, 2
        jne ktcc_LBB180_100
        mov r14b, 1
        mov rax, qword[rbp - 112]
        cmp eax, 7
        jl ktcc_LBB180_51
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
        jmp ktcc_LBB180_50
ktcc_LBB180_39:
        cmp eax, 3
        jne ktcc_LBB180_100
        mov r14b, 1
        cmp r12d, 9
        jl ktcc_LBB180_46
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
        jmp ktcc_LBB180_51
ktcc_LBB180_42:
        cmp eax, 2
        je ktcc_LBB180_47
        cmp eax, 3
        jne ktcc_LBB180_49
        mov r14b, 1
        cmp r12d, 9
        jl ktcc_LBB180_51
        sub r12d, dword[rbp - 48]
        mov qword[rbp - 88], r12
        jmp ktcc_LBB180_49
ktcc_LBB180_46:
        mov qword[rbp - 88], r12
        jmp ktcc_LBB180_51
ktcc_LBB180_47:
        mov r14b, 1
        mov rax, qword[rbp - 112]
        cmp eax, 7
        jl ktcc_LBB180_51
        sub eax, dword[rbp - 48]
        mov qword[rbp - 112], rax
ktcc_LBB180_49:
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
ktcc_LBB180_50:
        mov qword[rbp - 64], rax
ktcc_LBB180_51:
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
        je ktcc_LBB180_53
        mov r15d, edi
        mov edi, dword[rbp - 52]
        jmp ktcc_LBB180_56
ktcc_LBB180_53:
        call vrotb
        mov rax, qword[vtop]
        cmp dword[rax], r12d
        jne ktcc_LBB180_100
        cmp word[rax + 16], r13w
        jne ktcc_LBB180_100
        call vpop
        mov edi, dword[rbp - 52]
        dec edi
        mov rax, qword[rbp - 72]
        dec eax
        mov qword[rbp - 72], rax
ktcc_LBB180_56:
        mov r12, qword[rbp - 88]
        cmp r15d, dword[rbp - 72]
        jl ktcc_LBB180_33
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
ktcc_LBB180_58:
        cmp dword[rbp - 72], edi
        jge ktcc_LBB180_65
        mov r12d, edi
        mov rdi, qword[vtop]
        add rdi, rbx
        xor esi, esi
        lea rdx, [rbp - 44]
        lea rcx, [rbp - 76]
        lea r8, [rbp - 48]
        call classify_x86_64_arg
        cmp dword[rbp - 76], 16
        jne ktcc_LBB180_66
        mov r13d, eax
        mov edi, r14d
        call vrotb
        mov rax, qword[vtop]
        mov eax, dword[rax]
        and eax, 15
        cmp eax, 10
        jne ktcc_LBB180_62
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
        jmp ktcc_LBB180_64
ktcc_LBB180_62:
        cmp r13d, 1
        jne ktcc_LBB180_100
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
ktcc_LBB180_64:
        mov rax, qword[rbp - 64]
        add eax, r13d
        mov qword[rbp - 64], rax
        call vpop
        mov edi, r12d
        dec edi
        jmp ktcc_LBB180_58
ktcc_LBB180_65:
        mov rcx, qword[rbp - 72]
        mov edi, dword[rbp - 52]
        mov rbx, qword[rbp - 64]
        mov r15, qword[rbp - 112]
        mov r13, qword[rbp - 88]
        jmp ktcc_LBB180_8
ktcc_LBB180_66:
        mov rcx, qword[rbp - 72]
        mov rbx, qword[rbp - 64]
        mov r15, qword[rbp - 112]
        mov r13, qword[rbp - 88]
        mov edi, r12d
        jmp ktcc_LBB180_8
ktcc_LBB180_67:
        mov r14, rcx
        xor edi, edi
        call save_regs
        cmp r15d, 7
        jge ktcc_LBB180_100
        cmp r13d, 8
        jg ktcc_LBB180_100
        xor ebx, ebx
        test r14d, r14d
        cmovg ebx, r14d
        lea r12, [rbp - 208]
        lea r14, [rbp - 44]
ktcc_LBB180_70:
        sub ebx, 1
        jb ktcc_LBB180_90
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
        je ktcc_LBB180_77
        cmp eax, 3
        jne ktcc_LBB180_89
        mov eax, dword[rbp - 48]
        cmp eax, 1
        je ktcc_LBB180_84
        cmp eax, 2
        jne ktcc_LBB180_100
        mov edi, 4096
        call gv
        mov r14d, r13d
        add r14d, -2
        je ktcc_LBB180_87
        mov edi, 10255
        call o
        lea edi, [8*r14 + 192]
        call o
        mov edi, 10255
        call o
        lea edi, [8*r13 + 185]
        call o
        mov r13d, r14d
        jmp ktcc_LBB180_88
ktcc_LBB180_77:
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
        jne ktcc_LBB180_79
        or r15d, 8
        jmp ktcc_LBB180_80
ktcc_LBB180_79:
        movsxd rax, r15d
        lea rcx, [arg_regs]
        movzx r15d, byte[rax + rcx]
ktcc_LBB180_80:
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
        jne ktcc_LBB180_83
        mov r15, r13
        lea r14d, [r13 + 1]
        mov eax, r14d
        and eax, -2
        cmp eax, 2
        mov r13, qword[rbp - 88]
        lea r12, [rbp - 208]
        jne ktcc_LBB180_85
        or r14d, 8
        jmp ktcc_LBB180_86
ktcc_LBB180_83:
        mov r15, r13
        mov r13, qword[rbp - 88]
        lea r12, [rbp - 208]
        jmp ktcc_LBB180_88
ktcc_LBB180_84:
        dec r13d
        mov edi, 4096
        mov ecx, r13d
        shl edi, cl
        call gv
        jmp ktcc_LBB180_89
ktcc_LBB180_85:
        movsxd rax, r14d
        lea rcx, [arg_regs]
        movzx r14d, byte[rax + rcx]
ktcc_LBB180_86:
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
        jmp ktcc_LBB180_88
ktcc_LBB180_87:
        xor r13d, r13d
ktcc_LBB180_88:
        lea r14, [rbp - 44]
ktcc_LBB180_89:
        add qword[vtop], -80
        jmp ktcc_LBB180_70
ktcc_LBB180_90:
        test r15d, r15d
        jne ktcc_LBB180_100
        test r13d, r13d
        mov ebx, dword[rbp - 92]
        jne ktcc_LBB180_100
        xor edi, edi
        call save_regs
        cmp ebx, 3
        jl ktcc_LBB180_95
        mov edi, 13797708
        call o
        cmp ebx, 3
        je ktcc_LBB180_95
        mov edi, 14256460
        call o
ktcc_LBB180_95:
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
        je ktcc_LBB180_99
        movsx eax, bl
        cmp eax, ebx
        jne ktcc_LBB180_98
        mov edi, 12878664
        call o
        mov edi, ebx
        call g
        jmp ktcc_LBB180_99
ktcc_LBB180_98:
        mov edi, 12878152
        mov esi, ebx
        call oad
ktcc_LBB180_99:
        add qword[vtop], -80
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB180_100:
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
        jae ktcc_LBB181_5
        mov rbx, rdx
        mov r14d, esi
        mov r15, rdi
        lea rcx, [__vstack+80]
        cmp rax, rcx
        jb ktcc_LBB181_4
        movzx ecx, word[rax + 16]
        mov edx, ecx
        and edx, 63
        cmp dx, 51
        setne dl
        and ecx, 62
        cmp cx, 52
        setne cl
        test dl, cl
        jne ktcc_LBB181_4
        push 1
        pop rdi
        call gv
        mov rax, qword[vtop]
ktcc_LBB181_4:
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
ktcc_LBB181_5:
        lea rdi, [ktcc_L_str_282]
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
        jne ktcc_LBB182_7
        or cl, al
        and cl, sil
        and dl, al
        or dl, cl
        je ktcc_LBB182_7
        mov eax, r15d
        and eax, 407603
        mov dword[rdi], eax
        mov r12w, 1024
        bt r15d, 11
        jae ktcc_LBB182_4
        lea rdi, [ktcc_L_str_128]
        xor eax, eax
        call tcc_warning
        jmp ktcc_LBB182_4
ktcc_LBB182_7:
        test r15b, 64
        jne ktcc_LBB182_9
        add rdi, -80
        call gen_assign_cast
ktcc_LBB182_9:
        cmp ebx, 7
        jne ktcc_LBB182_10
        cmp byte[nocode_wanted], 0
        je ktcc_LBB182_30
        call vswap
        jmp ktcc_LBB182_13
ktcc_LBB182_10:
        xor r12d, r12d
ktcc_LBB182_4:
        test r15b, 64
        jne ktcc_LBB182_5
        cmp byte[nocode_wanted], 0
        jne ktcc_LBB182_29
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
        jne ktcc_LBB182_25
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
ktcc_LBB182_25:
        not r15d
        test r15b, 14
        jne ktcc_LBB182_27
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
        jmp ktcc_LBB182_28
ktcc_LBB182_5:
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
        jne ktcc_LBB182_14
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
        jmp ktcc_LBB182_18
ktcc_LBB182_14:
        call vdup
        mov rsi, qword[vtop]
        lea rdi, [rsi - 80]
        add rsi, -160
        push 80
        pop rcx
        rep movsb
        cmp r13d, 12
        jne ktcc_LBB182_16
        mov rdi, r15
        mov ecx, r12d
        shl rdi, cl
        not rdi
        call vpushll
        jmp ktcc_LBB182_17
ktcc_LBB182_30:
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
ktcc_LBB182_27:
        add rsi, -80
        mov edi, ebx
ktcc_LBB182_28:
        call kt_store
ktcc_LBB182_29:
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
ktcc_LBB182_16:
        mov edi, r14d
        mov ecx, r12d
        shl edi, cl
        not edi
        call vpushi
ktcc_LBB182_17:
        push 38
        pop rdi
        call gen_op
ktcc_LBB182_18:
        mov edi, ebx
        call vpushi
        push 1
        pop rdi
        call gen_op
        call vswap
        mov ecx, r12d
        cmp r13d, 12
        jne ktcc_LBB182_20
        shl r15, cl
        not r15
        mov ecx, ebx
        shl r15, cl
        not r15
        mov rdi, r15
        call vpushll
        jmp ktcc_LBB182_21
ktcc_LBB182_20:
        shl r14d, cl
        not r14d
        mov ecx, ebx
        shl r14d, cl
        not r14d
        mov edi, r14d
        call vpushi
ktcc_LBB182_21:
        push 38
        pop rdi
        call gen_op
        push 124
        pop rdi
        call gen_op
        call vstore
ktcc_LBB182_13:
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
        jg ktcc_LBB184_4
        mov rcx, qword[table_ident]
        add ebx, -256
        movsxd rdx, ebx
        mov rcx, qword[rcx + 8*rdx]
        add rcx, 32
ktcc_LBB184_2:
        mov rdx, rcx
        mov rsi, qword[rcx]
        lea rcx, [rsi + 56]
        test rsi, rsi
        jne ktcc_LBB184_2
        and qword[rax + 56], 0
        mov qword[rdx], rax
ktcc_LBB184_4:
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
        jb ktcc_LBB185_9
        mov ebx, r8d
        mov r14d, ecx
        mov r13, rsi
        test al, 32
        mov qword[rbp - 80], rsi
        mov dword[rbp - 44], r8d
        jne ktcc_LBB185_15
        and eax, 15
        cmp eax, 7
        jne ktcc_LBB185_29
        test r13, r13
        sete cl
        test r14d, r14d
        setne dl
        mov eax, dword[tok]
        cmp eax, 123
        setne sil
        and sil, dl
        test sil, cl
        jne ktcc_LBB185_31
        cmp eax, 40
        jne ktcc_LBB185_84
        call next
        mov rax, qword[tcc_state]
        cmp dword[rax + 76], 0
        je ktcc_LBB185_87
        xor r15d, r15d
ktcc_LBB185_7:
        cmp dword[tok], 40
        jne ktcc_LBB185_85
        inc r15d
        call next
        jmp ktcc_LBB185_7
ktcc_LBB185_9:
        cmp dword[vlas_in_scope], 0
        jne ktcc_LBB185_13
        mov edi, dword[vla_sp_root_loc]
        cmp edi, -1
        jne ktcc_LBB185_12
        mov edi, dword[loc]
        add edi, -8
        mov dword[loc], edi
        mov dword[vla_sp_root_loc], edi
ktcc_LBB185_12:
        call gen_vla_sp_save
ktcc_LBB185_13:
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
ktcc_LBB185_14:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB185_15:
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
        jne ktcc_LBB185_18
        cmp eax, 123
        jne ktcc_LBB185_122
        push 123
        pop rdi
        call skip
        mov eax, dword[tok]
ktcc_LBB185_18:
        cmp eax, 185
        mov dword[rbp - 72], r12d
        mov qword[rbp - 168], rbx
        je ktcc_LBB185_54
        cmp eax, 186
        jne ktcc_LBB185_21
        mov rcx, qword[rbp - 96]
        test byte[rcx], 15
        je ktcc_LBB185_55
ktcc_LBB185_21:
        lea rcx, [rbp - 120]
        and dword[rcx], 0
        xor r15d, r15d
ktcc_LBB185_22:
        cmp eax, 125
        je ktcc_LBB185_52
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
        je ktcc_LBB185_121
        test r12d, r12d
        sete al
        mov edx, r14d
        sub edx, r15d
        setg cl
        and cl, al
        cmp cl, 1
        mov ebx, dword[rbp - 84]
        jne ktcc_LBB185_26
        mov eax, r15d
        imul eax, ebx
        movsxd rsi, eax
        add rsi, qword[rbp - 56]
        imul edx, ebx
        mov rdi, r13
        call init_putz
ktcc_LBB185_26:
        inc r14d
        cmp r14d, r15d
        cmovg r15d, r14d
        mov dword[rbp - 120], r14d
        mov r12d, dword[rbp - 72]
        cmp r14d, r12d
        setge al
        test byte[rbp - 68], al
        jne ktcc_LBB185_53
        cmp dword[tok], 125
        je ktcc_LBB185_53
        push 44
        pop rdi
        call skip
        mov eax, dword[tok]
        jmp ktcc_LBB185_22
ktcc_LBB185_29:
        cmp dword[tok], 123
        jne ktcc_LBB185_31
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
ktcc_LBB185_31:
        test ebx, ebx
        je ktcc_LBB185_72
        xor ebx, ebx
        xor r14d, r14d
ktcc_LBB185_33:
        test r14d, r14d
        setg al
        test ebx, ebx
        setg cl
        or cl, al
        mov eax, dword[tok]
        je ktcc_LBB185_39
        cmp eax, 40
        je ktcc_LBB185_48
        cmp eax, 41
        je ktcc_LBB185_45
        cmp eax, 123
        je ktcc_LBB185_47
        cmp eax, 125
        je ktcc_LBB185_49
        cmp eax, -1
        je ktcc_LBB185_14
        jmp ktcc_LBB185_51
ktcc_LBB185_39:
        cmp eax, 40
        je ktcc_LBB185_48
        cmp eax, 41
        je ktcc_LBB185_45
        cmp eax, 123
        je ktcc_LBB185_47
        cmp eax, -1
        je ktcc_LBB185_14
        cmp eax, 44
        je ktcc_LBB185_14
        cmp eax, 125
        je ktcc_LBB185_14
        jmp ktcc_LBB185_51
ktcc_LBB185_45:
        mov eax, r14d
        or eax, ebx
        je ktcc_LBB185_14
        dec r14d
        jmp ktcc_LBB185_51
ktcc_LBB185_47:
        inc ebx
        jmp ktcc_LBB185_51
ktcc_LBB185_48:
        inc r14d
        jmp ktcc_LBB185_51
ktcc_LBB185_49:
        mov eax, r14d
        or eax, ebx
        je ktcc_LBB185_14
        dec ebx
ktcc_LBB185_51:
        call next
        jmp ktcc_LBB185_33
ktcc_LBB185_52:
        mov r14d, dword[rbp - 44]
        mov ebx, dword[rbp - 84]
        jmp ktcc_LBB185_76
ktcc_LBB185_53:
        mov r14d, dword[rbp - 44]
        jmp ktcc_LBB185_76
ktcc_LBB185_54:
        mov rcx, qword[rbp - 96]
        mov ecx, dword[rcx]
        and ecx, 15
        cmp ecx, 1
        jne ktcc_LBB185_21
ktcc_LBB185_55:
        mov ebx, dword[rbp - 84]
        mov ecx, ebx
        xor ecx, 1
        mov dword[rbp - 124], ecx
        xor r15d, r15d
ktcc_LBB185_56:
        lea ecx, [rax - 185]
        cmp ecx, 1
        mov r14d, dword[rbp - 44]
        ja ktcc_LBB185_69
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
        jne ktcc_LBB185_62
        cmp ecx, r15d
        jle ktcc_LBB185_60
        lea rdi, [ktcc_L_str_121]
        xor eax, eax
        call tcc_warning
        mov eax, dword[tok]
ktcc_LBB185_60:
        mov rdx, qword[rbp - 80]
        test rdx, rdx
        setne cl
        xor eax, 185
        or eax, dword[rbp - 124]
        sete al
        test al, cl
        je ktcc_LBB185_63
        mov rax, qword[rdx + 8]
        add rax, qword[rbp - 56]
        movsxd rdi, dword[rbp - 64]
        add rdi, rax
        mov rsi, qword[tokc+8]
        movsxd rdx, r15d
        call memcpy
ktcc_LBB185_62:
        mov rax, qword[rbp - 64]
        add eax, r15d
        mov r15, rax
        call next
        mov eax, dword[tok]
        mov r12d, dword[rbp - 72]
        jmp ktcc_LBB185_56
ktcc_LBB185_63:
        test r15d, r15d
        mov r14d, 0
        cmovg r14d, r15d
        mov r13d, ebx
        imul r13d, dword[rbp - 64]
        xor r12d, r12d
ktcc_LBB185_64:
        cmp r14, r12
        je ktcc_LBB185_62
        cmp dword[tok], 185
        mov rax, qword[tokc+8]
        jne ktcc_LBB185_67
        movzx ecx, byte[rax + r12]
        jmp ktcc_LBB185_68
ktcc_LBB185_67:
        mov ecx, dword[rax + 4*r12]
ktcc_LBB185_68:
        movsxd r13, r13d
        mov rax, qword[rbp - 56]
        lea rdx, [rax + r13]
        mov rdi, qword[rbp - 96]
        mov rsi, qword[rbp - 80]
        xor r8d, r8d
        call init_putv
        inc r12
        add r13d, ebx
        jmp ktcc_LBB185_64
ktcc_LBB185_69:
        test r12d, r12d
        js ktcc_LBB185_73
        cmp r12d, r15d
        jg ktcc_LBB185_73
        mov r13, qword[rbp - 80]
        jmp ktcc_LBB185_76
ktcc_LBB185_72:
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
ktcc_LBB185_73:
        test r14d, r14d
        mov r13, qword[rbp - 80]
        jne ktcc_LBB185_75
        mov eax, r15d
        imul eax, ebx
        movsxd rdx, eax
        add rdx, qword[rbp - 56]
        mov rdi, qword[rbp - 96]
        mov rsi, r13
        xor ecx, ecx
        xor r8d, r8d
        call init_putv
ktcc_LBB185_75:
        inc r15d
ktcc_LBB185_76:
        cmp byte[rbp - 68], 0
        jne ktcc_LBB185_78
        push 125
        pop rdi
        call skip
ktcc_LBB185_78:
        test r14d, r14d
        jne ktcc_LBB185_82
        test r12d, r12d
        js ktcc_LBB185_82
        mov edx, r12d
        sub edx, r15d
        jle ktcc_LBB185_82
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
ktcc_LBB185_82:
        test r12d, r12d
        jns ktcc_LBB185_14
        movsxd rax, r15d
        mov rcx, qword[rbp - 168]
        mov qword[rcx + 16], rax
        jmp ktcc_LBB185_14
ktcc_LBB185_84:
        xor r15d, r15d
        jmp ktcc_LBB185_93
ktcc_LBB185_85:
        lea rdi, [rbp - 120]
        lea rsi, [rbp - 160]
        call parse_btype
        test eax, eax
        je ktcc_LBB185_124
        lea rdi, [rbp - 120]
        lea rsi, [rbp - 160]
        lea rdx, [rbp - 100]
        push 1
        pop rcx
        call type_decl
        push 41
        pop rdi
        call skip
        jmp ktcc_LBB185_92
ktcc_LBB185_87:
        cmp dword[tok], 40
        jne ktcc_LBB185_89
        push 40
        pop rdi
        call unget_tok
        jmp ktcc_LBB185_91
ktcc_LBB185_89:
        lea rdi, [rbp - 120]
        lea rsi, [rbp - 160]
        call parse_btype
        test eax, eax
        je ktcc_LBB185_124
        lea rdi, [rbp - 120]
        lea rsi, [rbp - 160]
        lea rdx, [rbp - 100]
        push 1
        pop rcx
        call type_decl
        push 41
        pop rdi
        call skip
ktcc_LBB185_91:
        xor r15d, r15d
ktcc_LBB185_92:
        mov eax, dword[tok]
ktcc_LBB185_93:
        test r14d, r14d
        setne cl
        cmp eax, 123
        sete bl
        or bl, cl
        cmp bl, 1
        jne ktcc_LBB185_95
        push 123
        pop rdi
        call skip
ktcc_LBB185_95:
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
ktcc_LBB185_96:
        cmp dword[tok], 125
        je ktcc_LBB185_113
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
        jne ktcc_LBB185_100
        mov edx, r13d
        sub edx, ebx
        jle ktcc_LBB185_100
        mov esi, ebx
        add rsi, qword[rbp - 56]
        mov rdi, qword[rbp - 80]
        call init_putz
ktcc_LBB185_100:
        lea rdi, [r14 + 24]
        lea rsi, [rbp - 132]
        call type_size
        add eax, r13d
        mov dword[rbp - 120], eax
        cmp eax, ebx
        cmovg ebx, eax
        mov r13, qword[rbp - 80]
        lea r12, [rbp - 128]
ktcc_LBB185_101:
        cmp qword[r14 + 40], 0
        je ktcc_LBB185_109
        and dword[rbp - 128], 0
        lea rdi, [r14 + 24]
        mov rsi, r12
        call type_size
        mov rcx, qword[r14 + 40]
        mov rdx, qword[rcx + 16]
        cmp rdx, qword[r14 + 16]
        jne ktcc_LBB185_110
        mov edx, dword[r14 + 24]
        mov esi, edx
        and esi, 15
        cmp esi, 7
        jne ktcc_LBB185_105
        test eax, eax
        je ktcc_LBB185_110
ktcc_LBB185_105:
        test dl, 64
        je ktcc_LBB185_108
        mov eax, dword[rcx + 24]
        test al, 64
        je ktcc_LBB185_108
        xor eax, edx
        test eax, 33030144
        jne ktcc_LBB185_110
ktcc_LBB185_108:
        mov r14, rcx
        jmp ktcc_LBB185_101
ktcc_LBB185_109:
        xor ecx, ecx
ktcc_LBB185_110:
        mov qword[rbp - 160], rcx
        test rcx, rcx
        sete al
        test byte[rbp - 96], al
        jne ktcc_LBB185_113
        cmp dword[tok], 125
        je ktcc_LBB185_113
        push 44
        pop rdi
        call skip
        jmp ktcc_LBB185_96
ktcc_LBB185_113:
        mov rax, rbx
        cmp dword[rbp - 44], 0
        mov bl, byte[rbp - 72]
        mov edx, dword[rbp - 68]
        jne ktcc_LBB185_116
        sub edx, eax
        jle ktcc_LBB185_116
        mov eax, eax
        mov rsi, qword[rbp - 56]
        add rsi, rax
        mov rdi, r13
        call init_putz
ktcc_LBB185_116:
        test bl, bl
        je ktcc_LBB185_118
        push 125
        pop rdi
        call skip
ktcc_LBB185_118:
        push 41
        pop rbx
ktcc_LBB185_119:
        sub r15d, 1
        jb ktcc_LBB185_14
        mov edi, ebx
        call skip
        jmp ktcc_LBB185_119
ktcc_LBB185_121:
        lea rdi, [ktcc_L_str_122]
ktcc_LBB185_123:
        xor eax, eax
        call tcc_error
ktcc_LBB185_122:
        lea rdi, [ktcc_L_str_120]
        jmp ktcc_LBB185_123
ktcc_LBB185_124:
        lea rdi, [ktcc_L_str_123]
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
        jb ktcc_LBB187_3
        mov ecx, ebx
        and ecx, -1610612737
        cmp ecx, 268435455
        jg ktcc_LBB187_3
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
ktcc_LBB187_3:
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
        jle ktcc_LBB188_2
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
ktcc_LBB188_2:
        ret
apply_visibility:
        mov ecx, dword[rdi + 24]
        mov edx, 1572864
        mov eax, dword[rsi]
        and eax, edx
        and edx, ecx
        je ktcc_LBB189_4
        test eax, eax
        je ktcc_LBB189_2
        cmp edx, eax
        cmovb eax, edx
        jmp ktcc_LBB189_4
ktcc_LBB189_2:
        mov eax, edx
ktcc_LBB189_4:
        and ecx, -1572865
        or ecx, eax
        mov dword[rdi + 24], ecx
        mov rcx, qword[rdi + 16]
        test rcx, rcx
        jle ktcc_LBB189_6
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
ktcc_LBB189_6:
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
        je ktcc_LBB191_5
        cmp r8d, 1
        jne ktcc_LBB191_6
        mov r12b, byte[global_expr]
        mov byte[global_expr], 1
        call expr_const1
        mov byte[global_expr], r12b
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        and eax, 319
        cmp ax, 48
        je ktcc_LBB191_7
        lea rdi, [ktcc_L_str_125]
        jmp ktcc_LBB191_4
ktcc_LBB191_5:
        call expr_eq
        jmp ktcc_LBB191_7
ktcc_LBB191_6:
        mov edi, ecx
        call vpushi
ktcc_LBB191_7:
        movups xmm0, dqword[r15]
        movaps dqword[rbp - 48], xmm0
        and byte[rbp - 47], -9
        lea rdi, [rbp - 48]
        test r14, r14
        je ktcc_LBB191_12
        call gen_assign_cast
        mov r12d, dword[r15]
        lea rsi, [rbx + 16]
        mov eax, r12d
        cmp rsi, qword[r14 + 16]
        jbe ktcc_LBB191_10
        mov rdi, r14
        call section_realloc
        mov eax, dword[r15]
ktcc_LBB191_10:
        mov rdx, qword[vtop]
        test al, 64
        jne ktcc_LBB191_13
        xor r9d, r9d
        push -1
        pop r8
        xor eax, eax
        jmp ktcc_LBB191_14
ktcc_LBB191_12:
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
ktcc_LBB191_13:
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
ktcc_LBB191_14:
        mov ecx, r12d
        and ecx, 15
        mov rsi, qword[r14 + 8]
        mov edi, dword[rdx + 16]
        bt edi, 9
        jae ktcc_LBB191_18
        and r12d, 7
        dec r12d
        test ecx, ecx
        sete r10b
        cmp r12d, 2
        jb ktcc_LBB191_40
        cmp ecx, 12
        je ktcc_LBB191_40
        and r10b, r9b
        jne ktcc_LBB191_40
ktcc_LBB191_18:
        cmp ecx, 12
        je ktcc_LBB191_30
        cmp ecx, 2
        je ktcc_LBB191_35
        cmp ecx, 4
        je ktcc_LBB191_33
        cmp ecx, 9
        je ktcc_LBB191_26
        cmp ecx, 10
        je ktcc_LBB191_29
        cmp ecx, 11
        je ktcc_LBB191_27
        cmp ecx, 1
        jne ktcc_LBB191_31
        mov rdi, qword[rdx + 32]
        jmp ktcc_LBB191_28
ktcc_LBB191_26:
        movsd xmm0, qword[rdx + 32]
        movsd qword[rsi + rbx], xmm0
        jmp ktcc_LBB191_39
ktcc_LBB191_27:
        xor edi, edi
        cmp qword[rdx + 32], 0
        setne dil
        mov qword[rdx + 32], rdi
ktcc_LBB191_28:
        and edi, r8d
        mov ecx, eax
        shl rdi, cl
        or byte[rsi + rbx], dil
        jmp ktcc_LBB191_39
ktcc_LBB191_29:
        fld tbyte[rdx + 32]
        fstp tbyte[rsi + rbx]
        jmp ktcc_LBB191_39
ktcc_LBB191_30:
        and r8, qword[rdx + 32]
        mov ecx, eax
        shl r8, cl
        jmp ktcc_LBB191_34
ktcc_LBB191_31:
        and r8, qword[rdx + 32]
        mov ecx, eax
        shl r8, cl
        bt edi, 9
        jb ktcc_LBB191_36
        or dword[rsi + rbx], r8d
        jmp ktcc_LBB191_39
ktcc_LBB191_33:
        and r8, qword[rdx + 32]
        mov ecx, eax
        shl r8, cl
        bt edi, 9
        jb ktcc_LBB191_37
ktcc_LBB191_34:
        or qword[rsi + rbx], r8
        jmp ktcc_LBB191_39
ktcc_LBB191_35:
        and r8d, dword[rdx + 32]
        mov ecx, eax
        shl r8, cl
        or word[rsi + rbx], r8w
        jmp ktcc_LBB191_39
ktcc_LBB191_36:
        mov rsi, qword[rdx + 64]
        movsxd r8, r8d
        jmp ktcc_LBB191_38
ktcc_LBB191_37:
        mov rsi, qword[rdx + 64]
ktcc_LBB191_38:
        push 1
        pop rcx
        mov rdi, r14
        mov rdx, rbx
        call greloca
ktcc_LBB191_39:
        add qword[vtop], -80
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB191_40:
        lea rdi, [ktcc_L_str_126]
ktcc_LBB191_4:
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
        jne ktcc_LBB192_16
ktcc_LBB192_1:
        mov eax, dword[tok]
        cmp eax, 91
        jne ktcc_LBB192_14
        mov qword[rbp - 80], rbx
        test byte[r12], 32
        je ktcc_LBB192_42
        mov ebx, edx
        mov r13, qword[r12 + 8]
        call next
        call expr_const
        test eax, eax
        js ktcc_LBB192_41
        mov r14d, eax
        mov rax, qword[r13 + 16]
        test rax, rax
        sets cl
        mov edx, r14d
        cmp rax, rdx
        setg al
        or al, cl
        je ktcc_LBB192_41
        cmp dword[tok], 200
        jne ktcc_LBB192_9
        call next
        call expr_const
        test eax, eax
        js ktcc_LBB192_41
        mov r15d, eax
        mov rcx, qword[r13 + 16]
        test rcx, rcx
        setns al
        mov edx, r15d
        cmp rcx, rdx
        setle cl
        cmp r15d, r14d
        jb ktcc_LBB192_41
        and al, cl
        je ktcc_LBB192_10
        jmp ktcc_LBB192_41
ktcc_LBB192_9:
        mov r15d, r14d
ktcc_LBB192_10:
        push 93
        pop rdi
        call skip
        test bl, 1
        je ktcc_LBB192_12
        mov rax, qword[rbp - 64]
        mov dword[rax], r15d
ktcc_LBB192_12:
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
        je ktcc_LBB192_1
        inc r15d
        mov eax, dword[tok]
        jmp ktcc_LBB192_28
ktcc_LBB192_14:
        cmp eax, 46
        jne ktcc_LBB192_23
        mov r15, rbx
        mov ebx, edx
        call next
        mov r14d, dword[tok]
        call next
        mov edx, ebx
        mov rbx, r15
ktcc_LBB192_16:
        mov eax, dword[r12]
        and eax, 15
        cmp eax, 7
        jne ktcc_LBB192_43
        mov rax, qword[r12 + 8]
        or r14d, 536870912
ktcc_LBB192_18:
        mov rax, qword[rax + 40]
        test rax, rax
        je ktcc_LBB192_40
        cmp dword[rax], r14d
        jne ktcc_LBB192_18
        test dl, 1
        je ktcc_LBB192_22
        mov rcx, qword[rbp - 56]
        mov qword[rcx], rax
ktcc_LBB192_22:
        movups xmm0, dqword[rax + 24]
        lea rcx, [rbp - 96]
        movaps dqword[rcx], xmm0
        mov edx, 1689472
        and edx, dword[r12]
        or dword[rcx], edx
        add rbx, qword[rax + 16]
        xor edx, edx
        mov r12, rcx
        jmp ktcc_LBB192_1
ktcc_LBB192_23:
        test dl, 1
        je ktcc_LBB192_27
        test byte[r12], 32
        jne ktcc_LBB192_30
        mov rax, qword[rbp - 56]
        mov rax, qword[rax]
        test rax, rax
        je ktcc_LBB192_45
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
        jmp ktcc_LBB192_31
ktcc_LBB192_27:
        push 1
        pop r15
ktcc_LBB192_28:
        cmp eax, 61
        jne ktcc_LBB192_31
        call next
        jmp ktcc_LBB192_31
ktcc_LBB192_30:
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
ktcc_LBB192_31:
        mov rdi, r12
        mov r14, qword[rbp - 72]
        mov rsi, r14
        mov rdx, rbx
        xor ecx, ecx
        mov r12d, dword[rbp - 44]
        mov r8d, r12d
        call decl_initializer
        test r12d, r12d
        jne ktcc_LBB192_39
        cmp r15d, 2
        jl ktcc_LBB192_39
        test r14, r14
        je ktcc_LBB192_44
        mov eax, r15d
        imul eax, r13d
        movsxd rsi, eax
        add rsi, rbx
        cmp rsi, qword[r14 + 16]
        jbe ktcc_LBB192_36
        mov rdi, r14
        call section_realloc
ktcc_LBB192_36:
        mov rax, qword[r14 + 8]
        lea r14, [rax + rbx]
        movsxd r12, r13d
        add rbx, r12
        add rbx, rax
        push 1
        pop r13
ktcc_LBB192_37:
        cmp r13d, r15d
        jge ktcc_LBB192_39
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r12
        call memcpy
        inc r13d
        add rbx, r12
        jmp ktcc_LBB192_37
ktcc_LBB192_39:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB192_40:
        lea rdi, [ktcc_L_str_158]
        call expect
ktcc_LBB192_41:
        lea rdi, [ktcc_L_str_156]
        call expect
ktcc_LBB192_42:
        lea rdi, [ktcc_L_str_155]
        call expect
ktcc_LBB192_43:
        lea rdi, [ktcc_L_str_157]
        call expect
ktcc_LBB192_44:
        lea rdi, [ktcc_L_str_161]
        jmp ktcc_LBB192_46
ktcc_LBB192_45:
        lea rdi, [ktcc_L_str_160]
ktcc_LBB192_46:
        xor eax, eax
        call tcc_error
init_putz:
        test rdi, rdi
        je ktcc_LBB193_2
        ret
ktcc_LBB193_2:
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
        je ktcc_LBB195_2
        xor r13d, r13d
        test byte[r14 + 25], 1
        sete r13b
ktcc_LBB195_2:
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
        je ktcc_LBB196_4
        mov r14d, esi
        cmp eax, 48
        jne ktcc_LBB196_7
        mov r12d, r8d
        mov r15, rdx
        or edi, 5
        call o
        mov edi, r14d
        mov rsi, r15
        mov edx, ebx
        test r12d, r12d
        je ktcc_LBB196_3
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp gen_gotpcrel
ktcc_LBB196_4:
        movsx eax, bl
        cmp eax, ebx
        jne ktcc_LBB196_6
        or edi, 69
        call o
        mov edi, ebx
        jmp ktcc_LBB196_9
ktcc_LBB196_7:
        and r14d, 7
        or edi, r14d
        cmp eax, 32
        jb ktcc_LBB196_9
        test ebx, ebx
        je ktcc_LBB196_9
        or edi, 128
        call g
        mov edi, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp gen_le32
ktcc_LBB196_9:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp g
ktcc_LBB196_6:
        or edi, 133
        mov esi, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp oad
ktcc_LBB196_3:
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
        je ktcc_LBB197_1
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
ktcc_LBB197_1:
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
        jae ktcc_LBB198_2
        mov rdi, qword[cur_text_section]
        movsxd rdx, dword[ind]
        push 2
        pop rcx
        call greloc
ktcc_LBB198_2:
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
        jae ktcc_LBB199_2
        call section_realloc
        mov rdi, qword[cur_text_section]
        mov eax, dword[ind]
ktcc_LBB199_2:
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
        je ktcc_LBB202_1
        mov r13, rsi
        mov r8, qword[rsi + 16]
        test r8, r8
        jne ktcc_LBB202_4
        mov rdi, r13
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call put_extern_sym
        mov r8, qword[r13 + 16]
        jmp ktcc_LBB202_4
ktcc_LBB202_1:
        xor r8d, r8d
ktcc_LBB202_4:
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
        jne ktcc_LBB203_2
        mov r13, rsi
        lea rcx, [rsi + 120]
        lea rdx, [ktcc_L_str_124]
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
ktcc_LBB203_2:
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
        jb ktcc_LBB204_6
        cmp r12d, 2
        je ktcc_LBB204_6
        cmp r12d, 3
        jne ktcc_LBB204_4
        push 1
        jmp ktcc_LBB204_5
ktcc_LBB204_4:
        push 8
ktcc_LBB204_5:
        pop rax
ktcc_LBB204_6:
        mov dword[r14 + 44], eax
        test r15d, r15d
        js ktcc_LBB204_8
        lea rsi, [rbx + 2984]
        mov eax, dword[rbx + 2984]
        mov dword[r14 + 28], eax
        add rbx, 2976
        mov rdi, rbx
        jmp ktcc_LBB204_9
ktcc_LBB204_8:
        lea rdi, [rbx + 2992]
        add rbx, 3000
        mov rsi, rbx
ktcc_LBB204_9:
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
        je ktcc_LBB205_30
        mov rbx, rdi
        bt eax, 11
        jae ktcc_LBB205_3
        lea rdi, [ktcc_L_str_128]
        xor eax, eax
        call tcc_warning
ktcc_LBB205_3:
        cmp r15d, 3
        jb ktcc_LBB205_26
        cmp r15d, 12
        je ktcc_LBB205_26
        cmp r15d, 7
        je ktcc_LBB205_28
        cmp r15d, 4
        jne ktcc_LBB205_25
        mov rdi, qword[vtop]
        call is_null_pointer
        test eax, eax
        jne ktcc_LBB205_25
        cmp r12d, 12
        ja ktcc_LBB205_11
        mov eax, 4103
        bt eax, r12d
        jae ktcc_LBB205_11
        lea rdi, [ktcc_L_str_129]
        jmp ktcc_LBB205_24
ktcc_LBB205_26:
        and r13d, 13
        cmp r13d, 4
        jne ktcc_LBB205_25
        lea rdi, [ktcc_L_str_132]
ktcc_LBB205_24:
        xor eax, eax
        call tcc_warning
        jmp ktcc_LBB205_25
ktcc_LBB205_28:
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
        je ktcc_LBB205_29
ktcc_LBB205_25:
        mov rdi, rbx
        add rsp, 552
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gen_cast
ktcc_LBB205_11:
        mov r15, qword[rbx + 8]
        add r15, 24
        cmp r12d, 4
        je ktcc_LBB205_16
        cmp r12d, 6
        jne ktcc_LBB205_29
        mov eax, dword[r15]
        and eax, 15
        cmp eax, 3
        je ktcc_LBB205_25
        mov rdi, r15
        mov rsi, r14
        call is_compatible_types
        test eax, eax
        jne ktcc_LBB205_25
        lea rdi, [ktcc_L_str_130]
        jmp ktcc_LBB205_24
ktcc_LBB205_16:
        mov r14, qword[r14 + 8]
        add r14, 24
        mov r12d, dword[r15]
        mov eax, r12d
        and eax, 15
        cmp eax, 3
        je ktcc_LBB205_20
        mov eax, dword[r14]
        and eax, 15
        cmp eax, 3
        je ktcc_LBB205_20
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
        jne ktcc_LBB205_20
        lea rdi, [ktcc_L_str_130]
        xor eax, eax
        call tcc_warning
        mov r12d, dword[r15]
ktcc_LBB205_20:
        bt r12d, 11
        lea rdi, [ktcc_L_str_131]
        jb ktcc_LBB205_22
        test byte[r14 + 1], 8
        jne ktcc_LBB205_24
ktcc_LBB205_22:
        bt r12d, 12
        jb ktcc_LBB205_25
        test byte[r14 + 1], 16
        jne ktcc_LBB205_24
        jmp ktcc_LBB205_25
ktcc_LBB205_30:
        lea rdi, [ktcc_L_str_127]
        xor eax, eax
        call tcc_error
ktcc_LBB205_29:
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
        lea rdi, [ktcc_L_str_133]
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
        jae ktcc_LBB206_2
        lea rdx, [ktcc_L_str_134]
        mov rdi, rbx
        mov esi, 256
        call pstrcat
ktcc_LBB206_2:
        bt r12d, 12
        jae ktcc_LBB206_4
        lea rdx, [ktcc_L_str_135]
        mov rdi, rbx
        mov esi, 256
        call pstrcat
ktcc_LBB206_4:
        mov r13d, r12d
        and r13d, 15
        mov eax, r12d
        not eax
        test ax, 8208
        jne ktcc_LBB206_6
        lea rdx, [ktcc_L_str_136]
        jmp ktcc_LBB206_8
ktcc_LBB206_6:
        bt r12d, 13
        jae ktcc_LBB206_9
        lea rdx, [ktcc_L_str_137]
ktcc_LBB206_8:
        mov rdi, rbx
        mov esi, 256
        call pstrcat
ktcc_LBB206_9:
        test r13d, r13d
        je ktcc_LBB206_45
        cmp r13d, 1
        je ktcc_LBB206_29
        cmp r13d, 2
        je ktcc_LBB206_50
        cmp r13d, 3
        je ktcc_LBB206_49
        cmp r13d, 4
        je ktcc_LBB206_37
        cmp r13d, 5
        je ktcc_LBB206_31
        cmp r13d, 6
        je ktcc_LBB206_24
        cmp r13d, 7
        je ktcc_LBB206_30
        cmp r13d, 8
        je ktcc_LBB206_48
        cmp r13d, 9
        je ktcc_LBB206_46
        cmp r13d, 10
        je ktcc_LBB206_36
        cmp r13d, 13
        je ktcc_LBB206_35
        cmp r13d, 12
        je ktcc_LBB206_47
        cmp r13d, 11
        jne ktcc_LBB206_52
        lea rdx, [ktcc_L_str_139]
        jmp ktcc_LBB206_51
ktcc_LBB206_24:
        mov r15, qword[r15 + 8]
        lea rsi, [r15 + 24]
        mov rdi, rbx
        mov rdx, r14
        call type_to_str
        lea rdx, [ktcc_L_str_75]
        mov rdi, rbx
        mov esi, 256
        call pstrcat
        mov r12, qword[r15 + 40]
        lea r14, [rbp - 304]
        lea r15, [ktcc_L_str_151]
ktcc_LBB206_25:
        test r12, r12
        je ktcc_LBB206_28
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
        je ktcc_LBB206_25
        mov rdi, rbx
        mov esi, 256
        mov rdx, r15
        call pstrcat
        jmp ktcc_LBB206_25
ktcc_LBB206_28:
        lea rdx, [ktcc_L_str_78]
        mov rdi, rbx
        mov esi, 256
        call pstrcat
        jmp ktcc_LBB206_56
ktcc_LBB206_29:
        lea rdx, [ktcc_L_str_140]
        jmp ktcc_LBB206_51
ktcc_LBB206_30:
        lea rdx, [ktcc_L_str_148]
        jmp ktcc_LBB206_32
ktcc_LBB206_31:
        lea rdx, [ktcc_L_str_149]
ktcc_LBB206_32:
        mov rdi, rbx
        mov esi, 256
        call pstrcat
        mov rax, qword[r15 + 8]
        mov edi, -1073741825
        and edi, dword[rax]
        cmp edi, 268435455
        jle ktcc_LBB206_34
        lea rdx, [ktcc_L_str_150]
        jmp ktcc_LBB206_51
ktcc_LBB206_34:
        xor esi, esi
        call get_tok_str
        mov rdx, rax
        jmp ktcc_LBB206_51
ktcc_LBB206_35:
        lea rdx, [ktcc_L_str_143]
        jmp ktcc_LBB206_51
ktcc_LBB206_36:
        lea rdx, [ktcc_L_str_147]
        jmp ktcc_LBB206_51
ktcc_LBB206_37:
        mov r15, qword[r15 + 8]
        test r12b, 32
        jne ktcc_LBB206_54
        lea rdx, [ktcc_L_str_153]
        lea rdi, [rbp - 304]
        mov esi, 256
        call pstrcpy
        bt r12d, 11
        jae ktcc_LBB206_40
        lea rdx, [ktcc_L_str_134]
        lea rdi, [rbp - 304]
        mov esi, 256
        call pstrcat
ktcc_LBB206_40:
        bt r12d, 12
        jae ktcc_LBB206_42
        lea rdx, [ktcc_L_str_135]
        lea rdi, [rbp - 304]
        mov esi, 256
        call pstrcat
ktcc_LBB206_42:
        test r14, r14
        je ktcc_LBB206_44
        lea rdi, [rbp - 304]
        mov esi, 256
        mov rdx, r14
        call pstrcat
ktcc_LBB206_44:
        add r15, 24
        lea rdx, [rbp - 304]
        mov rdi, rbx
        mov rsi, r15
        jmp ktcc_LBB206_55
ktcc_LBB206_45:
        lea rdx, [ktcc_L_str_142]
        jmp ktcc_LBB206_51
ktcc_LBB206_46:
        lea rdx, [ktcc_L_str_146]
        jmp ktcc_LBB206_51
ktcc_LBB206_47:
        lea rdx, [ktcc_L_str_144]
        jmp ktcc_LBB206_51
ktcc_LBB206_48:
        lea rdx, [ktcc_L_str_145]
        jmp ktcc_LBB206_51
ktcc_LBB206_49:
        lea rdx, [ktcc_L_str_138]
        jmp ktcc_LBB206_51
ktcc_LBB206_50:
        lea rdx, [ktcc_L_str_141]
ktcc_LBB206_51:
        mov rdi, rbx
        mov esi, 256
        call pstrcat
ktcc_LBB206_52:
        test r14, r14
        je ktcc_LBB206_56
        lea rdx, [ktcc_L_str_154]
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
ktcc_LBB206_54:
        test r14, r14
        lea rcx, [ktcc_L_str_16]
        cmovne rcx, r14
        mov r8, qword[r15 + 16]
        lea rdx, [ktcc_L_str_152]
        lea r14, [rbp - 304]
        mov esi, 256
        mov rdi, r14
        xor eax, eax
        call snprintf
        add r15, 24
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r14
ktcc_LBB206_55:
        call type_to_str
ktcc_LBB206_56:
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
        jl ktcc_LBB207_4
        call next
        cmp dword[tok], 58
        jne ktcc_LBB207_3
        call next
        jmp ktcc_LBB207_5
ktcc_LBB207_3:
        mov edi, ebx
        call unget_tok
ktcc_LBB207_4:
        xor ebx, ebx
ktcc_LBB207_5:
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
        jne ktcc_LBB209_2
        mov rdi, r12
        call parse_attribute
        call next
        mov ebx, dword[tok]
ktcc_LBB209_2:
        cmp ebx, 123
        jne ktcc_LBB209_4
        mov ecx, dword[anon_sym]
        lea eax, [rcx + 1]
        mov dword[anon_sym], eax
        jmp ktcc_LBB209_11
ktcc_LBB209_4:
        call next
        cmp ebx, 255
        jle ktcc_LBB209_85
        mov ecx, -256
        mov r14, rbx
        lea eax, [rbx + rcx]
        add ecx, dword[tok_ident]
        cmp eax, ecx
        jae ktcc_LBB209_10
        mov rcx, qword[table_ident]
        mov eax, eax
        mov rax, qword[rcx + 8*rax]
        mov rbx, qword[rax + 24]
        test rbx, rbx
        je ktcc_LBB209_10
        mov eax, dword[rbp - 44]
        cmp dword[rbx + 24], eax
        je ktcc_LBB209_12
        lea rdi, [ktcc_L_str_165]
        jmp ktcc_LBB209_9
ktcc_LBB209_10:
        mov rcx, r14
ktcc_LBB209_11:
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
ktcc_LBB209_12:
        mov dword[r15], r13d
        mov qword[r15 + 8], rbx
        cmp dword[tok], 123
        jne ktcc_LBB209_74
        call next
        cmp qword[rbx + 16], -1
        jne ktcc_LBB209_86
        cmp dword[rbp - 44], 300
        jne ktcc_LBB209_24
        mov r13, rbx
        xor r15d, r15d
        mov r12d, dword[tok]
        lea rbx, [int_type]
        push 48
        pop r14
ktcc_LBB209_16:
        cmp r12d, 312
        jle ktcc_LBB209_82
        mov edi, r12d
        call sym_find
        test rax, rax
        je ktcc_LBB209_19
        cmp qword[local_stack], 0
        je ktcc_LBB209_84
ktcc_LBB209_19:
        call next
        cmp dword[tok], 61
        jne ktcc_LBB209_21
        call next
        call expr_const
        mov r15d, eax
ktcc_LBB209_21:
        mov edi, r12d
        mov rsi, rbx
        mov edx, r14d
        mov ecx, r15d
        call sym_push
        or byte[rax + 25], 1
        cmp dword[tok], 44
        jne ktcc_LBB209_23
        call next
        inc r15d
        mov r12d, dword[tok]
        cmp r12d, 125
        jne ktcc_LBB209_16
ktcc_LBB209_23:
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
ktcc_LBB209_24:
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
ktcc_LBB209_25:
        cmp dword[tok], 125
        je ktcc_LBB209_73
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 152]
        call parse_btype
ktcc_LBB209_27:
        cmp dword[rbp - 80], 0
        jne ktcc_LBB209_75
        mov dword[rbp - 76], r14d
        and dword[rbp - 84], 0
        movups xmm0, dqword[rbp - 128]
        movaps dqword[rbp - 64], xmm0
        xor ebx, ebx
        cmp dword[tok], 58
        mov r14d, 0
        je ktcc_LBB209_41
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 152]
        lea rdx, [rbp - 84]
        push 3
        pop rcx
        call type_decl
        mov ebx, dword[rbp - 84]
        test ebx, ebx
        jne ktcc_LBB209_33
        mov eax, dword[rbp - 64]
        and eax, 15
        cmp eax, 7
        jne ktcc_LBB209_82
        mov rax, qword[rbp - 120]
        mov eax, dword[rax]
        mov ecx, eax
        shr ecx, 29
        and ecx, 1
        and eax, -1610612737
        cmp eax, 268435456
        setge al
        or al, cl
        jne ktcc_LBB209_33
        mov rax, qword[tcc_state]
        cmp dword[rax + 72], 0
        je ktcc_LBB209_82
ktcc_LBB209_33:
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 48]
        call type_size
        test eax, eax
        js ktcc_LBB209_35
        xor r14d, r14d
        mov eax, dword[rbp - 64]
        jmp ktcc_LBB209_38
ktcc_LBB209_35:
        cmp dword[rbp - 44], 296
        jne ktcc_LBB209_80
        mov eax, dword[rbp - 64]
        test al, 32
        je ktcc_LBB209_80
        push 1
        pop r14
        cmp dword[rbp - 72], 0
        je ktcc_LBB209_80
ktcc_LBB209_38:
        mov ecx, eax
        and ecx, 15
        cmp ecx, 6
        je ktcc_LBB209_79
        and eax, 1920
        jne ktcc_LBB209_79
        cmp dword[tok], 58
        push -1
        pop rax
        mov r15d, eax
        jne ktcc_LBB209_43
ktcc_LBB209_41:
        call next
        call expr_const
        test eax, eax
        js ktcc_LBB209_77
        mov r15d, eax
        test ebx, ebx
        sete al
        test r15d, r15d
        setne cl
        or cl, al
        je ktcc_LBB209_76
ktcc_LBB209_43:
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 48]
        call type_size
        mov edx, dword[rbp - 152]
        mov ecx, edx
        shr ecx, 3
        and ecx, 31
        je ktcc_LBB209_45
        mov edx, dword[rbp - 48]
        cmp edx, ecx
        cmovg ecx, edx
        jmp ktcc_LBB209_47
ktcc_LBB209_45:
        bt edx, 8
        push 1
        pop rcx
        jb ktcc_LBB209_47
        mov rcx, qword[tcc_state]
        mov rcx, qword[rcx + 2936]
        mov edx, dword[rcx]
        mov esi, dword[rbp - 48]
        cmp esi, edx
        mov ecx, edx
        cmovl ecx, esi
        test edx, edx
        cmove ecx, esi
ktcc_LBB209_47:
        mov dword[rbp - 80], r14d
        mov dword[rbp - 48], ecx
        mov dl, 1
        test r15d, r15d
        js ktcc_LBB209_53
        mov esi, dword[rbp - 64]
        mov r14d, esi
        and r14d, 15
        cmp r14d, 12
        ja ktcc_LBB209_83
        mov edi, 6183
        bt edi, r14d
        jae ktcc_LBB209_83
        lea edi, [8*rax]
        cmp r15d, edi
        jg ktcc_LBB209_78
        sete r8b
        test r15d, r15d
        sete r9b
        or r9b, r8b
        je ktcc_LBB209_54
        mov qword[rbp - 104], 0
        jmp ktcc_LBB209_55
ktcc_LBB209_53:
        mov qword[rbp - 104], 0
        mov r14d, dword[rbp - 76]
        jmp ktcc_LBB209_55
ktcc_LBB209_54:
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
ktcc_LBB209_55:
        mov r15, rbx
        test r15d, r15d
        je ktcc_LBB209_57
        test dl, dl
        jne ktcc_LBB209_58
        jmp ktcc_LBB209_62
ktcc_LBB209_57:
        mov esi, dword[rbp - 64]
        mov edi, esi
        and edi, 15
        cmp edi, 7
        sete dil
        test dil, dl
        je ktcc_LBB209_64
ktcc_LBB209_58:
        cmp dword[rbp - 44], 296
        jne ktcc_LBB209_60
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
        jmp ktcc_LBB209_61
ktcc_LBB209_60:
        mov rdx, qword[rbp - 72]
        cmp eax, edx
        cmovg edx, eax
        mov qword[rbp - 72], rdx
        xor r12d, r12d
ktcc_LBB209_61:
        mov rax, qword[rbp - 96]
        cmp ecx, eax
        cmovg eax, ecx
        test r15d, r15d
        mov qword[rbp - 96], rax
        je ktcc_LBB209_63
ktcc_LBB209_62:
        mov edi, r15d
        or edi, 536870912
        lea rsi, [rbp - 64]
        xor edx, edx
        mov ecx, r12d
        call sym_push
        mov qword[r13], rax
        add rax, 40
        mov r13, rax
        jmp ktcc_LBB209_69
ktcc_LBB209_63:
        mov esi, dword[rbp - 64]
ktcc_LBB209_64:
        and esi, 15
        cmp esi, 7
        jne ktcc_LBB209_69
        mov r15, qword[rbp - 56]
ktcc_LBB209_66:
        mov r15, qword[r15 + 40]
        test r15, r15
        je ktcc_LBB209_68
        mov edi, dword[r15]
        lea rsi, [r15 + 24]
        mov ecx, dword[r15 + 16]
        add ecx, r12d
        xor edx, edx
        call sym_push
        mov qword[r13], rax
        add rax, 40
        mov r13, rax
        jmp ktcc_LBB209_66
ktcc_LBB209_68:
        mov r15, rbx
ktcc_LBB209_69:
        mov eax, dword[tok]
        cmp eax, -1
        je ktcc_LBB209_72
        cmp eax, 59
        je ktcc_LBB209_72
        push 44
        pop rdi
        call skip
        jmp ktcc_LBB209_27
ktcc_LBB209_72:
        push 59
        pop rdi
        call skip
        jmp ktcc_LBB209_25
ktcc_LBB209_73:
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
ktcc_LBB209_74:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB209_75:
        mov edi, r15d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_168]
        jmp ktcc_LBB209_81
ktcc_LBB209_76:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_172]
        jmp ktcc_LBB209_81
ktcc_LBB209_77:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_171]
        jmp ktcc_LBB209_81
ktcc_LBB209_78:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_174]
        jmp ktcc_LBB209_81
ktcc_LBB209_79:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_170]
        jmp ktcc_LBB209_81
ktcc_LBB209_80:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_169]
ktcc_LBB209_81:
        mov rsi, rax
        xor eax, eax
        call tcc_error
ktcc_LBB209_82:
        lea rdi, [ktcc_L_str_110]
        call expect
ktcc_LBB209_83:
        lea rdi, [ktcc_L_str_173]
ktcc_LBB209_9:
        xor eax, eax
        call tcc_error
ktcc_LBB209_84:
        mov edi, r12d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_167]
        jmp ktcc_LBB209_81
ktcc_LBB209_85:
        lea rdi, [ktcc_L_str_164]
        call expect
ktcc_LBB209_86:
        lea rdi, [ktcc_L_str_166]
        jmp ktcc_LBB209_9
parse_btype_qualify:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
ktcc_LBB210_1:
        mov eax, dword[r14]
        test al, 32
        je ktcc_LBB210_3
        mov rsi, qword[r14 + 8]
        mov ecx, dword[rsi + 16]
        add rsi, 24
        mov edi, 536870912
        xor edx, edx
        call sym_push
        mov qword[r14 + 8], rax
        add rax, 24
        mov r14, rax
        jmp ktcc_LBB210_1
ktcc_LBB210_3:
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
        lea r12, [ktcc_L_str_179]
ktcc_LBB211_1:
        mov eax, dword[tok]
        and eax, -2
        cmp eax, 302
        jne ktcc_LBB211_65
        call next
        mov edi, r14d
        call skip
        mov edi, r14d
        call skip
ktcc_LBB211_3:
        mov r13d, dword[tok]
        cmp r13d, 41
        je ktcc_LBB211_64
        cmp r13d, 255
        jle ktcc_LBB211_66
        call next
        lea eax, [r13 - 348]
        cmp eax, 3
        jb ktcc_LBB211_39
        lea eax, [r13 - 351]
        cmp eax, 3
        jb ktcc_LBB211_40
        lea eax, [r13 - 336]
        cmp eax, 2
        jb ktcc_LBB211_19
        lea eax, [r13 - 338]
        cmp eax, 2
        jb ktcc_LBB211_33
        lea eax, [r13 - 340]
        cmp eax, 2
        jb ktcc_LBB211_60
        lea eax, [r13 - 342]
        cmp eax, 2
        jb ktcc_LBB211_38
        lea eax, [r13 - 344]
        cmp eax, 2
        jb ktcc_LBB211_21
        lea eax, [r13 - 346]
        cmp eax, 2
        jb ktcc_LBB211_61
        lea eax, [r13 - 363]
        cmp eax, 2
        jb ktcc_LBB211_61
        lea eax, [r13 - 365]
        cmp eax, 2
        jb ktcc_LBB211_23
        cmp r13d, 357
        je ktcc_LBB211_41
        cmp r13d, 361
        je ktcc_LBB211_49
        cmp r13d, 362
        jne ktcc_LBB211_50
        or byte[rbx + 1], 4
        jmp ktcc_LBB211_61
ktcc_LBB211_39:
        and byte[rbx], -8
        jmp ktcc_LBB211_61
ktcc_LBB211_40:
        mov eax, dword[rbx]
        and eax, -8
        inc eax
        mov dword[rbx], eax
        jmp ktcc_LBB211_61
ktcc_LBB211_33:
        mov eax, 128
        cmp dword[tok], 40
        jne ktcc_LBB211_37
        call next
        call expr_const
        test eax, eax
        jle ktcc_LBB211_70
        mov r13d, eax
        lea eax, [r13 - 1]
        and eax, r13d
        jne ktcc_LBB211_70
        mov edi, r15d
        call skip
        shl r13d, 3
        movzx eax, r13b
ktcc_LBB211_37:
        mov ecx, dword[rbx]
        mov edx, -249
        and ecx, edx
        or ecx, eax
        mov dword[rbx], ecx
        jmp ktcc_LBB211_61
ktcc_LBB211_38:
        or byte[rbx + 2], 32
        jmp ktcc_LBB211_61
ktcc_LBB211_23:
        mov edi, r14d
        call skip
        cmp dword[tok], 185
        jne ktcc_LBB211_69
        mov r13, qword[tokc+8]
        mov rdi, r13
        mov rsi, r12
        call strcmp
        test eax, eax
        je ktcc_LBB211_25
        mov rdi, r13
        lea rsi, [ktcc_L_str_180]
        call strcmp
        test eax, eax
        je ktcc_LBB211_27
        mov rdi, r13
        lea rsi, [ktcc_L_str_181]
        call strcmp
        test eax, eax
        je ktcc_LBB211_29
        mov rdi, r13
        lea rsi, [ktcc_L_str_182]
        call strcmp
        test eax, eax
        jne ktcc_LBB211_69
        mov eax, dword[rbx]
        mov ecx, 12582912
        or eax, ecx
        jmp ktcc_LBB211_32
ktcc_LBB211_21:
        mov edi, r14d
        call skip
        cmp dword[tok], 185
        jne ktcc_LBB211_68
        mov rdi, qword[tokc+8]
        mov esi, dword[tokc]
        dec esi
        call tok_alloc
        mov eax, dword[rax + 40]
        mov dword[rbx + 16], eax
        jmp ktcc_LBB211_48
ktcc_LBB211_19:
        mov edi, r14d
        call skip
        cmp dword[tok], 185
        jne ktcc_LBB211_67
        mov rdi, qword[tcc_state]
        mov rsi, qword[tokc+8]
        call find_section
        mov qword[rbx + 8], rax
        jmp ktcc_LBB211_48
ktcc_LBB211_60:
        or byte[rbx + 1], 1
        jmp ktcc_LBB211_61
ktcc_LBB211_41:
        mov edi, r14d
        call skip
        mov edi, dword[tok]
        cmp edi, 360
        je ktcc_LBB211_46
        cmp edi, 359
        je ktcc_LBB211_45
        cmp edi, 358
        jne ktcc_LBB211_47
        mov eax, dword[rbx]
        mov ecx, -1966081
        and eax, ecx
        or eax, 1703936
        jmp ktcc_LBB211_32
ktcc_LBB211_49:
        or byte[rbx + 1], 2
        jmp ktcc_LBB211_61
ktcc_LBB211_50:
        mov rax, qword[tcc_state]
        cmp dword[rax + 92], 0
        je ktcc_LBB211_52
        mov edi, r13d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_185]
        mov rsi, rax
        xor eax, eax
        call tcc_warning
ktcc_LBB211_52:
        mov eax, dword[tok]
        cmp eax, 40
        jne ktcc_LBB211_62
        xor r13d, r13d
        mov eax, r14d
ktcc_LBB211_54:
        cmp eax, 41
        je ktcc_LBB211_57
        cmp eax, 40
        jne ktcc_LBB211_58
        inc r13d
        jmp ktcc_LBB211_58
ktcc_LBB211_57:
        dec r13d
ktcc_LBB211_58:
        call next
        mov eax, dword[tok]
        test r13d, r13d
        je ktcc_LBB211_62
        cmp eax, -1
        jne ktcc_LBB211_54
        jmp ktcc_LBB211_62
ktcc_LBB211_25:
        mov eax, dword[rbx]
        mov ecx, -12582913
        and eax, ecx
        jmp ktcc_LBB211_32
ktcc_LBB211_27:
        mov eax, dword[rbx]
        mov ecx, -12582913
        and eax, ecx
        or eax, 8388608
        jmp ktcc_LBB211_32
ktcc_LBB211_29:
        mov eax, dword[rbx]
        mov ecx, -12582913
        and eax, ecx
        or eax, 4194304
        jmp ktcc_LBB211_32
ktcc_LBB211_45:
        mov eax, dword[rbx]
        mov ecx, -1966081
        and eax, ecx
        or eax, 393216
        jmp ktcc_LBB211_32
ktcc_LBB211_46:
        mov eax, dword[rbx]
        mov ecx, -1966081
        and eax, ecx
        or eax, 131072
ktcc_LBB211_32:
        mov dword[rbx], eax
ktcc_LBB211_48:
        call next
        mov edi, r15d
        call skip
ktcc_LBB211_61:
        mov eax, dword[tok]
ktcc_LBB211_62:
        cmp eax, 44
        jne ktcc_LBB211_64
        call next
        jmp ktcc_LBB211_3
ktcc_LBB211_47:
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_184]
        mov rsi, rax
        xor eax, eax
        call tcc_warning
        jmp ktcc_LBB211_48
ktcc_LBB211_64:
        mov edi, r15d
        call skip
        mov edi, r15d
        call skip
        jmp ktcc_LBB211_1
ktcc_LBB211_65:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB211_66:
        lea rdi, [ktcc_L_str_175]
        call expect
ktcc_LBB211_69:
        lea rdi, [ktcc_L_str_178]
        call expect
ktcc_LBB211_67:
        lea rdi, [ktcc_L_str_176]
        call expect
ktcc_LBB211_68:
        lea rdi, [ktcc_L_str_177]
        call expect
ktcc_LBB211_70:
        lea rdi, [ktcc_L_str_183]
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
ktcc_LBB212_1:
        cmp r13, r12
        jge ktcc_LBB212_4
        mov rax, qword[r14 + 2976]
        mov r15, qword[rax + 8*r13]
        lea rsi, [r15 + 120]
        mov rdi, rbx
        call strcmp
        inc r13
        test eax, eax
        jne ktcc_LBB212_1
        mov rax, r15
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB212_4:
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
        je ktcc_LBB213_4
        cmp eax, 40
        jne ktcc_LBB213_43
        call next
        and qword[rbp - 104], 0
        mov r15d, dword[tok]
        cmp r15d, 41
        jne ktcc_LBB213_10
        push 2
        pop rax
        mov dword[rbp - 44], eax
        xor r14d, r14d
        jmp ktcc_LBB213_39
ktcc_LBB213_4:
        mov r12, rbx
        call next
        mov eax, dword[tok]
        cmp eax, 288
        jne ktcc_LBB213_6
        call next
        mov eax, dword[tok]
ktcc_LBB213_6:
        xor ebx, ebx
        push -1
        pop r15
        cmp eax, 93
        je ktcc_LBB213_31
        cmp qword[local_stack], 0
        je ktcc_LBB213_25
        test byte[nocode_wanted], 1
        jne ktcc_LBB213_25
        call gexpr
        jmp ktcc_LBB213_26
ktcc_LBB213_10:
        mov qword[rbp - 64], r13
        mov qword[rbp - 72], rbx
        lea rbx, [rbp - 104]
        xor r13d, r13d
        push 3
        pop rax
        mov dword[rbp - 44], eax
        mov dword[rbp - 48], 0
ktcc_LBB213_11:
        cmp r13d, 2
        je ktcc_LBB213_19
        lea rdi, [rbp - 96]
        lea rsi, [rbp - 128]
        call parse_btype
        test eax, eax
        je ktcc_LBB213_17
        mov eax, dword[rbp - 96]
        and eax, 15
        cmp eax, 3
        mov r14d, dword[rbp - 48]
        jne ktcc_LBB213_15
        cmp dword[tok], 41
        je ktcc_LBB213_44
ktcc_LBB213_15:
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
        je ktcc_LBB213_46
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
        jmp ktcc_LBB213_21
ktcc_LBB213_17:
        test r13d, r13d
        jne ktcc_LBB213_47
        mov r15d, dword[tok]
ktcc_LBB213_19:
        mov dword[rbp - 52], r15d
        cmp r15d, 312
        jle ktcc_LBB213_45
        and dword[rbp - 96], 0
        call next
        xor r12d, r12d
        push 2
ktcc_LBB213_21:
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
        je ktcc_LBB213_37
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
        jne ktcc_LBB213_11
        call next
        jmp ktcc_LBB213_38
ktcc_LBB213_25:
        call expr_const
        mov edi, eax
        call vpushi
ktcc_LBB213_26:
        mov rax, qword[vtop]
        movzx ecx, word[rax + 16]
        and ecx, 831
        cmp cx, 48
        jne ktcc_LBB213_29
        mov r15d, dword[rax + 32]
        test r15d, r15d
        jns ktcc_LBB213_31
        lea rdi, [ktcc_L_str_187]
        jmp ktcc_LBB213_48
ktcc_LBB213_29:
        mov eax, dword[rax]
        and eax, 15
        cmp eax, 12
        ja ktcc_LBB213_50
        mov ebx, 131072
        mov ecx, 4103
        bt ecx, eax
        jae ktcc_LBB213_50
ktcc_LBB213_31:
        push 93
        pop rdi
        call skip
        mov rdi, r12
        mov rsi, r13
        call post_type
        mov r13d, dword[r12]
        cmp r13d, 6
        je ktcc_LBB213_49
        and r13d, 131072
        or r13d, ebx
        mov rbx, r12
        je ktcc_LBB213_34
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
ktcc_LBB213_34:
        cmp r15d, -1
        je ktcc_LBB213_36
        call vpop
ktcc_LBB213_36:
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
        jmp ktcc_LBB213_42
ktcc_LBB213_37:
        mov dword[rbp - 44], r13d
ktcc_LBB213_38:
        mov rbx, qword[rbp - 72]
        mov r13, qword[rbp - 64]
        mov r14d, dword[rbp - 48]
ktcc_LBB213_39:
        push 41
        pop rdi
        call skip
        and byte[rbx + 1], -9
        cmp dword[tok], 91
        jne ktcc_LBB213_41
        call next
        push 93
        pop rdi
        call skip
        or byte[rbx], 4
ktcc_LBB213_41:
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
ktcc_LBB213_42:
        mov dword[rbx], ecx
        mov qword[rbx + 8], rax
ktcc_LBB213_43:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB213_44:
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov rbx, qword[rbp - 72]
        mov r13, qword[rbp - 64]
        jmp ktcc_LBB213_39
ktcc_LBB213_45:
        lea rdi, [ktcc_L_str_110]
        call expect
ktcc_LBB213_46:
        lea rdi, [ktcc_L_str_186]
        jmp ktcc_LBB213_48
ktcc_LBB213_47:
        lea rdi, [ktcc_L_str_165]
        jmp ktcc_LBB213_48
ktcc_LBB213_49:
        lea rdi, [ktcc_L_str_189]
ktcc_LBB213_48:
        xor eax, eax
        call tcc_error
ktcc_LBB213_50:
        lea rdi, [ktcc_L_str_188]
        jmp ktcc_LBB213_48
convert_parameter_type:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        mov ecx, eax
        and ecx, -6177
        mov dword[rdi], ecx
        and eax, 15
        cmp eax, 6
        jne ktcc_LBB214_1
        pop rbp
        jmp mk_pointer
ktcc_LBB214_1:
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
        je ktcc_LBB216_1
        mov edi, dword[vla_sp_loc]
        pop rbp
        jmp gen_vla_sp_restore
ktcc_LBB216_1:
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
        ja ktcc_LBB217_2
        add ebx, -2
        mov edi, 235
        call g
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp g
ktcc_LBB217_2:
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
ktcc_LBB218_1:
        test edi, edi
        je ktcc_LBB218_3
        mov rcx, qword[rax + 8]
        movsxd rdx, edi
        mov r8d, esi
        sub r8d, edi
        mov edi, dword[rcx + rdx]
        add r8d, -4
        mov dword[rcx + rdx], r8d
        jmp ktcc_LBB218_1
ktcc_LBB218_3:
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
        lea r12, [ktcc_L_str_199]
        mov r14d, -256
ktcc_LBB219_1:
        cmp r15, rbx
        je ktcc_LBB219_7
        mov rax, qword[r15 + 8]
        mov r13, qword[r15 + 48]
        cmp rax, 2
        je ktcc_LBB219_8
        cmp rax, 1
        je ktcc_LBB219_9
        cmp qword[r15 + 16], 0
        je ktcc_LBB219_6
        mov rsi, qword[cur_text_section]
        mov rdx, qword[r15 + 40]
        mov rdi, r15
        push 1
        pop rcx
        call put_extern_sym
        jmp ktcc_LBB219_6
ktcc_LBB219_8:
        mov edi, dword[r15]
        xor esi, esi
        call get_tok_str
        mov rdi, r12
        mov rsi, rax
        xor eax, eax
        call tcc_warning
ktcc_LBB219_6:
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
        jmp ktcc_LBB219_1
ktcc_LBB219_7:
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
ktcc_LBB219_9:
        mov edi, dword[r15]
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_200]
        mov rsi, rax
        xor eax, eax
        call tcc_error
sym_pop:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rdx, qword[sym_free_first]
        mov rcx, qword[table_ident]
ktcc_LBB220_1:
        cmp rax, rsi
        je ktcc_LBB220_6
        mov r8, qword[rax + 48]
        mov r9d, dword[rax]
        bt r9d, 29
        jb ktcc_LBB220_5
        mov r10d, r9d
        and r10d, -1610612737
        cmp r10d, 268435455
        jg ktcc_LBB220_5
        add r10d, -256
        movsxd r10, r10d
        mov r10, qword[rcx + 8*r10]
        xor r11d, r11d
        bt r9d, 30
        setae r11b
        mov r9, qword[rax + 56]
        mov qword[r10 + 8*r11 + 24], r9
ktcc_LBB220_5:
        mov qword[rax + 40], rdx
        mov qword[sym_free_first], rax
        mov rdx, rax
        mov rax, r8
        jmp ktcc_LBB220_1
ktcc_LBB220_6:
        mov qword[rdi], rsi
        pop rbp
        ret
vla_sp_restore_root:
        push rbp
        mov rbp, rsp
        cmp dword[vlas_in_scope], 0
        je ktcc_LBB221_1
        mov edi, dword[vla_sp_root_loc]
        pop rbp
        jmp gen_vla_sp_restore
ktcc_LBB221_1:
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
ktcc_LBB222_1:
        lea rdi, [rbp - 160]
        lea rsi, [rbp - 136]
        call parse_btype
        test eax, eax
        je ktcc_LBB222_4
        mov eax, dword[rbp - 160]
        mov dword[rbp - 48], eax
        and eax, 15
        cmp eax, 5
        jne ktcc_LBB222_12
        cmp dword[tok], 59
        je ktcc_LBB222_16
        jmp ktcc_LBB222_17
ktcc_LBB222_4:
        xor eax, eax
        cmp dword[rbp - 84], 0
        jne ktcc_LBB222_105
        mov ecx, dword[tok]
        cmp ecx, 59
        je ktcc_LBB222_16
        mov edi, dword[rbp - 44]
        cmp edi, 48
        setne dl
        lea esi, [rcx - 310]
        cmp esi, 3
        setae sil
        or sil, dl
        jne ktcc_LBB222_9
        call next
        mov rdi, r12
        call parse_asm_str
        push 41
        pop rdi
        call skip
        cmp dword[tok], 59
        jne ktcc_LBB222_123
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
        jmp ktcc_LBB222_1
ktcc_LBB222_9:
        cmp edi, 50
        je ktcc_LBB222_105
        cmp ecx, 313
        jl ktcc_LBB222_105
        and dword[rbp - 160], 0
        xor eax, eax
        mov dword[rbp - 48], 0
ktcc_LBB222_12:
        cmp eax, 7
        jne ktcc_LBB222_17
        cmp dword[tok], 59
        jne ktcc_LBB222_17
        mov rax, qword[rbp - 152]
        mov eax, dword[rax]
        mov ecx, eax
        shr ecx, 29
        and ecx, 1
        and eax, -1610612737
        cmp eax, 268435456
        setl al
        or al, cl
        jne ktcc_LBB222_16
        lea rdi, [ktcc_L_str_201]
        xor eax, eax
        call tcc_warning
ktcc_LBB222_16:
        call next
        jmp ktcc_LBB222_1
ktcc_LBB222_17:
        mov eax, dword[rbp - 48]
        and eax, 256
        mov dword[rbp - 140], eax
ktcc_LBB222_18:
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
        jne ktcc_LBB222_36
        cmp dword[rbp - 44], 50
        setne cl
        bt eax, 8
        setae al
        or al, cl
        je ktcc_LBB222_112
        mov rbx, qword[rbp - 56]
        cmp qword[rbx + 16], 2
        jne ktcc_LBB222_36
ktcc_LBB222_21:
        mov eax, dword[tok]
        lea ecx, [rax + 1]
        cmp ecx, 60
        ja ktcc_LBB222_23
        mov rdx, 1152956688978935809
        bt rdx, rcx
        jb ktcc_LBB222_36
ktcc_LBB222_23:
        lea ecx, [rax - 310]
        cmp ecx, 3
        jb ktcc_LBB222_36
        cmp eax, 123
        je ktcc_LBB222_36
        lea rdi, [rbp - 176]
        mov rsi, r12
        call parse_btype
        test eax, eax
        je ktcc_LBB222_110
        mov eax, dword[rbp - 176]
        and eax, 15
        cmp eax, 5
        je ktcc_LBB222_28
        cmp eax, 7
        jne ktcc_LBB222_30
ktcc_LBB222_28:
        cmp dword[tok], 59
        jne ktcc_LBB222_30
        jmp ktcc_LBB222_35
ktcc_LBB222_29:
        call next
ktcc_LBB222_30:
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
ktcc_LBB222_31:
        mov r14, qword[r14 + 40]
        test r14, r14
        je ktcc_LBB222_106
        mov eax, dword[r14]
        and eax, r13d
        cmp eax, edi
        jne ktcc_LBB222_31
        test dword[rbp - 112], 1689472
        jne ktcc_LBB222_108
        mov rdi, r15
        call convert_parameter_type
        movaps xmm0, dqword[rbp - 112]
        movups dqword[r14 + 24], xmm0
        cmp dword[tok], 44
        je ktcc_LBB222_29
ktcc_LBB222_35:
        push 59
        pop rdi
        call skip
        jmp ktcc_LBB222_21
ktcc_LBB222_36:
        mov ebx, dword[tok]
        lea eax, [rbx - 310]
        cmp eax, 2
        ja ktcc_LBB222_38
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
        je ktcc_LBB222_113
ktcc_LBB222_38:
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
        je ktcc_LBB222_70
        bt dword[rbp - 48], 9
        jb ktcc_LBB222_42
        mov r15d, r12d
        and r15d, 15
        cmp r15d, 6
        jne ktcc_LBB222_43
        or eax, 65536
        mov dword[rbp - 136], eax
        mov rcx, qword[rbp - 56]
        mov dword[rcx + 8], eax
        xor eax, eax
        jmp ktcc_LBB222_45
ktcc_LBB222_42:
        mov edi, dword[rbp - 68]
        lea rbx, [rbp - 64]
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        call sym_push
        mov ecx, dword[rbp - 136]
        mov dword[rax + 8], ecx
        or byte[rax + 25], 2
        jmp ktcc_LBB222_56
ktcc_LBB222_43:
        xor eax, eax
        test r12b, 32
        jne ktcc_LBB222_45
        mov edi, r14d
        call lvalue_type
ktcc_LBB222_45:
        mov qword[rbp - 80], rax
        xor ecx, ecx
        cmp ebx, 61
        sete dil
        mov eax, r12d
        shr eax, 17
        and eax, 1
        and al, dil
        cmp al, 1
        je ktcc_LBB222_114
        cmp r15d, 6
        sete al
        cmp byte[rbp - 48], 0
        sets dl
        or dl, al
        je ktcc_LBB222_50
ktcc_LBB222_47:
        mov r12d, dword[rbp - 68]
        mov edi, r12d
        call sym_find
        test rax, rax
        je ktcc_LBB222_59
        mov r15, rax
        mov rax, qword[rax + 32]
        cmp rax, qword[func_old_type+8]
        lea rbx, [rbp - 64]
        je ktcc_LBB222_60
        mov dword[rbp - 80], r12d
        mov rdi, r15
        add rdi, 24
        mov rsi, rbx
        call is_compatible_types
        test eax, eax
        lea r12, [rbp - 304]
        jne ktcc_LBB222_62
        jmp ktcc_LBB222_117
ktcc_LBB222_50:
        test r12b, 32
        je ktcc_LBB222_53
        cmp ebx, 61
        sete al
        cmp dword[rbp - 44], 48
        setne sil
        bt r12d, 8
        setae dl
        or dl, al
        or dl, sil
        jne ktcc_LBB222_53
        mov rax, qword[rbp - 56]
        cmp qword[rax + 16], 0
        js ktcc_LBB222_47
ktcc_LBB222_53:
        or r14d, dword[rbp - 140]
        bt r14d, 8
        push 48
        pop r15
        mov r9d, dword[rbp - 44]
        cmovae r15d, r9d
        mov dword[rbp - 64], r14d
        cmp ebx, 61
        jne ktcc_LBB222_55
        mov ebx, edi
        call next
        mov edi, ebx
        xor ecx, ecx
        mov r9d, dword[rbp - 44]
ktcc_LBB222_55:
        mov cl, dil
        mov rdx, qword[rbp - 80]
        or edx, r15d
        mov r8d, dword[rbp - 68]
        lea rbx, [rbp - 64]
        mov rdi, rbx
        lea rsi, [rbp - 136]
        call decl_initializer_alloc
ktcc_LBB222_56:
        lea r12, [rbp - 304]
ktcc_LBB222_57:
        cmp dword[tok], 44
        jne ktcc_LBB222_90
        call next
        and byte[rbp - 136], 7
        lea r15, [rbp - 112]
        jmp ktcc_LBB222_18
ktcc_LBB222_59:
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
        jmp ktcc_LBB222_61
ktcc_LBB222_60:
        mov rax, qword[rbp - 56]
        mov qword[r15 + 32], rax
        mov rax, qword[rbp - 80]
        or eax, 560
        mov qword[r15 + 8], rax
        or byte[r15 + 24], -128
ktcc_LBB222_61:
        lea r12, [rbp - 304]
ktcc_LBB222_62:
        bt r14d, 16
        jae ktcc_LBB222_64
        mov rdi, r15
        call weaken_symbol
        mov r14d, dword[rbp - 64]
ktcc_LBB222_64:
        test r14d, 1572864
        je ktcc_LBB222_66
        mov rdi, r15
        mov rsi, rbx
        call apply_visibility
ktcc_LBB222_66:
        mov eax, dword[rbp - 116]
        mov dword[r15 + 4], eax
        mov edi, dword[rbp - 120]
        test edi, edi
        je ktcc_LBB222_57
        call sym_find
        test rax, rax
        je ktcc_LBB222_115
        mov rax, qword[rax + 16]
        test rax, rax
        je ktcc_LBB222_115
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
        jmp ktcc_LBB222_57
ktcc_LBB222_70:
        cmp dword[rbp - 44], 50
        je ktcc_LBB222_120
        mov eax, r12d
        and eax, 15
        cmp eax, 6
        jne ktcc_LBB222_121
        mov rbx, qword[rbp - 56]
        mov rax, rbx
ktcc_LBB222_73:
        mov rax, qword[rax + 40]
        test rax, rax
        je ktcc_LBB222_75
        test dword[rax], -536870913
        jne ktcc_LBB222_73
        jmp ktcc_LBB222_111
ktcc_LBB222_75:
        not r12d
        test r12w, 1152
        jne ktcc_LBB222_77
        and r14d, -394
        or r14d, 256
        mov dword[rbp - 64], r14d
ktcc_LBB222_77:
        mov r12d, dword[rbp - 68]
        mov edi, r12d
        call sym_find
        test rax, rax
        je ktcc_LBB222_92
        mov r15, rax
        mov eax, dword[r15 + 24]
        and eax, 15
        cmp eax, 6
        jne ktcc_LBB222_118
        mov rdi, r15
        mov rcx, qword[r15 + 32]
        mov eax, dword[rcx + 8]
        bt eax, 16
        jae ktcc_LBB222_122
        mov edx, eax
        and edx, 7
        je ktcc_LBB222_83
        mov esi, dword[rbx + 8]
        test sil, 7
        jne ktcc_LBB222_83
        or esi, edx
        mov dword[rbx + 8], esi
        mov eax, dword[rcx + 8]
ktcc_LBB222_83:
        mov dword[rbp - 48], r12d
        bt eax, 9
        jae ktcc_LBB222_85
        mov rax, qword[rbp - 56]
        or dword[rax + 8], 512
ktcc_LBB222_85:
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
        jne ktcc_LBB222_87
        test eax, eax
        jne ktcc_LBB222_88
ktcc_LBB222_87:
        mov dword[rbp - 64], ebx
ktcc_LBB222_88:
        mov rdi, r15
        lea rsi, [rbp - 64]
        call is_compatible_types
        test eax, eax
        mov rdi, r12
        mov r12d, dword[rbp - 48]
        je ktcc_LBB222_118
        mov rax, qword[rbp - 56]
        and dword[rax + 8], -65537
        movaps xmm0, dqword[rbp - 64]
        movups dqword[r15], xmm0
        jmp ktcc_LBB222_93
ktcc_LBB222_90:
        cmp dword[rbp - 84], 0
        lea r15, [rbp - 112]
        jne ktcc_LBB222_104
        push 59
        pop rdi
        call skip
        jmp ktcc_LBB222_1
ktcc_LBB222_92:
        mov edi, r12d
        mov esi, r14d
        call global_identifier_push
        mov rdi, rax
        mov rax, qword[rbp - 56]
        mov qword[rdi + 32], rax
        mov ebx, dword[rbp - 64]
ktcc_LBB222_93:
        not ebx
        test bx, 1280
        lea r12, [rbp - 304]
        lea r15, [rbp - 112]
        jne ktcc_LBB222_101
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
ktcc_LBB222_95:
        cmp dword[tok], -1
        je ktcc_LBB222_109
        mov rdi, rbx
        call tok_str_add_tok
        mov r15d, dword[tok]
        call next
        cmp r15d, 125
        je ktcc_LBB222_99
        cmp r15d, 123
        jne ktcc_LBB222_95
        inc r14d
        jmp ktcc_LBB222_95
ktcc_LBB222_99:
        dec r14d
        lea r15, [rbp - 112]
        jne ktcc_LBB222_95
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
        jmp ktcc_LBB222_1
ktcc_LBB222_101:
        mov rax, qword[rbp - 128]
        mov qword[cur_text_section], rax
        test rax, rax
        jne ktcc_LBB222_103
        mov rax, qword[text_section]
        mov qword[cur_text_section], rax
ktcc_LBB222_103:
        mov qword[rdi + 8], 560
        call gen_function
        lea rbx, [rbp - 64]
        jmp ktcc_LBB222_1
ktcc_LBB222_104:
        push 1
        pop rax
ktcc_LBB222_105:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB222_106:
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_251]
ktcc_LBB222_107:
        mov rsi, rax
        xor eax, eax
        call tcc_error
ktcc_LBB222_108:
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_252]
        jmp ktcc_LBB222_107
ktcc_LBB222_109:
        lea rdi, [ktcc_L_str_207]
ktcc_LBB222_116:
        xor eax, eax
        call tcc_error
ktcc_LBB222_110:
        lea rdi, [ktcc_L_str_250]
        call expect
ktcc_LBB222_111:
        lea rdi, [ktcc_L_str_110]
        call expect
ktcc_LBB222_112:
        lea rdi, [ktcc_L_str_202]
        jmp ktcc_LBB222_116
ktcc_LBB222_113:
        lea rdi, [ktcc_L_str_203]
        call expect
ktcc_LBB222_114:
        lea rdi, [ktcc_L_str_208]
        jmp ktcc_LBB222_116
ktcc_LBB222_115:
        lea rdi, [ktcc_L_str_209]
        jmp ktcc_LBB222_116
ktcc_LBB222_117:
        mov edi, dword[rbp - 80]
        jmp ktcc_LBB222_119
ktcc_LBB222_118:
        mov edi, r12d
ktcc_LBB222_119:
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_72]
        jmp ktcc_LBB222_107
ktcc_LBB222_120:
        lea rdi, [ktcc_L_str_204]
        jmp ktcc_LBB222_116
ktcc_LBB222_121:
        lea rdi, [ktcc_L_str_205]
        call expect
ktcc_LBB222_122:
        mov edi, r12d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_206]
        jmp ktcc_LBB222_107
ktcc_LBB222_123:
        lea rdi, [ktcc_L_str_210]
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
        jne ktcc_LBB223_6
        mov rax, qword[r15 + 32]
        bt eax, 8
        jae ktcc_LBB223_5
        and rax, -257
        mov qword[r15 + 32], rax
        xor ecx, ecx
        cmp rax, 149
        sete cl
        cmp r14d, ecx
        jne ktcc_LBB223_4
        mov edi, 1658
        call o
        jmp ktcc_LBB223_5
ktcc_LBB223_6:
        mov ecx, eax
        and ecx, 62
        cmp cx, 52
        jne ktcc_LBB223_13
        and eax, 1
        cmp r14d, eax
        jne ktcc_LBB223_12
        mov eax, dword[r15 + 32]
        test eax, eax
        je ktcc_LBB223_13
        mov rcx, qword[cur_text_section]
        mov rcx, qword[rcx + 8]
ktcc_LBB223_10:
        mov edx, eax
        mov eax, dword[rcx + rdx]
        test eax, eax
        jne ktcc_LBB223_10
        mov dword[rcx + rdx], ebx
        mov ebx, dword[r15 + 32]
        jmp ktcc_LBB223_13
ktcc_LBB223_4:
        push 15
        pop rdi
        call g
        mov edi, 138
        mov esi, ebx
        call oad
        mov ebx, eax
ktcc_LBB223_5:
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
ktcc_LBB223_13:
        add r15, -80
        mov qword[vtop], r15
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB223_12:
        mov edi, ebx
        call gjmp
        mov ebx, eax
        mov r15, qword[vtop]
        mov edi, dword[r15 + 32]
        call gsym
        jmp ktcc_LBB223_13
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
        ja ktcc_LBB224_2
        call next
ktcc_LBB224_2:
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
        jne ktcc_LBB224_15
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
        jne ktcc_LBB224_15
        call next
        cmp dword[tok], 41
        je ktcc_LBB224_15
        lea rdi, [rbp - 2448]
        lea rsi, [rbp - 48]
        xor edx, edx
        call parse_asm_operands
        cmp dword[tok], 58
        jne ktcc_LBB224_15
        lea r14, [ktcc_L_str_264]
        lea r15, [ktcc_L_str_265]
ktcc_LBB224_7:
        call next
        cmp dword[tok], 185
        jne ktcc_LBB224_195
        mov rbx, qword[tokc+8]
        mov rdi, rbx
        mov rsi, r14
        call strcmp
        test eax, eax
        je ktcc_LBB224_14
        mov rdi, rbx
        mov rsi, r15
        call strcmp
        test eax, eax
        je ktcc_LBB224_14
        mov rdi, rbx
        call strlen
        mov rdi, rbx
        mov esi, eax
        call tok_alloc
        mov eax, dword[rax + 40]
        lea ecx, [rax - 445]
        cmp ecx, 8
        jb ktcc_LBB224_13
        lea ecx, [rax - 437]
        cmp ecx, 8
        jb ktcc_LBB224_13
        add eax, -453
        mov ecx, eax
        cmp eax, 8
        jae ktcc_LBB224_198
ktcc_LBB224_13:
        mov eax, ecx
        mov byte[rbp + rax - 104], 1
ktcc_LBB224_14:
        call next
        cmp dword[tok], 44
        je ktcc_LBB224_7
ktcc_LBB224_15:
        push 41
        pop rdi
        call skip
        cmp dword[tok], 59
        jne ktcc_LBB224_196
        xor ebx, ebx
        xor edi, edi
        call save_regs
        mov r14d, dword[rbp - 48]
        test r14d, r14d
        mov r11d, 0
        cmovg r11d, r14d
        imul rax, r11, 72
ktcc_LBB224_17:
        cmp rax, rbx
        je ktcc_LBB224_19
        or qword[rbp + rbx - 2408], -1
        or dword[rbp + rbx - 2396], -1
        and qword[rbp + rbx - 2388], 0
        add rbx, 72
        jmp ktcc_LBB224_17
ktcc_LBB224_19:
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
ktcc_LBB224_20:
        cmp r10, r11
        je ktcc_LBB224_51
        imul rax, r10, 72
        add rax, rbp
        add rax, -2448
        mov qword[rbp - 88], rax
        mov rbx, qword[rax + 8]
        lea rax, [rbx + 1]
ktcc_LBB224_22:
        movzx edx, byte[rbx]
        cmp rdx, 61
        ja ktcc_LBB224_25
        bt r12, rdx
        jae ktcc_LBB224_25
        inc rbx
        inc rax
        jmp ktcc_LBB224_22
ktcc_LBB224_25:
        movsx ecx, dl
        add ecx, -48
        cmp ecx, 10
        setb cl
        cmp dl, 91
        sete sil
        or sil, cl
        je ktcc_LBB224_30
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
        jl ktcc_LBB224_186
        mov ecx, eax
        cmp r10, rcx
        jbe ktcc_LBB224_186
        mov rdx, qword[rbp - 88]
        mov dword[rdx + 40], eax
        cdqe
        imul rax, rax, 72
        cmp dword[rbp + rax - 2404], 0
        mov r11, qword[rbp - 128]
        jns ktcc_LBB224_187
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
        jmp ktcc_LBB224_50
ktcc_LBB224_30:
        xor ecx, ecx
ktcc_LBB224_31:
        test dl, dl
        je ktcc_LBB224_49
        movzx esi, dl
        lea edi, [rsi - 97]
        cmp edi, 4
        jb ktcc_LBB224_43
        lea edi, [rsi - 77]
        cmp edi, 2
        jb ktcc_LBB224_44
        cmp esi, 65
        je ktcc_LBB224_46
        cmp esi, 68
        je ktcc_LBB224_43
        cmp esi, 73
        je ktcc_LBB224_44
        cmp esi, 114
        je ktcc_LBB224_48
        cmp esi, 103
        je ktcc_LBB224_44
        cmp esi, 105
        je ktcc_LBB224_44
        cmp esi, 109
        je ktcc_LBB224_44
        cmp esi, 113
        je ktcc_LBB224_47
        cmp esi, 83
        jne ktcc_LBB224_184
ktcc_LBB224_43:
        mov edx, r8d
        jmp ktcc_LBB224_45
ktcc_LBB224_44:
        mov edx, r9d
ktcc_LBB224_45:
        cmp edx, ecx
        cmovg ecx, edx
        mov dl, byte[rax]
        inc rax
        jmp ktcc_LBB224_31
ktcc_LBB224_46:
        xor edx, edx
        jmp ktcc_LBB224_45
ktcc_LBB224_47:
        mov edx, r13d
        jmp ktcc_LBB224_45
ktcc_LBB224_48:
        mov edx, r15d
        jmp ktcc_LBB224_45
ktcc_LBB224_49:
        mov rdx, qword[rbp - 88]
ktcc_LBB224_50:
        mov dword[rdx + 48], ecx
        inc r10
        jmp ktcc_LBB224_20
ktcc_LBB224_51:
        xor eax, eax
        mov rbx, qword[rbp - 120]
ktcc_LBB224_52:
        cmp r11, rax
        je ktcc_LBB224_54
        mov dword[rbp + 4*rax - 288], eax
        inc rax
        jmp ktcc_LBB224_52
ktcc_LBB224_54:
        lea eax, [r14 - 1]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        push 1
        pop rdx
ktcc_LBB224_55:
        cmp rcx, rax
        je ktcc_LBB224_62
        mov rsi, rdx
ktcc_LBB224_57:
        cmp r14d, esi
        jle ktcc_LBB224_61
        movsxd rdi, dword[rbp + 4*rcx - 288]
        imul r9, rdi, 72
        movsxd r8, dword[rbp + 4*rsi - 288]
        imul r10, r8, 72
        mov r10d, dword[rbp + r10 - 2400]
        cmp r10d, dword[rbp + r9 - 2400]
        jge ktcc_LBB224_60
        mov dword[rbp + 4*rcx - 288], r8d
        mov dword[rbp + 4*rsi - 288], edi
ktcc_LBB224_60:
        inc rsi
        jmp ktcc_LBB224_57
ktcc_LBB224_61:
        inc rcx
        inc rdx
        jmp ktcc_LBB224_55
ktcc_LBB224_62:
        xor eax, eax
ktcc_LBB224_63:
        cmp rax, 8
        je ktcc_LBB224_65
        xor ecx, ecx
        cmp byte[rbp + rax - 104], 0
        setne cl
        lea ecx, [rcx + 2*rcx]
        mov byte[rbp + rax - 80], cl
        inc rax
        jmp ktcc_LBB224_63
ktcc_LBB224_65:
        mov word[rbp - 76], 771
        xor ecx, ecx
        push 3
        pop r9
        mov r13, 4294967296
ktcc_LBB224_66:
        cmp rcx, r11
        je ktcc_LBB224_121
        movsxd rsi, dword[rbp + 4*rcx - 288]
        imul rax, rsi, 72
        cmp dword[rbp + rax - 2408], 0
        jns ktcc_LBB224_119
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
ktcc_LBB224_69:
        movzx eax, byte[rdx]
        inc rdx
        lea r12d, [rax - 77]
        cmp r12d, 2
        jb ktcc_LBB224_90
        cmp eax, 38
        je ktcc_LBB224_99
        cmp eax, 43
        je ktcc_LBB224_98
        xor r12d, r12d
        cmp eax, 61
        je ktcc_LBB224_69
        cmp eax, 65
        je ktcc_LBB224_110
        cmp eax, 68
        je ktcc_LBB224_100
        cmp eax, 73
        je ktcc_LBB224_90
        cmp eax, 83
        je ktcc_LBB224_106
        cmp eax, 97
        je ktcc_LBB224_114
        cmp eax, 98
        je ktcc_LBB224_109
        cmp eax, 99
        je ktcc_LBB224_101
        cmp eax, 100
        je ktcc_LBB224_111
        cmp eax, 103
        je ktcc_LBB224_91
        cmp eax, 105
        je ktcc_LBB224_107
        cmp eax, 109
        je ktcc_LBB224_91
        cmp eax, 113
        je ktcc_LBB224_102
        cmp eax, 114
        jne ktcc_LBB224_192
        xor r12d, r12d
ktcc_LBB224_87:
        cmp r12, 8
        je ktcc_LBB224_69
        movzx eax, byte[rbp + r12 - 80]
        test edi, eax
        je ktcc_LBB224_115
        inc r12
        jmp ktcc_LBB224_87
ktcc_LBB224_90:
        mov rax, qword[r15 + 32]
        movzx eax, word[rax + 16]
        and eax, 831
        jmp ktcc_LBB224_108
ktcc_LBB224_91:
        cmp esi, dword[rbp - 44]
        jl ktcc_LBB224_93
        cmp al, 109
        jne ktcc_LBB224_117
ktcc_LBB224_93:
        mov rax, qword[r15 + 32]
        movzx eax, word[rax + 16]
        and eax, 63
        cmp ax, 49
        jne ktcc_LBB224_117
        xor eax, eax
ktcc_LBB224_95:
        cmp rax, 8
        je ktcc_LBB224_69
        mov r12b, byte[rbp + rax - 80]
        test r12b, 2
        je ktcc_LBB224_116
        inc rax
        jmp ktcc_LBB224_95
ktcc_LBB224_98:
        mov dword[r15 + 64], 1
ktcc_LBB224_99:
        mov edi, r9d
        cmp esi, dword[rbp - 44]
        jl ktcc_LBB224_69
        jmp ktcc_LBB224_189
ktcc_LBB224_100:
        push 7
        jmp ktcc_LBB224_112
ktcc_LBB224_101:
        push 1
        jmp ktcc_LBB224_112
ktcc_LBB224_102:
        xor r12d, r12d
ktcc_LBB224_103:
        cmp r12, 4
        je ktcc_LBB224_69
        movzx eax, byte[rbp + r12 - 80]
        test edi, eax
        je ktcc_LBB224_115
        inc r12
        jmp ktcc_LBB224_103
ktcc_LBB224_106:
        push 6
        jmp ktcc_LBB224_112
ktcc_LBB224_107:
        mov rax, qword[r15 + 32]
        movzx eax, word[rax + 16]
        and eax, 319
ktcc_LBB224_108:
        cmp ax, 48
        jne ktcc_LBB224_69
        jmp ktcc_LBB224_117
ktcc_LBB224_109:
        mov r12d, r9d
        jmp ktcc_LBB224_114
ktcc_LBB224_110:
        mov eax, r11d
        or eax, r10d
        test edi, eax
        jne ktcc_LBB224_69
        jmp ktcc_LBB224_120
ktcc_LBB224_111:
        push 2
ktcc_LBB224_112:
        pop rax
        mov r12d, eax
ktcc_LBB224_114:
        mov eax, r12d
        movzx eax, byte[rbp + rax - 80]
        test edi, eax
        jne ktcc_LBB224_69
ktcc_LBB224_115:
        and dword[r15 + 56], 0
        mov dword[r15 + 52], r12d
        mov eax, r12d
        or byte[rbp + rax - 80], dil
        jmp ktcc_LBB224_117
ktcc_LBB224_116:
        or r12b, 2
        mov byte[rbp + rax - 80], r12b
        mov dword[r15 + 52], eax
        mov dword[r15 + 60], 1
ktcc_LBB224_117:
        test r8d, r8d
        mov r11, qword[rbp - 128]
        mov rbx, qword[rbp - 120]
        js ktcc_LBB224_119
        imul rax, r8, 72
        mov rdx, qword[r15 + 52]
        mov qword[rbp + rax - 2396], rdx
ktcc_LBB224_119:
        inc rcx
        jmp ktcc_LBB224_66
ktcc_LBB224_120:
        mov qword[r15 + 52], r13
        or r11d, edi
        mov byte[rbp - 80], r11b
        or r10d, edi
        mov byte[rbp - 78], r10b
        jmp ktcc_LBB224_117
ktcc_LBB224_121:
        xor eax, eax
        push -1
        pop r12
ktcc_LBB224_122:
        cmp rbx, rax
        je ktcc_LBB224_131
        cmp dword[rbp + rax - 2396], 0
        js ktcc_LBB224_126
        mov rcx, qword[rbp + rax - 2416]
        movzx ecx, word[rcx + 16]
        and ecx, 63
        cmp cx, 49
        jne ktcc_LBB224_126
        cmp dword[rbp + rax - 2388], 0
        je ktcc_LBB224_127
ktcc_LBB224_126:
        add rax, 72
        jmp ktcc_LBB224_122
ktcc_LBB224_127:
        xor r12d, r12d
ktcc_LBB224_128:
        cmp r12, 8
        je ktcc_LBB224_190
        test byte[rbp + r12 - 80], 1
        je ktcc_LBB224_131
        inc r12
        jmp ktcc_LBB224_128
ktcc_LBB224_131:
        cmp dword[rbp - 108], 58
        jne ktcc_LBB224_178
        mov qword[rbp - 88], r12
        lea r15, [rbp - 80]
        mov rdi, r15
        call cstr_new
        mov r12, qword[rbp - 160]
ktcc_LBB224_133:
        lea rdx, [r12 + 1]
        mov qword[rbp - 96], rdx
        movsx ebx, byte[r12]
        cmp ebx, 37
        jne ktcc_LBB224_151
        movzx r13d, byte[rdx]
        lea eax, [r13 - 98]
        cmp eax, 21
        ja ktcc_LBB224_153
        mov ecx, 2101315
        bt ecx, eax
        jae ktcc_LBB224_153
        add r12, 2
        mov qword[rbp - 96], r12
        mov rdx, r12
ktcc_LBB224_137:
        lea rdi, [rbp - 2448]
        mov esi, r14d
        lea rcx, [rbp - 96]
        call find_constraint
        test eax, eax
        js ktcc_LBB224_188
        mov eax, eax
        imul rsi, rax, 72
        mov rax, qword[rbp + rsi - 2416]
        movzx ecx, word[rax + 16]
        mov edx, dword[rbp + rsi - 2396]
        test edx, edx
        js ktcc_LBB224_141
        and ecx, 63
        cmp cx, 49
        mov ecx, edx
        jne ktcc_LBB224_141
        add rsi, rbp
        add rsi, -2448
        mov ecx, edx
        or ecx, 256
        cmp dword[rsi + 60], 0
        cmove ecx, edx
ktcc_LBB224_141:
        mov ebx, dword[rax + 32]
        movzx r12d, cx
        mov edi, r12d
        and edi, 63
        cmp edi, 50
        je ktcc_LBB224_155
        cmp edi, 48
        jne ktcc_LBB224_156
        mov r15, qword[rax + 64]
        bt r12d, 8
        jb ktcc_LBB224_147
        cmp r13d, 99
        je ktcc_LBB224_147
        cmp r13d, 110
        je ktcc_LBB224_147
        lea rdi, [rbp - 80]
        push 36
        pop rsi
        call cstr_ccat
ktcc_LBB224_147:
        bt r12d, 9
        lea r12, [rbp - 288]
        jae ktcc_LBB224_150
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
        je ktcc_LBB224_175
        mov rdi, r15
        push 43
        pop rsi
        call cstr_ccat
ktcc_LBB224_150:
        mov rdi, r12
        push 64
        pop rsi
        lea rdx, [ktcc_L_str_86]
        mov ecx, ebx
        xor eax, eax
        call snprintf
        lea r15, [rbp - 80]
        jmp ktcc_LBB224_174
ktcc_LBB224_151:
        mov r12, rdx
ktcc_LBB224_152:
        mov rdi, r15
        mov esi, ebx
        call cstr_ccat
        test bl, bl
        jne ktcc_LBB224_133
        jmp ktcc_LBB224_179
ktcc_LBB224_153:
        cmp r13d, 37
        mov r13d, 0
        jne ktcc_LBB224_137
        add r12, 2
        mov qword[rbp - 96], r12
        jmp ktcc_LBB224_152
ktcc_LBB224_155:
        lea r12, [rbp - 288]
        mov rdi, r12
        push 64
        pop rsi
        lea rdx, [ktcc_L_str_274]
        mov ecx, ebx
        xor eax, eax
        call snprintf
        jmp ktcc_LBB224_174
ktcc_LBB224_156:
        bt r12d, 8
        jb ktcc_LBB224_163
        cmp edi, 48
        jae ktcc_LBB224_194
        cmp r13d, 119
        lea r12, [rbp - 288]
        je ktcc_LBB224_170
        cmp r13d, 104
        je ktcc_LBB224_165
        cmp r13d, 113
        je ktcc_LBB224_171
        cmp r13d, 98
        jne ktcc_LBB224_167
        mov eax, 429
        jmp ktcc_LBB224_166
ktcc_LBB224_163:
        cmp edi, 48
        jae ktcc_LBB224_194
        add edi, 445
        xor esi, esi
        call get_tok_str
        lea r12, [rbp - 288]
        mov rdi, r12
        push 64
        pop rsi
        lea rdx, [ktcc_L_str_276]
        jmp ktcc_LBB224_173
ktcc_LBB224_165:
        mov eax, 433
ktcc_LBB224_166:
        cmp edi, 4
        jb ktcc_LBB224_172
        jmp ktcc_LBB224_197
ktcc_LBB224_167:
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
        je ktcc_LBB224_176
        cmp eax, 8
        je ktcc_LBB224_171
        cmp eax, 2
        jne ktcc_LBB224_177
ktcc_LBB224_170:
        mov eax, 437
        jmp ktcc_LBB224_172
ktcc_LBB224_171:
        mov eax, 453
ktcc_LBB224_172:
        add eax, edi
        mov edi, eax
        xor esi, esi
        call get_tok_str
        mov rdi, r12
        push 64
        pop rsi
        lea rdx, [ktcc_L_str_278]
ktcc_LBB224_173:
        mov rcx, rax
        xor eax, eax
        call snprintf
ktcc_LBB224_174:
        mov rdi, r15
        mov rsi, r12
        push -1
        pop rdx
        call cstr_cat
ktcc_LBB224_175:
        mov r12, qword[rbp - 96]
        jmp ktcc_LBB224_133
ktcc_LBB224_176:
        mov eax, 429
        jmp ktcc_LBB224_172
ktcc_LBB224_177:
        mov eax, 445
        jmp ktcc_LBB224_172
ktcc_LBB224_178:
        movups xmm0, dqword[rbp - 168]
        movups xmm1, dqword[rbp - 152]
        movaps dqword[rbp - 64], xmm1
        movaps dqword[rbp - 80], xmm0
        mov rbx, r11
        jmp ktcc_LBB224_180
ktcc_LBB224_179:
        lea rdi, [rbp - 168]
        call cstr_free
        mov r14d, dword[rbp - 48]
        xor ebx, ebx
        test r14d, r14d
        cmovg ebx, r14d
        mov r12, qword[rbp - 88]
ktcc_LBB224_180:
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
ktcc_LBB224_181:
        cmp rbx, r13
        je ktcc_LBB224_183
        mov rdi, qword[rbp + r13 - 2440]
        call free
        call vpop
        add r13, 72
        jmp ktcc_LBB224_181
ktcc_LBB224_183:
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
ktcc_LBB224_184:
        movsx esi, dl
        lea rdi, [ktcc_L_str_272]
        jmp ktcc_LBB224_185
ktcc_LBB224_186:
        lea rdi, [ktcc_L_str_267]
        mov esi, r10d
        jmp ktcc_LBB224_193
ktcc_LBB224_187:
        lea rdi, [ktcc_L_str_268]
        jmp ktcc_LBB224_191
ktcc_LBB224_188:
        lea rdi, [ktcc_L_str_273]
        jmp ktcc_LBB224_191
ktcc_LBB224_189:
        lea rdi, [ktcc_L_str_269]
        mov esi, eax
ktcc_LBB224_185:
        xor eax, eax
        call tcc_error
ktcc_LBB224_190:
        lea rdi, [ktcc_L_str_271]
        jmp ktcc_LBB224_191
ktcc_LBB224_192:
        lea rdi, [ktcc_L_str_270]
ktcc_LBB224_193:
        mov rdx, rbx
        xor eax, eax
        call tcc_error
ktcc_LBB224_194:
        lea rdi, [ktcc_L_str_275]
ktcc_LBB224_191:
        xor eax, eax
        call tcc_error
ktcc_LBB224_195:
        lea rdi, [ktcc_L_str_211]
        call expect
ktcc_LBB224_196:
        lea rdi, [ktcc_L_str_210]
        call expect
ktcc_LBB224_197:
        lea rdi, [ktcc_L_str_277]
        jmp ktcc_LBB224_191
ktcc_LBB224_198:
        lea rdi, [ktcc_L_str_266]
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
        je ktcc_LBB227_2
        mov r8d, dword[r14 + 24]
        shr r8d, 3
        and r8d, 32
        or r8d, 70
        lea rdx, [ktcc_L_str_253]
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
ktcc_LBB227_2:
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
        jne ktcc_LBB227_18
        push 16
        pop rax
        mov qword[rbp - 72], rax
        mov qword[rbp - 64], 0
        lea r13, [rbp - 608]
        lea rbx, [rbp - 48]
        xor r15d, r15d
ktcc_LBB227_4:
        mov r14, qword[r14 + 40]
        test r14, r14
        je ktcc_LBB227_12
        lea rdi, [r14 + 24]
        xor esi, esi
        lea rdx, [rbp - 52]
        mov rcx, r13
        mov r8, rbx
        call classify_x86_64_arg
        cmp eax, 3
        jne ktcc_LBB227_6
        add r15d, dword[rbp - 48]
        cmp r15d, 9
        jl ktcc_LBB227_4
        push 8
        pop r15
        jmp ktcc_LBB227_7
ktcc_LBB227_6:
        cmp eax, 2
        jne ktcc_LBB227_7
        mov rax, qword[rbp - 64]
        add eax, dword[rbp - 48]
        mov qword[rbp - 64], rax
        cmp eax, 9
        jl ktcc_LBB227_4
        push 8
        pop rax
        mov qword[rbp - 64], rax
ktcc_LBB227_7:
        mov eax, dword[rbp - 608]
        mov rcx, qword[rbp - 72]
        add ecx, eax
        dec ecx
        neg eax
        and eax, ecx
        add eax, dword[rbp - 52]
        mov qword[rbp - 72], rax
        jmp ktcc_LBB227_4
ktcc_LBB227_12:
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
ktcc_LBB227_13:
        cmp ebx, -1
        je ktcc_LBB227_14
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
        jmp ktcc_LBB227_13
ktcc_LBB227_14:
        push 5
        pop rbx
        mov r14, qword[rbp - 80]
ktcc_LBB227_15:
        cmp ebx, -1
        je ktcc_LBB227_17
        mov edi, ebx
        call push_arg_reg
        dec ebx
        jmp ktcc_LBB227_15
ktcc_LBB227_17:
        mov r14, qword[r14 + 32]
ktcc_LBB227_18:
        movups xmm0, dqword[r14 + 24]
        movups dqword[func_vt], xmm0
        lea rdi, [func_vt]
        lea rdx, [rbp - 52]
        lea rcx, [rbp - 608]
        lea r8, [rbp - 48]
        xor esi, esi
        call classify_x86_64_arg
        cmp eax, 1
        jne ktcc_LBB227_20
        xor edi, edi
        call push_arg_reg
        mov eax, dword[loc]
        mov dword[func_vc], eax
        push 1
        pop r12
ktcc_LBB227_20:
        mov rax, qword[rbp - 80]
        add rax, 24
        mov qword[rbp - 96], rax
        push 16
        pop rax
        mov qword[rbp - 64], rax
        lea r15, [rbp - 608]
        xor r13d, r13d
        xor ebx, ebx
ktcc_LBB227_21:
        mov r14, qword[r14 + 40]
        test r14, r14
        je ktcc_LBB227_40
        lea rdi, [r14 + 24]
        mov qword[rbp - 72], rdi
        xor esi, esi
        lea rdx, [rbp - 52]
        mov rcx, r15
        lea r8, [rbp - 48]
        call classify_x86_64_arg
        cmp eax, 1
        je ktcc_LBB227_32
        cmp eax, 2
        je ktcc_LBB227_33
        cmp eax, 4
        je ktcc_LBB227_32
        cmp eax, 3
        jne ktcc_LBB227_26
        mov r15d, dword[rbp - 48]
        lea eax, [r15 + rbx]
        cmp eax, 8
        jg ktcc_LBB227_38
        mov qword[rbp - 88], r12
        lea eax, [8*r15]
        mov ecx, dword[loc]
        sub ecx, eax
        mov dword[loc], ecx
        test r15d, r15d
        mov eax, 0
        cmovle r15d, eax
        mov r13d, ecx
ktcc_LBB227_29:
        sub r15d, 1
        jb ktcc_LBB227_30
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
        jmp ktcc_LBB227_29
ktcc_LBB227_32:
        mov ecx, dword[rbp - 608]
        mov rax, qword[rbp - 64]
        add eax, ecx
        dec eax
        neg ecx
        and ecx, eax
        mov eax, dword[rbp - 52]
        add eax, ecx
        mov qword[rbp - 64], rax
        jmp ktcc_LBB227_39
ktcc_LBB227_33:
        mov r15d, dword[rbp - 48]
        lea eax, [r15 + r12]
        cmp eax, 6
        jg ktcc_LBB227_38
        mov qword[rbp - 88], r14
        lea eax, [8*r15]
        mov ecx, dword[loc]
        sub ecx, eax
        mov dword[loc], ecx
        test r15d, r15d
        mov eax, 0
        cmovle r15d, eax
        mov r13d, ecx
ktcc_LBB227_35:
        sub r15d, 1
        jb ktcc_LBB227_36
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
        jmp ktcc_LBB227_35
ktcc_LBB227_38:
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
        jmp ktcc_LBB227_39
ktcc_LBB227_26:
        mov rcx, r13
        jmp ktcc_LBB227_39
ktcc_LBB227_36:
        lea r15, [rbp - 608]
        mov r14, qword[rbp - 88]
        jmp ktcc_LBB227_39
ktcc_LBB227_30:
        lea r15, [rbp - 608]
        mov r12, qword[rbp - 88]
ktcc_LBB227_39:
        mov rsi, qword[rbp - 72]
        mov edi, dword[r14]
        mov eax, -536870913
        and edi, eax
        mov edx, 306
        mov r13, rcx
        call sym_push
        jmp ktcc_LBB227_21
ktcc_LBB227_40:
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
        je ktcc_LBB227_42
        mov rdi, r14
        call weaken_symbol
ktcc_LBB227_42:
        mov rdi, r14
        mov rsi, qword[rbp - 96]
        call apply_visibility
        mov rax, qword[tcc_state]
        cmp dword[rax + 108], 0
        je ktcc_LBB227_44
        push 36
        pop rdi
        xor esi, esi
        mov edx, ebx
        call put_stabn
ktcc_LBB227_44:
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
        je ktcc_LBB228_4
        cmp rsi, 1
        jne ktcc_LBB228_3
        mov r9d, 65521
        jmp ktcc_LBB228_4
ktcc_LBB228_3:
        mov r9d, dword[rsi + 28]
ktcc_LBB228_4:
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
        je ktcc_LBB228_5
        mov rsi, qword[symtab_section]
        mov rsi, qword[rsi + 8]
        imul rax, rax, 24
        mov qword[rsi + rax + 8], rdx
        mov qword[rsi + rax + 16], rcx
        mov word[rsi + rax + 6], r9w
        jmp ktcc_LBB228_12
ktcc_LBB228_5:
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
        je ktcc_LBB228_8
        mov rcx, qword[tcc_state]
        cmp dword[rcx + 68], 0
        je ktcc_LBB228_8
        lea rdi, [rbp - 319]
        mov byte[rdi - 1], 95
        mov esi, 255
        mov rdx, rax
        call pstrcpy
        lea rax, [rbp - 320]
ktcc_LBB228_8:
        mov edi, dword[r14 + 4]
        test edi, edi
        je ktcc_LBB228_10
        xor esi, esi
        call get_tok_str
ktcc_LBB228_10:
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
ktcc_LBB228_12:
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
        jne ktcc_LBB229_5
        mov rdi, rbx
        call cstr_new
        push -1
        pop r14
ktcc_LBB229_2:
        cmp dword[tok], 185
        jne ktcc_LBB229_4
        mov rsi, qword[tokc+8]
        mov rdi, rbx
        mov edx, r14d
        call cstr_cat
        call next
        jmp ktcc_LBB229_2
ktcc_LBB229_4:
        mov rdi, rbx
        xor esi, esi
        pop rbx
        pop r14
        pop rbp
        jmp cstr_ccat
ktcc_LBB229_5:
        lea rdi, [ktcc_L_str_211]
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
        lea rsi, [ktcc_L_str_212]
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
ktcc_LBB231_1:
        push 1
        pop r13
        lea r15, [rbp - 640]
        push 10
        pop r14
        mov r12d, dword[tok]
        cmp r12d, -1
        je ktcc_LBB231_354
        or byte[parse_flags], 4
ktcc_LBB231_3:
        cmp r12d, 35
        je ktcc_LBB231_14
        lea eax, [r12 - 398]
        cmp eax, 30
        jbe ktcc_LBB231_17
        cmp r12d, 190
        jne ktcc_LBB231_8
        mov rdi, qword[tokc+8]
        mov qword[rbp - 640], rdi
        mov rsi, r15
        mov edx, r14d
        call strtoul
        mov rcx, qword[rbp - 640]
        cmp byte[rcx], 0
        jne ktcc_LBB231_362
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
        jmp ktcc_LBB231_13
ktcc_LBB231_8:
        cmp r12d, 256
        jl ktcc_LBB231_250
        call next
        mov eax, dword[tok]
        cmp eax, 61
        je ktcc_LBB231_12
        cmp eax, 58
        jne ktcc_LBB231_65
        mov rdi, rbx
        mov esi, r12d
        xor edx, edx
        call asm_new_label
        call next
        jmp ktcc_LBB231_13
ktcc_LBB231_12:
        call next
        mov rdi, rbx
        call asm_int_expr
        mov rdi, rbx
        mov esi, r12d
        xor edx, edx
        mov ecx, 65521
        mov r8d, eax
        call asm_new_label1
ktcc_LBB231_13:
        mov r12d, dword[tok]
        jmp ktcc_LBB231_3
ktcc_LBB231_14:
        push 35
        pop rax
ktcc_LBB231_15:
        cmp eax, 10
        je ktcc_LBB231_250
        call next
        mov eax, dword[tok]
        jmp ktcc_LBB231_15
ktcc_LBB231_17:
        mov r14, qword[cur_text_section]
        lea eax, [r12 - 400]
        cmp eax, 4
        jb ktcc_LBB231_123
        lea eax, [r12 - 408]
        cmp eax, 4
        jb ktcc_LBB231_44
        lea eax, [r12 - 404]
        cmp eax, 3
        jb ktcc_LBB231_52
        lea eax, [r12 - 415]
        cmp eax, 3
        jb ktcc_LBB231_131
        lea eax, [r12 - 426]
        cmp eax, 2
        jb ktcc_LBB231_148
        cmp r12d, 398
        je ktcc_LBB231_172
        cmp r12d, 399
        je ktcc_LBB231_147
        cmp r12d, 407
        je ktcc_LBB231_170
        cmp r12d, 412
        je ktcc_LBB231_207
        cmp r12d, 413
        je ktcc_LBB231_209
        cmp r12d, 414
        je ktcc_LBB231_194
        cmp r12d, 418
        je ktcc_LBB231_205
        cmp r12d, 419
        je ktcc_LBB231_185
        cmp r12d, 420
        je ktcc_LBB231_190
        cmp r12d, 422
        je ktcc_LBB231_200
        cmp r12d, 423
        je ktcc_LBB231_59
        cmp r12d, 424
        je ktcc_LBB231_236
        cmp r12d, 425
        je ktcc_LBB231_147
        cmp r12d, 428
        jne ktcc_LBB231_383
        call next
        mov byte[rbp - 640], 0
ktcc_LBB231_37:
        mov edi, dword[tok]
        cmp edi, 185
        je ktcc_LBB231_42
        cmp edi, 10
        je ktcc_LBB231_248
        cmp edi, 44
        je ktcc_LBB231_242
        cmp edi, 59
        je ktcc_LBB231_248
        xor esi, esi
        call get_tok_str
        mov rdx, rax
        jmp ktcc_LBB231_43
ktcc_LBB231_42:
        mov rdx, qword[tokc+8]
ktcc_LBB231_43:
        mov rdi, r15
        mov esi, 256
        call pstrcat
        call next
        jmp ktcc_LBB231_37
ktcc_LBB231_44:
        call next
        mov r14d, dword[tok]
        mov edi, r14d
        call label_find
        test rax, rax
        jne ktcc_LBB231_46
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        xor edx, edx
        call label_push
        mov dword[rax + 24], 3
ktcc_LBB231_46:
        mov ecx, dword[rax + 24]
        cmp r12d, 411
        jne ktcc_LBB231_48
        or ecx, 1048576
        jmp ktcc_LBB231_50
ktcc_LBB231_48:
        and ecx, -257
        mov dword[rax + 24], ecx
        cmp r12d, 410
        jne ktcc_LBB231_51
        or ecx, 65536
ktcc_LBB231_50:
        mov dword[rax + 24], ecx
ktcc_LBB231_51:
        call next
        mov r15d, dword[tok]
        cmp r15d, 44
        je ktcc_LBB231_44
        jmp ktcc_LBB231_251
ktcc_LBB231_52:
        call next
        mov r15d, dword[tok]
ktcc_LBB231_53:
        cmp r15d, 185
        jne ktcc_LBB231_363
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
ktcc_LBB231_55:
        cmp r15, r13
        je ktcc_LBB231_57
        movzx edi, byte[r14 + r13]
        call g
        inc r13
        jmp ktcc_LBB231_55
ktcc_LBB231_57:
        call next
        mov r15d, dword[tok]
        cmp r15d, 185
        je ktcc_LBB231_53
        cmp r15d, 44
        jne ktcc_LBB231_251
        jmp ktcc_LBB231_52
ktcc_LBB231_59:
        call next
        mov rdi, qword[tokc+8]
        mov qword[rbp - 640], rdi
        cmp dword[tok], 190
        jne ktcc_LBB231_366
        lea rsi, [rbp - 640]
        xor edx, edx
        call strtoul
        mov r15, rax
        mov rax, qword[rbp - 640]
        cmp byte[rax], 0
        jne ktcc_LBB231_366
        call next
        cmp dword[r14 + 32], 8
        jne ktcc_LBB231_63
        add dword[ind], 8
        jmp ktcc_LBB231_64
ktcc_LBB231_63:
        mov edi, r15d
        call gen_le32
        shr r15, 32
        mov edi, r15d
        call gen_le32
ktcc_LBB231_64:
        mov r15d, dword[tok]
        cmp r15d, 44
        je ktcc_LBB231_59
        jmp ktcc_LBB231_251
ktcc_LBB231_65:
        lea eax, [r12 - 987]
        cmp eax, 8
        ja ktcc_LBB231_67
        push 59
        pop rdi
        call unget_tok
ktcc_LBB231_67:
        mov dword[rbp - 52], 0
        mov r14, r15
        lea r15, [segment_prefixes]
ktcc_LBB231_68:
        mov eax, dword[tok]
        cmp eax, 10
        je ktcc_LBB231_78
        cmp eax, 59
        je ktcc_LBB231_78
        cmp r13d, 4
        je ktcc_LBB231_365
        mov rdi, rbx
        mov rsi, r14
        call parse_operand
        mov eax, dword[tok]
        cmp eax, 58
        jne ktcc_LBB231_76
        cmp dword[r14], 512
        jne ktcc_LBB231_370
        cmp dword[rbp - 52], 0
        jne ktcc_LBB231_370
        movsx rax, byte[r14 + 4]
        movzx eax, byte[rax + r15]
        mov dword[rbp - 52], eax
        call next
        mov rdi, rbx
        mov rsi, r14
        call parse_operand
        test byte[r14 + 3], 64
        je ktcc_LBB231_369
        mov eax, dword[tok]
ktcc_LBB231_76:
        cmp eax, 44
        jne ktcc_LBB231_79
        add r14, 24
        call next
        inc r13d
        jmp ktcc_LBB231_68
ktcc_LBB231_78:
        dec r13d
ktcc_LBB231_79:
        lea eax, [r12 + 1]
        mov dword[rbp - 44], eax
        mov esi, r13d
        lea r15, [asm_instrs]
        push 1
        pop r10
        lea r11, [reg_to_size]
        push 14
        pop r14
ktcc_LBB231_80:
        movzx edx, word[r15]
        test edx, edx
        je ktcc_LBB231_149
        movzx eax, word[r15 + 4]
        bt eax, 11
        mov dword[rbp - 48], eax
        mov qword[rbp - 64], rdx
        jb ktcc_LBB231_88
        bt eax, 9
        jb ktcc_LBB231_90
        test al, al
        js ktcc_LBB231_91
        test al, 64
        jne ktcc_LBB231_109
        test al, 2
        jne ktcc_LBB231_111
        bt eax, 12
        jb ktcc_LBB231_112
        cmp r12d, edx
        je ktcc_LBB231_110
        jmp ktcc_LBB231_114
ktcc_LBB231_88:
        mov ecx, r12d
        sub ecx, edx
        xor edi, edi
        mov eax, ecx
        xor edx, edx
        push 6
        pop r8
        div r8d
        cmp ecx, 47
        ja ktcc_LBB231_114
        test edx, edx
        je ktcc_LBB231_94
        jmp ktcc_LBB231_114
ktcc_LBB231_90:
        mov eax, r12d
        sub eax, edx
        setae cl
        add edx, 40
        jmp ktcc_LBB231_92
ktcc_LBB231_91:
        mov eax, r12d
        sub eax, edx
        setae cl
        add edx, 35
ktcc_LBB231_92:
        cmp r12d, edx
        setb dl
        and dl, cl
        cmp dl, 1
        jne ktcc_LBB231_114
        xor edx, edx
        push 5
        pop rcx
        div ecx
        mov edi, edx
ktcc_LBB231_94:
        movzx eax, byte[r15 + 6]
        cmp r13d, eax
        jne ktcc_LBB231_114
        lea rax, [rbp - 640]
        xor edx, edx
ktcc_LBB231_96:
        cmp rsi, rdx
        je ktcc_LBB231_115
        movzx r8d, byte[r15 + rdx + 7]
        mov ecx, r8d
        and ecx, 31
        cmp ecx, 23
        je ktcc_LBB231_107
        cmp ecx, 27
        je ktcc_LBB231_103
        cmp ecx, 25
        je ktcc_LBB231_105
        cmp ecx, 26
        je ktcc_LBB231_104
        cmp ecx, 24
        jne ktcc_LBB231_106
        push 15
        pop r9
        jmp ktcc_LBB231_108
ktcc_LBB231_103:
        mov r9d, 24576
        jmp ktcc_LBB231_108
ktcc_LBB231_104:
        mov r9d, 57344
        jmp ktcc_LBB231_108
ktcc_LBB231_105:
        mov r9d, r14d
        jmp ktcc_LBB231_108
ktcc_LBB231_106:
        mov r9d, r10d
        shl r9d, cl
        jmp ktcc_LBB231_108
ktcc_LBB231_107:
        mov r9d, 59392
ktcc_LBB231_108:
        mov ecx, r9d
        or ecx, 1073741824
        test r8b, r8b
        cmovns ecx, r9d
        mov dword[rbp + 4*rdx - 112], ecx
        inc rdx
        test dword[rax], ecx
        lea rax, [rax + 24]
        jne ktcc_LBB231_96
        jmp ktcc_LBB231_114
ktcc_LBB231_109:
        cmp r12d, edx
        setae al
        lea ecx, [rdx + 30]
        cmp r12d, ecx
        setb cl
        test al, cl
        je ktcc_LBB231_114
ktcc_LBB231_110:
        xor edi, edi
        jmp ktcc_LBB231_94
ktcc_LBB231_111:
        mov edi, r12d
        sub edi, edx
        setae al
        lea ecx, [rdx + 5]
        cmp r12d, ecx
        setb cl
        and cl, al
        cmp cl, 1
        je ktcc_LBB231_94
        jmp ktcc_LBB231_114
ktcc_LBB231_112:
        cmp r12d, edx
        setae al
        lea ecx, [rdx + 4]
        cmp r12d, ecx
        setb cl
        and cl, al
        cmp cl, 1
        jne ktcc_LBB231_114
        mov edi, dword[rbp - 44]
        sub edi, dword[rbp - 64]
        jmp ktcc_LBB231_94
ktcc_LBB231_114:
        add r15, 10
        jmp ktcc_LBB231_80
ktcc_LBB231_115:
        mov r8d, edi
        cmp edi, 4
        jne ktcc_LBB231_140
        lea rax, [rbp - 640]
        xor ecx, ecx
        push 4
        pop r8
ktcc_LBB231_117:
        cmp r8d, 4
        jne ktcc_LBB231_135
        cmp rcx, rsi
        jae ktcc_LBB231_135
        mov edx, dword[rax]
        push 4
        pop r8
        and rdx, 15
        je ktcc_LBB231_122
        test byte[rbp + 4*rcx - 110], 12
        jne ktcc_LBB231_122
        movzx r8d, byte[rdx + r11]
ktcc_LBB231_122:
        inc rcx
        add rax, 24
        jmp ktcc_LBB231_117
ktcc_LBB231_123:
        call next
        mov rdi, rbx
        call asm_int_expr
        cmp r12d, 400
        je ktcc_LBB231_127
        cmp r12d, 401
        jne ktcc_LBB231_153
        cmp eax, 31
        jae ktcc_LBB231_378
        mov ecx, eax
        push 1
        pop rax
        shl eax, cl
ktcc_LBB231_127:
        test eax, eax
        js ktcc_LBB231_373
        lea ecx, [rax - 1]
        and ecx, eax
        jne ktcc_LBB231_373
        mov ecx, dword[ind]
        lea edx, [rax + rcx]
        dec edx
        mov r15d, eax
        neg r15d
        and r15d, edx
        sub r15d, ecx
        cmp dword[r14 + 44], eax
        jge ktcc_LBB231_154
        mov dword[r14 + 44], eax
        jmp ktcc_LBB231_154
ktcc_LBB231_131:
        call next
        mov eax, dword[tok]
        cmp eax, 10
        je ktcc_LBB231_146
        cmp eax, 59
        je ktcc_LBB231_146
        mov rdi, rbx
        call asm_int_expr
        mov r14d, eax
        call next
        test r14d, r14d
        je ktcc_LBB231_146
        mov edi, r12d
        xor esi, esi
        call get_tok_str
        mov rdi, r15
        lea rsi, [ktcc_L_str_222]
        mov rdx, rax
        mov ecx, r14d
        xor eax, eax
        call sprintf
        jmp ktcc_LBB231_249
ktcc_LBB231_135:
        cmp r8d, 4
        jne ktcc_LBB231_140
        cmp r12d, 659
        je ktcc_LBB231_138
        cmp r12d, 655
        jne ktcc_LBB231_375
ktcc_LBB231_138:
        test byte[rbp - 639], -46
        je ktcc_LBB231_375
        bt dword[rbp - 48], 8
        push 102
        pop rdi
        push 2
        pop rax
        mov r14d, eax
        mov dword[rbp - 44], eax
        jb ktcc_LBB231_157
        jmp ktcc_LBB231_158
ktcc_LBB231_140:
        push 102
        pop rdi
        mov r14d, r10d
        mov dword[rbp - 44], r8d
        cmp r8d, 1
        je ktcc_LBB231_157
        bt dword[rbp - 48], 8
        jb ktcc_LBB231_156
        cmp dword[rbp - 44], 3
        jne ktcc_LBB231_158
        cmp r12d, 659
        je ktcc_LBB231_145
        push 72
        pop rdi
        push 3
        pop r14
        cmp r12d, 655
        jne ktcc_LBB231_157
ktcc_LBB231_145:
        test byte[rbp - 640], 8
        push 72
        pop rdi
        push 3
        pop rax
        mov r14d, eax
        mov dword[rbp - 44], eax
        je ktcc_LBB231_157
        jmp ktcc_LBB231_158
ktcc_LBB231_146:
        mov edi, r12d
        xor esi, esi
        call get_tok_str
        mov rdi, r15
        lea rsi, [ktcc_L_str_76]
        mov rdx, rax
        xor eax, eax
        call sprintf
        jmp ktcc_LBB231_249
ktcc_LBB231_147:
        xor r12d, r12d
        mov dword[rbp - 48], 0
        push 2
        jmp ktcc_LBB231_173
ktcc_LBB231_148:
        mov r12b, 1
        mov dword[rbp - 48], 0
        push 4
        jmp ktcc_LBB231_173
ktcc_LBB231_149:
        lea eax, [r12 - 953]
        cmp eax, 88
        ja ktcc_LBB231_376
        mov eax, eax
        lea rcx, [op0_codes]
        movzx r14d, word[rcx + 2*rax]
        cmp r14d, 256
        jb ktcc_LBB231_152
        mov edi, r14d
        shr edi, 8
        call g
ktcc_LBB231_152:
        mov edi, r14d
        call g
        jmp ktcc_LBB231_250
ktcc_LBB231_153:
        mov r15d, eax
ktcc_LBB231_154:
        xor r12d, r12d
        cmp dword[tok], 44
        jne ktcc_LBB231_202
        call next
        mov rdi, rbx
        call asm_int_expr
        mov r12d, eax
        jmp ktcc_LBB231_202
ktcc_LBB231_156:
        mov r14d, dword[rbp - 44]
ktcc_LBB231_157:
        call g
        mov dword[rbp - 44], r14d
ktcc_LBB231_158:
        mov r14d, dword[rbp - 48]
        test r14b, 32
        je ktcc_LBB231_160
        mov edi, 155
        call g
ktcc_LBB231_160:
        mov edi, dword[rbp - 52]
        test edi, edi
        je ktcc_LBB231_162
        call g
ktcc_LBB231_162:
        movzx ecx, word[r15 + 2]
        mov eax, ecx
        and eax, -3
        cmp ax, 105
        sete al
        cmp r13d, 2
        sete dl
        and dl, al
        cmp dl, 1
        jne ktcc_LBB231_164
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
        jmp ktcc_LBB231_262
ktcc_LBB231_164:
        xor edx, edx
        cmp ecx, 205
        mov r8, qword[rbp - 64]
        jne ktcc_LBB231_167
        cmp dword[rbp - 632], 3
        jne ktcc_LBB231_167
        mov eax, 204
        cmp qword[rbp - 624], 0
        je ktcc_LBB231_262
ktcc_LBB231_167:
        mov eax, ecx
        and eax, -2
        cmp ax, 6
        jne ktcc_LBB231_220
        movsx esi, byte[rbp - 636]
        lea eax, [8*rsi]
        cmp esi, 4
        jl ktcc_LBB231_237
        add eax, ecx
        add eax, 3962
        jmp ktcc_LBB231_262
ktcc_LBB231_170:
        mov byte[rbp - 640], 0
        call next
        mov edi, dword[tok]
        cmp edi, 185
        jne ktcc_LBB231_222
        mov rdx, qword[tokc+8]
        jmp ktcc_LBB231_223
ktcc_LBB231_172:
        mov al, 1
        mov dword[rbp - 48], eax
        xor r12d, r12d
        push 1
ktcc_LBB231_173:
        pop r13
        call next
ktcc_LBB231_175:
        mov rdi, rbx
        mov rsi, r15
        call asm_expr_sum
        cmp dword[r14 + 32], 8
        jne ktcc_LBB231_177
        add dword[ind], r13d
        jmp ktcc_LBB231_183
ktcc_LBB231_177:
        test r12b, r12b
        je ktcc_LBB231_179
        mov rdi, r15
        call gen_expr32
        jmp ktcc_LBB231_183
ktcc_LBB231_179:
        cmp qword[rbp - 632], 0
        jne ktcc_LBB231_368
        mov edi, dword[rbp - 640]
        cmp byte[rbp - 48], 0
        je ktcc_LBB231_182
        call g
        jmp ktcc_LBB231_183
ktcc_LBB231_182:
        call gen_le16
ktcc_LBB231_183:
        mov r15d, dword[tok]
        cmp r15d, 44
        jne ktcc_LBB231_251
        call next
        lea r15, [rbp - 640]
        jmp ktcc_LBB231_175
ktcc_LBB231_185:
        call next
        mov rdi, rbx
        call asm_int_expr
        test eax, eax
        js ktcc_LBB231_380
        mov r14d, eax
        xor r12d, r12d
        cmp dword[tok], 44
        push 1
        pop r15
        mov eax, 0
        jne ktcc_LBB231_255
        call next
        mov rdi, rbx
        call asm_int_expr
        test eax, eax
        js ktcc_LBB231_386
        mov r15d, eax
        cmp eax, 8
        push 8
        pop rax
        cmovae r15d, eax
        cmp dword[tok], 44
        jne ktcc_LBB231_254
        call next
        mov rdi, rbx
        call asm_int_expr
        jmp ktcc_LBB231_255
ktcc_LBB231_190:
        call next
        mov rdi, rbx
        call asm_int_expr
        mov r14d, eax
        xorps xmm0, xmm0
        movups dqword[rbp - 640], xmm0
        or dword[rbp - 624], -1
ktcc_LBB231_191:
        call next
        mov eax, dword[tok]
        cmp eax, 421
        je ktcc_LBB231_216
        cmp eax, -1
        je ktcc_LBB231_371
        mov rdi, r15
        call tok_str_add_tok
        jmp ktcc_LBB231_191
ktcc_LBB231_194:
        call next
        mov r15d, dword[tok]
        mov edi, r15d
        call label_find
        mov r14, rax
        test rax, rax
        jne ktcc_LBB231_196
        mov rdi, qword[rbp - 72]
        mov esi, r15d
        xor edx, edx
        call label_push
        mov r14, rax
        mov dword[rax + 24], 3
ktcc_LBB231_196:
        call next
        push 44
        pop rdi
        call skip
        mov edi, dword[tok]
        cmp edi, 37
        je ktcc_LBB231_225
        cmp edi, 64
        je ktcc_LBB231_225
        cmp edi, 185
        jne ktcc_LBB231_226
        mov r15, qword[tokc+8]
        jmp ktcc_LBB231_227
ktcc_LBB231_200:
        call next
        mov rdi, rbx
        call asm_int_expr
        mov r15d, eax
        sub r15d, dword[ind]
        jb ktcc_LBB231_379
        xor r12d, r12d
ktcc_LBB231_202:
        cmp dword[r14 + 32], 8
        mov eax, dword[ind]
        je ktcc_LBB231_204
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
ktcc_LBB231_204:
        add eax, r15d
        mov dword[ind], eax
        jmp ktcc_LBB231_250
ktcc_LBB231_205:
        call next
        mov rax, qword[last_text_section]
        test rax, rax
        je ktcc_LBB231_381
        mov rcx, qword[cur_text_section]
        movsxd rdx, dword[ind]
        mov qword[rcx], rdx
        mov qword[cur_text_section], rax
        mov eax, dword[rax]
        mov dword[ind], eax
        mov qword[last_text_section], rcx
        jmp ktcc_LBB231_250
ktcc_LBB231_207:
        mov byte[rbp - 640], 0
        call next
        mov edi, dword[tok]
        cmp edi, 185
        jne ktcc_LBB231_232
        mov rdx, qword[tokc+8]
        jmp ktcc_LBB231_233
ktcc_LBB231_209:
        call next
        mov r14d, dword[tok]
        mov edi, r14d
        call label_find
        test rax, rax
        je ktcc_LBB231_382
        cmp dword[rbx + 92], 0
        je ktcc_LBB231_212
        mov edi, r14d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_226]
        mov rsi, rax
        xor eax, eax
        call tcc_warning
ktcc_LBB231_212:
        call next
        push 44
        pop rdi
        call skip
ktcc_LBB231_213:
        mov r15d, dword[tok]
        cmp r15d, -1
        je ktcc_LBB231_251
        cmp r15d, 10
        je ktcc_LBB231_251
        call next
        jmp ktcc_LBB231_213
ktcc_LBB231_216:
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
ktcc_LBB231_217:
        test r14d, r14d
        jle ktcc_LBB231_219
        dec r14d
        mov esi, dword[parse_flags]
        and esi, 1
        mov rdi, rbx
        call tcc_assemble_internal
        mov rax, qword[rbp - 640]
        mov qword[macro_ptr], rax
        jmp ktcc_LBB231_217
ktcc_LBB231_219:
        call end_macro
        mov rax, qword[kt_file]
        mov dword[rax + 32], r12d
        mov qword[macro_ptr], r13
        mov dword[tok], r15d
        movaps xmm0, dqword[rbp - 112]
        movaps xmm1, dqword[rbp - 96]
        movaps dqword[tokc], xmm0
        movaps dqword[tokc+16], xmm1
        jmp ktcc_LBB231_251
ktcc_LBB231_220:
        cmp cx, 5
        ja ktcc_LBB231_238
        lea eax, [r12 - 521]
        cdq
        push 5
        jmp ktcc_LBB231_240
ktcc_LBB231_222:
        xor esi, esi
        call get_tok_str
        mov rdx, rax
ktcc_LBB231_223:
        mov rdi, r15
        mov esi, 512
        call pstrcat
        cmp dword[rbx + 92], 0
        je ktcc_LBB231_236
        lea rdi, [ktcc_L_str_223]
        jmp ktcc_LBB231_235
ktcc_LBB231_225:
        call next
        mov edi, dword[tok]
ktcc_LBB231_226:
        xor esi, esi
        call get_tok_str
        mov r15, rax
ktcc_LBB231_227:
        mov rdi, r15
        lea rsi, [ktcc_L_str_227]
        call strcmp
        test eax, eax
        je ktcc_LBB231_231
        mov rdi, r15
        lea rsi, [ktcc_L_str_228]
        call strcmp
        test eax, eax
        je ktcc_LBB231_231
        cmp dword[rbx + 92], 0
        je ktcc_LBB231_236
        mov edi, dword[r14]
        xor esi, esi
        call get_tok_str
        mov edx, dword[r14 + 24]
        lea rdi, [ktcc_L_str_229]
        mov rsi, rax
        mov rcx, r15
        xor eax, eax
        call tcc_warning
        jmp ktcc_LBB231_236
ktcc_LBB231_231:
        mov eax, dword[r14 + 24]
        and eax, -16
        or eax, 6
        mov dword[r14 + 24], eax
        jmp ktcc_LBB231_236
ktcc_LBB231_232:
        xor esi, esi
        call get_tok_str
        mov rdx, rax
ktcc_LBB231_233:
        mov rdi, r15
        mov esi, 256
        call pstrcat
        cmp dword[rbx + 92], 0
        je ktcc_LBB231_236
        lea rdi, [ktcc_L_str_224]
ktcc_LBB231_235:
        mov rsi, r15
        xor eax, eax
        call tcc_warning
ktcc_LBB231_236:
        call next
        jmp ktcc_LBB231_250
ktcc_LBB231_237:
        or eax, ecx
        jmp ktcc_LBB231_262
ktcc_LBB231_238:
        mov eax, r14d
        and eax, 2064
        cmp ax, 2048
        jne ktcc_LBB231_261
        mov eax, r12d
        sub eax, r8d
        cdq
        push 6
ktcc_LBB231_240:
        pop rsi
        idiv esi
        lea eax, [rcx + 8*rax]
        mov edx, r13d
        jmp ktcc_LBB231_262
ktcc_LBB231_242:
        call next
        cmp dword[tok], 185
        jne ktcc_LBB231_363
        call next
        cmp dword[tok], 44
        jne ktcc_LBB231_248
        call next
        mov eax, dword[tok]
        cmp eax, 64
        je ktcc_LBB231_246
        cmp eax, 37
        jne ktcc_LBB231_247
ktcc_LBB231_246:
        call next
ktcc_LBB231_247:
        call next
ktcc_LBB231_248:
        mov rax, qword[cur_text_section]
        mov qword[last_text_section], rax
ktcc_LBB231_249:
        mov rdi, rbx
        mov rsi, r15
        call use_section
ktcc_LBB231_250:
        mov r15d, dword[tok]
ktcc_LBB231_251:
        cmp r15d, 10
        je ktcc_LBB231_253
        cmp r15d, 59
        jne ktcc_LBB231_367
ktcc_LBB231_253:
        and byte[parse_flags], -5
        call next
        jmp ktcc_LBB231_1
ktcc_LBB231_254:
        xor eax, eax
ktcc_LBB231_255:
        mov byte[rbp - 640], al
        mov byte[rbp - 639], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rbp - 638], cl
        shr eax, 24
        mov byte[rbp - 637], al
        and dword[rbp - 636], 0
        mov r15d, r15d
ktcc_LBB231_256:
        cmp r12d, r14d
        je ktcc_LBB231_250
        xor r13d, r13d
ktcc_LBB231_258:
        cmp r15, r13
        je ktcc_LBB231_260
        movzx edi, byte[rbp + r13 - 640]
        call g
        inc r13
        jmp ktcc_LBB231_258
ktcc_LBB231_260:
        inc r12d
        jmp ktcc_LBB231_256
ktcc_LBB231_261:
        mov edx, r13d
        mov eax, ecx
ktcc_LBB231_262:
        mov r13d, edx
        test r14b, 8
        jne ktcc_LBB231_264
        mov esi, dword[rbp - 44]
        jmp ktcc_LBB231_269
ktcc_LBB231_264:
        lea rdx, [rbp - 660]
        xor esi, esi
ktcc_LBB231_265:
        cmp r13, rsi
        je ktcc_LBB231_268
        movzx edi, word[rbp + 4*rsi - 112]
        inc rsi
        add rdx, 24
        test di, 1039
        je ktcc_LBB231_265
        movsx edx, byte[rdx]
        add eax, edx
ktcc_LBB231_268:
        lea edx, [rax + 7]
        cmp ecx, 176
        cmovne edx, eax
        mov esi, dword[rbp - 44]
        test esi, esi
        cmovle edx, eax
        mov eax, edx
ktcc_LBB231_269:
        mov ecx, r14d
        and ecx, 2
        shr ecx, 1
        test esi, esi
        setg dl
        and dl, cl
        movzx edi, dl
        add edi, eax
        test r14b, 64
        je ktcc_LBB231_271
        mov eax, r12d
        sub eax, r8d
        cdqe
        lea rcx, [test_bits]
        movzx eax, byte[rax + rcx]
        add edi, eax
ktcc_LBB231_271:
        mov al, 1
        mov dword[rbp - 52], eax
        bt r14d, 10
        jae ktcc_LBB231_280
        mov rax, qword[rbp - 624]
        test rax, rax
        je ktcc_LBB231_276
        mov rcx, qword[cur_text_section]
        movsxd rcx, dword[rcx + 28]
        cmp qword[rax + 8], rcx
        jne ktcc_LBB231_276
        mov ecx, dword[rbp - 632]
        add ecx, dword[rax + 40]
        sub ecx, dword[ind]
        lea eax, [rcx + 126]
        cmp eax, 255
        ja ktcc_LBB231_276
        add ecx, -2
        mov dword[rbp - 632], ecx
        mov dword[rbp - 52], 0
        jmp ktcc_LBB231_280
ktcc_LBB231_276:
        test r14b, 1
        je ktcc_LBB231_374
        mov al, 1
        mov dword[rbp - 52], eax
        cmp edi, 235
        jne ktcc_LBB231_279
        mov r15, r8
        mov edi, 233
        jmp ktcc_LBB231_282
ktcc_LBB231_279:
        add edi, 3856
ktcc_LBB231_280:
        mov r15, r8
        cmp edi, 256
        jb ktcc_LBB231_282
        mov r14d, edi
        sar edi, 8
        call g
        mov edi, r14d
        mov r14d, dword[rbp - 48]
ktcc_LBB231_282:
        call g
        test r14b, r14b
        js ktcc_LBB231_286
        bt r14d, 9
        jb ktcc_LBB231_287
        bt r14d, 11
        jb ktcc_LBB231_288
        mov eax, r14d
        shr eax, 13
        jmp ktcc_LBB231_291
ktcc_LBB231_286:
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
        jmp ktcc_LBB231_291
ktcc_LBB231_287:
        sub r12d, r15d
        mov eax, r12d
        cdq
        push 5
        jmp ktcc_LBB231_289
ktcc_LBB231_288:
        sub r12d, r15d
        mov eax, r12d
        cdq
        push 6
ktcc_LBB231_289:
        pop rcx
        idiv ecx
ktcc_LBB231_291:
        test r14b, 16
        mov r14d, dword[rbp - 44]
        je ktcc_LBB231_327
        xor ecx, ecx
ktcc_LBB231_293:
        cmp r13, rcx
        je ktcc_LBB231_296
        test byte[rbp + 4*rcx - 109], 64
        jne ktcc_LBB231_301
        inc rcx
        jmp ktcc_LBB231_293
ktcc_LBB231_296:
        xor ecx, ecx
ktcc_LBB231_297:
        cmp r13d, ecx
        je ktcc_LBB231_300
        test dword[rbp + 4*rcx - 112], 2097215
        jne ktcc_LBB231_301
        inc rcx
        jmp ktcc_LBB231_297
ktcc_LBB231_300:
        mov ecx, r13d
ktcc_LBB231_301:
        mov ecx, ecx
        lea rdx, [rbp - 636]
        xor esi, esi
ktcc_LBB231_302:
        cmp r13, rsi
        je ktcc_LBB231_307
        cmp rcx, rsi
        je ktcc_LBB231_305
        movzx edi, word[rbp + 4*rsi - 112]
        test di, 1023
        jne ktcc_LBB231_306
ktcc_LBB231_305:
        inc rsi
        add rdx, 24
        jmp ktcc_LBB231_302
ktcc_LBB231_306:
        movsx eax, byte[rdx]
ktcc_LBB231_307:
        movsxd rcx, ecx
        imul rcx, rcx, 24
        lea r15, [rcx + rbp]
        add r15, -640
        test byte[r15], 63
        je ktcc_LBB231_309
        movsx ecx, byte[r15 + 4]
        lea edi, [rcx + 8*rax]
        add edi, 192
        jmp ktcc_LBB231_324
ktcc_LBB231_309:
        movsx edi, byte[r15 + 4]
        cmp edi, -1
        je ktcc_LBB231_313
        mov ecx, dword[r15 + 8]
        test ecx, ecx
        je ktcc_LBB231_315
        movsx edx, cl
        cmp edx, ecx
        jne ktcc_LBB231_317
        mov rdx, qword[r15 + 16]
        jmp ktcc_LBB231_316
ktcc_LBB231_313:
        xor r8d, r8d
        cmp byte[r15 + 5], -1
        mov esi, 0
        mov ecx, 0
        push 5
        pop rdx
        mov r9d, edx
        jne ktcc_LBB231_320
        lea edi, [8*rax + 5]
        call g
        jmp ktcc_LBB231_326
ktcc_LBB231_315:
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
        je ktcc_LBB231_320
ktcc_LBB231_316:
        test rdx, rdx
        je ktcc_LBB231_318
ktcc_LBB231_317:
        mov ecx, 128
        mov sil, 1
        xor r8d, r8d
        jmp ktcc_LBB231_319
ktcc_LBB231_318:
        mov r8b, 1
        xor esi, esi
        push 64
        pop rcx
ktcc_LBB231_319:
        mov r9d, edi
ktcc_LBB231_320:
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
        jne ktcc_LBB231_322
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
ktcc_LBB231_322:
        cmp byte[rbp - 64], 0
        mov r14d, dword[rbp - 44]
        je ktcc_LBB231_325
        mov edi, dword[r15 + 8]
ktcc_LBB231_324:
        call g
ktcc_LBB231_327:
        test r14d, r14d
        mov r12d, 8192
        mov eax, 2048
        cmove r12d, eax
        lea r15, [rbp - 632]
        xor r14d, r14d
ktcc_LBB231_328:
        cmp r13, r14
        je ktcc_LBB231_250
        mov ecx, dword[rbp + 4*r14 - 112]
        test ecx, 1112064
        je ktcc_LBB231_333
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
        je ktcc_LBB231_338
        cmp qword[r15 + 8], 0
        jne ktcc_LBB231_364
ktcc_LBB231_332:
        mov edi, dword[r15]
        jmp ktcc_LBB231_336
ktcc_LBB231_333:
        test word[rbp - 48], 1025
        je ktcc_LBB231_337
        and ecx, 12
        je ktcc_LBB231_337
        movsx edi, byte[r15 - 4]
        add edi, 224
ktcc_LBB231_336:
        call g
ktcc_LBB231_337:
        inc r14
        add r15, 24
        jmp ktcc_LBB231_328
ktcc_LBB231_338:
        bt eax, 13
        jb ktcc_LBB231_344
        test word[rbp - 48], 1025
        je ktcc_LBB231_346
        cmp byte[rbp - 52], 0
        je ktcc_LBB231_332
        mov rsi, qword[r15 + 8]
        test rsi, rsi
        je ktcc_LBB231_353
        mov rax, qword[cur_text_section]
        movsxd rax, dword[rax + 28]
        cmp qword[rsi + 8], rax
        jne ktcc_LBB231_351
        mov edi, dword[r15]
        add edi, dword[rsi + 40]
        sub edi, dword[ind]
        add edi, -4
        call gen_le32
        jmp ktcc_LBB231_337
ktcc_LBB231_344:
        cmp qword[r15 + 8], 0
        jne ktcc_LBB231_364
        mov edi, dword[r15]
        call gen_le16
        jmp ktcc_LBB231_337
ktcc_LBB231_346:
        test ax, ax
        js ktcc_LBB231_348
        mov rdi, r15
        call gen_expr32
        jmp ktcc_LBB231_337
ktcc_LBB231_348:
        mov rsi, qword[r15 + 8]
        mov edi, dword[r15]
        test rsi, rsi
        je ktcc_LBB231_350
        mov qword[rbp - 64], rdi
        mov rdi, qword[cur_text_section]
        movsxd rdx, dword[ind]
        push 1
        pop rcx
        call greloc
        mov rdi, qword[rbp - 64]
ktcc_LBB231_350:
        call gen_le64
        jmp ktcc_LBB231_337
ktcc_LBB231_351:
        cmp dword[rsi + 24], 3
        jne ktcc_LBB231_353
        mov dword[rsi + 24], 6
        and qword[rsi + 32], 0
ktcc_LBB231_353:
        mov edx, dword[r15]
        mov edi, 512
        call gen_addrpc32
        jmp ktcc_LBB231_337
ktcc_LBB231_325:
        cmp byte[rbp - 80], -1
        setne al
        mov ecx, dword[rbp - 76]
        xor cl, 1
        test al, cl
        jne ktcc_LBB231_327
ktcc_LBB231_326:
        add r15, 8
        mov rdi, r15
        call gen_expr32
        jmp ktcc_LBB231_327
ktcc_LBB231_354:
        mov r14, qword[rbx + 3072]
        push 1
        pop r15
        mov r12d, -256
ktcc_LBB231_355:
        test r14, r14
        je ktcc_LBB231_361
        mov rax, qword[r14 + 8]
        mov r13, qword[r14 + 48]
        test rax, rax
        je ktcc_LBB231_360
        mov rsi, r15
        cmp rax, 65521
        je ktcc_LBB231_359
        mov rcx, qword[rbx + 2976]
        mov rsi, qword[rcx + 8*rax]
ktcc_LBB231_359:
        mov rdx, qword[r14 + 40]
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        call put_extern_sym2
ktcc_LBB231_360:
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
        jmp ktcc_LBB231_355
ktcc_LBB231_361:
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
ktcc_LBB231_362:
        lea rdi, [ktcc_L_str_213]
        call expect
ktcc_LBB231_363:
        lea rdi, [ktcc_L_str_211]
        call expect
ktcc_LBB231_364:
        lea rdi, [ktcc_L_str_246]
        jmp ktcc_LBB231_372
ktcc_LBB231_365:
        lea rdi, [ktcc_L_str_239]
        jmp ktcc_LBB231_372
ktcc_LBB231_366:
        lea rdi, [ktcc_L_str_216]
        jmp ktcc_LBB231_372
ktcc_LBB231_367:
        lea rdi, [ktcc_L_str_214]
        call expect
ktcc_LBB231_368:
        lea rdi, [ktcc_L_str_217]
        call expect
ktcc_LBB231_369:
        lea rdi, [ktcc_L_str_241]
        jmp ktcc_LBB231_372
ktcc_LBB231_370:
        lea rdi, [ktcc_L_str_240]
        jmp ktcc_LBB231_372
ktcc_LBB231_371:
        lea rdi, [ktcc_L_str_220]
ktcc_LBB231_372:
        xor eax, eax
        call tcc_error
ktcc_LBB231_373:
        lea rdi, [ktcc_L_str_183]
        jmp ktcc_LBB231_372
ktcc_LBB231_374:
        lea rdi, [ktcc_L_str_245]
        jmp ktcc_LBB231_372
ktcc_LBB231_375:
        lea rdi, [ktcc_L_str_244]
        jmp ktcc_LBB231_372
ktcc_LBB231_376:
        mov edi, r12d
        xor esi, esi
        call get_tok_str
        cmp r12d, 1165
        ja ktcc_LBB231_384
        lea rdi, [ktcc_L_str_242]
        jmp ktcc_LBB231_385
ktcc_LBB231_378:
        lea rdi, [ktcc_L_str_215]
        jmp ktcc_LBB231_372
ktcc_LBB231_379:
        lea rdi, [ktcc_L_str_221]
        jmp ktcc_LBB231_372
ktcc_LBB231_380:
        lea rdi, [ktcc_L_str_218]
        jmp ktcc_LBB231_372
ktcc_LBB231_381:
        lea rdi, [ktcc_L_str_230]
        jmp ktcc_LBB231_372
ktcc_LBB231_382:
        mov edi, r14d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_225]
        jmp ktcc_LBB231_385
ktcc_LBB231_383:
        mov edi, r12d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_231]
        jmp ktcc_LBB231_385
ktcc_LBB231_384:
        lea rdi, [ktcc_L_str_243]
ktcc_LBB231_385:
        mov rsi, rax
        xor eax, eax
        call tcc_error
ktcc_LBB231_386:
        lea rdi, [ktcc_L_str_219]
        jmp ktcc_LBB231_372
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
        lea rdx, [ktcc_L_str_237]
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
        jne ktcc_LBB234_2
        mov eax, dword[rbp - 24]
        add rsp, 24
        pop rbx
        pop rbp
        ret
ktcc_LBB234_2:
        lea rdi, [ktcc_L_str_217]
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
        je ktcc_LBB235_3
        cmp qword[rax + 8], 0
        je ktcc_LBB235_4
        test r13d, r13d
        je ktcc_LBB235_5
ktcc_LBB235_3:
        add r12, 3072
        mov rdi, r12
        mov esi, r15d
        xor edx, edx
        call label_push
        mov dword[rax + 24], 259
ktcc_LBB235_4:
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
ktcc_LBB235_5:
        mov edi, r15d
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_238]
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
        je ktcc_LBB236_2
        mov rdi, qword[cur_text_section]
        movsxd rdx, dword[ind]
        push 10
        pop rcx
        call greloc
ktcc_LBB236_2:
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
ktcc_LBB239_1:
        mov r12d, dword[tok]
        cmp r12d, 45
        je ktcc_LBB239_3
        cmp r12d, 43
        jne ktcc_LBB239_15
ktcc_LBB239_3:
        call next
        mov rdi, r14
        mov rsi, r15
        call asm_expr_logic
        cmp r12d, 43
        jne ktcc_LBB239_7
        mov rcx, qword[rbx + 8]
        test rcx, rcx
        setne dl
        mov rax, qword[rbp - 40]
        test rax, rax
        setne sil
        test dl, sil
        jne ktcc_LBB239_14
        test rax, rax
        setne dl
        mov esi, dword[rbp - 48]
        add dword[rbx], esi
        test rcx, rcx
        sete cl
        test cl, dl
        je ktcc_LBB239_1
        jmp ktcc_LBB239_6
ktcc_LBB239_7:
        mov eax, dword[rbx]
        sub eax, dword[rbp - 48]
        mov dword[rbx], eax
        mov rdx, qword[rbx + 8]
        mov rcx, qword[rbp - 40]
        test rcx, rcx
        je ktcc_LBB239_1
        test rdx, rdx
        je ktcc_LBB239_14
        cmp rdx, rcx
        je ktcc_LBB239_10
        mov rsi, qword[rdx + 8]
        test rsi, rsi
        je ktcc_LBB239_14
        cmp rsi, qword[rcx + 8]
        jne ktcc_LBB239_14
        mov edx, dword[rdx + 40]
        sub edx, dword[rcx + 40]
        add eax, edx
        mov dword[rbx], eax
ktcc_LBB239_10:
        xor eax, eax
ktcc_LBB239_6:
        mov qword[rbx + 8], rax
        jmp ktcc_LBB239_1
ktcc_LBB239_15:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB239_14:
        lea rdi, [ktcc_L_str_232]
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
ktcc_LBB240_1:
        mov r12d, dword[tok]
        cmp r12d, 38
        je ktcc_LBB240_4
        cmp r12d, 124
        je ktcc_LBB240_4
        cmp r12d, 94
        jne ktcc_LBB240_11
ktcc_LBB240_4:
        call next
        mov rdi, r14
        mov rsi, r15
        call asm_expr_prod
        mov rax, qword[rbp - 40]
        or rax, qword[rbx + 8]
        jne ktcc_LBB240_12
        mov ecx, dword[rbp - 48]
        mov eax, dword[rbx]
        cmp r12d, 124
        je ktcc_LBB240_8
        cmp r12d, 38
        jne ktcc_LBB240_9
        and eax, ecx
        jmp ktcc_LBB240_10
ktcc_LBB240_8:
        or eax, ecx
        jmp ktcc_LBB240_10
ktcc_LBB240_9:
        xor eax, ecx
ktcc_LBB240_10:
        mov dword[rbx], eax
        jmp ktcc_LBB240_1
ktcc_LBB240_11:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB240_12:
        lea rdi, [ktcc_L_str_232]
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
ktcc_LBB241_1:
        mov r13d, dword[tok]
        cmp r13, 47
        ja ktcc_LBB241_17
        bt r12, r13
        jae ktcc_LBB241_17
        call next
        mov rdi, r14
        mov rsi, r15
        call asm_expr_unary
        mov rax, qword[rbp - 48]
        or rax, qword[rbx + 8]
        jne ktcc_LBB241_18
        mov ecx, dword[rbp - 56]
        cmp r13d, 1
        je ktcc_LBB241_13
        cmp r13d, 37
        je ktcc_LBB241_9
        cmp r13d, 47
        je ktcc_LBB241_11
        cmp r13d, 42
        jne ktcc_LBB241_14
        imul ecx, dword[rbx]
        jmp ktcc_LBB241_16
ktcc_LBB241_9:
        test ecx, ecx
        je ktcc_LBB241_20
        mov eax, dword[rbx]
        xor edx, edx
        div ecx
        mov ecx, edx
        jmp ktcc_LBB241_16
ktcc_LBB241_11:
        test ecx, ecx
        je ktcc_LBB241_20
        mov eax, dword[rbx]
        xor edx, edx
        div ecx
        jmp ktcc_LBB241_15
ktcc_LBB241_13:
        mov eax, dword[rbx]
        shl eax, cl
        jmp ktcc_LBB241_15
ktcc_LBB241_14:
        mov eax, dword[rbx]
        shr eax, cl
ktcc_LBB241_15:
        mov ecx, eax
ktcc_LBB241_16:
        mov dword[rbx], ecx
        jmp ktcc_LBB241_1
ktcc_LBB241_17:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB241_18:
        lea rdi, [ktcc_L_str_232]
        jmp ktcc_LBB241_19
ktcc_LBB241_20:
        lea rdi, [ktcc_L_str_233]
ktcc_LBB241_19:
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
        jb ktcc_LBB242_18
        mov r14, rdi
        cmp r15d, 40
        je ktcc_LBB242_28
        cmp r15d, 43
        je ktcc_LBB242_27
        cmp r15d, 45
        je ktcc_LBB242_15
        cmp r15d, 46
        je ktcc_LBB242_19
        cmp r15d, 126
        je ktcc_LBB242_15
        cmp r15d, 190
        jne ktcc_LBB242_20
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
        je ktcc_LBB242_31
        cmp ecx, 102
        je ktcc_LBB242_10
        cmp ecx, 98
        jne ktcc_LBB242_40
ktcc_LBB242_10:
        mov qword[rbp - 48], rax
        mov rdi, rax
        call asm_get_local_label_name
        mov r13d, eax
        mov edi, eax
        call label_find
        mov r15, rax
        cmp byte[r12], 98
        jne ktcc_LBB242_32
        test r15, r15
        je ktcc_LBB242_14
        xor r12d, r12d
        cmp qword[r15 + 8], 0
        jne ktcc_LBB242_36
        mov r15, qword[r15 + 56]
        test r15, r15
        jne ktcc_LBB242_36
ktcc_LBB242_14:
        lea rdi, [ktcc_L_str_234]
        mov rsi, qword[rbp - 48]
        xor eax, eax
        call tcc_error
ktcc_LBB242_15:
        call next
        mov rdi, r14
        mov rsi, rbx
        call asm_expr_unary
        cmp qword[rbx + 8], 0
        jne ktcc_LBB242_38
        mov eax, dword[rbx]
        cmp r15d, 45
        jne ktcc_LBB242_29
        neg eax
        jmp ktcc_LBB242_30
ktcc_LBB242_18:
        mov eax, dword[tokc]
        mov dword[rbx], eax
        and qword[rbx + 8], 0
        jmp ktcc_LBB242_26
ktcc_LBB242_19:
        and dword[rbx], 0
        lea rax, [sym_dot]
        mov qword[rbx + 8], rax
        mov dword[sym_dot+24], 259
        mov rax, qword[cur_text_section]
        movsxd rax, dword[rax + 28]
        mov qword[sym_dot+8], rax
        movsxd rax, dword[ind]
        mov qword[sym_dot+40], rax
        jmp ktcc_LBB242_26
ktcc_LBB242_20:
        cmp r15d, 256
        jl ktcc_LBB242_39
        mov edi, r15d
        call label_find
        test rax, rax
        jne ktcc_LBB242_23
        add r14, 3072
        mov rdi, r14
        mov esi, r15d
        xor edx, edx
        call label_push
        mov dword[rax + 24], 3
ktcc_LBB242_23:
        xor ecx, ecx
        cmp qword[rax + 8], 65521
        jne ktcc_LBB242_25
        mov ecx, dword[rax + 40]
        xor eax, eax
ktcc_LBB242_25:
        mov dword[rbx], ecx
        mov qword[rbx + 8], rax
ktcc_LBB242_26:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp next
ktcc_LBB242_27:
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
ktcc_LBB242_28:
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
ktcc_LBB242_29:
        not eax
ktcc_LBB242_30:
        mov dword[rbx], eax
        jmp ktcc_LBB242_37
ktcc_LBB242_31:
        mov r12d, eax
        jmp ktcc_LBB242_36
ktcc_LBB242_32:
        test r15, r15
        je ktcc_LBB242_34
        cmp qword[r15 + 8], 0
        je ktcc_LBB242_35
ktcc_LBB242_34:
        add r14, 3072
        xor r12d, r12d
        mov rdi, r14
        mov esi, r13d
        xor edx, edx
        call label_push
        mov r15, rax
        mov dword[rax + 24], 259
        jmp ktcc_LBB242_36
ktcc_LBB242_35:
        xor r12d, r12d
ktcc_LBB242_36:
        mov dword[rbx], r12d
        mov qword[rbx + 8], r15
        call next
ktcc_LBB242_37:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB242_38:
        lea rdi, [ktcc_L_str_232]
ktcc_LBB242_41:
        xor eax, eax
        call tcc_error
ktcc_LBB242_39:
        lea rsi, [tokc]
        mov edi, r15d
        call get_tok_str
        lea rdi, [ktcc_L_str_236]
        mov rsi, rax
        xor eax, eax
        call tcc_error
ktcc_LBB242_40:
        lea rdi, [ktcc_L_str_235]
        jmp ktcc_LBB242_41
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
        jne ktcc_LBB243_2
        call next
        mov r12d, 2097152
        mov eax, dword[tok]
ktcc_LBB243_2:
        cmp eax, 36
        je ktcc_LBB243_28
        cmp eax, 37
        jne ktcc_LBB243_30
        call next
        mov eax, dword[tok]
        lea edx, [rax - 429]
        cmp edx, 71
        ja ktcc_LBB243_13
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
        je ktcc_LBB243_6
        cmp ax, 2
        je ktcc_LBB243_11
        cmp eax, 1
        jne ktcc_LBB243_18
        cmp cl, 1
        jne ktcc_LBB243_18
        mov dword[rbx], 262145
        jmp ktcc_LBB243_18
ktcc_LBB243_28:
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
        jne ktcc_LBB243_55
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
        jmp ktcc_LBB243_55
ktcc_LBB243_30:
        mov dword[rbx], 1073741824
        or word[rbx + 4], -1
        mov byte[rbx + 6], 0
        cmp dword[tok], 40
        jne ktcc_LBB243_31
        call next
        cmp dword[tok], 37
        jne ktcc_LBB243_34
        push 40
        pop rdi
        call unget_tok
        and dword[rbx + 8], 0
        xor eax, eax
        jmp ktcc_LBB243_36
ktcc_LBB243_13:
        lea ecx, [rax - 501]
        cmp ecx, 7
        ja ktcc_LBB243_15
        mov dword[rbx], 256
        mov al, byte[tok]
        add al, 11
        jmp ktcc_LBB243_17
ktcc_LBB243_31:
        lea r15, [rbp - 48]
        mov rdi, r14
        mov rsi, r15
        call asm_expr_sum
        mov eax, dword[r15]
        mov dword[rbx + 8], eax
        mov rax, qword[r15 + 8]
        jmp ktcc_LBB243_36
ktcc_LBB243_15:
        lea ecx, [rax - 509]
        cmp ecx, 5
        ja ktcc_LBB243_19
        mov dword[rbx], 512
        mov al, byte[tok]
        add al, 3
ktcc_LBB243_17:
        mov byte[rbx + 4], al
        jmp ktcc_LBB243_18
ktcc_LBB243_34:
        lea rsi, [rbp - 48]
        mov rdi, r14
        call asm_expr_sum
        cmp dword[tok], 41
        jne ktcc_LBB243_56
        call next
        mov eax, dword[rbp - 48]
        mov dword[rbx + 8], eax
        mov rax, qword[rbp - 40]
ktcc_LBB243_36:
        mov qword[rbx + 16], rax
        cmp dword[tok], 40
        jne ktcc_LBB243_52
        call next
        cmp dword[tok], 44
        je ktcc_LBB243_39
        call asm_parse_reg
        mov byte[rbx + 4], al
        cmp dword[tok], 44
        jne ktcc_LBB243_51
ktcc_LBB243_39:
        call next
        cmp dword[tok], 44
        je ktcc_LBB243_41
        call asm_parse_reg
        mov byte[rbx + 5], al
        cmp dword[tok], 44
        jne ktcc_LBB243_51
ktcc_LBB243_41:
        call next
        mov rdi, r14
        call asm_int_expr
        cmp eax, 1
        je ktcc_LBB243_42
        cmp eax, 8
        je ktcc_LBB243_47
        cmp eax, 4
        je ktcc_LBB243_49
        cmp eax, 2
        jne ktcc_LBB243_48
        mov al, 1
        jmp ktcc_LBB243_50
ktcc_LBB243_6:
        or eax, 65536
        mov dword[rbx], eax
        jmp ktcc_LBB243_18
ktcc_LBB243_19:
        cmp eax, 515
        jne ktcc_LBB243_27
        mov dword[rbx], 1024
        mov byte[rbx + 4], 0
        call next
        cmp dword[tok], 40
        jne ktcc_LBB243_25
        call next
        cmp dword[tok], 190
        jne ktcc_LBB243_27
        mov rcx, qword[tokc+8]
        movsx eax, byte[rcx]
        add eax, -48
        cmp eax, 7
        ja ktcc_LBB243_27
        cmp byte[rcx + 1], 0
        jne ktcc_LBB243_27
        mov byte[rbx + 4], al
        call next
        push 41
        pop rdi
        call skip
ktcc_LBB243_25:
        cmp byte[rbx + 4], 0
        jne ktcc_LBB243_55
        or byte[rbx + 2], 2
        jmp ktcc_LBB243_55
ktcc_LBB243_11:
        cmp cl, 2
        jne ktcc_LBB243_18
        mov dword[rbx], 524290
ktcc_LBB243_18:
        call next
        jmp ktcc_LBB243_55
ktcc_LBB243_49:
        mov al, 2
        jmp ktcc_LBB243_50
ktcc_LBB243_42:
        xor eax, eax
        jmp ktcc_LBB243_50
ktcc_LBB243_47:
        mov al, 3
ktcc_LBB243_50:
        mov byte[rbx + 6], al
ktcc_LBB243_51:
        push 41
        pop rdi
        call skip
ktcc_LBB243_52:
        cmp byte[rbx + 4], -1
        jne ktcc_LBB243_55
        cmp byte[rbx + 5], -1
        jne ktcc_LBB243_55
        or byte[rbx + 2], 16
ktcc_LBB243_55:
        or dword[rbx], r12d
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB243_27:
        lea rdi, [ktcc_L_str_247]
        xor eax, eax
        call tcc_error
ktcc_LBB243_56:
        lea rdi, [ktcc_L_str_78]
        call expect
ktcc_LBB243_48:
        lea rdi, [ktcc_L_str_249]
        call expect
asm_parse_reg:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp dword[tok], 37
        jne ktcc_LBB244_4
        call next
        mov eax, dword[tok]
        lea ebx, [rax - 445]
        cmp ebx, 8
        jb ktcc_LBB244_3
        add eax, -453
        mov ebx, eax
        cmp eax, 8
        jae ktcc_LBB244_4
ktcc_LBB244_3:
        call next
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ktcc_LBB244_4:
        lea rdi, [ktcc_L_str_248]
        call expect
check_vstack:
        mov rcx, qword[pvtop]
        mov rax, qword[vtop]
        cmp rcx, rax
        jne ktcc_LBB245_2
        ret
ktcc_LBB245_2:
        push rbp
        mov rbp, rsp
        sub rax, rcx
        push 80
        pop rcx
        cqo
        idiv rcx
        lea rdi, [ktcc_L_str_254]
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
        je ktcc_LBB248_2
        push 8
        pop rax
        mov dword[r15], eax
        mov dword[r13], eax
        mov dword[r14], 1
        mov r15d, dword[r12]
ktcc_LBB248_13:
        push 2
        jmp ktcc_LBB248_4
ktcc_LBB248_2:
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
        jle ktcc_LBB248_8
        push 1
ktcc_LBB248_4:
        pop rax
ktcc_LBB248_5:
        test rbx, rbx
        je ktcc_LBB248_7
        and qword[rbx + 8], 0
        mov dword[rbx], r15d
ktcc_LBB248_7:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB248_8:
        mov r13, rax
        mov rdi, r12
        call classify_x86_64_inner
        cmp eax, 4
        je ktcc_LBB248_16
        cmp eax, 3
        je ktcc_LBB248_14
        cmp eax, 2
        jne ktcc_LBB248_5
        cmp r13d, 9
        jl ktcc_LBB248_19
        mov dword[r14], 2
        push 14
        pop r15
        jmp ktcc_LBB248_13
ktcc_LBB248_14:
        cmp r13d, 9
        jl ktcc_LBB248_17
        mov dword[r14], 2
        push 15
        pop r15
        jmp ktcc_LBB248_18
ktcc_LBB248_16:
        mov dword[r14], 1
        push 10
        pop r15
        push 4
        jmp ktcc_LBB248_4
ktcc_LBB248_17:
        mov dword[r14], 1
        xor r15d, r15d
        cmp r13d, 5
        setge r15b
        or r15d, 8
ktcc_LBB248_18:
        push 3
        jmp ktcc_LBB248_4
ktcc_LBB248_19:
        mov dword[r14], 1
        xor eax, eax
        cmp r13d, 5
        push 12
        pop r15
        cmovl r15d, eax
        jmp ktcc_LBB248_13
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
        jb ktcc_LBB251_8
        lea ecx, [rax - 4]
        cmp ecx, 3
        jb ktcc_LBB251_8
        lea ecx, [rax - 8]
        cmp ecx, 2
        jb ktcc_LBB251_11
        lea ecx, [rax - 11]
        cmp ecx, 2
        jb ktcc_LBB251_8
        cmp eax, 3
        je ktcc_LBB251_22
        cmp eax, 7
        je ktcc_LBB251_12
        cmp eax, 10
        jne ktcc_LBB251_23
        push 4
        jmp ktcc_LBB251_9
ktcc_LBB251_8:
        push 2
ktcc_LBB251_9:
        pop rbx
ktcc_LBB251_10:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB251_11:
        push 3
        jmp ktcc_LBB251_9
ktcc_LBB251_12:
        mov r14, qword[rdi + 8]
        xor ecx, ecx
        push 1
        pop r15
        push 2
        pop r12
ktcc_LBB251_13:
        mov ebx, ecx
ktcc_LBB251_14:
        mov r14, qword[r14 + 40]
        test r14, r14
        je ktcc_LBB251_10
        lea rdi, [r14 + 24]
        call classify_x86_64_inner
        cmp ebx, eax
        je ktcc_LBB251_14
        test ebx, ebx
        je ktcc_LBB251_21
        test eax, eax
        je ktcc_LBB251_14
        cmp ebx, 1
        sete cl
        cmp eax, 1
        sete dl
        or dl, cl
        mov ecx, r15d
        jne ktcc_LBB251_13
        cmp ebx, 2
        sete cl
        cmp eax, 2
        sete dl
        or dl, cl
        mov ecx, r12d
        jne ktcc_LBB251_13
        xor ecx, ecx
        cmp eax, 4
        setne cl
        cmp ebx, 4
        lea ecx, [rcx + rcx + 1]
        cmove ecx, r15d
        jmp ktcc_LBB251_13
ktcc_LBB251_21:
        mov ecx, eax
        jmp ktcc_LBB251_13
ktcc_LBB251_22:
        xor ebx, ebx
        jmp ktcc_LBB251_10
ktcc_LBB251_23:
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
        jb ktcc_LBB252_18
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
        je ktcc_LBB252_18
        mov r14d, eax
        mov r11, qword[rdi + 8]
        cdqe
        imul rsi, rax, 24
        lea rax, [r11 + rsi]
        movzx r15d, word[r11 + rsi + 6]
        test r15w, r15w
        je ktcc_LBB252_3
        movzx esi, byte[rax + 5]
        mov r11d, esi
        and r11d, 3
        je ktcc_LBB252_6
        test r8d, r8d
        je ktcc_LBB252_9
        cmp r8d, r11d
        cmovb r11d, r8d
        jmp ktcc_LBB252_9
ktcc_LBB252_18:
        mov rsi, r10
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp put_elf_sym
ktcc_LBB252_3:
        mov r11d, r8d
        jmp ktcc_LBB252_4
ktcc_LBB252_6:
        mov r11d, r8d
ktcc_LBB252_9:
        mov bl, byte[rax + 4]
        and esi, -4
        movzx r11d, r11b
        or r11d, esi
        mov byte[rax + 5], r11b
        test r9d, r9d
        je ktcc_LBB252_17
        mov esi, ecx
        shr esi, 4
        shr bl, 4
        cmp esi, 1
        jne ktcc_LBB252_12
        cmp bl, 2
        jne ktcc_LBB252_12
ktcc_LBB252_4:
        mov byte[rax + 4], cl
        mov word[rax + 6], r9w
        mov qword[rax + 8], r10
        mov qword[rax + 16], rdx
        mov byte[rax + 5], r11b
ktcc_LBB252_17:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB252_12:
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
        jne ktcc_LBB252_17
        cmp r15w, -14
        jne ktcc_LBB252_15
        cmp r9d, 65280
        setl r8b
        cmp r9d, 65522
        sete sil
        or sil, r8b
        jne ktcc_LBB252_4
ktcc_LBB252_15:
        mov rax, qword[tcc_state]
        cmp rdi, qword[rax + 3048]
        je ktcc_LBB252_17
        lea rdi, [ktcc_L_str_255]
        mov rsi, qword[rbp - 56]
        xor eax, eax
        call tcc_error_noabort
        jmp ktcc_LBB252_17
find_elf_sym:
        mov rax, qword[rdi + 104]
        test rax, rax
        je ktcc_LBB253_5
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
ktcc_LBB253_2:
        movsxd r15, dword[rax]
        test r15, r15
        je ktcc_LBB253_7
        imul rax, r15, 24
        mov rcx, qword[r14 + 8]
        mov rdx, qword[r14 + 88]
        mov esi, dword[rcx + rax]
        add rsi, qword[rdx + 8]
        mov rdi, rbx
        call strcmp
        test eax, eax
        je ktcc_LBB253_8
        lea eax, [r15 + r13]
        cdqe
        lea rax, [r12 + 4*rax]
        jmp ktcc_LBB253_2
ktcc_LBB253_5:
        xor eax, eax
        ret
ktcc_LBB253_7:
        xor eax, eax
        jmp ktcc_LBB253_9
ktcc_LBB253_8:
        mov eax, r15d
ktcc_LBB253_9:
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
        je ktcc_LBB254_2
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
ktcc_LBB254_2:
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
        je ktcc_LBB255_1
        mov rdi, qword[r14 + 88]
        call put_elf_str
        jmp ktcc_LBB255_3
ktcc_LBB255_1:
        xor eax, eax
ktcc_LBB255_3:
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
        je ktcc_LBB255_13
        mov r13d, esi
        push 4
        pop rsi
        mov rdi, r15
        call section_ptr_add
        mov r12, rax
        mov rbx, qword[r15 + 8]
        cmp r13d, 16
        jae ktcc_LBB255_5
        and dword[r12], 0
        inc dword[rbx + 4]
        jmp ktcc_LBB255_13
ktcc_LBB255_5:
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
        jle ktcc_LBB255_13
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
ktcc_LBB255_7:
        lea r15, [r13 - 2]
        cmp r15d, dword[rbp - 56]
        jge ktcc_LBB255_13
        cmp byte[r14], 16
        jae ktcc_LBB255_9
        and dword[rbx + 4*r13], 0
        jmp ktcc_LBB255_11
ktcc_LBB255_9:
        mov edi, dword[r14 - 4]
        add rdi, qword[rbp - 48]
        call elf_hash
        xor edx, edx
        div qword[rbp - 72]
        movsxd rax, edx
        mov ecx, dword[r12 + 4*rax]
        mov dword[rbx + 4*r13], ecx
        mov dword[r12 + 4*rax], r15d
ktcc_LBB255_11:
        inc r13
        add r14, 24
        jmp ktcc_LBB255_7
ktcc_LBB255_13:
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
ktcc_LBB256_1:
        movzx ecx, byte[rdi]
        test rcx, rcx
        je ktcc_LBB256_3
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
        jmp ktcc_LBB256_1
ktcc_LBB256_3:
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
ktcc_LBB257_1:
        mov r12, qword[r12]
        test r12, r12
        je ktcc_LBB257_11
        cmp byte[r12 + 60], 58
        jne ktcc_LBB257_4
        add r12, 24
        jmp ktcc_LBB257_1
ktcc_LBB257_11:
        lea rdx, [ktcc_L_str_259]
        lea rdi, [rbp - 2128]
        xor eax, eax
        call strcat_printf
        jmp ktcc_LBB257_12
ktcc_LBB257_4:
        mov qword[rbp - 64], r13
        mov dword[rbp - 44], r14d
        lea rax, [r12 + 60]
        mov qword[rbp - 56], rax
        lea r14, [rbx + 312]
        lea r13, [ktcc_L_str_256]
        lea r15, [rbp - 2128]
ktcc_LBB257_5:
        cmp r14, qword[rbx + 568]
        jae ktcc_LBB257_7
        mov rcx, qword[r14]
        mov r8d, dword[rcx + 32]
        add rcx, 60
        mov rdi, r15
        mov rdx, r13
        xor eax, eax
        call strcat_printf
        add r14, 8
        jmp ktcc_LBB257_5
ktcc_LBB257_7:
        mov r8d, dword[r12 + 32]
        test r8d, r8d
        jle ktcc_LBB257_10
        lea rdx, [ktcc_L_str_257]
        lea rdi, [rbp - 2128]
        mov rcx, qword[rbp - 56]
        xor eax, eax
        call strcat_printf
        jmp ktcc_LBB257_9
ktcc_LBB257_10:
        lea rdx, [ktcc_L_str_258]
        lea rdi, [rbp - 2128]
        mov rcx, qword[rbp - 56]
        xor eax, eax
        call strcat_printf
ktcc_LBB257_9:
        mov r14d, dword[rbp - 44]
        mov r13, qword[rbp - 64]
ktcc_LBB257_12:
        test r14d, r14d
        lea rax, [ktcc_L_str_261]
        lea rdx, [ktcc_L_str_260]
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
        je ktcc_LBB257_13
        mov rdi, qword[rbx + 240]
        lea rsi, [rbp - 2128]
        call rax
        jmp ktcc_LBB257_17
ktcc_LBB257_13:
        mov rdi, qword[rbx + 272]
        test rdi, rdi
        je ktcc_LBB257_15
        lea rsi, [ktcc_L_str_79]
        xor eax, eax
        call fprintf
ktcc_LBB257_15:
        lea rsi, [ktcc_L_str_262]
        push 2
        pop rdi
        lea rdx, [rbp - 2128]
        xor eax, eax
        call fprintf
ktcc_LBB257_17:
        test r14d, r14d
        je ktcc_LBB257_19
        cmp dword[rbx + 96], 0
        je ktcc_LBB257_20
ktcc_LBB257_19:
        inc dword[rbx + 264]
ktcc_LBB257_20:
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
        je ktcc_LBB258_2
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
ktcc_LBB258_2:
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
        jne ktcc_LBB260_7
        bt eax, 9
        jb ktcc_LBB260_3
        mov ecx, 2147483644
        add rcx, qword[rsi + 32]
        shr rcx, 32
        jne ktcc_LBB260_7
ktcc_LBB260_3:
        bt eax, 9
        jb ktcc_LBB260_4
        mov rdi, qword[symtab_section]
        mov rsi, qword[cur_text_section]
        mov eax, dword[ind]
        inc eax
        movsxd rdx, eax
        push 2
        pop rcx
        xor r8d, r8d
        call put_elf_reloc
        jmp ktcc_LBB260_6
ktcc_LBB260_7:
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
ktcc_LBB260_4:
        mov rdi, qword[cur_text_section]
        mov rsi, qword[rsi + 64]
        mov eax, dword[ind]
        inc eax
        movsxd rdx, eax
        push 4
        pop rcx
        call greloc
ktcc_LBB260_6:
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
        jne ktcc_LBB261_7
        mov rcx, qword[r12 + 64]
        test byte[rcx + 25], 1
        jne ktcc_LBB261_7
        mov eax, r14d
        and eax, 15
        cmp eax, 15
        ja ktcc_LBB261_3
        mov edx, 34560
        bt edx, eax
        mov r13d, ebx
        jae ktcc_LBB261_6
        push 1
        pop rdi
        call get_reg
        mov r13d, eax
        mov rcx, qword[r12 + 64]
ktcc_LBB261_6:
        mov esi, r13d
        or esi, 32
        mov edi, 139
        mov edx, r15d
        xor r8d, r8d
        call gen_modrm64
        or r13d, 288
        mov r15d, r13d
ktcc_LBB261_7:
        mov r13d, r14d
        and r13d, -14337
        mov edx, r15d
        and edx, 63
        bt r15d, 8
        jb ktcc_LBB261_8
        cmp edx, 51
        je ktcc_LBB261_42
        cmp edx, 50
        je ktcc_LBB261_40
        cmp edx, 48
        jne ktcc_LBB261_45
        bt r15d, 9
        jb ktcc_LBB261_36
        mov edi, r13d
        call is64_type
        mov ecx, ebx
        and ecx, 7
        or ecx, 184
        test eax, eax
        je ktcc_LBB261_39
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
ktcc_LBB261_8:
        cmp edx, 49
        jne ktcc_LBB261_12
        mov dword[rbp - 128], 4
        mov word[rbp - 112], 306
        movsxd rax, dword[rbp - 48]
        mov qword[rbp - 96], rax
        mov eax, 33552376
        bt rax, rbx
        mov r15d, ebx
        jae ktcc_LBB261_11
        push 1
        pop rdi
        call get_reg
        mov r15d, eax
ktcc_LBB261_11:
        lea rsi, [rbp - 128]
        mov edi, r15d
        call kt_load
ktcc_LBB261_12:
        mov eax, r14d
        and eax, 15
        cmp eax, 10
        je ktcc_LBB261_13
        cmp eax, 9
        je ktcc_LBB261_17
        cmp eax, 8
        jne ktcc_LBB261_18
        and ebx, 7
        mov ecx, 7212902
        jmp ktcc_LBB261_19
ktcc_LBB261_40:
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
        jmp ktcc_LBB261_41
ktcc_LBB261_17:
        and ebx, 7
        mov ecx, 8261619
        jmp ktcc_LBB261_19
ktcc_LBB261_42:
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
        jae ktcc_LBB261_44
        mov edi, ebx
        and edi, 8
        shl edi, 5
        add edi, 890
        call o
        mov r12d, r14d
ktcc_LBB261_44:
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
ktcc_LBB261_56:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp o
ktcc_LBB261_13:
        push 5
        pop rbx
        mov ecx, 219
ktcc_LBB261_19:
        mov r14, qword[rbp - 48]
        xor edi, edi
        mov esi, r15d
        mov edx, ebx
        call orex
        mov rdx, qword[r12 + 64]
        mov edi, ebx
        mov esi, r15d
        mov ecx, r14d
ktcc_LBB261_41:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gen_modrm
ktcc_LBB261_45:
        mov eax, r15d
        and eax, 62
        cmp eax, 52
        jne ktcc_LBB261_46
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
ktcc_LBB261_18:
        and r14d, -1703809
        mov ecx, 48655
        cmp r14d, 1
        je ktcc_LBB261_19
        cmp r14d, 2
        je ktcc_LBB261_25
        cmp r14d, 11
        je ktcc_LBB261_19
        cmp r14d, 18
        je ktcc_LBB261_26
        cmp r14d, 17
        jne ktcc_LBB261_27
        mov ecx, 46607
        jmp ktcc_LBB261_19
ktcc_LBB261_36:
        mov rax, qword[r12 + 64]
        mov ecx, ebx
        and ecx, 7
        test byte[rax + 25], 1
        lea r13d, [8*rcx + 5]
        push 1
        pop rdi
        jne ktcc_LBB261_63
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
ktcc_LBB261_46:
        cmp edx, ebx
        jne ktcc_LBB261_47
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB261_63:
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
ktcc_LBB261_47:
        mov eax, ebx
        and eax, -8
        cmp eax, 16
        jne ktcc_LBB261_57
        cmp edx, 24
        jne ktcc_LBB261_50
        mov edi, -266052387
        call o
        mov edi, 1052658
        call o
        and ebx, 7
        lea edi, [8*rbx + 68]
        call o
        mov edi, 61476
        jmp ktcc_LBB261_56
ktcc_LBB261_3:
        mov r13d, ebx
        jmp ktcc_LBB261_6
ktcc_LBB261_39:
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
ktcc_LBB261_25:
        mov ecx, 48911
        jmp ktcc_LBB261_19
ktcc_LBB261_26:
        mov ecx, 46863
        jmp ktcc_LBB261_19
ktcc_LBB261_27:
        cmp eax, 12
        ja ktcc_LBB261_62
        mov ecx, 4209
        bt ecx, eax
        jae ktcc_LBB261_62
        mov edi, r13d
        call is64_type
        test eax, eax
        je ktcc_LBB261_30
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
ktcc_LBB261_57:
        cmp ebx, 24
        jne ktcc_LBB261_60
        and r15d, 56
        cmp r15d, 16
        jne ktcc_LBB261_62
        mov edi, 1118194
        call o
        push 68
        pop rdi
        call o
        mov edi, 61476
        call o
        mov edi, -266058531
        jmp ktcc_LBB261_56
ktcc_LBB261_50:
        mov eax, r15d
        and eax, 56
        cmp eax, 16
        jne ktcc_LBB261_62
        and r14d, 15
        mov edi, 1052659
        cmp r14d, 8
        je ktcc_LBB261_54
        cmp r14d, 9
        jne ktcc_LBB261_62
        mov edi, 1052658
ktcc_LBB261_54:
        call o
        and r15d, 7
        lea edi, [r15 + 8*rbx]
        jmp ktcc_LBB261_55
ktcc_LBB261_60:
        push 1
        pop rdi
        mov esi, ebx
        mov ecx, 137
        call orex
        and ebx, 7
        and r15d, 31
        lea edi, [rbx + 8*r15]
ktcc_LBB261_55:
        or edi, 192
        jmp ktcc_LBB261_56
ktcc_LBB261_30:
        mov ecx, 139
        jmp ktcc_LBB261_19
ktcc_LBB261_62:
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
ktcc_LBB262_1:
        cmp rbx, 25
        je ktcc_LBB262_2
        test dword[rcx + 4*rbx], edi
        je ktcc_LBB262_15
        mov rsi, rdx
ktcc_LBB262_12:
        cmp rsi, rax
        ja ktcc_LBB262_9
        movzx r8d, word[rsi + 16]
        and r8d, 63
        cmp rbx, r8
        je ktcc_LBB262_15
        movzx r8d, word[rsi + 18]
        and r8d, 63
        add rsi, 80
        cmp rbx, r8
        jne ktcc_LBB262_12
ktcc_LBB262_15:
        inc rbx
        jmp ktcc_LBB262_1
ktcc_LBB262_2:
        lea rdx, [__vstack+80]
        push -1
        pop rbx
ktcc_LBB262_3:
        cmp rdx, rax
        ja ktcc_LBB262_9
        movzx esi, word[rdx + 18]
        and esi, 63
        cmp si, 47
        ja ktcc_LBB262_6
        test dword[rcx + 4*rsi], edi
        jne ktcc_LBB262_8
ktcc_LBB262_6:
        movzx esi, word[rdx + 16]
        and esi, 63
        cmp si, 47
        ja ktcc_LBB262_16
        test dword[rcx + 4*rsi], edi
        jne ktcc_LBB262_8
ktcc_LBB262_16:
        add rdx, 80
        jmp ktcc_LBB262_3
ktcc_LBB262_8:
        movzx ebx, si
        mov edi, ebx
        call save_reg
ktcc_LBB262_9:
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
        jne ktcc_LBB263_2
        push 1
        pop rax
        jmp ktcc_LBB263_3
ktcc_LBB263_2:
        xor eax, eax
        cmp edi, 12
        sete al
ktcc_LBB263_3:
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
ktcc_LBB264_1:
        cmp r13, qword[vtop]
        ja ktcc_LBB264_18
        movzx eax, word[r13 + 16]
        movzx edx, ax
        mov r12d, edx
        and r12d, 63
        cmp r15d, r12d
        jne ktcc_LBB264_3
ktcc_LBB264_5:
        test ecx, ecx
        jne ktcc_LBB264_13
        bt edx, 8
        jb ktcc_LBB264_9
        mov eax, dword[r13]
        and eax, 15
        cmp eax, 15
        ja ktcc_LBB264_9
        mov ecx, 38656
        bt ecx, eax
        mov r15, r13
        jb ktcc_LBB264_10
ktcc_LBB264_9:
        lea r15, [char_pointer_type]
ktcc_LBB264_10:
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
        jne ktcc_LBB264_12
        mov edi, 55517
        call o
ktcc_LBB264_12:
        mov r14d, dword[loc]
        movzx eax, word[r13 + 16]
        mov r15d, r12d
ktcc_LBB264_13:
        bt eax, 8
        jb ktcc_LBB264_14
        mov edi, dword[r13]
        call lvalue_type
        or eax, 50
        jmp ktcc_LBB264_16
ktcc_LBB264_3:
        mov esi, dword[r13]
        and esi, 15
        cmp esi, 12
        jne ktcc_LBB264_17
        movzx esi, word[r13 + 18]
        and esi, 63
        cmp r15d, esi
        je ktcc_LBB264_5
        jmp ktcc_LBB264_17
ktcc_LBB264_14:
        and eax, 32704
        or eax, 49
ktcc_LBB264_16:
        mov word[r13 + 16], ax
        mov word[r13 + 18], 48
        movsxd rax, r14d
        mov qword[r13 + 32], rax
        mov ecx, ebx
ktcc_LBB264_17:
        add r13, 80
        jmp ktcc_LBB264_1
ktcc_LBB264_18:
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
        jne ktcc_LBB265_2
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
ktcc_LBB265_2:
        and ebx, 63
        cmp r13d, 2
        je ktcc_LBB265_13
        cmp r13d, 10
        je ktcc_LBB265_9
        cmp r13d, 9
        je ktcc_LBB265_8
        cmp r13d, 8
        jne ktcc_LBB265_10
        push 102
        pop rdi
        call o
        mov edi, r12d
        call o
        mov edi, 32271
        jmp ktcc_LBB265_7
ktcc_LBB265_9:
        mov edi, 49369
        call o
        mov edi, r12d
        call o
        mov edi, 219
        call o
        push 7
        pop r14
        jmp ktcc_LBB265_17
ktcc_LBB265_8:
        push 102
        pop rdi
        call o
        mov edi, r12d
        call o
        mov edi, 54799
ktcc_LBB265_7:
        call o
        and r14d, 7
        jmp ktcc_LBB265_17
ktcc_LBB265_13:
        push 102
        pop rdi
        call o
        mov edi, r12d
        call o
        jmp ktcc_LBB265_14
ktcc_LBB265_10:
        mov edi, r12d
        call o
        cmp r13d, 11
        je ktcc_LBB265_12
        cmp r13d, 1
        jne ktcc_LBB265_14
ktcc_LBB265_12:
        xor edi, edi
        xor esi, esi
        mov edx, r14d
        mov ecx, 136
        jmp ktcc_LBB265_16
ktcc_LBB265_14:
        mov edi, r13d
        call is64_type
        test eax, eax
        je ktcc_LBB265_15
        test r12d, r12d
        je ktcc_LBB265_24
        mov edi, 137
        call o
        jmp ktcc_LBB265_23
ktcc_LBB265_15:
        xor edi, edi
        xor esi, esi
        mov edx, r14d
        mov ecx, 137
ktcc_LBB265_16:
        call orex
ktcc_LBB265_17:
        test r12d, r12d
        je ktcc_LBB265_18
ktcc_LBB265_23:
        lea edi, [8*r14 + 3]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp o
ktcc_LBB265_18:
        mov eax, ebx
        or eax, 2
        cmp eax, 50
        je ktcc_LBB265_20
        test byte[r15 + 17], 1
        jne ktcc_LBB265_20
ktcc_LBB265_26:
        cmp ebx, r14d
        jne ktcc_LBB265_29
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB265_20:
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
ktcc_LBB265_24:
        mov eax, ebx
        or eax, 2
        cmp eax, 50
        je ktcc_LBB265_28
        test byte[r15 + 17], 1
        je ktcc_LBB265_26
ktcc_LBB265_28:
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
ktcc_LBB265_29:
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
        je ktcc_LBB266_16
        mov r14d, edx
        mov r15, rdi
        mov qword[rbp - 48], rsi
        movsxd r12, dword[rsi]
        imul rax, r12, 72
        add r15, rax
        lea r13d, [r12 + 1]
        push 41
        pop rbx
ktcc_LBB266_2:
        cmp r12, 30
        jge ktcc_LBB266_17
        and dword[r15], 0
        mov eax, dword[tok]
        cmp eax, 91
        jne ktcc_LBB266_6
        call next
        mov eax, dword[tok]
        cmp eax, 255
        jle ktcc_LBB266_18
        mov dword[r15], eax
        call next
        push 93
        pop rdi
        call skip
        mov eax, dword[tok]
ktcc_LBB266_6:
        cmp eax, 185
        jne ktcc_LBB266_19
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
        je ktcc_LBB266_9
        call test_lvalue
        jmp ktcc_LBB266_13
ktcc_LBB266_9:
        mov rax, qword[vtop]
        movzx eax, word[rax + 16]
        bt eax, 8
        jae ktcc_LBB266_13
        and eax, 63
        cmp eax, 49
        setne cl
        cmp eax, 48
        setae al
        test cl, al
        jne ktcc_LBB266_13
        mov rdi, qword[r15 + 8]
        push 109
        pop rsi
        call strchr
        test rax, rax
        jne ktcc_LBB266_13
        push 1
        pop rdi
        call gv
ktcc_LBB266_13:
        mov rax, qword[vtop]
        mov qword[r15 + 32], rax
        mov edi, ebx
        call skip
        cmp dword[tok], 44
        jne ktcc_LBB266_15
        call next
        add r15, 72
        inc r13d
        inc r12
        jmp ktcc_LBB266_2
ktcc_LBB266_15:
        mov rax, qword[rbp - 48]
        mov dword[rax], r13d
ktcc_LBB266_16:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB266_17:
        lea rdi, [ktcc_L_str_263]
        xor eax, eax
        call tcc_error
ktcc_LBB266_19:
        lea rdi, [ktcc_L_str_211]
        call expect
ktcc_LBB266_18:
        lea rdi, [ktcc_L_str_110]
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
ktcc_LBB267_1:
        cmp rcx, rax
        je ktcc_LBB267_5
        movsxd rdx, dword[rbx + rax + 52]
        test rdx, rdx
        js ktcc_LBB267_4
        mov byte[rbp + rdx - 52], 1
ktcc_LBB267_4:
        add rax, 72
        jmp ktcc_LBB267_1
ktcc_LBB267_5:
        xor r15d, r15d
        test r13d, r13d
        je ktcc_LBB267_6
        test r12d, r12d
        cmovle r12d, r15d
        imul r12, r12, 72
        push 80
        pop r13
        push 2
        pop r14
        mov qword[rbp - 64], r12
ktcc_LBB267_24:
        cmp r12, r15
        je ktcc_LBB267_25
        mov edi, dword[rbx + r15 + 52]
        test edi, edi
        js ktcc_LBB267_37
        mov rsi, qword[rbx + r15 + 32]
        movzx eax, word[rsi + 16]
        and eax, 63
        cmp ax, 49
        jne ktcc_LBB267_34
        cmp dword[rbx + r15 + 60], 0
        jne ktcc_LBB267_37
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
        jmp ktcc_LBB267_36
ktcc_LBB267_34:
        call kt_store
        cmp dword[rbx + r15 + 56], 0
        je ktcc_LBB267_37
        mov rsi, qword[rbx + r15 + 32]
        mov rcx, r13
        lea rax, [rbp - 144]
        mov rdi, rax
        rep movsb
        add qword[rbp - 112], 4
        mov edi, r14d
        mov rsi, rax
ktcc_LBB267_36:
        call kt_store
ktcc_LBB267_37:
        add r15, 72
        jmp ktcc_LBB267_24
ktcc_LBB267_25:
        lea rbx, [asm_gen_code.reg_saved]
ktcc_LBB267_26:
        test r14d, r14d
        js ktcc_LBB267_38
        mov eax, r14d
        movzx edi, byte[rax + rbx]
        cmp byte[rbp + rdi - 52], 0
        je ktcc_LBB267_29
        add edi, 88
        call g
ktcc_LBB267_29:
        dec r14d
        jmp ktcc_LBB267_26
ktcc_LBB267_6:
        lea r13, [asm_gen_code.reg_saved]
ktcc_LBB267_7:
        cmp r15, 3
        je ktcc_LBB267_8
        movzx edi, byte[r15 + r13]
        cmp byte[rbp + rdi - 52], 0
        je ktcc_LBB267_16
        add edi, 80
        call g
ktcc_LBB267_16:
        inc r15
        jmp ktcc_LBB267_7
ktcc_LBB267_8:
        movsxd r13, r12d
        add rbx, 64
        xor r15d, r15d
        lea r12, [rbp - 144]
ktcc_LBB267_9:
        cmp r14, r15
        je ktcc_LBB267_38
        mov eax, dword[rbx - 12]
        test eax, eax
        js ktcc_LBB267_22
        mov rsi, qword[rbx - 32]
        movzx ecx, word[rsi + 16]
        and ecx, 63
        cmp cx, 49
        jne ktcc_LBB267_17
        cmp dword[rbx - 4], 0
        je ktcc_LBB267_17
        push 80
        pop rcx
        mov rdi, r12
        rep movsb
        mov ecx, dword[rbp - 128]
        and ecx, -64
        or ecx, 50
        mov word[rbp - 128], cx
        mov edi, eax
        jmp ktcc_LBB267_21
ktcc_LBB267_17:
        cmp r15, r13
        jge ktcc_LBB267_19
        cmp dword[rbx], 0
        je ktcc_LBB267_22
ktcc_LBB267_19:
        mov edi, eax
        call kt_load
        cmp dword[rbx - 8], 0
        je ktcc_LBB267_22
        mov rsi, qword[rbx - 32]
        push 80
        pop rcx
        mov rdi, r12
        rep movsb
        add qword[rbp - 112], 4
        push 2
        pop rdi
ktcc_LBB267_21:
        mov rsi, r12
        call kt_load
ktcc_LBB267_22:
        inc r15
        add rbx, 72
        jmp ktcc_LBB267_9
ktcc_LBB267_38:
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
        jae ktcc_LBB268_1
        push -1
        pop r12
        cmp cl, 91
        jne ktcc_LBB268_12
        mov r13, rdi
        inc r15
        push 93
        pop rsi
        mov rdi, r15
        call strchr
        test rax, rax
        je ktcc_LBB268_12
        mov qword[rbp - 48], rax
        mov esi, eax
        sub esi, r15d
        mov rdi, r15
        call tok_alloc
        xor ecx, ecx
        test r14d, r14d
        cmovle r14d, ecx
ktcc_LBB268_8:
        cmp r14d, ecx
        je ktcc_LBB268_11
        movsxd rdx, ecx
        imul rdx, rdx, 72
        mov edx, dword[r13 + rdx]
        cmp edx, dword[rax + 40]
        je ktcc_LBB268_10
        inc ecx
        jmp ktcc_LBB268_8
ktcc_LBB268_1:
        xor eax, eax
ktcc_LBB268_2:
        movsx ecx, cl
        lea edx, [rcx - 58]
        cmp edx, -10
        jb ktcc_LBB268_4
        imul eax, eax, 10
        add eax, ecx
        add eax, -48
        mov cl, byte[r15 + 1]
        inc r15
        jmp ktcc_LBB268_2
ktcc_LBB268_4:
        cmp eax, r14d
        push -1
        pop r12
        cmovb r12d, eax
        jmp ktcc_LBB268_12
ktcc_LBB268_10:
        mov r12d, ecx
ktcc_LBB268_11:
        mov r15, qword[rbp - 48]
        inc r15
ktcc_LBB268_12:
        test rbx, rbx
        je ktcc_LBB268_14
        mov qword[rbx], r15
ktcc_LBB268_14:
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
ktcc_LBB269_1:
        cmp dword[tok], 160
        jne ktcc_LBB269_3
        call next
        call expr_or
        mov edi, 160
        call gen_op
        jmp ktcc_LBB269_1
ktcc_LBB269_3:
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
        jne ktcc_LBB270_1
        and eax, 15
        cmp eax, 7
        je ktcc_LBB270_6
        push 1
        pop rbx
        cmp eax, 6
        je ktcc_LBB270_7
        cmp eax, 4
        jne ktcc_LBB270_18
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
ktcc_LBB270_7:
        mov r15, qword[rdi + 8]
        mov r14, qword[rsi + 8]
        lea rdi, [r15 + 24]
        lea rsi, [r14 + 24]
        call is_compatible_types
        test eax, eax
        je ktcc_LBB270_1
        mov eax, dword[r14 + 8]
        xor eax, dword[r15 + 8]
        test al, 7
        je ktcc_LBB270_9
ktcc_LBB270_1:
        xor ebx, ebx
ktcc_LBB270_18:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB270_6:
        mov rax, qword[rdi + 8]
        xor ebx, ebx
        cmp rax, qword[rsi + 8]
ktcc_LBB270_17:
        sete bl
        jmp ktcc_LBB270_18
ktcc_LBB270_9:
        mov rax, qword[r15 + 16]
        cmp rax, 2
        je ktcc_LBB270_18
        mov rcx, qword[r14 + 16]
        cmp rcx, 2
        je ktcc_LBB270_18
        cmp rax, rcx
        jne ktcc_LBB270_1
ktcc_LBB270_12:
        test r15, r15
        je ktcc_LBB270_16
        test r14, r14
        je ktcc_LBB270_1
        lea rdi, [r15 + 24]
        lea rsi, [r14 + 24]
        mov edx, ebx
        call compare_types
        test eax, eax
        je ktcc_LBB270_1
        mov r15, qword[r15 + 40]
        mov r14, qword[r14 + 40]
        jmp ktcc_LBB270_12
ktcc_LBB270_16:
        xor ebx, ebx
        test r14, r14
        jmp ktcc_LBB270_17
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
ktcc_LBB271_1:
        mov rcx, rdx
        rep movsb
        test r8d, r8d
        je ktcc_LBB271_3
        movsxd rcx, r8d
        imul rdi, rcx, 80
        add rdi, rax
        inc r8d
        movsxd rcx, r8d
        imul rsi, rcx, 80
        add rsi, rax
        jmp ktcc_LBB271_1
ktcc_LBB271_3:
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
        jae ktcc_LBB272_2
        add rdi, 80
        mov qword[vtop], rdi
        push 80
        pop rcx
        rep movsb
        ret
ktcc_LBB272_2:
        push rbp
        mov rbp, rsp
        lea rdi, [ktcc_L_str_282]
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
        jne ktcc_LBB274_22
        mov rdi, r14
        call is_null_pointer
        test eax, eax
        je ktcc_LBB274_2
ktcc_LBB274_22:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB274_2:
        mov ecx, dword[r15]
        and ecx, 15
        mov eax, dword[r14]
        and eax, 15
        cmp ecx, 12
        ja ktcc_LBB274_4
        mov edx, 4103
        bt edx, ecx
        jae ktcc_LBB274_4
        cmp ebx, 45
        jne ktcc_LBB274_18
ktcc_LBB274_6:
        cmp ecx, 6
        je ktcc_LBB274_9
        cmp ecx, 4
        jne ktcc_LBB274_21
        mov r15, qword[r15 + 8]
        add r15, 24
ktcc_LBB274_9:
        cmp eax, 6
        je ktcc_LBB274_12
        cmp eax, 4
        jne ktcc_LBB274_21
        mov r14, qword[r14 + 8]
        add r14, 24
ktcc_LBB274_12:
        mov eax, dword[r15]
        and eax, 15
        cmp eax, 3
        je ktcc_LBB274_22
        mov eax, dword[r14]
        and eax, 15
        cmp eax, 3
        je ktcc_LBB274_22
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
        jne ktcc_LBB274_22
        cmp ebx, 45
        je ktcc_LBB274_21
        lea rdi, [ktcc_L_str_289]
        jmp ktcc_LBB274_20
ktcc_LBB274_4:
        cmp eax, 3
        setb dl
        cmp eax, 12
        sete sil
        cmp ebx, 45
        je ktcc_LBB274_6
        or dl, sil
        je ktcc_LBB274_6
ktcc_LBB274_18:
        cmp ebx, 160
        jae ktcc_LBB274_22
        lea rdi, [ktcc_L_str_287]
ktcc_LBB274_20:
        xor eax, eax
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp tcc_warning
ktcc_LBB274_21:
        mov edi, ebx
        xor esi, esi
        call get_tok_str
        lea rdi, [ktcc_L_str_288]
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
ktcc_LBB276_1:
        sub r10, 1
        jb ktcc_LBB276_3
        lea r9, [rdi - 80]
        mov rcx, r8
        mov rsi, r9
        rep movsb
        mov rdi, r9
        jmp ktcc_LBB276_1
ktcc_LBB276_3:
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
ktcc_LCPI277_0:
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
        jne ktcc_LBB277_2
        mov r14, qword[rsi - 48]
        jmp ktcc_LBB277_3
ktcc_LBB277_2:
        xor r14d, r14d
ktcc_LBB277_3:
        mov r10d, dword[rsi]
        mov r9d, r11d
        and r9d, 15
        cmp dx, 48
        jne ktcc_LBB277_5
        mov rcx, qword[rsi + 32]
        jmp ktcc_LBB277_6
ktcc_LBB277_5:
        xor ecx, ecx
ktcc_LBB277_6:
        mov r15d, r10d
        and r15d, 15
        xor edi, edi
        cmp r9d, 12
        sete r9b
        je ktcc_LBB277_8
        mov r12d, r14d
        and r14d, -2147483648
        neg r14
        xor r13d, r13d
        test r11b, 16
        cmove r13, r14
        or r13, r12
        mov r14, r13
ktcc_LBB277_8:
        cmp r15d, 12
        je ktcc_LBB277_10
        mov r11d, ecx
        and ecx, -2147483648
        neg rcx
        xor r12d, r12d
        test r10b, 16
        cmove r12, rcx
        or r12, r11
        mov rcx, r12
ktcc_LBB277_10:
        mov r10d, edx
        xor r10d, 48
        movzx r11d, r8w
        xor r11d, 48
        or r11w, r10w
        jne ktcc_LBB277_36
        lea eax, [rbx - 176]
        cmp eax, 3
        jb ktcc_LBB277_53
        mov dil, r9b
        shl edi, 5
        or edi, 31
        cmp ebx, 1
        je ktcc_LBB277_128
        cmp ebx, 2
        je ktcc_LBB277_126
        cmp ebx, 37
        je ktcc_LBB277_53
        cmp ebx, 38
        je ktcc_LBB277_118
        cmp ebx, 42
        je ktcc_LBB277_127
        cmp ebx, 201
        je ktcc_LBB277_122
        cmp ebx, 45
        je ktcc_LBB277_116
        cmp ebx, 47
        je ktcc_LBB277_53
        cmp ebx, 94
        je ktcc_LBB277_113
        cmp ebx, 124
        je ktcc_LBB277_107
        cmp ebx, 146
        je ktcc_LBB277_120
        cmp ebx, 147
        je ktcc_LBB277_110
        cmp ebx, 148
        je ktcc_LBB277_108
        cmp ebx, 149
        je ktcc_LBB277_123
        cmp ebx, 150
        je ktcc_LBB277_111
        cmp ebx, 151
        je ktcc_LBB277_125
        cmp ebx, 156
        je ktcc_LBB277_115
        cmp ebx, 157
        je ktcc_LBB277_121
        cmp ebx, 158
        je ktcc_LBB277_119
        cmp ebx, 159
        je ktcc_LBB277_109
        cmp ebx, 160
        je ktcc_LBB277_114
        cmp ebx, 161
        je ktcc_LBB277_112
        cmp ebx, 43
        jne ktcc_LBB277_71
        add rcx, r14
        jmp ktcc_LBB277_131
ktcc_LBB277_36:
        cmp r8w, 48
        jne ktcc_LBB277_42
        lea esi, [rbx - 38]
        cmp esi, 56
        ja ktcc_LBB277_39
        mov rdi, 72057594037927985
        bt rdi, rsi
        jb ktcc_LBB277_40
ktcc_LBB277_39:
        cmp ebx, 124
        jne ktcc_LBB277_62
ktcc_LBB277_40:
        call vswap
        mov al, 1
        cmp byte[const_wanted], 0
        mov rcx, r14
        je ktcc_LBB277_64
        mov rcx, r14
        jmp ktcc_LBB277_92
ktcc_LBB277_42:
        cmp dx, 48
        sete al
        mov sil, byte[const_wanted]
        not sil
        test sil, al
        je ktcc_LBB277_63
ktcc_LBB277_43:
        test rcx, rcx
        je ktcc_LBB277_59
        cmp ebx, 124
        jne ktcc_LBB277_46
        cmp rcx, -1
        je ktcc_LBB277_61
ktcc_LBB277_46:
        cmp ebx, 124
        jne ktcc_LBB277_49
        cmp r15d, 12
        je ktcc_LBB277_49
        mov eax, 4294967295
        cmp rcx, rax
        je ktcc_LBB277_61
ktcc_LBB277_49:
        cmp rcx, 1
        jne ktcc_LBB277_92
        cmp ebx, 177
        je ktcc_LBB277_52
        cmp ebx, 37
        jne ktcc_LBB277_165
ktcc_LBB277_52:
        mov rax, qword[vtop]
        and qword[rax + 32], 0
        jmp ktcc_LBB277_61
ktcc_LBB277_53:
        test rcx, rcx
        je ktcc_LBB277_70
        cmp ebx, 37
        je ktcc_LBB277_132
        cmp ebx, 176
        je ktcc_LBB277_129
        cmp ebx, 177
        jne ktcc_LBB277_133
        mov rax, r14
        xor edx, edx
        div rcx
        jmp ktcc_LBB277_58
ktcc_LBB277_59:
        cmp ebx, 38
        je ktcc_LBB277_61
        cmp ebx, 42
        jne ktcc_LBB277_91
ktcc_LBB277_61:
        call vswap
        jmp ktcc_LBB277_151
ktcc_LBB277_62:
        cmp byte[const_wanted], 0
        je ktcc_LBB277_64
ktcc_LBB277_63:
        cmp dx, 48
        jne ktcc_LBB277_71
        jmp ktcc_LBB277_92
ktcc_LBB277_64:
        test r14, r14
        je ktcc_LBB277_67
        cmp ebx, 2
        jne ktcc_LBB277_69
        cmp r14, -1
        jne ktcc_LBB277_69
        jmp ktcc_LBB277_151
ktcc_LBB277_67:
        lea edx, [rbx - 1]
        cmp edx, 2
        jb ktcc_LBB277_151
        cmp ebx, 201
        je ktcc_LBB277_151
ktcc_LBB277_69:
        test al, al
        jne ktcc_LBB277_43
        jmp ktcc_LBB277_71
ktcc_LBB277_70:
        cmp byte[const_wanted], 1
        je ktcc_LBB277_166
ktcc_LBB277_71:
        mov r12, qword[vtop]
        cmp byte[nocode_wanted], 0
        je ktcc_LBB277_73
        add r12, -80
        mov qword[vtop], r12
        jmp ktcc_LBB277_152
ktcc_LBB277_73:
        mov edi, dword[r12 - 80]
        call is64_type
        mov r14d, eax
        xor r15d, r15d
        lea eax, [rbx - 176]
        cmp eax, 2
        jb ktcc_LBB277_135
        movzx eax, word[r12 + 16]
        and eax, 831
        cmp ebx, 1
        je ktcc_LBB277_140
        cmp ebx, 2
        je ktcc_LBB277_144
        cmp ebx, 37
        je ktcc_LBB277_134
        cmp ebx, 38
        je ktcc_LBB277_153
        cmp ebx, 42
        je ktcc_LBB277_142
        cmp ebx, 43
        je ktcc_LBB277_156
        cmp ebx, 45
        je ktcc_LBB277_136
        cmp ebx, 47
        je ktcc_LBB277_134
        cmp ebx, 94
        je ktcc_LBB277_154
        cmp ebx, 124
        je ktcc_LBB277_145
        cmp ebx, 178
        je ktcc_LBB277_134
        cmp ebx, 201
        je ktcc_LBB277_146
        cmp ebx, 196
        je ktcc_LBB277_141
        cmp ebx, 197
        je ktcc_LBB277_136
        cmp ebx, 198
        je ktcc_LBB277_143
        cmp ebx, 195
        je ktcc_LBB277_156
        push 56
        jmp ktcc_LBB277_155
ktcc_LBB277_91:
        xor ecx, ecx
ktcc_LBB277_92:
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
        jne ktcc_LBB277_94
        cmp rcx, 1
        je ktcc_LBB277_151
ktcc_LBB277_94:
        movd xmm0, ebx
        pshufd xmm0, xmm0, 0
        cmp ebx, 45
        sete al
        cmp ebx, 201
        sete dl
        cmp ebx, 2
        pcmpeqd xmm0, dqword[ktcc_LCPI277_0]
        sete sil
        movmskps edi, xmm0
        test edi, edi
        setne dil
        or sil, al
        or sil, dl
        or sil, dil
        cmp sil, 1
        jne ktcc_LBB277_96
        test rcx, rcx
        je ktcc_LBB277_151
ktcc_LBB277_96:
        cmp ebx, 38
        jne ktcc_LBB277_98
        cmp rcx, -1
        je ktcc_LBB277_151
ktcc_LBB277_98:
        cmp ebx, 42
        je ktcc_LBB277_103
        cmp ebx, 43
        je ktcc_LBB277_137
        cmp ebx, 45
        je ktcc_LBB277_137
        cmp ebx, 178
        je ktcc_LBB277_103
        cmp ebx, 176
        jne ktcc_LBB277_71
ktcc_LBB277_103:
        lea rax, [rcx - 1]
        mov rdx, rcx
        xor rdx, rax
        cmp rdx, rax
        jbe ktcc_LBB277_71
        push -1
        pop rax
ktcc_LBB277_105:
        test rcx, rcx
        je ktcc_LBB277_139
        shr rcx, 1
        inc rax
        jmp ktcc_LBB277_105
ktcc_LBB277_107:
        or rcx, r14
        jmp ktcc_LBB277_131
ktcc_LBB277_108:
        xor eax, eax
        cmp r14, rcx
        sete al
        jmp ktcc_LBB277_130
ktcc_LBB277_109:
        xor eax, eax
        cmp r14, rcx
        setg al
        jmp ktcc_LBB277_130
ktcc_LBB277_110:
        xor eax, eax
        cmp r14, rcx
        setae al
        jmp ktcc_LBB277_130
ktcc_LBB277_111:
        xor eax, eax
        cmp r14, rcx
        setbe al
        jmp ktcc_LBB277_130
ktcc_LBB277_112:
        xor eax, eax
        or r14, rcx
        jmp ktcc_LBB277_124
ktcc_LBB277_113:
        xor rcx, r14
        jmp ktcc_LBB277_131
ktcc_LBB277_114:
        test r14, r14
        setne al
        test rcx, rcx
        setne cl
        and cl, al
        movzx ecx, cl
        jmp ktcc_LBB277_131
ktcc_LBB277_115:
        xor eax, eax
        cmp r14, rcx
        setl al
        jmp ktcc_LBB277_130
ktcc_LBB277_116:
        sub r14, rcx
        jmp ktcc_LBB277_117
ktcc_LBB277_118:
        and rcx, r14
        jmp ktcc_LBB277_131
ktcc_LBB277_119:
        xor eax, eax
        cmp r14, rcx
        setle al
        jmp ktcc_LBB277_130
ktcc_LBB277_120:
        xor eax, eax
        cmp r14, rcx
        setb al
        jmp ktcc_LBB277_130
ktcc_LBB277_121:
        xor eax, eax
        cmp r14, rcx
        setge al
        jmp ktcc_LBB277_130
ktcc_LBB277_122:
        and ecx, edi
        shr r14, cl
        jmp ktcc_LBB277_117
ktcc_LBB277_123:
        xor eax, eax
        cmp r14, rcx
ktcc_LBB277_124:
        setne al
        jmp ktcc_LBB277_130
ktcc_LBB277_125:
        xor eax, eax
        cmp r14, rcx
        seta al
        jmp ktcc_LBB277_130
ktcc_LBB277_126:
        and ecx, edi
        sar r14, cl
        jmp ktcc_LBB277_117
ktcc_LBB277_127:
        imul rcx, r14
        jmp ktcc_LBB277_131
ktcc_LBB277_128:
        and ecx, edi
        shl r14, cl
ktcc_LBB277_117:
        mov rcx, r14
        jmp ktcc_LBB277_131
ktcc_LBB277_129:
        mov rax, r14
        xor edx, edx
        div rcx
ktcc_LBB277_130:
        mov rcx, rax
ktcc_LBB277_131:
        mov qword[rsi - 48], rcx
        add rsi, -80
        mov qword[vtop], rsi
        jmp ktcc_LBB277_152
ktcc_LBB277_132:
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
        jmp ktcc_LBB277_58
ktcc_LBB277_133:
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
ktcc_LBB277_58:
        mov rcx, rdx
        jmp ktcc_LBB277_131
ktcc_LBB277_134:
        mov r15b, 1
ktcc_LBB277_135:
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
        jmp ktcc_LBB277_152
ktcc_LBB277_136:
        push 40
        jmp ktcc_LBB277_155
ktcc_LBB277_137:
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
        jne ktcc_LBB277_71
        mov rdx, rcx
        neg rdx
        cmp ebx, 45
        cmovne rdx, rcx
        lea rcx, [rax - 80]
        mov qword[vtop], rcx
        add qword[rax - 48], rdx
        jmp ktcc_LBB277_152
ktcc_LBB277_139:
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
        jmp ktcc_LBB277_71
ktcc_LBB277_140:
        mov r15d, 224
        jmp ktcc_LBB277_147
ktcc_LBB277_141:
        push 16
        jmp ktcc_LBB277_155
ktcc_LBB277_142:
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
        jmp ktcc_LBB277_150
ktcc_LBB277_143:
        push 24
        jmp ktcc_LBB277_155
ktcc_LBB277_144:
        mov r15d, 248
        jmp ktcc_LBB277_147
ktcc_LBB277_145:
        push 8
        jmp ktcc_LBB277_155
ktcc_LBB277_146:
        mov r15d, 232
ktcc_LBB277_147:
        cmp ax, 48
        jne ktcc_LBB277_149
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
        jmp ktcc_LBB277_151
ktcc_LBB277_149:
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
ktcc_LBB277_150:
        call o
ktcc_LBB277_151:
        add qword[vtop], -80
ktcc_LBB277_152:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ktcc_LBB277_153:
        push 32
        jmp ktcc_LBB277_155
ktcc_LBB277_154:
        push 48
ktcc_LBB277_155:
        pop r15
ktcc_LBB277_156:
        cmp ax, 48
        jne ktcc_LBB277_161
        test r14d, r14d
        je ktcc_LBB277_159
        mov rax, qword[r12 + 32]
        movsxd rcx, eax
        cmp rcx, rax
        jne ktcc_LBB277_161
ktcc_LBB277_159:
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
        jne ktcc_LBB277_162
        mov ecx, 131
        call orex
        mov edi, r15d
        call o
        mov edi, r12d
        call g
        jmp ktcc_LBB277_163
ktcc_LBB277_161:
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
        jmp ktcc_LBB277_163
ktcc_LBB277_162:
        mov ecx, 129
        call orex
        mov edi, r15d
        mov esi, r12d
        call oad
ktcc_LBB277_163:
        mov rax, qword[vtop]
        lea rcx, [rax - 80]
        mov qword[vtop], rcx
        lea ecx, [rbx - 146]
        cmp ecx, 13
        ja ktcc_LBB277_152
        mov word[rax - 64], 51
        mov ecx, ebx
        mov qword[rax - 48], rcx
        jmp ktcc_LBB277_152
ktcc_LBB277_165:
        push 1
        pop rcx
        jmp ktcc_LBB277_92
ktcc_LBB277_166:
        lea rdi, [ktcc_L_str_290]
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
        je ktcc_LBB278_1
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
        jne ktcc_LBB278_4
        mov edi, r14d
        pop rbx
        pop r14
        pop rbp
        jmp gv
ktcc_LBB278_1:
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
        jne ktcc_LBB278_4
        call vswap
        mov edi, ebx
        call gv
        pop rbx
        pop r14
        pop rbp
        jmp vswap
ktcc_LBB278_4:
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
        jne ktcc_LBB280_2
        mov rax, qword[vtop]
        mov eax, dword[rax]
        and eax, 15
        xor ebx, ebx
        cmp eax, 12
        sete bl
        shl ebx, 5
        sub ebx, ecx
        add ebx, 32
        mov edi, ebx
        call vpushi
        push 1
        pop rdi
        call gen_op
        mov rax, qword[vtop]
        and dword[rax], -17
        push 2
        jmp ktcc_LBB280_3
ktcc_LBB280_2:
        push -1
        pop rbx
        shl ebx, cl
        not ebx
        push 38
ktcc_LBB280_3:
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
        je ktcc_LBB281_8
        cmp eax, 8
        jne ktcc_LBB281_12
        push 2
        pop rdi
        call gv
        cmp r14d, 10
        je ktcc_LBB281_6
        cmp r14d, 9
        jne ktcc_LBB281_17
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
        jmp ktcc_LBB281_5
ktcc_LBB281_8:
        push 2
        pop rdi
        call gv
        cmp r14d, 10
        je ktcc_LBB281_11
        cmp r14d, 8
        jne ktcc_LBB281_17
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
ktcc_LBB281_5:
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
ktcc_LBB281_12:
        mov edi, 128
        call gv
        push 2
        pop rdi
        call get_reg
        mov ebx, eax
        cmp r14d, 8
        je ktcc_LBB281_15
        cmp r14d, 9
        jne ktcc_LBB281_17
        mov edi, -266052387
        call o
        mov edi, 1052658
        jmp ktcc_LBB281_16
ktcc_LBB281_6:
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
        jmp ktcc_LBB281_7
ktcc_LBB281_11:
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
ktcc_LBB281_7:
        call o
        mov rax, qword[vtop]
        mov word[rax + 16], 24
        jmp ktcc_LBB281_17
ktcc_LBB281_15:
        mov edi, -266052391
        call o
        mov edi, 1052659
ktcc_LBB281_16:
        call o
        mov eax, ebx
        and eax, 7
        lea edi, [8*rax + 68]
        call o
        mov edi, 61476
        call o
        mov rax, qword[vtop]
        mov word[rax + 16], bx
ktcc_LBB281_17:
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
        jle ktcc_LBB284_2
        push 10
        pop rdi
        call fputc
        mov rsi, qword[kt_file]
        inc dword[rsi + 36]
        mov rdi, qword[tcc_state]
        call pp_line
ktcc_LBB284_2:
        test r14d, r14d
        lea rax, [ktcc_L_str_299]
        lea rdi, [ktcc_L_str_300]
        cmovne rdi, rax
        call fputs
        xor r15d, r15d
ktcc_LBB284_3:
        movzx edi, byte[rbx]
        cmp edi, 92
        jne ktcc_LBB284_5
        mov rax, qword[kt_file]
        mov qword[rax], rbx
        call handle_eob
        mov edi, eax
        mov rax, qword[kt_file]
        mov rbx, qword[rax]
ktcc_LBB284_5:
        cmp edi, 42
        je ktcc_LBB284_9
        cmp edi, -1
        je ktcc_LBB284_7
        test r14d, r14d
        jne ktcc_LBB284_13
        cmp edi, 47
        jne ktcc_LBB284_13
        test r15d, r15d
        jne ktcc_LBB284_17
ktcc_LBB284_13:
        xor r15d, r15d
        cmp edi, 10
        jne ktcc_LBB284_16
        test r14d, r14d
        jne ktcc_LBB284_18
        mov rax, qword[kt_file]
        inc dword[rax + 32]
        jmp ktcc_LBB284_16
ktcc_LBB284_9:
        inc r15d
ktcc_LBB284_16:
        call fputc
        inc rbx
        jmp ktcc_LBB284_3
ktcc_LBB284_7:
        test r14d, r14d
        jne ktcc_LBB284_18
        lea rdi, [ktcc_L_str_301]
        xor eax, eax
        call tcc_error
ktcc_LBB284_17:
        push 47
        pop rdi
        call fputc
        inc rbx
        mov rax, qword[kt_file]
        mov ecx, dword[rax + 32]
        mov dword[rax + 36], ecx
ktcc_LBB284_18:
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
ktcc_LBB285_1:
        mov rdi, r12
        call cstr_new
        mov rbx, r14
ktcc_LBB285_2:
        movzx eax, byte[rbx]
        cmp eax, 123
        je ktcc_LBB285_6
        test eax, eax
        je ktcc_LBB285_11
        cmp eax, 58
        je ktcc_LBB285_11
        jmp ktcc_LBB285_5
ktcc_LBB285_6:
        mov cl, byte[rbx + 1]
        test cl, cl
        je ktcc_LBB285_5
        cmp byte[rbx + 2], 125
        jne ktcc_LBB285_5
        add rbx, 2
        cmp cl, 66
        jne ktcc_LBB285_10
        mov rsi, qword[r15 + 32]
        mov rdi, r12
        mov edx, r13d
        call cstr_cat
        jmp ktcc_LBB285_10
ktcc_LBB285_5:
        movsx esi, al
        mov rdi, r12
        call cstr_ccat
ktcc_LBB285_10:
        inc rbx
        jmp ktcc_LBB285_2
ktcc_LBB285_11:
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
        jne ktcc_LBB285_1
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
ktcc_LBB287_1:
        test eax, eax
        je ktcc_LBB287_5
        mov rdi, qword[r15]
        test rdi, rdi
        je ktcc_LBB287_4
        call free
        mov eax, dword[r14]
ktcc_LBB287_4:
        add r15, 8
        dec eax
        mov dword[r14], eax
        jmp ktcc_LBB287_1
ktcc_LBB287_5:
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
ktcc_LBB288_1:
        cmp r14, rbx
        je ktcc_LBB288_8
        mov rdi, qword[r14 + 16]
        mov r15, qword[r14 + 48]
        test rdi, rdi
        je ktcc_LBB288_4
        call tok_str_free
ktcc_LBB288_4:
        movsxd rax, dword[r14]
        cmp rax, 256
        jl ktcc_LBB288_7
        cmp eax, dword[tok_ident]
        jge ktcc_LBB288_7
        mov rcx, qword[table_ident]
        mov rax, qword[rcx + 8*rax - 2048]
        and qword[rax + 8], 0
ktcc_LBB288_7:
        mov rax, qword[sym_free_first]
        mov qword[r14 + 40], rax
        mov qword[sym_free_first], r14
        mov r14, r15
        jmp ktcc_LBB288_1
ktcc_LBB288_8:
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
ktcc_LBB289_1:
        test rbx, rbx
        je ktcc_LBB289_2
        mov rdi, qword[rbx + 16]
        mov r14, qword[rbx + 40]
        call free
        mov rdi, rbx
        call free
        mov rbx, r14
        jmp ktcc_LBB289_1
ktcc_LBB289_2:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_copy:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r15, rsi
        mov r14, rdi
        mov ecx, dword[rdi + 8]
        lea edx, [rcx + rbx]
        mov rax, qword[rdi]
        cmp edx, dword[rdi + 12]
        jb ktcc_LBB290_2
        lea esi, [2*rdx + 2]
        mov dword[r14 + 12], esi
        mov rdi, rax
        call tcc_realloc
        mov qword[r14], rax
        mov ecx, dword[r14 + 8]
ktcc_LBB290_2:
        mov edi, ecx
        add rdi, rax
        mov edx, ebx
        mov rsi, r15
        call memcpy
        add ebx, dword[r14 + 8]
        mov dword[r14 + 8], ebx
        mov rax, qword[r14]
        mov byte[rax + rbx], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_put:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call strlen
        mov rdi, r14
        mov rsi, rbx
        mov edx, eax
        pop rbx
        pop r14
        pop rbp
        jmp cmm_copy
cmm_letter:
        push rbp
        mov rbp, rsp
        cmp edi, 95
        sete al
        lea ecx, [rdi - 65]
        cmp ecx, 26
        setb cl
        add edi, -97
        cmp edi, 26
        setb dl
        or dl, cl
        or dl, al
        movzx eax, dl
        pop rbp
        ret
cmm_name_end:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        dec rbx
ktcc_LBB293_1:
        movsx edi, byte[rbx + 1]
        inc rbx
        call cmm_ident
        test eax, eax
        jne ktcc_LBB293_1
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_space:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov rcx, 4294976000
ktcc_LBB294_1:
        movzx edx, byte[rax]
        cmp rdx, 32
        ja ktcc_LBB294_4
        bt rcx, rdx
        jae ktcc_LBB294_4
        inc rax
        jmp ktcc_LBB294_1
ktcc_LBB294_4:
        pop rbp
        ret
cmm_pop_objects:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
ktcc_LBB295_1:
        mov rdi, qword[r14]
        test rdi, rdi
        je ktcc_LBB295_4
        cmp dword[rdi + 28], ebx
        jb ktcc_LBB295_4
        mov rax, qword[rdi]
        mov qword[r14], rax
        call free
        jmp ktcc_LBB295_1
ktcc_LBB295_4:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_skip:
        push rbp
        mov rbp, rsp
ktcc_LBB296_1:
        call cmm_space
        lea rdi, [rax + 1]
        cmp byte[rax], 10
        je ktcc_LBB296_1
        pop rbp
        ret
cmm_word:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rsi
        mov rbx, rdi
        mov rdi, rsi
        call strlen
        mov r14d, eax
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r14
        call strncmp
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        jne ktcc_LBB297_2
        movsx edi, byte[rbx + r14]
        call cmm_ident
        xor eax, 1
ktcc_LBB297_2:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_token:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 96], r8
        mov dword[rbp - 80], ecx
        mov qword[rbp - 88], rdx
        mov r14, rsi
        mov qword[rbp - 56], rdi
        xor r15d, r15d
ktcc_LBB298_1:
        movsx edi, byte[r14 + r15 + 1]
        call cmm_ident
        inc r15
        test eax, eax
        jne ktcc_LBB298_1
        lea r12, [r14 + r15]
        mov rdi, r12
        call cmm_space
        mov r13, rax
        lea rsi, [ktcc_L_str_411]
        mov rdi, r14
        call cmm_word
        test eax, eax
        je ktcc_LBB298_7
        cmp byte[r13], 40
        jne ktcc_LBB298_7
        lea rbx, [r13 + 1]
        mov rdi, rbx
        call cmm_space
        cmp byte[rax], 41
        jne ktcc_LBB298_7
        lea rsi, [ktcc_L_str_412]
        mov rdi, qword[rbp - 56]
        jmp ktcc_LBB298_6
ktcc_LBB298_7:
        mov qword[rbp - 48], r13
        cmp dword[rbp - 80], 0
        jne ktcc_LBB298_20
        mov rax, qword[rbp - 96]
        cmp dword[rax], 0
        je ktcc_LBB298_9
ktcc_LBB298_20:
        lea rsi, [ktcc_L_str_413]
        mov rdi, r14
        call cmm_word
        test eax, eax
        mov r13, qword[rbp - 48]
        je ktcc_LBB298_23
        lea rsi, [ktcc_L_str_414]
        push 5
        pop rdx
        mov rdi, r13
        call strncmp
        test eax, eax
        je ktcc_LBB298_22
ktcc_LBB298_23:
        mov qword[rbp - 72], r12
        mov rdi, r14
        call cmm_object_type
        mov rbx, rax
        mov r12b, byte[r13]
        movsx edi, r12b
        call cmm_letter
        test eax, eax
        je ktcc_LBB298_34
        test rbx, rbx
        je ktcc_LBB298_25
ktcc_LBB298_27:
        push 32
        pop rdi
        call tcc_malloc
        mov r12, rax
        mov rcx, rbx
        mov qword[rbp - 64], rbx
        mov rbx, qword[rbp - 88]
        mov rax, qword[rbx]
        mov qword[r12], rax
        mov r13, qword[rbp - 48]
        mov qword[r12 + 16], r13
        mov qword[r12 + 8], rcx
        mov rdi, r13
        call cmm_name_end
        sub eax, r13d
        mov dword[r12 + 24], eax
        mov eax, dword[rbp - 80]
        mov dword[r12 + 28], eax
        mov qword[rbx], r12
        cmp qword[rbp - 64], 0
        je ktcc_LBB298_59
        lea rbx, [r13 - 1]
ktcc_LBB298_29:
        movsx edi, byte[rbx + 1]
        inc rbx
        call cmm_ident
        test eax, eax
        jne ktcc_LBB298_29
        mov rdi, rbx
        call cmm_space
        cmp byte[rax], 61
        jne ktcc_LBB298_33
        mov r12, rax
        lea rbx, [rax + 1]
        mov rdi, rbx
        call cmm_space
        lea rsi, [ktcc_L_str_10]
        mov rdi, rax
        call cmm_word
        test eax, eax
        je ktcc_LBB298_33
        sub r12d, r14d
        mov r15, qword[rbp - 56]
        mov rdi, r15
        mov rsi, r14
        mov edx, r12d
        call cmm_copy
        lea rsi, [ktcc_L_str_416]
        mov rdi, r15
ktcc_LBB298_6:
        call cmm_put
        mov rdi, rbx
        call cmm_space
        mov r13, rax
        inc r13
        jmp ktcc_LBB298_61
ktcc_LBB298_22:
        lea rsi, [ktcc_L_str_415]
        mov rdi, qword[rbp - 56]
        call cmm_put
        add r13, 5
        jmp ktcc_LBB298_61
ktcc_LBB298_25:
        mov rdi, r14
        call cmm_scalar
        test eax, eax
        je ktcc_LBB298_33
        mov rdi, qword[rbp - 48]
        call cmm_name_end
        mov rdi, rax
        call cmm_space
        cmp byte[rax], 91
        je ktcc_LBB298_27
ktcc_LBB298_33:
        mov rax, qword[rbp - 48]
        mov r12b, byte[rax]
ktcc_LBB298_34:
        cmp r12b, 46
        mov rdi, qword[rbp - 48]
        jne ktcc_LBB298_52
        mov rax, qword[rbp - 88]
        mov r13, qword[rax]
        inc rdi
        mov qword[rbp - 48], rdi
        call cmm_skip
        mov rbx, rax
        mov rdi, rax
        call cmm_name_end
        mov qword[rbp - 64], rax
        mov rdi, rax
        call cmm_skip
        mov qword[rbp - 80], rax
        mov qword[rbp - 88], rbx
        movsx edi, byte[rbx]
        call cmm_letter
        test eax, eax
        je ktcc_LBB298_45
        mov rax, qword[rbp - 80]
        cmp byte[rax], 40
        jne ktcc_LBB298_45
        mov rdi, r14
        call cmm_name_end
        mov rbx, rax
        sub rbx, r14
        mov r12d, ebx
ktcc_LBB298_38:
        test r13, r13
        je ktcc_LBB298_45
        cmp dword[r13 + 24], ebx
        jne ktcc_LBB298_62
        mov rsi, qword[r13 + 16]
        mov rdi, r14
        mov rdx, r12
        call memcmp
        test eax, eax
        je ktcc_LBB298_41
ktcc_LBB298_62:
        mov r13, qword[r13]
        jmp ktcc_LBB298_38
ktcc_LBB298_9:
        mov rdi, r14
        call cmm_scalar
        test eax, eax
        je ktcc_LBB298_20
        mov rax, qword[rbp - 48]
        movsx edi, byte[rax]
        call cmm_letter
        test eax, eax
        je ktcc_LBB298_20
        lea rsi, [ktcc_L_str_366]
        mov rdi, qword[rbp - 48]
        call cmm_word
        test eax, eax
        jne ktcc_LBB298_20
        mov rdi, qword[rbp - 48]
        call cmm_name_end
        mov rdi, rax
        call cmm_skip
        cmp byte[rax], 40
        jne ktcc_LBB298_20
        mov r13, rax
        mov qword[rbp - 72], r12
        mov rbx, rax
ktcc_LBB298_14:
        inc rbx
        mov rdi, rbx
        call cmm_skip
        mov rbx, rax
        movsx r12d, byte[rax]
        mov edi, r12d
        call cmm_ident
        test eax, eax
        jne ktcc_LBB298_14
        movzx eax, r12b
        cmp eax, 42
        je ktcc_LBB298_14
        cmp eax, 44
        je ktcc_LBB298_14
        cmp eax, 41
        mov r12, qword[rbp - 72]
        jne ktcc_LBB298_20
        mov rdi, rbx
        inc rdi
        mov qword[rbp - 64], rdi
        call cmm_skip
        cmp byte[rax], 123
        jne ktcc_LBB298_20
        mov rdi, qword[rbp - 56]
        mov rsi, r14
        mov rdx, r13
        mov rcx, rbx
        call cmm_signature
        mov r13, qword[rbp - 64]
        jmp ktcc_LBB298_61
ktcc_LBB298_41:
        mov rsi, qword[r13 + 8]
        test rsi, rsi
        je ktcc_LBB298_45
        mov r15, qword[rbp - 56]
        mov rdi, r15
        call cmm_put
        lea rsi, [ktcc_L_str_424]
        mov rdi, r15
        call cmm_put
        mov rsi, qword[rbp - 88]
        mov rdx, qword[rbp - 64]
        sub edx, esi
        mov rdi, r15
        call cmm_copy
        lea rsi, [ktcc_L_str_425]
        mov rdi, r15
        call cmm_put
        mov rdi, r15
        mov rsi, r14
        mov edx, ebx
        call cmm_copy
        mov rdi, qword[rbp - 80]
        inc rdi
        mov r13, rdi
        call cmm_skip
        cmp byte[rax], 41
        je ktcc_LBB298_44
        lea rsi, [ktcc_L_str_77]
        mov rdi, r15
        call cmm_put
ktcc_LBB298_44:
        mov rax, qword[rbp - 96]
        inc dword[rax]
        jmp ktcc_LBB298_61
ktcc_LBB298_45:
        lea rsi, [ktcc_L_str_417]
        mov rdi, r14
        call cmm_word
        test eax, eax
        mov r13, qword[rbp - 48]
        je ktcc_LBB298_47
        lea rsi, [ktcc_L_str_418]
        mov rdi, r13
        call cmm_word
        test eax, eax
        jne ktcc_LBB298_58
ktcc_LBB298_47:
        lea rsi, [ktcc_L_str_419]
        mov rdi, r14
        call cmm_word
        test eax, eax
        je ktcc_LBB298_49
        lea rsi, [ktcc_L_str_418]
        mov rdi, r13
        call cmm_word
        test eax, eax
        jne ktcc_LBB298_58
ktcc_LBB298_49:
        lea rsi, [ktcc_L_str_420]
        mov rdi, r14
        call cmm_word
        test eax, eax
        je ktcc_LBB298_51
        lea rsi, [ktcc_L_str_421]
        mov rdi, r13
        call cmm_word
        test eax, eax
        jne ktcc_LBB298_58
ktcc_LBB298_51:
        lea rsi, [ktcc_L_str_413]
        mov rdi, r14
        call cmm_word
        test eax, eax
        je ktcc_LBB298_52
        lea rsi, [ktcc_L_str_422]
        mov rdi, r13
        call cmm_word
        test eax, eax
        jne ktcc_LBB298_58
        lea rsi, [ktcc_L_str_423]
        mov rdi, r13
        call cmm_word
        test eax, eax
        je ktcc_LBB298_52
ktcc_LBB298_58:
        mov r12, qword[rbp - 56]
        mov rdi, r12
        mov rsi, r14
        mov edx, r15d
        call cmm_copy
        lea rsi, [ktcc_L_str_424]
        mov rdi, r12
        call cmm_put
        jmp ktcc_LBB298_61
ktcc_LBB298_52:
        xor ecx, ecx
        lea rbx, [cmm_token.words]
ktcc_LBB298_53:
        lea r12, [rcx + 16]
        cmp r12d, 208
        je ktcc_LBB298_59
        mov rsi, qword[rcx + rbx]
        mov rdi, r14
        call cmm_word
        mov rcx, r12
        test eax, eax
        je ktcc_LBB298_53
        mov rsi, qword[r12 + rbx - 8]
        mov rdi, qword[rbp - 56]
        call cmm_put
        jmp ktcc_LBB298_60
ktcc_LBB298_59:
        mov rdi, qword[rbp - 56]
        mov rsi, r14
        mov edx, r15d
        call cmm_copy
ktcc_LBB298_60:
        mov r13, qword[rbp - 72]
ktcc_LBB298_61:
        mov rax, r13
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_skip_literal:
        push rbp
        mov rbp, rsp
        mov cl, byte[rdi]
ktcc_LBB299_1:
        mov rax, rdi
        mov dl, byte[rdi + 1]
        test dl, dl
        je ktcc_LBB299_6
        cmp dl, cl
        je ktcc_LBB299_6
        lea rdi, [rax + 1]
        cmp dl, 92
        jne ktcc_LBB299_1
        cmp byte[rax + 2], 0
        je ktcc_LBB299_1
        add rax, 2
        mov rdi, rax
        jmp ktcc_LBB299_1
ktcc_LBB299_6:
        test dl, dl
        je ktcc_LBB299_8
        add rax, 2
        pop rbp
        ret
ktcc_LBB299_8:
        lea rdi, [ktcc_L_str_362]
        xor eax, eax
        call tcc_error
cmm_scalar:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        xor ecx, ecx
        lea r14, [cmm_scalar.types]
ktcc_LBB300_1:
        mov r15, rcx
        cmp rcx, 80
        je ktcc_LBB300_3
        mov rsi, qword[r15 + r14]
        mov rdi, rbx
        call cmm_word
        lea rcx, [r15 + 8]
        test eax, eax
        je ktcc_LBB300_1
ktcc_LBB300_3:
        xor eax, eax
        cmp r15, 80
        setne al
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_ident:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call cmm_letter
        add ebx, -48
        cmp ebx, 10
        setb cl
        or cl, al
        movzx eax, cl
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_signature:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rcx
        mov r12, rdx
        mov r13, rsi
        mov qword[rbp - 48], rdi
        xor r14d, r14d
ktcc_LBB302_1:
        inc r12
        mov rdi, r12
        call cmm_skip
        cmp rax, rbx
        jae ktcc_LBB302_14
        mov r15, rax
        mov r12, rax
ktcc_LBB302_3:
        cmp r12, rbx
        jae ktcc_LBB302_6
        cmp byte[r12], 44
        je ktcc_LBB302_6
        inc r12
        jmp ktcc_LBB302_3
ktcc_LBB302_6:
        mov rdi, r15
        call cmm_scalar
        test eax, eax
        je ktcc_LBB302_8
        mov r14, r15
        jmp ktcc_LBB302_13
ktcc_LBB302_8:
        test r14, r14
        jne ktcc_LBB302_10
ktcc_LBB302_9:
        xor r14d, r14d
ktcc_LBB302_13:
        cmp r12, rbx
        jne ktcc_LBB302_1
        jmp ktcc_LBB302_14
ktcc_LBB302_10:
        movsx edi, byte[r15]
        call cmm_letter
        test eax, eax
        je ktcc_LBB302_9
        mov rdi, r15
        call cmm_name_end
        mov rdi, rax
        call cmm_skip
        cmp r12, rax
        jne ktcc_LBB302_9
        mov edx, r15d
        sub edx, r13d
        mov rsi, r13
        mov r13, qword[rbp - 48]
        mov rdi, r13
        call cmm_copy
        mov rdi, r14
        call cmm_name_end
        sub eax, r14d
        mov rdi, r13
        mov rsi, r14
        mov edx, eax
        call cmm_copy
        mov rdi, r13
        lea rsi, [ktcc_L_str_154]
        call cmm_put
        mov r13, r15
        jmp ktcc_LBB302_13
ktcc_LBB302_14:
        sub ebx, r13d
        inc ebx
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        mov edx, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp cmm_copy
cmm_object_type:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        xor r15d, r15d
        lea r12, [cmm_objects]
ktcc_LBB303_1:
        cmp r15, 40
        je ktcc_LBB303_2
        mov r14, qword[r15 + r12]
        mov rdi, rbx
        mov rsi, r14
        call cmm_word
        add r15, 8
        test eax, eax
        je ktcc_LBB303_1
        jmp ktcc_LBB303_4
ktcc_LBB303_2:
        xor r14d, r14d
ktcc_LBB303_4:
        mov rax, r14
        pop rbx
        pop r12
        pop r14
        pop r15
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
        lea rsi, [ktcc_L_str_446]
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
        lea rax, [ktcc_L_str_447]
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
        db 47,79,80,65,84,72,61,0
ktcc_L_str_18:
        db 45,79,80,65,84,72,61,0
ktcc_L_str_19:
        db 109,105,115,115,105,110,103,32,47,79,80,65,84,72,32,100,101,115,116,105,110,97,116,105,111,110,0
ktcc_L_str_20:
        db 116,111,111,32,109,97,110,121,32,115,111,117,114,99,101,32,102,105,108,101,115,0
ktcc_L_str_21:
        db 111,73,68,85,0
ktcc_L_str_22:
        db 109,105,115,115,105,110,103,32,97,114,103,117,109,101,110,116,32,102,111,114,32,39,37,115,39,0
ktcc_L_str_23:
        db 45,118,0
ktcc_L_str_24:
        db 45,87,97,108,108,0
ktcc_L_str_25:
        db 45,87,101,114,114,111,114,0
ktcc_L_str_26:
        db 45,119,0
ktcc_L_str_27:
        db 45,104,0
ktcc_L_str_28:
        db 45,45,104,101,108,112,0
ktcc_L_str_29:
        db 117,110,115,117,112,112,111,114,116,101,100,32,111,112,116,105,111,110,32,39,37,115,39,0
ktcc_L_str_30:
        db 67,45,45,32,102,111,114,32,75,111,108,105,98,114,105,79,83,54,52,32,120,56,54,45,54,52,13,10,99,109,109,32,91,45,73,32,100,105,114,93,32,91,45,68,32,110,97,109,101,61,118,97,108,117,101,93,32,91,45,111,32,111,117,116,112,117,116,93,32,115,111,117,114,99,101,46,99,13,10,99,109,109,32,45,111,32,47,100,101,109,111,46,98,105,110,32,47,107,111,108,105,98,114,105,111,115,47,100,101,118,101,108,111,112,47,99,45,45,47,116,101,109,112,108,97,116,101,47,116,46,99,13,10,0
ktcc_L_str_31:
        db 84,105,110,121,67,67,32,48,46,57,46,50,54,32,102,111,114,32,75,111,108,105,98,114,105,79,83,54,52,32,120,56,54,45,54,52,13,10,116,99,99,32,91,45,73,32,100,105,114,93,32,91,45,68,32,110,97,109,101,61,118,97,108,117,101,93,32,91,45,85,32,110,97,109,101,93,32,91,45,111,32,111,117,116,112,117,116,93,32,102,105,108,101,46,99,32,46,46,46,13,10,116,99,99,32,45,111,32,47,104,101,108,108,111,46,98,105,110,32,47,107,111,108,105,98,114,105,111,115,47,100,101,118,101,108,111,112,47,116,99,99,47,104,101,108,108,111,46,99,13,10,0
ktcc_L_str_32:
        db 46,98,105,110,0
ktcc_L_str_33:
        db 101,120,112,101,99,116,101,100,32,111,110,101,32,67,45,45,32,115,111,117,114,99,101,32,102,105,108,101,0
ktcc_L_str_34:
        db 47,75,79,76,73,66,82,73,79,83,47,68,69,86,69,76,79,80,47,84,67,67,47,73,78,67,76,85,68,69,0
ktcc_L_str_35:
        db 111,117,116,112,117,116,32,119,111,117,108,100,32,114,101,112,108,97,99,101,32,116,104,101,32,105,110,112,117,116,0
ktcc_L_str_36:
        db 99,97,110,110,111,116,32,111,112,101,110,32,39,37,115,39,0
        align 16
runtime_source:
        db 47,42,32,84,104,105,115,32,115,111,117,114,99,101,32,105,115,32,99,111,109,112,105,108,101,100,32,98,121,32,116,104,101,32,103,117,101,115,116,32,99,111,109,112,105,108,101,114,32,116,111,103,101,116,104,101,114,32,119,105,116,104,32,116,104,101,32,105,110,112,117,116,115,46,32,42,47,10,116,121,112,101,100,101,102,32,117,110,115,105,103,110,101,100,32,108,111,110,103,32,115,105,122,101,95,116,59,10,108,111,110,103,32,107,54,52,95,99,97,108,108,40,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,41,59,10,118,111,105,100,32,101,120,105,116,40,105,110,116,32,115,116,97,116,117,115,41,32,123,32,107,54,52,95,99,97,108,108,40,48,44,115,116,97,116,117,115,44,48,44,48,44,48,41,59,32,102,111,114,32,40,59,59,41,32,123,125,32,125,10,118,111,105,100,32,42,109,97,108,108,111,99,40,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,108,111,110,103,32,112,61,107,54,52,95,99,97,108,108,40,49,48,44,52,56,44,110,44,48,44,48,41,59,10,32,32,32,32,114,101,116,117,114,110,32,112,62,48,63,40,118,111,105,100,32,42,41,112,58,48,59,10,125,10,118,111,105,100,32,102,114,101,101,40,118,111,105,100,32,42,112,41,32,123,32,105,102,32,40,112,41,32,107,54,52,95,99,97,108,108,40,49,48,44,52,57,44,40,108,111,110,103,41,112,44,48,44,48,41,59,32,125,10,118,111,105,100,32,42,114,101,97,108,108,111,99,40,118,111,105,100,32,42,112,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,108,111,110,103,32,118,61,107,54,52,95,99,97,108,108,40,49,48,44,53,48,44,40,108,111,110,103,41,112,44,110,44,48,41,59,10,32,32,32,32,114,101,116,117,114,110,32,118,62,48,63,40,118,111,105,100,32,42,41,118,58,48,59,10,125,10,118,111,105,100,32,42,109,101,109,115,101,116,40,118,111,105,100,32,42,100,115,116,44,105,110,116,32,99,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,99,104,97,114,32,42,100,61,100,115,116,59,10,32,32,32,32,119,104,105,108,101,40,110,45,45,41,32,42,100,43,43,61,99,59,10,32,32,32,32,114,101,116,117,114,110,32,100,115,116,59,10,125,10,118,111,105,100,32,42,109,101,109,99,112,121,40,118,111,105,100,32,42,100,115,116,44,99,111,110,115,116,32,118,111,105,100,32,42,115,114,99,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,99,104,97,114,32,42,100,61,100,115,116,59,10,32,32,32,32,99,111,110,115,116,32,99,104,97,114,32,42,115,61,115,114,99,59,10,32,32,32,32,119,104,105,108,101,40,110,45,45,41,32,42,100,43,43,61,42,115,43,43,59,10,32,32,32,32,114,101,116,117,114,110,32,100,115,116,59,10,125,10,118,111,105,100,32,42,109,101,109,109,111,118,101,40,118,111,105,100,32,42,100,115,116,44,99,111,110,115,116,32,118,111,105,100,32,42,115,114,99,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,99,104,97,114,32,42,100,61,100,115,116,59,10,32,32,32,32,99,111,110,115,116,32,99,104,97,114,32,42,115,61,115,114,99,59,10,32,32,32,32,105,102,32,40,100,60,115,41,32,114,101,116,117,114,110,32,109,101,109,99,112,121,40,100,44,115,44,110,41,59,10,32,32,32,32,119,104,105,108,101,40,110,41,32,123,110,45,45,59,100,91,110,93,61,115,91,110,93,59,125,10,32,32,32,32,114,101,116,117,114,110,32,100,115,116,59,10,125,10,115,105,122,101,95,116,32,115,116,114,108,101,110,40,99,111,110,115,116,32,99,104,97,114,32,42,115,41,32,123,115,105,122,101,95,116,32,110,61,48,59,119,104,105,108,101,40,115,91,110,93,41,32,110,43,43,59,114,101,116,117,114,110,32,110,59,125,10,105,110,116,32,115,116,114,99,109,112,40,99,111,110,115,116,32,99,104,97,114,32,42,97,44,99,111,110,115,116,32,99,104,97,114,32,42,98,41,32,123,10,32,32,32,32,119,104,105,108,101,40,42,97,38,38,42,97,61,61,42,98,41,32,123,97,43,43,59,98,43,43,59,125,10,32,32,32,32,114,101,116,117,114,110,32,40,117,110,115,105,103,110,101,100,32,99,104,97,114,41,42,97,45,40,117,110,115,105,103,110,101,100,32,99,104,97,114,41,42,98,59,10,125,10,99,104,97,114,32,42,115,116,114,99,112,121,40,99,104,97,114,32,42,100,44,99,111,110,115,116,32,99,104,97,114,32,42,115,41,32,123,114,101,116,117,114,110,32,109,101,109,99,112,121,40,100,44,115,44,115,116,114,108,101,110,40,115,41,43,49,41,59,125,10,105,110,116,32,107,54,52,95,119,114,105,116,101,40,99,111,110,115,116,32,99,104,97,114,32,42,112,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,119,104,105,108,101,40,110,41,32,123,10,32,32,32,32,32,32,32,32,108,111,110,103,32,114,61,107,54,52,95,99,97,108,108,40,49,52,44,49,44,40,108,111,110,103,41,112,44,110,62,53,49,50,63,53,49,50,58,110,44,48,41,59,10,32,32,32,32,32,32,32,32,105,102,40,114,60,61,48,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,112,43,61,114,59,110,45,61,114,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,47,42,32,71,117,101,115,116,32,115,116,100,105,111,46,32,69,97,99,104,32,115,116,114,101,97,109,32,111,119,110,115,32,97,32,98,121,116,101,32,112,111,115,105,116,105,111,110,32,97,110,100,32,97,32,99,111,112,121,32,111,102,32,105,116,115,32,112,97,116,104,46,10,32,32,32,70,105,108,101,32,114,101,97,100,115,47,119,114,105,116,101,115,32,103,111,32,100,105,114,101,99,116,108,121,32,116,111,32,83,89,83,95,77,85,84,65,84,69,46,32,78,111,32,117,115,101,114,32,98,117,102,102,101,114,32,110,101,101,100,115,32,97,32,102,108,117,115,104,46,32,42,47,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,75,54,52,70,105,108,101,32,123,10,32,32,32,32,117,110,115,105,103,110,101,100,32,102,108,97,103,115,59,10,32,32,32,32,105,110,116,32,101,111,102,44,32,101,114,114,111,114,59,10,32,32,32,32,108,111,110,103,32,112,111,115,44,32,103,101,110,101,114,97,116,105,111,110,59,10,32,32,32,32,99,104,97,114,32,112,97,116,104,91,93,59,10,125,32,70,73,76,69,59,10,101,110,117,109,32,123,32,82,68,61,49,44,32,87,82,61,50,44,32,65,80,80,61,52,44,32,67,79,78,61,56,32,125,59,10,115,116,97,116,105,99,32,70,73,76,69,32,99,111,110,115,111,108,101,95,105,110,61,123,82,68,124,67,79,78,125,44,32,99,111,110,115,111,108,101,95,111,117,116,61,123,87,82,124,67,79,78,125,44,32,99,111,110,115,111,108,101,95,101,114,114,61,123,87,82,124,67,79,78,125,59,10,70,73,76,69,32,42,115,116,100,105,110,61,38,99,111,110,115,111,108,101,95,105,110,44,32,42,115,116,100,111,117,116,61,38,99,111,110,115,111,108,101,95,111,117,116,44,32,42,115,116,100,101,114,114,61,38,99,111,110,115,111,108,101,95,101,114,114,59,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,123,32,108,111,110,103,32,115,116,97,116,117,115,59,32,115,105,122,101,95,116,32,98,121,116,101,115,59,32,125,32,84,114,97,110,115,102,101,114,59,10,101,120,116,101,114,110,32,84,114,97,110,115,102,101,114,32,107,54,52,95,99,97,108,108,54,40,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,41,59,10,101,120,116,101,114,110,32,108,111,110,103,32,107,54,52,95,103,101,110,101,114,97,116,105,111,110,40,118,111,105,100,41,59,10,10,115,116,97,116,105,99,32,84,114,97,110,115,102,101,114,32,102,105,108,101,95,99,97,108,108,40,70,73,76,69,32,42,102,44,108,111,110,103,32,111,112,44,99,111,110,115,116,32,118,111,105,100,32,42,98,117,102,44,115,105,122,101,95,116,32,108,101,110,103,116,104,41,32,123,10,32,32,32,32,47,42,32,82,57,32,105,115,32,97,32,98,121,116,101,32,111,102,102,115,101,116,32,111,110,108,121,32,102,111,114,32,112,111,115,105,116,105,111,110,101,100,32,73,47,79,46,32,71,69,84,95,66,68,70,69,32,117,115,101,115,32,105,116,10,32,32,32,32,32,32,32,102,111,114,32,102,105,108,101,110,97,109,101,32,101,110,99,111,100,105,110,103,32,97,110,100,32,114,101,106,101,99,116,115,32,97,32,99,117,114,114,101,110,116,32,112,111,115,105,116,105,111,110,32,97,98,111,118,101,32,51,46,32,42,47,10,32,32,32,32,108,111,110,103,32,111,102,102,115,101,116,61,40,111,112,61,61,49,56,32,124,124,32,111,112,61,61,51,49,41,63,102,45,62,112,111,115,58,48,59,10,32,32,32,32,114,101,116,117,114,110,32,107,54,52,95,99,97,108,108,54,40,49,49,44,111,112,124,40,49,85,76,60,60,51,50,41,44,40,108,111,110,103,41,102,45,62,112,97,116,104,44,40,108,111,110,103,41,98,117,102,44,108,101,110,103,116,104,44,102,45,62,103,101,110,101,114,97,116,105,111,110,44,111,102,102,115,101,116,41,59,10,125,10,115,116,97,116,105,99,32,108,111,110,103,32,102,105,108,101,95,115,105,122,101,40,70,73,76,69,32,42,102,41,32,123,10,32,32,32,32,47,42,32,79,114,105,103,105,110,97,108,32,55,48,46,53,32,109,101,116,97,100,97,116,97,44,32,52,48,32,98,121,116,101,115,32,119,105,116,104,32,97,32,54,52,45,98,105,116,32,115,105,122,101,32,97,116,32,111,102,102,115,101,116,32,51,50,46,32,42,47,10,32,32,32,32,117,110,115,105,103,110,101,100,32,108,111,110,103,32,105,110,102,111,91,53,93,59,10,32,32,32,32,84,114,97,110,115,102,101,114,32,114,61,102,105,108,101,95,99,97,108,108,40,102,44,51,52,44,105,110,102,111,44,115,105,122,101,111,102,40,105,110,102,111,41,41,59,10,32,32,32,32,105,102,40,114,46,115,116,97,116,117,115,32,124,124,32,40,105,110,102,111,91,48,93,38,49,54,41,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,114,101,116,117,114,110,32,40,108,111,110,103,41,105,110,102,111,91,52,93,59,10,125,10,70,73,76,69,32,42,102,111,112,101,110,40,99,111,110,115,116,32,99,104,97,114,32,42,110,97,109,101,44,99,111,110,115,116,32,99,104,97,114,32,42,109,111,100,101,41,32,123,10,32,32,32,32,105,102,40,33,110,97,109,101,32,124,124,32,33,42,110,97,109,101,32,124,124,32,33,109,111,100,101,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,99,104,97,114,32,109,61,42,109,111,100,101,43,43,59,10,32,32,32,32,105,102,40,109,33,61,39,114,39,32,38,38,32,109,33,61,39,119,39,32,38,38,32,109,33,61,39,97,39,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,105,110,116,32,112,108,117,115,61,48,44,101,120,99,108,117,115,105,118,101,61,48,44,98,105,110,97,114,121,61,48,59,10,32,32,32,32,102,111,114,40,59,42,109,111,100,101,59,109,111,100,101,43,43,41,32,123,10,32,32,32,32,32,32,32,32,105,102,40,42,109,111,100,101,61,61,39,43,39,32,38,38,32,33,112,108,117,115,41,32,112,108,117,115,61,49,59,10,32,32,32,32,32,32,32,32,101,108,115,101,32,105,102,40,42,109,111,100,101,61,61,39,98,39,32,38,38,32,33,98,105,110,97,114,121,41,32,98,105,110,97,114,121,61,49,59,10,32,32,32,32,32,32,32,32,101,108,115,101,32,105,102,40,42,109,111,100,101,61,61,39,120,39,32,38,38,32,109,61,61,39,119,39,32,38,38,32,33,101,120,99,108,117,115,105,118,101,41,32,101,120,99,108,117,115,105,118,101,61,49,59,10,32,32,32,32,32,32,32,32,101,108,115,101,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,125,10,32,32,32,32,99,104,97,114,32,99,119,100,91,52,48,57,54,93,59,10,32,32,32,32,115,105,122,101,95,116,32,112,114,101,102,105,120,61,48,44,110,61,115,116,114,108,101,110,40,110,97,109,101,41,59,10,32,32,32,32,105,102,40,42,110,97,109,101,33,61,39,47,39,41,32,123,10,32,32,32,32,32,32,32,32,105,102,40,107,54,52,95,99,97,108,108,40,49,48,44,55,53,44,40,108,111,110,103,41,99,119,100,44,115,105,122,101,111,102,40,99,119,100,41,44,48,41,60,48,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,32,32,32,32,112,114,101,102,105,120,61,115,116,114,108,101,110,40,99,119,100,41,59,10,32,32,32,32,32,32,32,32,105,102,40,33,112,114,101,102,105,120,32,124,124,32,112,114,101,102,105,120,62,61,115,105,122,101,111,102,40,99,119,100,41,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,32,32,32,32,105,102,40,99,119,100,91,112,114,101,102,105,120,45,49,93,33,61,39,47,39,41,32,99,119,100,91,112,114,101,102,105,120,43,43,93,61,39,47,39,59,10,32,32,32,32,125,10,32,32,32,32,105,102,40,110,62,61,52,48,57,54,45,112,114,101,102,105,120,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,70,73,76,69,32,42,102,61,109,97,108,108,111,99,40,115,105,122,101,111,102,40,70,73,76,69,41,43,112,114,101,102,105,120,43,110,43,49,41,59,10,32,32,32,32,105,102,40,33,102,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,109,101,109,99,112,121,40,102,45,62,112,97,116,104,44,99,119,100,44,112,114,101,102,105,120,41,59,10,32,32,32,32,109,101,109,99,112,121,40,102,45,62,112,97,116,104,43,112,114,101,102,105,120,44,110,97,109,101,44,110,43,49,41,59,10,32,32,32,32,102,45,62,103,101,110,101,114,97,116,105,111,110,61,107,54,52,95,103,101,110,101,114,97,116,105,111,110,40,41,59,10,32,32,32,32,102,45,62,102,108,97,103,115,61,112,108,117,115,63,40,82,68,124,87,82,41,58,40,109,61,61,39,114,39,63,82,68,58,87,82,41,59,10,32,32,32,32,102,45,62,101,114,114,111,114,61,102,45,62,101,111,102,61,48,59,10,32,32,32,32,102,45,62,112,111,115,61,48,59,10,32,32,32,32,105,102,40,109,61,61,39,119,39,41,32,123,10,32,32,32,32,32,32,32,32,105,102,40,102,105,108,101,95,99,97,108,108,40,102,44,101,120,99,108,117,115,105,118,101,63,53,58,51,54,44,34,34,44,48,41,46,115,116,97,116,117,115,41,32,103,111,116,111,32,102,97,105,108,101,100,59,10,32,32,32,32,125,32,101,108,115,101,32,123,10,32,32,32,32,32,32,32,32,108,111,110,103,32,115,105,122,101,61,102,105,108,101,95,115,105,122,101,40,102,41,59,10,32,32,32,32,32,32,32,32,105,102,40,115,105,122,101,60,48,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,47,42,32,69,120,99,108,117,115,105,118,101,32,99,114,101,97,116,105,111,110,32,99,97,110,110,111,116,32,116,114,117,110,99,97,116,101,32,97,110,32,105,110,97,99,99,101,115,115,105,98,108,101,32,102,105,108,101,46,32,42,47,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,109,33,61,39,97,39,32,124,124,32,102,105,108,101,95,99,97,108,108,40,102,44,53,44,34,34,44,48,41,46,115,116,97,116,117,115,41,32,103,111,116,111,32,102,97,105,108,101,100,59,10,32,32,32,32,32,32,32,32,32,32,32,32,115,105,122,101,61,48,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,40,109,61,61,39,97,39,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,102,45,62,102,108,97,103,115,124,61,65,80,80,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,33,112,108,117,115,41,32,102,45,62,112,111,115,61,115,105,122,101,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,102,59,10,102,97,105,108,101,100,58,10,32,32,32,32,102,114,101,101,40,102,41,59,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,105,110,116,32,102,99,108,111,115,101,40,70,73,76,69,32,42,102,41,32,123,10,32,32,32,32,105,102,40,33,102,32,124,124,32,40,102,45,62,102,108,97,103,115,38,67,79,78,41,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,102,114,101,101,40,102,41,59,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,105,110,116,32,102,102,108,117,115,104,40,70,73,76,69,32,42,102,41,32,123,32,114,101,116,117,114,110,32,48,59,32,125,10,105,110,116,32,102,101,111,102,40,70,73,76,69,32,42,102,41,32,123,32,114,101,116,117,114,110,32,102,45,62,101,111,102,59,32,125,10,105,110,116,32,102,101,114,114,111,114,40,70,73,76,69,32,42,102,41,32,123,32,114,101,116,117,114,110,32,102,45,62,101,114,114,111,114,59,32,125,10,118,111,105,100,32,99,108,101,97,114,101,114,114,40,70,73,76,69,32,42,102,41,32,123,32,102,45,62,101,114,114,111,114,61,102,45,62,101,111,102,61,48,59,32,125,10,108,111,110,103,32,102,116,101,108,108,40,70,73,76,69,32,42,102,41,32,123,32,114,101,116,117,114,110,32,102,45,62,102,108,97,103,115,38,67,79,78,63,45,49,58,102,45,62,112,111,115,59,32,125,10,105,110,116,32,102,115,101,101,107,40,70,73,76,69,32,42,102,44,108,111,110,103,32,100,101,108,116,97,44,105,110,116,32,119,104,101,110,99,101,41,32,123,10,32,32,32,32,105,102,40,40,102,45,62,102,108,97,103,115,38,67,79,78,41,32,124,124,32,119,104,101,110,99,101,60,48,32,124,124,32,119,104,101,110,99,101,62,50,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,108,111,110,103,32,98,97,115,101,61,119,104,101,110,99,101,61,61,48,63,48,58,119,104,101,110,99,101,61,61,49,63,102,45,62,112,111,115,58,102,105,108,101,95,115,105,122,101,40,102,41,59,10,32,32,32,32,105,102,40,98,97,115,101,60,48,32,124,124,32,100,101,108,116,97,32,60,32,45,98,97,115,101,32,124,124,32,100,101,108,116,97,62,48,120,55,102,102,102,102,102,102,102,102,102,102,102,102,102,102,102,76,45,98,97,115,101,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,102,45,62,112,111,115,61,98,97,115,101,43,100,101,108,116,97,59,10,32,32,32,32,102,45,62,101,111,102,61,48,59,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,118,111,105,100,32,114,101,119,105,110,100,40,70,73,76,69,32,42,102,41,32,123,32,102,115,101,101,107,40,102,44,48,44,48,41,59,32,99,108,101,97,114,101,114,114,40,102,41,59,32,125,10,10,115,116,97,116,105,99,32,115,105,122,101,95,116,32,116,114,97,110,115,102,101,114,40,70,73,76,69,32,42,102,44,118,111,105,100,32,42,98,117,102,44,115,105,122,101,95,116,32,115,105,122,101,44,115,105,122,101,95,116,32,99,111,117,110,116,44,105,110,116,32,119,114,105,116,105,110,103,41,32,123,10,32,32,32,32,105,102,40,33,115,105,122,101,32,124,124,32,33,99,111,117,110,116,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,105,102,40,33,40,102,45,62,102,108,97,103,115,38,40,119,114,105,116,105,110,103,63,87,82,58,82,68,41,41,32,124,124,32,33,98,117,102,32,124,124,32,99,111,117,110,116,62,40,115,105,122,101,95,116,41,45,49,47,115,105,122,101,41,32,123,10,32,32,32,32,32,32,32,32,102,45,62,101,114,114,111,114,61,49,59,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,125,10,32,32,32,32,105,102,40,33,119,114,105,116,105,110,103,32,38,38,32,102,45,62,101,111,102,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,115,105,122,101,95,116,32,100,111,110,101,61,48,44,98,121,116,101,115,61,115,105,122,101,42,99,111,117,110,116,59,10,32,32,32,32,119,104,105,108,101,40,100,111,110,101,60,98,121,116,101,115,41,32,123,10,32,32,32,32,32,32,32,32,99,104,97,114,32,42,112,61,40,99,104,97,114,32,42,41,98,117,102,43,100,111,110,101,59,10,32,32,32,32,32,32,32,32,115,105,122,101,95,116,32,119,97,110,116,61,98,121,116,101,115,45,100,111,110,101,59,10,32,32,32,32,32,32,32,32,105,102,40,102,45,62,102,108,97,103,115,38,67,79,78,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,119,97,110,116,62,53,49,50,41,32,119,97,110,116,61,53,49,50,59,10,32,32,32,32,32,32,32,32,32,32,32,32,108,111,110,103,32,110,61,107,54,52,95,99,97,108,108,40,49,52,44,119,114,105,116,105,110,103,44,40,108,111,110,103,41,112,44,119,97,110,116,44,48,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,110,60,61,48,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,33,110,32,38,38,32,33,119,114,105,116,105,110,103,41,32,102,45,62,101,111,102,61,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,101,108,115,101,32,102,45,62,101,114,114,111,114,61,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,98,114,101,97,107,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,100,111,110,101,43,61,110,59,10,32,32,32,32,32,32,32,32,32,32,32,32,99,111,110,116,105,110,117,101,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,40,119,97,110,116,62,54,53,53,51,54,41,32,119,97,110,116,61,54,53,53,51,54,59,10,32,32,32,32,32,32,32,32,105,102,40,119,114,105,116,105,110,103,32,38,38,32,40,102,45,62,102,108,97,103,115,38,65,80,80,41,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,47,42,32,65,112,112,101,110,100,32,117,110,100,101,114,32,111,110,101,32,102,105,108,101,115,121,115,116,101,109,32,111,112,101,114,97,116,105,111,110,32,101,118,101,110,32,97,102,116,101,114,32,97,32,115,101,101,107,46,32,42,47,10,32,32,32,32,32,32,32,32,32,32,32,32,84,114,97,110,115,102,101,114,32,97,61,102,105,108,101,95,99,97,108,108,40,102,44,49,52,44,112,44,119,97,110,116,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,97,46,115,116,97,116,117,115,41,32,123,32,102,45,62,101,114,114,111,114,61,49,59,32,98,114,101,97,107,59,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,100,111,110,101,43,61,119,97,110,116,59,10,32,32,32,32,32,32,32,32,32,32,32,32,108,111,110,103,32,101,110,100,61,102,105,108,101,95,115,105,122,101,40,102,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,101,110,100,60,48,41,32,123,32,102,45,62,101,114,114,111,114,61,49,59,32,98,114,101,97,107,59,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,102,45,62,112,111,115,61,101,110,100,59,10,32,32,32,32,32,32,32,32,32,32,32,32,99,111,110,116,105,110,117,101,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,40,119,97,110,116,62,48,120,55,102,102,102,102,102,102,102,102,102,102,102,102,102,102,102,76,45,102,45,62,112,111,115,41,32,123,32,102,45,62,101,114,114,111,114,61,49,59,32,98,114,101,97,107,59,32,125,10,32,32,32,32,32,32,32,32,84,114,97,110,115,102,101,114,32,114,61,102,105,108,101,95,99,97,108,108,40,102,44,119,114,105,116,105,110,103,63,49,56,58,51,49,44,112,44,119,97,110,116,41,59,10,32,32,32,32,32,32,32,32,105,102,40,114,46,98,121,116,101,115,62,119,97,110,116,41,32,123,32,102,45,62,101,114,114,111,114,61,49,59,32,98,114,101,97,107,59,32,125,10,32,32,32,32,32,32,32,32,100,111,110,101,43,61,114,46,98,121,116,101,115,59,10,32,32,32,32,32,32,32,32,102,45,62,112,111,115,43,61,114,46,98,121,116,101,115,59,10,32,32,32,32,32,32,32,32,105,102,40,33,119,114,105,116,105,110,103,32,38,38,32,114,46,115,116,97,116,117,115,61,61,49,41,32,123,32,102,45,62,101,111,102,61,49,59,32,98,114,101,97,107,59,32,125,10,32,32,32,32,32,32,32,32,105,102,40,114,46,115,116,97,116,117,115,32,124,124,32,33,114,46,98,121,116,101,115,41,32,123,32,102,45,62,101,114,114,111,114,61,49,59,32,98,114,101,97,107,59,32,125,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,100,111,110,101,47,115,105,122,101,59,10,125,10,115,105,122,101,95,116,32,102,114,101,97,100,40,118,111,105,100,32,42,112,44,115,105,122,101,95,116,32,115,44,115,105,122,101,95,116,32,110,44,70,73,76,69,32,42,102,41,32,123,32,114,101,116,117,114,110,32,116,114,97,110,115,102,101,114,40,102,44,112,44,115,44,110,44,48,41,59,32,125,10,115,105,122,101,95,116,32,102,119,114,105,116,101,40,99,111,110,115,116,32,118,111,105,100,32,42,112,44,115,105,122,101,95,116,32,115,44,115,105,122,101,95,116,32,110,44,70,73,76,69,32,42,102,41,32,123,32,114,101,116,117,114,110,32,116,114,97,110,115,102,101,114,40,102,44,40,118,111,105,100,32,42,41,112,44,115,44,110,44,49,41,59,32,125,10,105,110,116,32,102,103,101,116,99,40,70,73,76,69,32,42,102,41,32,123,10,32,32,32,32,117,110,115,105,103,110,101,100,32,99,104,97,114,32,99,59,10,32,32,32,32,114,101,116,117,114,110,32,102,114,101,97,100,40,38,99,44,49,44,49,44,102,41,61,61,49,63,99,58,45,49,59,10,125,10,105,110,116,32,102,112,117,116,99,40,105,110,116,32,99,44,70,73,76,69,32,42,102,41,32,123,10,32,32,32,32,117,110,115,105,103,110,101,100,32,99,104,97,114,32,99,104,61,99,59,10,32,32,32,32,114,101,116,117,114,110,32,102,119,114,105,116,101,40,38,99,104,44,49,44,49,44,102,41,61,61,49,63,99,104,58,45,49,59,10,125,10,105,110,116,32,103,101,116,99,40,70,73,76,69,32,42,102,41,32,123,32,114,101,116,117,114,110,32,102,103,101,116,99,40,102,41,59,32,125,10,105,110,116,32,112,117,116,99,40,105,110,116,32,99,44,70,73,76,69,32,42,102,41,32,123,32,114,101,116,117,114,110,32,102,112,117,116,99,40,99,44,102,41,59,32,125,10,105,110,116,32,103,101,116,99,104,97,114,40,118,111,105,100,41,32,123,32,114,101,116,117,114,110,32,102,103,101,116,99,40,115,116,100,105,110,41,59,32,125,10,99,104,97,114,32,42,102,103,101,116,115,40,99,104,97,114,32,42,100,115,116,44,105,110,116,32,108,105,109,105,116,44,70,73,76,69,32,42,102,41,32,123,10,32,32,32,32,105,102,40,108,105,109,105,116,60,49,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,105,110,116,32,110,61,48,59,10,32,32,32,32,119,104,105,108,101,40,110,60,108,105,109,105,116,45,49,41,32,123,10,32,32,32,32,32,32,32,32,105,110,116,32,99,61,102,103,101,116,99,40,102,41,59,10,32,32,32,32,32,32,32,32,105,102,40,99,60,48,41,32,123,32,105,102,40,33,110,32,124,124,32,102,45,62,101,114,114,111,114,41,32,114,101,116,117,114,110,32,48,59,32,98,114,101,97,107,59,32,125,10,32,32,32,32,32,32,32,32,100,115,116,91,110,43,43,93,61,99,59,10,32,32,32,32,32,32,32,32,105,102,40,99,61,61,39,92,110,39,41,32,98,114,101,97,107,59,10,32,32,32,32,125,10,32,32,32,32,100,115,116,91,110,93,61,48,59,10,32,32,32,32,114,101,116,117,114,110,32,100,115,116,59,10,125,10,105,110,116,32,102,112,117,116,115,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,70,73,76,69,32,42,102,41,32,123,10,32,32,32,32,115,105,122,101,95,116,32,110,61,115,116,114,108,101,110,40,115,41,59,10,32,32,32,32,114,101,116,117,114,110,32,102,119,114,105,116,101,40,115,44,49,44,110,44,102,41,61,61,110,63,48,58,45,49,59,10,125,10,105,110,116,32,114,101,109,111,118,101,40,99,111,110,115,116,32,99,104,97,114,32,42,110,97,109,101,41,32,123,10,32,32,32,32,117,110,115,105,103,110,101,100,32,108,111,110,103,32,105,110,102,111,91,53,93,59,10,32,32,32,32,105,102,40,107,54,52,95,99,97,108,108,40,49,49,44,51,52,44,40,108,111,110,103,41,110,97,109,101,44,40,108,111,110,103,41,105,110,102,111,44,115,105,122,101,111,102,40,105,110,102,111,41,41,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,114,101,116,117,114,110,32,107,54,52,95,99,97,108,108,40,49,49,44,40,105,110,102,111,91,48,93,38,49,54,41,63,49,53,58,50,44,40,108,111,110,103,41,110,97,109,101,44,48,44,48,41,63,45,49,58,48,59,10,125,10,105,110,116,32,114,101,110,97,109,101,40,99,111,110,115,116,32,99,104,97,114,32,42,102,114,111,109,44,99,111,110,115,116,32,99,104,97,114,32,42,116,111,41,32,123,10,32,32,32,32,114,101,116,117,114,110,32,107,54,52,95,99,97,108,108,40,49,49,44,51,44,40,108,111,110,103,41,102,114,111,109,44,40,108,111,110,103,41,116,111,44,48,41,63,45,49,58,48,59,10,125,10,10,105,110,116,32,112,117,116,99,104,97,114,40,105,110,116,32,99,104,41,32,123,10,32,32,32,32,99,104,97,114,32,99,61,99,104,59,10,32,32,32,32,114,101,116,117,114,110,32,107,54,52,95,119,114,105,116,101,40,38,99,44,49,41,63,45,49,58,99,104,59,10,125,10,105,110,116,32,112,117,116,115,40,99,111,110,115,116,32,99,104,97,114,32,42,115,41,32,123,105,102,40,107,54,52,95,119,114,105,116,101,40,115,44,115,116,114,108,101,110,40,115,41,41,41,32,114,101,116,117,114,110,32,45,49,59,114,101,116,117,114,110,32,107,54,52,95,119,114,105,116,101,40,34,92,114,92,110,34,44,50,41,59,125,10,105,110,116,32,109,97,105,110,40,105,110,116,32,97,114,103,99,44,99,104,97,114,32,42,42,97,114,103,118,41,59,10,105,110,116,32,95,95,107,54,52,95,115,116,97,114,116,40,99,104,97,114,32,42,97,114,103,115,41,32,123,10,32,32,32,32,99,104,97,114,32,42,97,114,103,118,91,49,51,48,93,44,112,97,116,104,91,52,48,57,54,93,59,10,32,32,32,32,105,110,116,32,97,114,103,99,61,49,59,10,32,32,32,32,105,102,32,40,107,54,52,95,99,97,108,108,40,49,48,44,51,49,44,40,108,111,110,103,41,112,97,116,104,44,115,105,122,101,111,102,40,112,97,116,104,41,44,48,41,60,48,41,32,112,97,116,104,91,48,93,61,48,59,10,32,32,32,32,97,114,103,118,91,48,93,61,112,97,116,104,59,10,32,32,32,32,119,104,105,108,101,40,97,114,103,115,38,38,42,97,114,103,115,38,38,97,114,103,99,60,49,50,57,41,32,123,10,32,32,32,32,32,32,32,32,119,104,105,108,101,40,42,97,114,103,115,61,61,39,32,39,124,124,42,97,114,103,115,61,61,39,92,116,39,41,32,97,114,103,115,43,43,59,10,32,32,32,32,32,32,32,32,105,102,40,33,42,97,114,103,115,41,32,98,114,101,97,107,59,10,32,32,32,32,32,32,32,32,105,110,116,32,113,117,111,116,101,100,61,48,59,10,32,32,32,32,32,32,32,32,99,104,97,114,32,42,100,61,97,114,103,115,59,10,32,32,32,32,32,32,32,32,97,114,103,118,91,97,114,103,99,43,43,93,61,100,59,10,32,32,32,32,32,32,32,32,119,104,105,108,101,40,42,97,114,103,115,38,38,40,113,117,111,116,101,100,124,124,40,42,97,114,103,115,33,61,39,32,39,38,38,42,97,114,103,115,33,61,39,92,116,39,41,41,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,42,97,114,103,115,61,61,39,34,39,41,32,113,117,111,116,101,100,61,33,113,117,111,116,101,100,59,10,32,32,32,32,32,32,32,32,32,32,32,32,101,108,115,101,32,42,100,43,43,61,42,97,114,103,115,59,10,32,32,32,32,32,32,32,32,32,32,32,32,97,114,103,115,43,43,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,32,40,42,97,114,103,115,41,32,97,114,103,115,43,43,59,10,32,32,32,32,32,32,32,32,42,100,61,48,59,10,32,32,32,32,125,10,32,32,32,32,97,114,103,118,91,97,114,103,99,93,61,48,59,10,32,32,32,32,114,101,116,117,114,110,32,109,97,105,110,40,97,114,103,99,44,97,114,103,118,41,59,10,125,10,10,118,111,105,100,32,97,98,111,114,116,40,118,111,105,100,41,32,123,32,101,120,105,116,40,49,41,59,32,125,10,116,121,112,101,100,101,102,32,108,111,110,103,32,105,110,116,112,116,114,95,116,59,10,101,110,117,109,32,95,95,118,97,95,97,114,103,95,116,121,112,101,32,123,10,32,32,32,32,95,95,118,97,95,103,101,110,95,114,101,103,44,32,95,95,118,97,95,102,108,111,97,116,95,114,101,103,44,32,95,95,118,97,95,115,116,97,99,107,10,125,59,10,10,47,47,84,104,105,115,32,115,104,111,117,108,100,32,98,101,32,105,110,32,115,121,110,99,32,119,105,116,104,32,116,104,101,32,100,101,99,108,97,114,97,116,105,111,110,32,111,110,32,111,117,114,32,105,110,99,108,117,100,101,47,115,116,100,97,114,103,46,104,10,47,42,32,71,67,67,32,99,111,109,112,97,116,105,98,108,101,32,100,101,102,105,110,105,116,105,111,110,32,111,102,32,118,97,95,108,105,115,116,46,32,42,47,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,123,10,32,32,32,32,117,110,115,105,103,110,101,100,32,105,110,116,32,103,112,95,111,102,102,115,101,116,59,10,32,32,32,32,117,110,115,105,103,110,101,100,32,105,110,116,32,102,112,95,111,102,102,115,101,116,59,10,32,32,32,32,117,110,105,111,110,32,123,10,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,105,110,116,32,111,118,101,114,102,108,111,119,95,111,102,102,115,101,116,59,10,32,32,32,32,32,32,32,32,99,104,97,114,32,42,111,118,101,114,102,108,111,119,95,97,114,103,95,97,114,101,97,59,10,32,32,32,32,125,59,10,32,32,32,32,99,104,97,114,32,42,114,101,103,95,115,97,118,101,95,97,114,101,97,59,10,125,32,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,59,10,10,35,117,110,100,101,102,32,95,95,118,97,95,115,116,97,114,116,10,35,117,110,100,101,102,32,95,95,118,97,95,97,114,103,10,35,117,110,100,101,102,32,95,95,118,97,95,99,111,112,121,10,35,117,110,100,101,102,32,95,95,118,97,95,101,110,100,10,10,118,111,105,100,32,95,95,118,97,95,115,116,97,114,116,40,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,32,42,97,112,44,32,118,111,105,100,32,42,102,112,41,10,123,10,32,32,32,32,109,101,109,115,101,116,40,97,112,44,32,48,44,32,115,105,122,101,111,102,40,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,41,41,59,10,32,32,32,32,42,97,112,32,61,32,42,40,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,32,42,41,40,40,99,104,97,114,32,42,41,102,112,32,45,32,49,54,41,59,10,32,32,32,32,97,112,45,62,111,118,101,114,102,108,111,119,95,97,114,103,95,97,114,101,97,32,61,32,40,99,104,97,114,32,42,41,102,112,32,43,32,97,112,45,62,111,118,101,114,102,108,111,119,95,111,102,102,115,101,116,59,10,32,32,32,32,97,112,45,62,114,101,103,95,115,97,118,101,95,97,114,101,97,32,61,32,40,99,104,97,114,32,42,41,102,112,32,45,32,49,55,54,32,45,32,49,54,59,10,125,10,10,118,111,105,100,32,42,95,95,118,97,95,97,114,103,40,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,32,42,97,112,44,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,101,110,117,109,32,95,95,118,97,95,97,114,103,95,116,121,112,101,32,97,114,103,95,116,121,112,101,44,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,110,116,32,115,105,122,101,44,32,105,110,116,32,97,108,105,103,110,41,10,123,10,32,32,32,32,115,105,122,101,32,61,32,40,115,105,122,101,32,43,32,55,41,32,38,32,126,55,59,10,32,32,32,32,97,108,105,103,110,32,61,32,40,97,108,105,103,110,32,43,32,55,41,32,38,32,126,55,59,10,32,32,32,32,115,119,105,116,99,104,32,40,97,114,103,95,116,121,112,101,41,32,123,10,32,32,32,32,99,97,115,101,32,95,95,118,97,95,103,101,110,95,114,101,103,58,10,32,32,32,32,32,32,32,32,105,102,32,40,97,112,45,62,103,112,95,111,102,102,115,101,116,32,43,32,115,105,122,101,32,60,61,32,52,56,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,97,112,45,62,103,112,95,111,102,102,115,101,116,32,43,61,32,115,105,122,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,97,112,45,62,114,101,103,95,115,97,118,101,95,97,114,101,97,32,43,32,97,112,45,62,103,112,95,111,102,102,115,101,116,32,45,32,115,105,122,101,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,103,111,116,111,32,117,115,101,95,111,118,101,114,102,108,111,119,95,97,114,101,97,59,10,10,32,32,32,32,99,97,115,101,32,95,95,118,97,95,102,108,111,97,116,95,114,101,103,58,10,32,32,32,32,32,32,32,32,105,102,32,40,97,112,45,62,102,112,95,111,102,102,115,101,116,32,60,32,49,50,56,32,43,32,52,56,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,97,112,45,62,102,112,95,111,102,102,115,101,116,32,43,61,32,49,54,59,10,32,32,32,32,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,97,112,45,62,114,101,103,95,115,97,118,101,95,97,114,101,97,32,43,32,97,112,45,62,102,112,95,111,102,102,115,101,116,32,45,32,49,54,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,115,105,122,101,32,61,32,56,59,10,32,32,32,32,32,32,32,32,103,111,116,111,32,117,115,101,95,111,118,101,114,102,108,111,119,95,97,114,101,97,59,10,10,32,32,32,32,99,97,115,101,32,95,95,118,97,95,115,116,97,99,107,58,10,32,32,32,32,117,115,101,95,111,118,101,114,102,108,111,119,95,97,114,101,97,58,10,32,32,32,32,32,32,32,32,97,112,45,62,111,118,101,114,102,108,111,119,95,97,114,103,95,97,114,101,97,32,43,61,32,115,105,122,101,59,10,32,32,32,32,32,32,32,32,97,112,45,62,111,118,101,114,102,108,111,119,95,97,114,103,95,97,114,101,97,32,61,32,40,99,104,97,114,42,41,40,40,105,110,116,112,116,114,95,116,41,40,97,112,45,62,111,118,101,114,102,108,111,119,95,97,114,103,95,97,114,101,97,32,43,32,97,108,105,103,110,32,45,32,49,41,32,38,32,45,40,105,110,116,112,116,114,95,116,41,97,108,105,103,110,41,59,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,97,112,45,62,111,118,101,114,102,108,111,119,95,97,114,103,95,97,114,101,97,32,45,32,115,105,122,101,59,10,10,32,32,32,32,100,101,102,97,117,108,116,58,10,35,105,102,110,100,101,102,32,95,95,84,73,78,89,67,95,95,10,32,32,32,32,32,32,32,32,102,112,114,105,110,116,102,40,115,116,100,101,114,114,44,32,34,117,110,107,110,111,119,110,32,65,66,73,32,116,121,112,101,32,102,111,114,32,95,95,118,97,95,97,114,103,92,110,34,41,59,10,35,101,110,100,105,102,10,32,32,32,32,32,32,32,32,97,98,111,114,116,40,41,59,10,32,32,32,32,125,10,125,10,10,10,10,115,116,97,116,105,99,32,105,110,116,32,101,109,105,116,40,70,73,76,69,32,42,102,105,108,101,44,99,104,97,114,32,42,100,115,116,44,115,105,122,101,95,116,32,99,97,112,44,115,105,122,101,95,116,32,97,116,44,99,111,110,115,116,32,99,104,97,114,32,42,115,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,105,102,40,102,105,108,101,41,32,114,101,116,117,114,110,32,102,119,114,105,116,101,40,115,44,49,44,110,44,102,105,108,101,41,61,61,110,63,48,58,45,49,59,10,32,32,32,32,105,102,40,97,116,60,99,97,112,41,32,123,10,32,32,32,32,32,32,32,32,105,102,40,110,62,61,99,97,112,45,97,116,41,32,110,61,99,97,112,45,97,116,45,49,59,10,32,32,32,32,32,32,32,32,109,101,109,99,112,121,40,100,115,116,43,97,116,44,115,44,110,41,59,10,32,32,32,32,32,32,32,32,100,115,116,91,97,116,43,110,93,61,48,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,115,116,97,116,105,99,32,105,110,116,32,114,101,110,100,101,114,40,70,73,76,69,32,42,102,105,108,101,44,99,104,97,114,32,42,100,115,116,44,115,105,122,101,95,116,32,99,97,112,44,99,111,110,115,116,32,99,104,97,114,32,42,102,109,116,44,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,32,42,97,112,41,32,123,10,32,32,32,32,105,102,40,99,97,112,41,32,100,115,116,91,48,93,61,48,59,10,32,32,32,32,105,110,116,32,99,111,117,110,116,61,48,59,10,32,32,32,32,119,104,105,108,101,40,42,102,109,116,41,32,123,10,32,32,32,32,32,32,32,32,99,111,110,115,116,32,99,104,97,114,32,42,115,116,114,61,102,109,116,59,10,32,32,32,32,32,32,32,32,119,104,105,108,101,32,40,42,102,109,116,32,38,38,32,42,102,109,116,33,61,39,37,39,41,32,102,109,116,43,43,59,10,32,32,32,32,32,32,32,32,105,102,32,40,102,109,116,33,61,115,116,114,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,101,109,105,116,40,102,105,108,101,44,100,115,116,44,99,97,112,44,99,111,117,110,116,44,115,116,114,44,102,109,116,45,115,116,114,41,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,99,111,117,110,116,43,61,102,109,116,45,115,116,114,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,32,40,33,42,102,109,116,41,32,98,114,101,97,107,59,10,32,32,32,32,32,32,32,32,102,109,116,43,43,59,10,32,32,32,32,32,32,32,32,99,104,97,114,32,112,97,100,61,42,102,109,116,61,61,39,48,39,63,39,48,39,58,39,32,39,59,10,32,32,32,32,32,32,32,32,105,110,116,32,119,105,100,116,104,61,48,44,119,105,100,101,61,48,59,10,32,32,32,32,32,32,32,32,119,104,105,108,101,40,42,102,109,116,62,61,39,48,39,38,38,42,102,109,116,60,61,39,57,39,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,119,105,100,116,104,61,119,105,100,116,104,42,49,48,43,42,102,109,116,43,43,45,39,48,39,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,119,105,100,116,104,62,52,48,57,54,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,119,104,105,108,101,40,42,102,109,116,61,61,39,108,39,124,124,42,102,109,116,61,61,39,122,39,41,32,123,119,105,100,101,61,49,59,102,109,116,43,43,59,125,10,32,32,32,32,32,32,32,32,105,102,40,33,42,102,109,116,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,99,104,97,114,32,99,61,42,102,109,116,43,43,44,98,117,102,91,51,50,93,44,42,101,110,100,61,98,117,102,43,115,105,122,101,111,102,40,98,117,102,41,59,10,32,32,32,32,32,32,32,32,105,110,116,32,110,59,10,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,108,111,110,103,32,118,61,48,59,10,32,32,32,32,32,32,32,32,105,102,40,99,33,61,39,37,39,41,32,118,61,42,40,117,110,115,105,103,110,101,100,32,108,111,110,103,42,41,95,95,118,97,95,97,114,103,40,97,112,44,95,95,118,97,95,103,101,110,95,114,101,103,44,56,44,56,41,59,10,32,32,32,32,32,32,32,32,105,102,40,99,61,61,39,115,39,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,115,116,114,61,118,63,40,99,104,97,114,42,41,118,58,34,40,110,117,108,108,41,34,59,10,32,32,32,32,32,32,32,32,32,32,32,32,110,61,115,116,114,108,101,110,40,115,116,114,41,59,10,32,32,32,32,32,32,32,32,125,32,101,108,115,101,32,105,102,40,99,61,61,39,37,39,124,124,99,61,61,39,99,39,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,42,45,45,101,110,100,61,99,61,61,39,37,39,63,39,37,39,58,118,59,10,32,32,32,32,32,32,32,32,32,32,32,32,115,116,114,61,101,110,100,59,110,61,49,59,10,32,32,32,32,32,32,32,32,125,32,101,108,115,101,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,110,116,32,110,101,103,61,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,98,97,115,101,61,49,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,61,61,39,100,39,124,124,99,61,61,39,105,39,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,108,111,110,103,32,115,105,103,110,101,100,95,118,97,108,117,101,61,119,105,100,101,63,40,108,111,110,103,41,118,58,40,105,110,116,41,118,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,110,101,103,61,115,105,103,110,101,100,95,118,97,108,117,101,60,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,118,61,110,101,103,63,48,85,76,45,40,117,110,115,105,103,110,101,100,32,108,111,110,103,41,115,105,103,110,101,100,95,118,97,108,117,101,58,40,117,110,115,105,103,110,101,100,32,108,111,110,103,41,115,105,103,110,101,100,95,118,97,108,117,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,32,101,108,115,101,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,61,61,39,112,39,41,32,119,105,100,101,61,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,33,119,105,100,101,41,32,118,61,40,117,110,115,105,103,110,101,100,41,118,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,61,61,39,120,39,124,124,99,61,61,39,88,39,124,124,99,61,61,39,112,39,41,32,98,97,115,101,61,49,54,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,101,108,115,101,32,105,102,32,40,99,61,61,39,111,39,41,32,98,97,115,101,61,56,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,101,108,115,101,32,105,102,32,40,99,33,61,39,117,39,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,100,111,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,42,45,45,101,110,100,61,40,99,61,61,39,88,39,63,34,48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,34,58,34,48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,34,41,91,118,37,98,97,115,101,93,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,118,47,61,98,97,115,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,32,119,104,105,108,101,40,118,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,110,101,103,41,32,42,45,45,101,110,100,61,39,45,39,59,10,32,32,32,32,32,32,32,32,32,32,32,32,115,116,114,61,101,110,100,59,110,61,98,117,102,43,115,105,122,101,111,102,40,98,117,102,41,45,101,110,100,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,40,112,97,100,61,61,39,48,39,32,38,38,32,119,105,100,116,104,62,110,32,38,38,32,40,99,61,61,39,100,39,124,124,99,61,61,39,105,39,41,32,38,38,32,42,115,116,114,61,61,39,45,39,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,101,109,105,116,40,102,105,108,101,44,100,115,116,44,99,97,112,44,99,111,117,110,116,43,43,44,115,116,114,43,43,44,49,41,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,45,45,110,59,32,45,45,119,105,100,116,104,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,119,104,105,108,101,40,119,105,100,116,104,45,45,62,110,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,101,109,105,116,40,102,105,108,101,44,100,115,116,44,99,97,112,44,99,111,117,110,116,44,38,112,97,100,44,49,41,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,99,111,117,110,116,43,43,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,40,101,109,105,116,40,102,105,108,101,44,100,115,116,44,99,97,112,44,99,111,117,110,116,44,115,116,114,44,110,41,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,32,32,32,32,99,111,117,110,116,43,61,110,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,99,111,117,110,116,59,10,125,10,10,105,110,116,32,112,114,105,110,116,102,40,99,111,110,115,116,32,99,104,97,114,32,42,102,109,116,44,46,46,46,41,32,123,10,32,32,32,32,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,32,97,112,59,10,32,32,32,32,95,95,118,97,95,115,116,97,114,116,40,38,97,112,44,95,95,98,117,105,108,116,105,110,95,102,114,97,109,101,95,97,100,100,114,101,115,115,40,48,41,41,59,10,32,32,32,32,114,101,116,117,114,110,32,114,101,110,100,101,114,40,115,116,100,111,117,116,44,48,44,48,44,102,109,116,44,38,97,112,41,59,10,125,10,105,110,116,32,102,112,114,105,110,116,102,40,70,73,76,69,32,42,102,105,108,101,44,99,111,110,115,116,32,99,104,97,114,32,42,102,109,116,44,46,46,46,41,32,123,10,32,32,32,32,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,32,97,112,59,10,32,32,32,32,95,95,118,97,95,115,116,97,114,116,40,38,97,112,44,95,95,98,117,105,108,116,105,110,95,102,114,97,109,101,95,97,100,100,114,101,115,115,40,48,41,41,59,10,32,32,32,32,114,101,116,117,114,110,32,114,101,110,100,101,114,40,102,105,108,101,44,48,44,48,44,102,109,116,44,38,97,112,41,59,10,125,10,105,110,116,32,115,110,112,114,105,110,116,102,40,99,104,97,114,32,42,100,115,116,44,115,105,122,101,95,116,32,99,97,112,44,99,111,110,115,116,32,99,104,97,114,32,42,102,109,116,44,46,46,46,41,32,123,10,32,32,32,32,95,95,118,97,95,108,105,115,116,95,115,116,114,117,99,116,32,97,112,59,10,32,32,32,32,95,95,118,97,95,115,116,97,114,116,40,38,97,112,44,95,95,98,117,105,108,116,105,110,95,102,114,97,109,101,95,97,100,100,114,101,115,115,40,48,41,41,59,10,32,32,32,32,114,101,116,117,114,110,32,114,101,110,100,101,114,40,48,44,100,115,116,44,99,97,112,44,102,109,116,44,38,97,112,41,59,10,125,10,10,116,121,112,101,100,101,102,32,117,110,115,105,103,110,101,100,32,108,111,110,103,32,117,105,110,116,54,52,95,116,59,10,10,10,47,42,32,69,79,70,44,32,116,104,101,110,32,116,104,101,32,99,104,97,114,97,99,116,101,114,115,32,48,46,46,50,53,53,58,32,116,104,111,115,101,32,102,114,111,109,32,49,50,56,32,111,110,32,97,114,101,32,105,110,32,110,111,32,99,108,97,115,115,32,42,47,10,117,110,115,105,103,110,101,100,32,115,104,111,114,116,32,95,95,105,115,91,50,53,55,93,32,61,32,123,10,32,32,32,32,48,44,32,47,42,32,69,79,70,32,42,47,10,32,32,32,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,10,32,32,32,32,48,120,48,48,52,44,32,48,120,49,48,52,44,32,48,120,49,48,52,44,32,48,120,49,48,52,44,32,48,120,49,48,52,44,32,48,120,49,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,10,32,32,32,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,10,32,32,32,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,32,48,120,48,48,52,44,10,32,32,32,32,48,120,49,52,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,10,32,32,32,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,10,32,32,32,32,48,120,52,53,57,44,32,48,120,52,53,57,44,32,48,120,52,53,57,44,32,48,120,52,53,57,44,32,48,120,52,53,57,44,32,48,120,52,53,57,44,32,48,120,52,53,57,44,32,48,120,52,53,57,44,10,32,32,32,32,48,120,52,53,57,44,32,48,120,52,53,57,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,10,32,32,32,32,48,120,48,68,48,44,32,48,120,54,53,51,44,32,48,120,54,53,51,44,32,48,120,54,53,51,44,32,48,120,54,53,51,44,32,48,120,54,53,51,44,32,48,120,54,53,51,44,32,48,120,50,53,51,44,10,32,32,32,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,50,53,51,44,10,32,32,32,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,50,53,51,44,10,32,32,32,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,50,53,51,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,10,32,32,32,32,48,120,48,68,48,44,32,48,120,52,55,51,44,32,48,120,52,55,51,44,32,48,120,52,55,51,44,32,48,120,52,55,51,44,32,48,120,52,55,51,44,32,48,120,52,55,51,44,32,48,120,48,55,51,44,10,32,32,32,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,55,51,44,10,32,32,32,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,55,51,44,10,32,32,32,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,55,51,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,68,48,44,32,48,120,48,48,52,10,125,59,10,10,47,42,32,71,117,101,115,116,32,108,105,98,99,32,102,111,114,32,76,80,54,52,46,32,84,104,101,32,103,101,110,101,114,97,116,111,114,32,112,114,101,112,101,110,100,115,32,116,104,101,32,111,114,105,103,105,110,97,108,32,99,116,121,112,101,32,116,97,98,108,101,46,32,42,47,10,115,116,97,116,105,99,32,117,110,115,105,103,110,101,100,32,99,108,97,115,115,95,111,102,40,105,110,116,32,99,41,32,123,10,32,32,32,32,114,101,116,117,114,110,32,40,117,110,115,105,103,110,101,100,41,99,60,50,53,54,32,63,32,95,95,105,115,91,99,43,49,93,32,58,32,48,59,10,125,10,105,110,116,32,105,115,97,108,110,117,109,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,99,108,97,115,115,95,111,102,40,99,41,38,49,59,125,10,105,110,116,32,105,115,97,108,112,104,97,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,99,108,97,115,115,95,111,102,40,99,41,38,50,59,125,10,105,110,116,32,105,115,99,110,116,114,108,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,99,108,97,115,115,95,111,102,40,99,41,38,52,59,125,10,105,110,116,32,105,115,100,105,103,105,116,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,99,108,97,115,115,95,111,102,40,99,41,38,56,59,125,10,105,110,116,32,105,115,103,114,97,112,104,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,99,108,97,115,115,95,111,102,40,99,41,38,49,54,59,125,10,105,110,116,32,105,115,108,111,119,101,114,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,99,108,97,115,115,95,111,102,40,99,41,38,51,50,59,125,10,105,110,116,32,105,115,112,114,105,110,116,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,99,108,97,115,115,95,111,102,40,99,41,38,54,52,59,125,10,105,110,116,32,105,115,112,117,110,99,116,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,99,108,97,115,115,95,111,102,40,99,41,38,49,50,56,59,125,10,105,110,116,32,105,115,115,112,97,99,101,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,99,108,97,115,115,95,111,102,40,99,41,38,50,53,54,59,125,10,105,110,116,32,105,115,117,112,112,101,114,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,99,108,97,115,115,95,111,102,40,99,41,38,53,49,50,59,125,10,105,110,116,32,105,115,120,100,105,103,105,116,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,99,108,97,115,115,95,111,102,40,99,41,38,49,48,50,52,59,125,10,105,110,116,32,105,115,98,108,97,110,107,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,99,61,61,39,32,39,32,124,124,32,99,61,61,39,92,116,39,59,125,10,105,110,116,32,105,115,97,115,99,105,105,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,40,117,110,115,105,103,110,101,100,41,99,60,49,50,56,59,125,10,105,110,116,32,116,111,97,115,99,105,105,40,105,110,116,32,99,41,32,123,114,101,116,117,114,110,32,99,38,49,50,55,59,125,10,10,118,111,105,100,32,42,99,97,108,108,111,99,40,115,105,122,101,95,116,32,99,111,117,110,116,44,115,105,122,101,95,116,32,115,105,122,101,41,32,123,10,32,32,32,32,105,102,40,115,105,122,101,32,38,38,32,99,111,117,110,116,62,40,115,105,122,101,95,116,41,45,49,47,115,105,122,101,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,118,111,105,100,32,42,112,61,109,97,108,108,111,99,40,99,111,117,110,116,42,115,105,122,101,41,59,10,32,32,32,32,114,101,116,117,114,110,32,112,63,109,101,109,115,101,116,40,112,44,48,44,99,111,117,110,116,42,115,105,122,101,41,58,48,59,10,125,10,105,110,116,32,109,101,109,99,109,112,40,99,111,110,115,116,32,118,111,105,100,32,42,97,44,99,111,110,115,116,32,118,111,105,100,32,42,98,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,99,111,110,115,116,32,117,110,115,105,103,110,101,100,32,99,104,97,114,32,42,120,61,97,44,42,121,61,98,59,10,32,32,32,32,119,104,105,108,101,40,110,45,45,41,32,123,10,32,32,32,32,32,32,32,32,105,102,40,42,120,33,61,42,121,41,32,114,101,116,117,114,110,32,42,120,45,42,121,59,10,32,32,32,32,32,32,32,32,43,43,120,59,32,43,43,121,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,118,111,105,100,32,42,109,101,109,99,104,114,40,99,111,110,115,116,32,118,111,105,100,32,42,97,44,105,110,116,32,99,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,99,111,110,115,116,32,117,110,115,105,103,110,101,100,32,99,104,97,114,32,42,112,61,97,59,10,32,32,32,32,119,104,105,108,101,40,110,45,45,41,32,123,10,32,32,32,32,32,32,32,32,105,102,40,42,112,61,61,40,117,110,115,105,103,110,101,100,32,99,104,97,114,41,99,41,32,114,101,116,117,114,110,32,40,118,111,105,100,32,42,41,112,59,10,32,32,32,32,32,32,32,32,43,43,112,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,115,105,122,101,95,116,32,115,116,114,110,108,101,110,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,115,105,122,101,95,116,32,105,61,48,59,10,32,32,32,32,119,104,105,108,101,40,105,60,110,32,38,38,32,115,91,105,93,41,32,43,43,105,59,10,32,32,32,32,114,101,116,117,114,110,32,105,59,10,125,10,105,110,116,32,115,116,114,110,99,109,112,40,99,111,110,115,116,32,99,104,97,114,32,42,97,44,99,111,110,115,116,32,99,104,97,114,32,42,98,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,119,104,105,108,101,40,110,45,45,41,32,123,10,32,32,32,32,32,32,32,32,105,102,40,42,97,33,61,42,98,32,124,124,32,33,42,97,41,32,114,101,116,117,114,110,32,40,117,110,115,105,103,110,101,100,32,99,104,97,114,41,42,97,45,40,117,110,115,105,103,110,101,100,32,99,104,97,114,41,42,98,59,10,32,32,32,32,32,32,32,32,43,43,97,59,32,43,43,98,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,99,104,97,114,32,42,115,116,114,110,99,112,121,40,99,104,97,114,32,42,100,115,116,44,99,111,110,115,116,32,99,104,97,114,32,42,115,114,99,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,115,105,122,101,95,116,32,108,101,110,61,115,116,114,110,108,101,110,40,115,114,99,44,110,41,59,10,32,32,32,32,109,101,109,99,112,121,40,100,115,116,44,115,114,99,44,108,101,110,41,59,10,32,32,32,32,105,102,40,108,101,110,60,110,41,32,109,101,109,115,101,116,40,100,115,116,43,108,101,110,44,48,44,110,45,108,101,110,41,59,10,32,32,32,32,114,101,116,117,114,110,32,100,115,116,59,10,125,10,99,104,97,114,32,42,115,116,114,110,99,97,116,40,99,104,97,114,32,42,100,115,116,44,99,111,110,115,116,32,99,104,97,114,32,42,115,114,99,44,115,105,122,101,95,116,32,110,41,32,123,10,32,32,32,32,115,105,122,101,95,116,32,111,102,102,115,101,116,61,115,116,114,108,101,110,40,100,115,116,41,44,108,101,110,61,115,116,114,110,108,101,110,40,115,114,99,44,110,41,59,10,32,32,32,32,109,101,109,99,112,121,40,100,115,116,43,111,102,102,115,101,116,44,115,114,99,44,108,101,110,41,59,10,32,32,32,32,100,115,116,91,111,102,102,115,101,116,43,108,101,110,93,61,48,59,10,32,32,32,32,114,101,116,117,114,110,32,100,115,116,59,10,125,10,99,104,97,114,32,42,115,116,114,99,97,116,40,99,104,97,114,32,42,100,115,116,44,99,111,110,115,116,32,99,104,97,114,32,42,115,114,99,41,32,123,10,32,32,32,32,115,116,114,99,112,121,40,100,115,116,43,115,116,114,108,101,110,40,100,115,116,41,44,115,114,99,41,59,10,32,32,32,32,114,101,116,117,114,110,32,100,115,116,59,10,125,10,99,104,97,114,32,42,115,116,114,100,117,112,40,99,111,110,115,116,32,99,104,97,114,32,42,115,41,32,123,10,32,32,32,32,115,105,122,101,95,116,32,110,61,115,116,114,108,101,110,40,115,41,43,49,59,10,32,32,32,32,99,104,97,114,32,42,100,61,109,97,108,108,111,99,40,110,41,59,10,32,32,32,32,114,101,116,117,114,110,32,100,63,109,101,109,99,112,121,40,100,44,115,44,110,41,58,48,59,10,125,10,99,104,97,114,32,42,115,116,114,99,104,114,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,105,110,116,32,99,41,32,123,10,32,32,32,32,100,111,32,123,10,32,32,32,32,32,32,32,32,105,102,40,40,117,110,115,105,103,110,101,100,32,99,104,97,114,41,42,115,61,61,40,117,110,115,105,103,110,101,100,32,99,104,97,114,41,99,41,32,114,101,116,117,114,110,32,40,99,104,97,114,32,42,41,115,59,10,32,32,32,32,125,32,119,104,105,108,101,40,42,115,43,43,41,59,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,99,104,97,114,32,42,115,116,114,114,99,104,114,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,105,110,116,32,99,41,32,123,10,32,32,32,32,99,104,97,114,32,42,108,97,115,116,61,48,59,10,32,32,32,32,100,111,32,123,10,32,32,32,32,32,32,32,32,105,102,40,40,117,110,115,105,103,110,101,100,32,99,104,97,114,41,42,115,61,61,40,117,110,115,105,103,110,101,100,32,99,104,97,114,41,99,41,32,108,97,115,116,61,40,99,104,97,114,32,42,41,115,59,10,32,32,32,32,125,32,119,104,105,108,101,40,42,115,43,43,41,59,10,32,32,32,32,114,101,116,117,114,110,32,108,97,115,116,59,10,125,10,99,104,97,114,32,42,115,116,114,115,116,114,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,99,111,110,115,116,32,99,104,97,114,32,42,115,117,98,41,32,123,10,32,32,32,32,115,105,122,101,95,116,32,110,61,115,116,114,108,101,110,40,115,117,98,41,59,10,32,32,32,32,105,102,40,33,110,41,32,114,101,116,117,114,110,32,40,99,104,97,114,32,42,41,115,59,10,32,32,32,32,119,104,105,108,101,40,42,115,41,32,123,10,32,32,32,32,32,32,32,32,105,102,40,42,115,61,61,42,115,117,98,32,38,38,32,33,115,116,114,110,99,109,112,40,115,44,115,117,98,44,110,41,41,32,114,101,116,117,114,110,32,40,99,104,97,114,32,42,41,115,59,10,32,32,32,32,32,32,32,32,43,43,115,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,115,105,122,101,95,116,32,115,116,114,115,112,110,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,99,111,110,115,116,32,99,104,97,114,32,42,115,101,116,41,32,123,10,32,32,32,32,115,105,122,101,95,116,32,110,61,48,59,10,32,32,32,32,119,104,105,108,101,40,115,91,110,93,32,38,38,32,115,116,114,99,104,114,40,115,101,116,44,115,91,110,93,41,41,32,43,43,110,59,10,32,32,32,32,114,101,116,117,114,110,32,110,59,10,125,10,115,105,122,101,95,116,32,115,116,114,99,115,112,110,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,99,111,110,115,116,32,99,104,97,114,32,42,115,101,116,41,32,123,10,32,32,32,32,115,105,122,101,95,116,32,110,61,48,59,10,32,32,32,32,119,104,105,108,101,40,115,91,110,93,32,38,38,32,33,115,116,114,99,104,114,40,115,101,116,44,115,91,110,93,41,41,32,43,43,110,59,10,32,32,32,32,114,101,116,117,114,110,32,110,59,10,125,10,99,104,97,114,32,42,115,116,114,112,98,114,107,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,99,111,110,115,116,32,99,104,97,114,32,42,115,101,116,41,32,123,10,32,32,32,32,115,43,61,115,116,114,99,115,112,110,40,115,44,115,101,116,41,59,10,32,32,32,32,114,101,116,117,114,110,32,42,115,63,40,99,104,97,114,32,42,41,115,58,48,59,10,125,10,99,104,97,114,32,42,115,116,114,116,111,107,95,114,40,99,104,97,114,32,42,115,44,99,111,110,115,116,32,99,104,97,114,32,42,100,101,108,105,109,44,99,104,97,114,32,42,42,110,101,120,116,41,32,123,10,32,32,32,32,105,102,40,33,115,41,32,115,61,42,110,101,120,116,59,10,32,32,32,32,105,102,40,33,115,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,115,43,61,115,116,114,115,112,110,40,115,44,100,101,108,105,109,41,59,10,32,32,32,32,99,104,97,114,32,42,101,110,100,61,115,43,115,116,114,99,115,112,110,40,115,44,100,101,108,105,109,41,59,10,32,32,32,32,105,102,40,42,101,110,100,41,32,42,101,110,100,43,43,61,48,59,10,32,32,32,32,42,110,101,120,116,61,101,110,100,59,10,32,32,32,32,114,101,116,117,114,110,32,42,115,63,115,58,48,59,10,125,10,99,104,97,114,32,42,115,116,114,116,111,107,40,99,104,97,114,32,42,115,44,99,111,110,115,116,32,99,104,97,114,32,42,100,101,108,105,109,41,32,123,10,32,32,32,32,115,116,97,116,105,99,32,99,104,97,114,32,42,110,101,120,116,59,10,32,32,32,32,114,101,116,117,114,110,32,115,116,114,116,111,107,95,114,40,115,44,100,101,108,105,109,44,38,110,101,120,116,41,59,10,125,10,10,105,110,116,32,101,114,114,110,111,59,10,115,116,97,116,105,99,32,105,110,116,32,100,105,103,105,116,95,118,97,108,117,101,40,117,110,115,105,103,110,101,100,32,99,104,97,114,32,99,41,32,123,10,32,32,32,32,105,102,40,105,115,100,105,103,105,116,40,99,41,41,32,114,101,116,117,114,110,32,99,45,39,48,39,59,10,32,32,32,32,105,102,40,105,115,97,108,112,104,97,40,99,41,41,32,114,101,116,117,114,110,32,40,99,124,51,50,41,45,39,97,39,43,49,48,59,10,32,32,32,32,114,101,116,117,114,110,32,51,54,59,10,125,10,115,116,97,116,105,99,32,117,110,115,105,103,110,101,100,32,108,111,110,103,32,112,97,114,115,101,95,105,110,116,101,103,101,114,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,99,104,97,114,32,42,42,101,110,100,44,105,110,116,32,98,97,115,101,44,105,110,116,32,117,110,115,41,32,123,10,32,32,32,32,105,102,40,101,110,100,41,32,42,101,110,100,61,40,99,104,97,114,32,42,41,115,59,10,32,32,32,32,105,102,40,98,97,115,101,32,38,38,32,40,98,97,115,101,60,50,32,124,124,32,98,97,115,101,62,51,54,41,41,32,123,101,114,114,110,111,61,50,50,59,32,114,101,116,117,114,110,32,48,59,125,10,32,32,32,32,119,104,105,108,101,40,105,115,115,112,97,99,101,40,42,115,41,41,32,43,43,115,59,10,32,32,32,32,105,110,116,32,110,101,103,97,116,105,118,101,61,42,115,61,61,39,45,39,59,10,32,32,32,32,105,102,40,110,101,103,97,116,105,118,101,32,124,124,32,42,115,61,61,39,43,39,41,32,43,43,115,59,10,32,32,32,32,105,102,40,40,98,97,115,101,61,61,48,32,124,124,32,98,97,115,101,61,61,49,54,41,32,38,38,32,115,91,48,93,61,61,39,48,39,32,38,38,32,40,115,91,49,93,61,61,39,120,39,32,124,124,32,115,91,49,93,61,61,39,88,39,41,32,38,38,32,105,115,120,100,105,103,105,116,40,115,91,50,93,41,41,32,123,10,32,32,32,32,32,32,32,32,115,43,61,50,59,10,32,32,32,32,32,32,32,32,98,97,115,101,61,49,54,59,10,32,32,32,32,125,10,32,32,32,32,105,102,40,33,98,97,115,101,41,32,98,97,115,101,61,42,115,61,61,39,48,39,63,56,58,49,48,59,10,32,32,32,32,117,110,115,105,103,110,101,100,32,108,111,110,103,32,108,105,109,105,116,61,117,110,115,63,126,48,85,76,58,40,126,48,85,76,62,62,49,41,43,110,101,103,97,116,105,118,101,59,10,32,32,32,32,117,110,115,105,103,110,101,100,32,108,111,110,103,32,118,97,108,117,101,61,48,44,99,117,116,111,102,102,61,108,105,109,105,116,47,98,97,115,101,59,10,32,32,32,32,105,110,116,32,111,118,101,114,102,108,111,119,61,48,44,100,105,103,105,116,59,10,32,32,32,32,99,111,110,115,116,32,99,104,97,114,32,42,102,105,114,115,116,61,115,59,10,32,32,32,32,119,104,105,108,101,40,40,100,105,103,105,116,61,100,105,103,105,116,95,118,97,108,117,101,40,42,115,41,41,60,98,97,115,101,41,32,123,10,32,32,32,32,32,32,32,32,105,102,40,118,97,108,117,101,62,99,117,116,111,102,102,32,124,124,32,40,118,97,108,117,101,61,61,99,117,116,111,102,102,32,38,38,32,40,117,110,115,105,103,110,101,100,41,100,105,103,105,116,62,108,105,109,105,116,37,98,97,115,101,41,41,32,111,118,101,114,102,108,111,119,61,49,59,10,32,32,32,32,32,32,32,32,101,108,115,101,32,118,97,108,117,101,61,118,97,108,117,101,42,98,97,115,101,43,100,105,103,105,116,59,10,32,32,32,32,32,32,32,32,43,43,115,59,10,32,32,32,32,125,10,32,32,32,32,105,102,40,101,110,100,32,38,38,32,115,33,61,102,105,114,115,116,41,32,42,101,110,100,61,40,99,104,97,114,32,42,41,115,59,10,32,32,32,32,105,102,40,111,118,101,114,102,108,111,119,41,32,123,101,114,114,110,111,61,51,52,59,32,114,101,116,117,114,110,32,117,110,115,63,108,105,109,105,116,58,110,101,103,97,116,105,118,101,63,45,108,105,109,105,116,58,108,105,109,105,116,59,125,10,32,32,32,32,114,101,116,117,114,110,32,110,101,103,97,116,105,118,101,63,45,118,97,108,117,101,58,118,97,108,117,101,59,10,125,10,108,111,110,103,32,115,116,114,116,111,108,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,99,104,97,114,32,42,42,101,110,100,44,105,110,116,32,98,97,115,101,41,32,123,114,101,116,117,114,110,32,112,97,114,115,101,95,105,110,116,101,103,101,114,40,115,44,101,110,100,44,98,97,115,101,44,48,41,59,125,10,117,110,115,105,103,110,101,100,32,108,111,110,103,32,115,116,114,116,111,117,108,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,99,104,97,114,32,42,42,101,110,100,44,105,110,116,32,98,97,115,101,41,32,123,114,101,116,117,114,110,32,112,97,114,115,101,95,105,110,116,101,103,101,114,40,115,44,101,110,100,44,98,97,115,101,44,49,41,59,125,10,108,111,110,103,32,108,111,110,103,32,115,116,114,116,111,108,108,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,99,104,97,114,32,42,42,101,110,100,44,105,110,116,32,98,97,115,101,41,32,123,114,101,116,117,114,110,32,115,116,114,116,111,108,40,115,44,101,110,100,44,98,97,115,101,41,59,125,10,117,110,115,105,103,110,101,100,32,108,111,110,103,32,108,111,110,103,32,115,116,114,116,111,117,108,108,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,99,104,97,114,32,42,42,101,110,100,44,105,110,116,32,98,97,115,101,41,32,123,114,101,116,117,114,110,32,115,116,114,116,111,117,108,40,115,44,101,110,100,44,98,97,115,101,41,59,125,10,105,110,116,32,97,116,111,105,40,99,111,110,115,116,32,99,104,97,114,32,42,115,41,32,123,114,101,116,117,114,110,32,115,116,114,116,111,108,40,115,44,48,44,49,48,41,59,125,10,108,111,110,103,32,97,116,111,108,40,99,111,110,115,116,32,99,104,97,114,32,42,115,41,32,123,114,101,116,117,114,110,32,115,116,114,116,111,108,40,115,44,48,44,49,48,41,59,125,10,108,111,110,103,32,108,111,110,103,32,97,116,111,108,108,40,99,111,110,115,116,32,99,104,97,114,32,42,115,41,32,123,114,101,116,117,114,110,32,115,116,114,116,111,108,40,115,44,48,44,49,48,41,59,125,10,10,10,105,110,116,32,116,111,108,111,119,101,114,40,105,110,116,32,99,41,10,123,10,32,32,32,32,105,102,32,40,105,115,117,112,112,101,114,40,99,41,41,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,99,32,124,32,51,50,59,10,32,32,32,32,114,101,116,117,114,110,32,99,59,10,125,10,10,10,10,105,110,116,32,116,111,117,112,112,101,114,40,105,110,116,32,99,41,10,123,10,32,32,32,32,105,102,32,40,105,115,108,111,119,101,114,40,99,41,41,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,99,32,38,32,48,120,53,102,59,10,32,32,32,32,114,101,116,117,114,110,32,99,59,10,125,10,10,10,10,105,110,116,32,97,98,115,40,105,110,116,32,97,41,10,123,10,32,32,32,32,114,101,116,117,114,110,32,97,32,62,32,48,32,63,32,97,32,58,32,45,97,59,10,125,10,10,10,108,111,110,103,32,108,97,98,115,40,108,111,110,103,32,97,41,10,123,10,32,32,32,32,114,101,116,117,114,110,32,97,32,62,32,48,32,63,32,97,32,58,32,45,97,59,10,125,10,10,10,108,111,110,103,32,108,111,110,103,32,108,108,97,98,115,40,108,111,110,103,32,108,111,110,103,32,97,41,10,123,10,32,32,32,32,114,101,116,117,114,110,32,97,32,62,32,48,32,63,32,97,32,58,32,45,97,59,10,125,10,10,10,10,115,116,97,116,105,99,32,117,105,110,116,54,52,95,116,32,115,101,101,100,59,10,10,118,111,105,100,32,115,114,97,110,100,40,117,110,115,105,103,110,101,100,32,115,41,10,123,10,32,32,32,32,115,101,101,100,32,61,32,115,32,45,32,49,59,10,125,10,10,105,110,116,32,114,97,110,100,40,118,111,105,100,41,10,123,10,32,32,32,32,115,101,101,100,32,61,32,54,51,54,52,49,51,54,50,50,51,56,52,54,55,57,51,48,48,53,85,76,76,32,42,32,115,101,101,100,32,43,32,49,59,10,32,32,32,32,114,101,116,117,114,110,32,115,101,101,100,32,62,62,32,51,51,59,10,125,10,10,0
ktcc_L_str_37:
        db 117,110,107,110,111,119,110,32,101,115,99,97,112,101,32,115,101,113,117,101,110,99,101,58,32,39,92,37,99,39,0
ktcc_L_str_38:
        db 117,110,107,110,111,119,110,32,101,115,99,97,112,101,32,115,101,113,117,101,110,99,101,58,32,39,92,120,37,120,39,0
ktcc_L_str_39:
        db 109,101,109,111,114,121,32,102,117,108,108,32,40,114,101,97,108,108,111,99,41,0
ktcc_L_str_40:
        db 37,108,108,117,0
ktcc_L_str_41:
        db 60,102,108,111,97,116,62,0
ktcc_L_str_42:
        db 60,100,111,117,98,108,101,62,0
ktcc_L_str_43:
        db 60,108,111,110,103,32,100,111,117,98,108,101,62,0
ktcc_L_str_44:
        db 60,108,105,110,101,110,117,109,98,101,114,62,0
ktcc_L_str_45:
        db 46,46,46,0
ktcc_L_str_46:
        db 60,60,61,0
ktcc_L_str_47:
        db 62,62,61,0
        align 16
tok_two_chars:
        db 60,61,158,62,61,157,33,61,149,38,38,160,124,124,161,43,43,164,45,45,162,61,61,148,60,60,1,62,62,2,43,61,171,45,61,173,42,61,170,47,61,175,37,61,165,38,61,166,94,61,222,124,61,252,45,62,199,46,46,168,35,35,202,0
ktcc_L_str_48:
        db 60,37,48,50,120,62,0
ktcc_L_str_49:
        db 76,46,37,117,0
ktcc_L_str_50:
        db 109,105,115,115,105,110,103,32,35,101,110,100,105,102,0
ktcc_L_str_51:
        db 117,110,114,101,99,111,103,110,105,122,101,100,32,99,104,97,114,97,99,116,101,114,32,92,120,37,48,50,120,0
ktcc_L_str_52:
        db 115,116,114,97,121,32,39,92,39,32,105,110,32,112,114,111,103,114,97,109,0
ktcc_L_str_53:
        db 39,35,105,110,99,108,117,100,101,39,32,101,120,112,101,99,116,115,32,34,70,73,76,69,78,65,77,69,34,32,111,114,32,60,70,73,76,69,78,65,77,69,62,0
ktcc_L_str_54:
        db 35,105,110,99,108,117,100,101,32,114,101,99,117,114,115,105,111,110,32,116,111,111,32,100,101,101,112,0
ktcc_L_str_55:
        db 47,0
ktcc_L_str_56:
        db 105,110,99,108,117,100,101,32,102,105,108,101,32,39,37,115,39,32,110,111,116,32,102,111,117,110,100,0
ktcc_L_str_57:
        db 105,110,118,97,108,105,100,32,97,114,103,117,109,101,110,116,32,102,111,114,32,39,35,105,102,37,115,100,101,102,39,0
ktcc_L_str_58:
        db 110,0
ktcc_L_str_59:
        db 109,101,109,111,114,121,32,102,117,108,108,32,40,105,102,100,101,102,41,0
ktcc_L_str_60:
        db 35,101,108,115,101,32,119,105,116,104,111,117,116,32,109,97,116,99,104,105,110,103,32,35,105,102,0
ktcc_L_str_61:
        db 35,101,108,115,101,32,97,102,116,101,114,32,35,101,108,115,101,0
ktcc_L_str_62:
        db 35,101,108,105,102,32,119,105,116,104,111,117,116,32,109,97,116,99,104,105,110,103,32,35,105,102,0
ktcc_L_str_63:
        db 35,101,108,105,102,32,97,102,116,101,114,32,35,101,108,115,101,0
ktcc_L_str_64:
        db 35,101,110,100,105,102,32,119,105,116,104,111,117,116,32,109,97,116,99,104,105,110,103,32,35,105,102,0
ktcc_L_str_65:
        db 119,114,111,110,103,32,35,108,105,110,101,32,102,111,114,109,97,116,0
ktcc_L_str_66:
        db 35,101,114,114,111,114,32,37,115,0
ktcc_L_str_67:
        db 35,119,97,114,110,105,110,103,32,37,115,0
ktcc_L_str_68:
        db 73,103,110,111,114,105,110,103,32,117,110,107,110,111,119,110,32,112,114,101,112,114,111,99,101,115,115,105,110,103,32,100,105,114,101,99,116,105,118,101,32,35,37,115,0
ktcc_L_str_69:
        db 105,110,118,97,108,105,100,32,109,97,99,114,111,32,110,97,109,101,32,39,37,115,39,0
ktcc_L_str_70:
        db 98,97,100,32,109,97,99,114,111,32,112,97,114,97,109,101,116,101,114,32,108,105,115,116,0
ktcc_L_str_71:
        db 39,35,35,39,32,99,97,110,110,111,116,32,97,112,112,101,97,114,32,97,116,32,101,105,116,104,101,114,32,101,110,100,32,111,102,32,109,97,99,114,111,0
ktcc_L_str_72:
        db 105,110,99,111,109,112,97,116,105,98,108,101,32,116,121,112,101,115,32,102,111,114,32,114,101,100,101,102,105,110,105,116,105,111,110,32,111,102,32,39,37,115,39,0
ktcc_L_str_73:
        db 37,115,32,114,101,100,101,102,105,110,101,100,0
ktcc_L_str_74:
        db 47,47,32,35,100,101,102,105,110,101,32,37,115,0
ktcc_L_str_75:
        db 40,0
ktcc_L_str_76:
        db 37,115,0
ktcc_L_str_77:
        db 44,0
ktcc_L_str_78:
        db 41,0
ktcc_L_str_79:
        db 10,0
ktcc_L_str_80:
        db 35,108,105,110,101,32,37,100,32,34,37,115,34,10,0
ktcc_L_str_81:
        db 35,32,37,100,32,34,37,115,34,37,115,10,0
ktcc_L_str_84:
        db 37,115,32,0
ktcc_L_str_85:
        db 47,47,32,35,117,110,100,101,102,32,37,115,10,0
ktcc_L_str_86:
        db 37,100,0
ktcc_L_str_87:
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
ktcc_L_str_88:
        db 37,48,50,100,58,37,48,50,100,58,37,48,50,100,0
ktcc_L_str_89:
        db 109,97,99,114,111,32,39,37,115,39,32,117,115,101,100,32,119,105,116,104,32,116,111,111,32,109,97,110,121,32,97,114,103,115,0
ktcc_L_str_90:
        db 109,97,99,114,111,32,39,37,115,39,32,117,115,101,100,32,119,105,116,104,32,116,111,111,32,102,101,119,32,97,114,103,115,0
ktcc_L_str_91:
        db 37,115,32,101,120,112,101,99,116,101,100,0
ktcc_L_str_92:
        db 109,97,99,114,111,32,112,97,114,97,109,101,116,101,114,32,97,102,116,101,114,32,39,35,39,0
ktcc_L_str_93:
        db 110,117,109,98,101,114,32,116,111,111,32,108,111,110,103,0
ktcc_L_str_94:
        db 105,110,118,97,108,105,100,32,100,105,103,105,116,0
ktcc_L_str_95:
        db 101,120,112,111,110,101,110,116,0
ktcc_L_str_96:
        db 101,120,112,111,110,101,110,116,32,100,105,103,105,116,115,0
ktcc_L_str_97:
        db 105,110,116,101,103,101,114,32,99,111,110,115,116,97,110,116,32,111,118,101,114,102,108,111,119,0
ktcc_L_str_98:
        db 116,104,114,101,101,32,39,108,39,115,32,105,110,32,105,110,116,101,103,101,114,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_99:
        db 105,110,99,111,114,114,101,99,116,32,105,110,116,101,103,101,114,32,115,117,102,102,105,120,58,32,37,115,0
ktcc_L_str_100:
        db 116,119,111,32,39,117,39,115,32,105,110,32,105,110,116,101,103,101,114,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_101:
        db 105,110,118,97,108,105,100,32,110,117,109,98,101,114,10,0
ktcc_L_str_102:
        db 99,111,110,115,116,97,110,116,32,101,120,112,114,101,115,115,105,111,110,0
ktcc_L_str_103:
        db 101,120,112,101,99,116,101,100,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_104:
        db 112,111,105,110,116,101,114,32,110,111,116,32,97,99,99,101,112,116,101,100,32,102,111,114,32,117,110,97,114,121,32,112,108,117,115,0
ktcc_L_str_105:
        db 115,105,122,101,111,102,32,97,112,112,108,105,101,100,32,116,111,32,97,110,32,105,110,99,111,109,112,108,101,116,101,32,116,121,112,101,0
ktcc_L_str_106:
        db 37,115,32,111,110,108,121,32,116,97,107,101,115,32,112,111,115,105,116,105,118,101,32,105,110,116,101,103,101,114,115,0
ktcc_L_str_107:
        db 95,95,98,117,105,108,116,105,110,95,114,101,116,117,114,110,95,97,100,100,114,101,115,115,0
ktcc_L_str_108:
        db 95,95,98,117,105,108,116,105,110,95,102,114,97,109,101,95,97,100,100,114,101,115,115,0
ktcc_L_str_109:
        db 108,97,98,101,108,32,105,100,101,110,116,105,102,105,101,114,0
ktcc_L_str_110:
        db 105,100,101,110,116,105,102,105,101,114,0
ktcc_L_str_111:
        db 39,37,115,39,32,117,110,100,101,99,108,97,114,101,100,0
ktcc_L_str_112:
        db 105,109,112,108,105,99,105,116,32,100,101,99,108,97,114,97,116,105,111,110,32,111,102,32,102,117,110,99,116,105,111,110,32,39,37,115,39,0
ktcc_L_str_113:
        db 115,116,114,117,99,116,32,111,114,32,117,110,105,111,110,0
ktcc_L_str_114:
        db 102,105,101,108,100,32,110,97,109,101,0
ktcc_L_str_115:
        db 102,105,101,108,100,32,110,111,116,32,102,111,117,110,100,58,32,37,115,0
ktcc_L_str_116:
        db 102,117,110,99,116,105,111,110,32,112,111,105,110,116,101,114,0
ktcc_L_str_117:
        db 116,111,111,32,102,101,119,32,97,114,103,117,109,101,110,116,115,32,116,111,32,102,117,110,99,116,105,111,110,0
ktcc_L_str_118:
        db 117,110,107,110,111,119,110,32,116,121,112,101,32,115,105,122,101,0
ktcc_L_str_119:
        db 117,110,101,120,112,101,99,116,101,100,32,101,110,100,32,111,102,32,102,105,108,101,32,105,110,32,105,110,105,116,105,97,108,105,122,101,114,0
ktcc_L_str_120:
        db 99,104,97,114,97,99,116,101,114,32,97,114,114,97,121,32,105,110,105,116,105,97,108,105,122,101,114,32,109,117,115,116,32,98,101,32,97,32,108,105,116,101,114,97,108,44,32,111,112,116,105,111,110,97,108,108,121,32,101,110,99,108,111,115,101,100,32,105,110,32,98,114,97,99,101,115,0
ktcc_L_str_121:
        db 105,110,105,116,105,97,108,105,122,101,114,45,115,116,114,105,110,103,32,102,111,114,32,97,114,114,97,121,32,105,115,32,116,111,111,32,108,111,110,103,0
ktcc_L_str_122:
        db 105,110,100,101,120,32,116,111,111,32,108,97,114,103,101,0
ktcc_L_str_123:
        db 99,97,115,116,0
ktcc_L_str_124:
        db 46,114,101,108,97,37,115,0
ktcc_L_str_125:
        db 105,110,105,116,105,97,108,105,122,101,114,32,101,108,101,109,101,110,116,32,105,115,32,110,111,116,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_126:
        db 105,110,105,116,105,97,108,105,122,101,114,32,101,108,101,109,101,110,116,32,105,115,32,110,111,116,32,99,111,109,112,117,116,97,98,108,101,32,97,116,32,108,111,97,100,32,116,105,109,101,0
ktcc_L_str_127:
        db 99,97,110,110,111,116,32,99,97,115,116,32,102,114,111,109,47,116,111,32,118,111,105,100,0
ktcc_L_str_128:
        db 97,115,115,105,103,110,109,101,110,116,32,111,102,32,114,101,97,100,45,111,110,108,121,32,108,111,99,97,116,105,111,110,0
ktcc_L_str_129:
        db 97,115,115,105,103,110,109,101,110,116,32,109,97,107,101,115,32,112,111,105,110,116,101,114,32,102,114,111,109,32,105,110,116,101,103,101,114,32,119,105,116,104,111,117,116,32,97,32,99,97,115,116,0
ktcc_L_str_130:
        db 97,115,115,105,103,110,109,101,110,116,32,102,114,111,109,32,105,110,99,111,109,112,97,116,105,98,108,101,32,112,111,105,110,116,101,114,32,116,121,112,101,0
ktcc_L_str_131:
        db 97,115,115,105,103,110,109,101,110,116,32,100,105,115,99,97,114,100,115,32,113,117,97,108,105,102,105,101,114,115,32,102,114,111,109,32,112,111,105,110,116,101,114,32,116,97,114,103,101,116,32,116,121,112,101,0
ktcc_L_str_132:
        db 97,115,115,105,103,110,109,101,110,116,32,109,97,107,101,115,32,105,110,116,101,103,101,114,32,102,114,111,109,32,112,111,105,110,116,101,114,32,119,105,116,104,111,117,116,32,97,32,99,97,115,116,0
ktcc_L_str_133:
        db 99,97,110,110,111,116,32,99,97,115,116,32,39,37,115,39,32,116,111,32,39,37,115,39,0
ktcc_L_str_134:
        db 99,111,110,115,116,32,0
ktcc_L_str_135:
        db 118,111,108,97,116,105,108,101,32,0
ktcc_L_str_136:
        db 117,110,115,105,103,110,101,100,32,0
ktcc_L_str_137:
        db 115,105,103,110,101,100,32,0
ktcc_L_str_138:
        db 118,111,105,100,0
ktcc_L_str_139:
        db 95,66,111,111,108,0
ktcc_L_str_140:
        db 99,104,97,114,0
ktcc_L_str_141:
        db 115,104,111,114,116,0
ktcc_L_str_142:
        db 105,110,116,0
ktcc_L_str_143:
        db 108,111,110,103,0
ktcc_L_str_144:
        db 108,111,110,103,32,108,111,110,103,0
ktcc_L_str_145:
        db 102,108,111,97,116,0
ktcc_L_str_146:
        db 100,111,117,98,108,101,0
ktcc_L_str_147:
        db 108,111,110,103,32,100,111,117,98,108,101,0
ktcc_L_str_148:
        db 115,116,114,117,99,116,32,0
ktcc_L_str_149:
        db 101,110,117,109,32,0
ktcc_L_str_150:
        db 60,97,110,111,110,121,109,111,117,115,62,0
ktcc_L_str_151:
        db 44,32,0
ktcc_L_str_152:
        db 37,115,91,37,108,100,93,0
ktcc_L_str_153:
        db 42,0
ktcc_L_str_154:
        db 32,0
ktcc_L_str_155:
        db 97,114,114,97,121,32,116,121,112,101,0
ktcc_L_str_156:
        db 105,110,118,97,108,105,100,32,105,110,100,101,120,0
ktcc_L_str_157:
        db 115,116,114,117,99,116,47,117,110,105,111,110,32,116,121,112,101,0
ktcc_L_str_158:
        db 102,105,101,108,100,0
ktcc_L_str_160:
        db 116,111,111,32,109,97,110,121,32,102,105,101,108,100,32,105,110,105,116,0
ktcc_L_str_161:
        db 114,97,110,103,101,32,105,110,105,116,32,110,111,116,32,115,117,112,112,111,114,116,101,100,32,121,101,116,32,102,111,114,32,100,121,110,97,109,105,99,32,115,116,111,114,97,103,101,0
ktcc_L_str_162:
        db 116,111,111,32,109,97,110,121,32,98,97,115,105,99,32,116,121,112,101,115,0
ktcc_L_str_163:
        db 115,105,103,110,101,100,32,97,110,100,32,117,110,115,105,103,110,101,100,32,109,111,100,105,102,105,101,114,0
ktcc_L_str_164:
        db 115,116,114,117,99,116,47,117,110,105,111,110,47,101,110,117,109,32,110,97,109,101,0
ktcc_L_str_165:
        db 105,110,118,97,108,105,100,32,116,121,112,101,0
ktcc_L_str_166:
        db 115,116,114,117,99,116,47,117,110,105,111,110,47,101,110,117,109,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
ktcc_L_str_167:
        db 114,101,100,101,102,105,110,105,116,105,111,110,32,111,102,32,101,110,117,109,101,114,97,116,111,114,32,39,37,115,39,0
ktcc_L_str_168:
        db 102,108,101,120,105,98,108,101,32,97,114,114,97,121,32,109,101,109,98,101,114,32,39,37,115,39,32,110,111,116,32,97,116,32,116,104,101,32,101,110,100,32,111,102,32,115,116,114,117,99,116,0
ktcc_L_str_169:
        db 102,105,101,108,100,32,39,37,115,39,32,104,97,115,32,105,110,99,111,109,112,108,101,116,101,32,116,121,112,101,0
ktcc_L_str_170:
        db 105,110,118,97,108,105,100,32,116,121,112,101,32,102,111,114,32,39,37,115,39,0
ktcc_L_str_171:
        db 110,101,103,97,116,105,118,101,32,119,105,100,116,104,32,105,110,32,98,105,116,45,102,105,101,108,100,32,39,37,115,39,0
ktcc_L_str_172:
        db 122,101,114,111,32,119,105,100,116,104,32,102,111,114,32,98,105,116,45,102,105,101,108,100,32,39,37,115,39,0
ktcc_L_str_173:
        db 98,105,116,102,105,101,108,100,115,32,109,117,115,116,32,104,97,118,101,32,115,99,97,108,97,114,32,116,121,112,101,0
ktcc_L_str_174:
        db 119,105,100,116,104,32,111,102,32,39,37,115,39,32,101,120,99,101,101,100,115,32,105,116,115,32,116,121,112,101,0
ktcc_L_str_175:
        db 97,116,116,114,105,98,117,116,101,32,110,97,109,101,0
ktcc_L_str_176:
        db 115,101,99,116,105,111,110,32,110,97,109,101,0
ktcc_L_str_177:
        db 97,108,105,97,115,40,34,116,97,114,103,101,116,34,41,0
ktcc_L_str_178:
        db 118,105,115,105,98,105,108,105,116,121,40,34,100,101,102,97,117,108,116,124,104,105,100,100,101,110,124,105,110,116,101,114,110,97,108,124,112,114,111,116,101,99,116,101,100,34,41,0
ktcc_L_str_179:
        db 100,101,102,97,117,108,116,0
ktcc_L_str_180:
        db 104,105,100,100,101,110,0
ktcc_L_str_181:
        db 105,110,116,101,114,110,97,108,0
ktcc_L_str_182:
        db 112,114,111,116,101,99,116,101,100,0
ktcc_L_str_183:
        db 97,108,105,103,110,109,101,110,116,32,109,117,115,116,32,98,101,32,97,32,112,111,115,105,116,105,118,101,32,112,111,119,101,114,32,111,102,32,116,119,111,0
ktcc_L_str_184:
        db 95,95,109,111,100,101,95,95,40,37,115,41,32,110,111,116,32,115,117,112,112,111,114,116,101,100,10,0
ktcc_L_str_185:
        db 39,37,115,39,32,97,116,116,114,105,98,117,116,101,32,105,103,110,111,114,101,100,0
ktcc_L_str_186:
        db 112,97,114,97,109,101,116,101,114,32,100,101,99,108,97,114,101,100,32,97,115,32,118,111,105,100,0
ktcc_L_str_187:
        db 105,110,118,97,108,105,100,32,97,114,114,97,121,32,115,105,122,101,0
ktcc_L_str_188:
        db 115,105,122,101,32,111,102,32,118,97,114,105,97,98,108,101,32,108,101,110,103,116,104,32,97,114,114,97,121,32,115,104,111,117,108,100,32,98,101,32,97,110,32,105,110,116,101,103,101,114,0
ktcc_L_str_189:
        db 100,101,99,108,97,114,97,116,105,111,110,32,111,102,32,97,110,32,97,114,114,97,121,32,111,102,32,102,117,110,99,116,105,111,110,115,0
ktcc_L_str_190:
        db 117,110,115,117,112,112,111,114,116,101,100,32,101,120,112,114,101,115,115,105,111,110,32,116,121,112,101,0
ktcc_L_str_191:
        db 99,97,110,110,111,116,32,98,114,101,97,107,0
ktcc_L_str_192:
        db 99,97,110,110,111,116,32,99,111,110,116,105,110,117,101,0
ktcc_L_str_193:
        db 115,119,105,116,99,104,0
ktcc_L_str_194:
        db 101,109,112,116,121,32,99,97,115,101,32,114,97,110,103,101,0
ktcc_L_str_195:
        db 116,111,111,32,109,97,110,121,32,39,100,101,102,97,117,108,116,39,0
ktcc_L_str_196:
        db 112,111,105,110,116,101,114,0
ktcc_L_str_197:
        db 100,117,112,108,105,99,97,116,101,32,108,97,98,101,108,32,39,37,115,39,0
ktcc_L_str_198:
        db 100,101,112,114,101,99,97,116,101,100,32,117,115,101,32,111,102,32,108,97,98,101,108,32,97,116,32,101,110,100,32,111,102,32,99,111,109,112,111,117,110,100,32,115,116,97,116,101,109,101,110,116,0
ktcc_L_str_199:
        db 108,97,98,101,108,32,39,37,115,39,32,100,101,99,108,97,114,101,100,32,98,117,116,32,110,111,116,32,117,115,101,100,0
ktcc_L_str_200:
        db 108,97,98,101,108,32,39,37,115,39,32,117,115,101,100,32,98,117,116,32,110,111,116,32,100,101,102,105,110,101,100,0
ktcc_L_str_201:
        db 117,110,110,97,109,101,100,32,115,116,114,117,99,116,47,117,110,105,111,110,32,116,104,97,116,32,100,101,102,105,110,101,115,32,110,111,32,105,110,115,116,97,110,99,101,115,0
ktcc_L_str_202:
        db 102,117,110,99,116,105,111,110,32,119,105,116,104,111,117,116,32,102,105,108,101,32,115,99,111,112,101,32,99,97,110,110,111,116,32,98,101,32,115,116,97,116,105,99,0
ktcc_L_str_203:
        db 59,0
ktcc_L_str_204:
        db 99,97,110,110,111,116,32,117,115,101,32,108,111,99,97,108,32,102,117,110,99,116,105,111,110,115,0
ktcc_L_str_205:
        db 102,117,110,99,116,105,111,110,32,100,101,102,105,110,105,116,105,111,110,0
ktcc_L_str_206:
        db 114,101,100,101,102,105,110,105,116,105,111,110,32,111,102,32,39,37,115,39,0
ktcc_L_str_207:
        db 117,110,101,120,112,101,99,116,101,100,32,101,110,100,32,111,102,32,102,105,108,101,0
ktcc_L_str_208:
        db 86,97,114,105,97,98,108,101,32,108,101,110,103,116,104,32,97,114,114,97,121,32,99,97,110,110,111,116,32,98,101,32,105,110,105,116,105,97,108,105,122,101,100,0
ktcc_L_str_209:
        db 117,110,115,117,112,112,111,114,116,101,100,32,102,111,114,119,97,114,100,32,95,95,97,108,105,97,115,95,95,32,97,116,116,114,105,98,117,116,101,0
ktcc_L_str_210:
        db 39,59,39,0
ktcc_L_str_211:
        db 115,116,114,105,110,103,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_212:
        db 58,97,115,109,58,0
ktcc_L_str_213:
        db 39,58,39,0
ktcc_L_str_214:
        db 101,110,100,32,111,102,32,108,105,110,101,0
ktcc_L_str_215:
        db 105,110,118,97,108,105,100,32,112,50,97,108,105,103,110,44,32,109,117,115,116,32,98,101,32,98,101,116,119,101,101,110,32,48,32,97,110,100,32,51,48,0
ktcc_L_str_216:
        db 54,52,32,98,105,116,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_217:
        db 99,111,110,115,116,97,110,116,0
ktcc_L_str_218:
        db 114,101,112,101,97,116,32,60,32,48,59,32,46,102,105,108,108,32,105,103,110,111,114,101,100,0
ktcc_L_str_219:
        db 115,105,122,101,32,60,32,48,59,32,46,102,105,108,108,32,105,103,110,111,114,101,100,0
ktcc_L_str_220:
        db 119,101,32,97,116,32,101,110,100,32,111,102,32,102,105,108,101,44,32,46,101,110,100,114,32,110,111,116,32,102,111,117,110,100,0
ktcc_L_str_221:
        db 97,116,116,101,109,112,116,32,116,111,32,46,111,114,103,32,98,97,99,107,119,97,114,100,115,0
ktcc_L_str_222:
        db 37,115,37,100,0
ktcc_L_str_223:
        db 105,103,110,111,114,105,110,103,32,46,102,105,108,101,32,37,115,0
ktcc_L_str_224:
        db 105,103,110,111,114,105,110,103,32,46,105,100,101,110,116,32,37,115,0
ktcc_L_str_225:
        db 108,97,98,101,108,32,110,111,116,32,102,111,117,110,100,58,32,37,115,0
ktcc_L_str_226:
        db 105,103,110,111,114,105,110,103,32,46,115,105,122,101,32,37,115,44,42,0
ktcc_L_str_227:
        db 102,117,110,99,116,105,111,110,0
ktcc_L_str_228:
        db 83,84,84,95,70,85,78,67,0
ktcc_L_str_229:
        db 99,104,97,110,103,101,32,116,121,112,101,32,111,102,32,39,37,115,39,32,102,114,111,109,32,48,120,37,120,32,116,111,32,39,37,115,39,32,105,103,110,111,114,101,100,0
ktcc_L_str_230:
        db 110,111,32,112,114,101,118,105,111,117,115,32,115,101,99,116,105,111,110,32,114,101,102,101,114,101,110,99,101,100,0
ktcc_L_str_231:
        db 117,110,107,110,111,119,110,32,97,115,115,101,109,98,108,101,114,32,100,105,114,101,99,116,105,118,101,32,39,46,37,115,39,0
ktcc_L_str_232:
        db 105,110,118,97,108,105,100,32,111,112,101,114,97,116,105,111,110,32,119,105,116,104,32,108,97,98,101,108,0
ktcc_L_str_233:
        db 100,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,0
ktcc_L_str_234:
        db 108,111,99,97,108,32,108,97,98,101,108,32,39,37,100,39,32,110,111,116,32,102,111,117,110,100,32,98,97,99,107,119,97,114,100,0
ktcc_L_str_235:
        db 105,110,118,97,108,105,100,32,110,117,109,98,101,114,32,115,121,110,116,97,120,0
ktcc_L_str_236:
        db 98,97,100,32,101,120,112,114,101,115,115,105,111,110,32,115,121,110,116,97,120,32,91,37,115,93,0
ktcc_L_str_237:
        db 76,46,46,37,117,0
ktcc_L_str_238:
        db 97,115,115,101,109,98,108,101,114,32,108,97,98,101,108,32,39,37,115,39,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
ktcc_L_str_239:
        db 105,110,99,111,114,114,101,99,116,32,110,117,109,98,101,114,32,111,102,32,111,112,101,114,97,110,100,115,0
ktcc_L_str_240:
        db 105,110,99,111,114,114,101,99,116,32,112,114,101,102,105,120,0
segment_prefixes:
        db 38,46,54,62,100,101
ktcc_L_str_241:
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
ktcc_L_str_242:
        db 98,97,100,32,111,112,101,114,97,110,100,32,119,105,116,104,32,111,112,99,111,100,101,32,39,37,115,39,0
ktcc_L_str_243:
        db 117,110,107,110,111,119,110,32,111,112,99,111,100,101,32,39,37,115,39,0
reg_to_size:
        db 0,0,1,0,2,0,0,0,3
ktcc_L_str_244:
        db 99,97,110,110,111,116,32,105,110,102,101,114,32,111,112,99,111,100,101,32,115,117,102,102,105,120,0
        align 16
test_bits:
        db 0,1,2,2,2,3,3,3,4,4,5,5,6,6,7,7,8,9,10,10,11,11,12,12,13,13,14,14,15,15
ktcc_L_str_245:
        db 105,110,118,97,108,105,100,32,100,105,115,112,108,97,99,101,109,101,110,116,0
ktcc_L_str_246:
        db 99,97,110,110,111,116,32,114,101,108,111,99,97,116,101,0
ktcc_L_str_247:
        db 117,110,107,110,111,119,110,32,114,101,103,105,115,116,101,114,0
ktcc_L_str_248:
        db 114,101,103,105,115,116,101,114,0
ktcc_L_str_249:
        db 49,44,32,50,44,32,52,32,111,114,32,56,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_250:
        db 100,101,99,108,97,114,97,116,105,111,110,32,108,105,115,116,0
ktcc_L_str_251:
        db 100,101,99,108,97,114,97,116,105,111,110,32,102,111,114,32,112,97,114,97,109,101,116,101,114,32,39,37,115,39,32,98,117,116,32,110,111,32,115,117,99,104,32,112,97,114,97,109,101,116,101,114,0
ktcc_L_str_252:
        db 115,116,111,114,97,103,101,32,99,108,97,115,115,32,115,112,101,99,105,102,105,101,100,32,102,111,114,32,39,37,115,39,0
ktcc_L_str_253:
        db 37,115,58,37,99,49,0
arg_regs:
        db 7,6,2,1,8,9
ktcc_L_str_254:
        db 105,110,116,101,114,110,97,108,32,99,111,109,112,105,108,101,114,32,101,114,114,111,114,58,32,118,115,116,97,99,107,32,108,101,97,107,32,40,37,100,41,0
ktcc_L_str_255:
        db 39,37,115,39,32,100,101,102,105,110,101,100,32,116,119,105,99,101,46,46,46,32,109,97,121,32,98,101,32,45,102,99,111,109,109,111,110,32,105,115,32,110,101,101,100,101,100,63,0
ktcc_L_str_256:
        db 73,110,32,102,105,108,101,32,105,110,99,108,117,100,101,100,32,102,114,111,109,32,37,115,58,37,100,58,10,0
ktcc_L_str_257:
        db 37,115,58,37,100,58,32,0
ktcc_L_str_258:
        db 37,115,58,32,0
ktcc_L_str_259:
        db 116,99,99,58,32,0
ktcc_L_str_260:
        db 119,97,114,110,105,110,103,58,32,0
ktcc_L_str_261:
        db 101,114,114,111,114,58,32,0
ktcc_L_str_262:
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
ktcc_L_str_263:
        db 116,111,111,32,109,97,110,121,32,97,115,109,32,111,112,101,114,97,110,100,115,0
ktcc_L_str_264:
        db 109,101,109,111,114,121,0
ktcc_L_str_265:
        db 99,99,0
ktcc_L_str_266:
        db 105,110,118,97,108,105,100,32,99,108,111,98,98,101,114,32,114,101,103,105,115,116,101,114,32,39,37,115,39,0
ktcc_L_str_267:
        db 105,110,118,97,108,105,100,32,114,101,102,101,114,101,110,99,101,32,105,110,32,99,111,110,115,116,114,97,105,110,116,32,37,100,32,40,39,37,115,39,41,0
ktcc_L_str_268:
        db 99,97,110,110,111,116,32,114,101,102,101,114,101,110,99,101,32,116,119,105,99,101,32,116,104,101,32,115,97,109,101,32,111,112,101,114,97,110,100,0
ktcc_L_str_269:
        db 39,37,99,39,32,109,111,100,105,102,105,101,114,32,99,97,110,32,111,110,108,121,32,98,101,32,97,112,112,108,105,101,100,32,116,111,32,111,117,116,112,117,116,115,0
ktcc_L_str_270:
        db 97,115,109,32,99,111,110,115,116,114,97,105,110,116,32,37,100,32,40,39,37,115,39,41,32,99,111,117,108,100,32,110,111,116,32,98,101,32,115,97,116,105,115,102,105,101,100,0
ktcc_L_str_271:
        db 99,111,117,108,100,32,110,111,116,32,102,105,110,100,32,102,114,101,101,32,111,117,116,112,117,116,32,114,101,103,105,115,116,101,114,32,102,111,114,32,114,101,108,111,97,100,105,110,103,0
ktcc_L_str_272:
        db 117,110,107,110,111,119,110,32,99,111,110,115,116,114,97,105,110,116,32,39,37,99,39,0
ktcc_L_str_273:
        db 105,110,118,97,108,105,100,32,111,112,101,114,97,110,100,32,114,101,102,101,114,101,110,99,101,32,97,102,116,101,114,32,37,37,0
ktcc_L_str_274:
        db 37,100,40,37,37,101,98,112,41,0
ktcc_L_str_275:
        db 105,110,116,101,114,110,97,108,32,99,111,109,112,105,108,101,114,32,101,114,114,111,114,0
ktcc_L_str_276:
        db 40,37,37,37,115,41,0
ktcc_L_str_277:
        db 99,97,110,110,111,116,32,117,115,101,32,98,121,116,101,32,114,101,103,105,115,116,101,114,0
ktcc_L_str_278:
        db 37,37,37,115,0
asm_gen_code.reg_saved:
        db 3,6,7
ktcc_L_str_279:
        db 108,118,97,108,117,101,0
ktcc_L_str_280:
        db 116,121,112,101,0
ktcc_L_str_281:
        db 116,111,111,32,109,97,110,121,32,97,114,103,117,109,101,110,116,115,32,116,111,32,102,117,110,99,116,105,111,110,0
ktcc_L_str_282:
        db 109,101,109,111,114,121,32,102,117,108,108,32,40,118,115,116,97,99,107,41,0
ktcc_L_str_283:
        db 99,97,110,110,111,116,32,117,115,101,32,112,111,105,110,116,101,114,115,32,104,101,114,101,0
ktcc_L_str_284:
        db 117,110,107,110,111,119,110,32,97,114,114,97,121,32,101,108,101,109,101,110,116,32,115,105,122,101,0
ktcc_L_str_285:
        db 105,110,118,97,108,105,100,32,111,112,101,114,97,110,100,115,32,102,111,114,32,98,105,110,97,114,121,32,111,112,101,114,97,116,105,111,110,0
ktcc_L_str_286:
        db 99,111,109,112,97,114,105,115,111,110,32,111,102,32,115,116,114,117,99,116,0
ktcc_L_str_287:
        db 99,111,109,112,97,114,105,115,111,110,32,98,101,116,119,101,101,110,32,112,111,105,110,116,101,114,32,97,110,100,32,105,110,116,101,103,101,114,0
ktcc_L_str_288:
        db 105,110,118,97,108,105,100,32,111,112,101,114,97,110,100,115,32,116,111,32,98,105,110,97,114,121,32,37,115,0
ktcc_L_str_289:
        db 99,111,109,112,97,114,105,115,111,110,32,111,102,32,100,105,115,116,105,110,99,116,32,112,111,105,110,116,101,114,32,116,121,112,101,115,32,108,97,99,107,115,32,97,32,99,97,115,116,0
ktcc_L_str_290:
        db 100,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,32,105,110,32,99,111,110,115,116,97,110,116,0
ktcc_L_str_291:
        db 110,111,110,112,111,114,116,97,98,108,101,32,99,111,110,118,101,114,115,105,111,110,32,102,114,111,109,32,112,111,105,110,116,101,114,32,116,111,32,99,104,97,114,47,115,104,111,114,116,0
ktcc_L_str_292:
        db 39,37,99,39,32,101,120,112,101,99,116,101,100,32,40,103,111,116,32,34,37,115,34,41,0
ktcc_L_str_293:
        db 35,101,110,100,105,102,0
ktcc_L_str_294:
        db 117,110,98,97,108,97,110,99,101,100,32,35,112,114,97,103,109,97,32,112,111,112,95,109,97,99,114,111,0
ktcc_L_str_295:
        db 35,79,78,67,69,35,0
ktcc_L_str_296:
        db 111,117,116,32,111,102,32,112,97,99,107,32,115,116,97,99,107,0
ktcc_L_str_297:
        db 35,112,114,97,103,109,97,32,37,115,32,105,115,32,105,103,110,111,114,101,100,0
ktcc_L_str_298:
        db 109,97,108,102,111,114,109,101,100,32,35,112,114,97,103,109,97,32,100,105,114,101,99,116,105,118,101,0
ktcc_L_str_299:
        db 47,47,0
ktcc_L_str_300:
        db 47,42,0
ktcc_L_str_301:
        db 117,110,101,120,112,101,99,116,101,100,32,101,110,100,32,111,102,32,102,105,108,101,32,105,110,32,99,111,109,109,101,110,116,0
ktcc_L_str_302:
        db 109,101,109,111,114,121,32,102,117,108,108,32,40,115,121,109,98,111,108,115,41,0
ktcc_L_str_303:
        db 109,105,115,115,105,110,103,32,116,101,114,109,105,110,97,116,105,110,103,32,37,99,32,99,104,97,114,97,99,116,101,114,0
ktcc_L_str_304:
        db 39,10,39,32,97,102,116,101,114,32,39,13,39,0
ktcc_L_str_305:
        db 109,101,109,111,114,121,32,102,117,108,108,32,40,109,97,108,108,111,99,41,0
ktcc_L_str_306:
        db 46,0
ktcc_L_str_307:
        db 95,95,84,73,78,89,67,95,95,0
ktcc_L_str_308:
        db 95,95,83,84,68,67,95,95,0
ktcc_L_str_309:
        db 95,95,83,84,68,67,95,86,69,82,83,73,79,78,95,95,0
ktcc_L_str_310:
        db 49,57,57,57,48,49,76,0
ktcc_L_str_311:
        db 95,95,120,56,54,95,54,52,95,95,0
ktcc_L_str_312:
        db 95,95,83,73,90,69,95,84,89,80,69,95,95,0
ktcc_L_str_313:
        db 117,110,115,105,103,110,101,100,32,108,111,110,103,0
ktcc_L_str_314:
        db 95,95,80,84,82,68,73,70,70,95,84,89,80,69,95,95,0
ktcc_L_str_315:
        db 95,95,87,67,72,65,82,95,84,89,80,69,95,95,0
ktcc_L_str_316:
        db 95,95,87,73,78,84,95,84,89,80,69,95,95,0
ktcc_L_str_317:
        db 117,110,115,105,103,110,101,100,32,105,110,116,0
ktcc_L_str_318:
        db 95,95,82,69,68,73,82,69,67,84,40,110,97,109,101,44,32,112,114,111,116,111,44,32,97,108,105,97,115,41,0
ktcc_L_str_319:
        db 110,97,109,101,32,112,114,111,116,111,32,95,95,97,115,109,95,95,32,40,35,97,108,105,97,115,41,0
ktcc_L_str_320:
        db 95,95,82,69,68,73,82,69,67,84,95,78,84,72,40,110,97,109,101,44,32,112,114,111,116,111,44,32,97,108,105,97,115,41,0
ktcc_L_str_321:
        db 110,97,109,101,32,112,114,111,116,111,32,95,95,97,115,109,95,95,32,40,35,97,108,105,97,115,41,32,95,95,84,72,82,79,87,0
ktcc_L_str_322:
        db 47,117,115,114,47,108,105,98,54,52,0
ktcc_L_str_323:
        db 46,116,101,120,116,0
ktcc_L_str_324:
        db 46,100,97,116,97,0
ktcc_L_str_325:
        db 46,98,115,115,0
ktcc_L_str_326:
        db 46,115,121,109,116,97,98,0
ktcc_L_str_327:
        db 46,115,116,114,116,97,98,0
ktcc_L_str_328:
        db 46,104,97,115,104,116,97,98,0
ktcc_L_str_329:
        db 46,100,121,110,115,121,109,116,97,98,0
ktcc_L_str_330:
        db 46,100,121,110,115,116,114,116,97,98,0
ktcc_L_str_331:
        db 46,100,121,110,104,97,115,104,116,97,98,0
        align 16
tcc_keywords:
        db 105,110,116,0,118,111,105,100,0,99,104,97,114,0,105,102,0,101,108,115,101,0,119,104,105,108,101,0,98,114,101,97,107,0,114,101,116,117,114,110,0,102,111,114,0,101,120,116,101,114,110,0,115,116,97,116,105,99,0,117,110,115,105,103,110,101,100,0,103,111,116,111,0,100,111,0,99,111,110,116,105,110,117,101,0,115,119,105,116,99,104,0,99,97,115,101,0,99,111,110,115,116,0,95,95,99,111,110,115,116,0,95,95,99,111,110,115,116,95,95,0,118,111,108,97,116,105,108,101,0,95,95,118,111,108,97,116,105,108,101,0,95,95,118,111,108,97,116,105,108,101,95,95,0,108,111,110,103,0,114,101,103,105,115,116,101,114,0,115,105,103,110,101,100,0,95,95,115,105,103,110,101,100,0,95,95,115,105,103,110,101,100,95,95,0,97,117,116,111,0,105,110,108,105,110,101,0,95,95,105,110,108,105,110,101,0,95,95,105,110,108,105,110,101,95,95,0,114,101,115,116,114,105,99,116,0,95,95,114,101,115,116,114,105,99,116,0,95,95,114,101,115,116,114,105,99,116,95,95,0,95,95,101,120,116,101,110,115,105,111,110,95,95,0,102,108,111,97,116,0,100,111,117,98,108,101,0,95,66,111,111,108,0,115,104,111,114,116,0,115,116,114,117,99,116,0,117,110,105,111,110,0,116,121,112,101,100,101,102,0,100,101,102,97,117,108,116,0,101,110,117,109,0,115,105,122,101,111,102,0,95,95,97,116,116,114,105,98,117,116,101,0,95,95,97,116,116,114,105,98,117,116,101,95,95,0,95,95,97,108,105,103,110,111,102,0,95,95,97,108,105,103,110,111,102,95,95,0,116,121,112,101,111,102,0,95,95,116,121,112,101,111,102,0,95,95,116,121,112,101,111,102,95,95,0,95,95,108,97,98,101,108,95,95,0,97,115,109,0,95,95,97,115,109,0,95,95,97,115,109,95,95,0,100,101,102,105,110,101,0,105,110,99,108,117,100,101,0,105,110,99,108,117,100,101,95,110,101,120,116,0,105,102,100,101,102,0,105,102,110,100,101,102,0,101,108,105,102,0,101,110,100,105,102,0,100,101,102,105,110,101,100,0,117,110,100,101,102,0,101,114,114,111,114,0,119,97,114,110,105,110,103,0,108,105,110,101,0,112,114,97,103,109,97,0,95,95,76,73,78,69,95,95,0,95,95,70,73,76,69,95,95,0,95,95,68,65,84,69,95,95,0,95,95,84,73,77,69,95,95,0,95,95,70,85,78,67,84,73,79,78,95,95,0,95,95,86,65,95,65,82,71,83,95,95,0,95,95,102,117,110,99,95,95,0,95,95,110,97,110,95,95,0,95,95,115,110,97,110,95,95,0,95,95,105,110,102,95,95,0,115,101,99,116,105,111,110,0,95,95,115,101,99,116,105,111,110,95,95,0,97,108,105,103,110,101,100,0,95,95,97,108,105,103,110,101,100,95,95,0,112,97,99,107,101,100,0,95,95,112,97,99,107,101,100,95,95,0,119,101,97,107,0,95,95,119,101,97,107,95,95,0,97,108,105,97,115,0,95,95,97,108,105,97,115,95,95,0,117,110,117,115,101,100,0,95,95,117,110,117,115,101,100,95,95,0,99,100,101,99,108,0,95,95,99,100,101,99,108,0,95,95,99,100,101,99,108,95,95,0,115,116,100,99,97,108,108,0,95,95,115,116,100,99,97,108,108,0,95,95,115,116,100,99,97,108,108,95,95,0,102,97,115,116,99,97,108,108,0,95,95,102,97,115,116,99,97,108,108,0,95,95,102,97,115,116,99,97,108,108,95,95,0,95,95,109,111,100,101,95,95,0,95,95,68,73,95,95,0,95,95,72,73,95,95,0,95,95,83,73,95,95,0,100,108,108,101,120,112,111,114,116,0,100,108,108,105,109,112,111,114,116,0,110,111,114,101,116,117,114,110,0,95,95,110,111,114,101,116,117,114,110,95,95,0,118,105,115,105,98,105,108,105,116,121,0,95,95,118,105,115,105,98,105,108,105,116,121,95,95,0,95,95,98,117,105,108,116,105,110,95,116,121,112,101,115,95,99,111,109,112,97,116,105,98,108,101,95,112,0,95,95,98,117,105,108,116,105,110,95,99,111,110,115,116,97,110,116,95,112,0,95,95,98,117,105,108,116,105,110,95,102,114,97,109,101,95,97,100,100,114,101,115,115,0,95,95,98,117,105,108,116,105,110,95,114,101,116,117,114,110,95,97,100,100,114,101,115,115,0,95,95,98,117,105,108,116,105,110,95,101,120,112,101,99,116,0,95,95,98,117,105,108,116,105,110,95,118,97,95,97,114,103,95,116,121,112,101,115,0,114,101,103,112,97,114,109,0,95,95,114,101,103,112,97,114,109,95,95,0,112,97,99,107,0,99,111,109,109,101,110,116,0,108,105,98,0,112,117,115,104,95,109,97,99,114,111,0,112,111,112,95,109,97,99,114,111,0,111,110,99,101,0,109,101,109,99,112,121,0,109,101,109,109,111,118,101,0,109,101,109,115,101,116,0,95,95,100,105,118,100,105,51,0,95,95,109,111,100,100,105,51,0,95,95,117,100,105,118,100,105,51,0,95,95,117,109,111,100,100,105,51,0,95,95,97,115,104,114,100,105,51,0,95,95,108,115,104,114,100,105,51,0,95,95,97,115,104,108,100,105,51,0,95,95,102,108,111,97,116,117,110,100,105,115,102,0,95,95,102,108,111,97,116,117,110,100,105,100,102,0,95,95,102,108,111,97,116,117,110,100,105,120,102,0,95,95,102,105,120,117,110,115,120,102,100,105,0,95,95,102,105,120,117,110,115,115,102,100,105,0,95,95,102,105,120,117,110,115,100,102,100,105,0,97,108,108,111,99,97,0,46,98,121,116,101,0,46,119,111,114,100,0,46,97,108,105,103,110,0,46,112,50,97,108,105,103,110,0,46,115,107,105,112,0,46,115,112,97,99,101,0,46,115,116,114,105,110,103,0,46,97,115,99,105,122,0,46,97,115,99,105,105,0,46,102,105,108,101,0,46,103,108,111,98,108,0,46,103,108,111,98,97,108,0,46,119,101,97,107,0,46,104,105,100,100,101,110,0,46,105,100,101,110,116,0,46,115,105,122,101,0,46,116,121,112,101,0,46,116,101,120,116,0,46,100,97,116,97,0,46,98,115,115,0,46,112,114,101,118,105,111,117,115,0,46,102,105,108,108,0,46,114,101,112,116,0,46,101,110,100,114,0,46,111,114,103,0,46,113,117,97,100,0,46,99,111,100,101,54,52,0,46,115,104,111,114,116,0,46,108,111,110,103,0,46,105,110,116,0,46,115,101,99,116,105,111,110,0,97,108,0,99,108,0,100,108,0,98,108,0,97,104,0,99,104,0,100,104,0,98,104,0,97,120,0,99,120,0,100,120,0,98,120,0,115,112,0,98,112,0,115,105,0,100,105,0,101,97,120,0,101,99,120,0,101,100,120,0,101,98,120,0,101,115,112,0,101,98,112,0,101,115,105,0,101,100,105,0,114,97,120,0,114,99,120,0,114,100,120,0,114,98,120,0,114,115,112,0,114,98,112,0,114,115,105,0,114,100,105,0,109,109,48,0,109,109,49,0,109,109,50,0,109,109,51,0,109,109,52,0,109,109,53,0,109,109,54,0,109,109,55,0,120,109,109,48,0,120,109,109,49,0,120,109,109,50,0,120,109,109,51,0,120,109,109,52,0,120,109,109,53,0,120,109,109,54,0,120,109,109,55,0,99,114,48,0,99,114,49,0,99,114,50,0,99,114,51,0,99,114,52,0,99,114,53,0,99,114,54,0,99,114,55,0,116,114,48,0,116,114,49,0,116,114,50,0,116,114,51,0,116,114,52,0,116,114,53,0,116,114,54,0,116,114,55,0,100,98,48,0,100,98,49,0,100,98,50,0,100,98,51,0,100,98,52,0,100,98,53,0,100,98,54,0,100,98,55,0,100,114,48,0,100,114,49,0,100,114,50,0,100,114,51,0,100,114,52,0,100,114,53,0,100,114,54,0,100,114,55,0,101,115,0,99,115,0,115,115,0,100,115,0,102,115,0,103,115,0,115,116,0,109,111,118,98,0,109,111,118,119,0,109,111,118,108,0,109,111,118,113,0,109,111,118,0,97,100,100,98,0,97,100,100,119,0,97,100,100,108,0,97,100,100,113,0,97,100,100,0,111,114,98,0,111,114,119,0,111,114,108,0,111,114,113,0,111,114,0,97,100,99,98,0,97,100,99,119,0,97,100,99,108,0,97,100,99,113,0,97,100,99,0,115,98,98,98,0,115,98,98,119,0,115,98,98,108,0,115,98,98,113,0,115,98,98,0,97,110,100,98,0,97,110,100,119,0,97,110,100,108,0,97,110,100,113,0,97,110,100,0,115,117,98,98,0,115,117,98,119,0,115,117,98,108,0,115,117,98,113,0,115,117,98,0,120,111,114,98,0,120,111,114,119,0,120,111,114,108,0,120,111,114,113,0,120,111,114,0,99,109,112,98,0,99,109,112,119,0,99,109,112,108,0,99,109,112,113,0,99,109,112,0,105,110,99,98,0,105,110,99,119,0,105,110,99,108,0,105,110,99,113,0,105,110,99,0,100,101,99,98,0,100,101,99,119,0,100,101,99,108,0,100,101,99,113,0,100,101,99,0,110,111,116,98,0,110,111,116,119,0,110,111,116,108,0,110,111,116,113,0,110,111,116,0,110,101,103,98,0,110,101,103,119,0,110,101,103,108,0,110,101,103,113,0,110,101,103,0,109,117,108,98,0,109,117,108,119,0,109,117,108,108,0,109,117,108,113,0,109,117,108,0,105,109,117,108,98,0,105,109,117,108,119,0,105,109,117,108,108,0,105,109,117,108,113,0,105,109,117,108,0,100,105,118,98,0,100,105,118,119,0,100,105,118,108,0,100,105,118,113,0,100,105,118,0,105,100,105,118,98,0,105,100,105,118,119,0,105,100,105,118,108,0,105,100,105,118,113,0,105,100,105,118,0,120,99,104,103,98,0,120,99,104,103,119,0,120,99,104,103,108,0,120,99,104,103,113,0,120,99,104,103,0,116,101,115,116,98,0,116,101,115,116,119,0,116,101,115,116,108,0,116,101,115,116,113,0,116,101,115,116,0,114,111,108,98,0,114,111,108,119,0,114,111,108,108,0,114,111,108,113,0,114,111,108,0,114,111,114,98,0,114,111,114,119,0,114,111,114,108,0,114,111,114,113,0,114,111,114,0,114,99,108,98,0,114,99,108,119,0,114,99,108,108,0,114,99,108,113,0,114,99,108,0,114,99,114,98,0,114,99,114,119,0,114,99,114,108,0,114,99,114,113,0,114,99,114,0,115,104,108,98,0,115,104,108,119,0,115,104,108,108,0,115,104,108,113,0,115,104,108,0,115,104,114,98,0,115,104,114,119,0,115,104,114,108,0,115,104,114,113,0,115,104,114,0,115,97,114,98,0,115,97,114,119,0,115,97,114,108,0,115,97,114,113,0,115,97,114,0,115,104,108,100,119,0,115,104,108,100,108,0,115,104,108,100,0,115,104,114,100,119,0,115,104,114,100,108,0,115,104,114,100,0,112,117,115,104,119,0,112,117,115,104,108,0,112,117,115,104,113,0,112,117,115,104,0,112,111,112,119,0,112,111,112,108,0,112,111,112,113,0,112,111,112,0,105,110,98,0,105,110,119,0,105,110,108,0,105,110,0,111,117,116,98,0,111,117,116,119,0,111,117,116,108,0,111,117,116,0,109,111,118,122,98,119,0,109,111,118,122,98,108,0,109,111,118,122,98,0,109,111,118,122,119,108,0,109,111,118,115,98,119,0,109,111,118,115,98,108,0,109,111,118,115,119,108,0,109,111,118,115,108,113,0,108,101,97,119,0,108,101,97,108,0,108,101,97,113,0,108,101,97,0,108,101,115,0,108,100,115,0,108,115,115,0,108,102,115,0,108,103,115,0,99,97,108,108,0,106,109,112,0,108,99,97,108,108,0,108,106,109,112,0,106,111,0,106,110,111,0,106,98,0,106,99,0,106,110,97,101,0,106,110,98,0,106,110,99,0,106,97,101,0,106,101,0,106,122,0,106,110,101,0,106,110,122,0,106,98,101,0,106,110,97,0,106,110,98,101,0,106,97,0,106,115,0,106,110,115,0,106,112,0,106,112,101,0,106,110,112,0,106,112,111,0,106,108,0,106,110,103,101,0,106,110,108,0,106,103,101,0,106,108,101,0,106,110,103,0,106,110,108,101,0,106,103,0,115,101,116,111,0,115,101,116,110,111,0,115,101,116,98,0,115,101,116,99,0,115,101,116,110,97,101,0,115,101,116,110,98,0,115,101,116,110,99,0,115,101,116,97,101,0,115,101,116,101,0,115,101,116,122,0,115,101,116,110,101,0,115,101,116,110,122,0,115,101,116,98,101,0,115,101,116,110,97,0,115,101,116,110,98,101,0,115,101,116,97,0,115,101,116,115,0,115,101,116,110,115,0,115,101,116,112,0,115,101,116,112,101,0,115,101,116,110,112,0,115,101,116,112,111,0,115,101,116,108,0,115,101,116,110,103,101,0,115,101,116,110,108,0,115,101,116,103,101,0,115,101,116,108,101,0,115,101,116,110,103,0,115,101,116,110,108,101,0,115,101,116,103,0,115,101,116,111,98,0,115,101,116,110,111,98,0,115,101,116,98,98,0,115,101,116,99,98,0,115,101,116,110,97,101,98,0,115,101,116,110,98,98,0,115,101,116,110,99,98,0,115,101,116,97,101,98,0,115,101,116,101,98,0,115,101,116,122,98,0,115,101,116,110,101,98,0,115,101,116,110,122,98,0,115,101,116,98,101,98,0,115,101,116,110,97,98,0,115,101,116,110,98,101,98,0,115,101,116,97,98,0,115,101,116,115,98,0,115,101,116,110,115,98,0,115,101,116,112,98,0,115,101,116,112,101,98,0,115,101,116,110,112,98,0,115,101,116,112,111,98,0,115,101,116,108,98,0,115,101,116,110,103,101,98,0,115,101,116,110,108,98,0,115,101,116,103,101,98,0,115,101,116,108,101,98,0,115,101,116,110,103,98,0,115,101,116,110,108,101,98,0,115,101,116,103,98,0,99,109,111,118,111,0,99,109,111,118,110,111,0,99,109,111,118,98,0,99,109,111,118,99,0,99,109,111,118,110,97,101,0,99,109,111,118,110,98,0,99,109,111,118,110,99,0,99,109,111,118,97,101,0,99,109,111,118,101,0,99,109,111,118,122,0,99,109,111,118,110,101,0,99,109,111,118,110,122,0,99,109,111,118,98,101,0,99,109,111,118,110,97,0,99,109,111,118,110,98,101,0,99,109,111,118,97,0,99,109,111,118,115,0,99,109,111,118,110,115,0,99,109,111,118,112,0,99,109,111,118,112,101,0,99,109,111,118,110,112,0,99,109,111,118,112,111,0,99,109,111,118,108,0,99,109,111,118,110,103,101,0,99,109,111,118,110,108,0,99,109,111,118,103,101,0,99,109,111,118,108,101,0,99,109,111,118,110,103,0,99,109,111,118,110,108,101,0,99,109,111,118,103,0,98,115,102,119,0,98,115,102,108,0,98,115,102,113,0,98,115,102,0,98,115,114,119,0,98,115,114,108,0,98,115,114,113,0,98,115,114,0,98,116,119,0,98,116,108,0,98,116,113,0,98,116,0,98,116,115,119,0,98,116,115,108,0,98,116,115,113,0,98,116,115,0,98,116,114,119,0,98,116,114,108,0,98,116,114,113,0,98,116,114,0,98,116,99,119,0,98,116,99,108,0,98,116,99,113,0,98,116,99,0,108,115,108,119,0,108,115,108,108,0,108,115,108,113,0,108,115,108,0,102,97,100,100,0,102,97,100,100,112,0,102,97,100,100,115,0,102,105,97,100,100,108,0,102,97,100,100,108,0,102,105,97,100,100,115,0,102,109,117,108,0,102,109,117,108,112,0,102,109,117,108,115,0,102,105,109,117,108,108,0,102,109,117,108,108,0,102,105,109,117,108,115,0,102,99,111,109,0,102,99,111,109,95,49,0,102,99,111,109,115,0,102,105,99,111,109,108,0,102,99,111,109,108,0,102,105,99,111,109,115,0,102,99,111,109,112,0,102,99,111,109,112,112,0,102,99,111,109,112,115,0,102,105,99,111,109,112,108,0,102,99,111,109,112,108,0,102,105,99,111,109,112,115,0,102,115,117,98,0,102,115,117,98,112,0,102,115,117,98,115,0,102,105,115,117,98,108,0,102,115,117,98,108,0,102,105,115,117,98,115,0,102,115,117,98,114,0,102,115,117,98,114,112,0,102,115,117,98,114,115,0,102,105,115,117,98,114,108,0,102,115,117,98,114,108,0,102,105,115,117,98,114,115,0,102,100,105,118,0,102,100,105,118,112,0,102,100,105,118,115,0,102,105,100,105,118,108,0,102,100,105,118,108,0,102,105,100,105,118,115,0,102,100,105,118,114,0,102,100,105,118,114,112,0,102,100,105,118,114,115,0,102,105,100,105,118,114,108,0,102,100,105,118,114,108,0,102,105,100,105,118,114,115,0,120,97,100,100,98,0,120,97,100,100,119,0,120,97,100,100,108,0,120,97,100,100,113,0,120,97,100,100,0,99,109,112,120,99,104,103,98,0,99,109,112,120,99,104,103,119,0,99,109,112,120,99,104,103,108,0,99,109,112,120,99,104,103,113,0,99,109,112,120,99,104,103,0,99,109,112,115,98,0,99,109,112,115,119,0,99,109,112,115,108,0,99,109,112,115,113,0,99,109,112,115,0,115,99,109,112,98,0,115,99,109,112,119,0,115,99,109,112,108,0,115,99,109,112,113,0,115,99,109,112,0,105,110,115,98,0,105,110,115,119,0,105,110,115,108,0,105,110,115,0,111,117,116,115,98,0,111,117,116,115,119,0,111,117,116,115,108,0,111,117,116,115,0,108,111,100,115,98,0,108,111,100,115,119,0,108,111,100,115,108,0,108,111,100,115,113,0,108,111,100,115,0,115,108,111,100,98,0,115,108,111,100,119,0,115,108,111,100,108,0,115,108,111,100,113,0,115,108,111,100,0,109,111,118,115,98,0,109,111,118,115,119,0,109,111,118,115,108,0,109,111,118,115,113,0,109,111,118,115,0,115,109,111,118,98,0,115,109,111,118,119,0,115,109,111,118,108,0,115,109,111,118,113,0,115,109,111,118,0,115,99,97,115,98,0,115,99,97,115,119,0,115,99,97,115,108,0,115,99,97,115,113,0,115,99,97,115,0,115,115,99,97,98,0,115,115,99,97,119,0,115,115,99,97,108,0,115,115,99,97,113,0,115,115,99,97,0,115,116,111,115,98,0,115,116,111,115,119,0,115,116,111,115,108,0,115,116,111,115,113,0,115,116,111,115,0,115,115,116,111,98,0,115,115,116,111,119,0,115,115,116,111,108,0,115,115,116,111,113,0,115,115,116,111,0,99,108,99,0,99,108,100,0,99,108,105,0,99,108,116,115,0,99,109,99,0,108,97,104,102,0,115,97,104,102,0,112,117,115,104,102,108,0,112,111,112,102,108,0,112,117,115,104,102,0,112,111,112,102,0,115,116,99,0,115,116,100,0,115,116,105,0,97,97,97,0,97,97,115,0,100,97,97,0,100,97,115,0,97,97,100,0,97,97,109,0,99,98,119,0,99,119,100,0,99,119,100,101,0,99,100,113,0,99,98,116,119,0,99,119,116,108,0,99,119,116,100,0,99,108,116,100,0,99,113,116,111,0,105,110,116,51,0,105,110,116,111,0,105,114,101,116,0,114,115,109,0,104,108,116,0,119,97,105,116,0,110,111,112,0,120,108,97,116,0,108,111,99,107,0,114,101,112,0,114,101,112,101,0,114,101,112,122,0,114,101,112,110,101,0,114,101,112,110,122,0,105,110,118,100,0,119,98,105,110,118,100,0,99,112,117,105,100,0,119,114,109,115,114,0,114,100,116,115,99,0,114,100,109,115,114,0,114,100,112,109,99,0,117,100,50,0,108,101,97,118,101,0,114,101,116,0,108,114,101,116,0,102,117,99,111,109,112,112,0,102,116,115,116,0,102,120,97,109,0,102,108,100,49,0,102,108,100,108,50,116,0,102,108,100,108,50,101,0,102,108,100,112,105,0,102,108,100,108,103,50,0,102,108,100,108,110,50,0,102,108,100,122,0,102,50,120,109,49,0,102,121,108,50,120,0,102,112,116,97,110,0,102,112,97,116,97,110,0,102,120,116,114,97,99,116,0,102,112,114,101,109,49,0,102,100,101,99,115,116,112,0,102,105,110,99,115,116,112,0,102,112,114,101,109,0,102,121,108,50,120,112,49,0,102,115,113,114,116,0,102,115,105,110,99,111,115,0,102,114,110,100,105,110,116,0,102,115,99,97,108,101,0,102,115,105,110,0,102,99,111,115,0,102,99,104,115,0,102,97,98,115,0,102,110,105,110,105,116,0,102,110,99,108,101,120,0,102,110,111,112,0,102,119,97,105,116,0,102,120,99,104,0,102,110,115,116,115,119,0,101,109,109,115,0,112,117,115,104,98,0,101,110,116,101,114,0,108,111,111,112,110,101,0,108,111,111,112,110,122,0,108,111,111,112,101,0,108,111,111,112,122,0,108,111,111,112,0,106,101,99,120,122,0,102,108,100,0,102,108,100,108,0,102,108,100,115,0,102,105,108,100,108,0,102,105,108,100,113,0,102,105,108,100,108,108,0,102,108,100,116,0,102,98,108,100,0,102,115,116,0,102,115,116,108,0,102,115,116,115,0,102,115,116,112,115,0,102,115,116,112,108,0,102,105,115,116,0,102,105,115,116,112,0,102,105,115,116,108,0,102,105,115,116,112,108,0,102,115,116,112,0,102,105,115,116,112,113,0,102,105,115,116,112,108,108,0,102,115,116,112,116,0,102,98,115,116,112,0,102,117,99,111,109,0,102,117,99,111,109,112,0,102,105,110,105,116,0,102,108,100,99,119,0,102,110,115,116,99,119,0,102,115,116,99,119,0,102,115,116,115,119,0,102,99,108,101,120,0,102,110,115,116,101,110,118,0,102,115,116,101,110,118,0,102,108,100,101,110,118,0,102,110,115,97,118,101,0,102,115,97,118,101,0,102,114,115,116,111,114,0,102,102,114,101,101,0,102,102,114,101,101,112,0,102,120,115,97,118,101,0,102,120,114,115,116,111,114,0,97,114,112,108,0,108,97,114,0,108,103,100,116,0,108,105,100,116,0,108,108,100,116,0,108,109,115,119,0,108,116,114,0,115,103,100,116,0,115,105,100,116,0,115,108,100,116,0,115,109,115,119,0,115,116,114,0,118,101,114,114,0,118,101,114,119,0,98,115,119,97,112,0,105,110,118,108,112,103,0,98,111,117,110,100,108,0,98,111,117,110,100,119,0,99,109,112,120,99,104,103,56,98,0,102,99,109,111,118,98,0,102,99,109,111,118,101,0,102,99,109,111,118,98,101,0,102,99,109,111,118,117,0,102,99,109,111,118,110,98,0,102,99,109,111,118,110,101,0,102,99,109,111,118,110,98,101,0,102,99,109,111,118,110,117,0,102,117,99,111,109,105,0,102,99,111,109,105,0,102,117,99,111,109,105,112,0,102,99,111,109,105,112,0,109,111,118,100,0,112,97,99,107,115,115,100,119,0,112,97,99,107,115,115,119,98,0,112,97,99,107,117,115,119,98,0,112,97,100,100,98,0,112,97,100,100,119,0,112,97,100,100,100,0,112,97,100,100,115,98,0,112,97,100,100,115,119,0,112,97,100,100,117,115,98,0,112,97,100,100,117,115,119,0,112,97,110,100,0,112,97,110,100,110,0,112,99,109,112,101,113,98,0,112,99,109,112,101,113,119,0,112,99,109,112,101,113,100,0,112,99,109,112,103,116,98,0,112,99,109,112,103,116,119,0,112,99,109,112,103,116,100,0,112,109,97,100,100,119,100,0,112,109,117,108,104,119,0,112,109,117,108,108,119,0,112,111,114,0,112,115,108,108,119,0,112,115,108,108,100,0,112,115,108,108,113,0,112,115,114,97,119,0,112,115,114,97,100,0,112,115,114,108,119,0,112,115,114,108,100,0,112,115,114,108,113,0,112,115,117,98,98,0,112,115,117,98,119,0,112,115,117,98,100,0,112,115,117,98,115,98,0,112,115,117,98,115,119,0,112,115,117,98,117,115,98,0,112,115,117,98,117,115,119,0,112,117,110,112,99,107,104,98,119,0,112,117,110,112,99,107,104,119,100,0,112,117,110,112,99,107,104,100,113,0,112,117,110,112,99,107,108,98,119,0,112,117,110,112,99,107,108,119,100,0,112,117,110,112,99,107,108,100,113,0,112,120,111,114,0,109,111,118,117,112,115,0,109,111,118,97,112,115,0,109,111,118,104,112,115,0,97,100,100,112,115,0,99,118,116,112,105,50,112,115,0,99,118,116,112,115,50,112,105,0,99,118,116,116,112,115,50,112,105,0,100,105,118,112,115,0,109,97,120,112,115,0,109,105,110,112,115,0,109,117,108,112,115,0,112,97,118,103,98,0,112,97,118,103,119,0,112,109,97,120,115,119,0,112,109,97,120,117,98,0,112,109,105,110,115,119,0,112,109,105,110,117,98,0,114,99,112,115,115,0,114,115,113,114,116,112,115,0,115,113,114,116,112,115,0,115,117,98,112,115,0,0
ktcc_L_str_332:
        db 60,100,101,102,105,110,101,62,0
ktcc_L_str_333:
        db 117,110,116,101,114,109,105,110,97,116,101,100,32,113,117,111,116,101,0
ktcc_L_str_334:
        db 99,97,110,110,111,116,32,114,101,97,100,32,119,111,114,107,105,110,103,32,100,105,114,101,99,116,111,114,121,0
ktcc_L_str_335:
        db 112,97,116,104,32,116,111,111,32,108,111,110,103,0
ktcc_L_str_337:
        db 67,45,45,32,115,111,117,114,99,101,32,101,120,99,101,101,100,115,32,49,32,77,105,66,0
ktcc_L_str_338:
        db 105,110,118,97,108,105,100,32,67,45,45,32,115,111,117,114,99,101,0
        align 16
cmm_bindings:
        db 47,42,32,78,97,116,105,118,101,32,67,45,45,32,98,105,110,100,105,110,103,115,44,32,99,111,109,112,105,108,101,100,32,111,110,32,75,54,52,32,98,121,32,84,105,110,121,67,67,32,119,105,116,104,32,101,97,99,104,32,116,114,97,110,115,108,97,116,101,100,32,117,110,105,116,46,32,42,47,10,35,105,102,110,100,101,102,32,67,77,77,95,75,54,52,95,66,73,78,68,73,78,71,83,10,35,100,101,102,105,110,101,32,67,77,77,95,75,54,52,95,66,73,78,68,73,78,71,83,10,35,105,102,110,100,101,102,32,78,85,76,76,10,35,100,101,102,105,110,101,32,78,85,76,76,32,40,40,118,111,105,100,32,42,41,48,41,10,35,101,110,100,105,102,10,101,120,116,101,114,110,32,118,111,105,100,32,101,120,105,116,40,105,110,116,41,59,10,101,120,116,101,114,110,32,118,111,105,100,32,42,109,97,108,108,111,99,40,117,110,115,105,103,110,101,100,32,108,111,110,103,41,59,10,101,120,116,101,114,110,32,118,111,105,100,32,102,114,101,101,40,118,111,105,100,32,42,41,59,10,101,120,116,101,114,110,32,118,111,105,100,32,42,114,101,97,108,108,111,99,40,118,111,105,100,32,42,44,117,110,115,105,103,110,101,100,32,108,111,110,103,41,59,10,101,120,116,101,114,110,32,118,111,105,100,32,42,109,101,109,99,112,121,40,118,111,105,100,32,42,44,99,111,110,115,116,32,118,111,105,100,32,42,44,117,110,115,105,103,110,101,100,32,108,111,110,103,41,59,10,101,120,116,101,114,110,32,118,111,105,100,32,42,109,101,109,115,101,116,40,118,111,105,100,32,42,44,105,110,116,44,117,110,115,105,103,110,101,100,32,108,111,110,103,41,59,10,101,120,116,101,114,110,32,105,110,116,32,115,116,114,99,109,112,40,99,111,110,115,116,32,99,104,97,114,32,42,44,99,111,110,115,116,32,99,104,97,114,32,42,41,59,10,101,120,116,101,114,110,32,117,110,115,105,103,110,101,100,32,108,111,110,103,32,115,116,114,108,101,110,40,99,111,110,115,116,32,99,104,97,114,32,42,41,59,10,101,120,116,101,114,110,32,105,110,116,32,107,54,52,95,119,114,105,116,101,40,99,111,110,115,116,32,99,104,97,114,32,42,44,117,110,115,105,103,110,101,100,32,108,111,110,103,41,59,10,10,116,121,112,101,100,101,102,32,117,110,115,105,103,110,101,100,32,99,104,97,114,32,98,121,116,101,44,32,98,111,111,108,59,10,116,121,112,101,100,101,102,32,117,110,115,105,103,110,101,100,32,115,104,111,114,116,32,119,111,114,100,59,10,116,121,112,101,100,101,102,32,117,110,115,105,103,110,101,100,32,105,110,116,32,100,119,111,114,100,59,10,116,121,112,101,100,101,102,32,117,110,115,105,103,110,101,100,32,108,111,110,103,32,113,119,111,114,100,44,32,97,100,100,114,59,10,101,110,117,109,32,123,32,102,97,108,115,101,61,48,44,32,116,114,117,101,61,49,32,125,59,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,123,32,100,119,111,114,100,32,112,105,100,59,32,105,110,116,32,108,101,102,116,44,116,111,112,44,119,105,100,116,104,44,104,101,105,103,104,116,59,32,125,32,112,114,111,99,95,105,110,102,111,59,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,123,10,32,32,32,32,105,110,116,32,108,101,102,116,44,116,111,112,44,119,105,100,116,104,44,104,101,105,103,104,116,59,10,32,32,32,32,100,119,111,114,100,32,98,97,99,107,103,114,111,117,110,100,59,10,32,32,32,32,99,111,110,115,116,32,99,104,97,114,32,42,99,97,112,116,105,111,110,59,10,32,32,32,32,105,110,116,32,116,121,112,101,59,10,32,32,32,32,118,111,105,100,32,40,42,111,110,98,117,116,116,111,110,41,40,119,111,114,100,41,59,10,32,32,32,32,118,111,105,100,32,40,42,111,110,107,101,121,41,40,98,121,116,101,41,59,10,32,32,32,32,118,111,105,100,32,40,42,111,110,100,114,97,119,41,40,118,111,105,100,41,59,10,32,32,32,32,112,114,111,99,95,105,110,102,111,32,70,111,114,109,59,10,125,32,119,105,110,100,111,119,59,10,10,47,42,32,84,104,101,32,97,115,115,101,109,98,108,121,32,103,97,116,101,119,97,121,32,114,101,116,117,114,110,115,32,98,111,116,104,32,82,65,88,32,97,110,100,32,82,68,88,32,117,110,99,104,97,110,103,101,100,46,32,84,104,101,32,115,101,99,111,110,100,10,32,32,32,114,101,103,105,115,116,101,114,32,99,97,114,114,105,101,115,32,116,104,101,32,115,99,97,110,32,99,111,100,101,44,32,98,117,116,116,111,110,32,115,116,97,116,101,32,111,114,32,102,117,108,108,32,117,112,116,105,109,101,32,99,111,117,110,116,101,114,46,10,32,32,32,65,32,116,119,111,45,105,110,116,101,103,101,114,32,83,121,115,86,32,114,101,115,117,108,116,32,112,114,101,115,101,114,118,101,115,32,116,104,101,32,112,97,105,114,32,102,114,111,109,32,97,32,115,105,110,103,108,101,32,115,110,97,112,115,104,111,116,46,32,42,47,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,123,32,108,111,110,103,32,118,97,108,117,101,44,32,101,120,116,114,97,59,32,125,32,67,109,109,82,101,115,117,108,116,59,10,101,120,116,101,114,110,32,67,109,109,82,101,115,117,108,116,32,107,54,52,95,99,97,108,108,40,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,41,59,10,35,100,101,102,105,110,101,32,67,77,77,95,67,65,76,76,40,110,44,97,44,98,44,99,44,100,41,32,107,54,52,95,99,97,108,108,40,110,44,40,108,111,110,103,41,40,97,41,44,40,108,111,110,103,41,40,98,41,44,40,108,111,110,103,41,40,99,41,44,40,108,111,110,103,41,40,100,41,41,10,35,100,101,102,105,110,101,32,67,77,77,95,83,89,83,84,69,77,40,111,112,44,98,44,99,44,100,41,32,40,67,77,77,95,67,65,76,76,40,49,51,44,111,112,44,98,44,99,44,100,41,46,118,97,108,117,101,41,10,10,101,110,117,109,32,123,10,32,32,32,32,69,86,77,95,82,69,68,82,65,87,61,49,44,32,69,86,77,95,75,69,89,61,50,44,32,69,86,77,95,66,85,84,84,79,78,61,52,44,32,69,86,77,95,77,79,85,83,69,61,51,50,44,10,32,32,32,32,101,118,82,101,68,114,97,119,61,49,44,32,101,118,75,101,121,61,50,44,32,101,118,66,117,116,116,111,110,61,51,44,32,101,118,77,111,117,115,101,61,54,44,32,83,101,108,102,73,110,102,111,61,45,49,44,10,32,32,32,32,87,73,78,68,79,87,95,78,79,82,77,65,76,61,48,120,51,52,44,32,83,67,65,78,95,67,79,68,69,95,69,83,67,61,49,44,32,83,67,65,78,95,67,79,68,69,95,69,78,84,69,82,61,50,56,44,10,32,32,32,32,83,67,65,78,95,67,79,68,69,95,76,69,70,84,61,55,53,44,32,83,67,65,78,95,67,79,68,69,95,82,73,71,72,84,61,55,55,44,32,83,67,65,78,95,67,79,68,69,95,85,80,61,55,50,44,32,83,67,65,78,95,67,79,68,69,95,68,79,87,78,61,56,48,44,10,32,32,32,32,77,79,85,83,69,95,76,69,70,84,61,49,44,32,77,79,85,83,69,95,82,73,71,72,84,61,50,44,32,77,79,85,83,69,95,77,73,68,68,76,69,61,52,10,125,59,10,115,116,97,116,105,99,32,100,119,111,114,100,32,69,65,88,59,10,35,100,101,102,105,110,101,32,65,76,32,40,42,40,98,121,116,101,32,42,41,38,69,65,88,41,10,35,100,101,102,105,110,101,32,65,72,32,40,40,40,98,121,116,101,32,42,41,38,69,65,88,41,91,49,93,41,10,115,116,97,116,105,99,32,115,116,114,117,99,116,32,123,10,32,32,32,32,100,119,111,114,100,32,102,114,97,109,101,44,103,114,97,98,44,119,111,114,107,95,100,97,114,107,44,119,111,114,107,95,108,105,103,104,116,44,103,114,97,98,95,116,101,120,116,44,119,111,114,107,59,10,32,32,32,32,117,110,105,111,110,32,123,32,100,119,111,114,100,32,119,111,114,107,95,98,117,116,116,111,110,44,98,117,116,116,111,110,59,32,125,59,10,32,32,32,32,117,110,105,111,110,32,123,32,100,119,111,114,100,32,119,111,114,107,95,98,117,116,116,111,110,95,116,101,120,116,44,98,117,116,116,111,110,95,116,101,120,116,59,32,125,59,10,32,32,32,32,100,119,111,114,100,32,119,111,114,107,95,116,101,120,116,44,119,111,114,107,95,103,114,97,112,104,59,10,125,32,115,99,59,10,101,110,117,109,32,123,32,115,107,105,110,95,104,61,50,52,32,125,59,32,47,42,32,65,80,80,95,87,73,78,68,79,87,95,84,73,84,76,69,95,72,32,42,47,10,115,116,97,116,105,99,32,115,116,114,117,99,116,32,123,32,105,110,116,32,119,44,104,59,32,125,32,115,99,114,101,101,110,59,10,115,116,97,116,105,99,32,118,111,105,100,32,115,99,95,103,101,116,40,118,111,105,100,41,32,123,10,32,32,32,32,67,77,77,95,83,89,83,84,69,77,40,49,50,48,44,38,115,99,44,115,105,122,101,111,102,40,115,99,41,44,48,41,59,10,32,32,32,32,108,111,110,103,32,115,105,122,101,61,67,77,77,95,83,89,83,84,69,77,40,57,44,48,44,48,44,48,41,59,10,32,32,32,32,115,99,114,101,101,110,46,119,61,40,119,111,114,100,41,115,105,122,101,59,32,115,99,114,101,101,110,46,104,61,40,119,111,114,100,41,40,115,105,122,101,62,62,49,54,41,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,69,120,105,116,80,114,111,99,101,115,115,40,118,111,105,100,41,32,123,32,101,120,105,116,40,48,41,59,32,125,10,115,116,97,116,105,99,32,105,110,116,32,71,101,116,83,99,114,101,101,110,87,105,100,116,104,40,118,111,105,100,41,32,123,32,114,101,116,117,114,110,32,40,119,111,114,100,41,67,77,77,95,83,89,83,84,69,77,40,57,44,48,44,48,44,48,41,45,49,59,32,125,10,115,116,97,116,105,99,32,105,110,116,32,71,101,116,83,99,114,101,101,110,72,101,105,103,104,116,40,118,111,105,100,41,32,123,32,114,101,116,117,114,110,32,40,119,111,114,100,41,40,67,77,77,95,83,89,83,84,69,77,40,57,44,48,44,48,44,48,41,62,62,49,54,41,45,49,59,32,125,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,109,109,95,112,97,105,114,40,105,110,116,32,108,111,44,105,110,116,32,104,105,41,32,123,32,114,101,116,117,114,110,32,40,119,111,114,100,41,108,111,32,124,32,40,40,100,119,111,114,100,41,40,119,111,114,100,41,104,105,60,60,49,54,41,59,32,125,10,115,116,97,116,105,99,32,105,110,116,32,99,109,109,95,120,44,99,109,109,95,121,44,99,109,109,95,119,44,99,109,109,95,104,59,10,10,115,116,97,116,105,99,32,118,111,105,100,32,68,114,97,119,66,97,114,40,105,110,116,32,120,44,105,110,116,32,121,44,105,110,116,32,119,44,105,110,116,32,104,44,100,119,111,114,100,32,99,111,108,111,114,41,32,123,10,32,32,32,32,105,102,32,40,120,62,61,99,109,109,95,119,32,124,124,32,121,62,61,99,109,109,95,104,32,124,124,32,119,60,61,48,32,124,124,32,104,60,61,48,41,32,114,101,116,117,114,110,59,10,32,32,32,32,105,102,32,40,120,60,48,41,32,123,32,119,43,61,120,59,32,120,61,48,59,32,125,10,32,32,32,32,105,102,32,40,121,60,48,41,32,123,32,104,43,61,121,59,32,121,61,48,59,32,125,10,32,32,32,32,105,102,32,40,119,62,99,109,109,95,119,45,120,41,32,119,61,99,109,109,95,119,45,120,59,10,32,32,32,32,105,102,32,40,104,62,99,109,109,95,104,45,121,41,32,104,61,99,109,109,95,104,45,121,59,10,32,32,32,32,105,102,32,40,119,62,48,32,38,38,32,104,62,48,41,32,67,77,77,95,83,89,83,84,69,77,40,49,53,55,44,99,109,109,95,112,97,105,114,40,119,44,120,41,44,99,109,109,95,112,97,105,114,40,104,44,121,41,44,99,111,108,111,114,41,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,87,114,105,116,101,84,101,120,116,40,105,110,116,32,120,44,105,110,116,32,121,44,105,110,116,32,115,116,121,108,101,44,100,119,111,114,100,32,105,110,107,44,99,111,110,115,116,32,99,104,97,114,32,42,116,101,120,116,41,32,123,10,32,32,32,32,47,42,32,78,85,76,45,116,101,114,109,105,110,97,116,101,100,32,67,80,56,54,54,44,32,102,111,110,116,32,54,120,57,32,111,114,32,56,120,49,54,44,32,115,99,97,108,101,32,105,110,32,98,105,116,115,32,50,52,46,46,50,54,46,32,42,47,10,32,32,32,32,100,119,111,114,100,32,102,108,97,103,115,61,48,120,56,48,48,48,48,48,48,48,117,124,40,40,115,116,121,108,101,38,55,41,60,60,50,52,41,124,40,40,115,116,121,108,101,38,49,54,41,60,60,50,52,41,59,10,32,32,32,32,105,102,32,40,116,101,120,116,32,38,38,32,42,116,101,120,116,41,32,67,77,77,95,83,89,83,84,69,77,40,49,53,57,44,99,109,109,95,112,97,105,114,40,121,44,120,41,44,102,108,97,103,115,124,40,105,110,107,38,48,120,102,102,102,102,102,102,41,44,116,101,120,116,41,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,87,114,105,116,101,84,101,120,116,87,105,116,104,66,103,40,105,110,116,32,120,44,105,110,116,32,121,44,105,110,116,32,115,116,121,108,101,44,100,119,111,114,100,32,105,110,107,44,99,111,110,115,116,32,99,104,97,114,32,42,116,101,120,116,44,100,119,111,114,100,32,98,103,41,32,123,10,32,32,32,32,105,110,116,32,115,99,97,108,101,61,40,115,116,121,108,101,38,55,41,43,49,59,10,32,32,32,32,105,102,32,40,33,116,101,120,116,41,32,114,101,116,117,114,110,59,10,32,32,32,32,68,114,97,119,66,97,114,40,120,44,121,44,40,115,116,121,108,101,38,49,54,63,56,58,54,41,42,115,99,97,108,101,42,115,116,114,108,101,110,40,116,101,120,116,41,44,40,115,116,121,108,101,38,49,54,63,49,54,58,57,41,42,115,99,97,108,101,44,98,103,41,59,10,32,32,32,32,87,114,105,116,101,84,101,120,116,40,120,44,121,44,115,116,121,108,101,44,105,110,107,44,116,101,120,116,41,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,68,101,102,105,110,101,65,110,100,68,114,97,119,87,105,110,100,111,119,40,105,110,116,32,120,44,105,110,116,32,121,44,105,110,116,32,119,44,105,110,116,32,104,44,105,110,116,32,115,116,121,108,101,44,100,119,111,114,100,32,98,103,44,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,111,110,115,116,32,99,104,97,114,32,42,116,105,116,108,101,44,105,110,116,32,102,108,97,103,115,41,32,123,10,32,32,32,32,47,42,32,80,114,101,115,101,114,118,101,32,116,104,101,32,117,115,101,114,39,115,32,100,114,97,103,103,101,100,32,112,111,115,105,116,105,111,110,32,111,110,32,111,114,100,105,110,97,114,121,32,114,101,100,114,97,119,115,46,32,42,47,10,32,32,32,32,105,102,32,40,119,33,61,99,109,109,95,119,32,124,124,32,104,33,61,99,109,109,95,104,32,124,124,32,120,33,61,99,109,109,95,120,32,124,124,32,121,33,61,99,109,109,95,121,41,32,123,10,32,32,32,32,32,32,32,32,105,102,32,40,119,60,49,32,124,124,32,104,60,49,32,124,124,32,119,62,54,53,53,51,53,32,124,124,32,104,62,54,53,53,51,53,32,124,124,10,32,32,32,32,32,32,32,32,32,32,32,32,67,77,77,95,83,89,83,84,69,77,40,51,49,44,99,109,109,95,112,97,105,114,40,119,44,104,41,44,99,109,109,95,112,97,105,114,40,120,44,121,41,44,48,41,60,48,41,32,101,120,105,116,40,49,41,59,10,32,32,32,32,32,32,32,32,99,109,109,95,120,61,120,59,32,99,109,109,95,121,61,121,59,32,99,109,109,95,119,61,119,59,32,99,109,109,95,104,61,104,59,10,32,32,32,32,125,10,32,32,32,32,105,102,32,40,116,105,116,108,101,41,32,67,77,77,95,83,89,83,84,69,77,40,51,53,44,116,105,116,108,101,44,115,116,114,108,101,110,40,116,105,116,108,101,41,44,48,41,59,10,32,32,32,32,68,114,97,119,66,97,114,40,48,44,48,44,119,44,104,44,98,103,41,59,10,125,10,47,42,32,84,104,101,32,110,97,116,105,118,101,32,66,71,82,32,114,111,117,116,105,110,101,32,116,97,107,101,115,32,116,104,101,32,105,109,97,103,101,32,100,101,112,116,104,32,105,110,32,116,104,101,32,115,105,120,116,104,32,115,121,115,99,97,108,108,10,32,32,32,97,114,103,117,109,101,110,116,46,32,80,97,108,101,116,116,101,32,97,110,100,32,114,111,119,32,112,97,100,100,105,110,103,32,97,114,101,32,122,101,114,111,32,102,111,114,32,112,97,99,107,101,100,32,95,114,103,98,32,97,114,114,97,121,115,46,32,42,47,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,123,32,98,121,116,101,32,98,44,103,44,114,59,32,125,32,95,114,103,98,59,10,101,120,116,101,114,110,32,67,109,109,82,101,115,117,108,116,32,107,54,52,95,99,97,108,108,54,40,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,44,108,111,110,103,41,59,10,35,100,101,102,105,110,101,32,99,109,109,95,99,97,108,108,40,110,44,97,44,98,44,99,44,100,41,32,40,67,77,77,95,67,65,76,76,40,110,44,97,44,98,44,99,44,100,41,46,118,97,108,117,101,41,10,115,116,97,116,105,99,32,118,111,105,100,32,80,117,116,73,109,97,103,101,40,105,110,116,32,120,44,105,110,116,32,121,44,105,110,116,32,119,44,105,110,116,32,104,44,97,100,100,114,32,115,114,99,41,32,123,10,32,32,32,32,105,102,32,40,33,115,114,99,32,124,124,32,119,60,49,32,124,124,32,104,60,49,32,124,124,32,119,62,54,53,53,51,53,32,124,124,32,104,62,54,53,53,51,53,32,124,124,32,120,62,61,99,109,109,95,119,32,124,124,32,121,62,61,99,109,109,95,104,41,32,114,101,116,117,114,110,59,10,32,32,32,32,105,102,32,40,120,60,61,45,119,32,124,124,32,121,60,61,45,104,41,32,114,101,116,117,114,110,59,10,32,32,32,32,105,110,116,32,115,107,105,112,61,120,60,48,63,45,120,58,48,59,10,32,32,32,32,105,102,32,40,121,60,48,41,32,123,32,115,114,99,43,61,40,97,100,100,114,41,40,45,121,41,42,119,42,51,59,32,104,43,61,121,59,32,121,61,48,59,32,125,10,32,32,32,32,107,54,52,95,99,97,108,108,54,40,49,51,44,49,53,52,44,115,114,99,43,51,42,115,107,105,112,44,99,109,109,95,112,97,105,114,40,104,44,119,45,115,107,105,112,41,44,99,109,109,95,112,97,105,114,40,121,44,120,43,115,107,105,112,41,44,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,48,44,40,40,113,119,111,114,100,41,40,51,42,115,107,105,112,41,60,60,51,50,41,124,50,52,41,59,10,125,10,101,120,116,101,114,110,32,118,111,105,100,32,42,109,101,109,109,111,118,101,40,118,111,105,100,32,42,44,99,111,110,115,116,32,118,111,105,100,32,42,44,113,119,111,114,100,41,59,10,35,100,101,102,105,110,101,32,99,109,109,95,114,101,108,101,97,115,101,32,102,114,101,101,10,35,100,101,102,105,110,101,32,99,109,109,95,116,114,121,95,97,108,108,111,99,97,116,101,32,109,97,108,108,111,99,10,35,100,101,102,105,110,101,32,109,101,109,109,111,118,40,100,44,115,44,110,41,32,109,101,109,109,111,118,101,40,40,118,111,105,100,32,42,41,40,100,41,44,40,99,111,110,115,116,32,118,111,105,100,32,42,41,40,115,41,44,110,41,10,47,47,32,79,114,105,103,105,110,97,108,32,108,105,98,47,107,111,108,105,98,114,105,46,104,32,117,115,101,115,32,49,32,102,111,114,32,116,105,108,101,44,32,50,32,102,111,114,32,115,116,114,101,116,99,104,46,32,78,97,116,105,118,101,32,109,111,100,101,32,50,10,47,47,32,100,101,110,111,116,101,115,32,97,32,103,114,97,100,105,101,110,116,44,32,115,111,32,99,111,110,118,101,114,116,32,111,110,108,121,32,97,116,32,116,104,101,32,107,101,114,110,101,108,32,98,111,117,110,100,97,114,121,46,10,101,110,117,109,32,123,32,68,82,65,87,95,68,69,83,75,84,79,80,95,66,71,95,84,73,76,69,61,49,44,32,68,82,65,87,95,68,69,83,75,84,79,80,95,66,71,95,83,84,82,69,84,67,72,61,50,32,125,59,10,115,116,97,116,105,99,32,98,111,111,108,32,99,109,109,95,98,103,95,115,105,122,101,40,117,110,115,105,103,110,101,100,32,119,44,117,110,115,105,103,110,101,100,32,104,41,32,123,10,32,32,32,32,114,101,116,117,114,110,32,119,32,38,38,32,104,32,38,38,32,40,40,119,60,61,49,48,50,52,32,38,38,32,104,60,61,55,54,56,41,32,124,124,32,40,119,60,61,52,48,57,54,32,38,38,32,104,60,61,49,54,41,41,59,10,125,10,115,116,97,116,105,99,32,98,111,111,108,32,83,101,116,66,97,99,107,103,114,111,117,110,100,73,109,97,103,101,40,117,110,115,105,103,110,101,100,32,119,44,117,110,115,105,103,110,101,100,32,104,44,97,100,100,114,32,112,105,120,101,108,115,44,117,110,115,105,103,110,101,100,32,109,111,100,101,41,32,123,10,32,32,32,32,105,102,32,40,33,112,105,120,101,108,115,32,124,124,32,33,99,109,109,95,98,103,95,115,105,122,101,40,119,44,104,41,32,124,124,32,40,109,111,100,101,33,61,49,32,38,38,32,109,111,100,101,33,61,50,41,41,32,114,101,116,117,114,110,32,102,97,108,115,101,59,10,32,32,32,32,114,101,116,117,114,110,32,99,109,109,95,99,97,108,108,40,49,51,44,51,52,44,112,105,120,101,108,115,44,119,124,40,104,60,60,49,54,41,44,48,120,50,48,48,124,40,109,111,100,101,61,61,49,32,63,32,49,32,58,32,51,41,41,61,61,48,59,10,125,10,47,47,32,83,116,97,103,101,32,112,97,114,116,105,97,108,32,119,114,105,116,101,115,32,108,111,99,97,108,108,121,46,32,65,110,32,105,110,118,97,108,105,100,32,116,114,97,110,115,97,99,116,105,111,110,32,109,117,115,116,32,110,101,118,101,114,32,112,117,98,108,105,115,104,10,47,47,32,97,32,115,116,97,108,101,32,105,109,97,103,101,32,111,114,32,108,101,97,107,32,116,104,101,32,114,101,99,121,99,108,101,100,32,104,101,97,112,32,99,111,110,116,101,110,116,115,32,116,111,32,116,104,101,32,100,101,115,107,116,111,112,46,10,115,116,97,116,105,99,32,115,116,114,117,99,116,32,123,10,32,32,32,32,97,100,100,114,32,112,105,120,101,108,115,59,10,32,32,32,32,117,110,115,105,103,110,101,100,32,119,105,100,116,104,44,104,101,105,103,104,116,44,115,105,122,101,44,109,111,100,101,59,10,32,32,32,32,98,111,111,108,32,105,110,118,97,108,105,100,59,10,125,32,99,109,109,95,98,103,59,10,115,116,97,116,105,99,32,98,111,111,108,32,66,71,95,80,97,105,110,116,77,111,100,101,40,117,110,115,105,103,110,101,100,32,109,111,100,101,41,32,123,10,32,32,32,32,99,109,109,95,98,103,46,109,111,100,101,61,109,111,100,101,59,10,32,32,32,32,114,101,116,117,114,110,32,109,111,100,101,61,61,49,32,124,124,32,109,111,100,101,61,61,50,59,10,125,10,115,116,97,116,105,99,32,98,111,111,108,32,66,71,95,83,101,116,73,109,97,103,101,83,105,122,101,40,117,110,115,105,103,110,101,100,32,119,44,117,110,115,105,103,110,101,100,32,104,41,32,123,10,32,32,32,32,99,109,109,95,114,101,108,101,97,115,101,40,40,118,111,105,100,32,42,41,99,109,109,95,98,103,46,112,105,120,101,108,115,41,59,10,32,32,32,32,99,109,109,95,98,103,46,112,105,120,101,108,115,61,48,59,10,32,32,32,32,99,109,109,95,98,103,46,105,110,118,97,108,105,100,61,116,114,117,101,59,10,32,32,32,32,105,102,32,40,33,99,109,109,95,98,103,95,115,105,122,101,40,119,44,104,41,41,32,114,101,116,117,114,110,32,102,97,108,115,101,59,10,32,32,32,32,117,110,115,105,103,110,101,100,32,115,105,122,101,61,51,42,119,42,104,59,10,32,32,32,32,98,121,116,101,32,42,100,97,116,97,61,40,98,121,116,101,32,42,41,99,109,109,95,116,114,121,95,97,108,108,111,99,97,116,101,40,115,105,122,101,41,59,10,32,32,32,32,105,102,32,40,33,100,97,116,97,41,32,114,101,116,117,114,110,32,102,97,108,115,101,59,10,32,32,32,32,102,111,114,32,40,117,110,115,105,103,110,101,100,32,105,61,48,59,105,60,115,105,122,101,59,105,43,43,41,32,100,97,116,97,91,105,93,61,48,59,10,32,32,32,32,99,109,109,95,98,103,46,112,105,120,101,108,115,61,40,97,100,100,114,41,100,97,116,97,59,10,32,32,32,32,99,109,109,95,98,103,46,119,105,100,116,104,61,119,59,32,99,109,109,95,98,103,46,104,101,105,103,104,116,61,104,59,32,99,109,109,95,98,103,46,115,105,122,101,61,115,105,122,101,59,10,32,32,32,32,99,109,109,95,98,103,46,105,110,118,97,108,105,100,61,102,97,108,115,101,59,10,32,32,32,32,114,101,116,117,114,110,32,116,114,117,101,59,10,125,10,115,116,97,116,105,99,32,98,111,111,108,32,66,71,95,80,117,116,80,105,120,101,108,115,40,97,100,100,114,32,100,97,116,97,44,117,110,115,105,103,110,101,100,32,111,102,102,115,101,116,44,117,110,115,105,103,110,101,100,32,98,121,116,101,115,41,32,123,10,32,32,32,32,105,102,32,40,99,109,109,95,98,103,46,105,110,118,97,108,105,100,32,124,124,32,33,100,97,116,97,32,124,124,32,33,99,109,109,95,98,103,46,112,105,120,101,108,115,32,124,124,32,111,102,102,115,101,116,62,99,109,109,95,98,103,46,115,105,122,101,32,124,124,32,98,121,116,101,115,62,99,109,109,95,98,103,46,115,105,122,101,45,111,102,102,115,101,116,41,32,123,10,32,32,32,32,32,32,32,32,99,109,109,95,98,103,46,105,110,118,97,108,105,100,61,116,114,117,101,59,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,102,97,108,115,101,59,10,32,32,32,32,125,10,32,32,32,32,109,101,109,109,111,118,40,99,109,109,95,98,103,46,112,105,120,101,108,115,43,111,102,102,115,101,116,44,100,97,116,97,44,98,121,116,101,115,41,59,10,32,32,32,32,114,101,116,117,114,110,32,116,114,117,101,59,10,125,10,115,116,97,116,105,99,32,98,111,111,108,32,66,71,95,82,101,100,114,97,119,40,41,32,123,10,32,32,32,32,114,101,116,117,114,110,32,33,99,109,109,95,98,103,46,105,110,118,97,108,105,100,32,38,38,32,83,101,116,66,97,99,107,103,114,111,117,110,100,73,109,97,103,101,40,99,109,109,95,98,103,46,119,105,100,116,104,44,99,109,109,95,98,103,46,104,101,105,103,104,116,44,99,109,109,95,98,103,46,112,105,120,101,108,115,44,99,109,109,95,98,103,46,109,111,100,101,41,59,10,125,10,10,35,117,110,100,101,102,32,109,101,109,109,111,118,10,35,117,110,100,101,102,32,99,109,109,95,114,101,108,101,97,115,101,10,35,117,110,100,101,102,32,99,109,109,95,116,114,121,95,97,108,108,111,99,97,116,101,10,10,115,116,97,116,105,99,32,105,110,116,32,71,101,116,67,108,105,101,110,116,72,101,105,103,104,116,40,118,111,105,100,41,32,123,32,114,101,116,117,114,110,32,40,119,111,114,100,41,67,77,77,95,67,65,76,76,40,49,51,44,49,54,49,44,48,44,48,44,48,41,46,101,120,116,114,97,59,32,125,10,115,116,97,116,105,99,32,118,111,105,100,32,68,101,102,105,110,101,85,110,68,114,97,103,97,98,108,101,87,105,110,100,111,119,40,105,110,116,32,120,44,105,110,116,32,121,44,105,110,116,32,119,44,105,110,116,32,104,41,32,123,10,32,32,32,32,105,102,32,40,119,60,49,50,55,32,124,124,32,119,62,61,54,53,53,51,53,32,124,124,32,104,60,48,32,124,124,32,104,62,61,54,53,53,51,53,32,124,124,32,121,60,115,107,105,110,95,104,41,32,69,120,105,116,80,114,111,99,101,115,115,40,41,59,10,32,32,32,32,119,43,43,59,32,104,43,43,59,10,32,32,32,32,68,101,102,105,110,101,65,110,100,68,114,97,119,87,105,110,100,111,119,40,120,44,121,45,115,107,105,110,95,104,44,119,44,104,44,49,44,48,44,34,34,44,48,41,59,10,32,32,32,32,98,121,116,101,32,42,109,97,115,107,61,109,97,108,108,111,99,40,40,113,119,111,114,100,41,119,42,40,104,43,115,107,105,110,95,104,41,41,59,10,32,32,32,32,105,102,32,40,33,109,97,115,107,41,32,69,120,105,116,80,114,111,99,101,115,115,40,41,59,10,32,32,32,32,109,101,109,115,101,116,40,109,97,115,107,44,48,44,119,42,115,107,105,110,95,104,41,59,10,32,32,32,32,109,101,109,115,101,116,40,109,97,115,107,43,119,42,115,107,105,110,95,104,44,49,44,40,113,119,111,114,100,41,119,42,104,41,59,10,32,32,32,32,105,102,32,40,67,77,77,95,83,89,83,84,69,77,40,49,48,48,44,109,97,115,107,44,48,44,48,41,41,32,69,120,105,116,80,114,111,99,101,115,115,40,41,59,10,32,32,32,32,102,114,101,101,40,109,97,115,107,41,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,68,114,97,119,87,105,100,101,82,101,99,116,97,110,103,108,101,40,105,110,116,32,120,44,105,110,116,32,121,44,105,110,116,32,119,44,105,110,116,32,104,44,105,110,116,32,116,44,100,119,111,114,100,32,99,111,108,111,114,41,32,123,10,32,32,32,32,105,102,40,116,60,61,48,32,124,124,32,119,60,61,48,32,124,124,32,104,60,61,48,41,32,114,101,116,117,114,110,59,10,32,32,32,32,105,102,40,116,62,61,119,32,124,124,32,116,62,61,104,41,32,123,32,68,114,97,119,66,97,114,40,120,44,121,44,119,44,104,44,99,111,108,111,114,41,59,32,114,101,116,117,114,110,59,32,125,10,32,32,32,32,68,114,97,119,66,97,114,40,120,44,121,44,119,44,116,44,99,111,108,111,114,41,59,10,32,32,32,32,68,114,97,119,66,97,114,40,120,44,121,43,104,45,116,44,119,44,116,44,99,111,108,111,114,41,59,10,32,32,32,32,68,114,97,119,66,97,114,40,120,44,121,44,116,44,104,44,99,111,108,111,114,41,59,10,32,32,32,32,68,114,97,119,66,97,114,40,120,43,119,45,116,44,121,44,116,44,104,44,99,111,108,111,114,41,59,10,125,10,10,101,110,117,109,32,123,32,66,84,95,72,73,68,69,61,48,120,52,48,48,48,48,48,48,48,44,32,66,84,95,78,79,70,82,65,77,69,61,48,120,50,48,48,48,48,48,48,48,44,32,66,84,95,68,69,76,61,48,120,56,48,48,48,48,48,48,48,117,44,32,67,76,79,83,69,95,66,84,78,61,49,32,125,59,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,123,32,105,110,116,32,120,44,121,44,119,44,104,59,32,100,119,111,114,100,32,105,100,59,32,125,32,67,109,109,66,117,116,116,111,110,59,10,115,116,97,116,105,99,32,67,109,109,66,117,116,116,111,110,32,99,109,109,95,98,117,116,116,111,110,115,91,50,53,54,93,59,10,115,116,97,116,105,99,32,105,110,116,32,99,109,109,95,98,117,116,116,111,110,95,99,111,117,110,116,59,10,115,116,97,116,105,99,32,118,111,105,100,32,68,101,108,101,116,101,66,117,116,116,111,110,40,100,119,111,114,100,32,105,100,41,32,123,10,32,32,32,32,105,110,116,32,110,61,48,59,10,32,32,32,32,102,111,114,32,40,105,110,116,32,105,61,48,59,105,60,99,109,109,95,98,117,116,116,111,110,95,99,111,117,110,116,59,105,43,43,41,32,123,10,32,32,32,32,32,32,32,32,105,102,32,40,40,99,109,109,95,98,117,116,116,111,110,115,91,105,93,46,105,100,38,48,120,102,102,102,102,102,102,41,33,61,40,105,100,38,48,120,102,102,102,102,102,102,41,41,10,32,32,32,32,32,32,32,32,32,32,32,32,99,109,109,95,98,117,116,116,111,110,115,91,110,43,43,93,61,99,109,109,95,98,117,116,116,111,110,115,91,105,93,59,10,32,32,32,32,125,10,32,32,32,32,99,109,109,95,98,117,116,116,111,110,95,99,111,117,110,116,61,110,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,68,101,102,105,110,101,66,117,116,116,111,110,40,105,110,116,32,120,44,105,110,116,32,121,44,105,110,116,32,119,44,105,110,116,32,104,44,100,119,111,114,100,32,105,100,44,100,119,111,114,100,32,99,111,108,111,114,41,32,123,10,32,32,32,32,105,102,40,105,100,38,66,84,95,68,69,76,41,32,123,32,68,101,108,101,116,101,66,117,116,116,111,110,40,105,100,41,59,32,114,101,116,117,114,110,59,32,125,10,32,32,32,32,105,102,40,119,60,61,48,32,124,124,32,104,60,61,48,41,32,114,101,116,117,114,110,59,10,32,32,32,32,105,110,116,32,105,61,48,59,10,32,32,32,32,119,104,105,108,101,40,105,60,99,109,109,95,98,117,116,116,111,110,95,99,111,117,110,116,32,38,38,32,99,109,109,95,98,117,116,116,111,110,115,91,105,93,46,105,100,33,61,105,100,41,32,105,43,43,59,10,32,32,32,32,105,102,40,105,61,61,50,53,54,41,32,114,101,116,117,114,110,59,10,32,32,32,32,105,102,40,105,61,61,99,109,109,95,98,117,116,116,111,110,95,99,111,117,110,116,41,32,99,109,109,95,98,117,116,116,111,110,95,99,111,117,110,116,43,43,59,10,32,32,32,32,67,109,109,66,117,116,116,111,110,32,42,98,61,38,99,109,109,95,98,117,116,116,111,110,115,91,105,93,59,10,32,32,32,32,98,45,62,120,61,120,59,32,98,45,62,121,61,121,59,32,98,45,62,119,61,119,59,32,98,45,62,104,61,104,59,32,98,45,62,105,100,61,105,100,59,10,32,32,32,32,105,102,40,105,100,38,66,84,95,72,73,68,69,41,32,114,101,116,117,114,110,59,10,32,32,32,32,68,114,97,119,66,97,114,40,120,44,121,44,119,44,104,44,99,111,108,111,114,41,59,10,32,32,32,32,105,102,40,33,40,105,100,38,66,84,95,78,79,70,82,65,77,69,41,41,32,123,10,32,32,32,32,32,32,32,32,68,114,97,119,66,97,114,40,120,44,121,44,119,44,49,44,48,120,102,102,102,102,102,102,41,59,10,32,32,32,32,32,32,32,32,68,114,97,119,66,97,114,40,120,44,121,44,49,44,104,44,48,120,102,102,102,102,102,102,41,59,10,32,32,32,32,32,32,32,32,68,114,97,119,66,97,114,40,120,44,121,43,104,45,49,44,119,44,49,44,48,120,56,48,56,48,56,48,41,59,10,32,32,32,32,32,32,32,32,68,114,97,119,66,97,114,40,120,43,119,45,49,44,121,44,49,44,104,44,48,120,56,48,56,48,56,48,41,59,10,32,32,32,32,125,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,68,114,97,119,67,97,112,116,66,117,116,116,111,110,40,105,110,116,32,120,44,105,110,116,32,121,44,105,110,116,32,119,44,105,110,116,32,104,44,100,119,111,114,100,32,105,100,44,100,119,111,114,100,32,98,103,44,100,119,111,114,100,32,105,110,107,44,99,111,110,115,116,32,99,104,97,114,32,42,108,97,98,101,108,41,32,123,10,32,32,32,32,68,101,102,105,110,101,66,117,116,116,111,110,40,120,44,121,44,119,44,104,44,105,100,44,98,103,41,59,10,32,32,32,32,105,102,40,33,108,97,98,101,108,41,32,114,101,116,117,114,110,59,10,32,32,32,32,120,43,61,40,119,45,40,105,110,116,41,115,116,114,108,101,110,40,108,97,98,101,108,41,42,56,41,47,50,43,49,59,10,32,32,32,32,121,43,61,104,47,50,45,54,59,10,32,32,32,32,100,119,111,114,100,32,115,104,97,100,111,119,61,48,59,10,32,32,32,32,102,111,114,40,105,110,116,32,98,105,116,61,48,59,98,105,116,60,50,52,59,98,105,116,43,61,56,41,32,115,104,97,100,111,119,124,61,40,40,40,98,103,62,62,98,105,116,41,38,50,53,53,41,42,50,51,48,47,50,53,53,41,60,60,98,105,116,59,10,32,32,32,32,87,114,105,116,101,84,101,120,116,40,120,43,49,44,121,43,49,44,48,120,57,48,44,115,104,97,100,111,119,44,108,97,98,101,108,41,59,10,32,32,32,32,87,114,105,116,101,84,101,120,116,40,120,44,121,44,48,120,57,48,44,105,110,107,44,108,97,98,101,108,41,59,10,125,10,10,115,116,97,116,105,99,32,105,110,116,32,99,109,109,95,105,110,102,111,40,112,114,111,99,95,105,110,102,111,32,42,111,117,116,44,105,110,116,32,115,108,111,116,41,32,123,10,32,32,32,32,105,102,32,40,115,108,111,116,33,61,83,101,108,102,73,110,102,111,32,124,124,32,33,111,117,116,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,67,109,109,82,101,115,117,108,116,32,103,101,111,109,101,116,114,121,61,67,77,77,95,67,65,76,76,40,49,51,44,52,48,44,48,44,48,44,48,41,59,10,32,32,32,32,105,102,32,40,103,101,111,109,101,116,114,121,46,118,97,108,117,101,60,48,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,111,117,116,45,62,112,105,100,61,67,77,77,95,67,65,76,76,40,49,48,44,49,44,48,44,48,44,48,41,46,118,97,108,117,101,59,10,32,32,32,32,111,117,116,45,62,108,101,102,116,61,40,115,104,111,114,116,41,103,101,111,109,101,116,114,121,46,118,97,108,117,101,59,10,32,32,32,32,111,117,116,45,62,116,111,112,61,40,115,104,111,114,116,41,40,103,101,111,109,101,116,114,121,46,118,97,108,117,101,62,62,49,54,41,45,50,52,59,10,32,32,32,32,111,117,116,45,62,119,105,100,116,104,61,40,119,111,114,100,41,103,101,111,109,101,116,114,121,46,101,120,116,114,97,59,10,32,32,32,32,111,117,116,45,62,104,101,105,103,104,116,61,40,119,111,114,100,41,40,103,101,111,109,101,116,114,121,46,101,120,116,114,97,62,62,49,54,41,59,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,35,100,101,102,105,110,101,32,71,101,116,80,114,111,99,101,115,115,73,110,102,111,40,111,117,116,44,115,108,111,116,41,32,99,109,109,95,105,110,102,111,40,40,112,114,111,99,95,105,110,102,111,32,42,41,40,111,117,116,41,44,40,115,108,111,116,41,41,10,10,115,116,97,116,105,99,32,115,116,114,117,99,116,32,123,10,32,32,32,32,105,110,116,32,120,44,121,59,10,32,32,32,32,100,119,111,114,100,32,98,117,116,116,111,110,115,59,10,32,32,32,32,105,110,116,32,107,101,121,44,108,107,109,44,112,107,109,44,109,107,109,44,100,111,119,110,44,117,112,44,109,111,118,101,44,100,114,97,103,44,99,108,105,99,107,44,104,101,108,100,44,104,111,114,44,118,101,114,116,59,10,125,32,109,111,117,115,101,59,10,115,116,97,116,105,99,32,105,110,116,32,99,109,109,95,109,111,117,115,101,95,112,101,110,100,105,110,103,59,10,115,116,97,116,105,99,32,118,111,105,100,32,109,111,117,115,101,95,103,101,116,40,118,111,105,100,41,32,123,10,32,32,32,32,105,102,32,40,99,109,109,95,109,111,117,115,101,95,112,101,110,100,105,110,103,41,32,123,32,99,109,109,95,109,111,117,115,101,95,112,101,110,100,105,110,103,61,48,59,32,114,101,116,117,114,110,59,32,125,10,32,32,32,32,67,109,109,82,101,115,117,108,116,32,115,97,109,112,108,101,61,67,77,77,95,67,65,76,76,40,51,44,48,120,52,51,52,99,52,101,53,52,44,48,44,48,44,48,41,59,10,32,32,32,32,105,110,116,32,120,61,40,115,104,111,114,116,41,115,97,109,112,108,101,46,118,97,108,117,101,44,32,121,61,40,115,104,111,114,116,41,40,115,97,109,112,108,101,46,118,97,108,117,101,62,62,49,54,41,59,10,32,32,32,32,105,110,116,32,112,114,101,115,115,101,100,61,40,115,97,109,112,108,101,46,101,120,116,114,97,62,62,56,41,38,55,44,32,104,101,108,100,61,40,115,97,109,112,108,101,46,101,120,116,114,97,38,55,41,124,112,114,101,115,115,101,100,59,10,32,32,32,32,109,111,117,115,101,46,109,111,118,101,61,120,33,61,109,111,117,115,101,46,120,32,124,124,32,121,33,61,109,111,117,115,101,46,121,59,10,32,32,32,32,109,111,117,115,101,46,100,111,119,110,61,112,114,101,115,115,101,100,33,61,48,59,10,32,32,32,32,109,111,117,115,101,46,117,112,61,109,111,117,115,101,46,104,101,108,100,32,38,38,32,33,104,101,108,100,59,10,32,32,32,32,109,111,117,115,101,46,107,101,121,61,109,111,117,115,101,46,117,112,32,63,32,109,111,117,115,101,46,104,101,108,100,32,58,32,104,101,108,100,59,10,32,32,32,32,109,111,117,115,101,46,108,107,109,61,109,111,117,115,101,46,107,101,121,38,49,59,10,32,32,32,32,109,111,117,115,101,46,112,107,109,61,40,109,111,117,115,101,46,107,101,121,38,50,41,33,61,48,59,10,32,32,32,32,109,111,117,115,101,46,109,107,109,61,40,109,111,117,115,101,46,107,101,121,38,52,41,33,61,48,59,10,32,32,32,32,105,102,32,40,109,111,117,115,101,46,100,111,119,110,41,32,109,111,117,115,101,46,100,114,97,103,61,48,59,10,32,32,32,32,101,108,115,101,32,105,102,32,40,109,111,117,115,101,46,104,101,108,100,32,38,38,32,109,111,117,115,101,46,109,111,118,101,41,32,109,111,117,115,101,46,100,114,97,103,61,49,59,10,32,32,32,32,109,111,117,115,101,46,99,108,105,99,107,61,109,111,117,115,101,46,117,112,32,38,38,32,33,109,111,117,115,101,46,100,114,97,103,59,10,32,32,32,32,105,102,32,40,109,111,117,115,101,46,117,112,41,32,109,111,117,115,101,46,100,114,97,103,61,48,59,10,32,32,32,32,109,111,117,115,101,46,98,117,116,116,111,110,115,61,115,97,109,112,108,101,46,101,120,116,114,97,59,10,32,32,32,32,109,111,117,115,101,46,120,61,120,59,32,109,111,117,115,101,46,121,61,121,59,32,109,111,117,115,101,46,104,101,108,100,61,104,101,108,100,59,10,32,32,32,32,109,111,117,115,101,46,104,111,114,61,109,111,117,115,101,46,118,101,114,116,61,48,59,10,125,10,115,116,97,116,105,99,32,98,121,116,101,32,107,101,121,95,97,115,99,105,105,59,10,115,116,97,116,105,99,32,100,119,111,114,100,32,107,101,121,95,115,99,97,110,99,111,100,101,44,107,101,121,95,101,100,105,116,98,111,120,59,10,115,116,97,116,105,99,32,100,119,111,114,100,32,71,101,116,75,101,121,40,118,111,105,100,41,32,123,10,32,32,32,32,67,109,109,82,101,115,117,108,116,32,107,101,121,61,67,77,77,95,67,65,76,76,40,50,44,48,44,48,44,48,44,48,41,59,10,32,32,32,32,107,101,121,95,97,115,99,105,105,61,40,98,121,116,101,41,107,101,121,46,118,97,108,117,101,59,10,32,32,32,32,107,101,121,95,115,99,97,110,99,111,100,101,61,40,98,121,116,101,41,107,101,121,46,101,120,116,114,97,59,10,32,32,32,32,107,101,121,95,101,100,105,116,98,111,120,61,40,107,101,121,95,115,99,97,110,99,111,100,101,60,60,49,54,41,124,40,40,100,119,111,114,100,41,107,101,121,95,97,115,99,105,105,60,60,56,41,59,10,32,32,32,32,114,101,116,117,114,110,32,69,65,88,61,107,101,121,95,101,100,105,116,98,111,120,59,10,125,10,115,116,97,116,105,99,32,105,110,116,32,71,101,116,75,101,121,115,40,118,111,105,100,41,32,123,32,71,101,116,75,101,121,40,41,59,32,114,101,116,117,114,110,32,107,101,121,95,97,115,99,105,105,59,32,125,10,115,116,97,116,105,99,32,105,110,116,32,71,101,116,75,101,121,83,99,97,110,99,111,100,101,40,118,111,105,100,41,32,123,32,71,101,116,75,101,121,40,41,59,32,114,101,116,117,114,110,32,69,65,88,61,107,101,121,95,115,99,97,110,99,111,100,101,59,32,125,10,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,109,109,95,109,97,115,107,61,69,86,77,95,82,69,68,82,65,87,124,69,86,77,95,75,69,89,124,69,86,77,95,66,85,84,84,79,78,59,10,115,116,97,116,105,99,32,100,119,111,114,100,32,83,101,116,69,118,101,110,116,77,97,115,107,40,100,119,111,114,100,32,109,97,115,107,41,32,123,10,32,32,32,32,100,119,111,114,100,32,111,108,100,61,99,109,109,95,109,97,115,107,59,10,32,32,32,32,99,109,109,95,109,97,115,107,61,109,97,115,107,59,10,32,32,32,32,114,101,116,117,114,110,32,111,108,100,59,10,125,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,109,109,95,108,97,115,116,95,98,117,116,116,111,110,59,10,115,116,97,116,105,99,32,105,110,116,32,99,109,109,95,99,108,111,115,101,95,112,101,110,100,105,110,103,59,10,115,116,97,116,105,99,32,100,119,111,114,100,32,71,101,116,66,117,116,116,111,110,73,68,40,118,111,105,100,41,32,123,10,32,32,32,32,99,109,109,95,99,108,111,115,101,95,112,101,110,100,105,110,103,61,48,59,10,32,32,32,32,114,101,116,117,114,110,32,99,109,109,95,108,97,115,116,95,98,117,116,116,111,110,59,10,125,10,101,110,117,109,32,123,32,77,69,78,85,95,84,79,80,95,76,69,70,84,44,32,77,69,78,85,95,84,79,80,95,82,73,71,72,84,44,32,77,69,78,85,95,66,79,84,95,76,69,70,84,44,32,77,69,78,85,95,66,79,84,95,82,73,71,72,84,32,125,59,10,115,116,97,116,105,99,32,108,111,110,103,32,109,101,110,117,95,112,114,111,99,101,115,115,95,105,100,59,10,115,116,97,116,105,99,32,115,116,114,117,99,116,32,123,32,105,110,116,32,114,101,115,117,108,116,59,32,125,32,99,109,109,95,112,111,112,117,112,59,10,115,116,97,116,105,99,32,105,110,116,32,103,101,116,95,109,101,110,117,95,99,108,105,99,107,40,118,111,105,100,41,32,123,10,32,32,32,32,105,110,116,32,114,101,115,117,108,116,61,99,109,109,95,112,111,112,117,112,46,114,101,115,117,108,116,59,10,32,32,32,32,99,109,109,95,112,111,112,117,112,46,114,101,115,117,108,116,61,48,59,10,32,32,32,32,114,101,116,117,114,110,32,114,101,115,117,108,116,59,10,125,10,115,116,97,116,105,99,32,113,119,111,114,100,32,99,109,109,95,109,101,110,117,95,103,101,111,109,101,116,114,121,40,118,111,105,100,41,32,123,10,32,32,32,32,67,109,109,82,101,115,117,108,116,32,103,61,67,77,77,95,67,65,76,76,40,49,51,44,52,48,44,48,44,48,44,48,41,59,10,32,32,32,32,114,101,116,117,114,110,32,103,46,118,97,108,117,101,60,48,32,63,32,48,32,58,32,40,100,119,111,114,100,41,103,46,118,97,108,117,101,124,40,40,113,119,111,114,100,41,103,46,101,120,116,114,97,60,60,51,50,41,59,10,125,10,35,100,101,102,105,110,101,32,102,114,97,109,101,95,119,32,99,109,109,95,119,10,35,100,101,102,105,110,101,32,102,114,97,109,101,95,104,32,99,109,109,95,104,10,47,42,32,65,32,109,105,115,115,105,110,103,32,104,101,108,112,101,114,32,99,97,110,99,101,108,115,32,116,104,101,32,115,101,108,101,99,116,105,111,110,46,32,42,47,10,35,100,101,102,105,110,101,32,99,109,109,95,111,112,101,110,95,108,109,101,110,117,40,120,44,121,44,112,111,115,44,115,101,108,44,116,101,120,116,41,32,40,40,118,111,105,100,41,48,41,10,47,47,32,83,104,97,114,101,100,32,98,121,32,116,104,101,32,104,111,115,116,101,100,32,97,110,100,32,103,117,101,115,116,32,67,45,45,32,114,117,110,116,105,109,101,115,46,10,115,116,97,116,105,99,32,105,110,116,32,99,109,109,95,97,110,99,104,111,114,95,112,105,120,101,108,40,105,110,116,32,112,111,105,110,116,44,105,110,116,32,115,105,122,101,44,105,110,116,32,100,105,115,112,108,97,121,101,100,44,105,110,116,32,111,114,105,103,105,110,41,32,123,10,32,32,32,32,105,102,32,40,112,111,105,110,116,60,48,41,32,112,111,105,110,116,61,48,59,10,32,32,32,32,105,102,32,40,112,111,105,110,116,62,115,105,122,101,41,32,112,111,105,110,116,61,115,105,122,101,59,10,32,32,32,32,114,101,116,117,114,110,32,111,114,105,103,105,110,43,40,105,110,116,41,40,40,108,111,110,103,41,112,111,105,110,116,42,100,105,115,112,108,97,121,101,100,47,115,105,122,101,41,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,109,109,95,108,97,117,110,99,104,95,108,109,101,110,117,40,105,110,116,32,120,44,105,110,116,32,121,44,105,110,116,32,112,111,115,44,105,110,116,32,115,101,108,101,99,116,101,100,44,99,111,110,115,116,32,99,104,97,114,32,42,116,101,120,116,41,32,123,10,32,32,32,32,115,116,97,116,105,99,32,99,104,97,114,32,97,114,103,115,91,52,48,57,54,93,59,10,32,32,32,32,105,102,32,40,109,101,110,117,95,112,114,111,99,101,115,115,95,105,100,32,124,124,32,33,116,101,120,116,32,124,124,32,33,42,116,101,120,116,32,124,124,32,33,102,114,97,109,101,95,119,32,124,124,32,33,102,114,97,109,101,95,104,41,32,114,101,116,117,114,110,59,10,32,32,32,32,99,109,109,95,112,111,112,117,112,46,114,101,115,117,108,116,61,48,59,10,32,32,32,32,117,110,115,105,103,110,101,100,32,110,61,48,59,10,32,32,32,32,119,104,105,108,101,32,40,110,60,115,105,122,101,111,102,40,97,114,103,115,41,45,49,50,32,38,38,32,116,101,120,116,91,110,93,41,32,123,32,97,114,103,115,91,49,50,43,110,93,61,116,101,120,116,91,110,93,59,32,43,43,110,59,32,125,10,32,32,32,32,113,119,111,114,100,32,103,101,111,109,61,99,109,109,95,109,101,110,117,95,103,101,111,109,101,116,114,121,40,41,59,10,32,32,32,32,105,102,32,40,103,101,111,109,32,38,38,32,110,60,115,105,122,101,111,102,40,97,114,103,115,41,45,49,50,41,32,123,10,32,32,32,32,32,32,32,32,105,110,116,32,112,120,61,99,109,109,95,97,110,99,104,111,114,95,112,105,120,101,108,40,120,44,40,105,110,116,41,102,114,97,109,101,95,119,44,40,119,111,114,100,41,40,103,101,111,109,62,62,51,50,41,44,40,119,111,114,100,41,103,101,111,109,41,59,10,32,32,32,32,32,32,32,32,105,110,116,32,112,121,61,99,109,109,95,97,110,99,104,111,114,95,112,105,120,101,108,40,121,44,102,114,97,109,101,95,104,44,40,119,111,114,100,41,40,103,101,111,109,62,62,52,56,41,44,40,119,111,114,100,41,40,103,101,111,109,62,62,49,54,41,41,59,10,32,32,32,32,32,32,32,32,113,119,111,114,100,32,111,112,116,105,111,110,115,61,40,40,113,119,111,114,100,41,112,120,60,60,50,56,41,124,40,40,113,119,111,114,100,41,112,121,60,60,49,50,41,124,40,40,112,111,115,38,51,41,60,60,56,41,124,40,115,101,108,101,99,116,101,100,38,50,53,53,41,59,10,32,32,32,32,32,32,32,32,97,114,103,115,91,48,93,61,39,64,39,59,10,32,32,32,32,32,32,32,32,102,111,114,32,40,105,110,116,32,105,61,49,49,59,105,62,48,59,45,45,105,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,97,114,103,115,91,105,93,61,34,48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,34,91,111,112,116,105,111,110,115,38,49,53,93,59,10,32,32,32,32,32,32,32,32,32,32,32,32,111,112,116,105,111,110,115,62,62,61,52,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,97,114,103,115,91,49,50,43,110,93,61,48,59,10,32,32,32,32,32,32,32,32,108,111,110,103,32,112,105,100,61,99,109,109,95,99,97,108,108,40,49,48,44,50,54,44,40,97,100,100,114,41,34,47,83,89,83,47,68,69,86,69,76,79,80,47,77,69,78,85,34,44,40,97,100,100,114,41,97,114,103,115,44,48,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,112,105,100,62,48,41,32,123,32,109,101,110,117,95,112,114,111,99,101,115,115,95,105,100,61,112,105,100,59,32,114,101,116,117,114,110,59,32,125,10,32,32,32,32,125,10,32,32,32,32,47,47,32,65,32,109,105,110,105,109,97,108,32,98,111,111,116,32,100,105,115,107,32,99,97,110,32,111,109,105,116,32,116,104,101,32,104,101,108,112,101,114,46,32,75,101,101,112,32,116,104,101,32,105,110,45,99,108,105,101,110,116,32,112,97,116,104,10,32,32,32,32,47,47,32,102,111,114,32,116,104,97,116,32,99,97,115,101,32,97,110,100,32,102,111,114,32,116,101,120,116,32,119,104,105,99,104,32,99,97,110,110,111,116,32,102,105,116,32,116,104,101,32,97,114,103,117,109,101,110,116,32,104,101,97,100,101,114,46,10,32,32,32,32,99,109,109,95,111,112,101,110,95,108,109,101,110,117,40,120,44,121,44,112,111,115,44,115,101,108,101,99,116,101,100,44,116,101,120,116,41,59,10,125,10,10,35,117,110,100,101,102,32,102,114,97,109,101,95,119,10,35,117,110,100,101,102,32,102,114,97,109,101,95,104,10,35,117,110,100,101,102,32,99,109,109,95,111,112,101,110,95,108,109,101,110,117,10,35,100,101,102,105,110,101,32,111,112,101,110,95,108,109,101,110,117,40,120,44,121,44,112,111,115,44,115,101,108,44,116,101,120,116,41,32,99,109,109,95,108,97,117,110,99,104,95,108,109,101,110,117,40,120,44,121,44,112,111,115,44,115,101,108,44,40,99,111,110,115,116,32,99,104,97,114,32,42,41,40,116,101,120,116,41,41,10,10,115,116,97,116,105,99,32,105,110,116,32,87,97,105,116,69,118,101,110,116,84,105,109,101,111,117,116,40,108,111,110,103,32,116,105,109,101,111,117,116,41,32,123,10,32,32,32,32,115,116,97,116,105,99,32,105,110,116,32,115,116,97,114,116,101,100,59,10,32,32,32,32,108,111,110,103,32,109,97,115,107,61,49,54,59,10,32,32,32,32,47,42,32,84,104,101,32,111,114,105,103,105,110,97,108,32,116,101,109,112,108,97,116,101,32,108,105,115,116,101,110,115,32,102,111,114,32,98,117,116,116,111,110,115,32,98,117,116,32,104,97,115,32,110,111,32,101,118,66,117,116,116,111,110,32,99,97,115,101,46,10,32,32,32,32,32,32,32,76,101,116,32,104,97,110,100,108,101,114,115,32,99,108,97,105,109,32,73,68,32,49,32,98,101,102,111,114,101,32,97,112,112,108,121,105,110,103,32,116,104,101,32,100,101,102,97,117,108,116,32,99,108,111,115,101,32,98,101,104,97,118,105,111,114,46,32,42,47,10,32,32,32,32,105,102,32,40,99,109,109,95,99,108,111,115,101,95,112,101,110,100,105,110,103,41,32,69,120,105,116,80,114,111,99,101,115,115,40,41,59,10,32,32,32,32,105,102,32,40,33,115,116,97,114,116,101,100,41,32,123,10,32,32,32,32,32,32,32,32,115,116,97,114,116,101,100,61,49,59,10,32,32,32,32,32,32,32,32,67,77,77,95,83,89,83,84,69,77,40,55,50,44,49,44,48,44,48,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,99,109,109,95,109,97,115,107,38,69,86,77,95,82,69,68,82,65,87,41,32,114,101,116,117,114,110,32,101,118,82,101,68,114,97,119,59,10,32,32,32,32,125,10,32,32,32,32,105,102,32,40,99,109,109,95,109,97,115,107,38,69,86,77,95,75,69,89,41,32,109,97,115,107,124,61,49,59,10,32,32,32,32,105,102,32,40,40,99,109,109,95,109,97,115,107,38,69,86,77,95,66,85,84,84,79,78,41,32,38,38,32,99,109,109,95,98,117,116,116,111,110,95,99,111,117,110,116,41,32,109,97,115,107,124,61,50,59,10,32,32,32,32,105,102,32,40,99,109,109,95,109,97,115,107,38,69,86,77,95,77,79,85,83,69,41,32,123,10,32,32,32,32,32,32,32,32,109,97,115,107,124,61,50,124,52,124,56,124,53,49,50,124,40,49,60,60,50,54,41,59,10,32,32,32,32,32,32,32,32,47,42,32,65,32,114,101,108,101,97,115,101,32,119,105,116,104,111,117,116,32,109,111,116,105,111,110,32,100,111,101,115,32,110,111,116,32,113,117,101,117,101,32,97,32,102,114,101,115,104,32,112,114,101,115,115,46,32,42,47,10,32,32,32,32,32,32,32,32,105,102,32,40,109,111,117,115,101,46,104,101,108,100,32,38,38,32,40,116,105,109,101,111,117,116,60,48,32,124,124,32,116,105,109,101,111,117,116,62,49,41,41,32,116,105,109,101,111,117,116,61,49,59,10,32,32,32,32,125,10,32,32,32,32,105,102,32,40,99,109,109,95,109,97,115,107,38,69,86,77,95,82,69,68,82,65,87,41,32,109,97,115,107,124,61,50,48,52,56,59,10,32,32,32,32,105,102,40,109,101,110,117,95,112,114,111,99,101,115,115,95,105,100,41,32,109,97,115,107,124,61,50,53,54,59,10,32,32,32,32,108,111,110,103,32,101,118,101,110,116,115,61,67,77,77,95,67,65,76,76,40,49,53,44,109,97,115,107,44,116,105,109,101,111,117,116,44,48,44,109,101,110,117,95,112,114,111,99,101,115,115,95,105,100,41,46,118,97,108,117,101,59,10,32,32,32,32,105,102,40,109,101,110,117,95,112,114,111,99,101,115,115,95,105,100,32,38,38,32,40,101,118,101,110,116,115,61,61,45,51,32,124,124,32,40,101,118,101,110,116,115,62,61,48,32,38,38,32,40,101,118,101,110,116,115,38,50,53,54,41,41,41,41,32,123,10,32,32,32,32,32,32,32,32,67,109,109,82,101,115,117,108,116,32,99,104,105,108,100,61,67,77,77,95,67,65,76,76,40,49,48,44,53,44,109,101,110,117,95,112,114,111,99,101,115,115,95,105,100,44,48,44,48,41,59,10,32,32,32,32,32,32,32,32,99,109,109,95,112,111,112,117,112,46,114,101,115,117,108,116,61,40,33,99,104,105,108,100,46,118,97,108,117,101,32,38,38,32,40,113,119,111,114,100,41,99,104,105,108,100,46,101,120,116,114,97,60,61,49,50,56,41,32,63,32,99,104,105,108,100,46,101,120,116,114,97,32,58,32,48,59,10,32,32,32,32,32,32,32,32,109,101,110,117,95,112,114,111,99,101,115,115,95,105,100,61,48,59,10,32,32,32,32,32,32,32,32,105,102,40,101,118,101,110,116,115,60,48,32,124,124,32,33,40,101,118,101,110,116,115,38,49,54,41,41,32,114,101,116,117,114,110,32,101,118,82,101,68,114,97,119,59,10,32,32,32,32,125,10,32,32,32,32,105,102,32,40,101,118,101,110,116,115,60,48,41,32,101,120,105,116,40,49,41,59,10,32,32,32,32,105,102,32,40,101,118,101,110,116,115,38,49,54,41,32,123,10,32,32,32,32,32,32,32,32,105,102,32,40,33,40,99,109,109,95,109,97,115,107,38,69,86,77,95,66,85,84,84,79,78,41,41,32,69,120,105,116,80,114,111,99,101,115,115,40,41,59,10,32,32,32,32,32,32,32,32,99,109,109,95,108,97,115,116,95,98,117,116,116,111,110,61,49,59,10,32,32,32,32,32,32,32,32,99,109,109,95,99,108,111,115,101,95,112,101,110,100,105,110,103,61,49,59,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,101,118,66,117,116,116,111,110,59,10,32,32,32,32,125,10,32,32,32,32,105,102,32,40,101,118,101,110,116,115,38,50,48,52,56,41,32,114,101,116,117,114,110,32,101,118,82,101,68,114,97,119,59,10,32,32,32,32,105,102,32,40,101,118,101,110,116,115,38,49,41,32,114,101,116,117,114,110,32,101,118,75,101,121,59,10,32,32,32,32,105,102,32,40,40,101,118,101,110,116,115,38,40,50,124,52,124,56,124,53,49,50,124,40,49,60,60,50,54,41,41,41,32,124,124,32,40,109,111,117,115,101,46,104,101,108,100,32,38,38,32,40,99,109,109,95,109,97,115,107,38,69,86,77,95,77,79,85,83,69,41,41,41,32,123,10,32,32,32,32,32,32,32,32,99,109,109,95,109,111,117,115,101,95,112,101,110,100,105,110,103,61,48,59,10,32,32,32,32,32,32,32,32,109,111,117,115,101,95,103,101,116,40,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,101,118,101,110,116,115,38,56,41,32,109,111,117,115,101,46,118,101,114,116,61,67,77,77,95,83,89,83,84,69,77,40,53,48,44,48,44,48,44,48,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,101,118,101,110,116,115,38,53,49,50,41,32,109,111,117,115,101,46,104,111,114,61,67,77,77,95,83,89,83,84,69,77,40,49,48,50,44,48,44,48,44,48,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,40,99,109,109,95,109,97,115,107,38,69,86,77,95,66,85,84,84,79,78,41,32,38,38,32,40,109,111,117,115,101,46,98,117,116,116,111,110,115,38,50,53,54,41,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,102,111,114,40,105,110,116,32,105,61,99,109,109,95,98,117,116,116,111,110,95,99,111,117,110,116,45,49,59,105,62,61,48,59,105,45,45,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,67,109,109,66,117,116,116,111,110,32,42,98,61,38,99,109,109,95,98,117,116,116,111,110,115,91,105,93,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,109,111,117,115,101,46,120,62,61,98,45,62,120,32,38,38,32,109,111,117,115,101,46,121,62,61,98,45,62,121,32,38,38,32,109,111,117,115,101,46,120,45,98,45,62,120,60,98,45,62,119,32,38,38,32,109,111,117,115,101,46,121,45,98,45,62,121,60,98,45,62,104,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,109,109,95,108,97,115,116,95,98,117,116,116,111,110,61,98,45,62,105,100,38,48,120,102,102,102,102,102,102,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,101,118,66,117,116,116,111,110,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,32,40,33,40,99,109,109,95,109,97,115,107,38,69,86,77,95,77,79,85,83,69,41,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,32,32,32,32,99,109,109,95,109,111,117,115,101,95,112,101,110,100,105,110,103,61,49,59,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,101,118,77,111,117,115,101,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,115,116,97,116,105,99,32,105,110,116,32,87,97,105,116,69,118,101,110,116,40,118,111,105,100,41,32,123,32,114,101,116,117,114,110,32,87,97,105,116,69,118,101,110,116,84,105,109,101,111,117,116,40,45,49,41,59,32,125,10,10,115,116,97,116,105,99,32,99,111,110,115,116,32,99,104,97,114,32,42,105,116,111,97,40,105,110,116,32,118,97,108,117,101,41,32,123,10,32,32,32,32,115,116,97,116,105,99,32,99,104,97,114,32,116,101,120,116,91,49,50,93,59,10,32,32,32,32,99,104,97,114,32,42,112,61,116,101,120,116,43,49,49,59,10,32,32,32,32,117,110,115,105,103,110,101,100,32,110,61,118,97,108,117,101,60,48,32,63,32,48,117,45,40,117,110,115,105,103,110,101,100,41,118,97,108,117,101,32,58,32,40,117,110,115,105,103,110,101,100,41,118,97,108,117,101,59,10,32,32,32,32,100,111,32,123,32,42,45,45,112,61,39,48,39,43,110,37,49,48,59,32,110,47,61,49,48,59,32,125,32,119,104,105,108,101,32,40,110,41,59,10,32,32,32,32,105,102,32,40,118,97,108,117,101,60,48,41,32,42,45,45,112,61,39,45,39,59,10,32,32,32,32,114,101,116,117,114,110,32,112,59,10,125,10,115,116,97,116,105,99,32,113,119,111,114,100,32,99,109,109,95,116,105,99,107,115,40,118,111,105,100,41,32,123,32,114,101,116,117,114,110,32,67,77,77,95,67,65,76,76,40,49,51,44,49,54,52,44,48,44,48,44,48,41,46,101,120,116,114,97,59,32,125,10,115,116,97,116,105,99,32,100,119,111,114,100,32,71,101,116,83,116,97,114,116,84,105,109,101,40,118,111,105,100,41,32,123,32,114,101,116,117,114,110,32,40,100,119,111,114,100,41,99,109,109,95,116,105,99,107,115,40,41,59,32,125,10,116,121,112,101,100,101,102,32,118,111,105,100,32,40,42,67,109,109,67,97,108,108,98,97,99,107,41,40,118,111,105,100,41,59,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,123,32,67,109,109,67,97,108,108,98,97,99,107,32,102,110,59,32,113,119,111,114,100,32,100,117,101,59,32,100,119,111,114,100,32,112,101,114,105,111,100,59,32,125,32,67,109,109,84,105,109,101,114,59,10,115,116,97,116,105,99,32,67,109,109,84,105,109,101,114,32,99,109,109,95,116,105,109,101,114,115,91,49,48,48,48,93,59,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,109,109,95,115,101,116,95,116,105,109,101,114,40,67,109,109,67,97,108,108,98,97,99,107,32,102,110,44,100,119,111,114,100,32,116,105,99,107,115,44,105,110,116,32,114,101,112,101,97,116,41,32,123,10,32,32,32,32,117,110,115,105,103,110,101,100,32,105,59,10,32,32,32,32,105,102,32,40,33,102,110,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,105,102,32,40,33,116,105,99,107,115,41,32,116,105,99,107,115,61,49,59,10,32,32,32,32,102,111,114,32,40,105,61,48,59,105,60,49,48,48,48,59,43,43,105,41,32,123,10,32,32,32,32,32,32,32,32,67,109,109,84,105,109,101,114,32,42,116,105,109,101,114,61,99,109,109,95,116,105,109,101,114,115,43,105,59,10,32,32,32,32,32,32,32,32,105,102,32,40,116,105,109,101,114,45,62,102,110,41,32,99,111,110,116,105,110,117,101,59,10,32,32,32,32,32,32,32,32,116,105,109,101,114,45,62,102,110,61,102,110,59,10,32,32,32,32,32,32,32,32,116,105,109,101,114,45,62,100,117,101,61,99,109,109,95,116,105,99,107,115,40,41,43,116,105,99,107,115,59,10,32,32,32,32,32,32,32,32,116,105,109,101,114,45,62,112,101,114,105,111,100,61,114,101,112,101,97,116,32,63,32,116,105,99,107,115,32,58,32,48,59,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,105,43,49,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,35,100,101,102,105,110,101,32,115,101,116,73,110,116,101,114,118,97,108,40,102,110,44,116,105,99,107,115,41,32,99,109,109,95,115,101,116,95,116,105,109,101,114,40,40,67,109,109,67,97,108,108,98,97,99,107,41,40,102,110,41,44,40,116,105,99,107,115,41,44,49,41,10,35,100,101,102,105,110,101,32,115,101,116,84,105,109,101,111,117,116,40,102,110,44,116,105,99,107,115,41,32,99,109,109,95,115,101,116,95,116,105,109,101,114,40,40,67,109,109,67,97,108,108,98,97,99,107,41,40,102,110,41,44,40,116,105,99,107,115,41,44,48,41,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,108,101,97,114,73,110,116,101,114,118,97,108,40,100,119,111,114,100,32,105,100,41,32,123,10,32,32,32,32,105,102,32,40,33,105,100,32,124,124,32,105,100,62,49,48,48,48,32,124,124,32,33,99,109,109,95,116,105,109,101,114,115,91,105,100,45,49,93,46,102,110,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,99,109,109,95,116,105,109,101,114,115,91,105,100,45,49,93,46,102,110,61,48,59,10,32,32,32,32,114,101,116,117,114,110,32,105,100,59,10,125,10,35,100,101,102,105,110,101,32,99,108,101,97,114,84,105,109,101,111,117,116,32,99,108,101,97,114,73,110,116,101,114,118,97,108,10,115,116,97,116,105,99,32,118,111,105,100,32,84,105,109,101,114,95,114,101,118,105,115,101,40,118,111,105,100,41,32,123,10,32,32,32,32,113,119,111,114,100,32,110,111,119,61,99,109,109,95,116,105,99,107,115,40,41,59,10,32,32,32,32,117,110,115,105,103,110,101,100,32,105,59,10,32,32,32,32,102,111,114,32,40,105,61,48,59,105,60,49,48,48,48,59,43,43,105,41,32,123,10,32,32,32,32,32,32,32,32,67,109,109,84,105,109,101,114,32,42,116,105,109,101,114,61,99,109,109,95,116,105,109,101,114,115,43,105,59,10,32,32,32,32,32,32,32,32,105,102,32,40,116,105,109,101,114,45,62,102,110,32,38,38,32,116,105,109,101,114,45,62,100,117,101,60,61,110,111,119,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,67,109,109,67,97,108,108,98,97,99,107,32,102,110,61,116,105,109,101,114,45,62,102,110,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,116,105,109,101,114,45,62,112,101,114,105,111,100,41,32,116,105,109,101,114,45,62,100,117,101,61,110,111,119,43,116,105,109,101,114,45,62,112,101,114,105,111,100,59,10,32,32,32,32,32,32,32,32,32,32,32,32,101,108,115,101,32,116,105,109,101,114,45,62,102,110,61,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,102,110,40,41,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,125,10,125,10,10,47,42,32,84,104,101,32,99,111,110,115,111,108,101,32,105,115,32,108,105,110,107,101,100,32,105,110,116,111,32,116,104,101,32,101,120,101,99,117,116,97,98,108,101,46,32,65,32,116,101,114,109,105,110,97,108,32,99,104,105,108,100,32,119,114,105,116,101,115,32,116,111,32,105,116,115,10,32,32,32,99,104,97,110,110,101,108,59,32,97,32,100,101,115,107,116,111,112,32,112,114,111,99,101,115,115,32,111,119,110,115,32,97,32,115,99,114,111,108,108,97,98,108,101,32,86,71,65,32,116,101,120,116,32,98,117,102,102,101,114,46,32,42,47,10,101,110,117,109,32,123,10,32,32,32,32,108,105,98,67,111,110,115,111,108,101,61,49,44,32,67,79,78,95,67,79,76,79,82,95,66,76,85,69,61,49,44,32,67,79,78,95,67,79,76,79,82,95,71,82,69,69,78,61,50,44,32,67,79,78,95,67,79,76,79,82,95,82,69,68,61,52,44,10,32,32,32,32,67,79,78,95,67,79,76,79,82,95,66,82,73,71,72,84,61,56,44,32,67,79,78,95,66,71,82,95,66,76,85,69,61,49,54,44,32,67,79,78,95,66,71,82,95,71,82,69,69,78,61,51,50,44,32,67,79,78,95,66,71,82,95,82,69,68,61,54,52,44,10,32,32,32,32,67,79,78,95,66,71,82,95,66,82,73,71,72,84,61,49,50,56,44,32,67,79,78,95,73,71,78,79,82,69,95,83,80,69,67,73,65,76,83,61,50,53,54,44,32,67,79,78,95,87,73,78,68,79,87,95,67,76,79,83,69,68,61,53,49,50,10,125,59,10,115,116,97,116,105,99,32,99,111,110,115,116,32,100,119,111,114,100,32,99,109,109,95,112,97,108,101,116,116,101,91,49,54,93,61,123,10,32,32,32,32,48,44,48,120,56,48,44,48,120,56,48,48,48,44,48,120,56,48,56,48,44,48,120,56,48,48,48,48,48,44,48,120,56,48,48,48,56,48,44,48,120,56,48,56,48,48,48,44,48,120,99,48,99,48,99,48,44,10,32,32,32,32,48,120,56,48,56,48,56,48,44,48,120,102,102,44,48,120,102,102,48,48,44,48,120,102,102,102,102,44,48,120,102,102,48,48,48,48,44,48,120,102,102,48,48,102,102,44,48,120,102,102,102,102,48,48,44,48,120,102,102,102,102,102,102,10,125,59,10,115,116,97,116,105,99,32,115,116,114,117,99,116,32,123,10,32,32,32,32,119,111,114,100,32,42,99,101,108,108,115,59,10,32,32,32,32,105,110,116,32,97,116,116,97,99,104,101,100,44,119,105,100,116,104,44,104,101,105,103,104,116,44,99,111,108,115,44,114,111,119,115,44,120,44,121,44,108,101,102,116,44,116,111,112,44,104,101,97,100,59,10,32,32,32,32,100,119,111,114,100,32,102,108,97,103,115,59,10,125,32,99,109,109,95,99,111,110,59,10,115,116,97,116,105,99,32,105,110,116,32,99,109,109,95,108,111,97,100,95,99,111,110,115,111,108,101,40,105,110,116,32,108,105,98,114,97,114,121,41,32,123,10,32,32,32,32,105,102,32,40,108,105,98,114,97,114,121,33,61,108,105,98,67,111,110,115,111,108,101,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,99,109,109,95,99,111,110,46,97,116,116,97,99,104,101,100,61,67,77,77,95,67,65,76,76,40,49,52,44,50,44,48,44,48,44,48,41,46,118,97,108,117,101,61,61,49,59,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,35,100,101,102,105,110,101,32,108,111,97,100,95,100,108,108,40,108,105,98,44,102,105,114,115,116,44,108,97,115,116,41,32,99,109,109,95,108,111,97,100,95,99,111,110,115,111,108,101,40,108,105,98,41,10,115,116,97,116,105,99,32,118,111,105,100,32,99,109,109,95,115,101,110,100,40,99,111,110,115,116,32,99,104,97,114,32,42,115,44,100,119,111,114,100,32,110,41,32,123,10,32,32,32,32,105,102,32,40,107,54,52,95,119,114,105,116,101,40,115,44,110,41,60,48,41,32,99,109,109,95,99,111,110,46,102,108,97,103,115,124,61,67,79,78,95,87,73,78,68,79,87,95,67,76,79,83,69,68,59,10,125,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,111,110,95,103,101,116,95,102,108,97,103,115,40,118,111,105,100,41,32,123,32,114,101,116,117,114,110,32,99,109,109,95,99,111,110,46,102,108,97,103,115,59,32,125,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,111,110,95,115,101,116,95,102,108,97,103,115,40,100,119,111,114,100,32,102,108,97,103,115,41,32,123,10,32,32,32,32,100,119,111,114,100,32,111,108,100,61,99,109,109,95,99,111,110,46,102,108,97,103,115,59,10,32,32,32,32,99,109,109,95,99,111,110,46,102,108,97,103,115,61,40,102,108,97,103,115,38,126,67,79,78,95,87,73,78,68,79,87,95,67,76,79,83,69,68,41,124,40,111,108,100,38,67,79,78,95,87,73,78,68,79,87,95,67,76,79,83,69,68,41,59,10,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,97,116,116,97,99,104,101,100,41,32,123,10,32,32,32,32,32,32,32,32,99,104,97,114,32,115,101,113,91,93,61,34,92,48,51,51,91,51,56,59,50,59,48,48,48,59,48,48,48,59,48,48,48,59,52,56,59,50,59,48,48,48,59,48,48,48,59,48,48,48,109,34,59,10,32,32,32,32,32,32,32,32,105,110,116,32,105,44,106,59,10,32,32,32,32,32,32,32,32,102,111,114,32,40,105,61,48,59,105,60,50,59,43,43,105,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,100,119,111,114,100,32,99,111,108,111,114,61,99,109,109,95,112,97,108,101,116,116,101,91,40,102,108,97,103,115,62,62,40,52,42,105,41,41,38,49,53,93,59,10,32,32,32,32,32,32,32,32,32,32,32,32,102,111,114,32,40,106,61,48,59,106,60,51,59,43,43,106,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,118,61,40,99,111,108,111,114,62,62,40,49,54,45,56,42,106,41,41,38,50,53,53,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,104,97,114,32,42,111,117,116,61,115,101,113,43,55,43,49,55,42,105,43,52,42,106,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,111,117,116,91,48,93,61,39,48,39,43,118,47,49,48,48,59,32,111,117,116,91,49,93,61,39,48,39,43,118,47,49,48,37,49,48,59,32,111,117,116,91,50,93,61,39,48,39,43,118,37,49,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,99,109,109,95,115,101,110,100,40,115,101,113,44,115,105,122,101,111,102,40,115,101,113,41,45,49,41,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,111,108,100,59,10,125,10,115,116,97,116,105,99,32,119,111,114,100,32,42,99,109,109,95,114,111,119,40,105,110,116,32,121,41,32,123,10,32,32,32,32,114,101,116,117,114,110,32,99,109,109,95,99,111,110,46,99,101,108,108,115,43,40,40,121,43,99,109,109,95,99,111,110,46,104,101,97,100,41,37,99,109,109,95,99,111,110,46,114,111,119,115,41,42,99,109,109,95,99,111,110,46,99,111,108,115,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,109,109,95,114,111,119,95,99,108,101,97,114,40,105,110,116,32,121,41,32,123,10,32,32,32,32,119,111,114,100,32,42,114,111,119,61,99,109,109,95,114,111,119,40,121,41,59,10,32,32,32,32,105,110,116,32,120,59,10,32,32,32,32,102,111,114,32,40,120,61,48,59,120,60,99,109,109,95,99,111,110,46,99,111,108,115,59,43,43,120,41,32,114,111,119,91,120,93,61,40,99,109,109,95,99,111,110,46,102,108,97,103,115,60,60,56,41,124,51,50,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,111,110,95,99,108,115,40,118,111,105,100,41,32,123,10,32,32,32,32,105,110,116,32,121,59,10,32,32,32,32,99,109,109,95,99,111,110,46,120,61,99,109,109,95,99,111,110,46,121,61,99,109,109,95,99,111,110,46,116,111,112,61,99,109,109,95,99,111,110,46,108,101,102,116,61,99,109,109,95,99,111,110,46,104,101,97,100,61,48,59,10,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,97,116,116,97,99,104,101,100,41,32,99,109,109,95,115,101,110,100,40,34,92,102,34,44,49,41,59,10,32,32,32,32,101,108,115,101,32,105,102,32,40,99,109,109,95,99,111,110,46,99,101,108,108,115,41,32,102,111,114,32,40,121,61,48,59,121,60,99,109,109,95,99,111,110,46,114,111,119,115,59,43,43,121,41,32,99,109,109,95,114,111,119,95,99,108,101,97,114,40,121,41,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,111,110,95,105,110,105,116,40,105,110,116,32,119,105,100,116,104,44,105,110,116,32,104,101,105,103,104,116,44,105,110,116,32,99,111,108,115,44,105,110,116,32,114,111,119,115,44,99,111,110,115,116,32,99,104,97,114,32,42,116,105,116,108,101,41,32,123,10,32,32,32,32,102,114,101,101,40,99,109,109,95,99,111,110,46,99,101,108,108,115,41,59,10,32,32,32,32,99,109,109,95,99,111,110,46,99,101,108,108,115,61,48,59,10,32,32,32,32,99,109,109,95,99,111,110,46,102,108,97,103,115,61,55,59,10,32,32,32,32,99,109,109,95,108,111,97,100,95,99,111,110,115,111,108,101,40,108,105,98,67,111,110,115,111,108,101,41,59,10,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,97,116,116,97,99,104,101,100,41,32,114,101,116,117,114,110,59,10,32,32,32,32,99,109,109,95,99,111,110,46,119,105,100,116,104,61,119,105,100,116,104,60,49,32,63,32,56,48,32,58,32,119,105,100,116,104,62,49,48,48,32,63,32,49,48,48,32,58,32,119,105,100,116,104,59,10,32,32,32,32,99,109,109,95,99,111,110,46,104,101,105,103,104,116,61,104,101,105,103,104,116,60,49,32,63,32,50,53,32,58,32,104,101,105,103,104,116,62,51,55,32,63,32,51,55,32,58,32,104,101,105,103,104,116,59,10,32,32,32,32,99,109,109,95,99,111,110,46,99,111,108,115,61,99,111,108,115,60,49,32,63,32,56,48,32,58,32,99,111,108,115,62,53,49,50,32,63,32,53,49,50,32,58,32,99,111,108,115,59,10,32,32,32,32,99,109,109,95,99,111,110,46,114,111,119,115,61,114,111,119,115,60,49,32,63,32,51,48,48,32,58,32,114,111,119,115,62,52,48,57,54,32,63,32,52,48,57,54,32,58,32,114,111,119,115,59,10,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,99,111,108,115,60,99,109,109,95,99,111,110,46,119,105,100,116,104,41,32,99,109,109,95,99,111,110,46,99,111,108,115,61,99,109,109,95,99,111,110,46,119,105,100,116,104,59,10,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,114,111,119,115,60,99,109,109,95,99,111,110,46,104,101,105,103,104,116,41,32,99,109,109,95,99,111,110,46,114,111,119,115,61,99,109,109,95,99,111,110,46,104,101,105,103,104,116,59,10,32,32,32,32,99,109,109,95,99,111,110,46,99,101,108,108,115,61,109,97,108,108,111,99,40,99,109,109,95,99,111,110,46,99,111,108,115,42,99,109,109,95,99,111,110,46,114,111,119,115,42,115,105,122,101,111,102,40,119,111,114,100,41,41,59,10,32,32,32,32,105,102,32,40,33,99,109,109,95,99,111,110,46,99,101,108,108,115,41,32,101,120,105,116,40,49,41,59,10,32,32,32,32,68,101,102,105,110,101,65,110,100,68,114,97,119,87,105,110,100,111,119,40,50,48,48,44,53,48,44,99,109,109,95,99,111,110,46,119,105,100,116,104,42,56,44,99,109,109,95,99,111,110,46,104,101,105,103,104,116,42,49,54,44,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,87,73,78,68,79,87,95,78,79,82,77,65,76,44,48,44,116,105,116,108,101,63,116,105,116,108,101,58,34,67,111,110,115,111,108,101,34,44,48,41,59,10,32,32,32,32,99,111,110,95,99,108,115,40,41,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,109,109,95,99,111,110,95,112,97,105,110,116,40,118,111,105,100,41,32,123,10,32,32,32,32,105,110,116,32,120,44,121,59,10,32,32,32,32,105,102,32,40,33,99,109,109,95,99,111,110,46,99,101,108,108,115,41,32,114,101,116,117,114,110,59,10,32,32,32,32,47,42,32,80,97,105,110,116,32,101,97,99,104,32,114,117,110,32,119,105,116,104,32,101,113,117,97,108,32,97,116,116,114,105,98,117,116,101,115,32,117,115,105,110,103,32,116,104,101,32,107,101,114,110,101,108,39,115,32,67,80,56,54,54,32,102,111,110,116,46,32,42,47,10,32,32,32,32,102,111,114,32,40,121,61,48,59,121,60,99,109,109,95,99,111,110,46,104,101,105,103,104,116,59,43,43,121,41,32,123,10,32,32,32,32,32,32,32,32,119,111,114,100,32,42,114,111,119,61,99,109,109,95,114,111,119,40,121,43,99,109,109,95,99,111,110,46,116,111,112,41,43,99,109,109,95,99,111,110,46,108,101,102,116,59,10,32,32,32,32,32,32,32,32,120,61,48,59,10,32,32,32,32,32,32,32,32,119,104,105,108,101,32,40,120,60,99,109,109,95,99,111,110,46,119,105,100,116,104,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,99,104,97,114,32,116,101,120,116,91,49,48,49,93,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,110,116,32,115,116,97,114,116,61,120,44,97,116,116,114,61,114,111,119,91,120,93,62,62,56,44,98,108,97,110,107,61,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,100,111,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,104,97,114,32,99,104,61,40,99,104,97,114,41,114,111,119,91,120,93,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,116,101,120,116,91,120,45,115,116,97,114,116,93,61,99,104,63,99,104,58,39,32,39,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,104,32,38,38,32,99,104,33,61,39,32,39,41,32,98,108,97,110,107,61,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,43,43,120,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,32,119,104,105,108,101,32,40,120,60,99,109,109,95,99,111,110,46,119,105,100,116,104,32,38,38,32,40,114,111,119,91,120,93,62,62,56,41,61,61,97,116,116,114,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,116,101,120,116,91,120,45,115,116,97,114,116,93,61,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,68,114,97,119,66,97,114,40,115,116,97,114,116,42,56,44,121,42,49,54,44,40,120,45,115,116,97,114,116,41,42,56,44,49,54,44,99,109,109,95,112,97,108,101,116,116,101,91,97,116,116,114,62,62,52,93,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,33,98,108,97,110,107,41,32,87,114,105,116,101,84,101,120,116,40,115,116,97,114,116,42,56,44,121,42,49,54,44,48,120,57,48,44,99,109,109,95,112,97,108,101,116,116,101,91,97,116,116,114,38,49,53,93,44,116,101,120,116,41,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,125,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,109,109,95,102,111,108,108,111,119,40,118,111,105,100,41,32,123,10,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,121,62,61,99,109,109,95,99,111,110,46,114,111,119,115,41,32,123,10,32,32,32,32,32,32,32,32,99,109,109,95,99,111,110,46,104,101,97,100,61,40,99,109,109,95,99,111,110,46,104,101,97,100,43,49,41,37,99,109,109,95,99,111,110,46,114,111,119,115,59,10,32,32,32,32,32,32,32,32,99,109,109,95,99,111,110,46,121,61,99,109,109,95,99,111,110,46,114,111,119,115,45,49,59,10,32,32,32,32,32,32,32,32,99,109,109,95,114,111,119,95,99,108,101,97,114,40,99,109,109,95,99,111,110,46,121,41,59,10,32,32,32,32,125,10,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,121,62,61,99,109,109,95,99,111,110,46,116,111,112,43,99,109,109,95,99,111,110,46,104,101,105,103,104,116,41,32,99,109,109,95,99,111,110,46,116,111,112,61,99,109,109,95,99,111,110,46,121,45,99,109,109,95,99,111,110,46,104,101,105,103,104,116,43,49,59,10,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,120,62,61,99,109,109,95,99,111,110,46,108,101,102,116,43,99,109,109,95,99,111,110,46,119,105,100,116,104,41,32,99,109,109,95,99,111,110,46,108,101,102,116,61,99,109,109,95,99,111,110,46,120,45,99,109,109,95,99,111,110,46,119,105,100,116,104,43,49,59,10,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,120,60,99,109,109,95,99,111,110,46,108,101,102,116,41,32,99,109,109,95,99,111,110,46,108,101,102,116,61,99,109,109,95,99,111,110,46,120,59,10,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,121,60,99,109,109,95,99,111,110,46,116,111,112,41,32,99,109,109,95,99,111,110,46,116,111,112,61,99,109,109,95,99,111,110,46,121,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,109,109,95,99,111,110,95,112,117,116,40,98,121,116,101,32,99,104,41,32,123,10,32,32,32,32,99,109,109,95,114,111,119,40,99,109,109,95,99,111,110,46,121,41,91,99,109,109,95,99,111,110,46,120,93,61,40,99,109,109,95,99,111,110,46,102,108,97,103,115,60,60,56,41,124,99,104,59,10,32,32,32,32,105,102,32,40,43,43,99,109,109,95,99,111,110,46,120,61,61,99,109,109,95,99,111,110,46,99,111,108,115,41,32,123,32,99,109,109,95,99,111,110,46,120,61,48,59,32,43,43,99,109,109,95,99,111,110,46,121,59,32,125,10,32,32,32,32,99,109,109,95,102,111,108,108,111,119,40,41,59,10,125,10,115,116,97,116,105,99,32,99,111,110,115,116,32,119,111,114,100,32,99,109,109,95,99,112,56,54,54,91,49,50,56,93,61,123,10,32,32,32,32,48,120,48,52,49,48,44,48,120,48,52,49,49,44,48,120,48,52,49,50,44,48,120,48,52,49,51,44,48,120,48,52,49,52,44,48,120,48,52,49,53,44,48,120,48,52,49,54,44,48,120,48,52,49,55,44,10,32,32,32,32,48,120,48,52,49,56,44,48,120,48,52,49,57,44,48,120,48,52,49,97,44,48,120,48,52,49,98,44,48,120,48,52,49,99,44,48,120,48,52,49,100,44,48,120,48,52,49,101,44,48,120,48,52,49,102,44,10,32,32,32,32,48,120,48,52,50,48,44,48,120,48,52,50,49,44,48,120,48,52,50,50,44,48,120,48,52,50,51,44,48,120,48,52,50,52,44,48,120,48,52,50,53,44,48,120,48,52,50,54,44,48,120,48,52,50,55,44,10,32,32,32,32,48,120,48,52,50,56,44,48,120,48,52,50,57,44,48,120,48,52,50,97,44,48,120,48,52,50,98,44,48,120,48,52,50,99,44,48,120,48,52,50,100,44,48,120,48,52,50,101,44,48,120,48,52,50,102,44,10,32,32,32,32,48,120,48,52,51,48,44,48,120,48,52,51,49,44,48,120,48,52,51,50,44,48,120,48,52,51,51,44,48,120,48,52,51,52,44,48,120,48,52,51,53,44,48,120,48,52,51,54,44,48,120,48,52,51,55,44,10,32,32,32,32,48,120,48,52,51,56,44,48,120,48,52,51,57,44,48,120,48,52,51,97,44,48,120,48,52,51,98,44,48,120,48,52,51,99,44,48,120,48,52,51,100,44,48,120,48,52,51,101,44,48,120,48,52,51,102,44,10,32,32,32,32,48,120,50,53,57,49,44,48,120,50,53,57,50,44,48,120,50,53,57,51,44,48,120,50,53,48,50,44,48,120,50,53,50,52,44,48,120,50,53,54,49,44,48,120,50,53,54,50,44,48,120,50,53,53,54,44,10,32,32,32,32,48,120,50,53,53,53,44,48,120,50,53,54,51,44,48,120,50,53,53,49,44,48,120,50,53,53,55,44,48,120,50,53,53,100,44,48,120,50,53,53,99,44,48,120,50,53,53,98,44,48,120,50,53,49,48,44,10,32,32,32,32,48,120,50,53,49,52,44,48,120,50,53,51,52,44,48,120,50,53,50,99,44,48,120,50,53,49,99,44,48,120,50,53,48,48,44,48,120,50,53,51,99,44,48,120,50,53,53,101,44,48,120,50,53,53,102,44,10,32,32,32,32,48,120,50,53,53,97,44,48,120,50,53,53,52,44,48,120,50,53,54,57,44,48,120,50,53,54,54,44,48,120,50,53,54,48,44,48,120,50,53,53,48,44,48,120,50,53,54,99,44,48,120,50,53,54,55,44,10,32,32,32,32,48,120,50,53,54,56,44,48,120,50,53,54,52,44,48,120,50,53,54,53,44,48,120,50,53,53,57,44,48,120,50,53,53,56,44,48,120,50,53,53,50,44,48,120,50,53,53,51,44,48,120,50,53,54,98,44,10,32,32,32,32,48,120,50,53,54,97,44,48,120,50,53,49,56,44,48,120,50,53,48,99,44,48,120,50,53,56,56,44,48,120,50,53,56,52,44,48,120,50,53,56,99,44,48,120,50,53,57,48,44,48,120,50,53,56,48,44,10,32,32,32,32,48,120,48,52,52,48,44,48,120,48,52,52,49,44,48,120,48,52,52,50,44,48,120,48,52,52,51,44,48,120,48,52,52,52,44,48,120,48,52,52,53,44,48,120,48,52,52,54,44,48,120,48,52,52,55,44,10,32,32,32,32,48,120,48,52,52,56,44,48,120,48,52,52,57,44,48,120,48,52,52,97,44,48,120,48,52,52,98,44,48,120,48,52,52,99,44,48,120,48,52,52,100,44,48,120,48,52,52,101,44,48,120,48,52,52,102,44,10,32,32,32,32,48,120,48,52,48,49,44,48,120,48,52,53,49,44,48,120,48,52,48,52,44,48,120,48,52,53,52,44,48,120,48,52,48,55,44,48,120,48,52,53,55,44,48,120,48,52,48,101,44,48,120,48,52,53,101,44,10,32,32,32,32,48,120,48,48,98,48,44,48,120,50,50,49,57,44,48,120,48,48,98,55,44,48,120,50,50,49,97,44,48,120,50,49,49,54,44,48,120,48,48,97,52,44,48,120,50,53,97,48,44,48,120,48,48,97,48,44,10,125,59,10,115,116,97,116,105,99,32,118,111,105,100,32,99,111,110,95,119,114,105,116,101,95,115,116,114,105,110,103,40,99,111,110,115,116,32,99,104,97,114,32,42,116,101,120,116,44,100,119,111,114,100,32,110,41,32,123,10,32,32,32,32,100,119,111,114,100,32,105,59,10,32,32,32,32,105,102,32,40,33,116,101,120,116,41,32,114,101,116,117,114,110,59,10,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,97,116,116,97,99,104,101,100,41,32,123,10,32,32,32,32,32,32,32,32,99,104,97,114,32,111,117,116,112,117,116,91,50,53,54,93,59,10,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,117,115,101,100,61,48,59,10,32,32,32,32,32,32,32,32,102,111,114,32,40,105,61,48,59,105,60,110,59,43,43,105,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,98,121,116,101,32,99,104,61,116,101,120,116,91,105,93,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,104,60,49,50,56,41,32,111,117,116,112,117,116,91,117,115,101,100,43,43,93,61,99,104,59,10,32,32,32,32,32,32,32,32,32,32,32,32,101,108,115,101,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,99,112,61,99,109,109,95,99,112,56,54,54,91,99,104,45,49,50,56,93,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,112,62,61,50,48,52,56,41,32,111,117,116,112,117,116,91,117,115,101,100,43,43,93,61,50,50,52,124,40,99,112,62,62,49,50,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,111,117,116,112,117,116,91,117,115,101,100,43,43,93,61,40,99,112,62,61,50,48,52,56,63,49,50,56,58,49,57,50,41,124,40,40,99,112,62,62,54,41,38,54,51,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,111,117,116,112,117,116,91,117,115,101,100,43,43,93,61,49,50,56,124,40,99,112,38,54,51,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,117,115,101,100,62,115,105,122,101,111,102,40,111,117,116,112,117,116,41,45,51,41,32,123,32,99,109,109,95,115,101,110,100,40,111,117,116,112,117,116,44,117,115,101,100,41,59,32,117,115,101,100,61,48,59,32,125,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,32,40,117,115,101,100,41,32,99,109,109,95,115,101,110,100,40,111,117,116,112,117,116,44,117,115,101,100,41,59,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,59,10,32,32,32,32,125,10,32,32,32,32,105,102,32,40,33,99,109,109,95,99,111,110,46,99,101,108,108,115,41,32,114,101,116,117,114,110,59,10,32,32,32,32,102,111,114,32,40,105,61,48,59,105,60,110,59,43,43,105,41,32,123,10,32,32,32,32,32,32,32,32,98,121,116,101,32,99,104,61,116,101,120,116,91,105,93,59,10,32,32,32,32,32,32,32,32,105,102,32,40,33,40,99,109,109,95,99,111,110,46,102,108,97,103,115,38,67,79,78,95,73,71,78,79,82,69,95,83,80,69,67,73,65,76,83,41,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,104,61,61,49,51,32,124,124,32,99,104,61,61,49,48,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,109,109,95,99,111,110,46,120,61,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,104,61,61,49,48,41,32,43,43,99,109,109,95,99,111,110,46,121,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,109,109,95,102,111,108,108,111,119,40,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,111,110,116,105,110,117,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,104,61,61,56,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,120,41,32,45,45,99,109,109,95,99,111,110,46,120,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,101,108,115,101,32,105,102,32,40,99,109,109,95,99,111,110,46,121,41,32,123,32,45,45,99,109,109,95,99,111,110,46,121,59,32,99,109,109,95,99,111,110,46,120,61,99,109,109,95,99,111,110,46,99,111,108,115,45,49,59,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,109,109,95,114,111,119,40,99,109,109,95,99,111,110,46,121,41,91,99,109,109,95,99,111,110,46,120,93,61,40,99,109,109,95,99,111,110,46,102,108,97,103,115,60,60,56,41,124,51,50,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,109,109,95,102,111,108,108,111,119,40,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,111,110,116,105,110,117,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,104,61,61,57,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,110,116,32,99,111,117,110,116,61,56,45,40,99,109,109,95,99,111,110,46,120,38,55,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,119,104,105,108,101,32,40,99,111,117,110,116,45,45,41,32,99,109,109,95,99,111,110,95,112,117,116,40,39,32,39,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,111,110,116,105,110,117,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,99,109,109,95,99,111,110,95,112,117,116,40,99,104,41,59,10,32,32,32,32,125,10,32,32,32,32,99,109,109,95,99,111,110,95,112,97,105,110,116,40,41,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,111,110,95,119,114,105,116,101,95,97,115,99,105,105,122,40,99,111,110,115,116,32,99,104,97,114,32,42,116,101,120,116,41,32,123,10,32,32,32,32,105,102,32,40,116,101,120,116,41,32,99,111,110,95,119,114,105,116,101,95,115,116,114,105,110,103,40,116,101,120,116,44,115,116,114,108,101,110,40,116,101,120,116,41,41,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,111,110,95,101,120,105,116,40,105,110,116,32,99,108,111,115,101,95,110,111,119,41,32,123,10,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,97,116,116,97,99,104,101,100,41,32,123,32,99,109,109,95,115,101,110,100,40,34,92,48,51,51,91,48,109,34,44,52,41,59,32,114,101,116,117,114,110,59,32,125,10,32,32,32,32,105,102,32,40,33,99,108,111,115,101,95,110,111,119,32,38,38,32,99,109,109,95,99,111,110,46,99,101,108,108,115,41,32,123,10,32,32,32,32,32,32,32,32,83,101,116,69,118,101,110,116,77,97,115,107,40,69,86,77,95,82,69,68,82,65,87,124,69,86,77,95,75,69,89,124,69,86,77,95,66,85,84,84,79,78,41,59,10,32,32,32,32,32,32,32,32,102,111,114,32,40,59,59,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,110,116,32,101,118,101,110,116,61,87,97,105,116,69,118,101,110,116,40,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,101,118,101,110,116,61,61,101,118,66,117,116,116,111,110,32,38,38,32,71,101,116,66,117,116,116,111,110,73,68,40,41,61,61,49,41,32,98,114,101,97,107,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,101,118,101,110,116,61,61,101,118,82,101,68,114,97,119,41,32,99,109,109,95,99,111,110,95,112,97,105,110,116,40,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,101,118,101,110,116,61,61,101,118,75,101,121,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,110,116,32,99,111,100,101,61,71,101,116,75,101,121,83,99,97,110,99,111,100,101,40,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,111,100,101,61,61,83,67,65,78,95,67,79,68,69,95,69,83,67,32,124,124,32,99,111,100,101,61,61,83,67,65,78,95,67,79,68,69,95,69,78,84,69,82,41,32,98,114,101,97,107,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,125,10,32,32,32,32,102,114,101,101,40,99,109,109,95,99,111,110,46,99,101,108,108,115,41,59,10,32,32,32,32,99,109,109,95,99,111,110,46,99,101,108,108,115,61,48,59,10,125,10,10,115,116,97,116,105,99,32,99,104,97,114,32,112,97,114,97,109,91,52,48,57,54,93,59,10,35,100,101,102,105,110,101,32,73,95,80,97,114,97,109,32,40,40,97,100,100,114,41,112,97,114,97,109,41,10,115,116,97,116,105,99,32,118,111,105,100,32,99,109,109,95,97,114,103,115,40,105,110,116,32,97,114,103,99,44,99,104,97,114,32,42,42,97,114,103,118,41,32,123,10,32,32,32,32,117,110,115,105,103,110,101,100,32,110,61,48,59,10,32,32,32,32,105,110,116,32,105,59,10,32,32,32,32,102,111,114,32,40,105,61,49,59,105,60,97,114,103,99,32,38,38,32,110,60,115,105,122,101,111,102,40,112,97,114,97,109,41,45,49,59,105,43,43,41,32,123,10,32,32,32,32,32,32,32,32,99,111,110,115,116,32,99,104,97,114,32,42,112,61,97,114,103,118,91,105,93,59,10,32,32,32,32,32,32,32,32,105,102,32,40,105,62,49,41,32,112,97,114,97,109,91,110,43,43,93,61,39,32,39,59,10,32,32,32,32,32,32,32,32,119,104,105,108,101,32,40,42,112,32,38,38,32,110,60,115,105,122,101,111,102,40,112,97,114,97,109,41,45,49,41,32,112,97,114,97,109,91,110,43,43,93,61,42,112,43,43,59,10,32,32,32,32,125,10,32,32,32,32,112,97,114,97,109,91,110,93,61,48,59,10,32,32,32,32,115,99,95,103,101,116,40,41,59,10,125,10,10,47,42,32,105,111,46,100,105,114,32,107,101,101,112,115,32,116,104,101,32,111,114,105,103,105,110,97,108,32,104,101,97,100,101,114,32,97,110,100,32,51,48,52,45,98,121,116,101,32,67,80,56,54,54,32,114,101,99,111,114,100,115,46,32,42,47,10,101,110,117,109,32,123,32,68,73,82,95,65,76,76,44,32,68,73,82,95,78,79,82,79,79,84,44,32,68,73,82,95,79,78,76,89,82,69,65,76,32,125,59,10,115,116,97,116,105,99,32,98,121,116,101,32,42,99,109,109,95,100,105,114,95,98,117,102,102,101,114,59,10,115,116,97,116,105,99,32,105,110,116,32,99,109,109,95,100,105,114,95,99,111,117,110,116,59,10,115,116,97,116,105,99,32,99,111,110,115,116,32,99,104,97,114,32,42,99,109,109,95,100,105,114,95,112,111,115,105,116,105,111,110,40,117,110,115,105,103,110,101,100,32,105,41,32,123,10,32,32,32,32,114,101,116,117,114,110,32,105,60,40,117,110,115,105,103,110,101,100,41,99,109,109,95,100,105,114,95,99,111,117,110,116,32,63,32,40,99,104,97,114,32,42,41,99,109,109,95,100,105,114,95,98,117,102,102,101,114,43,55,50,43,51,48,52,42,105,32,58,32,78,85,76,76,59,10,125,10,115,116,97,116,105,99,32,97,100,100,114,32,99,109,109,95,100,105,114,95,108,111,97,100,40,99,111,110,115,116,32,99,104,97,114,32,42,110,97,109,101,44,105,110,116,32,102,108,97,103,115,41,32,123,10,32,32,32,32,99,104,97,114,32,112,97,116,104,91,52,48,57,54,93,59,10,32,32,32,32,105,102,40,33,110,97,109,101,32,124,124,32,40,42,110,97,109,101,33,61,39,47,39,32,38,38,32,33,40,110,97,109,101,91,48,93,61,61,39,46,39,32,38,38,32,110,97,109,101,91,49,93,61,61,39,47,39,41,41,41,32,123,10,32,32,32,32,32,32,32,32,108,111,110,103,32,110,61,67,77,77,95,67,65,76,76,40,49,48,44,51,49,44,112,97,116,104,44,115,105,122,101,111,102,40,112,97,116,104,41,44,48,41,46,118,97,108,117,101,59,10,32,32,32,32,32,32,32,32,105,102,40,110,60,49,32,124,124,32,110,62,61,115,105,122,101,111,102,40,112,97,116,104,41,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,32,32,32,32,119,104,105,108,101,40,110,32,38,38,32,112,97,116,104,91,110,45,49,93,33,61,39,47,39,41,32,110,45,45,59,10,32,32,32,32,32,32,32,32,105,102,40,33,110,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,32,32,32,32,105,102,40,110,97,109,101,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,40,33,42,110,97,109,101,32,124,124,32,115,116,114,108,101,110,40,110,97,109,101,41,62,61,115,105,122,101,111,102,40,112,97,116,104,41,45,110,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,109,101,109,99,112,121,40,112,97,116,104,43,110,44,110,97,109,101,44,115,116,114,108,101,110,40,110,97,109,101,41,43,49,41,59,10,32,32,32,32,32,32,32,32,125,32,101,108,115,101,32,112,97,116,104,91,110,62,49,63,110,45,49,58,110,93,61,48,59,10,32,32,32,32,32,32,32,32,110,97,109,101,61,112,97,116,104,59,10,32,32,32,32,125,10,32,32,32,32,100,119,111,114,100,32,104,101,97,100,101,114,91,56,93,59,10,32,32,32,32,99,111,110,115,116,32,113,119,111,114,100,32,102,111,114,109,97,116,61,49,85,76,60,60,51,50,59,10,32,32,32,32,105,102,40,67,77,77,95,67,65,76,76,40,49,49,44,52,49,44,110,97,109,101,44,104,101,97,100,101,114,44,102,111,114,109,97,116,41,46,118,97,108,117,101,60,48,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,117,110,115,105,103,110,101,100,32,116,111,116,97,108,61,104,101,97,100,101,114,91,50,93,59,10,32,32,32,32,105,102,40,116,111,116,97,108,62,40,51,50,42,49,48,50,52,42,49,48,50,52,45,51,50,41,47,51,48,52,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,98,121,116,101,32,42,100,97,116,97,61,109,97,108,108,111,99,40,51,50,43,51,48,52,42,116,111,116,97,108,41,59,10,32,32,32,32,105,102,40,33,100,97,116,97,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,100,119,111,114,100,32,42,105,110,102,111,61,40,100,119,111,114,100,32,42,41,100,97,116,97,59,10,32,32,32,32,105,102,40,67,77,77,95,67,65,76,76,40,49,49,44,52,49,44,110,97,109,101,44,100,97,116,97,44,102,111,114,109,97,116,124,116,111,116,97,108,41,46,118,97,108,117,101,60,48,32,124,124,32,105,110,102,111,91,49,93,62,116,111,116,97,108,32,124,124,32,105,110,102,111,91,50,93,33,61,105,110,102,111,91,49,93,41,32,123,10,32,32,32,32,32,32,32,32,102,114,101,101,40,100,97,116,97,41,59,10,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,125,10,32,32,32,32,117,110,115,105,103,110,101,100,32,111,117,116,61,48,59,10,32,32,32,32,102,111,114,40,117,110,115,105,103,110,101,100,32,105,61,48,59,105,60,105,110,102,111,91,49,93,59,105,43,43,41,32,123,10,32,32,32,32,32,32,32,32,98,121,116,101,32,42,101,110,116,114,121,61,100,97,116,97,43,51,50,43,105,42,51,48,52,59,10,32,32,32,32,32,32,32,32,99,111,110,115,116,32,99,104,97,114,32,42,108,101,97,102,61,40,99,104,97,114,32,42,41,101,110,116,114,121,43,52,48,59,10,32,32,32,32,32,32,32,32,105,102,40,102,108,97,103,115,33,61,68,73,82,95,65,76,76,32,38,38,32,33,115,116,114,99,109,112,40,108,101,97,102,44,34,46,34,41,41,32,99,111,110,116,105,110,117,101,59,10,32,32,32,32,32,32,32,32,105,102,40,102,108,97,103,115,61,61,68,73,82,95,79,78,76,89,82,69,65,76,32,38,38,32,33,115,116,114,99,109,112,40,108,101,97,102,44,34,46,46,34,41,41,32,99,111,110,116,105,110,117,101,59,10,32,32,32,32,32,32,32,32,105,102,40,105,33,61,111,117,116,41,32,109,101,109,99,112,121,40,100,97,116,97,43,51,50,43,111,117,116,42,51,48,52,44,101,110,116,114,121,44,51,48,52,41,59,10,32,32,32,32,32,32,32,32,111,117,116,43,43,59,10,32,32,32,32,125,10,32,32,32,32,105,110,102,111,91,49,93,61,105,110,102,111,91,50,93,61,111,117,116,59,10,32,32,32,32,102,114,101,101,40,99,109,109,95,100,105,114,95,98,117,102,102,101,114,41,59,10,32,32,32,32,99,109,109,95,100,105,114,95,98,117,102,102,101,114,61,100,97,116,97,59,10,32,32,32,32,99,109,109,95,100,105,114,95,99,111,117,110,116,61,111,117,116,59,10,32,32,32,32,114,101,116,117,114,110,32,40,97,100,100,114,41,100,97,116,97,59,10,125,10,10,115,116,97,116,105,99,32,97,100,100,114,32,105,111,95,114,101,97,100,95,112,97,116,104,40,99,111,110,115,116,32,99,104,97,114,32,42,110,97,109,101,41,32,123,10,32,32,32,32,105,102,32,40,33,110,97,109,101,32,124,124,32,33,42,110,97,109,101,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,67,109,109,82,101,115,117,108,116,32,102,105,108,101,61,67,77,77,95,67,65,76,76,40,49,48,44,53,49,44,110,97,109,101,44,48,44,48,41,59,10,32,32,32,32,105,102,32,40,102,105,108,101,46,118,97,108,117,101,60,61,48,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,47,42,32,87,104,111,108,101,45,102,105,108,101,32,108,111,97,100,32,99,97,110,32,114,101,116,117,114,110,32,101,120,97,99,116,108,121,32,97,32,112,97,103,101,46,32,82,101,115,101,114,118,101,32,97,32,115,101,112,97,114,97,116,101,32,98,121,116,101,10,32,32,32,32,32,32,32,102,111,114,32,67,45,45,32,116,101,120,116,32,112,97,114,115,105,110,103,32,119,105,116,104,111,117,116,32,116,111,117,99,104,105,110,103,32,97,110,121,32,97,100,106,97,99,101,110,116,32,117,115,101,114,32,109,97,112,112,105,110,103,46,32,42,47,10,32,32,32,32,105,102,32,40,102,105,108,101,46,101,120,116,114,97,60,48,32,124,124,32,102,105,108,101,46,101,120,116,114,97,62,48,120,102,102,102,102,102,102,102,102,117,41,32,123,32,102,114,101,101,40,40,118,111,105,100,32,42,41,102,105,108,101,46,118,97,108,117,101,41,59,32,114,101,116,117,114,110,32,48,59,32,125,10,32,32,32,32,99,104,97,114,32,42,100,97,116,97,61,114,101,97,108,108,111,99,40,40,118,111,105,100,32,42,41,102,105,108,101,46,118,97,108,117,101,44,102,105,108,101,46,101,120,116,114,97,43,49,41,59,10,32,32,32,32,105,102,32,40,33,100,97,116,97,41,32,123,32,102,114,101,101,40,40,118,111,105,100,32,42,41,102,105,108,101,46,118,97,108,117,101,41,59,32,114,101,116,117,114,110,32,48,59,32,125,10,32,32,32,32,100,97,116,97,91,102,105,108,101,46,101,120,116,114,97,93,61,48,59,10,32,32,32,32,114,101,116,117,114,110,32,40,97,100,100,114,41,100,97,116,97,59,10,125,10,115,116,97,116,105,99,32,108,111,110,103,32,105,111,95,114,117,110,40,99,111,110,115,116,32,99,104,97,114,32,42,110,97,109,101,44,99,111,110,115,116,32,99,104,97,114,32,42,97,114,103,115,41,32,123,10,32,32,32,32,105,102,32,40,33,110,97,109,101,32,124,124,32,33,42,110,97,109,101,41,32,114,101,116,117,114,110,32,45,49,59,10,32,32,32,32,114,101,116,117,114,110,32,67,77,77,95,67,65,76,76,40,49,48,44,50,54,44,110,97,109,101,44,97,114,103,115,44,48,41,46,118,97,108,117,101,59,10,125,10,47,42,32,108,105,98,47,102,115,46,104,32,112,97,115,115,101,115,32,98,121,116,101,32,97,100,100,114,101,115,115,101,115,32,97,110,100,32,117,115,101,115,32,82,57,32,102,111,114,32,116,104,101,32,102,105,108,101,32,111,102,102,115,101,116,46,32,42,47,10,35,100,101,102,105,110,101,32,67,114,101,97,116,101,68,105,114,40,112,97,116,104,41,32,99,109,109,95,99,97,108,108,40,49,49,44,49,44,112,97,116,104,44,48,44,48,41,10,35,100,101,102,105,110,101,32,68,101,108,101,116,101,70,105,108,101,40,112,97,116,104,41,32,99,109,109,95,99,97,108,108,40,49,49,44,50,44,112,97,116,104,44,48,44,48,41,10,35,100,101,102,105,110,101,32,67,114,101,97,116,101,70,105,108,101,40,110,44,112,44,112,97,116,104,41,32,99,109,109,95,99,97,108,108,40,49,49,44,51,54,44,112,97,116,104,44,112,44,110,41,10,35,100,101,102,105,110,101,32,82,101,97,100,70,105,108,101,40,111,102,102,44,110,44,112,44,112,97,116,104,41,32,40,107,54,52,95,99,97,108,108,54,40,49,49,44,51,49,44,40,108,111,110,103,41,40,112,97,116,104,41,44,40,108,111,110,103,41,40,112,41,44,110,44,48,44,111,102,102,41,46,118,97,108,117,101,41,10,35,100,101,102,105,110,101,32,87,114,105,116,101,70,105,108,101,40,111,102,102,44,110,44,112,44,112,97,116,104,41,32,40,107,54,52,95,99,97,108,108,54,40,49,49,44,49,56,44,40,108,111,110,103,41,40,112,97,116,104,41,44,40,108,111,110,103,41,40,112,41,44,110,44,48,44,111,102,102,41,46,118,97,108,117,101,41,10,35,100,101,102,105,110,101,32,82,101,97,100,68,105,114,40,110,44,112,44,112,97,116,104,41,32,99,109,109,95,99,97,108,108,40,49,49,44,52,49,44,112,97,116,104,44,112,44,110,41,10,35,100,101,102,105,110,101,32,71,101,116,70,105,108,101,73,110,102,111,40,112,97,116,104,44,112,41,32,99,109,109,95,99,97,108,108,40,49,49,44,51,52,44,112,97,116,104,44,112,44,52,48,41,10,35,100,101,102,105,110,101,32,82,117,110,80,114,111,103,114,97,109,40,112,97,116,104,44,97,114,103,115,41,32,105,111,95,114,117,110,40,40,99,111,110,115,116,32,99,104,97,114,32,42,41,40,112,97,116,104,41,44,40,99,111,110,115,116,32,99,104,97,114,32,42,41,40,97,114,103,115,41,41,10,35,100,101,102,105,110,101,32,110,111,116,105,102,121,40,97,114,103,115,41,32,82,117,110,80,114,111,103,114,97,109,40,34,47,83,89,83,47,64,78,79,84,73,70,89,34,44,97,114,103,115,41,10,115,116,97,116,105,99,32,108,111,110,103,32,87,97,105,116,80,114,111,99,101,115,115,40,108,111,110,103,32,112,105,100,41,32,123,10,32,32,32,32,67,109,109,82,101,115,117,108,116,32,114,61,67,77,77,95,67,65,76,76,40,49,48,44,49,49,44,112,105,100,44,48,44,48,41,59,10,32,32,32,32,114,101,116,117,114,110,32,114,46,118,97,108,117,101,63,114,46,118,97,108,117,101,58,114,46,101,120,116,114,97,59,10,125,10,115,116,97,116,105,99,32,98,111,111,108,32,102,105,108,101,95,101,120,105,115,116,115,40,99,111,110,115,116,32,99,104,97,114,32,42,112,97,116,104,41,32,123,10,32,32,32,32,100,119,111,114,100,32,105,110,102,111,91,49,48,93,59,10,32,32,32,32,114,101,116,117,114,110,32,71,101,116,70,105,108,101,73,110,102,111,40,112,97,116,104,44,105,110,102,111,41,61,61,48,59,10,125,10,115,116,97,116,105,99,32,98,111,111,108,32,100,105,114,95,101,120,105,115,116,115,40,99,111,110,115,116,32,99,104,97,114,32,42,112,97,116,104,41,32,123,10,32,32,32,32,100,119,111,114,100,32,104,101,97,100,101,114,91,56,93,59,10,32,32,32,32,114,101,116,117,114,110,32,82,101,97,100,68,105,114,40,48,44,104,101,97,100,101,114,44,112,97,116,104,41,61,61,48,59,10,125,10,115,116,97,116,105,99,32,105,110,116,32,99,109,109,95,115,116,114,110,99,109,112,40,99,111,110,115,116,32,98,121,116,101,32,42,97,44,99,111,110,115,116,32,98,121,116,101,32,42,98,44,113,119,111,114,100,32,110,41,32,123,10,32,32,32,32,102,111,114,40,113,119,111,114,100,32,105,61,48,59,105,60,110,59,105,43,43,41,32,123,10,32,32,32,32,32,32,32,32,105,102,40,97,91,105,93,33,61,98,91,105,93,41,32,114,101,116,117,114,110,32,40,105,110,116,41,97,91,105,93,45,98,91,105,93,59,10,32,32,32,32,32,32,32,32,105,102,40,33,97,91,105,93,41,32,98,114,101,97,107,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,48,59,10,125,10,35,100,101,102,105,110,101,32,115,116,114,110,99,109,112,40,97,44,98,44,110,41,32,99,109,109,95,115,116,114,110,99,109,112,40,40,99,111,110,115,116,32,98,121,116,101,32,42,41,40,97,41,44,40,99,111,110,115,116,32,98,121,116,101,32,42,41,40,98,41,44,110,41,10,115,116,97,116,105,99,32,118,111,105,100,32,100,101,98,117,103,108,110,40,99,111,110,115,116,32,99,104,97,114,32,42,116,101,120,116,41,32,123,10,32,32,32,32,105,102,32,40,33,116,101,120,116,41,32,116,101,120,116,61,34,48,34,59,10,32,32,32,32,119,104,105,108,101,32,40,42,116,101,120,116,41,32,123,10,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,110,61,48,59,10,32,32,32,32,32,32,32,32,119,104,105,108,101,32,40,110,60,49,48,50,52,32,38,38,32,116,101,120,116,91,110,93,41,32,43,43,110,59,10,32,32,32,32,32,32,32,32,108,111,110,103,32,119,114,111,116,101,61,67,77,77,95,83,89,83,84,69,77,40,51,57,44,116,101,120,116,44,110,44,48,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,119,114,111,116,101,60,61,48,32,124,124,32,119,114,111,116,101,62,110,41,32,98,114,101,97,107,59,10,32,32,32,32,32,32,32,32,116,101,120,116,43,61,119,114,111,116,101,59,10,32,32,32,32,125,10,32,32,32,32,67,77,77,95,83,89,83,84,69,77,40,51,57,44,34,92,110,34,44,49,44,48,41,59,10,125,10,10,115,116,97,116,105,99,32,118,111,105,100,32,119,105,110,100,111,119,95,99,114,101,97,116,101,40,119,105,110,100,111,119,32,42,119,41,32,123,10,32,32,32,32,105,102,32,40,33,119,45,62,99,97,112,116,105,111,110,41,32,119,45,62,99,97,112,116,105,111,110,61,34,87,105,110,100,111,119,34,59,10,32,32,32,32,105,102,32,40,33,119,45,62,119,105,100,116,104,41,32,119,45,62,119,105,100,116,104,61,51,53,48,59,10,32,32,32,32,105,102,32,40,33,119,45,62,104,101,105,103,104,116,41,32,119,45,62,104,101,105,103,104,116,61,51,48,48,59,10,32,32,32,32,105,102,32,40,33,119,45,62,116,121,112,101,41,32,119,45,62,116,121,112,101,61,87,73,78,68,79,87,95,78,79,82,77,65,76,59,10,32,32,32,32,105,102,32,40,33,119,45,62,98,97,99,107,103,114,111,117,110,100,41,32,119,45,62,98,97,99,107,103,114,111,117,110,100,61,48,120,100,101,100,55,99,101,59,10,32,32,32,32,102,111,114,32,40,59,59,41,32,123,10,32,32,32,32,32,32,32,32,105,110,116,32,101,118,101,110,116,61,87,97,105,116,69,118,101,110,116,40,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,101,118,101,110,116,61,61,101,118,66,117,116,116,111,110,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,119,111,114,100,32,105,100,61,71,101,116,66,117,116,116,111,110,73,68,40,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,119,45,62,111,110,98,117,116,116,111,110,41,32,119,45,62,111,110,98,117,116,116,111,110,40,105,100,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,105,100,61,61,49,41,32,69,120,105,116,80,114,111,99,101,115,115,40,41,59,10,32,32,32,32,32,32,32,32,125,32,101,108,115,101,32,105,102,32,40,101,118,101,110,116,61,61,101,118,75,101,121,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,71,101,116,75,101,121,115,40,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,119,45,62,111,110,107,101,121,41,32,119,45,62,111,110,107,101,121,40,107,101,121,95,115,99,97,110,99,111,100,101,41,59,10,32,32,32,32,32,32,32,32,125,32,101,108,115,101,32,105,102,32,40,101,118,101,110,116,61,61,101,118,82,101,68,114,97,119,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,68,101,102,105,110,101,65,110,100,68,114,97,119,87,105,110,100,111,119,40,119,45,62,108,101,102,116,44,119,45,62,116,111,112,44,119,45,62,119,105,100,116,104,44,119,45,62,104,101,105,103,104,116,44,119,45,62,116,121,112,101,44,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,119,45,62,98,97,99,107,103,114,111,117,110,100,44,119,45,62,99,97,112,116,105,111,110,44,48,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,71,101,116,80,114,111,99,101,115,115,73,110,102,111,40,38,119,45,62,70,111,114,109,44,83,101,108,102,73,110,102,111,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,119,45,62,111,110,100,114,97,119,41,32,119,45,62,111,110,100,114,97,119,40,41,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,125,10,125,10,10,47,42,32,73,110,116,101,103,101,114,32,99,111,108,108,101,99,116,105,111,110,115,32,103,114,111,119,32,116,104,114,111,117,103,104,32,122,101,114,111,45,102,105,108,108,101,100,32,103,97,112,115,46,32,83,116,114,105,110,103,32,99,111,108,108,101,99,116,105,111,110,115,10,32,32,32,111,119,110,32,101,97,99,104,32,101,110,116,114,121,32,115,111,32,112,111,112,47,100,114,111,112,32,99,97,110,32,114,101,108,101,97,115,101,32,106,117,115,116,32,116,104,101,32,118,97,108,117,101,115,32,98,101,105,110,103,32,114,101,109,111,118,101,100,46,32,42,47,10,115,116,97,116,105,99,32,118,111,105,100,32,42,99,109,109,95,115,116,111,114,97,103,101,40,118,111,105,100,32,42,111,108,100,44,113,119,111,114,100,32,98,121,116,101,115,41,32,123,10,32,32,32,32,118,111,105,100,32,42,100,97,116,97,61,114,101,97,108,108,111,99,40,111,108,100,44,98,121,116,101,115,41,59,10,32,32,32,32,105,102,32,40,33,100,97,116,97,41,32,101,120,105,116,40,49,41,59,10,32,32,32,32,114,101,116,117,114,110,32,100,97,116,97,59,10,125,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,109,109,95,99,97,112,97,99,105,116,121,40,100,119,111,114,100,32,99,117,114,114,101,110,116,44,100,119,111,114,100,32,109,105,110,105,109,117,109,41,32,123,10,32,32,32,32,105,102,32,40,33,99,117,114,114,101,110,116,41,32,99,117,114,114,101,110,116,61,49,54,59,10,32,32,32,32,119,104,105,108,101,32,40,99,117,114,114,101,110,116,60,109,105,110,105,109,117,109,41,32,123,10,32,32,32,32,32,32,32,32,105,102,32,40,99,117,114,114,101,110,116,62,48,120,51,102,102,102,102,102,102,102,117,41,32,101,120,105,116,40,49,41,59,10,32,32,32,32,32,32,32,32,99,117,114,114,101,110,116,42,61,50,59,10,32,32,32,32,125,10,32,32,32,32,114,101,116,117,114,110,32,99,117,114,114,101,110,116,59,10,125,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,123,32,100,119,111,114,100,32,42,105,116,101,109,115,59,32,100,119,111,114,100,32,99,111,117,110,116,44,99,97,112,97,99,105,116,121,59,32,125,32,99,111,108,108,101,99,116,105,111,110,95,105,110,116,59,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,103,101,116,40,99,111,108,108,101,99,116,105,111,110,95,105,110,116,32,42,97,44,100,119,111,114,100,32,112,111,115,41,32,123,10,32,32,32,32,114,101,116,117,114,110,32,112,111,115,60,97,45,62,99,111,117,110,116,32,63,32,97,45,62,105,116,101,109,115,91,112,111,115,93,32,58,32,48,59,10,125,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,103,101,116,95,108,97,115,116,40,99,111,108,108,101,99,116,105,111,110,95,105,110,116,32,42,97,41,32,123,10,32,32,32,32,114,101,116,117,114,110,32,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,103,101,116,40,97,44,97,45,62,99,111,117,110,116,45,49,41,59,10,125,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,115,101,116,40,99,111,108,108,101,99,116,105,111,110,95,105,110,116,32,42,97,44,100,119,111,114,100,32,112,111,115,44,100,119,111,114,100,32,118,97,108,117,101,41,32,123,10,32,32,32,32,105,102,32,40,112,111,115,61,61,48,120,102,102,102,102,102,102,102,102,117,41,32,101,120,105,116,40,49,41,59,10,32,32,32,32,105,102,32,40,112,111,115,62,61,97,45,62,99,97,112,97,99,105,116,121,41,32,123,10,32,32,32,32,32,32,32,32,97,45,62,99,97,112,97,99,105,116,121,61,99,109,109,95,99,97,112,97,99,105,116,121,40,97,45,62,99,97,112,97,99,105,116,121,44,112,111,115,43,49,41,59,10,32,32,32,32,32,32,32,32,97,45,62,105,116,101,109,115,61,99,109,109,95,115,116,111,114,97,103,101,40,97,45,62,105,116,101,109,115,44,97,45,62,99,97,112,97,99,105,116,121,42,115,105,122,101,111,102,40,100,119,111,114,100,41,41,59,10,32,32,32,32,125,10,32,32,32,32,119,104,105,108,101,32,40,97,45,62,99,111,117,110,116,60,61,112,111,115,41,32,97,45,62,105,116,101,109,115,91,97,45,62,99,111,117,110,116,43,43,93,61,48,59,10,32,32,32,32,114,101,116,117,114,110,32,97,45,62,105,116,101,109,115,91,112,111,115,93,61,118,97,108,117,101,59,10,125,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,97,100,100,40,99,111,108,108,101,99,116,105,111,110,95,105,110,116,32,42,97,44,100,119,111,114,100,32,118,41,32,123,10,32,32,32,32,114,101,116,117,114,110,32,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,115,101,116,40,97,44,97,45,62,99,111,117,110,116,44,118,41,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,112,111,112,40,99,111,108,108,101,99,116,105,111,110,95,105,110,116,32,42,97,41,32,123,10,32,32,32,32,105,102,32,40,97,45,62,99,111,117,110,116,41,32,45,45,97,45,62,99,111,117,110,116,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,115,119,97,112,40,99,111,108,108,101,99,116,105,111,110,95,105,110,116,32,42,97,44,100,119,111,114,100,32,105,44,100,119,111,114,100,32,106,41,32,123,10,32,32,32,32,100,119,111,114,100,32,118,61,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,103,101,116,40,97,44,105,41,59,10,32,32,32,32,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,115,101,116,40,97,44,105,44,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,103,101,116,40,97,44,106,41,41,59,10,32,32,32,32,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,115,101,116,40,97,44,106,44,118,41,59,10,125,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,108,101,110,40,99,111,108,108,101,99,116,105,111,110,95,105,110,116,32,42,97,44,100,119,111,114,100,32,105,41,32,123,10,32,32,32,32,114,101,116,117,114,110,32,105,60,97,45,62,99,111,117,110,116,32,38,38,32,105,43,49,60,97,45,62,99,111,117,110,116,32,63,32,97,45,62,105,116,101,109,115,91,105,43,49,93,45,97,45,62,105,116,101,109,115,91,105,93,32,58,32,48,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,111,108,108,101,99,116,105,111,110,95,105,110,116,95,100,114,111,112,40,99,111,108,108,101,99,116,105,111,110,95,105,110,116,32,42,97,41,32,123,10,32,32,32,32,102,114,101,101,40,97,45,62,105,116,101,109,115,41,59,10,32,32,32,32,109,101,109,115,101,116,40,97,44,48,44,115,105,122,101,111,102,40,42,97,41,41,59,10,125,10,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,123,32,99,104,97,114,32,42,42,105,116,101,109,115,59,32,100,119,111,114,100,32,99,111,117,110,116,44,99,97,112,97,99,105,116,121,59,32,125,32,99,111,108,108,101,99,116,105,111,110,59,10,115,116,97,116,105,99,32,99,104,97,114,32,42,99,111,108,108,101,99,116,105,111,110,95,103,101,116,40,99,111,108,108,101,99,116,105,111,110,32,42,97,44,100,119,111,114,100,32,112,111,115,41,32,123,10,32,32,32,32,114,101,116,117,114,110,32,112,111,115,60,97,45,62,99,111,117,110,116,32,63,32,97,45,62,105,116,101,109,115,91,112,111,115,93,32,58,32,78,85,76,76,59,10,125,10,115,116,97,116,105,99,32,99,104,97,114,32,42,99,111,108,108,101,99,116,105,111,110,95,103,101,116,95,108,97,115,116,40,99,111,108,108,101,99,116,105,111,110,32,42,97,41,32,123,10,32,32,32,32,114,101,116,117,114,110,32,99,111,108,108,101,99,116,105,111,110,95,103,101,116,40,97,44,97,45,62,99,111,117,110,116,45,49,41,59,10,125,10,115,116,97,116,105,99,32,99,104,97,114,32,42,99,111,108,108,101,99,116,105,111,110,95,97,100,100,40,99,111,108,108,101,99,116,105,111,110,32,42,97,44,99,111,110,115,116,32,99,104,97,114,32,42,115,41,32,123,10,32,32,32,32,105,102,32,40,33,115,41,32,114,101,116,117,114,110,32,78,85,76,76,59,10,32,32,32,32,105,102,32,40,97,45,62,99,111,117,110,116,61,61,97,45,62,99,97,112,97,99,105,116,121,41,32,123,10,32,32,32,32,32,32,32,32,97,45,62,99,97,112,97,99,105,116,121,61,99,109,109,95,99,97,112,97,99,105,116,121,40,97,45,62,99,97,112,97,99,105,116,121,44,97,45,62,99,111,117,110,116,43,49,41,59,10,32,32,32,32,32,32,32,32,97,45,62,105,116,101,109,115,61,99,109,109,95,115,116,111,114,97,103,101,40,97,45,62,105,116,101,109,115,44,97,45,62,99,97,112,97,99,105,116,121,42,115,105,122,101,111,102,40,99,104,97,114,32,42,41,41,59,10,32,32,32,32,125,10,32,32,32,32,113,119,111,114,100,32,110,61,115,116,114,108,101,110,40,115,41,43,49,59,10,32,32,32,32,99,104,97,114,32,42,99,111,112,121,61,99,109,109,95,115,116,111,114,97,103,101,40,48,44,110,41,59,10,32,32,32,32,109,101,109,99,112,121,40,99,111,112,121,44,115,44,110,41,59,10,32,32,32,32,97,45,62,105,116,101,109,115,91,97,45,62,99,111,117,110,116,43,43,93,61,99,111,112,121,59,10,32,32,32,32,114,101,116,117,114,110,32,99,111,112,121,59,10,125,10,115,116,97,116,105,99,32,105,110,116,32,99,111,108,108,101,99,116,105,111,110,95,103,101,116,95,112,111,115,95,98,121,95,110,97,109,101,40,99,111,108,108,101,99,116,105,111,110,32,42,97,44,99,111,110,115,116,32,99,104,97,114,32,42,110,97,109,101,41,32,123,10,32,32,32,32,100,119,111,114,100,32,105,59,10,32,32,32,32,102,111,114,32,40,105,61,48,59,105,60,97,45,62,99,111,117,110,116,59,105,43,43,41,32,105,102,32,40,33,115,116,114,99,109,112,40,97,45,62,105,116,101,109,115,91,105,93,44,110,97,109,101,41,41,32,114,101,116,117,114,110,32,105,59,10,32,32,32,32,114,101,116,117,114,110,32,45,49,59,10,125,10,115,116,97,116,105,99,32,105,110,116,32,99,111,108,108,101,99,116,105,111,110,95,112,111,112,40,99,111,108,108,101,99,116,105,111,110,32,42,97,41,32,123,10,32,32,32,32,105,102,32,40,33,97,45,62,99,111,117,110,116,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,102,114,101,101,40,97,45,62,105,116,101,109,115,91,45,45,97,45,62,99,111,117,110,116,93,41,59,10,32,32,32,32,114,101,116,117,114,110,32,49,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,111,108,108,101,99,116,105,111,110,95,116,114,117,110,99,97,116,101,40,99,111,108,108,101,99,116,105,111,110,32,42,97,44,100,119,111,114,100,32,110,41,32,123,10,32,32,32,32,119,104,105,108,101,32,40,97,45,62,99,111,117,110,116,62,110,41,32,99,111,108,108,101,99,116,105,111,110,95,112,111,112,40,97,41,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,111,108,108,101,99,116,105,111,110,95,115,119,97,112,40,99,111,108,108,101,99,116,105,111,110,32,42,97,44,100,119,111,114,100,32,105,44,100,119,111,114,100,32,106,41,32,123,10,32,32,32,32,105,102,32,40,105,60,97,45,62,99,111,117,110,116,32,38,38,32,106,60,97,45,62,99,111,117,110,116,41,32,123,10,32,32,32,32,32,32,32,32,99,104,97,114,32,42,115,61,97,45,62,105,116,101,109,115,91,105,93,59,10,32,32,32,32,32,32,32,32,97,45,62,105,116,101,109,115,91,105,93,61,97,45,62,105,116,101,109,115,91,106,93,59,10,32,32,32,32,32,32,32,32,97,45,62,105,116,101,109,115,91,106,93,61,115,59,10,32,32,32,32,125,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,99,111,108,108,101,99,116,105,111,110,95,100,114,111,112,40,99,111,108,108,101,99,116,105,111,110,32,42,97,41,32,123,10,32,32,32,32,99,111,108,108,101,99,116,105,111,110,95,116,114,117,110,99,97,116,101,40,97,44,48,41,59,10,32,32,32,32,102,114,101,101,40,97,45,62,105,116,101,109,115,41,59,10,32,32,32,32,109,101,109,115,101,116,40,97,44,48,44,115,105,122,101,111,102,40,42,97,41,41,59,10,125,10,10,47,42,32,84,104,101,32,97,114,114,97,121,32,97,110,100,32,100,105,99,116,105,111,110,97,114,121,32,104,97,118,101,32,115,101,112,97,114,97,116,101,32,107,101,121,32,100,111,109,97,105,110,115,46,32,65,32,100,105,99,116,105,111,110,97,114,121,32,101,110,116,114,121,10,32,32,32,115,116,111,114,101,115,32,97,32,107,101,121,32,111,102,102,115,101,116,32,115,111,32,103,114,111,119,105,110,103,32,116,104,101,32,115,116,114,105,110,103,32,112,111,111,108,32,110,101,118,101,114,32,105,110,118,97,108,105,100,97,116,101,115,32,105,116,46,10,32,32,32,67,111,112,121,32,107,101,121,115,32,105,109,109,101,100,105,97,116,101,108,121,58,32,105,116,111,97,40,41,32,111,118,101,114,119,114,105,116,101,115,32,105,116,115,32,115,99,114,97,116,99,104,32,97,114,101,97,32,111,110,32,101,97,99,104,32,99,97,108,108,46,32,42,47,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,123,32,100,119,111,114,100,32,104,97,115,104,44,107,101,121,59,32,97,100,100,114,32,118,97,108,117,101,59,32,125,32,67,109,109,83,108,111,116,59,10,116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,123,10,32,32,32,32,67,109,109,83,108,111,116,32,42,115,108,111,116,115,59,10,32,32,32,32,100,119,111,114,100,32,99,97,112,97,99,105,116,121,44,99,111,117,110,116,59,10,32,32,32,32,99,104,97,114,32,42,115,116,114,105,110,103,115,59,10,32,32,32,32,100,119,111,114,100,32,117,115,101,100,44,98,121,116,101,115,59,10,125,32,65,114,114,97,121,44,32,68,105,99,116,105,111,110,97,114,121,59,10,10,115,116,97,116,105,99,32,67,109,109,83,108,111,116,32,42,99,109,109,95,102,105,110,100,40,65,114,114,97,121,32,42,97,44,100,119,111,114,100,32,104,97,115,104,44,100,119,111,114,100,32,107,101,121,44,99,111,110,115,116,32,99,104,97,114,32,42,110,97,109,101,41,32,123,10,32,32,32,32,100,119,111,114,100,32,112,111,115,61,104,97,115,104,38,40,97,45,62,99,97,112,97,99,105,116,121,45,49,41,59,10,32,32,32,32,102,111,114,32,40,59,59,41,32,123,10,32,32,32,32,32,32,32,32,67,109,109,83,108,111,116,32,42,115,61,38,97,45,62,115,108,111,116,115,91,112,111,115,93,59,10,32,32,32,32,32,32,32,32,105,102,32,40,33,115,45,62,104,97,115,104,41,32,114,101,116,117,114,110,32,115,59,10,32,32,32,32,32,32,32,32,105,102,32,40,115,45,62,104,97,115,104,61,61,104,97,115,104,32,38,38,32,40,110,97,109,101,32,63,32,33,115,116,114,99,109,112,40,97,45,62,115,116,114,105,110,103,115,43,115,45,62,107,101,121,44,110,97,109,101,41,32,58,32,115,45,62,107,101,121,61,61,107,101,121,41,41,32,114,101,116,117,114,110,32,115,59,10,32,32,32,32,32,32,32,32,112,111,115,61,40,112,111,115,43,49,41,38,40,97,45,62,99,97,112,97,99,105,116,121,45,49,41,59,10,32,32,32,32,125,10,125,10,115,116,97,116,105,99,32,98,121,116,101,32,65,114,114,97,121,95,105,110,105,116,40,65,114,114,97,121,32,42,97,44,100,119,111,114,100,32,110,41,32,123,10,32,32,32,32,105,102,32,40,97,45,62,99,97,112,97,99,105,116,121,32,38,38,32,110,60,61,97,45,62,99,97,112,97,99,105,116,121,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,100,119,111,114,100,32,111,108,100,61,97,45,62,99,97,112,97,99,105,116,121,44,105,59,10,32,32,32,32,67,109,109,83,108,111,116,32,42,112,114,101,118,61,97,45,62,115,108,111,116,115,59,10,32,32,32,32,97,45,62,99,97,112,97,99,105,116,121,61,99,109,109,95,99,97,112,97,99,105,116,121,40,50,53,54,44,110,41,59,10,32,32,32,32,113,119,111,114,100,32,115,105,122,101,61,97,45,62,99,97,112,97,99,105,116,121,42,115,105,122,101,111,102,40,67,109,109,83,108,111,116,41,59,10,32,32,32,32,97,45,62,115,108,111,116,115,61,99,109,109,95,115,116,111,114,97,103,101,40,48,44,115,105,122,101,41,59,10,32,32,32,32,109,101,109,115,101,116,40,97,45,62,115,108,111,116,115,44,48,44,115,105,122,101,41,59,10,32,32,32,32,102,111,114,32,40,105,61,48,59,105,60,111,108,100,59,43,43,105,41,32,123,10,32,32,32,32,32,32,32,32,67,109,109,83,108,111,116,32,42,115,61,38,112,114,101,118,91,105,93,59,10,32,32,32,32,32,32,32,32,105,102,32,40,115,45,62,104,97,115,104,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,100,119,111,114,100,32,112,111,115,61,115,45,62,104,97,115,104,38,40,97,45,62,99,97,112,97,99,105,116,121,45,49,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,119,104,105,108,101,32,40,97,45,62,115,108,111,116,115,91,112,111,115,93,46,104,97,115,104,41,32,112,111,115,61,40,112,111,115,43,49,41,38,40,97,45,62,99,97,112,97,99,105,116,121,45,49,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,97,45,62,115,108,111,116,115,91,112,111,115,93,61,42,115,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,125,10,32,32,32,32,102,114,101,101,40,112,114,101,118,41,59,10,32,32,32,32,114,101,116,117,114,110,32,50,53,53,59,10,125,10,35,100,101,102,105,110,101,32,68,105,99,116,105,111,110,97,114,121,95,105,110,105,116,32,65,114,114,97,121,95,105,110,105,116,10,115,116,97,116,105,99,32,100,119,111,114,100,32,99,109,109,95,109,97,112,95,104,97,115,104,40,100,119,111,114,100,32,107,101,121,44,99,111,110,115,116,32,99,104,97,114,32,42,110,97,109,101,41,32,123,10,32,32,32,32,100,119,111,114,100,32,104,97,115,104,59,10,32,32,32,32,105,102,32,40,110,97,109,101,41,32,123,10,32,32,32,32,32,32,32,32,104,97,115,104,61,50,49,54,54,49,51,54,50,54,49,117,59,10,32,32,32,32,32,32,32,32,119,104,105,108,101,32,40,42,110,97,109,101,41,32,104,97,115,104,61,40,104,97,115,104,94,40,98,121,116,101,41,42,110,97,109,101,43,43,41,42,49,54,55,55,55,54,49,57,117,59,10,32,32,32,32,125,32,101,108,115,101,32,104,97,115,104,61,107,101,121,42,50,54,53,52,52,51,53,55,54,49,117,59,10,32,32,32,32,114,101,116,117,114,110,32,104,97,115,104,63,104,97,115,104,58,49,59,10,125,10,115,116,97,116,105,99,32,98,121,116,101,32,99,109,109,95,115,116,111,114,101,40,65,114,114,97,121,32,42,97,44,100,119,111,114,100,32,107,101,121,44,99,111,110,115,116,32,99,104,97,114,32,42,110,97,109,101,44,97,100,100,114,32,118,97,108,117,101,41,32,123,10,32,32,32,32,105,102,32,40,97,45,62,99,111,117,110,116,62,61,97,45,62,99,97,112,97,99,105,116,121,47,50,41,32,65,114,114,97,121,95,105,110,105,116,40,97,44,97,45,62,99,97,112,97,99,105,116,121,42,50,41,59,10,32,32,32,32,100,119,111,114,100,32,104,97,115,104,61,99,109,109,95,109,97,112,95,104,97,115,104,40,107,101,121,44,110,97,109,101,41,59,10,32,32,32,32,67,109,109,83,108,111,116,32,42,115,61,99,109,109,95,102,105,110,100,40,97,44,104,97,115,104,44,107,101,121,44,110,97,109,101,41,59,10,32,32,32,32,105,102,32,40,33,115,45,62,104,97,115,104,41,32,123,10,32,32,32,32,32,32,32,32,105,102,32,40,110,97,109,101,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,113,119,111,114,100,32,108,101,110,103,116,104,61,115,116,114,108,101,110,40,110,97,109,101,41,43,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,108,101,110,103,116,104,62,48,120,102,102,102,102,102,102,102,102,117,45,97,45,62,117,115,101,100,41,32,101,120,105,116,40,49,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,97,45,62,117,115,101,100,43,108,101,110,103,116,104,62,97,45,62,98,121,116,101,115,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,97,45,62,98,121,116,101,115,61,99,109,109,95,99,97,112,97,99,105,116,121,40,97,45,62,98,121,116,101,115,44,97,45,62,117,115,101,100,43,108,101,110,103,116,104,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,97,45,62,115,116,114,105,110,103,115,61,99,109,109,95,115,116,111,114,97,103,101,40,97,45,62,115,116,114,105,110,103,115,44,97,45,62,98,121,116,101,115,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,107,101,121,61,97,45,62,117,115,101,100,59,10,32,32,32,32,32,32,32,32,32,32,32,32,109,101,109,99,112,121,40,97,45,62,115,116,114,105,110,103,115,43,107,101,121,44,110,97,109,101,44,108,101,110,103,116,104,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,97,45,62,117,115,101,100,43,61,108,101,110,103,116,104,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,115,45,62,104,97,115,104,61,104,97,115,104,59,10,32,32,32,32,32,32,32,32,115,45,62,107,101,121,61,107,101,121,59,10,32,32,32,32,32,32,32,32,43,43,97,45,62,99,111,117,110,116,59,10,32,32,32,32,125,10,32,32,32,32,115,45,62,118,97,108,117,101,61,118,97,108,117,101,59,10,32,32,32,32,114,101,116,117,114,110,32,50,53,53,59,10,125,10,35,100,101,102,105,110,101,32,65,114,114,97,121,95,115,101,116,40,97,44,107,101,121,44,118,41,32,99,109,109,95,115,116,111,114,101,40,40,97,41,44,40,107,101,121,41,44,78,85,76,76,44,40,100,119,111,114,100,41,40,118,41,41,10,35,100,101,102,105,110,101,32,68,105,99,116,105,111,110,97,114,121,95,115,101,116,40,97,44,107,101,121,44,118,41,32,99,109,109,95,115,116,111,114,101,40,40,97,41,44,48,44,40,99,111,110,115,116,32,99,104,97,114,32,42,41,40,107,101,121,41,44,40,97,100,100,114,41,40,118,41,41,10,115,116,97,116,105,99,32,100,119,111,114,100,32,65,114,114,97,121,95,103,101,116,40,65,114,114,97,121,32,42,97,44,100,119,111,114,100,32,107,101,121,41,32,123,10,32,32,32,32,105,102,32,40,33,97,45,62,99,111,117,110,116,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,114,101,116,117,114,110,32,99,109,109,95,102,105,110,100,40,97,44,99,109,109,95,109,97,112,95,104,97,115,104,40,107,101,121,44,78,85,76,76,41,44,107,101,121,44,78,85,76,76,41,45,62,118,97,108,117,101,59,10,125,10,115,116,97,116,105,99,32,97,100,100,114,32,68,105,99,116,105,111,110,97,114,121,95,103,101,116,40,68,105,99,116,105,111,110,97,114,121,32,42,97,44,99,111,110,115,116,32,99,104,97,114,32,42,110,97,109,101,41,32,123,10,32,32,32,32,105,102,32,40,33,97,45,62,99,111,117,110,116,32,124,124,32,33,110,97,109,101,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,114,101,116,117,114,110,32,99,109,109,95,102,105,110,100,40,97,44,99,109,109,95,109,97,112,95,104,97,115,104,40,48,44,110,97,109,101,41,44,48,44,110,97,109,101,41,45,62,118,97,108,117,101,59,10,125,10,115,116,97,116,105,99,32,118,111,105,100,32,65,114,114,97,121,95,100,114,111,112,40,65,114,114,97,121,32,42,97,41,32,123,10,32,32,32,32,102,114,101,101,40,97,45,62,115,108,111,116,115,41,59,10,32,32,32,32,102,114,101,101,40,97,45,62,115,116,114,105,110,103,115,41,59,10,32,32,32,32,109,101,109,115,101,116,40,97,44,48,44,115,105,122,101,111,102,40,42,97,41,41,59,10,125,10,35,100,101,102,105,110,101,32,68,105,99,116,105,111,110,97,114,121,95,100,114,111,112,32,65,114,114,97,121,95,100,114,111,112,10,10,47,42,32,84,104,101,115,101,32,104,101,108,112,101,114,115,32,97,114,101,32,112,114,111,118,105,100,101,100,32,98,121,32,116,104,101,32,84,105,110,121,67,67,32,114,117,110,116,105,109,101,32,108,105,110,107,101,100,32,105,110,116,111,32,116,104,105,115,32,105,109,97,103,101,46,10,32,32,32,83,121,115,86,32,112,97,115,115,101,115,32,112,114,105,110,116,102,32,105,110,116,101,103,101,114,115,32,97,110,100,32,102,117,108,108,45,119,105,100,116,104,32,97,100,100,114,101,115,115,101,115,32,105,110,32,101,105,103,104,116,45,98,121,116,101,32,115,108,111,116,115,46,32,42,47,10,101,120,116,101,114,110,32,118,111,105,100,32,95,95,118,97,95,115,116,97,114,116,40,118,111,105,100,32,42,44,118,111,105,100,32,42,41,59,10,101,120,116,101,114,110,32,118,111,105,100,32,42,95,95,118,97,95,97,114,103,40,118,111,105,100,32,42,44,105,110,116,44,105,110,116,44,105,110,116,41,59,10,115,116,97,116,105,99,32,118,111,105,100,32,99,111,110,95,112,114,105,110,116,102,40,99,111,110,115,116,32,99,104,97,114,32,42,102,109,116,44,46,46,46,41,32,123,10,32,32,32,32,113,119,111,114,100,32,97,112,91,51,93,59,10,32,32,32,32,95,95,118,97,95,115,116,97,114,116,40,97,112,44,95,95,98,117,105,108,116,105,110,95,102,114,97,109,101,95,97,100,100,114,101,115,115,40,48,41,41,59,10,32,32,32,32,119,104,105,108,101,32,40,102,109,116,32,38,38,32,42,102,109,116,41,32,123,10,32,32,32,32,32,32,32,32,99,111,110,115,116,32,99,104,97,114,32,42,98,101,103,105,110,61,102,109,116,59,10,32,32,32,32,32,32,32,32,119,104,105,108,101,32,40,42,102,109,116,32,38,38,32,42,102,109,116,33,61,39,37,39,41,32,43,43,102,109,116,59,10,32,32,32,32,32,32,32,32,105,102,32,40,102,109,116,33,61,98,101,103,105,110,41,32,99,111,110,95,119,114,105,116,101,95,115,116,114,105,110,103,40,98,101,103,105,110,44,102,109,116,45,98,101,103,105,110,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,33,42,102,109,116,41,32,98,114,101,97,107,59,10,32,32,32,32,32,32,32,32,43,43,102,109,116,59,10,32,32,32,32,32,32,32,32,105,102,32,40,42,102,109,116,61,61,39,37,39,41,32,123,32,43,43,102,109,116,59,32,99,111,110,95,119,114,105,116,101,95,97,115,99,105,105,122,40,34,37,34,41,59,32,99,111,110,116,105,110,117,101,59,32,125,10,32,32,32,32,32,32,32,32,99,104,97,114,32,112,97,100,61,42,102,109,116,61,61,39,48,39,32,63,32,39,48,39,32,58,32,39,32,39,59,10,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,119,105,100,116,104,61,48,59,10,32,32,32,32,32,32,32,32,119,104,105,108,101,32,40,42,102,109,116,62,61,39,48,39,32,38,38,32,42,102,109,116,60,61,39,57,39,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,119,105,100,116,104,60,50,53,54,41,32,119,105,100,116,104,61,119,105,100,116,104,42,49,48,43,42,102,109,116,45,39,48,39,59,10,32,32,32,32,32,32,32,32,32,32,32,32,43,43,102,109,116,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,32,40,119,105,100,116,104,62,50,53,54,41,32,119,105,100,116,104,61,50,53,54,59,10,32,32,32,32,32,32,32,32,105,102,32,40,33,42,102,109,116,41,32,98,114,101,97,107,59,10,32,32,32,32,32,32,32,32,99,104,97,114,32,115,112,101,99,61,42,102,109,116,43,43,44,100,105,103,105,116,115,91,51,52,93,44,42,101,110,100,61,100,105,103,105,116,115,43,115,105,122,101,111,102,40,100,105,103,105,116,115,41,44,42,112,61,101,110,100,59,10,32,32,32,32,32,32,32,32,99,111,110,115,116,32,99,104,97,114,32,42,111,117,116,59,10,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,115,105,122,101,44,110,101,103,97,116,105,118,101,61,48,59,10,32,32,32,32,32,32,32,32,97,100,100,114,32,97,114,103,61,42,40,97,100,100,114,32,42,41,95,95,118,97,95,97,114,103,40,97,112,44,48,44,56,44,56,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,115,112,101,99,61,61,39,115,39,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,111,117,116,61,97,114,103,32,63,32,40,99,111,110,115,116,32,99,104,97,114,32,42,41,97,114,103,32,58,32,34,40,110,117,108,108,41,34,59,10,32,32,32,32,32,32,32,32,32,32,32,32,115,105,122,101,61,115,116,114,108,101,110,40,111,117,116,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,112,97,100,61,39,32,39,59,10,32,32,32,32,32,32,32,32,125,32,101,108,115,101,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,115,112,101,99,61,61,39,99,39,41,32,42,45,45,112,61,97,114,103,59,10,32,32,32,32,32,32,32,32,32,32,32,32,101,108,115,101,32,105,102,32,40,115,112,101,99,61,61,39,105,39,124,124,115,112,101,99,61,61,39,100,39,124,124,115,112,101,99,61,61,39,117,39,124,124,115,112,101,99,61,61,39,120,39,124,124,115,112,101,99,61,61,39,88,39,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,98,97,115,101,61,40,115,112,101,99,61,61,39,120,39,124,124,115,112,101,99,61,61,39,88,39,41,63,49,54,58,49,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,100,119,111,114,100,32,118,97,108,117,101,61,97,114,103,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,110,101,103,97,116,105,118,101,61,40,115,112,101,99,61,61,39,100,39,124,124,115,112,101,99,61,61,39,105,39,41,32,38,38,32,40,105,110,116,41,118,97,108,117,101,60,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,110,101,103,97,116,105,118,101,41,32,118,97,108,117,101,61,48,45,118,97,108,117,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,100,111,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,100,105,103,105,116,61,118,97,108,117,101,37,98,97,115,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,42,45,45,112,61,100,105,103,105,116,60,49,48,32,63,32,39,48,39,43,100,105,103,105,116,32,58,32,40,115,112,101,99,61,61,39,88,39,63,39,65,39,58,39,97,39,41,43,100,105,103,105,116,45,49,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,118,97,108,117,101,47,61,98,97,115,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,125,32,119,104,105,108,101,32,40,118,97,108,117,101,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,32,101,108,115,101,32,123,32,42,45,45,112,61,115,112,101,99,59,32,42,45,45,112,61,39,37,39,59,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,111,117,116,61,112,59,10,32,32,32,32,32,32,32,32,32,32,32,32,115,105,122,101,61,101,110,100,45,112,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,32,40,110,101,103,97,116,105,118,101,32,38,38,32,112,97,100,61,61,39,48,39,41,32,99,111,110,95,119,114,105,116,101,95,97,115,99,105,105,122,40,34,45,34,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,119,105,100,116,104,62,115,105,122,101,43,110,101,103,97,116,105,118,101,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,99,104,97,114,32,112,97,100,100,105,110,103,91,50,53,54,93,59,10,32,32,32,32,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,99,111,117,110,116,61,119,105,100,116,104,45,115,105,122,101,45,110,101,103,97,116,105,118,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,109,101,109,115,101,116,40,112,97,100,100,105,110,103,44,112,97,100,44,99,111,117,110,116,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,99,111,110,95,119,114,105,116,101,95,115,116,114,105,110,103,40,112,97,100,100,105,110,103,44,99,111,117,110,116,41,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,32,40,110,101,103,97,116,105,118,101,32,38,38,32,112,97,100,33,61,39,48,39,41,32,99,111,110,95,119,114,105,116,101,95,97,115,99,105,105,122,40,34,45,34,41,59,10,32,32,32,32,32,32,32,32,99,111,110,95,119,114,105,116,101,95,115,116,114,105,110,103,40,111,117,116,44,115,105,122,101,41,59,10,32,32,32,32,125,10,125,10,10,115,116,97,116,105,99,32,105,110,116,32,99,111,110,95,103,101,116,99,104,50,40,118,111,105,100,41,32,123,10,32,32,32,32,105,102,32,40,99,109,109,95,99,111,110,46,97,116,116,97,99,104,101,100,41,32,123,10,32,32,32,32,32,32,32,32,98,121,116,101,32,99,104,59,10,32,32,32,32,32,32,32,32,117,110,115,105,103,110,101,100,32,114,101,109,97,105,110,105,110,103,61,48,44,115,99,97,108,97,114,61,48,44,108,101,97,100,61,48,59,10,32,32,32,32,32,32,32,32,102,111,114,32,40,59,59,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,67,77,77,95,67,65,76,76,40,49,52,44,48,44,38,99,104,44,49,44,48,41,46,118,97,108,117,101,33,61,49,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,109,109,95,99,111,110,46,102,108,97,103,115,124,61,67,79,78,95,87,73,78,68,79,87,95,67,76,79,83,69,68,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,114,101,109,97,105,110,105,110,103,32,38,38,32,40,99,104,38,49,57,50,41,61,61,49,50,56,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,115,99,97,108,97,114,61,40,115,99,97,108,97,114,60,60,54,41,124,40,99,104,38,54,51,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,45,45,114,101,109,97,105,110,105,110,103,41,32,99,111,110,116,105,110,117,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,108,101,97,100,61,61,52,32,124,124,32,40,108,101,97,100,61,61,51,32,38,38,32,115,99,97,108,97,114,60,50,48,52,56,41,41,32,114,101,116,117,114,110,32,39,63,39,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,110,116,32,105,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,102,111,114,32,40,105,61,48,59,105,60,49,50,56,59,43,43,105,41,32,105,102,32,40,99,109,109,95,99,112,56,54,54,91,105,93,61,61,115,99,97,108,97,114,41,32,114,101,116,117,114,110,32,49,50,56,43,105,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,39,63,39,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,104,60,49,50,56,41,32,114,101,116,117,114,110,32,99,104,61,61,49,48,32,63,32,49,51,32,58,32,99,104,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,104,60,49,57,52,32,124,124,32,99,104,62,50,52,52,41,32,114,101,116,117,114,110,32,39,63,39,59,10,32,32,32,32,32,32,32,32,32,32,32,32,108,101,97,100,61,99,104,60,50,50,52,32,63,32,50,32,58,32,99,104,60,50,52,48,32,63,32,51,32,58,32,52,59,10,32,32,32,32,32,32,32,32,32,32,32,32,114,101,109,97,105,110,105,110,103,61,108,101,97,100,45,49,59,10,32,32,32,32,32,32,32,32,32,32,32,32,115,99,97,108,97,114,61,99,104,38,40,54,51,62,62,114,101,109,97,105,110,105,110,103,41,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,125,10,32,32,32,32,102,111,114,32,40,59,59,41,32,123,10,32,32,32,32,32,32,32,32,105,110,116,32,101,118,101,110,116,61,87,97,105,116,69,118,101,110,116,40,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,101,118,101,110,116,61,61,101,118,66,117,116,116,111,110,32,38,38,32,71,101,116,66,117,116,116,111,110,73,68,40,41,61,61,49,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,99,109,109,95,99,111,110,46,102,108,97,103,115,124,61,67,79,78,95,87,73,78,68,79,87,95,67,76,79,83,69,68,59,10,32,32,32,32,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,32,40,101,118,101,110,116,61,61,101,118,82,101,68,114,97,119,41,32,99,109,109,95,99,111,110,95,112,97,105,110,116,40,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,101,118,101,110,116,61,61,101,118,75,101,121,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,110,116,32,99,104,61,71,101,116,75,101,121,115,40,41,44,32,115,99,97,110,61,107,101,121,95,115,99,97,110,99,111,100,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,33,115,99,97,110,32,124,124,32,115,99,97,110,62,61,49,50,56,41,32,99,111,110,116,105,110,117,101,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,115,99,97,110,61,61,49,41,32,99,104,61,50,55,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,115,99,97,110,61,61,50,56,41,32,99,104,61,49,51,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,115,99,97,110,61,61,49,52,41,32,99,104,61,56,59,10,32,32,32,32,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,40,115,99,97,110,60,60,56,41,124,99,104,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,125,10,125,10,115,116,97,116,105,99,32,97,100,100,114,32,99,109,109,95,103,101,116,115,40,99,104,97,114,32,42,98,117,102,44,100,119,111,114,100,32,115,105,122,101,41,32,123,10,32,32,32,32,105,102,32,40,33,98,117,102,32,124,124,32,115,105,122,101,60,50,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,100,119,111,114,100,32,117,115,101,100,61,48,59,10,32,32,32,32,98,117,102,91,48,93,61,48,59,10,32,32,32,32,102,111,114,32,40,59,59,41,32,123,10,32,32,32,32,32,32,32,32,105,110,116,32,107,101,121,61,99,111,110,95,103,101,116,99,104,50,40,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,33,107,101,121,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,32,32,32,32,99,104,97,114,32,99,104,61,40,99,104,97,114,41,107,101,121,59,10,32,32,32,32,32,32,32,32,105,102,32,40,99,104,61,61,49,51,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,117,115,101,100,43,49,60,115,105,122,101,41,32,98,117,102,91,117,115,101,100,43,43,93,61,49,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,98,117,102,91,117,115,101,100,93,61,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,99,111,110,95,119,114,105,116,101,95,97,115,99,105,105,122,40,34,92,114,92,110,34,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,114,101,116,117,114,110,32,40,97,100,100,114,41,98,117,102,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,32,40,99,104,61,61,56,32,124,124,32,99,104,61,61,50,55,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,119,104,105,108,101,32,40,117,115,101,100,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,98,117,102,91,45,45,117,115,101,100,93,61,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,99,111,110,95,119,114,105,116,101,95,97,115,99,105,105,122,40,34,92,98,34,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,99,104,61,61,56,41,32,98,114,101,97,107,59,10,32,32,32,32,32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,125,32,101,108,115,101,32,105,102,32,40,40,40,98,121,116,101,41,99,104,62,61,51,50,32,124,124,32,99,104,61,61,57,41,32,38,38,32,117,115,101,100,43,49,60,115,105,122,101,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,98,117,102,91,117,115,101,100,43,43,93,61,99,104,59,10,32,32,32,32,32,32,32,32,32,32,32,32,98,117,102,91,117,115,101,100,93,61,48,59,10,32,32,32,32,32,32,32,32,32,32,32,32,99,111,110,95,119,114,105,116,101,95,115,116,114,105,110,103,40,38,99,104,44,49,41,59,10,32,32,32,32,32,32,32,32,125,10,32,32,32,32,125,10,125,10,35,100,101,102,105,110,101,32,99,111,110,95,103,101,116,115,40,100,115,116,44,110,41,32,99,109,109,95,103,101,116,115,40,40,99,104,97,114,32,42,41,40,100,115,116,41,44,40,110,41,41,10,47,42,32,67,45,45,32,112,101,114,109,105,116,115,32,98,111,116,104,32,110,117,109,101,114,105,99,32,97,100,100,114,101,115,115,101,115,32,97,110,100,32,112,111,105,110,116,101,114,115,32,97,116,32,116,104,101,115,101,32,99,97,108,108,32,115,105,116,101,115,46,32,42,47,10,35,100,101,102,105,110,101,32,87,114,105,116,101,84,101,120,116,40,120,44,121,44,115,116,121,108,101,44,105,110,107,44,116,101,120,116,41,32,87,114,105,116,101,84,101,120,116,40,120,44,121,44,115,116,121,108,101,44,105,110,107,44,40,99,111,110,115,116,32,99,104,97,114,32,42,41,40,116,101,120,116,41,41,10,115,116,97,116,105,99,32,97,100,100,114,32,99,109,109,95,97,112,112,101,110,100,40,99,104,97,114,32,42,100,115,116,44,99,111,110,115,116,32,99,104,97,114,32,42,115,114,99,44,105,110,116,32,97,112,112,101,110,100,41,32,123,10,32,32,32,32,105,102,40,33,100,115,116,32,124,124,32,33,115,114,99,41,32,114,101,116,117,114,110,32,48,59,10,32,32,32,32,109,101,109,109,111,118,101,40,100,115,116,43,40,97,112,112,101,110,100,63,115,116,114,108,101,110,40,100,115,116,41,58,48,41,44,115,114,99,44,115,116,114,108,101,110,40,115,114,99,41,43,49,41,59,10,32,32,32,32,114,101,116,117,114,110,32,40,97,100,100,114,41,100,115,116,59,10,125,10,115,116,97,116,105,99,32,97,100,100,114,32,99,109,109,95,97,112,112,101,110,100,95,99,104,97,114,40,99,104,97,114,32,42,100,115,116,44,99,104,97,114,32,99,104,41,32,123,10,32,32,32,32,99,104,97,114,32,116,101,120,116,91,50,93,61,123,99,104,44,48,125,59,10,32,32,32,32,114,101,116,117,114,110,32,99,109,109,95,97,112,112,101,110,100,40,100,115,116,44,116,101,120,116,44,49,41,59,10,125,10,35,100,101,102,105,110,101,32,115,116,114,99,112,121,40,100,44,115,41,32,99,109,109,95,97,112,112,101,110,100,40,40,99,104,97,114,32,42,41,40,100,41,44,40,99,111,110,115,116,32,99,104,97,114,32,42,41,40,115,41,44,48,41,10,35,100,101,102,105,110,101,32,115,116,114,99,97,116,40,100,44,115,41,32,99,109,109,95,97,112,112,101,110,100,40,40,99,104,97,114,32,42,41,40,100,41,44,40,99,111,110,115,116,32,99,104,97,114,32,42,41,40,115,41,44,49,41,10,35,100,101,102,105,110,101,32,99,104,114,99,97,116,40,100,44,115,41,32,99,109,109,95,97,112,112,101,110,100,95,99,104,97,114,40,40,99,104,97,114,32,42,41,40,100,41,44,115,41,10,35,100,101,102,105,110,101,32,102,114,101,101,40,112,41,32,102,114,101,101,40,40,118,111,105,100,32,42,41,40,112,41,41,10,35,101,110,100,105,102,10,0
ktcc_L_str_339:
        db 10,35,108,105,110,101,32,49,10,0
        align 16
cmm_translate.types:
        dq ktcc_L_str_340
        dq ktcc_L_str_341
        dq ktcc_L_str_342
        dq ktcc_L_str_343
        dq ktcc_L_str_344
        dq ktcc_L_str_345
        dq ktcc_L_str_346
        dq ktcc_L_str_347
ktcc_L_str_340:
        db 68,83,66,89,84,69,0
ktcc_L_str_341:
        db 98,121,116,101,0
ktcc_L_str_342:
        db 68,83,87,79,82,68,0
ktcc_L_str_343:
        db 119,111,114,100,0
ktcc_L_str_344:
        db 68,83,68,87,79,82,68,0
ktcc_L_str_345:
        db 100,119,111,114,100,0
ktcc_L_str_346:
        db 68,83,81,87,79,82,68,0
ktcc_L_str_347:
        db 113,119,111,114,100,0
ktcc_L_str_348:
        db 40,40,97,100,100,114,41,38,0
ktcc_L_str_349:
        db 38,0
ktcc_L_str_350:
        db 33,40,0
ktcc_L_str_351:
        db 67,45,45,58,32,115,117,98,115,99,114,105,112,116,32,110,101,115,116,105,110,103,32,116,111,111,32,100,101,101,112,0
ktcc_L_str_352:
        db 41,41,41,0
ktcc_L_str_353:
        db 73,70,0
ktcc_L_str_354:
        db 105,102,0
ktcc_L_str_355:
        db 87,72,73,76,69,0
ktcc_L_str_356:
        db 119,104,105,108,101,0
ktcc_L_str_357:
        db 67,45,45,58,32,101,120,112,101,99,116,101,100,32,39,91,39,32,97,102,116,101,114,32,109,101,109,111,114,121,32,116,121,112,101,0
ktcc_L_str_358:
        db 40,42,40,40,118,111,108,97,116,105,108,101,32,0
ktcc_L_str_359:
        db 32,42,41,40,97,100,100,114,41,40,0
ktcc_L_str_360:
        db 10,105,110,116,32,109,97,105,110,40,105,110,116,32,97,114,103,99,44,99,104,97,114,32,42,42,97,114,103,118,41,123,99,109,109,95,97,114,103,115,40,97,114,103,99,44,97,114,103,118,41,59,99,109,109,95,101,110,116,114,121,40,41,59,114,101,116,117,114,110,32,48,59,125,10,0
ktcc_L_str_361:
        db 67,45,45,58,32,117,110,116,101,114,109,105,110,97,116,101,100,32,99,111,109,109,101,110,116,0
ktcc_L_str_362:
        db 67,45,45,58,32,117,110,116,101,114,109,105,110,97,116,101,100,32,108,105,116,101,114,97,108,0
ktcc_L_str_363:
        db 115,116,114,117,99,116,0
ktcc_L_str_364:
        db 116,121,112,101,100,101,102,32,115,116,114,117,99,116,32,0
ktcc_L_str_365:
        db 59,10,0
ktcc_L_str_366:
        db 109,97,105,110,0
        align 16
cmm_scalar.types:
        dq ktcc_L_str_138
        dq ktcc_L_str_367
        dq ktcc_L_str_341
        dq ktcc_L_str_343
        dq ktcc_L_str_345
        dq ktcc_L_str_347
        dq ktcc_L_str_142
        dq ktcc_L_str_140
        dq ktcc_L_str_368
        dq ktcc_L_str_369
        dq 0
ktcc_L_str_367:
        db 98,111,111,108,0
ktcc_L_str_368:
        db 97,100,100,114,0
ktcc_L_str_369:
        db 95,114,103,98,0
        align 16
cmm_objects:
        dq ktcc_L_str_370
        dq ktcc_L_str_371
        dq ktcc_L_str_372
        dq ktcc_L_str_373
        dq ktcc_L_str_374
        dq 0
ktcc_L_str_370:
        db 119,105,110,100,111,119,0
ktcc_L_str_371:
        db 65,114,114,97,121,0
ktcc_L_str_372:
        db 68,105,99,116,105,111,110,97,114,121,0
ktcc_L_str_373:
        db 99,111,108,108,101,99,116,105,111,110,0
ktcc_L_str_374:
        db 99,111,108,108,101,99,116,105,111,110,95,105,110,116,0
ktcc_L_str_375:
        db 92,110,0
ktcc_L_str_376:
        db 105,110,99,108,117,100,101,0
ktcc_L_str_377:
        db 67,45,45,58,32,109,105,115,115,105,110,103,32,99,108,111,115,105,110,103,32,113,117,111,116,101,32,105,110,32,105,110,99,108,117,100,101,0
ktcc_L_str_378:
        db 46,46,47,0
ktcc_L_str_379:
        db 108,105,98,47,0
        align 16
cmm_include.supported:
        dq ktcc_L_str_380
        dq ktcc_L_str_381
        dq ktcc_L_str_382
        dq ktcc_L_str_383
        dq ktcc_L_str_384
        dq ktcc_L_str_385
        dq ktcc_L_str_386
        dq ktcc_L_str_387
        dq ktcc_L_str_388
        dq ktcc_L_str_389
        dq ktcc_L_str_390
        dq ktcc_L_str_391
        dq ktcc_L_str_392
        dq ktcc_L_str_393
        dq 0
ktcc_L_str_380:
        db 108,105,98,47,103,117,105,46,104,0
ktcc_L_str_381:
        db 108,105,98,47,102,115,46,104,0
ktcc_L_str_382:
        db 108,105,98,47,107,111,108,105,98,114,105,46,104,0
ktcc_L_str_383:
        db 108,105,98,47,109,111,117,115,101,46,104,0
ktcc_L_str_384:
        db 108,105,98,47,119,105,110,100,111,119,46,104,0
ktcc_L_str_385:
        db 108,105,98,47,107,101,121,98,111,97,114,100,46,104,0
ktcc_L_str_386:
        db 108,105,98,47,111,98,106,47,99,111,110,115,111,108,101,46,104,0
ktcc_L_str_387:
        db 108,105,98,47,116,105,109,101,114,115,46,104,0
ktcc_L_str_388:
        db 108,105,98,47,105,111,46,104,0
ktcc_L_str_389:
        db 108,105,98,47,115,116,114,105,110,103,115,46,104,0
ktcc_L_str_390:
        db 108,105,98,47,108,105,115,116,95,98,111,120,46,104,0
ktcc_L_str_391:
        db 108,105,98,47,103,117,105,47,109,101,110,117,46,104,0
ktcc_L_str_392:
        db 108,105,98,47,97,114,114,97,121,46,104,0
ktcc_L_str_393:
        db 108,105,98,47,99,111,108,108,101,99,116,105,111,110,46,104,0
ktcc_L_str_394:
        db 67,45,45,58,32,117,110,115,117,112,112,111,114,116,101,100,32,108,105,98,114,97,114,121,32,105,110,99,108,117,100,101,0
        align 16
cmm_token.words:
        dq ktcc_L_str_353
        dq ktcc_L_str_354
        dq ktcc_L_str_395
        dq ktcc_L_str_396
        dq ktcc_L_str_355
        dq ktcc_L_str_356
        dq ktcc_L_str_397
        dq ktcc_L_str_398
        dq ktcc_L_str_399
        dq ktcc_L_str_400
        dq ktcc_L_str_401
        dq ktcc_L_str_402
        dq ktcc_L_str_403
        dq ktcc_L_str_193
        dq ktcc_L_str_404
        dq ktcc_L_str_405
        dq ktcc_L_str_406
        dq ktcc_L_str_407
        dq ktcc_L_str_408
        dq ktcc_L_str_16
        dq ktcc_L_str_409
        dq ktcc_L_str_16
        dq ktcc_L_str_366
        dq ktcc_L_str_410
        db 16 dup 0
ktcc_L_str_395:
        db 69,76,83,69,0
ktcc_L_str_396:
        db 101,108,115,101,0
ktcc_L_str_397:
        db 82,69,84,85,82,78,0
ktcc_L_str_398:
        db 114,101,116,117,114,110,0
ktcc_L_str_399:
        db 66,82,69,65,75,0
ktcc_L_str_400:
        db 98,114,101,97,107,0
ktcc_L_str_401:
        db 67,79,78,84,73,78,85,69,0
ktcc_L_str_402:
        db 99,111,110,116,105,110,117,101,0
ktcc_L_str_403:
        db 83,87,73,84,67,72,0
ktcc_L_str_404:
        db 67,65,83,69,0
ktcc_L_str_405:
        db 99,97,115,101,0
ktcc_L_str_406:
        db 70,79,82,0
ktcc_L_str_407:
        db 102,111,114,0
ktcc_L_str_408:
        db 115,116,100,99,97,108,108,0
ktcc_L_str_409:
        db 99,100,101,99,108,0
ktcc_L_str_410:
        db 99,109,109,95,101,110,116,114,121,0
ktcc_L_str_411:
        db 108,111,111,112,0
ktcc_L_str_412:
        db 102,111,114,40,59,59,41,0
ktcc_L_str_413:
        db 105,111,0
ktcc_L_str_414:
        db 46,100,105,114,46,0
ktcc_L_str_415:
        db 99,109,109,95,100,105,114,95,0
ktcc_L_str_416:
        db 61,123,48,125,0
ktcc_L_str_417:
        db 115,99,0
ktcc_L_str_418:
        db 103,101,116,0
ktcc_L_str_419:
        db 109,111,117,115,101,0
ktcc_L_str_420:
        db 84,105,109,101,114,0
ktcc_L_str_421:
        db 114,101,118,105,115,101,0
ktcc_L_str_422:
        db 114,117,110,0
ktcc_L_str_423:
        db 114,101,97,100,95,112,97,116,104,0
ktcc_L_str_424:
        db 95,0
ktcc_L_str_425:
        db 40,38,0
ktcc_L_str_426:
        db 45,0
ktcc_L_str_427:
        db 60,115,116,100,105,110,62,0
ktcc_L_str_428:
        db 37,115,32,37,42,115,37,115,10,0
ktcc_L_str_429:
        db 110,102,0
ktcc_L_str_430:
        db 45,62,0
ktcc_L_str_431:
        db 100,101,99,108,97,114,97,116,105,111,110,0
ktcc_L_str_432:
        db 60,115,116,114,105,110,103,62,0
ktcc_L_str_433:
        db 107,54,52,95,99,97,108,108,0
ktcc_L_str_434:
        db 107,54,52,95,99,97,108,108,54,0
ktcc_L_str_435:
        db 107,54,52,95,103,101,110,101,114,97,116,105,111,110,0
ktcc_L_str_436:
        db 119,114,105,116,97,98,108,101,32,101,120,101,99,117,116,97,98,108,101,32,115,101,99,116,105,111,110,32,39,37,115,39,0
ktcc_L_str_437:
        db 98,97,100,32,115,101,99,116,105,111,110,32,97,108,105,103,110,109,101,110,116,0
ktcc_L_str_438:
        db 105,109,97,103,101,32,116,111,111,32,108,97,114,103,101,32,102,111,114,32,75,54,52,65,80,80,48,49,0
ktcc_L_str_439:
        db 105,110,105,116,105,97,108,105,122,101,100,32,100,97,116,97,32,101,120,99,101,101,100,115,32,102,105,108,101,32,105,109,97,103,101,0
ktcc_L_str_440:
        db 95,95,107,54,52,95,115,116,97,114,116,0
ktcc_L_str_441:
        db 98,97,100,32,101,110,116,114,121,32,112,111,105,110,116,0
ktcc_L_str_442:
        db 99,97,110,110,111,116,32,115,97,118,101,32,39,37,115,39,0
ktcc_L_str_443:
        db 37,115,58,32,37,115,32,40,37,117,32,98,121,116,101,115,41,13,10,0
ktcc_L_str_444:
        db 67,45,45,0
ktcc_L_str_445:
        db 84,67,67,0
ktcc_L_str_446:
        db 46,103,111,116,0
ktcc_L_str_447:
        db 95,71,76,79,66,65,76,95,79,70,70,83,69,84,95,84,65,66,76,69,95,0
ktcc_L_str_448:
        db 46,112,108,116,0
ktcc_L_str_449:
        db 95,102,112,95,104,119,0
ktcc_L_str_450:
        db 117,110,100,101,102,105,110,101,100,32,115,121,109,98,111,108,32,39,37,115,39,0
ktcc_L_str_451:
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
        align 16
compiler_main.dest_path:
        rb 4100
        align 16
compiler_main.input_path:
        rb 4100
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
