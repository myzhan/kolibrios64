; Generated native x86-64 assembly.
close_requested:
        push rbp
        mov rbp, rsp
        call parse
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov eax, ecx
        pop rbp
        ret
parse:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rdx, [args]
        xor ecx, ecx
        push -1
        pop rax
demo_LBB1_1:
        test rdi, rdi
        je demo_LBB1_19
        movzx esi, byte[rdi]
        cmp esi, 9
        je demo_LBB1_29
        cmp esi, 32
        jne demo_LBB1_4
demo_LBB1_29:
        inc rdi
        jmp demo_LBB1_1
demo_LBB1_4:
        test esi, esi
        je demo_LBB1_19
        cmp rcx, 3
        je demo_LBB1_28
        lea rsi, [rcx + 1]
        mov qword[rbp + 8*rcx - 32], rdx
        xor r8d, r8d
demo_LBB1_7:
        movzx r9d, byte[rdi]
        test r9d, r9d
        je demo_LBB1_16
        test r8d, r8d
        je demo_LBB1_9
        cmp r9b, 34
        jne demo_LBB1_12
        jmp demo_LBB1_14
demo_LBB1_9:
        cmp r9d, 34
        je demo_LBB1_14
        cmp r9d, 9
        je demo_LBB1_17
        cmp r9d, 32
        je demo_LBB1_17
demo_LBB1_12:
        mov byte[rdx], r9b
        inc rdx
        jmp demo_LBB1_15
demo_LBB1_14:
        xor r8d, 1
demo_LBB1_15:
        inc rdi
        jmp demo_LBB1_7
demo_LBB1_16:
        test r8d, r8d
        jne demo_LBB1_28
demo_LBB1_17:
        cmp rdx, qword[rbp + 8*rcx - 32]
        je demo_LBB1_28
        mov byte[rdx], 0
        inc rdx
        mov rcx, rsi
        jmp demo_LBB1_1
demo_LBB1_19:
        xor edx, edx
        cmp rcx, 2
        jb demo_LBB1_23
        mov esi, ecx
        dec esi
        mov rsi, qword[rbp + 8*rsi - 32]
        cmp byte[rsi], 45
        jne demo_LBB1_23
        cmp byte[rsi + 1], 101
        jne demo_LBB1_23
        xor edx, edx
        cmp byte[rsi + 2], 0
        sete dl
demo_LBB1_23:
        sub ecx, edx
        lea esi, [rcx - 3]
        cmp esi, -2
        jb demo_LBB1_28
        mov rax, qword[rbp - 32]
        mov qword[input], rax
        cmp ecx, 2
        jne demo_LBB1_25
        mov rax, qword[rbp - 24]
        jmp demo_LBB1_27
demo_LBB1_25:
        xor eax, eax
demo_LBB1_27:
        mov qword[destination], rax
        mov eax, edx
demo_LBB1_28:
        add rsp, 32
        pop rbp
        ret
run_unimg:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        call parse
        test eax, eax
        js demo_LBB2_1
        lea rdi, [demo_L_str_1]
        call print_text
        mov rdi, qword[input]
        call print_text
        lea rdi, [demo_L_str_2]
        call print_text
        mov rsi, qword[input]
        push 8
        pop rdi
        lea rdx, [rbp - 192]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r15, [demo_L_str_5]
        test rax, rax
        js demo_LBB2_30
        test byte[rbp - 184], 16
        jne demo_LBB2_30
        mov rdx, qword[rbp - 192]
        lea rax, [rdx - 67108865]
        cmp rax, -67108353
        jae demo_LBB2_6
        lea r15, [demo_L_str_6]
        jmp demo_LBB2_30
demo_LBB2_1:
        lea rdi, [demo_L_str]
        call print_text
        push 1
        pop rbx
        jmp demo_LBB2_76
demo_LBB2_6:
        mov dword[disk_size], edx
        add edx, 4095
        and edx, 268431360
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB2_7
        mov qword[disk], rax
        mov rsi, qword[input]
        xor r13d, r13d
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB2_30
        mov r14, rax
        mov r12d, 32768
        push 5
        pop r15
demo_LBB2_10:
        mov ebx, r13d
        mov ecx, dword[disk_size]
        sub ecx, r13d
        jbe demo_LBB2_12
        mov edx, ebx
        add rdx, qword[disk]
        cmp ecx, r12d
        cmovae ecx, r12d
        mov rdi, r15
        mov rsi, r14
        xor r8d, r8d
        call native_call
        lea r13d, [rax + rbx]
        test rax, rax
        jg demo_LBB2_10
