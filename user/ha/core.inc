; Generated native x86-64 assembly.
parse_angles:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, rdx
        lea rcx, [rdi + rsi]
        mov byte[rdi + rsi], 0
        xor eax, eax
ha_LBB0_1:
        xor r14d, r14d
        cmp rdi, rcx
        jae ha_LBB0_12
        cmp rax, 9
        je ha_LBB0_30
        mov qword[rbp + 8*rax - 112], rdi
        inc rax
        mov rdx, rdi
ha_LBB0_4:
        cmp rdx, rcx
        jae ha_LBB0_5
        movzx esi, byte[rdx]
        test esi, esi
        je ha_LBB0_30
        cmp esi, 10
        je ha_LBB0_10
        cmp esi, 13
        je ha_LBB0_10
        inc rdx
        jmp ha_LBB0_4
ha_LBB0_10:
        lea rdi, [rdx + 1]
        mov byte[rdx], 0
        cmp sil, 13
        jne ha_LBB0_1
        lea rsi, [rdx + 2]
        cmp byte[rdx + 1], 10
        cmove rdi, rsi
        jmp ha_LBB0_1
ha_LBB0_5:
        mov rdi, rdx
        jmp ha_LBB0_1
ha_LBB0_12:
        cmp rax, 8
        jb ha_LBB0_30
        mov rcx, qword[rbp - 112]
        mov al, byte[rcx]
        test al, al
        je ha_LBB0_30
        cmp byte[rcx + 1], 0
        jne ha_LBB0_30
        cmp al, 110
        movzx eax, al
        push 48
        pop rcx
        cmovne ecx, eax
        cmp cl, 121
        push 49
        pop rax
        cmovne eax, ecx
        lea ecx, [rax - 52]
        cmp cl, -4
        jb ha_LBB0_30
        movzx eax, al
        mov dword[rbx], 843139147
        add eax, -48
        mov dword[rbx + 4], eax
        mov rdi, qword[rbp - 64]
        call number
        mov r15d, eax
        mov dword[rbx + 8], eax
        mov rdi, qword[rbp - 56]
        call number
        mov dword[rbx + 12], eax
        add r15d, -128
        cmp r15d, -127
        setb cl
        test eax, eax
        sete al
        or al, cl
        jne ha_LBB0_30
        add rbx, 16
        xor r13d, r13d
ha_LBB0_18:
        mov r12, r13
        cmp r13, 4
        je ha_LBB0_29
        lea r13, [r12 + 1]
        mov rsi, qword[rbp + 8*r12 - 104]
        mov rax, rsi
ha_LBB0_20:
        movzx ecx, byte[rax]
        test ecx, ecx
        je ha_LBB0_23
        cmp ecx, 124
        je ha_LBB0_23
        inc rax
        jmp ha_LBB0_20
ha_LBB0_23:
        cmp cl, 1
        mov r14, rax
        sbb r14, -1
ha_LBB0_24:
        mov rcx, rax
        cmp rax, rsi
        jbe ha_LBB0_27
        lea rax, [rcx - 1]
        movzx edx, byte[rcx - 1]
        cmp edx, 9
        je ha_LBB0_24
        cmp edx, 32
        je ha_LBB0_24
ha_LBB0_27:
        mov byte[rcx], 0
        mov r15, r12
        shl r15, 13
        add r15, rbx
        mov rdi, r15
        call field
        test eax, eax
        je ha_LBB0_29
        add r15, 4096
        mov rdi, r15
        mov rsi, r14
        call field
        test eax, eax
        jne ha_LBB0_18
ha_LBB0_29:
        xor r14d, r14d
        cmp r12, 4
        setae r14b
ha_LBB0_30:
        mov eax, r14d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
ha_LBB1_1:
        movsx edx, byte[rdi]
        test edx, edx
        je ha_LBB1_4
        lea esi, [rdx - 48]
        xor eax, eax
        cmp esi, 9
        ja ha_LBB1_5
        inc rdi
        imul esi, ecx, 10
        cmp ecx, 26
        lea ecx, [rdx + rsi - 48]
        jb ha_LBB1_1
        jmp ha_LBB1_5
ha_LBB1_4:
        xor eax, eax
        cmp ecx, 256
        cmovb eax, ecx
ha_LBB1_5:
        pop rbp
        ret
field:
        push rbp
        mov rbp, rsp
        xor eax, eax
ha_LBB2_1:
        mov cl, byte[rsi + rax]
        test cl, cl
        je ha_LBB2_5
        cmp eax, 4095
        je ha_LBB2_3
        mov byte[rdi + rax], cl
        inc rax
        jmp ha_LBB2_1
ha_LBB2_5:
        mov byte[rdi + rax], 0
        push 1
        pop rax
        jmp ha_LBB2_6
ha_LBB2_3:
        xor eax, eax
ha_LBB2_6:
        pop rbp
        ret
virtual at ha_bss

end virtual
