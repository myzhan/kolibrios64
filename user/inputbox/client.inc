; Generated native x86-64 assembly.
Main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        lea rdx, [ib_L_str]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop r14
        test rax, rax
        js ib_LBB0_24
        mov rbx, rax
        lea rcx, [ib_L_str_1]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call native_call
        mov qword[rbp - 48], rax
        test rax, rax
        jle ib_LBB0_24
        lea rdi, [ib_L_str_2]
        call title
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 11534651
        mov ecx, 4587620
        xor r8d, r8d
        call native_call
        test rax, rax
        js ib_LBB0_24
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call OnRedraw
        push 15
        pop r12
        push -1
        pop r13
        mov r14, -9223372036854775792
ib_LBB0_4:
        mov esi, 2067
        mov rdi, r12
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, r14
        jne ib_LBB0_23
        mov r15, rax
        bt r15d, 11
        jae ib_LBB0_7
        call OnRedraw
ib_LBB0_7:
        test r15b, 1
        je ib_LBB0_9
        push 2
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
ib_LBB0_9:
        test r15b, 2
        je ib_LBB0_4
        mov esi, 1129074260
        push 3
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        bt edx, 8
        jae ib_LBB0_4
        mov r15, rax
        movzx eax, r15w
        lea ecx, [rax - 8]
        cmp ecx, 80
        jbe ib_LBB0_13
        lea ecx, [rax - 104]
        cmp ecx, 80
        ja ib_LBB0_18
ib_LBB0_13:
        mov rax, r15
        shr rax, 16
        add eax, -93
        cmp eax, -33
        jb ib_LBB0_4
        and r15d, 65532
        xor eax, eax
        cmp r15, 100
        setb al
        lea rdx, [ib_L_str_5]
        lea rcx, [ib_L_str_4]
        cmovb rdx, rcx
        lea rcx, [ib_L_str_7]
        lea rsi, [ib_L_str_6]
        cmovb rcx, rsi
        lea r8d, [8*rax + 9]
        lea rdi, [rbp - 160]
        lea rsi, [ib_L_str_3]
        push 4
        pop r9
        lea rax, [inputbox_entry]
        push rax
        lea rax, [OnRedraw]
        push rax
        call qword[rbp - 48]
        add rsp, 16
        mov dword[error], eax
        test eax, eax
        jne ib_LBB0_22
        mov r8d, dword[rbp - 160]
        push 1
        pop rax
        cmp r8, 65534
        ja ib_LBB0_17
        mov rax, r8
        or rax, -65536
        shl r8d, 16
        mov rcx, -4294901761
        or r8, rcx
        cmp r15d, 100
        cmovb r8, rax
        push 13
        pop rdi
        push 99
        pop rsi
        mov rdx, rdi
        xor ecx, ecx
        call native_call
        shr rax, 63
ib_LBB0_17:
        mov dword[error], eax
        jmp ib_LBB0_22
ib_LBB0_18:
        add eax, -200
        cmp eax, 92
        ja ib_LBB0_4
        shr r15, 16
        add r15d, -93
        cmp r15d, -33
        jb ib_LBB0_4
        lea rdi, [rbp - 160]
        lea rsi, [ib_L_str_3]
        lea rdx, [ib_L_str_8]
        lea rcx, [ib_L_str_2]
        xor r8d, r8d
        push 100
        pop r9
        lea rax, [inputbox_entry]
        push rax
        lea rax, [OnRedraw]
        push rax
        call qword[rbp - 48]
        add rsp, 16
        mov dword[error], eax
        test eax, eax
        jne ib_LBB0_22
        lea rdi, [rbp - 160]
        call title
ib_LBB0_22:
        call OnRedraw
        jmp ib_LBB0_4
ib_LBB0_23:
        xor r14d, r14d
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
ib_LBB0_24:
        mov eax, r14d
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
title:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        xor ecx, ecx
ib_LBB1_1:
        cmp rcx, 255
        je ib_LBB1_2
        cmp byte[rdx + rcx], 0
        je ib_LBB1_3
        inc rcx
        jmp ib_LBB1_1
ib_LBB1_2:
        mov ecx, 255
ib_LBB1_3:
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
OnRedraw:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 13
        pop rbx
        mov esi, 157
        mov edx, 315
        mov ecx, 176
        mov r8d, 16777215
        mov rdi, rbx
        call native_call
        mov esi, 157
        mov edx, 524369
        mov ecx, 3932193
        mov r8d, 16711680
        mov rdi, rbx
        call native_call
        mov esi, 157
        mov edx, 6815825
        mov ecx, 3932193
        mov r8d, 65280
        mov rdi, rbx
        call native_call
        mov esi, 157
        mov edx, 13107293
        mov ecx, 3932193
        mov r8d, 16776960
        mov rdi, rbx
        call native_call
        lea rdx, [ib_L_str_9]
        push 16
        pop rdi
        push 68
        pop rbx
        mov esi, ebx
        xor ecx, ecx
        call text
        lea rdx, [ib_L_str_10]
        push 116
        pop rdi
        mov esi, ebx
        xor ecx, ecx
        call text
        lea rdx, [ib_L_str_11]
        mov edi, 203
        mov esi, ebx
        xor ecx, ecx
        call text
        cmp dword[error], 0
        je ib_LBB2_1
        lea rdx, [ib_L_str_12]
        push 8
        pop rdi
        push 120
        pop rsi
        mov ecx, 11534336
        add rsp, 8
        pop rbx
        pop rbp
        jmp text
ib_LBB2_1:
        add rsp, 8
        pop rbx
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        mov r8, rdx
        mov edx, edi
        shl edx, 16
        or edx, esi
        or ecx, -1342177280
        push 13
        pop rdi
        mov esi, 159
        pop rbp
        jmp native_call
ib_L_str:
        db 47,76,73,66,47,73,78,80,85,84,66,79,88,46,75,54,52,0
ib_L_str_1:
        db 73,110,112,117,116,66,111,120,0
ib_L_str_2:
        db 84,101,115,116,32,73,110,112,117,116,66,111,120,0
ib_L_str_3:
        db 73,110,112,117,116,0
ib_L_str_4:
        db 69,110,116,101,114,32,110,101,119,32,108,101,102,116,0
ib_L_str_5:
        db 69,110,116,101,114,32,110,101,119,32,116,111,112,0
ib_L_str_6:
        db 49,48,48,0
ib_L_str_7:
        db 55,48,0
ib_L_str_8:
        db 69,110,116,101,114,32,110,101,119,32,99,97,112,116,105,111,110,0
ib_L_str_9:
        db 83,101,116,32,76,101,102,116,0
ib_L_str_10:
        db 83,101,116,32,84,111,112,0
ib_L_str_11:
        db 83,101,116,32,67,97,112,116,105,111,110,0
ib_L_str_12:
        db 69,114,114,111,114,0
virtual at 0x100600000
        align 4
error:
        rb 4
assert $ - 0x100600000 <= 4096
end virtual
