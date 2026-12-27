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
        mov eax, 524297
        pop rbp
        ret
ini_enum_sections:
        push rbp
        mov rbp, rsp
        sub rsp, 80
        xorps xmm0, xmm0
        movups dqword[rbp - 48], xmm0
        movups dqword[rbp - 16], xmm0
        movups dqword[rbp - 32], xmm0
        movups dqword[rbp - 64], xmm0
        mov qword[rbp - 72], rdi
        mov qword[rbp - 48], rsi
        test rsi, rsi
        je libini_LBB2_1
        lea rdi, [rbp - 72]
        xor esi, esi
        xor edx, edx
        call read_query
        jmp libini_LBB2_3
libini_LBB2_1:
        push -1
        pop rax
libini_LBB2_3:
        add rsp, 80
        pop rbp
        ret
read_query:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 5176
        mov rbx, rsi
        mov rsi, qword[rdi]
        push -1
        pop r12
        test rsi, rsi
        je libini_LBB3_19
        mov r14d, edx
        mov r15, rdi
        cmp qword[rdi + 24], 0
        jne libini_LBB3_3
        cmp qword[r15 + 8], 0
        je libini_LBB3_19
libini_LBB3_3:
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov dword[rbp - 5216], eax
        test eax, eax
        js libini_LBB3_19
        lea r13, [rbp - 5216]
        and dword[r13 + 5152], 0
        and qword[r13 + 16], 0
        and qword[r13 + 4], 0
        mov rdi, r13
        mov rsi, r15
        call scan
        mov dword[rbp - 44], eax
        movsxd rsi, dword[r13]
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp dword[rbp - 44], 0
        js libini_LBB3_19
        cmp qword[r15 + 8], 0
        je libini_LBB3_7
        cmp dword[r15 + 56], 0
        je libini_LBB3_19
libini_LBB3_7:
        test rbx, rbx
        je libini_LBB3_18
        test r14d, r14d
        je libini_LBB3_19
        cmp dword[r15 + 60], 0
        je libini_LBB3_19
        dec r14d
        xor eax, eax
libini_LBB3_11:
        cmp r14, rax
        je libini_LBB3_14
        mov rcx, qword[r15 + 64]
        mov cl, byte[rcx + rax]
        test cl, cl
        je libini_LBB3_13
        mov byte[rbx + rax], cl
        inc rax
        jmp libini_LBB3_11
libini_LBB3_13:
        mov r14, rax
libini_LBB3_14:
        mov rax, r14
        sub r14, 1
        jb libini_LBB3_17
        movzx ecx, byte[rbx + rax - 1]
        cmp ecx, 32
        je libini_LBB3_14
        cmp ecx, 9
        je libini_LBB3_14
libini_LBB3_17:
        mov eax, eax
        mov byte[rbx + rax], 0
libini_LBB3_18:
        xor r12d, r12d
libini_LBB3_19:
        mov eax, r12d
        add rsp, 5176
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ini_enum_keys:
        push rbp
        mov rbp, rsp
        sub rsp, 80
        mov qword[rbp - 72], rdi
        mov qword[rbp - 64], rsi
        xorps xmm0, xmm0
        movups dqword[rbp - 56], xmm0
        mov qword[rbp - 40], rdx
        movups dqword[rbp - 32], xmm0
        movups dqword[rbp - 16], xmm0
        test rdx, rdx
        je libini_LBB4_1
        lea rdi, [rbp - 72]
        xor esi, esi
        xor edx, edx
        call read_query
        jmp libini_LBB4_3
libini_LBB4_1:
        push -1
        pop rax
libini_LBB4_3:
        add rsp, 80
        pop rbp
        ret
ini_get_str:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 72
        mov rbx, rcx
        test rcx, rcx
        sete al
        test r8d, r8d
        sete cl
        or cl, al
        jne libini_LBB5_12
        mov r15, r9
        mov r14d, r8d
        lea rax, [rbp - 96]
        mov qword[rax], rdi
        mov qword[rax + 8], rsi
        mov qword[rax + 16], rdx
        xorps xmm0, xmm0
        movups dqword[rax + 24], xmm0
        movups dqword[rax + 40], xmm0
        movups dqword[rax + 56], xmm0
        mov rdi, rax
        mov rsi, rbx
        mov edx, r8d
        call read_query
        test eax, eax
        je libini_LBB5_2
        test r15, r15
        je libini_LBB5_4
        dec r14d
        xor eax, eax
libini_LBB5_6:
        cmp r14, rax
        je libini_LBB5_10
        mov cl, byte[r15 + rax]
        test cl, cl
        je libini_LBB5_9
        mov byte[rbx + rax], cl
        inc rax
        jmp libini_LBB5_6
libini_LBB5_2:
        xor eax, eax
        jmp libini_LBB5_13
libini_LBB5_4:
        xor eax, eax
        jmp libini_LBB5_11
libini_LBB5_9:
        mov r14d, eax
libini_LBB5_10:
        mov eax, r14d
