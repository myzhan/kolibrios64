; Generated native x86-64 assembly.
base64_encode:
        cmp edx, 1610612733
        jbe b64_LBB0_2
        push -1
        pop rcx
        jmp b64_LBB0_14
b64_LBB0_2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov eax, edx
        mov r8, -4294967296
        xor ecx, ecx
        lea r9, [base64_table]
        mov r10, 17179869184
        xor r15d, r15d
b64_LBB0_3:
        cmp r15, rax
        jae b64_LBB0_4
        lea r11, [r15 + 1]
        xor ebx, ebx
        mov r14d, 0
        cmp r11, rax
        jae b64_LBB0_9
        movzx r14d, byte[rdi + r15 + 1]
b64_LBB0_9:
        movzx r12d, byte[rdi + r15]
        inc r11
        cmp edx, r11d
        jle b64_LBB0_11
        movzx ebx, byte[rdi + r15 + 2]
b64_LBB0_11:
        mov r15d, r12d
        shr r15d, 2
        mov r15b, byte[r15 + r9]
        mov byte[rsi + rcx], r15b
        shl r12d, 4
        and r12d, 48
        mov r15d, r14d
        shr r15d, 4
        or r15d, r12d
        mov r15b, byte[r15 + r9]
        mov byte[rsi + rcx + 1], r15b
        and r14d, 15
        mov r15d, ebx
        shr r15d, 6
        lea r14d, [r15 + 4*r14]
        mov r14b, byte[r14 + r9]
        mov byte[rsi + rcx + 2], r14b
        and ebx, 63
        mov bl, byte[rbx + r9]
        mov byte[rsi + rcx + 3], bl
        add r8, r10
        add rcx, 4
        inc r11
        mov r15, r11
        jmp b64_LBB0_3
b64_LBB0_4:
        push 3
        pop rdi
        mov eax, edx
        xor edx, edx
        div edi
        cmp edx, 1
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        je b64_LBB0_12
        cmp edx, 2
        jne b64_LBB0_13
        sar r8, 32
        mov byte[rsi + r8], 61
        jmp b64_LBB0_13
b64_LBB0_12:
        sar r8, 32
        mov word[rsi + r8 - 1], 15677
b64_LBB0_13:
        movsxd rax, ecx
        mov byte[rsi + rax], 0
b64_LBB0_14:
        mov eax, ecx
        ret
base64_decode:
        test edx, edx
        js b64_LBB1_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 4
        mov ecx, edx
        push -1
        pop rbx
        xor edx, edx
        push 4
        pop rax
        push 62
        pop r9
        mov r10, 4294983168
        xor r14d, r14d
        xor r11d, r11d
b64_LBB1_4:
        movsxd r8, ebx
        cmp rcx, rdx
        je b64_LBB1_10
        movzx r15d, byte[rdi + rdx]
        cmp r15, 32
        ja b64_LBB1_8
        bt r10, r15
        jae b64_LBB1_8
        mov r15d, r14d
b64_LBB1_39:
        inc rdx
        mov r14d, r15d
        jmp b64_LBB1_4
b64_LBB1_8:
        cmp r14d, 4
        je b64_LBB1_9
        cmp r15d, 61
        jne b64_LBB1_17
        cmp r14d, 2
        jl b64_LBB1_10
        inc r11d
        mov r12d, r14d
        xor r15d, r15d
        jmp b64_LBB1_27
b64_LBB1_17:
        lea r12d, [r15 - 65]
        cmp r12b, 25
        ja b64_LBB1_19
        add r15d, -65
        jmp b64_LBB1_24
b64_LBB1_19:
        lea r12d, [r15 - 97]
        cmp r12b, 25
        ja b64_LBB1_21
        add r15d, -71
        jmp b64_LBB1_24
b64_LBB1_21:
        lea r12d, [r15 - 48]
        cmp r12b, 9
        ja b64_LBB1_23
        add r15d, 4
        jmp b64_LBB1_24
b64_LBB1_23:
        xor r12d, r12d
        cmp r15d, 47
        setne r12b
        neg r12d
        or r12d, 63
        cmp r15d, 43
        cmove r12d, r9d
        mov r15d, r12d
b64_LBB1_24:
        test r11d, r11d
        jne b64_LBB1_10
        test r15d, r15d
        js b64_LBB1_10
        movsxd r12, r14d
        xor r11d, r11d
b64_LBB1_27:
        mov byte[rbp + r12 - 36], r15b
        lea r15d, [r14 + 1]
        cmp r14d, 3
        jl b64_LBB1_39
        cmp r11d, 1
        je b64_LBB1_33
        cmp r11d, 2
        jne b64_LBB1_31
        test byte[rbp - 35], 15
        jne b64_LBB1_34
        jmp b64_LBB1_31
b64_LBB1_33:
        test byte[rbp - 34], 3
        jne b64_LBB1_34
b64_LBB1_31:
        mov r14b, byte[rbp - 36]
        mov bl, byte[rbp - 35]
        shl r14b, 2
        mov r12d, ebx
        shr r12b, 4
        or r12b, r14b
        mov byte[rsi + r8 + 1], r12b
        cmp r11d, 1
        jg b64_LBB1_32
        shl bl, 4
        mov r14b, byte[rbp - 34]
        mov r12d, r14d
        shr r12b, 2
        or r12b, bl
        mov byte[rsi + r8 + 2], r12b
        test r11d, r11d
        je b64_LBB1_37
        add r8, 2
        jmp b64_LBB1_38
b64_LBB1_32:
        inc r8
        jmp b64_LBB1_38
b64_LBB1_37:
        shl r14b, 6
        mov r11b, byte[rbp - 33]
        and r11b, 63
        or r11b, r14b
        mov byte[rsi + r8 + 3], r11b
        add r8, 3
        xor r15d, r15d
        xor r11d, r11d
b64_LBB1_38:
        mov ebx, r8d
        jmp b64_LBB1_39
b64_LBB1_1:
        push -1
        pop rax
        ret
b64_LBB1_9:
        mov r14d, eax
        jmp b64_LBB1_10
b64_LBB1_34:
        mov r14d, r15d
b64_LBB1_10:
        push -1
        pop rax
        cmp rdx, rcx
        jb b64_LBB1_13
        and r14d, -5
        jne b64_LBB1_13
        mov byte[rsi + r8 + 1], 0
        inc r8
        mov eax, r8d
b64_LBB1_13:
        add rsp, 4
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16
base64_table:
        db 65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,48,49,50,51,52,53,54,55,56,57,43,47,61,0
