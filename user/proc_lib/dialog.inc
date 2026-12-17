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
        push 1
        pop rbx
        xor r15d, r15d
        test rdi, rdi
        je dlg_LBB0_24
        lea rax, [arguments]
        lea rcx, [paths]
        xor edx, edx
dlg_LBB0_2:
        mov r8b, byte[rdi]
        test r8b, r8b
        je dlg_LBB0_23
        lea rsi, [rax + rdx]
        jmp dlg_LBB0_5
dlg_LBB0_4:
        mov r8b, byte[rdi + 1]
        inc rdi
dlg_LBB0_5:
        cmp r8b, 9
        je dlg_LBB0_4
        movzx r9d, r8b
        cmp r9d, 32
        je dlg_LBB0_4
        test r9d, r9d
        je dlg_LBB0_23
        xor r10d, r10d
        mov r9, rdx
dlg_LBB0_9:
        test r8b, r8b
        je dlg_LBB0_20
        test r10d, r10d
        je dlg_LBB0_12
        cmp r8b, 34
        jne dlg_LBB0_15
        jmp dlg_LBB0_18
dlg_LBB0_12:
        cmp r8b, 34
        je dlg_LBB0_18
        movzx r11d, r8b
        cmp r11d, 9
        je dlg_LBB0_20
        cmp r11d, 32
        je dlg_LBB0_20
dlg_LBB0_15:
        cmp r8b, 32
        jb dlg_LBB0_46
        cmp r9, 4094
        jg dlg_LBB0_46
        mov byte[r9 + rax], r8b
        inc r9
        jmp dlg_LBB0_19
dlg_LBB0_18:
        xor r10d, 1
dlg_LBB0_19:
        mov r8b, byte[rdi + 1]
        inc rdi
        jmp dlg_LBB0_9
dlg_LBB0_20:
        test r10d, r10d
        jne dlg_LBB0_46
        cmp r9, rdx
        je dlg_LBB0_46
        mov byte[r9 + rax], 0
        inc r9
        mov qword[rcx + 8*r15], rsi
        inc r15
        mov rdx, r9
        jmp dlg_LBB0_2
dlg_LBB0_23:
        test r15d, r15d
        js dlg_LBB0_46
dlg_LBB0_24:
        lea rdx, [dlg_L_str]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dlg_LBB0_47
        mov r14, rax
        lea rcx, [dlg_L_str_3]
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
        jle dlg_LBB0_59
        mov r12, rax
        lea rcx, [dlg_L_str_4]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dlg_LBB0_59
        mov r13, rax
        lea rcx, [dlg_L_str_5]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dlg_LBB0_59
        mov qword[rbp - 88], rax
        lea rcx, [dlg_L_str_6]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dlg_LBB0_59
        mov qword[rbp - 80], rax
        lea rcx, [dlg_L_str_7]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dlg_LBB0_59
        mov qword[rbp - 72], rax
        lea rcx, [dlg_L_str_8]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dlg_LBB0_59
        mov qword[rbp - 64], rax
        lea rcx, [dlg_L_str_9]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dlg_LBB0_59
        mov qword[rbp - 56], rax
        call r12
        test eax, eax
        jne dlg_LBB0_59
        push 3
        pop rax
        xor ecx, ecx
        test r15d, r15d
        je dlg_LBB0_57
        mov r12, qword[paths]
        lea rsi, [dlg_L_str_10]
        mov rdi, r12
        call same
        test eax, eax
        je dlg_LBB0_48
        cmp r15d, 3
        jae dlg_LBB0_58
        xor r12d, r12d
dlg_LBB0_37:
        lea rdi, [color]
        call qword[rbp - 64]
        cmp r15d, 2
        jne dlg_LBB0_51
        mov r15, qword[paths+8]
        mov rdi, r15
        call length
        cmp eax, 6
        jne dlg_LBB0_58
        mov eax, dword[color+12]
        xor ecx, ecx
dlg_LBB0_40:
        cmp rcx, 6
        je dlg_LBB0_51
        movzx edx, byte[r15 + rcx]
        lea esi, [rdx - 48]
        cmp sil, 9
        ja dlg_LBB0_43
        add edx, -48
        jmp dlg_LBB0_45
dlg_LBB0_43:
        or edx, 32
        lea esi, [rdx - 97]
        cmp esi, 5
        ja dlg_LBB0_58
        add edx, -87
dlg_LBB0_45:
        shl eax, 4
        or eax, edx
        mov dword[color+12], eax
        inc rcx
        jmp dlg_LBB0_40
dlg_LBB0_46:
        call usage
        jmp dlg_LBB0_60
dlg_LBB0_47:
        lea rdi, [dlg_L_str_1]
        call print
        jmp dlg_LBB0_60
