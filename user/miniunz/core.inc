; Generated native x86-64 assembly.
miniunz_options:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov qword[rbp - 56], rdi
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne miniunz_LBB0_1
        lea rax, [cli_text]
        lea r15, [rbp - 64]
        mov qword[r15], rax
        lea rbx, [miniunz_L_str]
        lea r14, [archive_path]
        lea r13, [filter_count]
miniunz_LBB0_10:
        lea rdi, [rbp - 56]
        mov rsi, r15
        lea rdx, [rbp - 48]
        call next_arg
        test rax, rax
        je miniunz_LBB0_35
        mov r12, rax
        cmp dword[rbp - 48], 0
        jne miniunz_LBB0_12
        cmp byte[r14], 0
        je miniunz_LBB0_32
        cmp dword[r13], 0
        jne miniunz_LBB0_13
        mov dword[r13], 1
        lea rax, [cli_filters]
        mov qword[rax], r12
        jmp miniunz_LBB0_10
miniunz_LBB0_32:
        mov rdi, r14
        mov rsi, r12
        call native_path
        test eax, eax
        jne miniunz_LBB0_10
        jmp miniunz_LBB0_13
miniunz_LBB0_12:
        mov cl, byte[r12 + 1]
        test cl, cl
        je miniunz_LBB0_13
        add r12, 2
        mov rsi, 563499709366400
        lea rdi, [list_only]
        mov r8, 2251804109176833
        lea r9, [flatten]
miniunz_LBB0_15:
        test cl, cl
        je miniunz_LBB0_10
        movzx eax, cl
        or cl, 32
        lea edx, [rax - 69]
        cmp edx, 51
        ja miniunz_LBB0_20
        bt rsi, rdx
        jb miniunz_LBB0_28
        bt r8, rdx
        jae miniunz_LBB0_20
        cmp cl, 101
        sete byte[r9]
        jmp miniunz_LBB0_29
miniunz_LBB0_28:
        mov byte[rdi], 1
miniunz_LBB0_29:
        mov rax, rbx
miniunz_LBB0_30:
        mov cl, byte[r12]
        inc r12
        mov rbx, rax
        jmp miniunz_LBB0_15
miniunz_LBB0_20:
        cmp cl, 111
        jne miniunz_LBB0_22
        lea rax, [overwrite]
        mov byte[rax], 1
        jmp miniunz_LBB0_29
miniunz_LBB0_22:
        add eax, -68
        cmp eax, 44
        ja miniunz_LBB0_13
        mov rdx, 17596481015809
        bt rdx, rax
        jae miniunz_LBB0_13
        cmp byte[r12], 0
        jne miniunz_LBB0_13
        cmp cl, 100
        sete byte[rbp - 41]
        lea rdi, [rbp - 56]
        mov rsi, r15
        lea rdx, [rbp - 48]
        call next_arg
        test rax, rax
        sete cl
        or cl, byte[rbp - 41]
        je miniunz_LBB0_26
        test rax, rax
        mov rsi, 563499709366400
        lea rdi, [list_only]
        mov r8, 2251804109176833
        lea r9, [flatten]
        je miniunz_LBB0_13
        jmp miniunz_LBB0_30
miniunz_LBB0_26:
        lea rcx, [password]
        mov qword[rcx], rax
        mov rax, rbx
        mov rsi, 563499709366400
        lea rdi, [list_only]
        mov r8, 2251804109176833
        lea r9, [flatten]
        jmp miniunz_LBB0_30
miniunz_LBB0_1:
        lea r14, [cli_text]
        lea rsi, [miniunz_L__const_launch_prefix]
        mov rdi, r14
        call copy
        lea rdx, [r14 + 8]
        push 10
        pop rdi
        push 31
        pop rsi
        mov ecx, 4088
        xor r8d, r8d
        call native_call
        push 1
        pop rdi
        test rax, rax
        jle miniunz_LBB0_38
        mov rcx, -4294967296
        mov rdx, 4294967296
        mov rsi, rbx
miniunz_LBB0_3:
        add rcx, rdx
        cmp byte[rsi], 0
        lea rsi, [rsi + 1]
        jne miniunz_LBB0_3
        sar rcx, 32
        add rcx, rax
        add rcx, 10
        cmp rcx, 4095
        jg miniunz_LBB0_38
        xor ecx, ecx
miniunz_LBB0_6:
        cmp rax, rcx
        je miniunz_LBB0_8
        cmp byte[r14 + rcx + 8], 34
        lea rcx, [rcx + 1]
        jne miniunz_LBB0_6
        jmp miniunz_LBB0_38
