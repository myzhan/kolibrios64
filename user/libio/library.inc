; Generated native x86-64 assembly.
lib_init:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
version:
        push rbp
        mov rbp, rsp
        mov eax, 262148
        pop rbp
        ret
file_find_first:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12d, edx
        mov r14, rsi
        mov r15, rdi
        mov edi, 5472
        call allocate
        test rax, rax
        je libio_LBB2_1
        mov rbx, rax
        and qword[rax + 344], 0
        and r12d, 63
        mov dword[rax + 336], r12d
        lea rdi, [rax + 352]
        mov rsi, r15
        mov edx, 4096
        call copy_name
        test eax, eax
        je libio_LBB2_6
        lea rdi, [rbx + 4448]
        mov rsi, r14
        mov edx, 1024
        call copy_name
        test eax, eax
        je libio_LBB2_6
        mov rdi, rbx
        call find
        test rax, rax
        je libio_LBB2_6
        add rbx, 32
        mov r14, rbx
        jmp libio_LBB2_7
libio_LBB2_6:
        xor r14d, r14d
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        jmp libio_LBB2_7
libio_LBB2_1:
        xor r14d, r14d
libio_LBB2_7:
        mov rax, r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edx, edi
        xor ebx, ebx
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
copy_name:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test rsi, rsi
        je libio_LBB4_6
        cmp byte[rsi], 0
        je libio_LBB4_6
        mov ecx, edx
        xor eax, eax
        push 1
        pop rdx
        xor r8d, r8d
libio_LBB4_3:
        cmp rcx, r8
        je libio_LBB4_6
        mov r9b, byte[rsi + r8]
        mov byte[rdi + r8], r9b
        inc r8
        test r9b, r9b
        jne libio_LBB4_3
        mov eax, edx
libio_LBB4_6:
        pop rbp
        ret
find:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14, rdi
        lea rdx, [rdi + 352]
        lea rax, [rdi + 32]
        mov qword[rbp - 56], rax
        lea rax, [rdi + 72]
        mov qword[rbp - 80], rax
        lea rax, [rdi + 4448]
        mov qword[rbp - 72], rax
        mov r9, qword[rdi + 344]
        push 11
        pop rdi
        push 33
        pop rsi
        push 1
        pop r8
        mov qword[rbp - 48], 0
        push 1
        pop r12
        mov qword[rbp - 64], rdx
libio_LBB5_1:
        mov rcx, r14
        call native_call
        test rax, rax
        js libio_LBB5_32
        cmp rdx, 1
        jne libio_LBB5_32
        cmp dword[r14 + 4], 1
        jne libio_LBB5_32
        mov r9, qword[r14 + 344]
        inc r9
        mov qword[r14 + 344], r9
        mov eax, dword[r14 + 336]
        cmp eax, 63
        je libio_LBB5_6
        mov rcx, qword[rbp - 56]
        test dword[rcx], eax
        je libio_LBB5_30
libio_LBB5_6:
        mov rsi, qword[rbp - 72]
        mov rdx, qword[rbp - 80]
        xor eax, eax
        xor ecx, ecx
libio_LBB5_7:
        mov dil, byte[rdx]
        inc rsi
libio_LBB5_8:
        mov r10, rsi
        test dil, dil
        je libio_LBB5_27
        movzx esi, byte[r10 - 1]
        cmp esi, 42
        jne libio_LBB5_10
        lea rsi, [r10 + 1]
        mov rax, r10
        mov rcx, rdx
        jmp libio_LBB5_8
libio_LBB5_10:
        cmp esi, 91
        jne libio_LBB5_11
        xor r8d, r8d
        cmp byte[r10], 94
        sete r8b
        lea r11, [r8 + r10]
        xor r10d, r10d
        mov rsi, r11
libio_LBB5_14:
        mov r13b, byte[rsi]
        test r13b, r13b
        je libio_LBB5_25
        cmp r11, rsi
        je libio_LBB5_17
        cmp r13b, 93
        je libio_LBB5_23
