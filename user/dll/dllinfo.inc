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
        mov qword[rbp - 88], 0
        mov eax, 0
        test rdi, rdi
        je dllinfo_LBB0_23
        xor ecx, ecx
        lea rdx, [arguments]
        push -1
        pop rax
        lea rsi, [paths]
        xor r8d, r8d
dllinfo_LBB0_2:
        mov r10b, byte[rdi]
        test r10b, r10b
        je dllinfo_LBB0_22
        lea r9, [rdx + r8]
        jmp dllinfo_LBB0_4
dllinfo_LBB0_91:
        mov r10b, byte[rdi + 1]
        inc rdi
dllinfo_LBB0_4:
        cmp r10b, 9
        je dllinfo_LBB0_91
        movzx r11d, r10b
        cmp r11d, 32
        je dllinfo_LBB0_91
        test r11d, r11d
        je dllinfo_LBB0_22
        xor ebx, ebx
        mov r11, r8
dllinfo_LBB0_8:
        test r10b, r10b
        je dllinfo_LBB0_19
        test ebx, ebx
        je dllinfo_LBB0_10
        cmp r10b, 34
        jne dllinfo_LBB0_13
        jmp dllinfo_LBB0_17
dllinfo_LBB0_10:
        cmp r10b, 34
        je dllinfo_LBB0_17
        movzx r14d, r10b
        cmp r14d, 9
        je dllinfo_LBB0_19
        cmp r14d, 32
        je dllinfo_LBB0_19
dllinfo_LBB0_13:
        cmp r10b, 32
        jb dllinfo_LBB0_23
        cmp r11, 4094
        jg dllinfo_LBB0_23
        mov byte[r11 + rdx], r10b
        inc r11
        jmp dllinfo_LBB0_18
dllinfo_LBB0_17:
        xor ebx, 1
dllinfo_LBB0_18:
        mov r10b, byte[rdi + 1]
        inc rdi
        jmp dllinfo_LBB0_8
dllinfo_LBB0_19:
        test ebx, ebx
        jne dllinfo_LBB0_23
        cmp r11, r8
        je dllinfo_LBB0_23
        mov byte[r11 + rdx], 0
        inc r11
        mov qword[rsi + 8*rcx], r9
        inc rcx
        mov r8, r11
        jmp dllinfo_LBB0_2
dllinfo_LBB0_22:
        mov eax, ecx
dllinfo_LBB0_23:
        movsxd rcx, eax
        push 2
        pop rax
        sub eax, ecx
        mov qword[rbp - 96], rax
        mov qword[rbp - 48], 0
        mov qword[rbp - 64], 0
        xor edx, edx
        mov qword[rbp - 72], rcx
dllinfo_LBB0_24:
        cmp edx, ecx
        setge al
        jge dllinfo_LBB0_37
        cmp qword[rbp - 48], 16
        je dllinfo_LBB0_37
        mov qword[rbp - 80], rdx
        movsxd rbx, edx
        lea rax, [paths]
        mov r15, qword[rax + 8*rbx]
        mov rdi, r15
        call same
        test eax, eax
        jne dllinfo_LBB0_38
        cmp byte[r15], 45
        je dllinfo_LBB0_38
        mov rsi, qword[rbp - 48]
        imul rax, rsi, 24
        lea rdx, [modules]
        mov qword[rax + rdx + 8], r15
        mov r8, qword[rbp - 64]
        mov ecx, r8d
        mov qword[rbp - 104], rcx
        shl rcx, 4
        lea rdi, [entries]
        add rcx, rdi
        inc rsi
        mov qword[rbp - 48], rsi
        mov qword[rax + rdx], rcx
        lea rax, [paths]
        lea r14, [rax + 8*rbx]
        add r14, 8
        inc rbx
        mov rax, qword[rbp - 88]
        lea r12d, [r8 + rax]
        xor r13d, r13d
dllinfo_LBB0_29:
        lea rax, [rbx + r13]
        mov rcx, qword[rbp - 72]
        cmp rax, rcx
        jge dllinfo_LBB0_35
        mov r15, qword[r14 + 8*r13]
        mov rdi, r15
        call same
        test eax, eax
        jne dllinfo_LBB0_33
        lea eax, [r12 + r13]
        cmp eax, 255
        ja dllinfo_LBB0_38
        mov rax, qword[rbp - 104]
        add rax, r13
        mov eax, eax
        shl rax, 4
        lea rcx, [entries]
        mov qword[rax + rcx], r15
        inc r13
        jmp dllinfo_LBB0_29
