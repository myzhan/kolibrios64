; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        test rdi, rdi
        je cli_LBB0_24
        xor r15d, r15d
        lea rax, [arguments]
        lea rcx, [paths]
        xor edx, edx
cli_LBB0_2:
        mov r8b, byte[rdi]
        test r8b, r8b
        je cli_LBB0_23
        lea rsi, [rax + rdx]
        jmp cli_LBB0_5
cli_LBB0_4:
        mov r8b, byte[rdi + 1]
        inc rdi
cli_LBB0_5:
        cmp r8b, 9
        je cli_LBB0_4
        movzx r9d, r8b
        cmp r9d, 32
        je cli_LBB0_4
        test r9d, r9d
        je cli_LBB0_23
        xor r10d, r10d
        mov r9, rdx
cli_LBB0_9:
        test r8b, r8b
        je cli_LBB0_20
        test r10d, r10d
        je cli_LBB0_12
        cmp r8b, 34
        jne cli_LBB0_15
        jmp cli_LBB0_18
cli_LBB0_12:
        cmp r8b, 34
        je cli_LBB0_18
        movzx r11d, r8b
        cmp r11d, 9
        je cli_LBB0_20
        cmp r11d, 32
        je cli_LBB0_20
cli_LBB0_15:
        cmp r8b, 32
        jb cli_LBB0_24
        cmp r9, 4094
        jg cli_LBB0_24
        mov byte[r9 + rax], r8b
        inc r9
        jmp cli_LBB0_19
cli_LBB0_18:
        xor r10d, 1
cli_LBB0_19:
        mov r8b, byte[rdi + 1]
        inc rdi
        jmp cli_LBB0_9
cli_LBB0_20:
        test r10d, r10d
        jne cli_LBB0_24
        cmp r9, rdx
        je cli_LBB0_24
        mov byte[r9 + rax], 0
        inc r9
        mov qword[rcx + 8*r15], rsi
        inc r15
        mov rdx, r9
        jmp cli_LBB0_2
cli_LBB0_23:
        lea eax, [r15 - 6]
        cmp eax, -5
        ja cli_LBB0_27
cli_LBB0_24:
        call usage
cli_LBB0_25:
        push 1
        pop rax
cli_LBB0_26:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cli_LBB0_27:
        lea rdx, [cli_L_str]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_34
        mov rbx, rax
        mov r13, qword[paths]
        mov r12, qword[paths+8]
        mov rax, qword[paths+16]
        mov rcx, qword[paths+24]
        mov r14, qword[paths+32]
        mov qword[rbp - 72], r14
        cmp r15d, 5
        je cli_LBB0_38
        cmp r15d, 3
        je cli_LBB0_35
        cmp r15d, 4
        jne cli_LBB0_41
        mov qword[rbp - 48], rcx
        mov r15, rax
        lea rsi, [cli_L_str_16]
        mov rdi, r13
        call same
        test eax, eax
        je cli_LBB0_66
        lea rcx, [cli_L_str_17]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        push -1
        pop r13
        test rax, rax
        jle cli_LBB0_90
        lea rcx, [text]
        mov rdi, r12
        mov rsi, r15
        mov rdx, qword[rbp - 48]
        mov r8d, 4096
        xor r9d, r9d
        call rax
        test eax, eax
        je cli_LBB0_86
        jmp cli_LBB0_90
cli_LBB0_34:
        lea rdi, [cli_L_str_1]
        call print
        jmp cli_LBB0_25
cli_LBB0_35:
        mov r14, rax
        lea rsi, [cli_L_str_6]
        mov rdi, r13
        call same
        test eax, eax
        je cli_LBB0_44
        lea rcx, [cli_L_str_8]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_87
        lea rdx, [key_value]
        mov rdi, r12
        mov rsi, r14
        call rax
        jmp cli_LBB0_48
cli_LBB0_38:
        mov qword[rbp - 48], rcx
        mov qword[rbp - 64], rax
        lea rsi, [cli_L_str_10]
        mov rdi, r13
        call same
        test eax, eax
        je cli_LBB0_49
        lea rcx, [cli_L_str_11]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_87
        mov r15, rax
        mov rdi, r14
        call length
        mov rdi, r12
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 48]
        mov rcx, r14
        mov r8d, eax
        call r15
        jmp cli_LBB0_48