libini_LBB5_11:
        mov byte[rbx + rax], 0
libini_LBB5_12:
        push -1
        pop rax
libini_LBB5_13:
        add rsp, 72
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ini_del_section:
        push rbp
        mov rbp, rsp
        sub rsp, 80
        xorps xmm0, xmm0
        lea rax, [rbp - 72]
        movups dqword[rax + 48], xmm0
        and qword[rax + 64], 0
        movups dqword[rax + 32], xmm0
        movups dqword[rax + 16], xmm0
        mov qword[rax], rdi
        mov qword[rax + 8], rsi
        mov rdi, rax
        xor esi, esi
        xor edx, edx
        call update
        add rsp, 80
        pop rbp
        ret
update:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 5192
        mov r14, rsi
        mov rsi, qword[rdi]
        push -1
        pop r15
        test rsi, rsi
        je libini_LBB7_50
        mov rbx, rdi
        cmp qword[rdi + 8], 0
        je libini_LBB7_50
        mov r12d, edx
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13, rax
        mov dword[rbp - 5232], r13d
        and dword[rbp - 80], 0
        and qword[rbp - 5216], 0
        and qword[rbp - 5228], 0
        mov edi, r12d
        test r13d, r13d
        js libini_LBB7_8
        mov r12, r14
        mov r15, rdi
        and r13d, 2147483647
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, r13
        xor edx, edx
        xor r8d, r8d
        call native_call
        push -1
        pop r14
        test rax, rax
        js libini_LBB7_47
        mov qword[rbp - 48], rax
        push 7
        pop rdi
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne libini_LBB7_47
        lea rdi, [rbp - 5232]
        mov rsi, rbx
        call scan
        test eax, eax
        js libini_LBB7_47
        mov r14, r12
        test r12, r12
        sete r13b
        je libini_LBB7_12
        lea r12, [rbx + 60]
        cmp dword[rbx + 60], 0
        mov rdi, r15
        mov r15, qword[rbp - 48]
        je libini_LBB7_10
        jmp libini_LBB7_14
libini_LBB7_8:
        cmp r13d, -3
        sete al
        test r14, r14
        setne cl
        test cl, al
        je libini_LBB7_11
        lea r12, [rbx + 60]
        xor edx, edx
        cmp dword[rbx + 60], 0
        mov r15d, 0
        mov r13d, 0
        jne libini_LBB7_15
libini_LBB7_10:
        mov rax, qword[rbx + 48]
        mov qword[rbx + 40], rax
        xor r13d, r13d
        mov rcx, rax
        jmp libini_LBB7_16
libini_LBB7_11:
        push -1
        pop r15
        jmp libini_LBB7_50
libini_LBB7_12:
        cmp dword[rbx + 56], 0
        mov rdi, r15
        mov r15, qword[rbp - 48]
        je libini_LBB7_28
        lea r12, [rbx + 60]
        cmp dword[rbx + 60], 0
        je libini_LBB7_29
libini_LBB7_14:
        mov edx, dword[rbp - 72]
libini_LBB7_15:
        mov rcx, qword[rbx + 40]
        mov rax, qword[rbx + 48]
        mov rsi, rdi
        sub rsi, rax
        add rdx, rcx
        add rdx, rsi
        cmp rdx, 4095
        jg libini_LBB7_45
libini_LBB7_16:
        cmp rcx, rax
        jg libini_LBB7_45
        cmp rax, r15
        jg libini_LBB7_45
        mov qword[rbp - 48], rdi
        mov rdx, qword[rbx]
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js libini_LBB7_45
        mov rdx, qword[rbx + 40]
        lea rdi, [rbp - 5232]
        xor esi, esi
        call copy
        test eax, eax
        je libini_LBB7_44
        test r13b, r13b
        jne libini_LBB7_24
        cmp dword[r12], 0
        je libini_LBB7_30
        mov rdi, r14
        mov rsi, qword[rbp - 48]
libini_LBB7_23:
        call write_part
        test eax, eax
        je libini_LBB7_44
libini_LBB7_24:
        mov rsi, qword[rbx + 48]
        lea rdi, [rbp - 5232]
        mov rdx, r15
        call copy
        test eax, eax
        je libini_LBB7_44
        movsxd rsi, dword[rbp - 5232]
        test rsi, rsi
        js libini_LBB7_27
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        or dword[rbp - 5232], -1
libini_LBB7_27:
        xor r15d, r15d
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js libini_LBB7_44
        jmp libini_LBB7_50
libini_LBB7_28:
        push 1
        jmp libini_LBB7_46
libini_LBB7_29:
        mov rcx, qword[rbx + 40]
        mov rax, qword[rbx + 48]
        mov r13b, 1
        jmp libini_LBB7_16