dlg_LBB0_48:
        lea rsi, [dlg_L_str_11]
        mov rdi, r12
        call same
        test eax, eax
        push 3
        pop rax
        mov ecx, 0
        jne dlg_LBB0_57
        lea rsi, [dlg_L_str_12]
        mov rdi, r12
        call same
        test eax, eax
        je dlg_LBB0_55
        push 4
        pop rax
        push 1
        pop rcx
        jmp dlg_LBB0_57
dlg_LBB0_51:
        lea rdi, [color]
        call qword[rbp - 56]
        cmp eax, 2
        jne dlg_LBB0_53
        lea rdi, [dlg_L_str_15]
        jmp dlg_LBB0_77
dlg_LBB0_53:
        test r12b, r12b
        je dlg_LBB0_83
        xor r12d, r12d
        jmp dlg_LBB0_79
dlg_LBB0_55:
        lea rsi, [dlg_L_str_13]
        mov rdi, r12
        call same
        test eax, eax
        je dlg_LBB0_58
        push 2
        pop rcx
        mov eax, ecx
dlg_LBB0_57:
        mov dword[file_state], ecx
        cmp r15d, eax
        jbe dlg_LBB0_61
dlg_LBB0_58:
        call usage
dlg_LBB0_59:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
dlg_LBB0_60:
        mov eax, ebx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
dlg_LBB0_61:
        cmp r15d, 2
        jb dlg_LBB0_63
        mov rax, qword[paths+8]
        jmp dlg_LBB0_64
dlg_LBB0_63:
        xor eax, eax
dlg_LBB0_64:
        mov qword[file_state+9224], rax
        lea rdi, [file_state]
        call r13
        cmp dword[file_state], 1
        sete al
        cmp r15d, 3
        setae cl
        and cl, al
        cmp cl, 1
        jne dlg_LBB0_68
        mov rsi, qword[paths+16]
        lea rdi, [file_state]
        call qword[rbp - 88]
        test eax, eax
        je dlg_LBB0_58
        cmp r15d, 4
        jne dlg_LBB0_68
        mov rsi, qword[paths+24]
        lea rdi, [file_state]
        call qword[rbp - 80]
        test eax, eax
        je dlg_LBB0_58
dlg_LBB0_68:
        cmp r15d, 3
        jne dlg_LBB0_75
        cmp dword[file_state], 0
        jne dlg_LBB0_75
        mov r12, qword[paths+16]
        mov rdi, r12
        call length
        cmp eax, 256
        jae dlg_LBB0_58
        lea ecx, [rax + 1]
        mov dword[filter], ecx
        mov eax, eax
        xor ecx, ecx
        lea rdx, [filter]
        xor esi, esi
dlg_LBB0_72:
        cmp rax, rsi
        je dlg_LBB0_74
        movzx edi, byte[r12 + rsi]
        cmp dil, 44
        cmove edi, ecx
        mov byte[rsi + rdx + 4], dil
        inc rsi
        jmp dlg_LBB0_72
dlg_LBB0_74:
        mov qword[file_state+9232], rdx
dlg_LBB0_75:
        lea rdi, [file_state]
        call qword[rbp - 72]
        cmp eax, 2
        jne dlg_LBB0_78
        lea rdi, [dlg_L_str_14]
dlg_LBB0_77:
        call print
        jmp dlg_LBB0_59
dlg_LBB0_78:
        mov r12b, 1
        test r15d, r15d
        je dlg_LBB0_37
dlg_LBB0_79:
        cmp dword[file_state+4], 1
        jne dlg_LBB0_81
        lea rdi, [dlg_L_str_16]
        call print
        lea rdi, [file_state+8]
        call print
        lea rdi, [dlg_L_str_17]
        jmp dlg_LBB0_82
dlg_LBB0_81:
        lea rdi, [dlg_L_str_18]
dlg_LBB0_82:
        call print
        test r12b, r12b
        jne dlg_LBB0_90
dlg_LBB0_83:
        cmp dword[color+4], 1
        jne dlg_LBB0_87
        push 20
        pop rcx
        mov eax, dword[color+12]
        xor edx, edx
        lea rsi, [dlg_L_str_19]
dlg_LBB0_85:
        cmp rdx, 6
        je dlg_LBB0_88
        mov edi, eax
        shr edi, cl
        and edi, 15
        mov dil, byte[rdi + rsi]
        mov byte[rbp + rdx - 47], dil
        inc rdx
        add ecx, -4
        jmp dlg_LBB0_85
dlg_LBB0_87:
        lea rdi, [dlg_L_str_25]
        jmp dlg_LBB0_89
