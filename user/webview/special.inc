; Generated native x86-64 assembly.
GetUnicodeSymbol:
        push 38
        pop rax
        cmp rdi, rsi
        jae wve_LBB0_10
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        cmp byte[rdi], 35
        jne wve_LBB0_2
        lea rcx, [rdi + 1]
        cmp rcx, rsi
        jae wve_LBB0_9
        movzx ecx, byte[rcx]
        xor edx, edx
        or ecx, 32
        cmp ecx, 120
        jne wve_LBB0_13
        push 16
        pop r8
        mov r9b, 1
        push 2
        pop rcx
        jmp wve_LBB0_15
wve_LBB0_2:
        xor ecx, ecx
        lea rdx, [entity_names]
        xor r8d, r8d
wve_LBB0_3:
        cmp r8d, 216
        je wve_LBB0_9
        xor r9d, r9d
wve_LBB0_5:
        mov r10d, r9d
        add r10, rdi
        cmp r10, rsi
        jae wve_LBB0_25
        movzx r10d, byte[r10]
        lea r11d, [r8 + r9]
        movsx r11d, byte[r11 + rdx]
        cmp r10d, r11d
        jne wve_LBB0_25
        inc r9d
        cmp r10b, 59
        jne wve_LBB0_5
        jmp wve_LBB0_8
wve_LBB0_25:
        mov r9d, r8d
        inc r8d
        cmp byte[r9 + rdx], 59
        jne wve_LBB0_25
        inc ecx
        jmp wve_LBB0_3
wve_LBB0_8:
        shl r9, 32
        mov eax, ecx
        lea rcx, [entity_values]
        mov eax, dword[rcx + 4*rax]
        or rax, r9
wve_LBB0_9:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
wve_LBB0_10:
        ret
wve_LBB0_13:
        push 10
        pop r8
        push 1
        pop rcx
        xor r9d, r9d
wve_LBB0_15:
        push -48
        pop r11
        push -87
        pop rbx
        mov r14d, r9d
        xor r14b, 1
        xor r10d, r10d
wve_LBB0_16:
        mov r12d, ecx
        add r12, rdi
        cmp r12, rsi
        jae wve_LBB0_9
        movzx r12d, byte[r12]
        cmp r12d, 59
        je wve_LBB0_18
        lea r15d, [r12 - 48]
        mov r13d, r11d
        cmp r15b, 10
        jb wve_LBB0_23
        lea r15d, [r12 - 97]
        cmp r15b, 6
        setb r15b
        mov r13d, ebx
        test r9b, r15b
        jne wve_LBB0_23
        lea r15d, [r12 - 65]
        cmp r15b, 6
        setae r15b
        or r15b, r14b
        push -55
        pop r13
        jne wve_LBB0_9
wve_LBB0_23:
        imul r10d, r8d
        add r10d, r13d
        add r10d, r12d
        cmp r10d, 65535
        ja wve_LBB0_9
        inc ecx
        dec edx
        jmp wve_LBB0_16
wve_LBB0_18:
        test edx, edx
        je wve_LBB0_9
        inc ecx
        shl rcx, 32
        mov eax, r10d
        or rax, rcx
        jmp wve_LBB0_9
        align 16
entity_names:
        db 113,117,111,116,59,97,109,112,59,108,116,59,103,116,59,109,105,100,100,111,116,59,110,98,115,112,59,101,109,115,112,59,99,111,112,121,59,108,97,113,117,111,59,114,101,103,59,114,97,113,117,111,59,108,115,97,113,117,111,59,114,115,97,113,117,111,59,104,101,108,108,105,112,59,116,114,97,100,101,59,98,100,113,117,111,59,109,105,110,117,115,59,110,100,97,115,104,59,109,100,97,115,104,59,114,115,113,117,111,59,97,112,111,115,59,115,101,99,116,59,101,110,115,112,59,101,109,115,112,49,51,59,101,109,115,112,49,52,59,110,117,109,115,112,59,112,117,110,99,115,112,59,116,104,105,110,115,112,59,108,100,113,117,111,59,114,100,113,117,111,59,117,97,114,114,59,100,97,114,114,59,114,97,114,114,59,108,97,114,114,59,98,117,108,108,59,112,101,114,99,110,116,59,116,105,109,101,115,59,108,111,119,97,115,116,59,0
        align 16
entity_values:
        dd 34
        dd 38
        dd 60
        dd 62
        dd 183
        dd 160
        dd 8195
        dd 169
        dd 171
        dd 174
        dd 187
        dd 8249
        dd 8250
        dd 8230
        dd 8482
        dd 8222
        dd 8722
        dd 8211
        dd 8212
        dd 8217
        dd 39
        dd 167
        dd 8194
        dd 8196
        dd 8197
        dd 8199
        dd 8200
        dd 8201
        dd 8220
        dd 8221
        dd 8593
        dd 8595
        dd 8594
        dd 8592
        dd 8226
        dd 37
        dd 215
        dd 8727
virtual at 0

end virtual
