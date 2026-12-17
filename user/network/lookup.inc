; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        mov r14, rdi
        lea rdx, [net_L_str]
        xor r13d, r13d
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle net_LBB0_24
        mov rbx, rax
        test r14, r14
        je net_LBB0_26
        xor eax, eax
        lea rcx, [arguments]
        push -1
        pop r13
        lea rdx, [paths]
        xor esi, esi
net_LBB0_3:
        mov r8b, byte[r14]
        test r8b, r8b
        je net_LBB0_25
        lea rdi, [rcx + rsi]
        jmp net_LBB0_6
net_LBB0_5:
        mov r8b, byte[r14 + 1]
        inc r14
net_LBB0_6:
        cmp r8b, 9
        je net_LBB0_5
        movzx r9d, r8b
        cmp r9d, 32
        je net_LBB0_5
        test r9d, r9d
        je net_LBB0_25
        xor r10d, r10d
        mov r9, rsi
net_LBB0_10:
        test r8b, r8b
        je net_LBB0_21
        test r10d, r10d
        je net_LBB0_13
        cmp r8b, 34
        jne net_LBB0_16
        jmp net_LBB0_19
net_LBB0_13:
        cmp r8b, 34
        je net_LBB0_19
        movzx r11d, r8b
        cmp r11d, 9
        je net_LBB0_21
        cmp r11d, 32
        je net_LBB0_21
net_LBB0_16:
        cmp r8b, 32
        jb net_LBB0_26
        cmp r9, 4094
        jg net_LBB0_26
        mov byte[r9 + rcx], r8b
        inc r9
        jmp net_LBB0_20
net_LBB0_19:
        xor r10d, 1
net_LBB0_20:
        mov r8b, byte[r14 + 1]
        inc r14
        jmp net_LBB0_10
net_LBB0_21:
        test r10d, r10d
        jne net_LBB0_26
        cmp r9, rsi
        je net_LBB0_26
        mov byte[r9 + rcx], 0
        inc r9
        mov qword[rdx + 8*rax], rdi
        inc rax
        mov rsi, r9
        jmp net_LBB0_3
net_LBB0_24:
        lea rdi, [net_L_str_1]
        call print
        push 1
        pop r14
        jmp net_LBB0_36
net_LBB0_25:
        mov r13d, eax
net_LBB0_26:
        push 1
        pop r14
        lea rcx, [net_L_str_2]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov qword[api.0], rax
        test rax, rax
        jle net_LBB0_35
        lea rcx, [net_L_str_3]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov qword[api.1], rax
        test rax, rax
        jle net_LBB0_35
        lea rcx, [net_L_str_4]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov qword[api.2], rax
        test rax, rax
        jle net_LBB0_35
        lea rcx, [net_L_str_5]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov qword[api.3], rax
        test rax, rax
        jle net_LBB0_35
        lea rcx, [net_L_str_6]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov qword[api.4], rax
        test rax, rax
        jle net_LBB0_35
        lea rcx, [net_L_str_7]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov qword[api.5], rax
        test rax, rax
        jle net_LBB0_35
        lea rcx, [net_L_str_8]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov qword[api.6], rax
        test rax, rax
        jle net_LBB0_35
        lea rcx, [net_L_str_9]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov qword[api.7], rax
        test rax, rax
        jle net_LBB0_35
        call qword[api.0]
        test eax, eax
        je net_LBB0_37
net_LBB0_35:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
net_LBB0_36:
        mov eax, r14d
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
net_LBB0_37:
        test r13d, r13d
        je net_LBB0_44
        cmp r13d, 2
        jl net_LBB0_58
        mov r15, qword[paths]
        lea rsi, [net_L_str_10]
        mov rdi, r15
        call same
        test eax, eax
        je net_LBB0_60
        dec r13d
        imul rdx, r13, 576
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle net_LBB0_78
        xorps xmm0, xmm0
        lea r14, [rbp - 320]
        movaps dqword[r14], xmm0
        movaps dqword[r14 + 32], xmm0
        movaps dqword[r14 + 16], xmm0
        mov dword[r14], 2
        mov qword[rbp - 56], rax
        lea r12, [rax + 560]
        xor r15d, r15d