demo_LBB2_12:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp ebx, dword[disk_size]
        jne demo_LBB2_13
        mov rdi, qword[disk]
        movzx esi, word[rdi + 11]
        movzx r13d, byte[rdi + 13]
        movzx r12d, word[rdi + 14]
        movzx r10d, byte[rdi + 16]
        movzx r14d, word[rdi + 19]
        movzx r9d, word[rdi + 22]
        movzx ecx, word[rdi + 17]
        mov dword[root_entries], ecx
        test r14d, r14d
        jne demo_LBB2_16
        mov r14d, dword[rdi + 32]
demo_LBB2_16:
        lea eax, [rsi - 4097]
        lea r15, [demo_L_str_9]
        cmp eax, -3585
        jb demo_LBB2_30
        lea eax, [rsi - 1]
        test esi, eax
        jne demo_LBB2_30
        mov eax, r13d
        dec al
        js demo_LBB2_30
        lea eax, [r13 - 1]
        test eax, r13d
        jne demo_LBB2_30
        test r12w, r12w
        je demo_LBB2_30
        test r10b, r10b
        je demo_LBB2_30
        test r9w, r9w
        je demo_LBB2_30
        test cx, cx
        je demo_LBB2_30
        mov eax, ebx
        xor edx, edx
        div esi
        cmp r14d, eax
        ja demo_LBB2_30
        mov r8d, r9d
        imul r8d, r10d
        add r8d, r12d
        shl ecx, 5
        lea eax, [rsi + rcx]
        dec eax
        xor edx, edx
        div esi
        mov r11d, eax
        add r11d, r8d
        mov ecx, r14d
        sub ecx, r11d
        jbe demo_LBB2_26
        mov eax, ecx
        xor edx, edx
        div r13d
        mov dword[clusters], eax
        lea r15, [demo_L_str_11]
        cmp ecx, r13d
        jb demo_LBB2_30
        cmp eax, 4084
        ja demo_LBB2_30
        lea eax, [rax + 2*rax]
        add eax, 3
        shr eax, 1
        add eax, 2
        mov ecx, r9d
        imul ecx, esi
        cmp eax, ecx
        ja demo_LBB2_30
        mov ebx, r12d
        imul ebx, esi
        lea rax, [rdi + rbx]
        mov qword[fat], rax
        imul r8d, esi
        mov dword[root_offset], r8d
        imul r11d, esi
        mov qword[rbp - 48], r11
        lea rax, [r11 + rdi]
        mov qword[data], rax
        mov eax, r13d
        imul eax, esi
        mov dword[cluster_bytes], eax
        lea rdi, [demo_L_str_12]
        mov dword[rbp - 52], r9d
        mov r15d, r10d
        call field
        lea rdi, [demo_L_str_13]
        mov esi, r13d
        call field
        lea rdi, [demo_L_str_14]
        mov esi, r12d
        call field
        lea rdi, [demo_L_str_15]
        mov esi, r15d
        call field
        mov esi, dword[root_entries]
        lea rdi, [demo_L_str_16]
        call field
        lea rdi, [demo_L_str_17]
        mov esi, r14d
        call field
        lea rdi, [demo_L_str_18]
        mov esi, dword[rbp - 52]
        call field
        lea rdi, [demo_L_str_19]
        mov esi, ebx
        call field
        mov esi, dword[root_offset]
        lea rdi, [demo_L_str_20]
        call field
        lea rdi, [demo_L_str_21]
        mov rsi, qword[rbp - 48]
        call field
        xor r12d, r12d
        lea rdx, [demo_L_str_22]
        lea r14, [path]
        lea rax, [demo_L_str_23]
        mov qword[rbp - 48], rax
demo_LBB2_32:
        lea rcx, [seen]
        mov dword[writing], r12d
        cmp r12d, 1
        jg demo_LBB2_75
        xor eax, eax
demo_LBB2_34:
        cmp rax, 4086
        je demo_LBB2_35
        mov byte[rax + rcx], 0
        inc rax
        jmp demo_LBB2_34
demo_LBB2_35:
        mov r15, qword[destination]
        xor ebx, ebx
        mov r13, r15
        test r15, r15
        jne demo_LBB2_42
        mov r13, qword[input]
        lea rax, [r13 + 1]
demo_LBB2_37:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je demo_LBB2_48
        test ecx, ecx
        je demo_LBB2_39
        jmp demo_LBB2_49
demo_LBB2_48:
        mov r13, rax
demo_LBB2_49:
        inc rax
        jmp demo_LBB2_37
demo_LBB2_39:
        xor eax, eax
demo_LBB2_40:
        cmp rax, 8
        je demo_LBB2_41
        mov cl, byte[rax + rdx]
        mov byte[rax + r14], cl
        inc rax
        jmp demo_LBB2_40
demo_LBB2_41:
        push 8
        pop rbx
demo_LBB2_42:
        test r15, r15
        je demo_LBB2_45
        cmp byte[r13], 47
        je demo_LBB2_45
        mov byte[path], 47
        push 1
        pop rbx
