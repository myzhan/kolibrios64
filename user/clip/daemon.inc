; Generated native x86-64 assembly.
clip_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea rdx, [queue]
        push 10
        pop rdi
        push 88
        pop rsi
        mov ecx, 65536
        xor r8d, r8d
        call native_call
        mov rbx, rax
        test rax, rax
        jle daemon_LBB0_7
        xor r12d, r12d
        push 10
        pop rdi
        push 36
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle daemon_LBB0_3
        push 13
        pop rdi
        push 2
        pop rsi
        mov rdx, rax
        xor ecx, ecx
        xor r8d, r8d
        call native_call
daemon_LBB0_3:
        push 10
        pop r14
        lea r13, [queue]
        push 88
        pop r15
daemon_LBB0_4:
        test rbx, rbx
        jle daemon_LBB0_7
        cmp r12d, 9
        ja daemon_LBB0_7
        mov rdi, r14
        push 4
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, 65536
        mov rdi, r14
        mov rsi, r15
        mov rdx, r13
        xor r8d, r8d
        call native_call
        mov rbx, rax
        inc r12d
        jmp daemon_LBB0_4
daemon_LBB0_7:
        test rbx, rbx
        je daemon_LBB0_10
        push 1
        pop r13
        lea rdi, [daemon_L_str]
        call report
daemon_LBB0_9:
        mov eax, r13d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
daemon_LBB0_10:
        lea rdi, [daemon_L_str_1]
        call report
        push 10
        pop rdi
        push 53
        pop rsi
        push 47
        pop rdx
        mov ecx, 272
        xor r8d, r8d
        call native_call
        test rax, rax
        jns daemon_LBB0_12
        lea rdi, [daemon_L_str_2]
        call report
daemon_LBB0_12:
        push 15
        pop r14
        push -1
        pop r15
daemon_LBB0_13:
        xor r13d, r13d
        mov esi, 65537
        mov rdi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js daemon_LBB0_9
        mov rbx, rax
        test bl, 1
        je daemon_LBB0_25
        call key_event
        cmp rax, 12034
        jne daemon_LBB0_25
        push 1
        pop rdi
        call lookup
        test rax, rax
        je daemon_LBB0_25
        mov r13, rax
        mov ecx, dword[rax + 12]
        xor eax, eax
daemon_LBB0_18:
        cmp rcx, rax
        je daemon_LBB0_21
        mov rdx, qword[r13]
        cmp byte[rdx + rax], 0
        je daemon_LBB0_22
        inc rax
        jmp daemon_LBB0_18
daemon_LBB0_21:
        mov eax, ecx
daemon_LBB0_22:
        test eax, eax
        je daemon_LBB0_25
        mov rdx, qword[r13]
        mov r12d, eax
        mov esi, 208
        push 13
        pop rdi
        mov rcx, r12
        xor r8d, r8d
        call native_call
        test rax, rax
        jns daemon_LBB0_25
        mov rdx, qword[r13]
        mov esi, 131
        push 13
        pop rdi
        mov rcx, r12
        push 1
        pop r8
        call native_call
daemon_LBB0_25:
        bt ebx, 16
        jae daemon_LBB0_13
        xor eax, eax
        push 1
        pop rcx
        lock cmpxchg	dword[queue], ecx
        jne daemon_LBB0_13
        mov r12d, dword[queue+4]
        lea eax, [r12 - 25]
        cmp eax, 65511
        ja daemon_LBB0_29
        mov eax, r12d
        mov r13, qword[queue+16]
        add rax, -24
        lea rcx, [r13 - 1]
        cmp rcx, rax
        jae daemon_LBB0_29
        sub r12d, r13d
        lea edx, [r13 + 16]
        lea eax, [r12 - 24]
        mov dword[rbp - 44], eax
        lea rdi, [process_one.snapshot]
        mov rbx, r15
        mov r15, r14
        lea r14, [queue+8]
        mov rsi, r14
        call bytes_copy
        lea rax, [queue]
        lea rsi, [rax + r13]
        add rsi, 24
        mov rdi, r14
        mov r14, r15
        mov r15, rbx
        mov edx, dword[rbp - 44]
        call bytes_copy
        add r12d, -16
        mov dword[queue+4], r12d
        mov dword[queue], 0
        mov rbx, qword[process_one.snapshot+8]
        cmp rbx, 8
        jb daemon_LBB0_13
        movzx edi, word[process_one.snapshot+18]
        cmp edi, 65535
        setne al
        movzx r12d, word[process_one.snapshot+16]
        cmp r12w, 5
        sete cl
        or cl, al
        cmp cl, 1
        jne daemon_LBB0_13
        mov r13, qword[process_one.snapshot]
        mov dword[rbp - 44], edi
        call lookup
        test rax, rax
        je daemon_LBB0_33
        mov ecx, dword[rax + 12]
        jmp daemon_LBB0_35
daemon_LBB0_29:
        mov dword[queue], 0
        jmp daemon_LBB0_13
daemon_LBB0_33:
        xor ecx, ecx