net_LBB0_42:
        cmp r13, r15
        je net_LBB0_64
        lea rax, [paths]
        mov rdi, qword[rax + 8*r15 + 8]
        lea r8, [r12 - 560]
        xor esi, esi
        mov rdx, r14
        mov rcx, r12
        call qword[api.4]
        mov dword[r12 + 8], eax
        inc r15
        add r12, 576
        jmp net_LBB0_42
net_LBB0_44:
        lea rdi, [net_L_str_13]
        push 14
        pop r15
        lea r12, [rbp - 41]
        push 1
        pop r13
net_LBB0_45:
        call print
        xor r14d, r14d
net_LBB0_46:
        mov rdi, r15
        xor esi, esi
        mov rdx, r12
        mov rcx, r13
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne net_LBB0_57
        mov al, byte[rbp - 41]
        cmp al, 27
        je net_LBB0_57
        cmp al, 10
        je net_LBB0_55
        cmp al, 8
        jne net_LBB0_52
        test r14d, r14d
        je net_LBB0_52
        dec r14d
        lea rdi, [net_L_str_14]
        call print
        mov al, byte[rbp - 41]
net_LBB0_52:
        lea ecx, [rax - 32]
        cmp cl, 94
        ja net_LBB0_46
        cmp r14d, 252
        ja net_LBB0_46
        mov ecx, r14d
        inc r14d
        mov byte[rbp + rcx - 320], al
        mov rdi, r12
        mov rsi, r13
        call console_out
        jmp net_LBB0_46
net_LBB0_55:
        lea rdi, [net_L_str_15]
        call print
        test r14d, r14d
        je net_LBB0_57
        mov eax, r14d
        mov byte[rbp + rax - 320], 0
        lea rdi, [rbp - 320]
        xor esi, esi
        xor edx, edx
        call query
        lea rdi, [net_L_str_13]
        jmp net_LBB0_45
net_LBB0_57:
        xor r14d, r14d
        jmp net_LBB0_35
net_LBB0_58:
        xor eax, eax
        cmp r13d, 1
        jne net_LBB0_61
        mov r15, qword[paths]
net_LBB0_60:
        lea rsi, [net_L_str_11]
        mov rdi, r15
        call same
net_LBB0_61:
        cmp r13d, eax
        setle cl
        mov edx, eax
        or edx, 2
        cmp r13d, edx
        setg dl
        or dl, cl
        jne net_LBB0_63
        mov edx, eax
        lea rcx, [paths]
        mov rdi, qword[rcx + 8*rdx]
        cmp byte[rdi], 45
        jne net_LBB0_76
net_LBB0_63:
        lea rdi, [net_L_str_12]
net_LBB0_79:
        call print
        jmp net_LBB0_35
net_LBB0_64:
        xor r12d, r12d
net_LBB0_65:
        xor r15d, r15d
net_LBB0_66:
        cmp r12, r13
        je net_LBB0_70
        imul r14, r12, 576
        mov rax, qword[rbp - 56]
        cmp dword[rax + r14 + 568], -1
        jne net_LBB0_69
        add r14, rax
        lea rsi, [r14 + 560]
        mov rdi, r14
        call qword[api.5]
        mov dword[r14 + 568], eax
        xor ecx, ecx
        cmp eax, -1
        sete cl
        add r15d, ecx
net_LBB0_69:
        inc r12
        jmp net_LBB0_66
net_LBB0_70:
        test r15d, r15d
        je net_LBB0_72
        xor r12d, r12d
        push 10
        pop rdi
        push 4
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp net_LBB0_65
net_LBB0_72:
        mov r12, qword[rbp - 56]
        add r12, 568
        xor r15d, r15d
        xor r14d, r14d