miniunz_LBB0_13:
        push -1
        pop rdi
        jmp miniunz_LBB0_38
miniunz_LBB0_35:
        mov rax, qword[rbp - 56]
        cmp byte[rax], 0
        push -1
        pop rdi
        jne miniunz_LBB0_38
        cmp byte[r14], 0
        je miniunz_LBB0_38
        lea rdi, [output_path]
        mov rsi, rbx
        call native_path
        xor ecx, ecx
        cmp eax, 1
        setae cl
        lea edi, [rcx + 2*rcx]
        dec edi
        jmp miniunz_LBB0_38
miniunz_LBB0_8:
        mov word[r14 + rax + 8], 8226
        lea rdi, [r14 + rax]
        add rdi, 10
        mov rsi, rbx
        call copy
        lea rdx, [miniunz_L_str_1]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, r14
        xor r8d, r8d
        call native_call
        xor edi, edi
        test rax, rax
        setle dil
miniunz_LBB0_38:
        mov eax, edi
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
next_arg:
        push rbp
        mov rbp, rsp
        mov r8, qword[rdi]
miniunz_LBB1_1:
        movzx eax, byte[r8]
        cmp eax, 32
        je miniunz_LBB1_3
        cmp eax, 9
        jne miniunz_LBB1_4
miniunz_LBB1_3:
        inc r8
        jmp miniunz_LBB1_1
miniunz_LBB1_4:
        mov qword[rdi], r8
        mov al, byte[r8]
        test al, al
        je miniunz_LBB1_5
        mov rcx, qword[rsi]
        xor r9d, r9d
        cmp al, 34
        sete r9b
        xor r10d, r10d
        cmp al, 45
        sete r10b
        mov dword[rdx], r10d
        lea rdx, [r8 + r9]
        add r9, r8
        inc r9
miniunz_LBB1_7:
        movzx r8d, byte[rdx]
        test r8d, r8d
        je miniunz_LBB1_13
        cmp r8d, 34
        je miniunz_LBB1_13
        cmp al, 34
        je miniunz_LBB1_12
        cmp r8d, 9
        je miniunz_LBB1_17
        cmp r8d, 32
        je miniunz_LBB1_17
miniunz_LBB1_12:
        inc rdx
        mov r10, qword[rsi]
        lea r11, [r10 + 1]
        mov qword[rsi], r11
        mov byte[r10], r8b
        inc r9
        jmp miniunz_LBB1_7
miniunz_LBB1_13:
        mov r10, qword[rsi]
        cmp rcx, r10
        je miniunz_LBB1_5
        cmp al, 34
        jne miniunz_LBB1_18
        cmp r8b, 34
        jne miniunz_LBB1_5
        mov r8b, byte[rdx + 1]
        mov rdx, r9
        jmp miniunz_LBB1_18
miniunz_LBB1_17:
        mov r10, qword[rsi]
        cmp rcx, r10
        je miniunz_LBB1_5
miniunz_LBB1_18:
        xor eax, eax
        cmp r8b, 32
        ja miniunz_LBB1_21
        movzx r8d, r8b
        mov r9, 4294967809
        bt r9, r8
        jae miniunz_LBB1_21
        lea rax, [r10 + 1]
        mov qword[rsi], rax
        mov byte[r10], 0
        mov qword[rdi], rdx
        mov rax, rcx
        jmp miniunz_LBB1_21
miniunz_LBB1_5:
        xor eax, eax
miniunz_LBB1_21:
        pop rbp
        ret
native_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        movzx r14d, byte[rsi]
        test r14d, r14d
        je miniunz_LBB2_44
        mov r15, rsi
        mov rbx, rdi
        xor eax, eax
        cmp r14d, 47
        jne miniunz_LBB2_2
miniunz_LBB2_6:
        mov ecx, eax
        or eax, 1
        mov byte[rbx + rcx], 47
miniunz_LBB2_9:
        cmp eax, 3
        jl miniunz_LBB2_10
        xor ecx, ecx
        cmp byte[rbx + 1], 58
        sete cl
        lea r14d, [2*rcx + 1]
        jmp miniunz_LBB2_12
miniunz_LBB2_2:
        cmp byte[r15 + 1], 58
        jne miniunz_LBB2_7
        cmp byte[r15 + 2], 47
        jne miniunz_LBB2_4
        mov byte[rbx], r14b
        mov al, byte[r15 + 1]
        add r15, 2
        mov byte[rbx + 1], al
        push 2
        pop rax
        jmp miniunz_LBB2_6
