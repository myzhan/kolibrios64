; Generated native x86-64 assembly.
hash_binary:
        push rbp
        mov rbp, rsp
        cmp esi, 4
        push 4
        pop rax
        cmovb eax, esi
        xor r8d, r8d
        push 24
        pop rcx
        xor edx, edx
v2_LBB0_1:
        cmp rax, r8
        je v2_LBB0_2
        movzx r9d, byte[rdi + r8]
        shl r9d, cl
        or edx, r9d
        inc r8
        add ecx, -8
        jmp v2_LBB0_1
v2_LBB0_2:
        mov eax, esi
        push 4
        pop rsi
        xor ecx, ecx
v2_LBB0_3:
        cmp rsi, rax
        jae v2_LBB0_6
        xor cl, byte[rdi + rsi]
        inc rsi
        jmp v2_LBB0_3
v2_LBB0_6:
        movzx eax, cl
        imul eax, eax, 16843009
        xor eax, edx
        pop rbp
        ret
hash_string:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call length
        mov rdi, rbx
        mov esi, eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp hash_binary
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
v2_LBB2_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne v2_LBB2_1
        pop rbp
        ret
hash_integer:
        push rbp
        mov rbp, rsp
        mov eax, edi
        shl eax, 16
        not eax
        and eax, edi
        mov ecx, eax
        shr ecx, 5
        xor ecx, eax
        lea eax, [rcx + 8*rcx]
        mov ecx, eax
        shr ecx, 13
        xor ecx, eax
        mov edx, ecx
        shl edx, 9
        not edx
        add edx, ecx
        mov eax, edx
        shr eax, 17
        xor eax, edx
        pop rbp
        ret
key_string_set:
        test rsi, rsi
        je v2_LBB4_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        mov rdi, rsi
        call length
        push 1
        pop rsi
        mov rdi, r15
        mov rdx, r14
        mov ecx, eax
        mov r8, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp put
v2_LBB4_1:
        xor eax, eax
        ret
put:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je v2_LBB5_1
        mov ebx, ecx
        mov r12, rdx
        mov r15d, esi
        mov r14, rdi
        cmp esi, 3
        je v2_LBB5_5
        test r12, r12
        jne v2_LBB5_5
        test ebx, ebx
        je v2_LBB5_5
v2_LBB5_1:
        xor r13d, r13d
        jmp v2_LBB5_13
v2_LBB5_5:
        mov qword[rbp - 56], r8
        mov edi, r15d
        mov rsi, r12
        mov edx, ebx
        call home
        mov r13, qword[r14]
        test r13, r13
        mov dword[rbp - 44], eax
        jne v2_LBB5_7
        mov rdi, r14
        call grow
        mov r13, rax
        mov eax, dword[rbp - 44]
        test r13, r13
        je v2_LBB5_1
v2_LBB5_7:
        mov rdi, r13
        mov esi, r15d
        mov rdx, r12
        mov ecx, ebx
        mov r8d, eax
        call slot
        cmp dword[rax + 16], 0
        jne v2_LBB5_12
        mov ecx, dword[r13]
        mov edx, dword[r13 + 4]
        mov esi, edx
        shr esi, 2
        sub edx, esi
        cmp ecx, edx
        jb v2_LBB5_11
        mov rdi, r14
        call grow
        test rax, rax
        je v2_LBB5_1
        mov r13, rax
        mov rdi, rax
        mov esi, r15d
        mov rdx, r12
        mov ecx, ebx
        mov r8d, dword[rbp - 44]
        call slot
        mov ecx, dword[r13]
v2_LBB5_11:
        inc ecx
        mov dword[r13], ecx
v2_LBB5_12:
        mov rcx, qword[rbp - 56]
        mov qword[rax], r12
        mov qword[rax + 8], rcx
        mov dword[rax + 16], r15d
        mov ecx, dword[rbp - 44]
        mov dword[rax + 20], ecx
        mov dword[rax + 24], ebx
        and dword[rax + 28], 0
v2_LBB5_13:
        mov rax, r13
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
key_binary_set:
        push rbp
        mov rbp, rsp
        mov r8, rdx
        mov rdx, rsi
        push 2
        pop rsi
        pop rbp
        jmp put
key_integer_set:
        push rbp
        mov rbp, rsp
        mov r8, rdx
        mov ecx, esi
        push 3
        pop rsi
        xor edx, edx
        pop rbp
        jmp put
key_string_get:
        test rsi, rsi
        je v2_LBB8_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call length
        push 1
        pop rsi
        mov rdi, r14
        mov rdx, rbx
        mov ecx, eax
        pop rbx
        pop r14
        pop rbp
        jmp lookup
v2_LBB8_1:
        xor eax, eax
        ret
lookup:
        test rdi, rdi
        je v2_LBB9_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12, qword[rdi]
        test r12, r12
        je v2_LBB9_4
        mov ebx, ecx
        mov r14, rdx
        mov r15d, esi
        cmp esi, 3
        je v2_LBB9_8
        test r14, r14
        jne v2_LBB9_8
        test ebx, ebx
        jne v2_LBB9_4
