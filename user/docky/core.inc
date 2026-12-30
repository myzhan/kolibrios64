; Generated native x86-64 assembly.
parse_dock:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdx
        mov r14, rdi
        mov byte[rdi + rsi], 0
        cmp rsi, 3
        jb docky_LBB0_4
        cmp byte[r14], -17
        mov rdi, r14
        jne docky_LBB0_4
        cmp byte[r14 + 1], -69
        mov rdi, r14
        jne docky_LBB0_4
        xor eax, eax
        cmp byte[r14 + 2], -65
        sete al
        lea rdi, [rax + 2*rax]
        add rdi, r14
docky_LBB0_4:
        add r14, rsi
        mov rax, 9433728075
        mov qword[rbx], rax
        xor eax, eax
        mov qword[rbp - 48], rax
docky_LBB0_5:
        mov r13, rdi
        cmp rdi, r14
        jae docky_LBB0_6
docky_LBB0_9:
        cmp r13, r14
        jae docky_LBB0_15
        movzx eax, byte[r13]
        test eax, eax
        je docky_LBB0_48
        cmp eax, 10
        je docky_LBB0_14
        cmp eax, 13
        je docky_LBB0_14
        inc r13
        jmp docky_LBB0_9
docky_LBB0_14:
        mov byte[r13], 0
        inc r13
docky_LBB0_15:
        call trim
        mov r15, rax
        movzx eax, byte[rax]
        mov rdi, r13
        test eax, eax
        je docky_LBB0_5
        mov rdi, r13
        cmp eax, 35
        je docky_LBB0_5
        mov rdi, r13
        cmp eax, 59
        je docky_LBB0_5
        cmp eax, 91
        jne docky_LBB0_19
        lea rdi, [r15 + 1]
        add r15, 2
docky_LBB0_24:
        movzx eax, byte[r15 - 1]
        test eax, eax
        je docky_LBB0_48
        cmp eax, 93
        je docky_LBB0_27
        inc r15
        jmp docky_LBB0_24
docky_LBB0_19:
        mov rdi, r15
docky_LBB0_20:
        inc rdi
        test al, al
        je docky_LBB0_48
        movzx eax, al
        cmp eax, 61
        je docky_LBB0_32
        mov al, byte[rdi]
        jmp docky_LBB0_20
docky_LBB0_27:
        xor r12d, r12d
        cmp byte[r15], 0
        jne docky_LBB0_58
        mov byte[r15 - 1], 0
        call trim
        mov r15, rax
        mov rdi, rax
        lea rsi, [docky_L_str]
        call same
        mov ecx, 0
        mov qword[rbp - 48], rcx
        mov rdi, r13
        test eax, eax
        jne docky_LBB0_5
        cmp byte[r15], 0
        je docky_LBB0_58
        mov eax, dword[rbx + 12]
        cmp rax, 15
        ja docky_LBB0_58
        lea ecx, [rax + 1]
        mov dword[rbx + 12], ecx
        imul rax, rax, 8232
        lea rcx, [rbx + rax]
        add rcx, 16
        mov qword[rbp - 48], rcx
        lea rdi, [rbx + rax + 24]
        push 32
        pop rsi
        mov rdx, r15
        call copy
        mov rdi, r13
        test eax, eax
        jne docky_LBB0_5
        jmp docky_LBB0_58
docky_LBB0_32:
        mov byte[rdi - 1], 0
        call trim
        mov r12, rax
        mov rdi, r15
        call trim
        mov r15, rax
        cmp qword[rbp - 48], 0
        je docky_LBB0_33
        mov rdi, r15
        lea rsi, [docky_L_str_4]
        call same
        test eax, eax
        je docky_LBB0_49
        mov rax, qword[rbp - 48]
        lea rdi, [rax + 40]
        mov rdx, r12
        movzx r12d, byte[r12]
        cmp r12d, 47
        je docky_LBB0_44
        test r12d, r12d
        je docky_LBB0_58
        mov r15, rdx
        cmp byte[r15 + 1], 58
        jne docky_LBB0_45
        mov rdx, r15
        cmp byte[r15 + 2], 47
        jne docky_LBB0_45
docky_LBB0_44:
        mov esi, 4096
        jmp docky_LBB0_47
docky_LBB0_33:
        mov rdi, r15
        lea rsi, [docky_L_str_1]
        call same
        test eax, eax
        je docky_LBB0_35
        mov rdi, r12
        call number
        mov dword[rbx + 4], eax
        xor ecx, ecx
        mov qword[rbp - 48], rcx
        mov rdi, r13
        mov r12d, 0
        cmp eax, 4
        jbe docky_LBB0_5
        jmp docky_LBB0_58
docky_LBB0_49:
        mov rdi, r15
        lea rsi, [docky_L_str_5]
        call same
        test eax, eax
        je docky_LBB0_51
        mov rax, qword[rbp - 48]
        lea rdi, [rax + 4136]
        mov esi, 4096
        mov rdx, r12
        jmp docky_LBB0_47
docky_LBB0_45:
        mov esi, 4096
        lea rdx, [docky_L_str_8]
        call copy
        test eax, eax
        je docky_LBB0_48
        mov rax, qword[rbp - 48]
        lea rdi, [rax + 45]
        mov esi, 4091
        mov rdx, r15
docky_LBB0_47:
        call copy
        mov rdi, r13
        test eax, eax
        jne docky_LBB0_5
        jmp docky_LBB0_48
docky_LBB0_35:
        mov qword[rbp - 56], r12
        mov rdi, r15
        lea rsi, [docky_L_str_2]
        call same
        mov r12d, eax
        test eax, eax
        jne docky_LBB0_37
        mov rdi, r15
        lea rsi, [docky_L_str_3]
        call same
        mov ecx, 0
        mov qword[rbp - 48], rcx
        mov rdi, r13
        test eax, eax
        je docky_LBB0_5