miniunz_LBB2_10:
        push 1
        pop r14
miniunz_LBB2_12:
        movsxd rdx, eax
        mov ecx, r14d
        cmp eax, r14d
        cmovl r14d, eax
miniunz_LBB2_13:
        cmp rdx, rcx
        jle miniunz_LBB2_16
        cmp byte[rbx + rdx - 1], 47
        jne miniunz_LBB2_15
        dec rdx
        jmp miniunz_LBB2_13
miniunz_LBB2_15:
        mov r14d, edx
miniunz_LBB2_16:
        mov esi, r14d
miniunz_LBB2_17:
        mov rax, r15
miniunz_LBB2_18:
        movzx r8d, byte[rax]
        cmp r8d, 47
        jne miniunz_LBB2_19
        inc rax
        jmp miniunz_LBB2_18
miniunz_LBB2_19:
        test r8d, r8d
        je miniunz_LBB2_43
        movsxd rdi, r14d
        xor edx, edx
        mov r9d, r8d
miniunz_LBB2_21:
        test r9b, r9b
        je miniunz_LBB2_24
        movzx r9d, r9b
        cmp r9d, 47
        je miniunz_LBB2_24
        mov r9b, byte[rax + rdx + 1]
        inc rdx
        jmp miniunz_LBB2_21
miniunz_LBB2_24:
        cmp edx, 1
        jne miniunz_LBB2_25
        lea r15, [rax + rdx]
        cmp r8b, 46
        je miniunz_LBB2_17
        jmp miniunz_LBB2_36
miniunz_LBB2_25:
        cmp edx, 2
        jne miniunz_LBB2_36
        cmp r8b, 46
        jne miniunz_LBB2_36
        cmp byte[rax + 1], 46
        jne miniunz_LBB2_36
        cmp r14d, ecx
        je miniunz_LBB2_4
        cmp r14d, ecx
        cmovge r14d, ecx
miniunz_LBB2_30:
        cmp rdi, rcx
        jle miniunz_LBB2_33
        cmp byte[rbx + rdi - 1], 47
        je miniunz_LBB2_32
        dec rdi
        jmp miniunz_LBB2_30
miniunz_LBB2_36:
        xor edi, edi
        cmp r14d, ecx
        setg dil
        lea r8d, [rdx + r14]
        add r8d, edi
        cmp r8d, 4095
        jg miniunz_LBB2_4
        test rdi, rdi
        je miniunz_LBB2_39
        inc r14d
        mov byte[rbx + rsi], 47
        mov esi, r14d
miniunz_LBB2_39:
        movsxd rdi, esi
        add rdi, rbx
        xor r8d, r8d
miniunz_LBB2_40:
        cmp edx, r8d
        je miniunz_LBB2_42
        mov r9b, byte[rax + r8]
        mov byte[rdi + r8], r9b
        inc r8
        jmp miniunz_LBB2_40
miniunz_LBB2_42:
        add esi, r8d
        mov r14d, esi
miniunz_LBB2_34:
        add rax, rdx
        mov r15, rax
        jmp miniunz_LBB2_16
miniunz_LBB2_32:
        mov r14d, edi
miniunz_LBB2_33:
        xor esi, esi
        cmp rdi, rcx
        setg sil
        sub r14d, esi
        jmp miniunz_LBB2_34
miniunz_LBB2_43:
        movsxd rax, r14d
        mov byte[rbx + rax], 0
miniunz_LBB2_44:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
miniunz_LBB2_7:
        xor r14d, r14d
        push 10
        pop rdi
        push 75
        pop rsi
        mov ecx, 4096
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        lea rcx, [rax - 2]
        cmp rcx, 4094
        ja miniunz_LBB2_44
        dec eax
        jmp miniunz_LBB2_9
miniunz_LBB2_4:
        xor r14d, r14d
        jmp miniunz_LBB2_44
copy:
        push rbp
        mov rbp, rsp
        xor eax, eax
miniunz_LBB3_1:
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        test cl, cl
        jne miniunz_LBB3_1
        pop rbp
        ret
miniunz_L_str:
        db 46,0
miniunz_L__const_launch_prefix:
        db 45,45,101,120,101,99,32,34,0
miniunz_L_str_1:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
virtual at ZIP_CLI_BSS

assert $ <= 0x1007ef000
end virtual