daemon_LBB0_35:
        add ebx, -8
        movzx edx, r12w
        mov dword[rbp - 52], ecx
        cmp edx, 5
        je daemon_LBB0_75
        cmp edx, 2
        je daemon_LBB0_55
        cmp edx, 3
        je daemon_LBB0_68
        cmp edx, 4
        je daemon_LBB0_71
        cmp edx, 1
        jne daemon_LBB0_13
        cmp ebx, 4
        jne daemon_LBB0_13
        cmp dword[process_one.snapshot+20], 0
        jne daemon_LBB0_13
        mov r12d, dword[process_one.snapshot+24]
        mov rdi, r13
        call pending
        mov rbx, rax
        test rax, rax
        je daemon_LBB0_44
        mov rdi, rbx
        call release
daemon_LBB0_44:
        mov qword[rbp - 64], r12
        lea eax, [r12 - 16777217]
        cmp eax, -16711712
        jb daemon_LBB0_13
        mov qword[rbp - 72], r13
        lea r13, [partial]
        xor r12d, r12d
daemon_LBB0_46:
        test rbx, rbx
        jne daemon_LBB0_48
        cmp r12, 16
        jae daemon_LBB0_48
        cmp qword[r13], 0
        je daemon_LBB0_54
        mov rdx, qword[r13 + 16]
        push 10
        pop rdi
        push 36
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jns daemon_LBB0_54
        mov rdi, r13
        call release
daemon_LBB0_54:
        cmp qword[r13], 0
        mov ebx, 0
        cmove rbx, r13
        inc r12
        add r13, 32
        jmp daemon_LBB0_46
daemon_LBB0_55:
        mov r12d, dword[process_one.snapshot+20]
        test r12d, r12d
        je daemon_LBB0_56
        mov rdi, r13
        call pending
        test rax, rax
        je daemon_LBB0_13
        mov rdx, rax
        mov eax, dword[rbp - 44]
        cmp dword[rdx + 8], eax
        jne daemon_LBB0_13
        mov edi, dword[rdx + 24]
        dec r12d
        cmp edi, r12d
        setne al
        test ebx, ebx
        sete cl
        or cl, al
        jne daemon_LBB0_13
        mov eax, dword[rdx + 12]
        sub eax, edi
        cmp ebx, eax
        ja daemon_LBB0_13
        add rdi, qword[rdx]
        lea rsi, [process_one.snapshot+24]
        mov r12, rdx
        mov edx, ebx
        call bytes_copy
        add ebx, dword[r12 + 24]
        mov dword[r12 + 24], ebx
        cmp ebx, dword[r12 + 12]
        jne daemon_LBB0_13
        mov rsi, qword[r12]
        mov edi, dword[rbp - 44]
        mov edx, ebx
        call commit
        test eax, eax
        je daemon_LBB0_65
        mov eax, dword[r12 + 24]
        jmp daemon_LBB0_67
daemon_LBB0_71:
        test rax, rax
        sete dl
        test ebx, ebx
        setne sil
        or sil, dl
        jne daemon_LBB0_13
        mov edi, dword[process_one.snapshot+20]
        mov esi, edi
        sub esi, 1
        mov edx, 0
        cmovb esi, edx
        mov edx, ecx
        sub edx, esi
        jbe daemon_LBB0_13
        test edi, edi
        sete dil
        cmp ecx, 65505
        setae cl
        test cl, dil
        jne daemon_LBB0_13
        mov esi, esi
        add rsi, qword[rax]
        mov eax, 65504
        cmp edx, eax
        cmovae edx, eax
        mov rdi, r13
        call send_message
        jmp daemon_LBB0_13
daemon_LBB0_68:
        or ebx, dword[process_one.snapshot+20]
        jne daemon_LBB0_13
        mov rdi, r13
        lea rsi, [rbp - 52]
daemon_LBB0_70:
        push 4
        pop rdx
        call send_message
        jmp daemon_LBB0_13
daemon_LBB0_75:
        or ebx, dword[process_one.snapshot+20]
        jne daemon_LBB0_13
        jmp daemon_LBB0_76
daemon_LBB0_56:
        test ebx, ebx
        je daemon_LBB0_76
        mov edx, ebx
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle daemon_LBB0_13
        mov r12, rax
        mov rdi, rax
        lea rsi, [process_one.snapshot+24]
        mov edx, ebx
        call bytes_copy
        mov edi, dword[rbp - 44]
        mov rsi, r12
        mov edx, ebx
        call commit
        jmp daemon_LBB0_13
daemon_LBB0_76:
        mov edi, dword[rbp - 44]
        call clear
        jmp daemon_LBB0_13
daemon_LBB0_48:
        test rbx, rbx
        mov r12, qword[rbp - 72]
        je daemon_LBB0_13
        push 10
        pop rdi
        push 48
        pop rsi
        mov rdx, qword[rbp - 64]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle daemon_LBB0_13
        mov qword[rbx + 16], r12
        mov qword[rbx], rax
        mov rax, qword[rbp - 64]
        mov dword[rbx + 12], eax
        mov eax, dword[rbp - 44]
        mov dword[rbx + 8], eax
        and dword[rbx + 24], 0
        jmp daemon_LBB0_13