docky_LBB0_37:
        mov rdi, qword[rbp - 56]
        call number
        cmp eax, 1
        ja docky_LBB0_48
        xor ecx, ecx
        test r12d, r12d
        sete cl
        push -2
        pop rdx
        sub edx, ecx
        and edx, dword[rbx + 8]
        shl eax, cl
        or eax, edx
        mov dword[rbx + 8], eax
        xor eax, eax
        mov qword[rbp - 48], rax
        mov rdi, r13
        jmp docky_LBB0_5
docky_LBB0_51:
        mov rdi, r15
        lea rsi, [docky_L_str_6]
        call same
        test eax, eax
        je docky_LBB0_53
        mov rdi, r12
        call number
        mov rcx, qword[rbp - 48]
        mov dword[rcx], eax
        mov rdi, r13
        cmp eax, 130
        jbe docky_LBB0_5
        jmp docky_LBB0_48
docky_LBB0_53:
        mov rdi, r15
        lea rsi, [docky_L_str_7]
        call same
        mov rdi, r13
        test eax, eax
        je docky_LBB0_5
        mov rdi, r12
        call number
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 4], eax
        mov rdi, r13
        cmp eax, 1
        jbe docky_LBB0_5
        jmp docky_LBB0_48
docky_LBB0_6:
        mov eax, dword[rbx + 12]
        imul rcx, rax, 8232
        add rcx, 8232
        xor edx, edx
docky_LBB0_7:
        lea rsi, [rdx + 8232]
        cmp rcx, rsi
        je docky_LBB0_55
        cmp byte[rbx + rdx + 56], 0
        mov rdx, rsi
        jne docky_LBB0_7
docky_LBB0_48:
        xor r12d, r12d
docky_LBB0_58:
        mov eax, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
docky_LBB0_55:
        test eax, eax
        je docky_LBB0_57
        push 1
        pop r12
        jmp docky_LBB0_58
docky_LBB0_57:
        xor r12d, r12d
        cmp dword[rbx + 4], 0
        sete r12b
        add r12d, r12d
        jmp docky_LBB0_58
trim:
        push rbp
        mov rbp, rsp
        mov rax, rdi
docky_LBB1_1:
        movzx edx, byte[rax]
        cmp edx, 9
        je docky_LBB1_11
        cmp edx, 32
        jne docky_LBB1_3
docky_LBB1_11:
        inc rax
        jmp docky_LBB1_1
docky_LBB1_3:
        mov rcx, rax
docky_LBB1_4:
        test dl, dl
        je docky_LBB1_6
        mov dl, byte[rcx + 1]
        inc rcx
        jmp docky_LBB1_4
docky_LBB1_7:
        movzx edx, byte[rcx - 1]
        cmp edx, 32
        je docky_LBB1_9
        cmp edx, 9
        jne docky_LBB1_10
docky_LBB1_9:
        dec rcx
        mov byte[rcx], 0
docky_LBB1_6:
        cmp rcx, rax
        ja docky_LBB1_7
docky_LBB1_10:
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
docky_LBB2_1:
        mov al, byte[rdi + rcx]
        test al, al
        je docky_LBB2_4
        lea edx, [rax - 65]
        movzx r8d, al
        or al, 32
        cmp dl, 26
        movzx eax, al
        cmovae eax, r8d
        movzx eax, al
        movsx edx, byte[rsi + rcx]
        inc rcx
        cmp eax, edx
        je docky_LBB2_1
        xor eax, eax
        jmp docky_LBB2_5
docky_LBB2_4:
        xor eax, eax
        cmp byte[rsi + rcx], 0
        sete al
docky_LBB2_5:
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        dec esi
        xor eax, eax
docky_LBB3_1:
        mov cl, byte[rdx + rax]
        test cl, cl
        je docky_LBB3_5
        cmp esi, eax
        je docky_LBB3_3
        mov byte[rdi + rax], cl
        inc rax
        jmp docky_LBB3_1
docky_LBB3_5:
        mov byte[rdi + rax], 0
        push 1
        pop rax
        jmp docky_LBB3_6
docky_LBB3_3:
        xor eax, eax
docky_LBB3_6:
        pop rbp
        ret
number:
        mov dl, byte[rdi]
        mov eax, 131
        test dl, dl
        je docky_LBB4_8
        push rbp
        mov rbp, rsp
        inc rdi
        xor ecx, ecx
docky_LBB4_3:
        test dl, dl
        je docky_LBB4_4
        movsx edx, dl
        lea esi, [rdx - 48]
        cmp esi, 9
        ja docky_LBB4_7
        imul ecx, ecx, 10
        add ecx, edx
        add ecx, -48
        cmp ecx, 131
        jae docky_LBB4_7
        mov dl, byte[rdi]
        inc rdi
        jmp docky_LBB4_3
docky_LBB4_4:
        mov eax, ecx
docky_LBB4_7:
        pop rbp
docky_LBB4_8:
        ret
docky_L_str:
        db 64,0
docky_L_str_1:
        db 108,111,99,97,116,105,111,110,0
docky_L_str_2:
        db 102,115,105,122,101,0
docky_L_str_3:
        db 97,115,104,111,119,0
docky_L_str_4:
        db 112,97,116,104,0
docky_L_str_5:
        db 112,97,114,97,109,0
docky_L_str_6:
        db 105,99,111,110,0
docky_L_str_7:
        db 36,0
docky_L_str_8:
        db 47,83,89,83,47,0
virtual at docky_bss

end virtual
