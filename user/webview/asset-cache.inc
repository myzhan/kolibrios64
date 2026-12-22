assert ASSET_SHEET = 4 & WIRE_BYTES = 1048576 & URL_MAX = 4095
; Generated native x86-64 assembly.
cache2_trim:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov esi, esi
        add rsi, rdi
        mov r9, rdi
wvassets_LBB0_1:
        cmp r9, rsi
        jae wvassets_LBB0_2
        cmp qword[r9], r8
        ja wvassets_LBB0_15
        and qword[r9], 0
        sub eax, dword[r9 + 8]
wvassets_LBB0_15:
        mov r10d, dword[r9 + 8]
        add r9, r10
        jmp wvassets_LBB0_1
wvassets_LBB0_2:
        xor r8d, r8d
wvassets_LBB0_3:
        cmp ecx, 4
        setne r9b
        test r8d, r8d
        setne r10b
        cmp r8d, 1
        ja wvassets_LBB0_17
        and r9b, r10b
        jne wvassets_LBB0_17
        mov r9, rdi
wvassets_LBB0_6:
        cmp r9, rsi
        jae wvassets_LBB0_16
        lea r10d, [rax + rdx]
        cmp r10d, 8388609
        jb wvassets_LBB0_17
        cmp qword[r9], 0
        je wvassets_LBB0_12
        test r8d, r8d
        jne wvassets_LBB0_11
        cmp dword[r9 + 12], 4
        je wvassets_LBB0_12
wvassets_LBB0_11:
        and qword[r9], 0
        sub eax, dword[r9 + 8]
wvassets_LBB0_12:
        mov r10d, dword[r9 + 8]
        add r9, r10
        jmp wvassets_LBB0_6
wvassets_LBB0_16:
        inc r8d
        jmp wvassets_LBB0_3
wvassets_LBB0_17:
        pop rbp
        ret
asset_lookup:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, dword[rdi + 8]
        mov r11d, edx
        xor eax, eax
        xor r15d, r15d
wvassets_LBB1_1:
        cmp r15d, r14d
        jae wvassets_LBB1_13
        mov rbx, qword[rdi]
        mov r10d, r15d
        add r15d, dword[rbx + r10 + 8]
        cmp qword[rbx + r10], r8
        jbe wvassets_LBB1_1
        add rbx, r10
        cmp dword[rbx + 12], ecx
        jne wvassets_LBB1_1
        cmp dword[rbx + 16], edx
        jne wvassets_LBB1_1
        lea r10, [rbx + 24]
        xor r12d, r12d
wvassets_LBB1_6:
        cmp r11, r12
        je wvassets_LBB1_10
        mov r13b, byte[r10 + r12]
        cmp r13b, byte[rsi + r12]
        jne wvassets_LBB1_9
        inc r12
        jmp wvassets_LBB1_6
wvassets_LBB1_9:
        cmp r11d, r12d
        jne wvassets_LBB1_1
wvassets_LBB1_10:
        test r9, r9
        je wvassets_LBB1_11
        add r10, r11
        mov edx, dword[rbx + 20]
        mov rdi, r9
        mov rsi, r10
        call copy_bytes
        mov eax, dword[rbx + 20]
        jmp wvassets_LBB1_13
wvassets_LBB1_11:
        and qword[rbx], 0
wvassets_LBB1_13:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
copy_bytes:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
wvassets_LBB2_1:
        cmp eax, ecx
        je wvassets_LBB2_3
        mov dl, byte[rsi + rcx]
        mov byte[rdi + rcx], dl
        inc rcx
        jmp wvassets_LBB2_1
wvassets_LBB2_3:
        pop rbp
        ret