daemon_LBB0_65:
        xor eax, eax
daemon_LBB0_67:
        mov dword[rbp - 48], eax
        and qword[r12], 0
        mov rdi, r13
        lea rsi, [rbp - 48]
        jmp daemon_LBB0_70
report:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        xor eax, eax
daemon_LBB1_1:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne daemon_LBB1_1
        push 13
        pop rdi
        push 39
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
lookup:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [slots]
        xor edx, edx
daemon_LBB2_1:
        cmp rdx, 256
        je daemon_LBB2_6
        cmp qword[rdx + rcx], 0
        je daemon_LBB2_4
        cmp dword[rdx + rcx + 8], edi
        je daemon_LBB2_5
daemon_LBB2_4:
        add rdx, 16
        jmp daemon_LBB2_1
daemon_LBB2_5:
        add rcx, rdx
        mov rax, rcx
daemon_LBB2_6:
        pop rbp
        ret
bytes_copy:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
daemon_LBB3_1:
        cmp eax, ecx
        je daemon_LBB3_3
        mov dl, byte[rsi + rcx]
        mov byte[rdi + rcx], dl
        inc rcx
        jmp daemon_LBB3_1
daemon_LBB3_3:
        pop rbp
        ret
clear:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edi
        lea r14, [partial]
        xor r15d, r15d
        lea r12, [slots]
daemon_LBB4_1:
        cmp r15, 256
        je daemon_LBB4_9
        cmp ebx, 65535
        jne daemon_LBB4_3
        lea rdi, [r12 + r15]
        call release
        jmp daemon_LBB4_7
daemon_LBB4_3:
        cmp dword[r15 + r12 + 8], ebx
        jne daemon_LBB4_5
        lea rdi, [r12 + r15]
        call release
daemon_LBB4_5:
        cmp dword[r14 + 8], ebx
        jne daemon_LBB4_8
daemon_LBB4_7:
        mov rdi, r14
        call release
daemon_LBB4_8:
        add r15, 16
        add r14, 32
        jmp daemon_LBB4_1
daemon_LBB4_9:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
commit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, edx
        mov rbx, rsi
        mov r15d, edi
        call lookup
        mov r12, rax
        lea rax, [slots]
        xor ecx, ecx
daemon_LBB5_1:
        test r12, r12
        jne daemon_LBB5_3
        cmp rcx, 16
        jae daemon_LBB5_3
        cmp qword[rax], 0
        mov r12d, 0
        cmove r12, rax
        inc rcx
        add rax, 16
        jmp daemon_LBB5_1
daemon_LBB5_3:
        test r12, r12
        je daemon_LBB5_4
        mov rdi, r12
        call release
        mov dword[r12 + 8], r15d
        mov qword[r12], rbx
        mov dword[r12 + 12], r14d
        push 1
        pop r14
        jmp daemon_LBB5_6
daemon_LBB5_4:
        xor r14d, r14d
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
daemon_LBB5_6:
        mov eax, r14d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
pending:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [partial]
        xor edx, edx
daemon_LBB6_1:
        cmp rdx, 512
        je daemon_LBB6_6
        cmp qword[rdx + rcx], 0
        je daemon_LBB6_4
        cmp qword[rdx + rcx + 16], rdi
        je daemon_LBB6_5
daemon_LBB6_4:
        add rdx, 32
        jmp daemon_LBB6_1
daemon_LBB6_5:
        add rcx, rdx
        mov rax, rcx
daemon_LBB6_6:
        pop rbp
        ret
send_message:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov r15d, edx
        push 5
        pop r13
        push 10
        pop r12
daemon_LBB7_1:
        sub r13d, 1
        jb daemon_LBB7_5
        mov rdi, r12
        push 44
        pop rsi
        mov rdx, r14
        mov rcx, rbx
        mov r8, r15
        call native_call
        add rax, 12
        cmp rax, 5
        ja daemon_LBB7_5
        push 37
        pop rcx
        bt rcx, rax
        jae daemon_LBB7_5
        mov rdi, r12
        push 4
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp daemon_LBB7_1
daemon_LBB7_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
release:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdx, qword[rdi]
        test rdx, rdx
        je daemon_LBB8_2
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
daemon_LBB8_2:
        and dword[rbx + 12], 0
        and qword[rbx], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
daemon_L_str:
        db 64,99,108,105,112,58,32,73,80,67,32,114,101,103,105,115,116,114,97,116,105,111,110,32,102,97,105,108,101,100,10,0
daemon_L_str_1:
        db 64,99,108,105,112,58,32,99,108,105,112,98,111,97,114,100,32,115,101,114,118,101,114,32,114,101,97,100,121,10,0
daemon_L_str_2:
        db 64,99,108,105,112,58,32,67,116,114,108,43,65,108,116,43,86,32,117,110,97,118,97,105,108,97,98,108,101,10,0
virtual at daemon_bss
        align 16
queue:
        rb 65536
        align 16
slots:
        rb 256
        align 16
process_one.snapshot:
        rb 65536
        align 16
partial:
        rb 512
end virtual