libio_LBB5_17:
        cmp r13b, 45
        sete bl
        cmp rsi, r11
        seta r15b
        and r15b, bl
        cmp r15b, 1
        jne libio_LBB5_21
        mov bl, byte[rsi + 1]
        cmp bl, 93
        je libio_LBB5_21
        mov r15b, byte[rsi - 1]
        cmp bl, r15b
        jbe libio_LBB5_21
        inc rsi
        cmp r15b, dil
        mov r15d, r12d
        cmova r15d, r10d
        cmp dil, bl
        cmovbe r10d, r15d
        jmp libio_LBB5_22
libio_LBB5_21:
        cmp dil, r13b
        cmove r10d, r12d
libio_LBB5_22:
        inc rsi
        jmp libio_LBB5_14
libio_LBB5_11:
        cmp sil, dil
        sete dil
        cmp sil, 63
        sete sil
        or sil, dil
        je libio_LBB5_25
        dec r10
        mov rsi, r10
        jmp libio_LBB5_24
libio_LBB5_23:
        cmp r10d, r8d
        jne libio_LBB5_24
libio_LBB5_25:
        test rax, rax
        je libio_LBB5_30
        inc rcx
        mov rsi, rax
        mov rdx, rcx
        jmp libio_LBB5_7
libio_LBB5_24:
        inc rsi
        inc rdx
        jmp libio_LBB5_7
libio_LBB5_27:
        dec r10
libio_LBB5_28:
        movzx eax, byte[r10]
        inc r10
        cmp eax, 42
        je libio_LBB5_28
        test eax, eax
        je libio_LBB5_31
libio_LBB5_30:
        mov eax, dword[r14 + 8]
        cmp r9, rax
        mov rdx, qword[rbp - 64]
        push 11
        pop rdi
        push 33
        pop rsi
        push 1
        pop r8
        jb libio_LBB5_1
        jmp libio_LBB5_32
libio_LBB5_31:
        mov rax, qword[rbp - 56]
        mov qword[rbp - 48], rax
libio_LBB5_32:
        mov rax, qword[rbp - 48]
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
file_find_next:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je libio_LBB6_2
        mov eax, dword[rdi - 24]
        cmp qword[rdi + 312], rax
        jae libio_LBB6_2
        add rdi, -32
        pop rbp
        jmp find
libio_LBB6_2:
        xor eax, eax
        pop rbp
        ret
file_find_close:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test rdi, rdi
        je libio_LBB7_1
        mov rdx, rdi
        add rdx, -32
        xor ebx, ebx
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        neg rax
        sbb ebx, ebx
        jmp libio_LBB7_3
libio_LBB7_1:
        push -1
        pop rbx
libio_LBB7_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
file_size:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 312
        lea rbx, [rbp - 312]
        mov rsi, rbx
        call info
        mov rcx, qword[rbx + 32]
        test rcx, rcx
        push -1
        pop rdx
        cmovns rdx, rcx
        xor ecx, ecx
        neg rax
        sbb rcx, rcx
        or rcx, rdx
        mov rax, rcx
        add rsp, 312
        pop rbx
        pop rbp
        ret
info:
        push -1
        pop rax
        test rdi, rdi
        je libio_LBB9_3
        mov rdx, rdi
        cmp byte[rdi], 0
        je libio_LBB9_3
        push rbp
        mov rbp, rsp
        mov rcx, rsi
        push 11
        pop rdi
        push 34
        pop rsi
        push 40
        pop r8
        xor r9d, r9d
        call native_call
        pop rbp
libio_LBB9_3:
        ret
file_open:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 304
        mov r14d, esi
        test r14b, 3
        je libio_LBB10_11
        mov r12, rdi
        mov edi, 4112
        call allocate
        test rax, rax
        je libio_LBB10_11
        mov rbx, rax
        mov r15, rax
        add r15, 12
        mov rdi, r15
        mov rsi, r12
        mov edx, 4096
        call copy_name
        test eax, eax
        je libio_LBB10_10
        lea rsi, [rbp - 336]
        mov rdi, r15
        call info
        cmp rax, -3
        jne libio_LBB10_7
        test r14b, 4
        je libio_LBB10_10
        push 11
        pop rdi
        push 5
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        test rax, rax
        jne libio_LBB10_10
        lea rsi, [rbp - 336]
        mov rdi, r15
        call info
libio_LBB10_7:
        test rax, rax
        jne libio_LBB10_10
        test byte[rbp - 336], 24
        je libio_LBB10_9
