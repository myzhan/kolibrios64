; Generated native x86-64 assembly.
clip_main:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        lea rdi, [cliptest_L_str_2]
        call report
        call clip_init
        test eax, eax
        je cliptest_LBB0_12
        lea rdi, [cliptest_L_str_3]
        call report
        mov dword[storage], 256
        xor eax, eax
        lea r14, [cliptest_L_str_4]
        lea rcx, [storage]
cliptest_LBB0_2:
        cmp eax, 15
        je cliptest_LBB0_4
        mov dl, byte[rax + r14]
        mov byte[rax + rcx + 12], dl
        inc rax
        jmp cliptest_LBB0_2
cliptest_LBB0_4:
        lea rsi, [storage]
        push 2
        pop rdi
        call clip_write
        test eax, eax
        je cliptest_LBB0_12
        lea rdi, [cliptest_L_str_5]
        call report
        mov byte[storage+12], 0
        lea rsi, [storage]
        push 3
        pop rdi
        lea rdx, [rbp - 20]
        call clip_read
        test eax, eax
        jne cliptest_LBB0_12
        lea rsi, [storage]
        push 88
        pop rdi
        lea rdx, [rbp - 20]
        call clip_read
        test eax, eax
        je cliptest_LBB0_7
cliptest_LBB0_12:
        lea rdi, [cliptest_L_str_1]
        push 1
        pop rbx
cliptest_LBB0_29:
        call report
        mov eax, ebx
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
cliptest_LBB0_7:
        lea rbx, [storage]
        push 2
        pop rdi
        lea rdx, [rbp - 20]
        mov rsi, rbx
        call clip_read
        cmp eax, 1
        jne cliptest_LBB0_12
        cmp dword[rbp - 20], 256
        jne cliptest_LBB0_12
        xor eax, eax
cliptest_LBB0_10:
        cmp rax, 15
        je cliptest_LBB0_13
        movzx ecx, byte[rax + rbx + 12]
        movsx edx, byte[rax + r14]
        inc rax
        cmp ecx, edx
        je cliptest_LBB0_10
        jmp cliptest_LBB0_12
cliptest_LBB0_13:
        lea rdi, [cliptest_L_str_6]
        call report
        mov dword[storage], 100000
        push 3
        pop rax
cliptest_LBB0_14:
        cmp rax, 25003
        je cliptest_LBB0_15
        mov dword[rbx + 4*rax], 12131415
        inc rax
        jmp cliptest_LBB0_14
cliptest_LBB0_15:
        lea rsi, [storage]
        push 69
        pop rdi
        call clip_write
        test eax, eax
        je cliptest_LBB0_12
        lea rdi, [cliptest_L_str_7]
        call report
        mov dword[storage], 99999
        lea rbx, [storage]
        mov byte[storage+12], 42
        push 69
        pop rdi
        lea rdx, [rbp - 20]
        mov rsi, rbx
        call clip_read
        cmp eax, -1
        jne cliptest_LBB0_12
        cmp dword[rbp - 20], 100000
        jne cliptest_LBB0_12
        cmp byte[storage+12], 42
        jne cliptest_LBB0_12
        mov dword[storage], 100000
        push 3
        pop rax
cliptest_LBB0_20:
        cmp rax, 25003
        je cliptest_LBB0_21
        and dword[rbx + 4*rax], 0
        inc rax
        jmp cliptest_LBB0_20
cliptest_LBB0_21:
        lea rbx, [storage]
        push 69
        pop rdi
        lea rdx, [rbp - 20]
        mov rsi, rbx
        call clip_read
        cmp eax, 1
        jne cliptest_LBB0_12
        cmp dword[rbp - 20], 100000
        jne cliptest_LBB0_12
        push 3
        pop rax
cliptest_LBB0_24:
        cmp rax, 25003
        je cliptest_LBB0_26
        cmp dword[rbx + 4*rax], 12131415
        lea rax, [rax + 1]
        jne cliptest_LBB0_12
        jmp cliptest_LBB0_24
cliptest_LBB0_26:
        lea rdi, [cliptest_L_str_8]
        call report
        push 69
        pop rdi
        call clip_delete
        test eax, eax
        je cliptest_LBB0_12
        lea rsi, [storage]
        push 69
        pop rdi
        lea rdx, [rbp - 20]
        call clip_read
        test eax, eax
        jne cliptest_LBB0_12
        xor ebx, ebx
        lea rdi, [cliptest_L_str]
        jmp cliptest_LBB0_29
report:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        xor eax, eax
cliptest_LBB1_1:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne cliptest_LBB1_1
        push 13
        pop rdi
        push 39
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
cliptest_L_str:
        db 116,101,115,116,32,99,111,109,112,108,101,116,101,33,10,0
cliptest_L_str_1:
        db 101,114,114,111,114,33,10,0
cliptest_L_str_2:
        db 99,108,105,112,98,111,97,114,100,32,116,101,115,116,105,110,103,32,109,111,100,117,108,101,32,108,111,97,100,101,100,10,0
cliptest_L_str_3:
        db 105,110,105,116,32,111,107,46,32,64,99,108,105,112,32,102,111,117,110,100,46,10,0
cliptest_L_str_4:
        db 67,116,104,117,108,104,117,32,70,104,116,97,103,110,0
cliptest_L_str_5:
        db 119,114,105,116,101,32,116,101,115,116,32,111,107,46,10,0
cliptest_L_str_6:
        db 114,101,97,100,32,111,107,32,111,95,79,44,32,100,97,116,97,58,32,67,116,104,117,108,104,117,32,70,104,116,97,103,110,10,0
cliptest_L_str_7:
        db 109,101,103,97,32,98,117,102,102,101,114,32,119,114,105,116,116,101,110,10,0
cliptest_L_str_8:
        db 109,101,103,97,32,98,117,102,32,114,101,97,100,58,32,49,48,48,48,48,48,32,98,121,116,101,115,32,118,101,114,105,102,105,101,100,10,0
virtual at cliptest_bss
        align 16
storage:
        rb 100012
end virtual
