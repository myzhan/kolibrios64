; Generated native x86-64 assembly.
Main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea rdx, [gb_L_str]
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
        js gb_LBB0_15
        mov rbx, rax
        lea rcx, [gb_L_str_1]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call native_call
        test rax, rax
        jle gb_LBB0_15
        lea rcx, [gb_L_str_2]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle gb_LBB0_15
        lea rcx, [gb_L_str_3]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle gb_LBB0_15
        mov r15, rax
        lea rcx, [gb_L_str_4]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle gb_LBB0_15
        mov r12, rax
        lea rcx, [gb_L_str_5]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle gb_LBB0_15
        mov r13, rax
        lea rcx, [gb_L_str_6]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle gb_LBB0_15
        mov qword[rbp - 48], rax
        lea rcx, [gb_L_str_7]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle gb_LBB0_15
        lea rcx, [gb_L_str_8]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle gb_LBB0_15
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 180000
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle gb_LBB0_15
        mov rcx, 858993459500
        lea r14, [rbp - 72]
        mov qword[r14], rcx
        mov qword[r14 + 8], rax
        and qword[r14 + 16], 0
        mov rdi, r14
        xor esi, esi
        xor edx, edx
        mov ecx, 300
        mov r8d, 200
        xor r9d, r9d
        call r13
        push 8
        pop rdx
        push 4
        pop rcx
        push 12
        pop r8
        mov rdi, r14
        mov esi, ecx
        mov r9d, 16711680
        call r13
        push 10
        pop rsi
        mov rdi, r14
        push 8
        pop rdx
        push 4
        pop rcx
        push 12
        pop r8
        mov r9d, 65280
        call r13
        push 16
        pop rsi
        mov rdi, r14
        push 8
        pop rdx
        push 4
        pop rcx
        push 12
        pop r8
        mov r9d, 255
        call r13
        push 50
        pop rcx
        push 30
        pop rdx
        mov rdi, r14
        push 4
        pop r13
        mov esi, r13d
        mov r8d, edx
        mov r9d, 16777215
        call r15
        push 55
        pop rsi
        push 120
        pop rcx
        push 60
        pop r8
        mov rdi, r14
        mov edx, r13d
        mov r13d, r8d
        mov r9d, 15790131
        call r15
        push 65
        pop rsi
        push 24
        pop rdx
        push 100
        pop rcx
        mov rdi, r14
        mov r8d, r13d
        mov r9d, 2123263
        call r12
        push 95
        pop rdx
        push 40
        pop rcx
        mov rdi, r14
        push 55
        pop rsi
        mov r8d, 2162464
        call qword[rbp - 48]
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdx, [gb_L_str_9]
        push 13
        pop rbx
        push 35
        pop rsi
        push 5
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 31
        pop rsi
        mov edx, 14156126
        mov ecx, 3276850
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        push 1
        pop rcx
        test rax, rax
        js gb_LBB0_11
        push 15
        pop r15
        push -1
        pop r12
        mov r13, -9223372036854775792
gb_LBB0_13:
        mov esi, 157
        mov edx, 350
        mov ecx, 216
        mov r8d, 15790320
        push 13
        pop rdi
        call native_call
        mov rdi, qword[rbp - 64]
        call paint_image
        test rax, rax
        js gb_LBB0_14
gb_LBB0_16:
        xor r14d, r14d
        mov esi, 2065
        mov rdi, r15
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, r13
        jne gb_LBB0_15
        mov rbx, rax
        test bl, 1
        je gb_LBB0_19
        push 2
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
gb_LBB0_19:
        bt ebx, 11
        jb gb_LBB0_13
        jmp gb_LBB0_16
gb_LBB0_11:
        mov r14d, ecx
gb_LBB0_15:
        mov eax, r14d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gb_LBB0_14:
        push 1
        pop rax
        mov r14d, eax
        jmp gb_LBB0_15
gb_L_str:
        db 47,76,73,66,47,71,66,76,73,66,46,75,54,52,0
gb_L_str_1:
        db 103,98,95,112,105,120,101,108,95,115,101,116,0
gb_L_str_2:
        db 103,98,95,112,105,120,101,108,95,103,101,116,0
gb_L_str_3:
        db 103,98,95,108,105,110,101,0
gb_L_str_4:
        db 103,98,95,114,101,99,116,0
gb_L_str_5:
        db 103,98,95,98,97,114,0
gb_L_str_6:
        db 103,98,95,99,105,114,99,108,101,0
gb_L_str_7:
        db 103,98,95,105,109,97,103,101,95,115,101,116,0
gb_L_str_8:
        db 103,98,95,105,109,97,103,101,95,115,101,116,95,116,0
gb_L_str_9:
        db 71,66,76,73,66,0
virtual at 0x100600000

assert $ - 0x100600000 <= 0
end virtual