libio_LBB10_10:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
libio_LBB10_11:
        xor ebx, ebx
libio_LBB10_12:
        mov rax, rbx
        add rsp, 304
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
libio_LBB10_9:
        mov dword[rbx + 8], r14d
        and qword[rbx], 0
        jmp libio_LBB10_12
file_read:
        push rbp
        mov rbp, rsp
        push 1
        pop rcx
        pop rbp
        jmp transfer
transfer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        push -1
        pop rbx
        test rdi, rdi
        je libio_LBB12_12
        mov r12, rdx
        test rdx, rdx
        js libio_LBB12_12
        mov r15d, ecx
        mov r14, rdi
        mov eax, dword[rdi + 8]
        and eax, ecx
        je libio_LBB12_12
        mov r9, qword[r14]
        mov rax, 9223372036854775807
        xor rax, r9
        cmp r12, rax
        ja libio_LBB12_12
        mov rcx, rsi
        test r12, r12
        sete sil
        setne al
        test rcx, rcx
        sete dl
        or sil, dl
        je libio_LBB12_6
        and dl, al
        movzx ebx, dl
        neg rbx
        jmp libio_LBB12_12
libio_LBB12_6:
        cmp r15d, 1
        push 31
        pop rax
        push 18
        pop rsi
        cmove rsi, rax
        lea rdx, [r14 + 12]
        push 11
        pop rdi
        mov r8, r12
        call native_call
        cmp rdx, r12
        ja libio_LBB12_12
        test rax, rax
        jns libio_LBB12_11
        test rdx, rdx
        je libio_LBB12_12
        cmp r15d, 2
        jne libio_LBB12_12
        cmp rax, -2
        jne libio_LBB12_12
libio_LBB12_11:
        add qword[r14], rdx
        mov rbx, rdx
libio_LBB12_12:
        mov rax, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
file_write:
        push rbp
        mov rbp, rsp
        push 2
        pop rcx
        pop rbp
        jmp transfer
file_tell:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je libio_LBB14_1
        mov rax, qword[rdi]
        jmp libio_LBB14_3
libio_LBB14_1:
        push -1
        pop rax
libio_LBB14_3:
        pop rbp
        ret
file_seek:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        test rdi, rdi
        sete al
        cmp edx, 3
        setae cl
        or cl, al
        push -1
        pop rbx
        jne libio_LBB15_9
        mov r12d, edx
        mov r15, rsi
        mov r14, rdi
        add rdi, 12
        call file_size
        test rax, rax
        js libio_LBB15_9
        cmp r12d, 1
        je libio_LBB15_6
        cmp r12d, 2
        jne libio_LBB15_4
        sub rax, r15
        jno libio_LBB15_8
        jmp libio_LBB15_9
libio_LBB15_6:
        mov rax, qword[r14]
        jmp libio_LBB15_7
libio_LBB15_4:
        xor eax, eax
libio_LBB15_7:
        add rax, r15
        jo libio_LBB15_9
libio_LBB15_8:
        xor ebx, ebx
        test rax, rax
        cmovle rax, rbx
        mov qword[r14], rax
libio_LBB15_9:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
file_iseof:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        push -1
        pop rbx
        test rdi, rdi
        je libio_LBB16_3
        mov r14, rdi
        add rdi, 12
        call file_size
        test rax, rax
        js libio_LBB16_3
        xor ebx, ebx
        cmp qword[r14], rax
        setge bl
libio_LBB16_3:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
file_truncate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push -1
        pop rbx
        test rdi, rdi
        je libio_LBB17_3
        mov rdx, rdi
        test byte[rdi + 8], 2
        je libio_LBB17_3
        mov rcx, qword[rdx]
        add rdx, 12
        xor ebx, ebx
        push 11
        pop rdi
        push 17
        pop rsi
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        neg rax
        sbb ebx, ebx
libio_LBB17_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
file_seteof:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp file_truncate
file_close:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test rdi, rdi
        je libio_LBB19_1
        mov rdx, rdi
        xor ebx, ebx
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        neg rax
        sbb ebx, ebx
        jmp libio_LBB19_3
libio_LBB19_1:
        push -1
        pop rbx
libio_LBB19_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
