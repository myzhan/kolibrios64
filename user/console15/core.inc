; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        call system_seed
        mov ebx, eax
        mov r12d, dword[emptyCell_y]
        lea r14, [field]
        push 1
        pop r15
console15_LBB0_1:
        mov rax, r14
        xor ecx, ecx
console15_LBB0_2:
        cmp rcx, 4
        je console15_LBB0_7
        xor edx, edx
console15_LBB0_4:
        cmp rdx, 4
        je console15_LBB0_6
        mov byte[rax + rdx], 0
        inc rdx
        jmp console15_LBB0_4
console15_LBB0_6:
        inc rcx
        add rax, 4
        jmp console15_LBB0_2
console15_LBB0_7:
        mov eax, r15d
console15_LBB0_8:
        cmp eax, 15
        ja console15_LBB0_11
        imul ecx, ebx, 22695477
        inc ecx
        imul ebx, ebx, 2133350137
        add ebx, 22695478
        mov edx, ebx
        shr edx, 16
        and edx, 3
        shr ecx, 14
        and ecx, 12
        add rcx, r14
        cmp byte[rdx + rcx], 0
        jne console15_LBB0_8
        add rcx, rdx
        mov byte[rcx], al
        inc eax
        jmp console15_LBB0_8
console15_LBB0_11:
        xor eax, eax
        xor ecx, ecx
console15_LBB0_12:
        cmp ecx, 16
        je console15_LBB0_20
        mov edi, ecx
        and edi, 3
        mov esi, ecx
        shr esi, 2
        lea rdx, [r14 + 4*rdi]
        mov dl, byte[rsi + rdx]
        test dl, dl
        je console15_LBB0_18
        xor esi, esi
console15_LBB0_15:
        cmp ecx, esi
        je console15_LBB0_17
        mov edi, esi
        and edi, 3
        mov r8d, esi
        shr r8d, 2
        lea rdi, [r14 + 4*rdi]
        cmp dl, byte[r8 + rdi]
        adc eax, 0
        inc esi
        jmp console15_LBB0_15
console15_LBB0_17:
        mov esi, r12d
        jmp console15_LBB0_19
console15_LBB0_18:
        mov dword[emptyCell_x], edi
        mov dword[emptyCell_y], esi
console15_LBB0_19:
        inc ecx
        mov r12d, esi
        jmp console15_LBB0_12
console15_LBB0_20:
        sub eax, r12d
        test al, 1
        jne console15_LBB0_22
        cmp r12d, 1
        mov rax, r14
        adc rax, 0
        mov cl, byte[rax]
        mov dl, byte[rax + 4]
        mov byte[rax], dl
        mov byte[rax + 4], cl
console15_LBB0_22:
        call notEndYet
        test eax, eax
        jne console15_LBB0_1
        lea rdi, [console15_L_str]
        push 23
        pop rsi
        call send
        push 1
        pop rbx
        test eax, eax
        je console15_LBB0_59
        lea rdi, [mention]
        push 60
        pop rsi
        call send
        test eax, eax
        je console15_LBB0_59
        mov r13b, 10
        lea r14, [rbp - 112]
        lea r15, [field]
        push 49
        pop r12
        push 32
        pop rbx
console15_LBB0_26:
        xor ecx, ecx
        xor esi, esi
console15_LBB0_27:
        cmp rcx, 4
        je console15_LBB0_35
        xor edx, edx
console15_LBB0_29:
        mov eax, esi
        cmp rdx, 16
        je console15_LBB0_34
        lea rdi, [rcx + rdx]
        mov dil, byte[r15 + rdi]
        lea r8d, [rsi + 1]
        mov byte[rbp + rax - 112], 32
        cmp dil, 10
        mov eax, ebx
        cmovae eax, r12d
        mov byte[rbp + r8 - 112], al
        test dil, dil
        je console15_LBB0_32
        movzx eax, dil
        div r13b
        movzx eax, ah
        or al, 48
        jmp console15_LBB0_33
console15_LBB0_32:
        mov al, 95
console15_LBB0_33:
        lea edi, [rsi + 2]
        add esi, 3
        mov edi, edi
        mov byte[rbp + rdi - 112], al
        add rdx, 4
        jmp console15_LBB0_29
console15_LBB0_34:
        lea edx, [rsi + 1]
        mov byte[rbp + rax - 112], r13b
        add esi, 2
        mov byte[rbp + rdx - 112], r13b
        inc rcx
        jmp console15_LBB0_27