libini_LBB7_30:
        mov eax, dword[rbp - 80]
        cmp eax, 13
        lea rcx, [libini_L_str_6]
        lea rdx, [libini_L_str_7]
        cmove rdx, rcx
        cmp eax, 10
        lea r13, [libini_L_str_5]
        cmovne r13, rdx
        mov rdi, r13
        call len
        mov rcx, qword[rbx + 40]
        mov eax, eax
        mov qword[rbp - 56], rax
        test rcx, rcx
        je libini_LBB7_35
        cmp rcx, r15
        jne libini_LBB7_35
        mov eax, dword[rbp - 76]
        cmp eax, 10
        je libini_LBB7_35
        cmp eax, 13
        je libini_LBB7_35
        mov rdi, r13
        mov rsi, qword[rbp - 56]
        call write_part
        test eax, eax
        je libini_LBB7_44
libini_LBB7_35:
        cmp dword[rbx + 56], 0
        je libini_LBB7_40
libini_LBB7_36:
        mov qword[rbp - 64], r13
        mov r13, qword[rbx + 16]
        mov rdi, r13
        call len
        mov esi, eax
        mov rdi, r13
        mov r13, qword[rbp - 64]
        call write_part
        test eax, eax
        je libini_LBB7_44
        lea rdi, [libini_L_str_10]
        push 1
        pop rsi
        call write_part
        test eax, eax
        je libini_LBB7_44
        mov rdi, r14
        mov rsi, qword[rbp - 48]
        call write_part
        test eax, eax
        je libini_LBB7_44
        mov rdi, r13
        mov rsi, qword[rbp - 56]
        jmp libini_LBB7_23
libini_LBB7_40:
        lea rdi, [libini_L_str_8]
        push 1
        pop rsi
        call write_part
        test eax, eax
        je libini_LBB7_44
        mov r12, qword[rbx + 8]
        mov rdi, r12
        call len
        mov esi, eax
        mov rdi, r12
        call write_part
        test eax, eax
        je libini_LBB7_44
        lea rdi, [libini_L_str_9]
        push 1
        pop rsi
        call write_part
        test eax, eax
        je libini_LBB7_44
        mov rdi, r13
        mov rsi, qword[rbp - 56]
        call write_part
        test eax, eax
        jne libini_LBB7_36
libini_LBB7_44:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
libini_LBB7_45:
        push -1
libini_LBB7_46:
        pop r14
libini_LBB7_47:
        movsxd rsi, dword[rbp - 5232]
        test rsi, rsi
        js libini_LBB7_49
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
libini_LBB7_49:
        mov r15d, r14d
libini_LBB7_50:
        mov eax, r15d
        add rsp, 5192
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ini_set_str:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r14d, r8d
        mov r15, rcx
        mov r12, rdx
        mov r13, rsi
        mov qword[rbp - 48], rdi
        push 93
        pop rsi
        mov rdi, r13
        call name_ok
        push -1
        pop rbx
        test eax, eax
        je libini_LBB8_13
        push 61
        pop rsi
        mov rdi, r12
        call name_ok
        test eax, eax
        je libini_LBB8_13
        movzx eax, byte[r12]
        cmp eax, 35
        je libini_LBB8_13
        cmp eax, 91
        je libini_LBB8_13
        cmp al, 59
        sete al
        cmp r14d, 4096
        setae cl
        or cl, al
        je libini_LBB8_5
libini_LBB8_13:
        mov eax, ebx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
libini_LBB8_5:
        mov rdi, r12
        call len
        test r15, r15
        je libini_LBB8_13
        add eax, r14d
        inc eax
        cmp eax, 4095
        ja libini_LBB8_13
        mov eax, r14d
        xor ecx, ecx
        mov edx, 9217
libini_LBB8_8:
        cmp rax, rcx
        je libini_LBB8_12
        movzx esi, byte[r15 + rcx]
        cmp esi, 13
        ja libini_LBB8_11
        bt edx, esi
        jb libini_LBB8_13
libini_LBB8_11:
        inc rcx
        jmp libini_LBB8_8
libini_LBB8_12:
        lea rdi, [rbp - 120]
        mov rax, qword[rbp - 48]
        mov qword[rdi], rax
        mov qword[rdi + 8], r13
        mov qword[rdi + 16], r12
        xorps xmm0, xmm0
        movups dqword[rdi + 24], xmm0
        movups dqword[rdi + 40], xmm0
        movups dqword[rdi + 56], xmm0
        mov rsi, r15
        mov edx, r14d
        call update
        mov ebx, eax
        jmp libini_LBB8_13
name_ok:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor ebx, ebx
        test rdi, rdi
        je libini_LBB9_9
        mov r14d, esi
        mov r15, rdi
        call len
        lea ecx, [rax - 4093]
        cmp ecx, -4092
        jb libini_LBB9_9
        movzx ecx, byte[r15]
        cmp ecx, 9
        je libini_LBB9_9
        cmp ecx, 32
        je libini_LBB9_9
        mov eax, eax
        movzx eax, byte[r15 + rax - 1]
        cmp eax, 9
        je libini_LBB9_9
        cmp eax, 32
        je libini_LBB9_9
        inc r15
        push 1
        pop rax