dllinfo_LBB0_35:
        mov rdx, qword[rbp - 80]
        add edx, r13d
        inc edx
        jmp dllinfo_LBB0_36
dllinfo_LBB0_33:
        mov rax, qword[rbp - 96]
        mov rcx, qword[rbp - 80]
        add eax, ecx
        mov ecx, r13d
        add ecx, eax
        je dllinfo_LBB0_38
        mov eax, dword[rbp - 80]
        lea rdx, [rax + r13]
        add rdx, 2
        mov rcx, qword[rbp - 72]
dllinfo_LBB0_36:
        mov rax, qword[rbp - 64]
        add eax, r13d
        inc eax
        mov qword[rbp - 64], rax
        mov rax, qword[rbp - 88]
        dec eax
        mov qword[rbp - 88], rax
        jmp dllinfo_LBB0_24
dllinfo_LBB0_37:
        cmp dword[rbp - 48], 0
        setne cl
        test al, cl
        je dllinfo_LBB0_38
        lea rdx, [dllinfo_L_str]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dllinfo_LBB0_41
        mov r14, rax
        lea rcx, [dllinfo_L_str_4]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call native_call
        push 1
        pop rbx
        test rax, rax
        jle dllinfo_LBB0_89
        mov r12, rax
        lea rcx, [dllinfo_L_str_5]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dllinfo_LBB0_89
        mov r13, rax
        lea rcx, [dllinfo_L_str_6]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dllinfo_LBB0_89
        mov qword[rbp - 88], rax
        lea rcx, [dllinfo_L_str_7]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dllinfo_LBB0_89
        mov r15, rax
        lea rcx, [dllinfo_L_str_8]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dllinfo_LBB0_89
        mov qword[rbp - 120], rax
        cmp dword[rbp - 48], 1
        sete al
        cmp qword[entries], 0
        sete cl
        and cl, al
        mov byte[rbp - 80], cl
        cmp cl, 1
        jne dllinfo_LBB0_50
        mov rdi, qword[modules+8]
        call r12
        mov qword[modules+16], rax
        test rax, rax
        lea r15, [modules]
        jne dllinfo_LBB0_58
        mov eax, 256
        jmp dllinfo_LBB0_51
dllinfo_LBB0_38:
        lea rdi, [dllinfo_L_str_3]
dllinfo_LBB0_39:
        call print
        push 1
        pop rbx
dllinfo_LBB0_90:
        mov eax, ebx
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
dllinfo_LBB0_41:
        lea rdi, [dllinfo_L_str_1]
        jmp dllinfo_LBB0_39
dllinfo_LBB0_50:
        lea rdi, [modules]
        call r15
        test eax, eax
        lea r15, [modules]
        je dllinfo_LBB0_58
dllinfo_LBB0_51:
        mov ecx, dword[rbp - 48]
        xor edx, edx
dllinfo_LBB0_52:
        cmp rdx, rcx
        je dllinfo_LBB0_88
        imul rsi, rdx, 24
        cmp qword[rsi + r15 + 16], 0
        jne dllinfo_LBB0_89
        add rsi, r15
        mov rsi, qword[rsi]
dllinfo_LBB0_55:
        cmp qword[rsi], 0
        je dllinfo_LBB0_57
        cmp qword[rsi + 8], 0
        lea rsi, [rsi + 16]
        je dllinfo_LBB0_55
        jmp dllinfo_LBB0_89
dllinfo_LBB0_57:
        inc rdx
        jmp dllinfo_LBB0_52
dllinfo_LBB0_58:
        mov qword[rbp - 104], r13
        mov r12d, dword[rbp - 48]
        lea rdi, [dllinfo_L_str_11]
        xor eax, eax
        mov qword[rbp - 96], r14
        mov qword[rbp - 112], r12
dllinfo_LBB0_59:
        cmp rax, r12
        je dllinfo_LBB0_60
        mov qword[rbp - 64], rax
        imul rbx, rax, 24
        mov r13, qword[rbx + r15 + 16]
        call print
        mov rdi, qword[rbx + r15 + 8]
        call print
        lea r12, [dllinfo_L_str_12]
        mov rdi, r12
        call print
        mov rbx, qword[rbx + r15]
        mov rsi, qword[rbx]
        test rsi, rsi
        mov qword[rbp - 72], r13
        je dllinfo_LBB0_66
