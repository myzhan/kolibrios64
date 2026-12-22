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
        ja wvassets_LBB0_14
        and qword[r9], 0
        sub eax, dword[r9 + 8]
wvassets_LBB0_14:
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
        ja wvassets_LBB0_16
        and r9b, r10b
        jne wvassets_LBB0_16
        mov r9, rdi
wvassets_LBB0_6:
        cmp r9, rsi
        jae wvassets_LBB0_15
        lea r10d, [rax + rdx]
        cmp r10d, 8388609
        jb wvassets_LBB0_16
        cmp qword[r9], 0
        je wvassets_LBB0_11
        xor r10d, r10d
        cmp ecx, 4
        setne r10b
        xor r11d, r11d
        cmp dword[r9 + 12], 4
        sete r11b
        test r8d, r8d
        cmovne r11d, r10d
        test r11b, r11b
        jne wvassets_LBB0_11
        and qword[r9], 0
        sub eax, dword[r9 + 8]
wvassets_LBB0_11:
        mov r10d, dword[r9 + 8]
        add r9, r10
        jmp wvassets_LBB0_6
wvassets_LBB0_15:
        inc r8d
        jmp wvassets_LBB0_3
wvassets_LBB0_16:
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
page_lookup:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[rsi + 16]
        lea r8d, [rax - 4096]
        cmp r8d, -4095
        jae wvassets_LBB3_2
wvassets_LBB3_1:
        xor ebx, ebx
wvassets_LBB3_15:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
wvassets_LBB3_2:
        mov rdi, qword[rdi]
        mov rsi, qword[rsi]
        lea r8, [rdi + 16]
        xor r9d, r9d
wvassets_LBB3_3:
        cmp r9, 4
        je wvassets_LBB3_1
        imul rbx, r9, 266256
        cmp qword[rdi + rbx], rsi
        jbe wvassets_LBB3_13
        add rbx, rdi
        cmp byte[rbx + rax + 16], 0
        jne wvassets_LBB3_13
        xor r10d, r10d
wvassets_LBB3_7:
        cmp rax, r10
        je wvassets_LBB3_11
        mov r11b, byte[r8 + r10]
        cmp r11b, byte[rdx + r10]
        jne wvassets_LBB3_10
        inc r10
        jmp wvassets_LBB3_7
wvassets_LBB3_10:
        cmp eax, r10d
        jne wvassets_LBB3_13
wvassets_LBB3_11:
        test rcx, rcx
        jne wvassets_LBB3_14
        and qword[rbx], 0
wvassets_LBB3_13:
        inc r9
        add r8, 266256
        jmp wvassets_LBB3_3
wvassets_LBB3_14:
        lea rsi, [rbx + 4112]
        mov edx, dword[rbx + 8]
        mov rdi, rcx
        call copy_bytes
        jmp wvassets_LBB3_15
page_store:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdx
        lea edx, [r8 - 262145]
        cmp edx, -262144
        jb wvassets_LBB4_4
        mov rbx, rsi
        mov edx, -4096
        add edx, dword[rsi + 16]
        cmp edx, -4095
        jb wvassets_LBB4_4
        mov rdx, qword[rbx + 8]
        cmp rdx, qword[rbx]
        jbe wvassets_LBB4_4
        mov eax, r9d
        mov r9, qword[rdi]
        mov esi, dword[rdi + 8]
        imul r13, rsi, 266256
        lea r15, [r9 + r13]
        inc esi
        and esi, 3
        mov dword[rdi + 8], esi
        mov rsi, r9
        lea rdi, [r9 + r13]
        add rdi, 4112
        mov qword[rdi - 4112], rdx
        mov dword[rdi - 4104], r8d
        mov byte[rdi - 4099], al
        mov rdx, r13
        mov byte[rsi + rdx + 14], ah
        mov r12, r9
        mov rsi, rcx
        mov edx, r8d
        call copy_bytes
        lea rdi, [r12 + r13]
        add rdi, 16
        mov edx, dword[rbx + 16]
        mov rsi, r14
        call copy_bytes
        mov eax, dword[rbx + 16]
        mov byte[rax + r15 + 16], 0
