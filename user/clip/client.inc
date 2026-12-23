; Generated native x86-64 assembly.
clip_init:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 536
        xor ebx, ebx
        push 13
        pop rdi
        push 1
        pop rsi
        lea rdx, [rbp - 576]
        mov ecx, 528
        xor r8d, r8d
        call native_call
        and qword[server], 0
        mov r15, rax
        test rax, rax
        cmovle r15, rbx
        lea r12, [rbp - 559]
        push 10
        pop rcx
        push 37
        pop r13
client_LBB0_1:
        sub r15, 1
        jb client_LBB0_29
        cmp byte[r12 - 9], 64
        jne client_LBB0_30
        mov al, byte[r12 - 8]
        and al, -33
        cmp al, 67
        jne client_LBB0_30
        mov al, byte[r12 - 7]
        and al, -33
        cmp al, 76
        jne client_LBB0_30
        mov al, byte[r12 - 6]
        and al, -33
        cmp al, 73
        jne client_LBB0_30
        mov al, byte[r12 - 5]
        and al, -33
        cmp al, 80
        jne client_LBB0_30
        movzx eax, byte[r12 - 4]
        test eax, eax
        je client_LBB0_13
        cmp eax, 46
        jne client_LBB0_30
        mov al, byte[r12 - 3]
        and al, -33
        cmp al, 66
        jne client_LBB0_30
        mov al, byte[r12 - 2]
        and al, -33
        cmp al, 73
        jne client_LBB0_30
        mov al, byte[r12 - 1]
        and al, -33
        cmp al, 78
        jne client_LBB0_30
        cmp byte[r12], 0
        jne client_LBB0_30
client_LBB0_13:
        mov rdx, qword[r12 - 17]
        mov r14, rcx
        mov rdi, rcx
        mov rsi, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, r14
        test rax, rax
        jg client_LBB0_14
client_LBB0_30:
        add r12, 48
        jmp client_LBB0_1
client_LBB0_14:
        mov r14, rax
        cmp qword[ipc_default_receiver.0], 0
        je client_LBB0_15
client_LBB0_26:
        mov qword[server], r14
        push 1
        pop rbx
client_LBB0_29:
        mov eax, ebx
        add rsp, 536
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
client_LBB0_15:
        xor ebx, ebx
        push 10
        pop rdi
        push 48
        pop rsi
        mov edx, 65536
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle client_LBB0_29
        mov r15, rax
        cmp byte[ipc_default_receiver.2], 1
        jne client_LBB0_20
        mov rcx, qword[ipc_default_receiver.0]
        lea rax, [rcx + 65536]
        cmp rax, r15
        jbe client_LBB0_20
        lea rdx, [r15 + 65536]
        cmp rdx, rcx
        jbe client_LBB0_20
        cmp rcx, r15
        setne cl
        cmp rdx, rax
        seta al
        or al, cl
        jne client_LBB0_28
client_LBB0_20:
        push 10
        pop rdi
        push 43
        pop rsi
        mov ecx, 65536
        mov rdx, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        je client_LBB0_21
        test eax, eax
        je client_LBB0_25
client_LBB0_28:
        xor ebx, ebx
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp client_LBB0_29
client_LBB0_21:
        mov rdx, qword[ipc_default_receiver.0]
        cmp rdx, r15
        je client_LBB0_24
        cmp byte[ipc_default_receiver.2], 1
        jne client_LBB0_24
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
client_LBB0_24:
        mov qword[ipc_default_receiver.0], r15
        mov byte[ipc_default_receiver.1], 1
client_LBB0_25:
        mov byte[ipc_default_receiver.2], 1
        jmp client_LBB0_26
clip_send:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov qword[rbp - 48], rdi
        mov r14, qword[server]
        test r14, r14
        sete cl
        lea eax, [rsi - 1]
        cmp eax, 65512
        setae dl
        xor eax, eax
        or dl, cl
        jne client_LBB1_9
        mov r15d, esi
        push 5
        pop rbx
        push 10
        pop r12
        mov r13d, ebx
client_LBB1_2:
        add r13d, -1
        jae client_LBB1_7
        mov rdi, r12
        push 44
        pop rsi
        mov rdx, r14
        mov rcx, qword[rbp - 48]
        mov r8, r15
        call native_call
        cmp rax, -12
        je client_LBB1_10
        cmp rax, -10
        je client_LBB1_10
        cmp rax, -7
        jne client_LBB1_6