libini_LBB9_7:
        test cl, cl
        je libini_LBB9_8
        cmp cl, r14b
        je libini_LBB9_9
        cmp cl, 10
        je libini_LBB9_9
        movzx ecx, cl
        cmp ecx, 13
        je libini_LBB9_9
        mov cl, byte[r15]
        inc r15
        jmp libini_LBB9_7
libini_LBB9_8:
        mov ebx, eax
libini_LBB9_9:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
len:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
libini_LBB10_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne libini_LBB10_1
        pop rbp
        ret
ini_get_int:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 88
        mov ebx, ecx
        lea rcx, [rbp - 112]
        push 64
        pop r8
        xor r9d, r9d
        call ini_get_str
        test eax, eax
        jne libini_LBB11_2
        mov r15b, byte[rbp - 112]
        xor edx, edx
        cmp r15b, 45
        sete dl
        lea rax, [rdx + rbp]
        add rax, -112
        lea rdi, [rbp - 40]
        mov qword[rdi], rax
        add edx, 2147483647
        lea r14, [rbp - 28]
        mov rsi, r14
        call decimal
        mov ecx, dword[r14]
        mov edx, ecx
        neg edx
        cmp r15b, 45
        cmovne edx, ecx
        test eax, eax
        cmovne ebx, edx
libini_LBB11_2:
        mov eax, ebx
        add rsp, 88
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ini_get_color:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov ebx, ecx
        xor r14d, r14d
        lea r15, [rbp - 128]
        push 64
        pop r8
        mov rcx, r15
        xor r9d, r9d
        call ini_get_str
        test eax, eax
        je libini_LBB12_2
        mov r14d, ebx
        jmp libini_LBB12_17
libini_LBB12_2:
        mov dword[rbp - 52], ebx
        lea r12, [rbp - 48]
        mov qword[r12], r15
        lea r13, [rbp - 56]
        xor ebx, ebx
libini_LBB12_3:
        cmp ebx, 3
        je libini_LBB12_15
        jmp libini_LBB12_4
libini_LBB12_6:
        inc r15
libini_LBB12_4:
        movzx eax, byte[r15]
        cmp eax, 32
        je libini_LBB12_6
        cmp eax, 9
        je libini_LBB12_6
        mov qword[rbp - 48], r15
        mov rdi, r12
        mov rsi, r13
        mov edx, 255
        call decimal
        test eax, eax
        je libini_LBB12_16
        mov eax, dword[rbp - 56]
        mov r15, qword[rbp - 48]
libini_LBB12_9:
        movzx ecx, byte[r15]
        cmp ecx, 32
        je libini_LBB12_11
        cmp ecx, 9
        jne libini_LBB12_12
libini_LBB12_11:
        inc r15
        jmp libini_LBB12_9
libini_LBB12_12:
        mov qword[rbp - 48], r15
        cmp ebx, 2
        je libini_LBB12_14
        inc r15
        mov qword[rbp - 48], r15
        cmp cl, 44
        jne libini_LBB12_16
libini_LBB12_14:
        shl r14d, 8
        add r14d, eax
        inc ebx
        jmp libini_LBB12_3
libini_LBB12_15:
        cmp byte[r15], 0
        je libini_LBB12_17
libini_LBB12_16:
        mov eax, dword[rbp - 52]
        mov r14d, eax
libini_LBB12_17:
        mov eax, r14d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ini_set_int:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        lea r12, [rbp - 48]
        mov rdi, r12
        mov esi, ecx
        call format_number
        sub eax, r12d
        mov rdi, r15
        mov rsi, r14
        mov rdx, rbx
        mov rcx, r12
        mov r8d, eax
        call ini_set_str
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
format_number:
        test esi, esi
        jns libini_LBB14_2
        mov byte[rdi], 45
        inc rdi
        neg esi
libini_LBB14_2:
        push rbp
        mov rbp, rsp
        sub rsp, 10
        xor ecx, ecx
        push 10
        pop r8
libini_LBB14_3:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 10], dl
        cmp esi, 9
        mov esi, eax
        ja libini_LBB14_3
        mov ecx, ecx
        mov rax, rcx
libini_LBB14_5:
        sub rax, 1
        jb libini_LBB14_7
        mov cl, byte[rbp + rcx - 11]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp libini_LBB14_5
libini_LBB14_7:
        mov byte[rdi], 0
        mov rax, rdi
        add rsp, 10
        pop rbp
        ret
ini_set_color:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r13d, ecx
        mov qword[rbp - 56], rdx
        mov qword[rbp - 48], rsi
        mov r15, rdi
        mov esi, ecx
        shr esi, 16
        mov ebx, 255
        and esi, ebx
        lea r12, [rbp - 80]
        mov rdi, r12
        call format_number
        mov r14b, 44
        mov byte[rax], r14b
        lea rdi, [rax + 1]
        mov esi, r13d
        shr esi, 8
        and esi, ebx
        call format_number
        mov byte[rax], r14b
        lea rdi, [rax + 1]
        and r13d, ebx
        mov esi, r13d
        call format_number
        sub eax, r12d
        mov rdi, r15
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rcx, r12
        mov r8d, eax
        call ini_set_str
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ini_get_shortcut:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 376
        mov r14, r8
        mov ebx, ecx
        lea r15, [rbp - 416]
        push 64
        pop r8
        mov rcx, r15
        xor r9d, r9d
        call ini_get_str
        test eax, eax
        jne libini_LBB16_31
        cmp byte[rbp - 416], 0
        je libini_LBB16_31
        mov dword[rbp - 60], ebx
        xor edi, edi
        lea rsi, [libini_L_str]
        lea r12, [rbp - 72]
        push 2
        pop r13