asset_store:
        test r8d, r8d
        je wvassets_LBB3_23
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, r8d
        mov r12, rcx
        mov r14, rdi
        mov ecx, dword[rsi + 20]
        cmp ecx, 4
        setne al
        cmp r8d, 262145
        setae dil
        cmp r8d, 1048576
        ja wvassets_LBB3_22
        and dil, al
        jne wvassets_LBB3_22
        mov eax, dword[rsi + 16]
        cmp eax, 4095
        ja wvassets_LBB3_22
        mov r8, qword[rsi]
        cmp qword[rsi + 8], r8
        jbe wvassets_LBB3_22
        mov qword[rbp - 72], rdx
        mov qword[rbp - 48], rsi
        lea r15d, [rbx + rax]
        add r15d, 31
        and r15d, 8388600
        mov rdi, qword[r14]
        mov esi, dword[r14 + 8]
        mov edx, r15d
        call cache2_trim
        mov edx, dword[r14 + 8]
        cmp eax, edx
        mov qword[rbp - 64], r15
        mov qword[rbp - 56], rax
        je wvassets_LBB3_9
        mov qword[rbp - 80], r12
        xor r13d, r13d
        xor r12d, r12d
wvassets_LBB3_7:
        cmp r13d, edx
        jae wvassets_LBB3_8
        mov rcx, qword[r14]
        mov esi, r13d
        mov r15d, dword[rcx + rsi + 8]
        cmp qword[rcx + rsi], 0
        je wvassets_LBB3_16
        cmp r12d, r13d
        je wvassets_LBB3_15
        add rsi, rcx
        mov edi, r12d
        add rdi, rcx
        mov edx, r15d
        call copy_bytes
        mov edx, dword[r14 + 8]
wvassets_LBB3_15:
        add r12d, r15d
wvassets_LBB3_16:
        add r13d, r15d
        jmp wvassets_LBB3_7
wvassets_LBB3_8:
        mov dword[r14 + 8], r12d
        mov r12, qword[rbp - 80]
        mov r15, qword[rbp - 64]
        mov rax, qword[rbp - 56]
wvassets_LBB3_9:
        lea r13d, [rax + r15]
        cmp r13d, 8388608
        mov r8, qword[rbp - 48]
        mov rsi, qword[rbp - 72]
        ja wvassets_LBB3_22
        mov ecx, dword[r14 + 12]
        cmp r13d, ecx
        jbe wvassets_LBB3_11
        test ecx, ecx
        mov eax, 16384
        cmovne eax, ecx
wvassets_LBB3_18:
        mov r15d, eax
        lea eax, [r15 + r15]
        cmp r15d, r13d
        jb wvassets_LBB3_18
        mov rdi, r14
        mov esi, r15d
        call asset_resize
        test rax, rax
        mov r8, qword[rbp - 48]
        mov rsi, qword[rbp - 72]
        jle wvassets_LBB3_22
        mov qword[r14], rax
        mov dword[r14 + 12], r15d
        jmp wvassets_LBB3_21
wvassets_LBB3_11:
        mov rax, qword[r14]
wvassets_LBB3_21:
        mov ecx, dword[rbp - 56]
        lea rdx, [rax + rcx]
        mov qword[rbp - 48], rdx
        mov rdx, qword[r8 + 8]
        lea rdi, [rax + rcx]
        add rdi, 24
        mov qword[rdi - 24], rdx
        mov rax, qword[rbp - 64]
        mov dword[rdi - 16], eax
        mov edx, dword[r8 + 16]
        mov dword[rdi - 8], edx
        mov eax, dword[r8 + 20]
        mov dword[rdi - 12], eax
        mov dword[rdi - 4], ebx
        mov r15, r8
        call copy_bytes
        mov eax, dword[r15 + 16]
        mov rcx, qword[rbp - 48]
        lea rdi, [rax + rcx]
        add rdi, 24
        mov rsi, r12
        mov edx, ebx
        call copy_bytes
        mov dword[r14 + 8], r13d
wvassets_LBB3_22:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
wvassets_LBB3_23:
        ret
virtual at 0

end virtual
