; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        xor r14d, r14d
        mov r13d, 0
        test rdi, rdi
        je v2_LBB0_24
        push -1
        pop r13
        xor eax, eax
        lea rcx, [arguments]
        lea rdx, [paths]
        xor esi, esi
v2_LBB0_2:
        mov r9b, byte[rdi]
        test r9b, r9b
        je v2_LBB0_23
        lea r8, [rcx + rsi]
v2_LBB0_4:
        cmp r9b, 9
        je v2_LBB0_6
        movzx r10d, r9b
        cmp r10d, 32
        jne v2_LBB0_7
v2_LBB0_6:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp v2_LBB0_4
v2_LBB0_7:
        test r10d, r10d
        je v2_LBB0_23
        xor r11d, r11d
        mov r10, rsi
v2_LBB0_9:
        test r9b, r9b
        je v2_LBB0_20
        test r11d, r11d
        je v2_LBB0_12
        cmp r9b, 34
        jne v2_LBB0_15
        jmp v2_LBB0_18
v2_LBB0_12:
        cmp r9b, 34
        je v2_LBB0_18
        movzx ebx, r9b
        cmp ebx, 9
        je v2_LBB0_20
        cmp ebx, 32
        je v2_LBB0_20
v2_LBB0_15:
        cmp r9b, 32
        jb v2_LBB0_24
        cmp r10, 4094
        jg v2_LBB0_24
        mov byte[r10 + rcx], r9b
        inc r10
        jmp v2_LBB0_19
v2_LBB0_18:
        xor r11d, 1
v2_LBB0_19:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp v2_LBB0_9
v2_LBB0_20:
        test r11d, r11d
        jne v2_LBB0_24
        cmp r10, rsi
        je v2_LBB0_24
        mov byte[r10 + rcx], 0
        inc r10
        mov qword[rdx + 8*rax], r8
        inc rax
        mov rsi, r10
        jmp v2_LBB0_2
v2_LBB0_23:
        mov r13d, eax
v2_LBB0_24:
        test r13d, r13d
        mov eax, 0
        mov qword[rbp - 72], rax
        cmovle r13d, r14d
        shl r13, 3
        lea r14, [paths]
        xor r15d, r15d
        mov qword[rbp - 64], 0
        xor r12d, r12d
        mov dword[rbp - 52], 0
        mov dword[rbp - 92], 0
        mov qword[rbp - 48], r13
v2_LBB0_25:
        cmp r13, r15
        je v2_LBB0_42
        mov rbx, qword[r15 + r14]
        mov rdi, rbx
        lea rsi, [v2_L_str]
        call same
        test eax, eax
        je v2_LBB0_28
        mov rbx, r12
        push 1
        pop rax
        mov dword[rbp - 92], eax
        jmp v2_LBB0_37
v2_LBB0_28:
        mov rdi, rbx
        lea rsi, [v2_L_str_1]
        call same
        test eax, eax
        je v2_LBB0_30
        push 1
        pop rax
        mov qword[rbp - 72], rax
        mov rbx, r12
        jmp v2_LBB0_37
v2_LBB0_30:
        mov r13, r14
        mov rdi, rbx
        lea rsi, [v2_L_str_2]
        call same
        mov r14d, dword[rbp - 52]
        cmp r14d, 2
        setne cl
        test al, cl
        je v2_LBB0_32
        mov rbx, r12
        push 1
        jmp v2_LBB0_34
v2_LBB0_32:
        mov rdi, rbx
        lea rsi, [v2_L_str_3]
        call same
        cmp r14d, 1
        setne cl
        test al, cl
        je v2_LBB0_38
        mov rbx, r12
        push 2
v2_LBB0_34:
        pop rax
        mov dword[rbp - 52], eax
        mov r14, r13
v2_LBB0_36:
        mov r13, qword[rbp - 48]
v2_LBB0_37:
        add r15, 8
        mov r12, rbx
        jmp v2_LBB0_25
v2_LBB0_38:
        cmp byte[rbx], 45
        je v2_LBB0_65
        mov r14, r13
        cmp qword[rbp - 64], 0
        je v2_LBB0_41
        test r12, r12
        mov r13, qword[rbp - 48]
        je v2_LBB0_37
        jmp v2_LBB0_65
v2_LBB0_41:
        mov qword[rbp - 64], rbx
        mov rbx, r12
        jmp v2_LBB0_36
