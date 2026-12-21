; Generated native x86-64 assembly.
lib_init:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
OpenDialog_set_file_name:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je dlg_LBB1_7
        mov rax, rsi
dlg_LBB1_2:
        movzx ecx, byte[rax]
        test ecx, ecx
        je dlg_LBB1_6
        cmp ecx, 47
        je dlg_LBB1_7
        cmp ecx, 92
        je dlg_LBB1_7
        inc rax
        jmp dlg_LBB1_2
dlg_LBB1_7:
        xor eax, eax
        pop rbp
        ret
dlg_LBB1_6:
        add rdi, 8200
        mov edx, 1024
        pop rbp
        jmp copy_field
copy_field:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je dlg_LBB2_1
        mov edx, edx
        xor eax, eax
        xor ecx, ecx
dlg_LBB2_4:
        cmp rdx, rcx
        je dlg_LBB2_2
        mov r8b, byte[rsi + rcx]
        test r8b, r8b
        je dlg_LBB2_8
        cmp r8b, 32
        jb dlg_LBB2_2
        inc rcx
        jmp dlg_LBB2_4
dlg_LBB2_1:
        xor eax, eax
        jmp dlg_LBB2_2
dlg_LBB2_8:
        cmp edx, ecx
        jne dlg_LBB2_9
dlg_LBB2_2:
        pop rbp
        ret
dlg_LBB2_9:
        inc rcx
        mov ecx, ecx
        xor edx, edx
        push 1
        pop rax
dlg_LBB2_10:
        cmp rcx, rdx
        je dlg_LBB2_2
        mov r8b, byte[rsi + rdx]
        mov byte[rdi + rdx], r8b
        inc rdx
        jmp dlg_LBB2_10
OpenDialog_set_file_ext:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je dlg_LBB3_14
        mov rax, rsi
        xor esi, esi
        cmp byte[rax], 46
        sete sil
        add rsi, rax
        mov rax, rsi
dlg_LBB3_2:
        movzx ecx, byte[rax]
        cmp ecx, 92
        je dlg_LBB3_14
        cmp ecx, 47
        je dlg_LBB3_14
        test ecx, ecx
        je dlg_LBB3_5
        inc rax
        jmp dlg_LBB3_2
dlg_LBB3_5:
        add rdi, 8200
        xor ecx, ecx
        xor eax, eax
dlg_LBB3_6:
        lea r8, [rcx - 1024]
        lea r9, [rdi + rcx]
        xor edx, edx
dlg_LBB3_7:
        cmp r8, rdx
        je dlg_LBB3_14
        movzx r10d, byte[r9]
        test r10d, r10d
        je dlg_LBB3_11
        cmp r10d, 46
        je dlg_LBB3_13
        dec rdx
        inc r9
        jmp dlg_LBB3_7
dlg_LBB3_13:
        mov r8, rcx
        sub r8, rdx
        inc r8
        sub ecx, edx
        mov eax, ecx
        inc eax
        mov rcx, r8
        jmp dlg_LBB3_6
dlg_LBB3_11:
        test eax, eax
        je dlg_LBB3_14
        mov ecx, eax
        add rdi, rcx
        mov edx, 1024
        sub edx, eax
        pop rbp
        jmp copy_field
dlg_LBB3_14:
        xor eax, eax
        pop rbp
        ret
OpenDialog_init:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        and dword[rdi + 4], 0
        lea rsi, [rdi + 8]
        call remember
        test eax, eax
        jne dlg_LBB4_2
        mov dword[rbx + 4], 2
dlg_LBB4_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
remember:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rsi
        mov rbx, rdi
        xor r15d, r15d
        xor r12d, r12d
        xor eax, eax
dlg_LBB5_1:
        cmp r12, 4096
        je dlg_LBB5_9
        mov cl, byte[r14 + r12]
        test cl, cl
        je dlg_LBB5_4
        inc r12
        cmp cl, 47
        cmove eax, r12d
        jmp dlg_LBB5_1
dlg_LBB5_4:
        cmp dword[rbx], 2
        cmovne r12d, eax
        je dlg_LBB5_6
        mov esi, eax
        add rsi, r14
        mov rdi, rbx
        call OpenDialog_set_file_name
        test eax, eax
        je dlg_LBB5_9