net_LBB0_73:
        cmp r13, r15
        je net_LBB0_75
        lea rax, [paths]
        mov rdi, qword[rax + 8*r15 + 8]
        call print
        lea rdi, [net_L_str_17]
        call print
        lea rax, [paths]
        mov rdi, qword[rax + 8*r15 + 8]
        mov edx, dword[r12]
        mov rcx, qword[r12 - 8]
        xor esi, esi
        call show
        or r14d, eax
        inc r15
        add r12, 576
        jmp net_LBB0_73
net_LBB0_75:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp net_LBB0_35
net_LBB0_76:
        lea edx, [rax + 1]
        cmp r13d, edx
        jbe net_LBB0_80
        mov edx, edx
        mov rsi, qword[rcx + 8*rdx]
        jmp net_LBB0_81
net_LBB0_78:
        lea rdi, [net_L_str_16]
        jmp net_LBB0_79
net_LBB0_80:
        xor esi, esi
net_LBB0_81:
        mov edx, eax
        call query
        mov r14d, eax
        jmp net_LBB0_35
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor eax, eax
net_LBB1_1:
        mov r14d, eax
        inc eax
        cmp byte[rbx + r14], 0
        jne net_LBB1_1
        jmp net_LBB1_2
net_LBB1_3:
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jle net_LBB1_4
net_LBB1_2:
        test r14, r14
        jne net_LBB1_3
net_LBB1_4:
        pop rbx
        pop r14
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
net_LBB2_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je net_LBB2_4
        cmp cl, dl
        jne net_LBB2_4
        inc rax
        jmp net_LBB2_1
net_LBB2_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
query:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 632
        and qword[rbp - 48], 0
        mov rbx, rsi
        mov r14, rdi
        xorps xmm0, xmm0
        movaps dqword[rbp - 112], xmm0
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 96], xmm0
        mov dword[rbp - 112], 2
        test edx, edx
        je net_LBB3_5
        lea rdx, [rbp - 112]
        lea r15, [rbp - 48]
        lea r12, [rbp - 672]
        mov qword[rbp - 56], r14
        mov rdi, r14
        mov qword[rbp - 64], rbx
        mov rsi, rbx
        mov rcx, r15
        mov r8, r12
        call qword[api.4]
        push 10
        pop r13
        push 4
        pop rbx
        push 1
        pop r14
net_LBB3_2:
        test eax, eax
        jns net_LBB3_4
        mov rdi, r13
        mov rsi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, r12
        mov rsi, r15
        call qword[api.5]
        jmp net_LBB3_2
net_LBB3_4:
        mov rbx, qword[rbp - 64]
        mov r14, qword[rbp - 56]
        jmp net_LBB3_6
net_LBB3_5:
        lea rdx, [rbp - 112]
        lea rcx, [rbp - 48]
        mov rdi, r14
        mov rsi, rbx
        call qword[api.3]
net_LBB3_6:
        mov rcx, qword[rbp - 48]
        mov rdi, r14
        mov rsi, rbx
        mov edx, eax
        call show
        add rsp, 632
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
show:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rcx
        test edx, edx
        sete al
        test rcx, rcx
        setne cl
        test al, cl
        je net_LBB4_1
        mov r15, rsi
        mov qword[rbp - 48], rdi
        lea rdi, [net_L_str_19]
        call print
        lea r12, [net_L_str_23]
        lea r13, [net_L_str_20]
        mov rbx, r14
net_LBB4_4:
        test rbx, rbx
        je net_LBB4_5
        cmp rbx, r14
        je net_LBB4_11
        mov rdi, r13
        call print
net_LBB4_11:
        mov rax, qword[rbx + 32]
        mov edi, dword[rax + 4]
        call qword[api.2]
        mov rdi, rax
        call print
        test r15, r15
        je net_LBB4_13
        lea rdi, [net_L_str_21]
        call print
        mov rdi, r15
        call print
        cmp dword[rbx + 12], 6
        mov rdi, r12
        lea rax, [net_L_str_22]
        cmove rdi, rax
        call print