cli_LBB0_41:
        lea rsi, [cli_L_str_6]
        mov rdi, r13
        call same
        test eax, eax
        je cli_LBB0_88
        lea rcx, [cli_L_str_7]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_87
        lea rsi, [section_name]
        mov rdi, r12
        jmp cli_LBB0_47
cli_LBB0_44:
        lea rsi, [cli_L_str_3]
        mov rdi, r13
        call same
        test eax, eax
        je cli_LBB0_88
        lea rcx, [cli_L_str_9]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_87
        mov rdi, r12
        mov rsi, r14
cli_LBB0_47:
        call rax
cli_LBB0_48:
        mov r13d, eax
        jmp cli_LBB0_90
cli_LBB0_49:
        lea rsi, [cli_L_str_12]
        mov rdi, r13
        call same
        test eax, eax
        je cli_LBB0_52
        mov r15b, byte[r14]
        xor edx, edx
        cmp r15b, 45
        sete dl
        lea rax, [rdx + r14]
        lea rdi, [rbp - 72]
        mov qword[rdi], rax
        add edx, 2147483647
        lea rsi, [rbp - 56]
        call decimal
        test eax, eax
        je cli_LBB0_52
        mov eax, dword[rbp - 56]
        mov r14d, eax
        neg r14d
        cmp r15b, 45
        cmovne r14d, eax
        mov rax, qword[rbp - 72]
        cmp byte[rax], 0
        je cli_LBB0_78
cli_LBB0_52:
        lea rsi, [cli_L_str_14]
        mov rdi, r13
        call same
        test eax, eax
        je cli_LBB0_88
        mov qword[rbp - 88], r12
        mov rax, qword[rbp - 72]
        lea r15, [rbp - 56]
        mov qword[r15], rax
        xor r13d, r13d
        lea r14, [rbp - 76]
        xor r12d, r12d
cli_LBB0_54:
        cmp r12d, 3
        jne cli_LBB0_56
        jmp cli_LBB0_75
cli_LBB0_55:
        inc rax
cli_LBB0_56:
        movzx ecx, byte[rax]
        cmp ecx, 32
        je cli_LBB0_55
        cmp ecx, 9
        je cli_LBB0_55
        mov qword[rbp - 56], rax
        mov rdi, r15
        mov rsi, r14
        mov edx, 255
        call decimal
        test eax, eax
        je cli_LBB0_88
        mov ecx, dword[rbp - 76]
        mov rax, qword[rbp - 56]
cli_LBB0_60:
        movzx edx, byte[rax]
        cmp edx, 32
        je cli_LBB0_62
        cmp edx, 9
        jne cli_LBB0_63
cli_LBB0_62:
        inc rax
        jmp cli_LBB0_60
cli_LBB0_63:
        mov qword[rbp - 56], rax
        cmp r12d, 2
        je cli_LBB0_65
        inc rax
        mov qword[rbp - 56], rax
        cmp dl, 44
        jne cli_LBB0_88
cli_LBB0_65:
        shl r13d, 8
        add r13d, ecx
        inc r12d
        jmp cli_LBB0_54
cli_LBB0_66:
        lea rsi, [cli_L_str_18]
        mov rdi, r13
        call same
        test eax, eax
        je cli_LBB0_71
        lea rcx, [cli_L_str_19]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        push -1
        pop r13
        test rax, rax
        jle cli_LBB0_90
        mov r14, rax
        mov rdi, r12
        mov rsi, r15
        mov rdx, qword[rbp - 48]
        xor ecx, ecx
        call rax
        test eax, eax
        jne cli_LBB0_70
        push 1
        pop rcx
        mov rdi, r12
        mov rsi, r15
        mov rdx, qword[rbp - 48]
        mov r15d, eax
        call r14
        test eax, eax
        mov eax, r15d
        jne cli_LBB0_90
cli_LBB0_70:
        lea rdi, [text]
        mov esi, eax
        jmp cli_LBB0_85