dllinfo_LBB0_62:
        add rbx, 16
        test rsi, rsi
        je dllinfo_LBB0_75
        mov r14, qword[rbx - 8]
        test r14, r14
        mov rax, qword[rbp - 104]
        je dllinfo_LBB0_77
        mov rdi, qword[rbp - 72]
        call rax
        cmp r14, rax
        jne dllinfo_LBB0_77
        lea rdi, [dllinfo_L_str_13]
        call print
        mov rdi, qword[rbx - 16]
        call print
        mov rdi, r12
        call print
        mov rsi, qword[rbx]
        jmp dllinfo_LBB0_62
dllinfo_LBB0_66:
        mov r14b, 48
        xor esi, esi
        mov r12b, 10
dllinfo_LBB0_67:
        movzx eax, sil
        div r12b
        cmp rsi, 256
        je dllinfo_LBB0_75
        mov byte[rbp - 48], al
        mov rbx, r15
        mov rdi, r13
        mov r15, rsi
        lea rdx, [rbp - 192]
        call export_name
        cmp rax, -3
        je dllinfo_LBB0_74
        mov r12, rax
        push 10
        pop rdi
        push 24
        pop rsi
        mov rdx, r13
        mov rbx, r15
        mov rcx, r15
        xor r8d, r8d
        call native_call
        test r12, r12
        js dllinfo_LBB0_76
        mov r13, rax
        test rax, rax
        jle dllinfo_LBB0_76
        lea r15, [dllinfo_L_str_14]
        test r12, r12
        je dllinfo_LBB0_73
        mov rdi, qword[rbp - 72]
        lea r15, [rbp - 192]
        mov rsi, r15
        call qword[rbp - 104]
        cmp rax, r13
        jne dllinfo_LBB0_76
dllinfo_LBB0_73:
        movzx eax, byte[rbp - 48]
        imul eax, eax, 10
        mov edx, r14d
        sub dl, al
        mov byte[rbp - 54], 35
        movzx ecx, bl
        mov eax, ecx
        mov sil, 100
        div sil
        or al, 48
        mov byte[rbp - 53], al
        mov eax, ecx
        mov r12b, 10
        div r12b
        movzx eax, al
        div r12b
        movzx eax, ah
        or al, 48
        mov byte[rbp - 52], al
        mov byte[rbp - 51], dl
        mov word[rbp - 50], 32
        lea rdi, [rbp - 54]
        call print
        mov rdi, r15
        call print
        lea rdi, [dllinfo_L_str_12]
        call print
        mov rsi, rbx
        inc rsi
        inc r14b
        lea r15, [modules]
        mov r13, qword[rbp - 72]
        jmp dllinfo_LBB0_67
dllinfo_LBB0_74:
        mov r15, rbx
dllinfo_LBB0_75:
        mov rax, qword[rbp - 64]
        inc rax
        push 1
        pop rbx
        mov r14, qword[rbp - 96]
        mov r12, qword[rbp - 112]
        lea rdi, [dllinfo_L_str_11]
        jmp dllinfo_LBB0_59
dllinfo_LBB0_76:
        lea r15, [modules]
dllinfo_LBB0_77:
        lea rdi, [dllinfo_L_str_15]
        call print
        push 1
        pop r13
        push 1
        pop rbx
        mov r14, qword[rbp - 96]
        mov r12, qword[rbp - 112]
        mov rax, qword[rbp - 64]
dllinfo_LBB0_78:
        cmp byte[rbp - 80], 0
        je dllinfo_LBB0_80
        cmp rax, r12
        setne bl
        mov rdi, qword[modules+16]
        call qword[rbp - 88]
        test rax, rax
        sets al
        or al, bl
        movzx ebx, al
dllinfo_LBB0_89:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp dllinfo_LBB0_90
dllinfo_LBB0_80:
        mov rdi, r15
        call qword[rbp - 120]
        xor eax, eax
dllinfo_LBB0_81:
        cmp rax, r12
        je dllinfo_LBB0_82
        imul rcx, rax, 24
        cmp qword[rcx + r15 + 16], 0
        jne dllinfo_LBB0_89
        add rcx, r15
        mov rcx, qword[rcx]