console15_LBB0_35:
        lea eax, [rsi + 1]
        mov ecx, esi
        mov byte[rbp + rcx - 112], r13b
        add esi, 2
        mov byte[rbp + rax - 112], r13b
        mov rdi, r14
        call send
        test eax, eax
        je console15_LBB0_60
        call notEndYet
        test eax, eax
        jne console15_LBB0_56
console15_LBB0_37:
        mov rdi, r14
        call read_key
        cmp rax, 1
        jne console15_LBB0_58
        mov eax, dword[emptyCell_x]
        mov ecx, dword[emptyCell_y]
        movzx edx, byte[rbp - 112]
        cmp edx, 2
        je console15_LBB0_49
        cmp edx, 6
        je console15_LBB0_45
        cmp edx, 14
        je console15_LBB0_46
        cmp edx, 16
        je console15_LBB0_48
        lea eax, [rdx - 3]
        cmp eax, 2
        jb console15_LBB0_58
        cmp edx, 27
        je console15_LBB0_58
        lea rdi, [mention]
        push 60
        jmp console15_LBB0_53
console15_LBB0_45:
        lea edx, [rax - 1]
        jmp console15_LBB0_50
console15_LBB0_46:
        lea esi, [rcx - 1]
        jmp console15_LBB0_47
console15_LBB0_48:
        lea esi, [rcx + 1]
console15_LBB0_47:
        mov edx, eax
        jmp console15_LBB0_51
console15_LBB0_49:
        lea edx, [rax + 1]
console15_LBB0_50:
        mov esi, ecx
console15_LBB0_51:
        cmp edx, 4
        setae dil
        cmp esi, 4
        setae r8b
        or r8b, dil
        cmp r8b, 1
        jne console15_LBB0_55
        lea rdi, [not_valid_move]
        push 17
console15_LBB0_53:
        pop rsi
        call send
        test eax, eax
        jne console15_LBB0_37
        jmp console15_LBB0_58
console15_LBB0_55:
        cdqe
        movsxd rcx, ecx
        mov edi, edx
        mov r8d, esi
        lea rdi, [r15 + 4*rdi]
        mov r9b, byte[r8 + rdi]
        lea rax, [r15 + 4*rax]
        mov byte[rcx + rax], r9b
        mov byte[r8 + rdi], 0
        mov dword[emptyCell_x], edx
        mov dword[emptyCell_y], esi
        jmp console15_LBB0_26
console15_LBB0_56:
        lea rdi, [console15_L_str_1]
        push 10
        pop rsi
        call send
        test eax, eax
        je console15_LBB0_60
        lea rdi, [rbp - 112]
        call read_key
console15_LBB0_58:
        xor ebx, ebx
console15_LBB0_59:
        mov eax, ebx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
console15_LBB0_60:
        push 1
        pop rbx
        jmp console15_LBB0_59
send:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, esi
        mov r15, rdi
        push 1
        pop rbx
console15_LBB1_1:
        test r14d, r14d
        je console15_LBB1_4
        mov esi, r14d
        mov rdi, r15
        call console_out
        add r15, rax
        sub r14d, eax
        test rax, rax
        jg console15_LBB1_1
        xor ebx, ebx
console15_LBB1_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
notEndYet:
        push rbp
        mov rbp, rsp
        xor edx, edx
        lea rax, [field]
console15_LBB2_1:
        mov ecx, edx
        cmp edx, 13
        je console15_LBB2_3
        mov edx, ecx
        and edx, 3
        mov esi, ecx
        shr esi, 2
        lea rdx, [rax + 4*rdx]
        movzx edx, byte[rsi + rdx]
        lea esi, [rcx + 1]
        cmp esi, edx
        je console15_LBB2_1
console15_LBB2_3:
        xor eax, eax
        cmp ecx, 13
        setae al
        pop rbp
        ret
console15_L_str:
        db 67,111,110,115,111,108,101,49,53,32,98,121,32,79,46,66,111,103,111,109,97,122,10,0
        align 16
mention:
        db 65,114,114,111,119,115,32,116,111,32,109,111,118,101,32,108,101,102,116,44,32,117,112,44,32,114,105,103,104,116,32,111,114,32,100,111,119,110,44,32,111,114,32,39,69,115,99,39,32,116,111,32,101,120,105,116,58,32,10,10,0
console15_L_str_1:
        db 10,89,111,117,32,119,105,110,33,10,0
        align 16
not_valid_move:
        db 78,111,116,32,118,97,108,105,100,32,109,111,118,101,46,10,10,0
virtual at tool_bss
        align 16
field:
        rb 16
        align 4
emptyCell_x:
        rb 4
        align 4
emptyCell_y:
        rb 4
end virtual