demo_LBB2_45:
        mov rdi, r13
        call len
        add eax, ebx
        cmp eax, 4095
        ja demo_LBB2_60
demo_LBB2_46:
        mov cl, byte[r13]
        mov eax, ebx
        test cl, cl
        je demo_LBB2_51
        inc r13
        inc ebx
        mov byte[rax + r14], cl
        jmp demo_LBB2_46
demo_LBB2_51:
        mov r13, rax
        cmp rax, 2
        jb demo_LBB2_53
        lea rax, [r13 - 1]
        cmp byte[r13 + r14 - 1], 47
        je demo_LBB2_51
demo_LBB2_53:
        mov eax, r13d
        mov byte[rax + r14], 0
        test r12d, r12d
        je demo_LBB2_73
        cmp r13, 2
        jb demo_LBB2_73
        test r15, r15
        jne demo_LBB2_65
        push 13
        pop rdi
        push 73
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 1
        jne demo_LBB2_65
        push 13
        pop rdi
        push 73
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        push 96
        pop r8
        call native_call
        test rax, rax
        jns demo_LBB2_65
        push 13
        pop rdi
        push 73
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 1
        je demo_LBB2_59
demo_LBB2_65:
        push 1
        pop rbx
demo_LBB2_66:
        cmp ebx, r13d
        ja demo_LBB2_73
        mov r12d, ebx
        movzx r15d, byte[r12 + r14]
        cmp r15d, 47
        je demo_LBB2_69
        test r15d, r15d
        jne demo_LBB2_71
demo_LBB2_69:
        mov byte[r12 + r14], 0
        call directory
        test eax, eax
        je demo_LBB2_61
        mov byte[r12 + r14], r15b
demo_LBB2_71:
        inc ebx
        jmp demo_LBB2_66
demo_LBB2_73:
        xor edi, edi
        xor esi, esi
        call walk
        test eax, eax
        je demo_LBB2_61
        mov r12d, dword[writing]
        inc r12d
        lea rdx, [demo_L_str_22]
        jmp demo_LBB2_32
demo_LBB2_7:
        lea r15, [demo_L_str_7]
        jmp demo_LBB2_30
demo_LBB2_13:
        lea r15, [demo_L_str_8]
demo_LBB2_30:
        mov qword[error], r15
demo_LBB2_61:
        cmp dword[writing], 0
        je demo_LBB2_63
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB2_63:
        lea rdi, [demo_L_str_4]
        call print_text
        mov rdi, qword[error]
        call print_text
        lea rdi, [demo_L_str_2]
        call print_text
        push 1
        pop rbx
        cmp byte[path], 0
        je demo_LBB2_76
        lea rdi, [path]
        call print_text
        lea rdi, [demo_L_str_2]
        call print_text
demo_LBB2_76:
        mov eax, ebx
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB2_26:
        lea r15, [demo_L_str_10]
        jmp demo_LBB2_30
demo_LBB2_75:
        lea rdi, [demo_L_str_3]
        call print_text
        xor ebx, ebx
        jmp demo_LBB2_76
demo_LBB2_59:
        lea rax, [demo_L_str_24]
        mov qword[rbp - 48], rax
demo_LBB2_60:
        mov rax, qword[rbp - 48]
        mov qword[error], rax
        jmp demo_LBB2_61
print_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call len
        mov r14d, eax
        mov r13d, 512
        push 14
        pop r15
        push 1
        pop r12
demo_LBB3_1:
        test r14d, r14d
        je demo_LBB3_3
        cmp r14d, r13d
        mov ecx, 512
        cmovb ecx, r14d
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        add rbx, rax
        sub r14d, eax
        test rax, rax
        jg demo_LBB3_1
demo_LBB3_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
walk:
        cmp esi, 65
        jb demo_LBB4_3
        lea rax, [demo_L_str_26]
        mov qword[error], rax
        xor eax, eax
        ret
demo_LBB4_3:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 616
        mov r15d, esi
        mov r14d, edi
        lea rdi, [path]
        call len
        lea ecx, [rax + 1]
        mov qword[rbp - 88], rcx
        mov qword[rbp - 104], rax
        mov eax, eax
        mov qword[rbp - 72], rax
        lea eax, [r15 + 1]
        mov dword[rbp - 60], eax
        xor ebx, ebx
        xor r13d, r13d
        xor edx, edx
        mov qword[rbp - 96], r15
demo_LBB4_4:
        test r15d, r15d
        mov dword[rbp - 52], edx
        mov qword[rbp - 112], r14
        je demo_LBB4_9
        mov edi, r14d
        call claim
        test eax, eax
        je demo_LBB4_6
        add r14d, -2
        mov esi, dword[cluster_bytes]
        imul r14d, esi
        add r14, qword[data]
        mov edx, dword[rbp - 52]
        jmp demo_LBB4_10
