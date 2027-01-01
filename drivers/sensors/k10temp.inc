; Generated native x86-64 assembly.
read_temp_info:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        push -1
        pop rax
        lea edi, [rsi - 3]
        cmp edi, 2
        jb thermal64_LBB0_9
        cmp esi, 2
        je thermal64_LBB0_8
        cmp esi, 1
        jne thermal64_LBB0_24
        test edx, edx
        je thermal64_LBB0_17
        cmp edx, 1
        jne thermal64_LBB0_6
        mov edi, dword[rcx]
        and edi, 1
        jmp thermal64_LBB0_10
thermal64_LBB0_9:
        mov edi, dword[rcx]
        and edi, 4
        jmp thermal64_LBB0_10
thermal64_LBB0_8:
        mov edi, dword[rcx]
        and edi, 2
thermal64_LBB0_10:
        test edi, edi
        je thermal64_LBB0_24
        cmp esi, 4
        je thermal64_LBB0_22
        cmp esi, 2
        je thermal64_LBB0_20
        cmp esi, 3
        je thermal64_LBB0_21
        cmp esi, 1
        jne thermal64_LBB0_24
        cmp edx, 1
        je thermal64_LBB0_18
        test edx, edx
        jne thermal64_LBB0_19
thermal64_LBB0_17:
        add rcx, 4
        jmp thermal64_LBB0_23
thermal64_LBB0_20:
        add rcx, 12
        jmp thermal64_LBB0_23
thermal64_LBB0_21:
        add rcx, 16
        jmp thermal64_LBB0_23
thermal64_LBB0_22:
        add rcx, 20
        jmp thermal64_LBB0_23
thermal64_LBB0_6:
        lea r8d, [rdx - 2]
        cmp r8d, 7
        ja thermal64_LBB0_24
        mov r9d, dword[rcx + 24]
        xor edi, edi
        bt r9d, r8d
        setb dil
        jmp thermal64_LBB0_10
thermal64_LBB0_18:
        add rcx, 8
        jmp thermal64_LBB0_23
thermal64_LBB0_19:
        movsxd rax, edx
        lea rcx, [rcx + 4*rax]
        add rcx, 24
thermal64_LBB0_23:
        mov eax, dword[rcx]
thermal64_LBB0_24:
        pop rbp
        ret
read_all_info:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        lea r12, [k10temp_out]
        xor r14d, r14d
        push 1
        pop r15
thermal64_LBB1_1:
        cmp r14, 10
        je thermal64_LBB1_2
        mov rdi, rbx
        mov esi, r15d
        mov edx, r14d
        call read_temp_info
        mov dword[r12], eax
        inc r14
        add r12, 4
        jmp thermal64_LBB1_1
thermal64_LBB1_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
detect_amd:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ecx, ecx
        lea rbx, [node_snapshot]
thermal64_LBB2_1:
        mov r14d, ecx
        cmp ecx, 8
        je thermal64_LBB2_3
        mov edi, r14d
        mov rsi, rbx
        call read_sensor
        lea ecx, [r14 + 1]
        test eax, eax
        jne thermal64_LBB2_1
thermal64_LBB2_3:
        xor eax, eax
        cmp r14d, 8
        adc eax, -1
        pop rbx
        pop r14
        pop rbp
        ret
service_proc:
        push -1
        pop rax
        cmp qword[rdi + 8], 0
        je thermal64_LBB3_1
thermal64_LBB3_9:
        ret
thermal64_LBB3_1:
        cmp qword[rdi + 24], 52
        jne thermal64_LBB3_9
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov rcx, qword[rdi + 16]
        test rcx, rcx
        je thermal64_LBB3_3
        cmp rcx, 4
        jne thermal64_LBB3_8
        mov edi, dword[rdi + 32]
        cmp edi, 7
        jbe thermal64_LBB3_6
        jmp thermal64_LBB3_8
thermal64_LBB3_3:
        xor edi, edi
thermal64_LBB3_6:
        lea r14, [node_snapshot]
        mov rsi, r14
        call read_sensor
        test eax, eax
        je thermal64_LBB3_10
        push -7
        pop rax
thermal64_LBB3_8:
        pop rbx
        pop r14
        pop rbp
        ret
thermal64_LBB3_10:
        mov qword[k10temp_device], r14
        lea rdi, [k10temp_device]
        call read_all_info
        mov rcx, qword[k10temp_device]
        push -1
        pop rax
        test byte[rcx], 2
        mov edx, eax
        je thermal64_LBB3_12
        mov edx, dword[rcx + 12]
thermal64_LBB3_12:
        mov dword[k10temp_out+40], edx
        test byte[rcx], 4
        mov edx, eax
        je thermal64_LBB3_14
        mov edx, dword[rcx + 16]
thermal64_LBB3_14:
        mov dword[k10temp_out+44], edx
        test byte[rcx], 4
        je thermal64_LBB3_16
        mov eax, dword[rcx + 20]
thermal64_LBB3_16:
        mov dword[k10temp_out+48], eax
        xor ecx, ecx
        push 52
        pop rax
        lea rdx, [k10temp_out]
thermal64_LBB3_17:
        cmp rcx, 52
        je thermal64_LBB3_8
        mov sil, byte[rcx + rdx]
        mov byte[rbx + rcx], sil
        inc rcx
        jmp thermal64_LBB3_17
virtual at driver_bss
        align 4
k10temp_out:
        rb 52
        align 4
node_snapshot:
        rb 64
        align 8
k10temp_device:
        rb 8
end virtual