v2_LBB0_42:
        cmp qword[rbp - 64], 0
        je v2_LBB0_65
        lea rdx, [v2_L_str_4]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js v2_LBB0_66
        mov r15, rax
        mov qword[rbp - 80], r12
        lea rcx, [v2_L_str_10]
        push 10
        pop r12
        push 29
        pop rbx
        mov rdi, r12
        mov rsi, rbx
        mov rdx, rax
        xor r8d, r8d
        call native_call
        mov r14, rax
        lea rcx, [v2_L_str_11]
        mov rdi, r12
        mov rsi, rbx
        mov rdx, r15
        xor r8d, r8d
        call native_call
        lea rcx, [v2_L_str_12]
        mov rdi, r12
        mov r12, rax
        mov rsi, rbx
        mov rdx, r15
        xor r8d, r8d
        call native_call
        mov r13, rax
        test r14, r14
        setle al
        test r12, r12
        setle cl
        or cl, al
        test r13, r13
        setle al
        or al, cl
        jne v2_LBB0_103
        lea rdi, [v2_L_str_13]
        call r14
        test eax, eax
        je v2_LBB0_103
        lea rdi, [v2_L_str_14]
        call r12
        mov rbx, rax
        lea rdi, [v2_L_str_15]
        call r12
        mov r14, rax
        lea rdi, [v2_L_str_16]
        call r12
        mov qword[rbp - 160], rbx
        test rbx, rbx
        setne dl
        mov qword[rbp - 184], r14
        test r14, r14
        setne cl
        and cl, dl
        mov qword[rbp - 128], rax
        test rax, rax
        setne al
        and al, cl
        cmp al, 1
        jne v2_LBB0_102
        push 4
        pop rdi
        mov rsi, qword[rbp - 64]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js v2_LBB0_102
        mov r12, rax
        mov qword[rbp - 48], 0
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        cmp rax, 1073741823
        ja v2_LBB0_51
        mov qword[rbp - 48], 0
        push 7
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne v2_LBB0_51
        mov rax, qword[rbp - 72]
        inc eax
        imul rax, rbx
        test rbx, rbx
        push 1
        pop rdx
        cmovne rdx, rax
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 48], rax
v2_LBB0_51:
        mov qword[rbp - 64], rbx
        xor ecx, ecx
        push 5
        pop r14
        mov rdx, qword[rbp - 48]
v2_LBB0_52:
        mov rbx, rcx
        test rdx, rdx
        jle v2_LBB0_55
        mov rcx, qword[rbp - 64]
        sub rcx, rbx
        jle v2_LBB0_55
        add rdx, rbx
        mov rdi, r14
        mov rsi, r12
        xor r8d, r8d
        call native_call
        mov rdx, qword[rbp - 48]
        lea rcx, [rax + rbx]
        test rax, rax
        jg v2_LBB0_52
v2_LBB0_55:
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r9, qword[rbp - 48]
        test r9, r9
        jle v2_LBB0_102
        cmp qword[rbp - 64], rbx
        jne v2_LBB0_102
        xor eax, eax
        mov r8, qword[rbp - 72]
        test r8d, r8d
        mov r10, qword[rbp - 64]
        mov rbx, r10
        cmove rbx, rax
        add rbx, r9
        push 1
        pop rcx
v2_LBB0_58:
        mov eax, eax
        cmp r10, rax
        jle v2_LBB0_67
        movzx edx, byte[r9 + rax]
        cmp edx, 13
        je v2_LBB0_61
        cmp edx, 10
        jne v2_LBB0_62
v2_LBB0_61:
        inc ecx
v2_LBB0_62:
        test r8d, r8d
        je v2_LBB0_64
        lea esi, [rdx - 65]
        lea edi, [rdx + 32]
        cmp sil, 26
        movzx edx, dl
        movzx esi, dil
        cmovae esi, edx
        mov byte[rbx + rax], sil
v2_LBB0_64:
        inc eax
        jmp v2_LBB0_58
v2_LBB0_65:
        call usage
        jmp v2_LBB0_105
v2_LBB0_66:
        lea rdi, [v2_L_str_5]
        jmp v2_LBB0_104
v2_LBB0_67:
        mov eax, ecx
        imul rdx, rax, 12
        mov qword[rbp - 72], 0
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r8, qword[rbp - 48]
        mov qword[rbp - 88], rax
        test rax, rax
        jle v2_LBB0_102
        mov qword[rbp - 112], r13
        mov qword[rbp - 120], r15
        lea r13, [rbp - 104]
        and qword[r13], 0
        xor edx, edx
        mov rcx, qword[rbp - 64]
        mov qword[rbp - 168], rbx
v2_LBB0_69:
        mov r12d, edx
        mov eax, dword[rbp - 72]
        mov qword[rbp - 136], rax
        cmp rcx, r12
        mov rax, qword[rbp - 80]
        jle v2_LBB0_82
        xor r14d, r14d
        mov r15d, edx