demo_LBB4_9:
        mov r14d, dword[root_offset]
        add r14, qword[disk]
        mov esi, dword[cluster_bytes]
demo_LBB4_10:
        test r15d, r15d
        jne demo_LBB4_11
        mov esi, dword[root_entries]
        jmp demo_LBB4_13
demo_LBB4_11:
        shr esi, 5
demo_LBB4_13:
        xor r12d, r12d
        push 1
        pop r15
        mov dword[rbp - 56], esi
demo_LBB4_14:
        cmp r12d, esi
        jae demo_LBB4_21
        test edx, edx
        jne demo_LBB4_21
        movzx ecx, byte[r14]
        xor eax, eax
        cmp ecx, 229
        je demo_LBB4_17
        test ecx, ecx
        je demo_LBB4_20
        mov al, byte[r14 + 11]
        cmp al, 15
        jne demo_LBB4_40
        test cl, cl
        js demo_LBB4_26
        mov eax, ecx
        and eax, 63
        lea edx, [rax - 1]
        cmp dl, 19
        ja demo_LBB4_26
        cmp byte[r14 + 12], 0
        jne demo_LBB4_26
        cmp word[r14 + 26], 0
        jne demo_LBB4_26
        cmp cl, 64
        jae demo_LBB4_32
        cmp r13d, eax
        jne demo_LBB4_34
        movzx ecx, byte[r14 + 13]
        cmp dword[rbp - 120], ecx
        jne demo_LBB4_34
        jmp demo_LBB4_36
demo_LBB4_17:
        xor r13d, r13d
        jmp demo_LBB4_18
demo_LBB4_40:
        test al, 8
        jne demo_LBB4_41
        cmp ecx, 46
        jne demo_LBB4_46
        movzx eax, byte[r14 + 1]
        cmp eax, 32
        je demo_LBB4_41
        cmp eax, 46
        jne demo_LBB4_46
        cmp byte[r14 + 2], 32
        jne demo_LBB4_46
demo_LBB4_41:
        xor r13d, r13d
demo_LBB4_84:
        xor eax, eax
        jmp demo_LBB4_18
demo_LBB4_32:
        imul ebx, eax, 13
        movzx ecx, byte[r14 + 13]
        mov dword[rbp - 120], ecx
demo_LBB4_36:
        lea r13d, [rax - 1]
        imul rax, rax, 13
        add rax, -13
        xor ecx, ecx
demo_LBB4_37:
        cmp rcx, 13
        je demo_LBB4_38
        xor edx, edx
        cmp rcx, 11
        setae dl
        cmp rcx, 5
        lea rdx, [rdx + rdx + 4]
        cmovb rdx, r15
        add rdx, r14
        movzx edx, word[rdx + 2*rcx]
        lea esi, [rax + rcx]
        mov word[rbp + 2*rsi - 644], dx
        inc rcx
        jmp demo_LBB4_37
demo_LBB4_38:
        mov eax, ebx
        mov edx, dword[rbp - 52]
        mov esi, dword[rbp - 56]
demo_LBB4_18:
        inc r12d
        add r14, 32
        mov ebx, eax
        jmp demo_LBB4_14
demo_LBB4_46:
        mov rax, qword[rbp - 104]
        mov dword[rbp - 48], eax
        mov esi, eax
        cmp eax, 2
        jb demo_LBB4_50
        mov rax, qword[rbp - 88]
        cmp eax, 4095
        ja demo_LBB4_48
        mov dword[rbp - 48], eax
        mov rcx, rax
        lea rax, [path]
        mov rdx, qword[rbp - 72]
        mov byte[rdx + rax], 47
        mov byte[rcx + rax], 0
        mov esi, ecx
demo_LBB4_50:
        test ebx, ebx
        mov dword[rbp - 44], esi
        je demo_LBB4_66
        xor eax, eax
        push -11
        pop rcx
demo_LBB4_52:
        test rcx, rcx
        je demo_LBB4_53
        mov edx, eax
        shl edx, 7
        shr eax, 1
        or eax, edx
        add al, byte[r14 + rcx + 11]
        movzx eax, al
        inc rcx
        jmp demo_LBB4_52
demo_LBB4_53:
        test r13d, r13d
        jne demo_LBB4_54
        cmp eax, dword[rbp - 120]
        jne demo_LBB4_54
        xor r13d, r13d
demo_LBB4_57:
        cmp r13d, ebx
        jae demo_LBB4_75
        mov eax, r13d
        movzx esi, word[rbp + 2*rax - 644]
        test esi, esi
        je demo_LBB4_75
        mov eax, esi
        and eax, 64512
        cmp ax, -10240
        jne demo_LBB4_64
        inc r13d
        cmp r13d, ebx
        jae demo_LBB4_61
        mov eax, r13d
        movzx eax, word[rbp + 2*rax - 644]
        lea ecx, [rax + 8192]
        cmp cx, -1024
        jb demo_LBB4_61
        shl esi, 10
        add esi, eax
        add esi, -56613888