libini_LBB16_3:
        inc r15
        movzx ebx, byte[r15 - 1]
        cmp ebx, 43
        je libini_LBB16_3
        test ebx, ebx
        je libini_LBB16_5
        mov dword[rbp - 44], edi
        mov qword[rbp - 56], r14
        lea rax, [r15 - 1]
        mov qword[rbp - 80], rax
        mov qword[rbp - 72], rax
        mov rdi, r12
        call consume
        push 3
        pop r14
        test eax, eax
        jne libini_LBB16_11
        mov rdi, r12
        lea rsi, [libini_L_str_1]
        call consume
        lea r14d, [rax + 2*rax]
        inc r14d
libini_LBB16_11:
        mov rdi, r12
        lea rsi, [libini_L_str_2]
        call consume
        push 4
        pop rcx
        test eax, eax
        jne libini_LBB16_14
        mov rdi, r12
        lea rsi, [libini_L_str_3]
        call consume
        xor ecx, ecx
        test eax, eax
        jne libini_LBB16_14
        mov rdi, r12
        lea rsi, [libini_L_str_4]
        call consume
        push 8
        pop rcx
        test eax, eax
        je libini_LBB16_15
libini_LBB16_14:
        mov edi, dword[rbp - 44]
        mov eax, edi
        shr eax, cl
        and eax, 15
        cmp r14d, 1
        setne dl
        cmp eax, r14d
        sete sil
        and sil, dl
        test sil, 1
        mov edx, r13d
        cmovne edx, r14d
        test eax, eax
        cmove edx, r14d
        push 15
        pop rax
        shl eax, cl
        not eax
        shl edx, cl
        and eax, edi
        or edx, eax
        mov r15, qword[rbp - 72]
        mov edi, edx
        mov r14, qword[rbp - 56]
        lea rsi, [libini_L_str]
        jmp libini_LBB16_3
libini_LBB16_5:
        xor r13d, r13d
libini_LBB16_6:
        test r14, r14
        je libini_LBB16_8
        mov dword[r14], edi
libini_LBB16_8:
        mov ebx, r13d
libini_LBB16_31:
        mov eax, ebx
        add rsp, 376
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
libini_LBB16_15:
        test bl, bl
        je libini_LBB16_16
        xor r14d, r14d
        lea r13, [rbp - 352]
        mov r12, qword[rbp - 80]
libini_LBB16_19:
        cmp r14, 198
        je libini_LBB16_24
        mov qword[rbp - 352], r12
        lea rax, [keys]
        lea rsi, [rax + r14]
        mov rdi, r13
        call consume
        test eax, eax
        je libini_LBB16_22
        mov rax, qword[rbp - 352]
        cmp byte[rax], 0
        je libini_LBB16_23
libini_LBB16_22:
        add r14, 11
        jmp libini_LBB16_19
libini_LBB16_24:
        mov ecx, ebx
        and cl, -33
        mov al, byte[r15]
        cmp cl, 70
        jne libini_LBB16_32
        test al, al
        mov r14, qword[rbp - 56]
        je libini_LBB16_34
        lea rdi, [rbp - 88]
        mov qword[rdi], r15
        lea rsi, [rbp - 352]
        push 24
        pop rdx
        call decimal
        push -1
        pop r13
        test eax, eax
        je libini_LBB16_27
        mov rax, qword[rbp - 88]
        cmp byte[rax], 0
        sete cl
        mov eax, dword[rbp - 352]
        test eax, eax
        setne dl
        and dl, cl
        cmp dl, 1
        mov edi, dword[rbp - 44]
        jne libini_LBB16_30
        lea ecx, [rax + 76]
        lea r13d, [rax + 58]
        cmp eax, 11
        cmovae r13d, ecx
        jmp libini_LBB16_30
libini_LBB16_16:
        xor r13d, r13d
        jmp libini_LBB16_17
libini_LBB16_23:
        lea rax, [keys]
        movzx r13d, byte[r14 + rax + 10]
libini_LBB16_17:
        mov r14, qword[rbp - 56]
        mov edi, dword[rbp - 44]
        jmp libini_LBB16_6
libini_LBB16_32:
        test al, al
        mov r14, qword[rbp - 56]
        je libini_LBB16_34
        mov ebx, dword[rbp - 60]
        jmp libini_LBB16_31