dlg_LBB0_88:
        lea rbx, [rbp - 47]
        mov byte[rbx + 6], 0
        lea rdi, [dlg_L_str_20]
        call print
        mov rdi, rbx
        call print
        lea rdi, [dlg_L_str_21]
        call print
        movzx edi, word[color+14]
        call channel
        lea rdi, [dlg_L_str_22]
        call print
        mov edi, dword[color+12]
        shr edi, 8
        call channel
        lea rdi, [dlg_L_str_23]
        call print
        mov edi, dword[color+12]
        call channel
        lea rdi, [dlg_L_str_24]
dlg_LBB0_89:
        call print
dlg_LBB0_90:
        xor ebx, ebx
        jmp dlg_LBB0_59
usage:
        push rbp
        mov rbp, rsp
        lea rdi, [dlg_L_str_2]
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
dlg_LBB2_1:
        test r14, r14
        je dlg_LBB2_3
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jg dlg_LBB2_1
dlg_LBB2_3:
        pop rbx
        pop r14
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
dlg_LBB3_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne dlg_LBB3_1
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
dlg_LBB4_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je dlg_LBB4_4
        cmp cl, dl
        jne dlg_LBB4_4
        inc rax
        jmp dlg_LBB4_1
dlg_LBB4_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
channel:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov byte[rbp - 1], 0
        movzx ecx, dil
        push 2
        pop rsi
        push 10
        pop rdi
dlg_LBB5_1:
        mov eax, ecx
        xor edx, edx
        div edi
        or dl, 48
        mov r8d, esi
        mov byte[rbp + r8 - 4], dl
        dec esi
        cmp ecx, 9
        mov ecx, eax
        ja dlg_LBB5_1
        lea rdi, [r8 + rbp]
        add rdi, -4
        call print
        add rsp, 16
        pop rbp
        ret
dlg_L_str:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
dlg_L_str_1:
        db 67,97,110,110,111,116,32,108,111,97,100,32,80,82,79,67,95,76,73,66,46,75,54,52,10,0
dlg_L_str_2:
        db 100,105,97,108,111,103,32,91,111,112,101,110,32,91,68,73,82,69,67,84,79,82,89,32,91,69,88,84,44,69,88,84,46,46,46,93,93,32,124,32,102,111,108,100,101,114,32,91,68,73,82,69,67,84,79,82,89,93,93,10,100,105,97,108,111,103,32,115,97,118,101,32,91,68,73,82,69,67,84,79,82,89,32,91,78,65,77,69,32,91,69,88,84,93,93,93,32,124,32,99,111,108,111,114,32,91,82,82,71,71,66,66,93,10,0
dlg_L_str_3:
        db 108,105,98,95,105,110,105,116,0
dlg_L_str_4:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
dlg_L_str_5:
        db 79,112,101,110,68,105,97,108,111,103,95,115,101,116,95,102,105,108,101,95,110,97,109,101,0
dlg_L_str_6:
        db 79,112,101,110,68,105,97,108,111,103,95,115,101,116,95,102,105,108,101,95,101,120,116,0
dlg_L_str_7:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
dlg_L_str_8:
        db 67,111,108,111,114,68,105,97,108,111,103,95,105,110,105,116,0
dlg_L_str_9:
        db 67,111,108,111,114,68,105,97,108,111,103,95,115,116,97,114,116,0
dlg_L_str_10:
        db 99,111,108,111,114,0
dlg_L_str_11:
        db 111,112,101,110,0
dlg_L_str_12:
        db 115,97,118,101,0
dlg_L_str_13:
        db 102,111,108,100,101,114,0
dlg_L_str_14:
        db 79,112,101,110,68,105,97,108,111,103,32,117,110,97,118,97,105,108,97,98,108,101,10,0
dlg_L_str_15:
        db 67,111,108,111,114,68,105,97,108,111,103,32,117,110,97,118,97,105,108,97,98,108,101,10,0
dlg_L_str_16:
        db 70,105,108,101,32,115,101,108,101,99,116,101,100,32,39,0
dlg_L_str_17:
        db 39,10,0
dlg_L_str_18:
        db 78,111,32,102,105,108,101,32,115,101,108,101,99,116,101,100,33,10,0
dlg_L_str_19:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
dlg_L_str_20:
        db 67,111,108,111,114,32,115,101,108,101,99,116,101,100,58,32,35,0
dlg_L_str_21:
        db 10,82,101,100,58,0
dlg_L_str_22:
        db 32,71,114,101,101,110,58,0
dlg_L_str_23:
        db 32,66,108,117,101,58,0
dlg_L_str_24:
        db 10,0
dlg_L_str_25:
        db 78,111,32,99,111,108,111,114,32,115,101,108,101,99,116,101,100,33,10,0
virtual at tool_bss
        align 16
arguments:
        rb 4096
        align 16
paths:
        rb 16384
        align 8
file_state:
        rb 9248
        align 4
filter:
        rb 260
        align 8
color:
        rb 72
assert $ - tool_bss <= 65536
end virtual