v2_LBB9_8:
        mov edi, r15d
        mov rsi, r14
        mov edx, ebx
        call home
        mov rdi, r12
        mov esi, r15d
        mov rdx, r14
        mov ecx, ebx
        mov r8d, eax
        call slot
        cmp dword[rax + 16], 0
        je v2_LBB9_4
        mov rax, qword[rax + 8]
        jmp v2_LBB9_10
v2_LBB9_4:
        xor eax, eax
v2_LBB9_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
v2_LBB9_1:
        xor eax, eax
        ret
key_binary_get:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        mov rdx, rsi
        push 2
        pop rsi
        pop rbp
        jmp lookup
key_integer_get:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        push 3
        pop rsi
        xor edx, edx
        pop rbp
        jmp lookup
array_count:
        xor eax, eax
        test rdi, rdi
        je v2_LBB12_3
        mov rcx, qword[rdi]
        test rcx, rcx
        je v2_LBB12_3
        push rbp
        mov rbp, rsp
        mov eax, dword[rcx]
        pop rbp
v2_LBB12_3:
        ret
array_free:
        test rdi, rdi
        je v2_LBB13_5
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdx, qword[rdi]
        test rdx, rdx
        je v2_LBB13_4
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne v2_LBB13_4
        and qword[rbx], 0
v2_LBB13_4:
        add rsp, 8
        pop rbx
        pop rbp
v2_LBB13_5:
        ret
home:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edx
        cmp edi, 3
        jne v2_LBB14_1
v2_LBB14_4:
        mov edi, ebx
        pop rbx
        pop r14
        pop rbp
        jmp hash_integer
v2_LBB14_1:
        mov r14, rsi
        cmp ebx, 4
        push 4
        pop rsi
        cmovb esi, ebx
        mov rdi, r14
        call hash_binary
        mov ecx, ebx
        push 4
        pop rdx
        mov ebx, eax
v2_LBB14_2:
        cmp rdx, rcx
        jae v2_LBB14_4
        movzx eax, byte[r14 + rdx]
        xor ebx, eax
        imul ebx, ebx, 16777619
        inc rdx
        jmp v2_LBB14_2
grow:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, qword[rdi]
        test r14, r14
        je v2_LBB15_1
        mov eax, dword[r14 + 4]
        cmp eax, 1073741823
        jbe v2_LBB15_4
        xor r12d, r12d
        jmp v2_LBB15_15
v2_LBB15_1:
        mov qword[rbp - 48], rdi
        mov ebx, 255
        jmp v2_LBB15_5
v2_LBB15_4:
        mov qword[rbp - 48], rdi
        lea ebx, [2*rax + 1]
v2_LBB15_5:
        mov r13d, ebx
        shl r13, 5
        lea rdx, [r13 + 8]
        xor r12d, r12d
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle v2_LBB15_15
        mov r15, rax
        mov dword[rax + 4], ebx
        test r14, r14
        je v2_LBB15_8
        mov r12d, dword[r14]
v2_LBB15_8:
        mov dword[r15], r12d
        xor eax, eax
        mov rbx, qword[rbp - 48]
v2_LBB15_9:
        cmp r13, rax
        je v2_LBB15_10
        and dword[r15 + rax + 24], 0
        add rax, 32
        jmp v2_LBB15_9
v2_LBB15_10:
        test r14, r14
        je v2_LBB15_14
        lea r12, [r14 + 8]
        xor r13d, r13d
v2_LBB15_12:
        mov eax, dword[r14 + 4]
        cmp r13, rax
        jae v2_LBB15_13
        mov esi, dword[r12 + 16]
        test esi, esi
        je v2_LBB15_18
        mov rdx, qword[r12]
        mov ecx, dword[r12 + 24]
        mov r8d, dword[r12 + 20]
        mov rdi, r15
        call slot
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rax], xmm0
        movups dqword[rax + 16], xmm1
v2_LBB15_18:
        inc r13
        add r12, 32
        jmp v2_LBB15_12
v2_LBB15_13:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
v2_LBB15_14:
        mov qword[rbx], r15
        mov r12, r15
v2_LBB15_15:
        mov rax, r12
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
slot:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r9, rdx
        mov r10d, dword[rdi + 4]
        xor r11d, r11d
        mov eax, r8d
        xor edx, edx
        div r10d
        add rdi, 8
        mov ebx, ecx
v2_LBB16_1:
        mov r14d, edx
        shl r14, 5
        lea rax, [rdi + r14]
        mov r14d, dword[rdi + r14 + 16]
        test r14d, r14d
        je v2_LBB16_10
        cmp esi, r14d
        jne v2_LBB16_9
        cmp dword[rax + 20], r8d
        jne v2_LBB16_9
        cmp dword[rax + 24], ecx
        jne v2_LBB16_9
        cmp esi, 3
        je v2_LBB16_10
        mov r14, qword[rax]
        xor r15d, r15d
v2_LBB16_7:
        cmp ebx, r15d
        je v2_LBB16_10
        mov r12b, byte[r9 + r15]
        cmp r12b, byte[r14 + r15]
        lea r15, [r15 + 1]
        je v2_LBB16_7
v2_LBB16_9:
        inc edx
        cmp edx, r10d
        cmove edx, r11d
        jmp v2_LBB16_1
v2_LBB16_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
virtual at image_end

assert $ - image_end <= 0
end virtual