libini_LBB16_34:
        lea rdi, [libini_L_str_11]
        lea r15, [rbp - 352]
        mov rsi, r15
        call read_keymap
        push -1
        pop r13
        test eax, eax
        jne libini_LBB16_39
        lea rdi, [libini_L_str_12]
        lea rsi, [rbp - 352]
        call read_keymap
        test eax, eax
        je libini_LBB16_36
libini_LBB16_39:
        xor eax, eax
        push 1
        pop rcx
        mov edx, 128
        mov edi, dword[rbp - 44]
libini_LBB16_40:
        cmp rax, 255
        ja libini_LBB16_30
        mov rsi, rcx
libini_LBB16_42:
        cmp rsi, 55
        je libini_LBB16_45
        cmp byte[r15 + rsi], bl
        je libini_LBB16_46
        inc rsi
        jmp libini_LBB16_42
libini_LBB16_45:
        add rax, rdx
        add r15, rdx
        jmp libini_LBB16_40
libini_LBB16_46:
        mov r13d, esi
        jmp libini_LBB16_30
libini_LBB16_36:
        push 13
        pop rdi
        push 101
        pop rsi
        push 1
        pop rcx
        lea r8, [rbp - 352]
        xor edx, edx
        call native_call
        test rax, rax
        js libini_LBB16_37
        lea r8, [rbp - 224]
        push 13
        pop rdi
        push 101
        pop rsi
        push 2
        pop rcx
        xor edx, edx
        call native_call
        test rax, rax
        mov r14, qword[rbp - 56]
        jns libini_LBB16_39
        jmp libini_LBB16_27
libini_LBB16_37:
        mov r14, qword[rbp - 56]
libini_LBB16_27:
        mov edi, dword[rbp - 44]
libini_LBB16_30:
        mov ebx, dword[rbp - 60]
        test r13d, r13d
        jns libini_LBB16_6
        jmp libini_LBB16_31
consume:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
libini_LBB17_1:
        mov cl, byte[rsi]
        test cl, cl
        je libini_LBB17_4
        inc rsi
        xor cl, byte[rax]
        inc rax
        test cl, -33
        je libini_LBB17_1
        xor eax, eax
        jmp libini_LBB17_5
libini_LBB17_4:
        mov qword[rdi], rax
        push 1
        pop rax
libini_LBB17_5:
        pop rbp
        ret
scan:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rsi
        mov r15, rdi
        lea r14, [rdi + 1056]
        lea rax, [rdi + 1059]
        mov qword[rbp - 56], rax
libini_LBB18_1:
        mov rax, qword[r15 + 16]
        mov qword[r15 + 24], rax
        xor r12d, r12d
libini_LBB18_2:
        mov rdi, r15
        call peek
        cmp eax, -2
        je libini_LBB18_3
        test eax, eax
        je libini_LBB18_3
        js libini_LBB18_13
        inc qword[r15 + 16]
        inc dword[r15 + 4]
        cmp eax, 10
        je libini_LBB18_11
        cmp eax, 13
        je libini_LBB18_8
        cmp r12, 4095
        je libini_LBB18_3
        mov byte[r15 + r12 + 1056], al
        inc r12
        jmp libini_LBB18_2
libini_LBB18_8:
        mov rdi, r15
        call peek
        cmp eax, 10
        je libini_LBB18_10
        mov ecx, eax
        push 13
        pop rax
        cmp ecx, -2
        je libini_LBB18_3
        jmp libini_LBB18_11
libini_LBB18_10:
        inc dword[r15 + 4]
        inc qword[r15 + 16]
        push 2
        pop rax
libini_LBB18_11:
        cmp dword[r15 + 5152], 0
        jne libini_LBB18_13
        mov dword[r15 + 5152], eax
libini_LBB18_13:
        mov byte[r15 + r12 + 1056], 0
        mov dword[r15 + 5160], r12d
        mov rax, qword[r15 + 24]
        cmp qword[r15 + 16], rax
        je libini_LBB18_14
        mov r12, r14
        test rax, rax
        jne libini_LBB18_23
        cmp byte[r14], -17
        mov r12, r14
        jne libini_LBB18_23
        cmp byte[r15 + 1057], -69
        mov r12, r14
        jne libini_LBB18_23
        cmp byte[r15 + 1058], -65
        mov r12, r14
        jne libini_LBB18_23
        mov qword[r15 + 24], 3
        mov r12, qword[rbp - 56]
libini_LBB18_23:
        mov rdi, r12
        call trim
        movzx ecx, byte[rax]
        test ecx, ecx
        je libini_LBB18_1
        cmp ecx, 35
        je libini_LBB18_1
        cmp ecx, 59
        je libini_LBB18_1
        cmp ecx, 91
        jne libini_LBB18_39
        inc rax
        mov rcx, rax
libini_LBB18_28:
        movzx edx, byte[rcx]
        test edx, edx
        je libini_LBB18_1
        cmp edx, 93
        je libini_LBB18_31
        inc rcx
        jmp libini_LBB18_28
libini_LBB18_39:
        cmp dword[rbx + 56], 0
        je libini_LBB18_1
        cmp qword[rbx + 16], 0
        jne libini_LBB18_42
        cmp qword[rbx + 32], 0
        je libini_LBB18_1