demo_LBB4_64:
        cmp r13d, 254
        ja demo_LBB4_26
        lea rdi, [rbp - 48]
        call put_char
        inc r13d
        test eax, eax
        je demo_LBB4_26
        jmp demo_LBB4_57
demo_LBB4_66:
        xor ebx, ebx
demo_LBB4_67:
        cmp rbx, 11
        je demo_LBB4_75
        movzx r15d, byte[r14 + rbx]
        cmp r15d, 32
        je demo_LBB4_74
        cmp rbx, 8
        jne demo_LBB4_71
        lea rdi, [rbp - 48]
        push 46
        pop rsi
        call put_char
        test eax, eax
        je demo_LBB4_6
demo_LBB4_71:
        cmp r15d, 5
        mov eax, r15d
        mov ecx, 229
        cmove eax, ecx
        test rbx, rbx
        cmovne eax, r15d
        movzx ecx, byte[r14 + 12]
        mov edx, ebx
        and edx, 8
        add edx, 8
        lea edi, [rax - 65]
        mov esi, eax
        or esi, 32
        cmp edi, 26
        cmovae esi, eax
        test edx, ecx
        cmove esi, eax
        cmp esi, 128
        jb demo_LBB4_73
        add esi, -128
        lea rax, [cp866]
        movzx esi, word[rax + 2*rsi]
demo_LBB4_73:
        lea rdi, [rbp - 48]
        call put_char
        test eax, eax
        je demo_LBB4_6
demo_LBB4_74:
        inc rbx
        push 1
        pop r15
        jmp demo_LBB4_67
demo_LBB4_75:
        mov eax, dword[rbp - 48]
        cmp eax, dword[rbp - 44]
        je demo_LBB4_78
        dec eax
        lea rcx, [path]
        movzx eax, byte[rax + rcx]
        cmp eax, 46
        je demo_LBB4_78
        cmp eax, 32
        je demo_LBB4_78
        movzx ebx, word[r14 + 26]
        test byte[r14 + 11], 16
        jne demo_LBB4_80
        mov edx, dword[r14 + 28]
        cmp dword[writing], 0
        je demo_LBB4_88
        lea rdi, [demo_L_str_34]
        mov dword[rbp - 44], edx
        call print_text
        mov r13, rbx
        lea rbx, [path]
        mov rdi, rbx
        call print_text
        lea rdi, [demo_L_str_2]
        call print_text
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, rbx
        mov rbx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edx, dword[rbp - 44]
        test rax, rax
        js demo_LBB4_87
demo_LBB4_88:
        test edx, edx
        sete al
        test ebx, ebx
        setne cl
        test cl, al
        jne demo_LBB4_89
demo_LBB4_90:
        test edx, edx
        je demo_LBB4_101
        mov r15d, edx
        mov edi, ebx
        call claim
        test eax, eax
        je demo_LBB4_6
        mov eax, dword[cluster_bytes]
        mov ecx, r15d
        cmp r15d, eax
        mov r15d, eax
        cmovb r15d, ecx
        mov qword[rbp - 80], rbx
        add ebx, -2
        imul ebx, eax
        add rbx, qword[data]
        sub ecx, r15d
        mov dword[rbp - 44], ecx
demo_LBB4_93:
        cmp dword[writing], 0
        je demo_LBB4_98
        test r15d, r15d
        je demo_LBB4_98
        mov eax, 8192
        cmp r15d, eax
        mov r13d, 8192
        cmovb r13d, r15d
        push 11
        pop rdi
        push 7
        pop rsi
        mov rdx, rbx
        mov rcx, r13
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB4_96
        sub r15d, r13d
        add rbx, r13
        jmp demo_LBB4_93
demo_LBB4_98:
        mov rdi, qword[rbp - 80]
        call next_cluster
        mov ebx, eax
        mov edx, dword[rbp - 44]
        test edx, edx
        push 1
        pop r15
        jne demo_LBB4_90
        cmp ebx, 4088
        jae demo_LBB4_90
        jmp demo_LBB4_100
demo_LBB4_80:
        cmp dword[writing], 0
        je demo_LBB4_82
        call directory
        test eax, eax
        je demo_LBB4_6
demo_LBB4_82:
        mov edi, ebx
        mov esi, dword[rbp - 60]
        call walk
        test eax, eax
        je demo_LBB4_6
demo_LBB4_83:
        lea rax, [path]
        mov rcx, qword[rbp - 72]
        mov byte[rcx + rax], 0
        xor r13d, r13d
        mov edx, dword[rbp - 52]
        mov esi, dword[rbp - 56]
        jmp demo_LBB4_84