v2_LBB0_71:
        mov r15d, r15d
        cmp rcx, r15
        jle v2_LBB0_75
        movzx eax, byte[r8 + r15]
        cmp eax, 10
        je v2_LBB0_75
        cmp eax, 13
        je v2_LBB0_75
        inc r15d
        inc r14d
        jmp v2_LBB0_71
v2_LBB0_75:
        mov qword[rbp - 176], rdx
        add r12, rbx
        mov rdi, r13
        mov rsi, r12
        mov edx, r14d
        call qword[rbp - 184]
        test rax, rax
        je v2_LBB0_77
        mov rbx, rax
        mov r8, qword[rbp - 48]
        jmp v2_LBB0_79
v2_LBB0_77:
        imul rax, qword[rbp - 136], 12
        mov rcx, qword[rbp - 88]
        lea rbx, [rcx + rax]
        mov rdx, qword[rbp - 176]
        mov dword[rcx + rax], edx
        mov dword[rcx + rax + 4], r14d
        and dword[rcx + rax + 8], 0
        mov rdi, r13
        mov rsi, r12
        mov rdx, rbx
        mov ecx, r14d
        call qword[rbp - 160]
        test rax, rax
        mov r8, qword[rbp - 48]
        je v2_LBB0_101
        mov rax, qword[rbp - 72]
        inc eax
        mov qword[rbp - 72], rax
        lea r13, [rbp - 104]
v2_LBB0_79:
        inc dword[rbx + 8]
        lea edx, [r15 + 1]
        mov rcx, qword[rbp - 64]
        cmp rcx, rdx
        mov rbx, qword[rbp - 168]
        jle v2_LBB0_69
        cmp byte[r8 + r15], 13
        jne v2_LBB0_69
        add r15d, 2
        cmp byte[r8 + rdx], 10
        cmove edx, r15d
        jmp v2_LBB0_69
v2_LBB0_82:
        test rax, rax
        je v2_LBB0_84
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, qword[rbp - 80]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r8, qword[rbp - 48]
        test rax, rax
        js v2_LBB0_101
v2_LBB0_84:
        xor ebx, ebx
        cmp qword[rbp - 80], 0
        setne bl
        xor r14d, r14d
        mov eax, dword[rbp - 52]
        mov r15d, eax
        xor r15d, 2
        push 10
        pop r12
v2_LBB0_85:
        cmp r14, qword[rbp - 136]
        je v2_LBB0_96
        cmp eax, 1
        sete dl
        imul r13, r14, 12
        mov rax, qword[rbp - 88]
        mov ecx, dword[rax + r13 + 8]
        cmp ecx, 2
        setae sil
        mov eax, ecx
        xor eax, 1
        or eax, r15d
        sete al
        test dl, sil
        jne v2_LBB0_94
        test al, al
        jne v2_LBB0_94
        cmp dword[rbp - 92], 0
        je v2_LBB0_92
        mov byte[rbp - 137], 32
        push -1
        pop rax
        mov r8d, eax
v2_LBB0_90:
        mov eax, ecx
        xor edx, edx
        div r12d
        or dl, 48
        lea esi, [r8 + 10]
        mov byte[rbp + rsi - 147], dl
        dec r8d
        cmp ecx, 9
        mov ecx, eax
        ja v2_LBB0_90
        add rsi, rbp
        add rsi, -147
        neg r8d
        mov edi, ebx
        mov edx, r8d
        call write_bytes
        test eax, eax
        mov r8, qword[rbp - 48]
        je v2_LBB0_95
v2_LBB0_92:
        add r13, qword[rbp - 88]
        mov esi, dword[r13]
        mov edx, dword[r13 + 4]
        add rsi, r8
        mov edi, ebx
        call write_bytes
        test eax, eax
        je v2_LBB0_95
        mov edi, ebx
        lea rsi, [v2_L_str_8]
        push 1
        pop rdx
        call write_bytes
        mov r8, qword[rbp - 48]
        test eax, eax
        je v2_LBB0_95
v2_LBB0_94:
        inc r14
        mov eax, dword[rbp - 52]
        jmp v2_LBB0_85
v2_LBB0_95:
        cmp qword[rbp - 80], 0
        je v2_LBB0_101
        jmp v2_LBB0_100
v2_LBB0_96:
        cmp qword[rbp - 80], 0
        je v2_LBB0_98
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js v2_LBB0_100
v2_LBB0_98:
        lea rdi, [rbp - 104]
        call qword[rbp - 128]
        xor ebx, ebx
        push 10
        pop r14
        push 49
        pop rsi
        mov rdi, r14
        mov rdx, qword[rbp - 88]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call qword[rbp - 112]
        push 25
        pop rsi
        mov rdi, r14
        mov rdx, qword[rbp - 120]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, qword[rbp - 80]
        test r14, r14
        je v2_LBB0_106
        lea rdi, [v2_L_str_7]
        call print
        mov rdi, r14
        call print
        lea rdi, [v2_L_str_8]
        call print
        jmp v2_LBB0_106