dlg_LBB5_6:
        mov eax, r12d
        xor ecx, ecx
dlg_LBB5_7:
        cmp rax, rcx
        je dlg_LBB5_8
        mov dl, byte[r14 + rcx]
        mov byte[rbx + rcx + 4104], dl
        inc rcx
        jmp dlg_LBB5_7
dlg_LBB5_8:
        mov byte[rbx + rax + 4104], 0
        push 1
        pop r15
dlg_LBB5_9:
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
OpenDialog_start:
        mov dword[rdi + 4], 2
        cmp dword[rdi], 2
        jbe dlg_LBB6_2
        push 2
        pop rax
        ret
dlg_LBB6_2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        push 10
        pop rdi
        push 48
        pop rsi
        mov edx, 4096
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dlg_LBB6_63
        mov r14, rax
        push 10
        pop r13
        push 18
        pop rsi
        mov rdi, r13
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js dlg_LBB6_62
        mov r12, rdx
        mov qword[rbp - 48], rax
        mov eax, dword[rbx]
        cmp eax, 1
        lea rcx, [dlg_L_str_5]
        lea rdx, [dlg_L_str_6]
        cmove rdx, rcx
        cmp eax, 2
        lea rax, [dlg_L_str_4]
        cmovne rax, rdx
        xor r15d, r15d
dlg_LBB6_5:
        mov cl, byte[rax + r15]
        test cl, cl
        je dlg_LBB6_6
        mov edx, r15d
        mov byte[r14 + rdx], cl
        inc r15
        jmp dlg_LBB6_5
dlg_LBB6_6:
        mov r8d, r15d
        mov rcx, r12
dlg_LBB6_7:
        mov rax, rcx
        xor edx, edx
        div r13
        or dl, 48
        mov esi, r8d
        inc r8d
        mov byte[r14 + rsi], dl
        cmp rcx, 9
        mov rcx, rax
        ja dlg_LBB6_7
        mov eax, r15d
dlg_LBB6_9:
        cmp rax, rsi
        jae dlg_LBB6_10
        mov cl, byte[r14 + rax]
        mov dl, byte[r14 + rsi]
        mov byte[r14 + rax], dl
        mov byte[r14 + rsi], cl
        inc rax
        dec rsi
        jmp dlg_LBB6_9
dlg_LBB6_10:
        cmp byte[rbx + 4104], 0
        mov eax, r8d
        je dlg_LBB6_13
        lea rsi, [rbx + 4104]
        lea r13d, [r8 + 1]
        mov byte[r14 + rax], 9
        jmp dlg_LBB6_14
dlg_LBB6_13:
        mov rsi, qword[rbx + 9224]
        lea r13d, [r8 + 1]
        mov byte[r14 + rax], 9
        test rsi, rsi
        je dlg_LBB6_21
dlg_LBB6_14:
        mov edi, r13d
        add rdi, r14
        mov edx, 4095
        sub edx, r8d
        call copy_field
        test eax, eax
        je dlg_LBB6_41
dlg_LBB6_15:
        mov eax, r13d
        inc r13d
        cmp byte[r14 + rax], 0
        jne dlg_LBB6_15
        add r15d, 2
dlg_LBB6_17:
        mov r13d, eax
        cmp rax, r15
        jbe dlg_LBB6_21
        cmp byte[r14 + rax - 1], 47
        jne dlg_LBB6_21
        lea ecx, [rax - 2]
        movzx ecx, byte[r14 + rcx]
        cmp ecx, 58
        je dlg_LBB6_21
        dec rax
        cmp ecx, 9
        jne dlg_LBB6_17
dlg_LBB6_21:
        cmp r13d, 4093
        jbe dlg_LBB6_22
dlg_LBB6_41:
        test r12, r12
        mov r15, qword[rbp - 48]
        js dlg_LBB6_61
        push 10
        pop rdi
        push 21
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
dlg_LBB6_61:
        push 10
        pop rdi
        push 21
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
dlg_LBB6_62:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
dlg_LBB6_63:
        mov eax, dword[rbx + 4]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
dlg_LBB6_22:
        lea edx, [r13 + 1]
        mov eax, r13d
        mov byte[r14 + rax], 9
        cmp dword[rbx], 1
        mov ecx, edx
        jne dlg_LBB6_23
        mov rdi, r14
        add rdi, rcx
        lea rsi, [rbx + 8200]
        mov edx, 4095
        sub edx, r13d
        call copy_field
        test eax, eax
        je dlg_LBB6_41