client_LBB1_10:
        mov rdi, r12
        push 4
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ebx, r13d
        jmp client_LBB1_2
client_LBB1_6:
        test rax, rax
        jne client_LBB1_8
client_LBB1_7:
        xor eax, eax
        test ebx, ebx
        setne al
client_LBB1_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
client_LBB1_8:
        xor eax, eax
        jmp client_LBB1_9
clip_receive:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 56], rdi
        mov dword[rbp - 44], esi
        mov eax, esi
        mov qword[rbp - 64], rax
        xor r15d, r15d
client_LBB2_1:
        cmp r15d, 15
        ja client_LBB2_2
        cmp qword[ipc_default_receiver.0], 0
        je client_LBB2_2
        xor r14d, r14d
        mov esi, 65536
        push 15
        pop rdi
        push 100
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 65536
        jne client_LBB2_23
        mov rcx, qword[ipc_default_receiver.0]
        test rcx, rcx
        je client_LBB2_23
        xor r14d, r14d
        xor eax, eax
        push 1
        pop rdx
        lock cmpxchg	dword[rcx], edx
        jne client_LBB2_23
        mov r13, qword[ipc_default_receiver.0]
        mov ebx, dword[r13 + 4]
        cmp ebx, 25
        jb client_LBB2_13
        movzx eax, byte[ipc_default_receiver.1]
        shl eax, 16
        cmp ebx, eax
        ja client_LBB2_13
        mov eax, ebx
        mov r14, qword[r13 + 16]
        add rax, -24
        lea rcx, [r14 - 1]
        cmp rcx, rax
        jae client_LBB2_10
        mov qword[rbp - 72], r15
        lea r12d, [r14 + 16]
        push 10
        pop rdi
        push 48
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle client_LBB2_12
        mov r15, rax
        sub ebx, r14d
        lea eax, [rbx - 24]
        xor ecx, ecx
client_LBB2_15:
        cmp r12, rcx
        je client_LBB2_16
        mov dl, byte[r13 + rcx + 8]
        mov byte[r15 + rcx], dl
        inc rcx
        jmp client_LBB2_15
client_LBB2_16:
        mov eax, eax
        xor ecx, ecx
client_LBB2_17:
        cmp rax, rcx
        je client_LBB2_19
        lea edx, [r12 + rcx]
        mov dl, byte[r13 + rdx + 8]
        mov byte[r13 + rcx + 8], dl
        inc rcx
        jmp client_LBB2_17
client_LBB2_19:
        add ebx, -16
        mov rax, qword[ipc_default_receiver.0]
        mov dword[rax + 4], ebx
        mov dword[rax], 0
        mov rbx, qword[r15]
        mov r12, qword[server]
        xor r14d, r14d
        cmp rbx, r12
        jne client_LBB2_22
        mov rax, qword[rbp - 64]
        cmp qword[r15 + 8], rax
        jne client_LBB2_22
        mov rsi, r15
        add rsi, 16
        mov rdi, qword[rbp - 56]
        mov edx, dword[rbp - 44]
        call bytes_copy
        push 1
        pop rax
        mov r14d, eax
client_LBB2_22:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, qword[rbp - 72]
        inc r15d
        cmp rbx, r12
        jne client_LBB2_1
        jmp client_LBB2_23
client_LBB2_2:
        xor r14d, r14d
        jmp client_LBB2_23
client_LBB2_10:
        xor r14d, r14d
        jmp client_LBB2_13
client_LBB2_12:
        mov r13, qword[ipc_default_receiver.0]
        test r13, r13
        mov r14d, 0
        je client_LBB2_23
client_LBB2_13:
        mov dword[r13], 0
client_LBB2_23:
        mov eax, r14d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bytes_copy:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
client_LBB3_1:
        cmp eax, ecx
        je client_LBB3_3
        mov dl, byte[rsi + rcx]
        mov byte[rdi + rcx], dl
        inc rcx
        jmp client_LBB3_1
client_LBB3_3:
        pop rbp
        ret