dllinfo_LBB0_85:
        cmp qword[rcx], 0
        je dllinfo_LBB0_87
        cmp qword[rcx + 8], 0
        lea rcx, [rcx + 16]
        je dllinfo_LBB0_85
        jmp dllinfo_LBB0_89
dllinfo_LBB0_87:
        inc rax
        jmp dllinfo_LBB0_81
dllinfo_LBB0_88:
        cmp eax, 257
        lea rax, [dllinfo_L_str_9]
        lea rdi, [dllinfo_L_str_10]
        cmove rdi, rax
        call print
        jmp dllinfo_LBB0_89
dllinfo_LBB0_60:
        xor r13d, r13d
        jmp dllinfo_LBB0_78
dllinfo_LBB0_82:
        mov ebx, r13d
        jmp dllinfo_LBB0_89
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor eax, eax
dllinfo_LBB1_1:
        mov r14d, eax
        inc eax
        cmp byte[rbx + r14], 0
        jne dllinfo_LBB1_1
        jmp dllinfo_LBB1_2
dllinfo_LBB1_3:
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jle dllinfo_LBB1_4
dllinfo_LBB1_2:
        test r14, r14
        jne dllinfo_LBB1_3
dllinfo_LBB1_4:
        pop rbx
        pop r14
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [dllinfo_L_str_2]
dllinfo_LBB2_1:
        mov dl, byte[rdi + rax]
        mov sil, byte[rax + rcx]
        test dl, dl
        je dllinfo_LBB2_4
        cmp dl, sil
        jne dllinfo_LBB2_4
        inc rax
        jmp dllinfo_LBB2_1
dllinfo_LBB2_4:
        xor eax, eax
        cmp dl, sil
        sete al
        pop rbp
        ret
dllinfo_L_str:
        db 47,76,73,66,47,68,76,76,46,75,54,52,0
dllinfo_L_str_1:
        db 67,97,110,110,111,116,32,108,111,97,100,32,68,76,76,46,75,54,52,10,0
dllinfo_L_str_2:
        db 45,108,0
dllinfo_L_str_3:
        db 100,108,108,105,110,102,111,32,77,79,68,85,76,69,32,91,83,89,77,66,79,76,32,46,46,46,93,32,91,45,108,32,77,79,68,85,76,69,32,91,83,89,77,66,79,76,32,46,46,46,93,93,32,46,46,46,10,76,105,115,116,115,32,101,120,112,111,114,116,115,32,111,114,32,99,104,101,99,107,115,32,114,101,113,117,105,114,101,100,32,115,121,109,98,111,108,115,46,32,76,111,97,100,32,116,114,117,115,116,101,100,32,108,105,98,114,97,114,105,101,115,32,111,110,108,121,46,10,69,120,97,109,112,108,101,58,32,100,108,108,105,110,102,111,32,99,104,97,114,115,101,116,32,118,101,114,115,105,111,110,32,45,108,32,117,116,105,108,115,32,114,97,110,100,111,109,10,0
dllinfo_L_str_4:
        db 100,108,108,95,108,111,97,100,108,105,98,0
dllinfo_L_str_5:
        db 100,108,108,95,115,121,109,0
dllinfo_L_str_6:
        db 100,108,108,95,99,108,111,115,101,0
dllinfo_L_str_7:
        db 100,108,108,95,108,111,97,100,0
dllinfo_L_str_8:
        db 100,108,108,95,117,110,108,111,97,100,0
dllinfo_L_str_9:
        db 77,105,115,115,105,110,103,32,101,120,112,111,114,116,32,40,48,120,49,48,49,41,10,0
dllinfo_L_str_10:
        db 67,97,110,110,111,116,32,108,111,97,100,32,109,111,100,117,108,101,32,40,48,120,49,48,48,41,10,0
dllinfo_L_str_11:
        db 77,111,100,117,108,101,32,0
dllinfo_L_str_12:
        db 10,0
dllinfo_L_str_13:
        db 76,105,110,107,101,100,32,0
dllinfo_L_str_14:
        db 40,97,110,111,110,121,109,111,117,115,41,0
dllinfo_L_str_15:
        db 69,120,112,111,114,116,32,118,101,114,105,102,105,99,97,116,105,111,110,32,102,97,105,108,101,100,10,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 16
modules:
        rb 408
        align 16
entries:
        rb 4352
        align 16
arguments:
        rb 4096
end virtual
