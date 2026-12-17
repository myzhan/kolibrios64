; Generated native x86-64 assembly.
sort_compare_utf8:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, r8d
        mov r14, rsi
        mov r15, rdi
        mov eax, r8d
        and eax, -2
        cmp r8d, 14
        setae dil
        cmp eax, 8
        sete r8b
        xor esi, esi
        or r8b, dil
        jne sortu_LBB0_8
        cmp eax, 2
        jne sortu_LBB0_3
        mov rdi, r15
        call sort_suffix
        mov r12, rax
        mov rdi, r14
        call sort_suffix
        mov rdi, r12
        mov rsi, rax
        call sort_text
        jmp sortu_LBB0_5
sortu_LBB0_3:
        cmp ebx, 4
        jb sortu_LBB0_6
        cmp rcx, rdx
        seta al
        sbb al, 0
        movsx eax, al
sortu_LBB0_5:
        test eax, eax
        jne sortu_LBB0_7
sortu_LBB0_6:
        mov rdi, r15
        mov rsi, r14
        call sort_text
sortu_LBB0_7:
        mov esi, eax
        neg esi
        test bl, 1
        cmove esi, eax
sortu_LBB0_8:
        mov eax, esi
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
sort_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        lea rbx, [rbp - 40]
        mov qword[rbx], rdi
        lea r14, [rbp - 32]
        mov qword[r14], rsi
sortu_LBB1_1:
        mov rdi, rbx
        call sort_letter
        mov r15d, eax
        mov rdi, r14
        call sort_letter
        test r15d, r15d
        je sortu_LBB1_3
        cmp r15d, eax
        je sortu_LBB1_1
sortu_LBB1_3:
        sub r15d, eax
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sort_suffix:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
sortu_LBB2_1:
        movzx edx, byte[rax]
        cmp edx, 46
        je sortu_LBB2_4
        test edx, edx
        je sortu_LBB2_3
        jmp sortu_LBB2_5
sortu_LBB2_4:
        lea rcx, [rax + 1]
sortu_LBB2_5:
        inc rax
        jmp sortu_LBB2_1
sortu_LBB2_3:
        test rcx, rcx
        cmovne rax, rcx
        pop rbp
        ret
sort_letter:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        lea rdx, [rax + 1]
        mov qword[rdi], rdx
        movzx ecx, byte[rax]
        lea esi, [rcx - 65]
        cmp sil, 25
        ja sortu_LBB3_2
        or ecx, 32
        mov eax, ecx
        jmp sortu_LBB3_6
sortu_LBB3_2:
        mov esi, ecx
        and sil, -2
        cmp sil, -48
        jne sortu_LBB3_5
        movzx edx, byte[rdx]
        mov esi, edx
        and esi, -64
        cmp esi, 128
        jne sortu_LBB3_5
        shl ecx, 6
        and edx, 63
        add rax, 2
        mov qword[rdi], rax
        lea eax, [rcx + rdx]
        add eax, -13328
        cmp eax, 32
        lea eax, [rcx + rdx - 13280]
        lea ecx, [rcx + rdx - 13312]
        cmovb ecx, eax
        lea edx, [rcx + 53248]
        cmp ecx, 1
        mov eax, 53329
        cmovne eax, edx
        jmp sortu_LBB3_6
sortu_LBB3_5:
        mov eax, ecx
        shl eax, 8
        cmp cl, -48
        cmovb eax, ecx
sortu_LBB3_6:
        pop rbp
        ret
virtual at 0

end virtual