libini_LBB18_42:
        mov r13, rax
libini_LBB18_43:
        inc r13
        movzx ecx, cl
        test cl, cl
        je libini_LBB18_1
        cmp ecx, 61
        je libini_LBB18_46
        mov cl, byte[r13]
        jmp libini_LBB18_43
libini_LBB18_31:
        mov byte[rcx], 0
        mov rdi, rax
        call trim
        cmp dword[rbx + 56], 0
        jne libini_LBB18_32
        mov rcx, qword[rbx + 24]
        test rcx, rcx
        je libini_LBB18_37
        mov rdi, qword[rbx]
        mov rsi, rax
        call rcx
        jmp libini_LBB18_35
libini_LBB18_46:
        mov byte[r13 - 1], 0
        mov rdi, rax
        call trim
        mov qword[rbp - 48], rax
        mov rdi, r13
        call trim
        mov rdx, qword[rbp - 48]
        cmp byte[rdx], 0
        je libini_LBB18_1
        mov r13, rax
        mov rax, qword[rbx + 32]
        test rax, rax
        je libini_LBB18_49
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 8]
        mov rcx, r13
        call rax
libini_LBB18_35:
        test eax, eax
        jne libini_LBB18_1
        jmp libini_LBB18_36
libini_LBB18_37:
        mov rsi, qword[rbx + 8]
        mov rdi, rax
        call ini_equal
        test eax, eax
        je libini_LBB18_1
        mov rax, qword[r15 + 24]
        mov qword[rbx + 40], rax
        mov dword[rbx + 56], 1
        jmp libini_LBB18_1
libini_LBB18_49:
        mov rdi, qword[rbx + 16]
        mov rsi, rdx
        call ini_equal
        test eax, eax
        je libini_LBB18_1
        mov dword[rbx + 60], 1
        mov qword[rbx + 64], r13
        mov r14, r13
        sub r14, r12
        add r14, qword[r15 + 24]
        mov qword[rbx + 40], r14
        mov rdi, r13
        call len
        mov ecx, eax
        add rcx, r14
        jmp libini_LBB18_51
libini_LBB18_3:
        push -1
        pop rax
libini_LBB18_15:
        mov rcx, qword[r15 + 16]
libini_LBB18_52:
        mov qword[rbx + 48], rcx
libini_LBB18_53:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
libini_LBB18_14:
        xor eax, eax
        jmp libini_LBB18_15
libini_LBB18_32:
        mov rcx, qword[r15 + 24]
libini_LBB18_51:
        xor eax, eax
        jmp libini_LBB18_52
libini_LBB18_36:
        xor eax, eax
        jmp libini_LBB18_53
trim:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
libini_LBB19_1:
        movzx eax, byte[rbx]
        cmp eax, 32
        je libini_LBB19_3
        cmp eax, 9
        jne libini_LBB19_4
libini_LBB19_3:
        inc rbx
        jmp libini_LBB19_1
libini_LBB19_4:
        mov rdi, rbx
        call len
        mov eax, eax
libini_LBB19_5:
        lea rcx, [rbx + rax]
        cmp rcx, rbx
        jbe libini_LBB19_9
        movzx ecx, byte[rbx + rax - 1]
        cmp ecx, 32
        je libini_LBB19_8
        cmp ecx, 9
        jne libini_LBB19_9
libini_LBB19_8:
        mov byte[rbx + rax - 1], 0
        dec rax
        jmp libini_LBB19_5
libini_LBB19_9:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ini_equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
libini_LBB20_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je libini_LBB20_4
        cmp cl, dl
        jne libini_LBB20_4
        inc rax
        jmp libini_LBB20_1
libini_LBB20_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
peek:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 4]
        cmp eax, dword[rdi + 8]
        jne libini_LBB21_3
        and dword[rbx + 4], 0
        movsxd rsi, dword[rbx]
        lea rdx, [rbx + 32]
        push 5
        pop rdi
        mov ecx, 1024
        xor r8d, r8d
        call native_call
        mov dword[rbx + 8], eax
        test eax, eax
        jle libini_LBB21_5
        mov eax, dword[rbx + 4]
libini_LBB21_3:
        cdqe
        movzx eax, byte[rbx + rax + 32]
libini_LBB21_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
libini_LBB21_5:
        sete al
        movzx eax, al
        or eax, -2
        jmp libini_LBB21_4
copy:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 1
        pop rax
        mov qword[rbp - 48], rdx
        cmp rsi, rdx
        jne libini_LBB22_3
libini_LBB22_1:
        mov r12d, eax
        jmp libini_LBB22_2
libini_LBB22_3:
        mov r14, rsi
        mov r15, rdi
        movsxd rsi, dword[rdi]
        xor r12d, r12d
        push 7
        pop rdi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r14
        jne libini_LBB22_2
        lea r13, [r15 + 32]