net_LBB4_13:
        mov rbx, qword[rbx + 40]
        jmp net_LBB4_4
net_LBB4_1:
        lea rdi, [net_L_str_18]
        call print
        push 1
        pop rax
        jmp net_LBB4_2
net_LBB4_5:
        lea rdi, [net_L_str_15]
        call print
        mov rdi, qword[r14 + 24]
        test rdi, rdi
        je net_LBB4_8
        mov rsi, qword[rbp - 48]
        call same
        test eax, eax
        jne net_LBB4_8
        lea rdi, [net_L_str_24]
        call print
        mov rdi, qword[r14 + 24]
        call print
        lea rdi, [net_L_str_15]
        call print
net_LBB4_8:
        mov rdi, r14
        call qword[api.7]
        xor eax, eax
net_LBB4_2:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
net_L_str:
        db 47,76,73,66,47,78,69,84,87,79,82,75,46,75,54,52,0
net_L_str_1:
        db 67,97,110,110,111,116,32,108,111,97,100,32,78,69,84,87,79,82,75,46,75,54,52,10,0
net_L_str_2:
        db 108,105,98,95,105,110,105,116,0
net_L_str_3:
        db 105,110,101,116,95,97,100,100,114,0
net_L_str_4:
        db 105,110,101,116,95,110,116,111,97,0
net_L_str_5:
        db 103,101,116,97,100,100,114,105,110,102,111,0
net_L_str_6:
        db 103,101,116,97,100,100,114,105,110,102,111,95,115,116,97,114,116,0
net_L_str_7:
        db 103,101,116,97,100,100,114,105,110,102,111,95,112,114,111,99,101,115,115,0
net_L_str_8:
        db 103,101,116,97,100,100,114,105,110,102,111,95,97,98,111,114,116,0
net_L_str_9:
        db 102,114,101,101,97,100,100,114,105,110,102,111,0
net_L_str_10:
        db 45,112,0
net_L_str_11:
        db 45,97,0
net_L_str_12:
        db 108,111,111,107,117,112,32,91,45,97,93,32,72,79,83,84,32,91,80,79,82,84,93,10,108,111,111,107,117,112,32,45,112,32,72,79,83,84,32,46,46,46,10,87,105,116,104,111,117,116,32,97,114,103,117,109,101,110,116,115,44,32,101,110,116,101,114,32,110,97,109,101,115,32,117,110,116,105,108,32,97,32,98,108,97,110,107,32,108,105,110,101,46,10,0
net_L_str_13:
        db 72,111,115,116,32,110,97,109,101,32,116,111,32,114,101,115,111,108,118,101,58,32,0
net_L_str_14:
        db 8,32,8,0
net_L_str_15:
        db 10,0
net_L_str_16:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,113,117,101,114,121,32,108,105,115,116,46,10,0
net_L_str_17:
        db 58,32,0
net_L_str_18:
        db 78,97,109,101,32,114,101,115,111,108,117,116,105,111,110,32,102,97,105,108,101,100,46,10,0
net_L_str_19:
        db 73,80,32,97,100,100,114,101,115,115,40,101,115,41,58,32,0
net_L_str_20:
        db 44,32,0
net_L_str_21:
        db 58,0
net_L_str_22:
        db 47,116,99,112,0
net_L_str_23:
        db 47,117,100,112,0
net_L_str_24:
        db 67,97,110,111,110,105,99,97,108,32,110,97,109,101,58,32,0
virtual at tool_bss
        align 8
api.0:
        rb 8
        align 8
api.1:
        rb 8
        align 8
api.2:
        rb 8
        align 8
api.3:
        rb 8
        align 8
api.4:
        rb 8
        align 8
api.5:
        rb 8
        align 8
api.6:
        rb 8
        align 8
api.7:
        rb 8
        align 16
paths:
        rb 16384
        align 16
arguments:
        rb 4096
assert $ - tool_bss <= 65536
end virtual