wvassets_LBB4_4:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
asset_store:
        mov r9, rcx
        mov eax, dword[rsi + 16]
        lea ecx, [rax - 4096]
        cmp ecx, -4095
        jb wvassets_LBB5_22
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, r8d
        test r8d, r8d
        je wvassets_LBB5_21
        mov r12, rsi
        mov r8, qword[rsi]
        cmp qword[rsi + 8], r8
        jbe wvassets_LBB5_21
        mov r14, rdi
        mov ecx, dword[r12 + 20]
        cmp ecx, 4
        mov edi, 1048577
        mov esi, 262145
        cmove esi, edi
        cmp ebx, esi
        jae wvassets_LBB5_21
        mov qword[rbp - 48], rdx
        mov qword[rbp - 80], r9
        lea edx, [rbx + rax]
        add edx, 31
        and edx, -8
        mov rdi, qword[r14]
        mov esi, dword[r14 + 8]
        mov qword[rbp - 64], rdx
        call cache2_trim
        mov edx, dword[r14 + 8]
        mov qword[rbp - 56], rax
        cmp eax, edx
        je wvassets_LBB5_8
        mov qword[rbp - 72], rbx
        xor r13d, r13d
        xor ebx, ebx
wvassets_LBB5_6:
        cmp r13d, edx
        jae wvassets_LBB5_7
        mov rcx, qword[r14]
        mov esi, r13d
        mov r15d, dword[rcx + rsi + 8]
        cmp qword[rcx + rsi], 0
        je wvassets_LBB5_15
        cmp ebx, r13d
        je wvassets_LBB5_14
        add rsi, rcx
        mov edi, ebx
        add rdi, rcx
        mov edx, r15d
        call copy_bytes
        mov edx, dword[r14 + 8]
wvassets_LBB5_14:
        add ebx, r15d
wvassets_LBB5_15:
        add r13d, r15d
        jmp wvassets_LBB5_6
wvassets_LBB5_7:
        mov dword[r14 + 8], ebx
        mov rbx, qword[rbp - 72]
wvassets_LBB5_8:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        lea r13d, [rcx + rax]
        cmp r13d, 8388608
        mov rsi, qword[rbp - 48]
        ja wvassets_LBB5_21
        mov ecx, dword[r14 + 12]
        cmp r13d, ecx
        jbe wvassets_LBB5_10
        test ecx, ecx
        mov eax, 16384
        cmovne eax, ecx
wvassets_LBB5_17:
        mov r15d, eax
        lea eax, [r15 + r15]
        cmp r15d, r13d
        jb wvassets_LBB5_17
        mov rdi, r14
        mov esi, r15d
        call asset_resize
        test rax, rax
        mov rsi, qword[rbp - 48]
        jle wvassets_LBB5_21
        mov r8, rbx
        mov qword[r14], rax
        mov dword[r14 + 12], r15d
        jmp wvassets_LBB5_20
wvassets_LBB5_10:
        mov r8, rbx
        mov rax, qword[r14]
wvassets_LBB5_20:
        mov ecx, dword[rbp - 56]
        lea rbx, [rax + rcx]
        mov rdx, qword[r12 + 8]
        lea rdi, [rax + rcx]
        add rdi, 24
        mov qword[rdi - 24], rdx
        mov rax, qword[rbp - 64]
        mov dword[rdi - 16], eax
        mov edx, dword[r12 + 16]
        mov dword[rdi - 8], edx
        mov eax, dword[r12 + 20]
        mov dword[rdi - 12], eax
        mov r15, r8
        mov dword[rdi - 4], r15d
        call copy_bytes
        mov eax, dword[r12 + 16]
        lea rdi, [rax + rbx]
        add rdi, 24
        mov rsi, qword[rbp - 80]
        mov edx, r15d
        call copy_bytes
        mov dword[r14 + 8], r13d
wvassets_LBB5_21:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
wvassets_LBB5_22:
        ret
virtual at 0

end virtual