demo_LBB4_101:
        cmp dword[writing], 0
        je demo_LBB4_83
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB4_103
        jmp demo_LBB4_83
demo_LBB4_20:
        push 1
        pop rdx
demo_LBB4_21:
        mov dword[rbp - 124], r13d
        mov dword[rbp - 116], ebx
        mov r15, qword[rbp - 96]
        test r15d, r15d
        mov rdi, qword[rbp - 112]
        je demo_LBB4_23
        mov r14d, edx
        call next_cluster
        mov edx, r14d
        mov r14d, eax
        cmp eax, 4088
        jb demo_LBB4_4
demo_LBB4_23:
        push 1
        pop rax
        jmp demo_LBB4_7
demo_LBB4_26:
        lea rax, [demo_L_str_28]
        jmp demo_LBB4_27
demo_LBB4_96:
        lea rax, [demo_L_str_37]
        jmp demo_LBB4_27
demo_LBB4_61:
        lea rax, [demo_L_str_31]
        jmp demo_LBB4_27
demo_LBB4_34:
        lea rax, [demo_L_str_29]
        jmp demo_LBB4_27
demo_LBB4_78:
        lea rax, [demo_L_str_32]
        jmp demo_LBB4_27
demo_LBB4_54:
        lea rax, [demo_L_str_30]
        jmp demo_LBB4_27
demo_LBB4_48:
        lea rax, [demo_L_str_23]
        jmp demo_LBB4_27
demo_LBB4_89:
        lea rax, [demo_L_str_36]
        jmp demo_LBB4_27
demo_LBB4_100:
        lea rax, [demo_L_str_38]
        jmp demo_LBB4_27
demo_LBB4_87:
        lea rax, [demo_L_str_35]
demo_LBB4_27:
        mov qword[error], rax
demo_LBB4_6:
        xor eax, eax
demo_LBB4_7:
        add rsp, 616
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB4_103:
        lea rax, [demo_L_str_39]
        jmp demo_LBB4_27
len:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
demo_LBB5_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne demo_LBB5_1
        pop rbp
        ret
field:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        lea rbx, [rbp - 10]
        mov word[rbx], 10
        push 10
        pop rcx
demo_LBB6_1:
        mov eax, esi
        xor edx, edx
        div ecx
        or dl, 48
        mov byte[rbx - 1], dl
        dec rbx
        cmp esi, 9
        mov esi, eax
        ja demo_LBB6_1
        call print_text
        mov rdi, rbx
        call print_text
        add rsp, 24
        pop rbx
        pop rbp
        ret
directory:
        push rbp
        mov rbp, rsp
        sub rsp, 128
        lea rsi, [path]
        push 8
        pop rdi
        lea rdx, [rbp - 128]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je demo_LBB7_4
        cmp rax, -3
        jne demo_LBB7_5
        lea rdx, [path]
        push 11
        pop rdi
        push 1
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je demo_LBB7_3
demo_LBB7_5:
        lea rax, [demo_L_str_25]
        mov qword[error], rax
        xor eax, eax
        jmp demo_LBB7_6
demo_LBB7_4:
        test byte[rbp - 120], 16
        je demo_LBB7_5
demo_LBB7_3:
        push 1
        pop rax
demo_LBB7_6:
        add rsp, 128
        pop rbp
        ret
claim:
        push rbp
        mov rbp, rsp
        cmp edi, 2
        jb demo_LBB8_3
        mov eax, dword[clusters]
        add eax, 2
        cmp edi, eax
        setae al
        cmp edi, 4080
        setae cl
        or cl, al
        jne demo_LBB8_3
        mov eax, edi
        lea rcx, [seen]
        cmp byte[rax + rcx], 0
        je demo_LBB8_4
demo_LBB8_3:
        lea rax, [demo_L_str_27]
        mov qword[error], rax
        xor eax, eax
demo_LBB8_5:
        pop rbp
        ret
demo_LBB8_4:
        mov byte[rax + rcx], 1
        push 1
        pop rax
        jmp demo_LBB8_5
next_cluster:
        push rbp
        mov rbp, rsp
        mov rax, qword[fat]
        mov ecx, edi
        shr ecx, 1
        mov edx, edi
        add rdx, rcx
        movzx eax, word[rax + rdx]
        mov ecx, eax
        shr ecx, 4
        and eax, 4095
        test dil, 1
        cmovne eax, ecx
        pop rbp
        ret