cli_LBB0_71:
        lea rsi, [cli_L_str_20]
        mov rdi, r13
        call same
        test eax, eax
        je cli_LBB0_81
        lea rcx, [cli_L_str_21]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_87
        push -1
        pop r13
        mov rdi, r12
        mov rsi, r15
        mov rdx, qword[rbp - 48]
        mov ecx, r13d
        call rax
        test eax, eax
        js cli_LBB0_90
        mov r14d, eax
        mov esi, eax
        shr esi, 16
        mov r15d, 255
        and esi, r15d
        lea rdi, [text]
        call format_number
        mov r12b, 44
        mov byte[rax], r12b
        lea rdi, [rax + 1]
        mov esi, r14d
        shr esi, 8
        and esi, r15d
        call format_number
        mov byte[rax], r12b
        lea rdi, [rax + 1]
        and r14d, r15d
        mov esi, r14d
        jmp cli_LBB0_85
cli_LBB0_75:
        cmp byte[rax], 0
        mov r14, qword[rbp - 88]
        jne cli_LBB0_88
        lea rcx, [cli_L_str_15]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_87
        mov rdi, r14
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 48]
        mov ecx, r13d
        jmp cli_LBB0_80
cli_LBB0_78:
        lea rcx, [cli_L_str_13]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_87
        mov rdi, r12
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 48]
        mov ecx, r14d
cli_LBB0_80:
        call rax
        jmp cli_LBB0_48
cli_LBB0_81:
        lea rsi, [cli_L_str_22]
        mov rdi, r13
        call same
        test eax, eax
        je cli_LBB0_88
        lea rcx, [cli_L_str_23]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_87
        lea r8, [rbp - 56]
        and dword[r8], 0
        push -1
        pop r13
        mov rdi, r12
        mov rsi, r15
        mov rdx, qword[rbp - 48]
        mov ecx, r13d
        call rax
        test eax, eax
        js cli_LBB0_90
        lea r14, [text]
        mov rdi, r14
        mov esi, eax
        call format_number
        lea rdi, [cli_L_str_24]
        call print
        mov rdi, r14
        call print
        lea rdi, [cli_L_str_25]
        call print
        mov esi, dword[rbp - 56]
        mov rdi, r14
cli_LBB0_85:
        call format_number
cli_LBB0_86:
        lea rdi, [text]
        call print
        lea rdi, [cli_L_str_26]
        call print
        xor r13d, r13d
        jmp cli_LBB0_90
cli_LBB0_87:
        push -1
        jmp cli_LBB0_89
cli_LBB0_88:
        call usage
        push 1
cli_LBB0_89:
        pop r13
cli_LBB0_90:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r13d, r13d
        js cli_LBB0_94
        cmp r13d, 1
        jne cli_LBB0_96
        mov rdi, qword[paths]
        lea rsi, [cli_L_str_3]
        call same
        test eax, eax
        je cli_LBB0_96
        lea rdi, [cli_L_str_4]
        jmp cli_LBB0_95
cli_LBB0_94:
        lea rdi, [cli_L_str_2]
cli_LBB0_95:
        call print
cli_LBB0_96:
        xor eax, eax
        test r13d, r13d
        setne al
        jmp cli_LBB0_26
usage:
        push rbp
        mov rbp, rsp
        lea rdi, [cli_L_str_5]
        pop rbp
        jmp print
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call length
        mov r14d, eax
cli_LBB2_1:
        test r14, r14
        je cli_LBB2_3
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jg cli_LBB2_1
cli_LBB2_3:
        pop rbx
        pop r14
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
cli_LBB3_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je cli_LBB3_4
        cmp cl, dl
        jne cli_LBB3_4
        inc rax
        jmp cli_LBB3_1
cli_LBB3_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
cli_LBB4_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne cli_LBB4_1
        pop rbp
        ret
section_name:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        lea rdi, [cli_L_str_27]
        call print
        mov rdi, rbx
        call print
        lea rdi, [cli_L_str_28]
        call print
        push 1
        pop rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
key_value:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rcx
        mov rdi, rdx
        call print
        lea rdi, [cli_L_str_29]
        call print
        mov rdi, rbx
        call print
        lea rdi, [cli_L_str_26]
        call print
        push 1
        pop rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
format_number:
        test esi, esi
        jns cli_LBB7_2
        mov byte[rdi], 45
        inc rdi
        neg esi
cli_LBB7_2:
        push rbp
        mov rbp, rsp
        sub rsp, 10
        xor ecx, ecx
        push 10
        pop r8
cli_LBB7_3:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 10], dl
        cmp esi, 9
        mov esi, eax
        ja cli_LBB7_3
        mov ecx, ecx
        mov rax, rcx