dlg_LBB6_25:
        inc r13d
        cmp byte[r14 + r13], 0
        jne dlg_LBB6_25
        cmp r13d, 4094
        ja dlg_LBB6_41
        lea eax, [r13 + 1]
        mov edx, r13d
        jmp dlg_LBB6_28
dlg_LBB6_23:
        mov eax, r13d
        add eax, 2
        mov r13, rcx
dlg_LBB6_28:
        mov byte[r14 + r13], 9
        mov rcx, qword[rbx + 9232]
        test rcx, rcx
        je dlg_LBB6_36
        cmp dword[rbx], 0
        je dlg_LBB6_30
dlg_LBB6_36:
        mov eax, eax
        mov byte[r14 + rax], 0
        lea rdx, [dlg_L_str]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, r14
        xor r8d, r8d
        call native_call
        mov r13, rax
        cmp rax, -3
        jne dlg_LBB6_38
        lea rdx, [dlg_L_str_1]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, r14
        xor r8d, r8d
        call native_call
        mov r13, rax
dlg_LBB6_38:
        test r13, r13
        jle dlg_LBB6_41
        push 10
        pop rdi
        push 22
        pop rsi
        mov rdx, r12
        mov rcx, r13
        xor r8d, r8d
        call native_call
        test rax, rax
        js dlg_LBB6_40
        mov rsi, qword[rbx + 9240]
        mov rdi, r13
        call wait_for
        test rax, rax
        mov r15, qword[rbp - 48]
        js dlg_LBB6_61
        mov rdi, r15
        mov rsi, r14
        call read_reply
        test rax, rax
        je dlg_LBB6_54
        lea rcx, [rax - 2]
        cmp rcx, 4094
        ja dlg_LBB6_61
        cmp byte[r14 + rax - 1], 0
        jne dlg_LBB6_61
        cmp byte[r14], 0
        je dlg_LBB6_61
        mov rdi, rbx
        mov rsi, r14
        call remember
        test eax, eax
        je dlg_LBB6_61
        lea rdi, [rbx + 8]
        mov rsi, r14
        mov edx, 4096
        call copy_field
        test eax, eax
        je dlg_LBB6_61
        mov dword[rbx + 4], 1
        jmp dlg_LBB6_61
dlg_LBB6_30:
        mov r8d, dword[rcx]
        test r8d, r8d
        je dlg_LBB6_36
        cmp r8d, 256
        ja dlg_LBB6_41
        mov esi, 4095
        sub esi, edx
        cmp r8d, esi
        ja dlg_LBB6_41
        xor edx, edx
        mov rsi, 1125899906842677
        xor edi, edi
dlg_LBB6_34:
        mov r10d, r8d
        cmp rdx, r10
        jae dlg_LBB6_35
        mov r9b, byte[rcx + rdx + 4]
        mov r8d, eax
        test r9b, r9b
        je dlg_LBB6_44
        lea r10d, [r9 - 127]
        cmp r10b, -94
        jb dlg_LBB6_41
        movzx r10d, r9b
        add r10d, -42
        cmp r10d, 50
        ja dlg_LBB6_50
        bt rsi, r10
        jb dlg_LBB6_41
dlg_LBB6_50:
        inc eax
        mov byte[r14 + r8], r9b
        inc edi
        jmp dlg_LBB6_51
dlg_LBB6_44:
        test edi, edi
        je dlg_LBB6_41
        lea r9, [rdx + 1]
        xor edi, edi
        cmp r9, r10
        jae dlg_LBB6_51
        inc eax
        mov byte[r14 + r8], 44
dlg_LBB6_51:
        mov r8d, dword[rcx]
        inc rdx
        jmp dlg_LBB6_34
dlg_LBB6_40:
        push 13
        pop rdi
        push 2
        pop rsi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, r13
        xor esi, esi
        call wait_for
        jmp dlg_LBB6_41
dlg_LBB6_54:
        and dword[rbx + 4], 0
        jmp dlg_LBB6_61
dlg_LBB6_35:
        test edi, edi
        jne dlg_LBB6_41
        jmp dlg_LBB6_36