libini_LBB22_5:
        mov rcx, qword[rbp - 48]
        sub rcx, r14
        jle libini_LBB22_6
        mov eax, 1024
        cmp rcx, rax
        cmovge rcx, rax
        movsxd rsi, dword[r15]
        xor r12d, r12d
        push 5
        pop rdi
        mov rdx, r13
        xor r8d, r8d
        call native_call
        test rax, rax
        jle libini_LBB22_2
        mov rbx, rax
        mov rdi, r13
        mov rsi, rax
        call write_part
        test eax, eax
        je libini_LBB22_2
        movsx eax, byte[r15 + rbx + 31]
        mov dword[r15 + 5156], eax
        add r14, rbx
        jmp libini_LBB22_5
libini_LBB22_2:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
libini_LBB22_6:
        push 1
        pop rax
        jmp libini_LBB22_1
write_part:
        test rsi, rsi
        je libini_LBB23_1
        push rbp
        mov rbp, rsp
        mov rcx, rsi
        mov rdx, rdi
        push 11
        pop rdi
        push 7
        pop rsi
        xor r8d, r8d
        call native_call
        mov rcx, rax
        xor eax, eax
        test rcx, rcx
        setns al
        pop rbp
        ret
libini_LBB23_1:
        push 1
        pop rax
        ret
decimal:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, edx
        mov r9, qword[rdi]
        xor r10d, r10d
        push 10
        pop rbx
        xor r11d, r11d
libini_LBB24_1:
        mov al, byte[r9 + r10]
        add al, -48
        cmp al, 9
        ja libini_LBB24_3
        movzx r14d, al
        mov eax, ecx
        sub eax, r14d
        xor r8d, r8d
        xor edx, edx
        div ebx
        imul edx, r11d, 10
        add edx, r14d
        inc r10
        cmp r11d, eax
        mov r11d, edx
        jbe libini_LBB24_1
        jmp libini_LBB24_6
libini_LBB24_3:
        test r10, r10
        je libini_LBB24_4
        add r9, r10
        mov dword[rsi], r11d
        mov qword[rdi], r9
        push 1
        pop r8
        jmp libini_LBB24_6
libini_LBB24_4:
        xor r8d, r8d
libini_LBB24_6:
        mov eax, r8d
        pop rbx
        pop r14
        pop rbp
        ret
read_keymap:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov rsi, rdi
        xor r15d, r15d
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        test r14d, r14d
        js libini_LBB25_5
        and r14d, 2147483647
        xor ecx, ecx
        push 5
        pop r15
libini_LBB25_2:
        mov r12d, ecx
        cmp ecx, 255
        ja libini_LBB25_4
        mov edx, r12d
        add rdx, rbx
        mov ecx, 256
        sub ecx, r12d
        mov rdi, r15
        mov rsi, r14
        xor r8d, r8d
        call native_call
        lea ecx, [rax + r12]
        test rax, rax
        jg libini_LBB25_2
libini_LBB25_4:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor r15d, r15d
        cmp r12d, 256
        sete r15b
libini_LBB25_5:
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
libini_L_str:
        db 76,0
libini_L_str_1:
        db 82,0
libini_L_str_2:
        db 67,116,114,108,0
libini_L_str_3:
        db 83,104,105,102,116,0
libini_L_str_4:
        db 65,108,116,0
libini_L_str_5:
        db 10,0
libini_L_str_6:
        db 13,0
libini_L_str_7:
        db 13,10,0
libini_L_str_8:
        db 91,0
libini_L_str_9:
        db 93,0
libini_L_str_10:
        db 61,0
        align 16
keys:
        db 72,111,109,101,0,0,0,0,0,0
        db 71
        db 69,110,100,0,0,0,0,0,0,0
        db 79
        db 80,103,85,112,0,0,0,0,0,0
        db 73
        db 80,103,68,110,0,0,0,0,0,0
        db 81
        db 73,110,115,0,0,0,0,0,0,0
        db 82
        db 73,110,115,101,114,116,0,0,0,0
        db 82
        db 68,101,108,0,0,0,0,0,0,0
        db 83
        db 68,101,108,101,116,101,0,0,0,0
        db 83
        db 84,97,98,0,0,0,0,0,0,0
        db 15
        db 80,108,117,115,0,0,0,0,0,0
        db 78
        db 69,115,99,0,0,0,0,0,0,0
        db 1
        db 69,110,116,101,114,0,0,0,0,0
        db 28
        db 66,97,99,107,115,112,97,99,101,0
        db 14
        db 83,112,97,99,101,0,0,0,0,0
        db 57
        db 76,101,102,116,0,0,0,0,0,0
        db 75
        db 82,105,103,104,116,0,0,0,0,0
        db 77
        db 85,112,0,0,0,0,0,0,0,0
        db 72
        db 68,111,119,110,0,0,0,0,0,0
        db 80
libini_L_str_11:
        db 47,83,89,83,47,75,69,89,77,65,80,46,75,69,89,0
libini_L_str_12:
        db 47,83,69,84,84,73,78,71,83,47,75,69,89,77,65,80,46,75,69,89,0