cli_LBB7_5:
        sub rax, 1
        jb cli_LBB7_7
        mov cl, byte[rbp + rcx - 11]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp cli_LBB7_5
cli_LBB7_7:
        mov byte[rdi], 0
        mov rax, rdi
        add rsp, 10
        pop rbp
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
cli_LBB8_1:
        mov al, byte[r9 + r10]
        add al, -48
        cmp al, 9
        ja cli_LBB8_3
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
        jbe cli_LBB8_1
        jmp cli_LBB8_6
cli_LBB8_3:
        test r10, r10
        je cli_LBB8_4
        add r9, r10
        mov dword[rsi], r11d
        mov qword[rdi], r9
        push 1
        pop r8
        jmp cli_LBB8_6
cli_LBB8_4:
        xor r8d, r8d
cli_LBB8_6:
        mov eax, r8d
        pop rbx
        pop r14
        pop rbp
        ret
cli_L_str:
        db 47,76,73,66,47,76,73,66,73,78,73,46,75,54,52,0
cli_L_str_1:
        db 67,97,110,110,111,116,32,108,111,97,100,32,47,76,73,66,47,76,73,66,73,78,73,46,75,54,52,10,0
cli_L_str_2:
        db 73,78,73,32,111,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,10,0
cli_L_str_3:
        db 100,101,108,101,116,101,0
cli_L_str_4:
        db 83,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,10,0
cli_L_str_5:
        db 105,110,105,32,108,105,115,116,32,70,73,76,69,32,91,83,69,67,84,73,79,78,93,10,105,110,105,32,103,101,116,124,105,110,116,124,99,111,108,111,114,124,115,104,111,114,116,99,117,116,32,70,73,76,69,32,83,69,67,84,73,79,78,32,75,69,89,10,105,110,105,32,115,101,116,124,115,101,116,105,110,116,124,115,101,116,99,111,108,111,114,32,70,73,76,69,32,83,69,67,84,73,79,78,32,75,69,89,32,86,65,76,85,69,10,105,110,105,32,100,101,108,101,116,101,32,70,73,76,69,32,83,69,67,84,73,79,78,10,81,117,111,116,101,32,118,97,108,117,101,115,32,119,105,116,104,32,115,112,97,99,101,115,46,32,67,111,108,111,114,115,32,117,115,101,32,82,44,71,44,66,32,100,101,99,105,109,97,108,46,10,0
cli_L_str_6:
        db 108,105,115,116,0
cli_L_str_7:
        db 105,110,105,95,101,110,117,109,95,115,101,99,116,105,111,110,115,0
cli_L_str_8:
        db 105,110,105,95,101,110,117,109,95,107,101,121,115,0
cli_L_str_9:
        db 105,110,105,95,100,101,108,95,115,101,99,116,105,111,110,0
cli_L_str_10:
        db 115,101,116,0
cli_L_str_11:
        db 105,110,105,95,115,101,116,95,115,116,114,0
cli_L_str_12:
        db 115,101,116,105,110,116,0
cli_L_str_13:
        db 105,110,105,95,115,101,116,95,105,110,116,0
cli_L_str_14:
        db 115,101,116,99,111,108,111,114,0
cli_L_str_15:
        db 105,110,105,95,115,101,116,95,99,111,108,111,114,0
cli_L_str_16:
        db 103,101,116,0
cli_L_str_17:
        db 105,110,105,95,103,101,116,95,115,116,114,0
cli_L_str_18:
        db 105,110,116,0
cli_L_str_19:
        db 105,110,105,95,103,101,116,95,105,110,116,0
cli_L_str_20:
        db 99,111,108,111,114,0
cli_L_str_21:
        db 105,110,105,95,103,101,116,95,99,111,108,111,114,0
cli_L_str_22:
        db 115,104,111,114,116,99,117,116,0
cli_L_str_23:
        db 105,110,105,95,103,101,116,95,115,104,111,114,116,99,117,116,0
cli_L_str_24:
        db 83,99,97,110,32,0
cli_L_str_25:
        db 32,109,111,100,105,102,105,101,114,115,32,0
cli_L_str_26:
        db 10,0
cli_L_str_27:
        db 91,0
cli_L_str_28:
        db 93,10,0
cli_L_str_29:
        db 61,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 16
arguments:
        rb 4096
        align 16
text:
        rb 4096
end virtual