put_char:
        push rbp
        mov rbp, rsp
        mov eax, esi
        and eax, 2095104
        cmp eax, 55296
        je demo_LBB10_11
        cmp esi, 65535
        je demo_LBB10_11
        cmp esi, 124
        je demo_LBB10_11
        mov eax, esi
        and eax, 2097149
        cmp eax, 60
        je demo_LBB10_11
        cmp esi, 63
        je demo_LBB10_11
        mov eax, esi
        and eax, 2097143
        cmp eax, 34
        je demo_LBB10_11
        cmp esi, 58
        je demo_LBB10_11
        cmp esi, 92
        je demo_LBB10_11
        cmp esi, 47
        je demo_LBB10_11
        cmp esi, 32
        jb demo_LBB10_11
        cmp esi, 127
        je demo_LBB10_11
        xor ecx, ecx
        cmp esi, 128
        jb demo_LBB10_17
        cmp esi, 2048
        jae demo_LBB10_16
        push 1
        pop rcx
        jmp demo_LBB10_17
demo_LBB10_11:
        lea rax, [demo_L_str_33]
        jmp demo_LBB10_12
demo_LBB10_16:
        cmp esi, 65536
        push 3
        pop rcx
        sbb ecx, 0
demo_LBB10_17:
        mov eax, dword[rdi]
        lea edx, [rcx + rax]
        add edx, -4095
        cmp edx, -4097
        ja demo_LBB10_19
        lea rax, [demo_L_str_23]
demo_LBB10_12:
        mov qword[error], rax
        xor eax, eax
        jmp demo_LBB10_27
demo_LBB10_19:
        mov edx, ecx
        test ecx, ecx
        je demo_LBB10_23
        cmp ecx, 1
        jne demo_LBB10_21
        mov edx, 192
        jmp demo_LBB10_23
demo_LBB10_21:
        xor edx, edx
        cmp ecx, 2
        setne dl
        or edx, 14
        shl edx, 4
demo_LBB10_23:
        imul ecx, ecx, 6
        mov r8d, esi
        shr r8d, cl
        or r8d, edx
        add ecx, -6
        lea rdx, [path]
demo_LBB10_24:
        lea r9d, [rax + 1]
        mov dword[rdi], r9d
        mov eax, eax
        mov byte[rax + rdx], r8b
        cmp ecx, -6
        je demo_LBB10_26
        mov r8d, esi
        shr r8d, cl
        and r8b, 63
        or r8b, -128
        mov eax, dword[rdi]
        add ecx, -6
        jmp demo_LBB10_24
demo_LBB10_26:
        mov eax, dword[rdi]
        mov byte[rax + rdx], 0
        push 1
        pop rax
demo_LBB10_27:
        pop rbp
        ret
demo_L_str:
        db 85,115,97,103,101,58,32,117,110,105,109,103,32,105,109,97,103,101,32,91,111,117,116,112,117,116,47,102,111,108,100,101,114,93,32,91,45,101,93,10,45,101,58,32,69,120,105,116,32,111,110,32,115,117,99,99,101,115,115,10,0
demo_L_str_1:
        db 70,105,108,101,58,32,0
demo_L_str_2:
        db 10,0
demo_L_str_3:
        db 10,68,79,78,69,33,10,0
demo_L_str_4:
        db 69,114,114,111,114,32,105,110,32,70,97,116,49,50,58,32,0
demo_L_str_5:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,109,97,103,101,0
demo_L_str_6:
        db 73,110,118,97,108,105,100,32,105,109,97,103,101,32,115,105,122,101,0
demo_L_str_7:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,0
demo_L_str_8:
        db 83,104,111,114,116,32,105,109,97,103,101,32,114,101,97,100,0
demo_L_str_9:
        db 73,110,118,97,108,105,100,32,98,111,111,116,32,115,101,99,116,111,114,0
demo_L_str_10:
        db 73,110,118,97,108,105,100,32,100,97,116,97,32,114,101,103,105,111,110,0
demo_L_str_11:
        db 73,110,118,97,108,105,100,32,70,65,84,49,50,32,103,101,111,109,101,116,114,121,0
demo_L_str_12:
        db 66,121,116,101,115,32,112,101,114,32,115,101,99,116,111,114,58,32,0
demo_L_str_13:
        db 83,101,99,116,111,114,115,32,112,101,114,32,99,108,117,115,116,101,114,58,32,0
demo_L_str_14:
        db 82,101,115,101,114,118,101,100,32,115,101,99,116,111,114,32,99,111,117,110,116,58,32,0
demo_L_str_15:
        db 78,117,109,98,101,114,32,111,102,32,70,65,84,115,58,32,0
demo_L_str_16:
        db 77,97,120,32,114,111,111,116,32,101,110,116,114,105,101,115,58,32,0
demo_L_str_17:
        db 84,111,116,97,108,32,115,101,99,116,111,114,115,58,32,0
demo_L_str_18:
        db 83,101,99,116,111,114,115,32,112,101,114,32,70,65,84,58,32,0
demo_L_str_19:
        db 70,105,114,115,116,32,70,65,84,58,32,0
demo_L_str_20:
        db 82,111,111,116,32,100,105,114,101,99,116,111,114,121,58,32,0