clip_write:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], rsi
        mov r12d, dword[rsi]
        mov dword[rbp - 48], r12d
        cmp edi, 65535
        setae al
        cmp r12d, 16777217
        setae cl
        xor r15d, r15d
        or cl, al
        jne client_LBB4_7
        mov ebx, edi
        lea rdi, [packet+8]
        lea rsi, [rbp - 48]
        push 4
        pop r13
        mov edx, r13d
        call bytes_copy
        push 1
        pop rdi
        xor r15d, r15d
        mov esi, ebx
        xor edx, edx
        mov ecx, r13d
        call submit
        test eax, eax
        je client_LBB4_7
        mov dword[rbp - 44], ebx
        add qword[rbp - 56], 12
        xor r15d, r15d
        mov r14d, 65504
        xor ebx, ebx
client_LBB4_3:
        mov r13d, r12d
        sub r13d, ebx
        cmp r13d, r14d
        cmovae r13d, r14d
        mov esi, ebx
        add rsi, qword[rbp - 56]
        lea rdi, [packet+8]
        mov edx, r13d
        call bytes_copy
        lea edx, [rbx + 1]
        cmp r12d, 65505
        cmovb edx, r15d
        push 2
        pop rdi
        mov esi, dword[rbp - 44]
        mov ecx, r13d
        call submit
        test eax, eax
        je client_LBB4_7
        add r13d, ebx
        mov ebx, r13d
        cmp r13d, r12d
        jne client_LBB4_3
        push 1
        pop r15
        cmp r12d, 65505
        jb client_LBB4_7
        lea rbx, [rbp - 60]
        push 4
        pop rsi
        mov rdi, rbx
        call clip_receive
        cmp dword[rbx], r12d
        sete cl
        and cl, al
        movzx r15d, cl
client_LBB4_7:
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
submit:
        push rbp
        mov rbp, rsp
        mov word[packet], di
        lea rdi, [packet]
        mov word[packet+2], si
        mov dword[packet+4], edx
        lea esi, [rcx + 8]
        pop rbp
        jmp clip_send
clip_read:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[rdx], 0
        xor r12d, r12d
        cmp edi, 65534
        ja client_LBB6_11
        mov rbx, rdx
        mov r14, rsi
        mov r15d, edi
        push 3
        pop rdi
        xor r12d, r12d
        mov esi, r15d
        xor edx, edx
        xor ecx, ecx
        call submit
        test eax, eax
        je client_LBB6_11
        push 4
        pop rsi
        mov rdi, rbx
        call clip_receive
        test eax, eax
        je client_LBB6_11
        mov eax, dword[rbx]
        lea ecx, [rax - 16777217]
        cmp ecx, -16777216
        jb client_LBB6_11
        cmp eax, dword[r14]
        jbe client_LBB6_6
        push -1
        pop r12
        jmp client_LBB6_11
client_LBB6_6:
        mov r12, rbx
        add r14, 12
        mov qword[rbp - 48], r14
        xor r13d, r13d
client_LBB6_7:
        mov r14d, r13d
        mov ebx, dword[r12]
        mov r13d, ebx
        sub r13d, r14d
        jbe client_LBB6_10
        lea edx, [r14 + 1]
        cmp ebx, 65505
        mov eax, 0
        cmovb edx, eax
        push 4
        pop rdi
        mov esi, r15d
        xor ecx, ecx
        call submit
        test eax, eax
        je client_LBB6_10
        mov eax, 65504
        cmp r13d, eax
        cmovae r13d, eax
        mov edi, r14d
        add rdi, qword[rbp - 48]
        mov esi, r13d
        call clip_receive
        test eax, eax
        cmove r13d, eax
        add r13d, r14d
        test eax, eax
        jne client_LBB6_7
client_LBB6_10:
        xor r12d, r12d
        cmp ebx, r14d
        setbe r12b
client_LBB6_11:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clip_delete:
        push rbp
        mov rbp, rsp
        cmp edi, 65535
        ja client_LBB7_1
        mov esi, edi
        push 5
        pop rdi
        xor edx, edx
        xor ecx, ecx
        pop rbp
        jmp submit
client_LBB7_1:
        xor eax, eax
        pop rbp
        ret
virtual at client_bss
        align 8
server:
        rb 8
        align 8
ipc_default_receiver.0:
        rb 8
        align 8
ipc_default_receiver.1:
        rb 1
        align 4
ipc_default_receiver.2:
        rb 1
        align 4
packet:
        rb 65512
end virtual