wait_for:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r15, rdi
        test rsi, rsi
        push 5
        pop rax
        push 11
        pop r12
        cmovne r12, rax
        push 10
        pop r13
        push 8
        pop r14
dlg_LBB7_1:
        mov rdi, r13
        mov rsi, r12
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je dlg_LBB7_2
        test rbx, rbx
        je dlg_LBB7_5
        cmp rax, -12
        jne dlg_LBB7_5
        mov esi, 2048
        push 15
        pop rdi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 2048
        jne dlg_LBB7_1
        call rbx
        jmp dlg_LBB7_1
dlg_LBB7_2:
        mov rax, rdx
        jmp dlg_LBB7_3
dlg_LBB7_5:
        push -1
        pop rax
dlg_LBB7_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ColorDialog_init:
        push rbp
        mov rbp, rsp
        and dword[rdi + 4], 0
        and dword[rdi + 20], 0
        pop rbp
        ret
ColorDialog_start:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov dword[rdi + 4], 2
        push 10
        pop rdi
        push 1
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dlg_LBB9_11
        cmp dword[rbx + 8], 0
        jne dlg_LBB9_11
        mov r15, rax
        shl rdx, 32
        mov rax, 4850179238772342784
        xor r15, rax
        xor r15, rdx
        push 10
        pop rdi
        push 14
        pop rsi
        push 1
        pop rcx
        mov rdx, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dlg_LBB9_11
        mov r14, rax
        mov eax, 16777215
        and eax, dword[rbx + 12]
        mov dword[r14], eax
        mov eax, dword[rbx + 20]
        mov dword[r14 + 4], eax
        xor eax, eax
dlg_LBB9_4:
        cmp rax, 10
        je dlg_LBB9_5
        mov ecx, dword[rbx + 4*rax + 24]
        mov dword[r14 + 4*rax + 8], ecx
        inc rax
        jmp dlg_LBB9_4
dlg_LBB9_5:
        lea rax, [rbp - 47]
        mov byte[rax - 1], 64
        push 60
        pop rcx
        lea rdx, [dlg_L_str_2]
dlg_LBB9_6:
        cmp rcx, -4
        je dlg_LBB9_7
        mov rsi, r15
        shr rsi, cl
        and esi, 15
        mov sil, byte[rsi + rdx]
        mov byte[rax], sil
        add rcx, -4
        inc rax
        jmp dlg_LBB9_6
dlg_LBB9_7:
        lea rcx, [rbp - 48]
        mov byte[rcx + 17], 0
        lea rdx, [dlg_L_str_3]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dlg_LBB9_10
        mov rsi, qword[rbx + 64]
        mov rdi, rax
        call wait_for
        test rax, rax
        je dlg_LBB9_9
        mov rcx, rax
        and rcx, -16777216
        cmp rcx, 16777216
        jne dlg_LBB9_10
        and eax, 16777215
        mov dword[rbx + 12], eax
        mov dword[rbx + 4], 1
        mov eax, dword[r14 + 4]
        mov dword[rbx + 20], eax
        xor eax, eax
dlg_LBB9_14:
        cmp rax, 10
        je dlg_LBB9_10
        mov ecx, dword[r14 + 4*rax + 8]
        mov dword[rbx + 4*rax + 24], ecx
        inc rax
        jmp dlg_LBB9_14
dlg_LBB9_9:
        and dword[rbx + 4], 0
dlg_LBB9_10:
        push 10
        pop rdi
        push 15
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
dlg_LBB9_11:
        mov eax, dword[rbx + 4]
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
dlg_L_str:
        db 47,83,89,83,47,70,105,108,101,32,77,97,110,97,103,101,114,115,47,79,80,69,78,68,73,65,76,0
dlg_L_str_1:
        db 47,80,82,79,71,82,65,77,83,47,70,73,76,69,83,46,66,73,78,0
dlg_L_str_2:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
dlg_L_str_3:
        db 47,83,89,83,47,67,79,76,82,68,73,65,76,0
dlg_L_str_4:
        db 64,100,105,114,112,58,0
dlg_L_str_5:
        db 64,115,97,118,101,58,0
dlg_L_str_6:
        db 64,112,105,112,101,58,0
virtual at image_end

assert $ - image_end <= 0
end virtual