demo_L_str_21:
        db 68,97,116,97,32,114,101,103,105,111,110,58,32,0
demo_L_str_22:
        db 47,116,109,112,48,47,49,47,0
demo_L_str_23:
        db 79,117,116,112,117,116,32,112,97,116,104,32,116,111,111,32,108,111,110,103,0
demo_L_str_24:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,116,101,109,112,111,114,97,114,121,32,100,105,115,107,0
demo_L_str_25:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,100,105,114,101,99,116,111,114,121,0
demo_L_str_26:
        db 68,105,114,101,99,116,111,114,121,32,100,101,112,116,104,32,101,120,99,101,101,100,101,100,0
demo_L_str_27:
        db 73,110,118,97,108,105,100,32,111,114,32,115,104,97,114,101,100,32,99,108,117,115,116,101,114,0
demo_L_str_28:
        db 73,110,118,97,108,105,100,32,108,111,110,103,32,110,97,109,101,0
demo_L_str_29:
        db 73,110,118,97,108,105,100,32,110,97,109,101,32,115,101,113,117,101,110,99,101,0
demo_L_str_30:
        db 73,110,118,97,108,105,100,32,110,97,109,101,32,99,104,101,99,107,115,117,109,0
demo_L_str_31:
        db 73,110,118,97,108,105,100,32,85,84,70,45,49,54,0
        align 16
cp866:
        dw 1040
        dw 1041
        dw 1042
        dw 1043
        dw 1044
        dw 1045
        dw 1046
        dw 1047
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1060
        dw 1061
        dw 1062
        dw 1063
        dw 1064
        dw 1065
        dw 1066
        dw 1067
        dw 1068
        dw 1069
        dw 1070
        dw 1071
        dw 1072
        dw 1073
        dw 1074
        dw 1075
        dw 1076
        dw 1077
        dw 1078
        dw 1079
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 9617
        dw 9618
        dw 9619
        dw 9474
        dw 9508
        dw 9569
        dw 9570
        dw 9558
        dw 9557
        dw 9571
        dw 9553
        dw 9559
        dw 9565
        dw 9564
        dw 9563
        dw 9488
        dw 9492
        dw 9524
        dw 9516
        dw 9500
        dw 9472
        dw 9532
        dw 9566
        dw 9567
        dw 9562
        dw 9556
        dw 9577
        dw 9574
        dw 9568
        dw 9552
        dw 9580
        dw 9575
        dw 9576
        dw 9572
        dw 9573
        dw 9561
        dw 9560
        dw 9554
        dw 9555
        dw 9579
        dw 9578
        dw 9496
        dw 9484
        dw 9608
        dw 9604
        dw 9612
        dw 9616
        dw 9600
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1092
        dw 1093
        dw 1094
        dw 1095
        dw 1096
        dw 1097
        dw 1098
        dw 1099
        dw 1100
        dw 1101
        dw 1102
        dw 1103
        dw 1025
        dw 1105
        dw 1028
        dw 1108
        dw 1031
        dw 1111
        dw 1038
        dw 1118
        dw 176
        dw 8729
        dw 183
        dw 8730
        dw 8470
        dw 164
        dw 9632
        dw 160
demo_L_str_32:
        db 73,110,118,97,108,105,100,32,112,97,116,104,32,99,111,109,112,111,110,101,110,116,0
demo_L_str_33:
        db 73,110,118,97,108,105,100,32,102,105,108,101,110,97,109,101,0
demo_L_str_34:
        db 69,120,116,114,97,99,116,105,110,103,32,0
demo_L_str_35:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,102,105,108,101,0
demo_L_str_36:
        db 85,110,101,120,112,101,99,116,101,100,32,99,108,117,115,116,101,114,32,111,110,32,101,109,112,116,121,32,102,105,108,101,0
demo_L_str_37:
        db 87,114,105,116,101,32,102,97,105,108,101,100,0
demo_L_str_38:
        db 69,120,99,101,115,115,32,102,105,108,101,32,99,108,117,115,116,101,114,115,0
demo_L_str_39:
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,102,105,108,101,0
align 16
demo_initial:
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 8
input:
        rb 8
        align 4
writing:
        rb 4
        align 16
seen:
        rb 4086
        align 8
error:
        rb 8
        align 16
path:
        rb 4096
        align 16
args:
        rb 4096
        align 8
destination:
        rb 8
        align 4
disk_size:
        rb 4
        align 8
disk:
        rb 8
        align 4
root_entries:
        rb 4
        align 4
clusters:
        rb 4
        align 8
fat:
        rb 8
        align 4
root_offset:
        rb 4
        align 8
data:
        rb 8
        align 4
cluster_bytes:
        rb 4
align 16
demo_rw:
        rb demo_initial_end - demo_initial
assert $ <= 0x1007fc000
end virtual