v2_LBB0_100:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
v2_LBB0_101:
        lea rdi, [rbp - 104]
        call qword[rbp - 128]
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, qword[rbp - 88]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, qword[rbp - 120]
        mov r13, qword[rbp - 112]
v2_LBB0_102:
        call r13
v2_LBB0_103:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [v2_L_str_6]
v2_LBB0_104:
        call print
v2_LBB0_105:
        push 1
        pop rbx
v2_LBB0_106:
        mov eax, ebx
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
v2_LBB1_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je v2_LBB1_4
        cmp cl, dl
        jne v2_LBB1_4
        inc rax
        jmp v2_LBB1_1
v2_LBB1_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
usage:
        push rbp
        mov rbp, rsp
        lea rdi, [v2_L_str_9]
        pop rbp
        jmp print
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor eax, eax
v2_LBB3_1:
        mov r14d, eax
        inc eax
        cmp byte[rbx + r14], 0
        jne v2_LBB3_1
        jmp v2_LBB3_2
v2_LBB3_3:
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jle v2_LBB3_4
v2_LBB3_2:
        test r14, r14
        jne v2_LBB3_3
v2_LBB3_4:
        pop rbx
        pop r14
        pop rbp
        ret
write_bytes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15d, edi
v2_LBB4_1:
        test ebx, ebx
        je v2_LBB4_2
        mov eax, 32768
        cmp ebx, eax
        mov r12d, 32768
        cmovb r12d, ebx
        test r15d, r15d
        je v2_LBB4_6
        xor r13d, r13d
        push 11
        pop rdi
        push 7
        pop rsi
        mov rdx, r14
        mov rcx, r12
        xor r8d, r8d
        call native_call
        test rax, rax
        js v2_LBB4_8
        jmp v2_LBB4_5
v2_LBB4_6:
        mov rdi, r14
        mov rsi, r12
        call console_out
        mov r12, rax
        test rax, rax
        jle v2_LBB4_7
v2_LBB4_5:
        add r14, r12
        sub ebx, r12d
        jmp v2_LBB4_1
v2_LBB4_2:
        push 1
        pop rax
        mov r13d, eax
        jmp v2_LBB4_8
v2_LBB4_7:
        xor r13d, r13d
v2_LBB4_8:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
v2_L_str:
        db 45,99,0
v2_L_str_1:
        db 45,105,0
v2_L_str_2:
        db 45,117,0
v2_L_str_3:
        db 45,100,0
v2_L_str_4:
        db 47,76,73,66,47,76,73,66,82,65,82,89,46,75,54,52,0
v2_L_str_5:
        db 67,97,110,110,111,116,32,108,111,97,100,32,76,73,66,82,65,82,89,46,75,54,52,10,0
v2_L_str_6:
        db 67,97,110,110,111,116,32,112,114,111,99,101,115,115,32,102,105,108,101,10,0
v2_L_str_7:
        db 83,97,118,101,100,32,0
v2_L_str_8:
        db 10,0
v2_L_str_9:
        db 117,110,105,113,32,91,45,99,93,32,91,45,100,124,45,117,93,32,91,45,105,93,32,73,78,80,85,84,32,91,79,85,84,80,85,84,93,10,68,105,115,116,105,110,99,116,32,108,105,110,101,115,32,105,110,32,102,105,114,115,116,45,115,101,101,110,32,111,114,100,101,114,46,32,45,99,32,99,111,117,110,116,115,32,111,99,99,117,114,114,101,110,99,101,115,46,10,45,100,32,114,101,112,101,97,116,101,100,32,111,110,108,121,44,32,45,117,32,117,110,105,113,117,101,32,111,110,108,121,44,32,45,105,32,105,103,110,111,114,101,32,65,83,67,73,73,32,99,97,115,101,46,10,0
v2_L_str_10:
        db 108,105,98,114,97,114,121,46,108,111,97,100,0
v2_L_str_11:
        db 108,105,98,114,97,114,121,46,103,101,116,0
v2_L_str_12:
        db 108,105,98,114,97,114,121,46,99,108,111,115,101,95,97,108,108,0
v2_L_str_13:
        db 97,114,114,97,121,0
v2_L_str_14:
        db 97,114,114,97,121,46,107,101,121,95,98,105,110,97,114,121,95,115,101,116,0
v2_L_str_15:
        db 97,114,114,97,121,46,107,101,121,95,98,105,110,97,114,121,95,103,101,116,0
v2_L_str_16:
        db 97,114,114,97,121,46,97,114,114,97,121,95,102,114,101,101,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 16
arguments:
        rb 4096
end virtual
