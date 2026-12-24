; Generated native x86-64 assembly.
post_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rdi
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 5767688
        mov ecx, 5242930
        xor r8d, r8d
        call native_call
        test rax, rax
        js httpdemo_LBB0_1
        push 13
        pop rbx
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdx, [httpdemo_L_str]
        push 35
        pop rsi
        push 9
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        test r14, r14
        je httpdemo_LBB0_4
        cmp byte[r14], 0
        jne httpdemo_LBB0_5
httpdemo_LBB0_4:
        lea r14, [httpdemo_L_str_1]
httpdemo_LBB0_5:
        lea rdi, [httpdemo_L_str_2]
        mov esi, 15330802
        call paint
        xor r15d, r15d
        mov rdi, r14
        xor esi, esi
        call transfer
        test eax, eax
        jne httpdemo_LBB0_7
        lea rdi, [httpdemo_L_str_3]
        mov esi, 15330802
        call paint
        push 1
        pop rsi
        mov rdi, r14
        call transfer
httpdemo_LBB0_7:
        cmp eax, -2
        je httpdemo_LBB0_20
        mov dword[rbp - 44], eax
        test eax, eax
        lea rax, [httpdemo_L_str_4]
        lea rbx, [result]
        cmovne rbx, rax
        xor eax, eax
        lea rcx, [notify.notice]
httpdemo_LBB0_9:
        mov dl, byte[rbx + rax]
        test dl, dl
        je httpdemo_LBB0_12
        cmp rax, 120
        je httpdemo_LBB0_13
        mov byte[rax + rcx + 20], dl
        inc rax
        jmp httpdemo_LBB0_9
httpdemo_LBB0_1:
        push 1
        pop r15
        jmp httpdemo_LBB0_20
httpdemo_LBB0_12:
        mov dword[notify.notice], eax
        lea rdx, [notify.notice]
        mov dword[notify.notice+4], 5
        mov dword[notify.notice+16], 100
        push 13
        pop rdi
        push 76
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle httpdemo_LBB0_13
httpdemo_LBB0_19:
        xor r15d, r15d
        cmp dword[rbp - 44], 0
        setne r15b
httpdemo_LBB0_20:
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
httpdemo_LBB0_13:
        cmp dword[rbp - 44], 0
        mov eax, 16746615
        mov r14d, 6741418
        cmovne r14d, eax
        push -1
        pop r12
        mov r15, -9223372036854775792
        xor eax, eax
httpdemo_LBB0_14:
        mov dword[rbp - 48], eax
        mov eax, eax
        mov qword[rbp - 56], rax
        lea r13, [rbx + rax]
httpdemo_LBB0_15:
        mov rdi, r13
        mov esi, r14d
        call paint
        mov esi, 2065
        push 15
        pop rdi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, r15
        jne httpdemo_LBB0_19
        test al, 1
        je httpdemo_LBB0_15
        mov esi, 204
        push 13
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 32
        je httpdemo_LBB0_21
        cmp rax, 27
        jne httpdemo_LBB0_15
        jmp httpdemo_LBB0_19
httpdemo_LBB0_21:
        cmp byte[r13], 0
        je httpdemo_LBB0_15
        xor eax, eax
        mov rdx, qword[rbp - 56]
httpdemo_LBB0_23:
        cmp rax, 82
        je httpdemo_LBB0_24
        lea ecx, [rdx + rax]
        inc rax
        cmp byte[rbx + rcx], 0
        jne httpdemo_LBB0_23
        dec eax
        jmp httpdemo_LBB0_27
httpdemo_LBB0_24:
        push 82
        pop rax
httpdemo_LBB0_27:
        add eax, dword[rbp - 48]
        cmp byte[rbx + rax], 0
        mov ecx, 0
        cmove eax, ecx
        jmp httpdemo_LBB0_14
paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, esi
        mov rbx, rdi
        mov rax, 377957122568
        mov qword[screen], rax
        push 2
        pop rax
        lea rcx, [screen]
httpdemo_LBB1_1:
        cmp rax, 45762
        je httpdemo_LBB1_3
        mov dword[rcx + 4*rax], 1582386
        inc rax
        jmp httpdemo_LBB1_1
httpdemo_LBB1_3:
        lea r15, [screen]
        lea rcx, [httpdemo_L_str]
        mov rdi, r15
        mov esi, 786444
        mov edx, -2001868556
        call text_to
        or r14d, -2013265920
        mov rdi, r15
        mov esi, 786476
        mov edx, r14d
        mov rcx, rbx
        call text_to
        lea rdi, [screen+8]
        push 88
        pop rdx
        mov esi, 520
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp blit
transfer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov rsi, rdi
        lea rdi, [http]
        call prepare
        test eax, eax
        je httpdemo_LBB2_2
        push -1
        pop r14
        jmp httpdemo_LBB2_59
httpdemo_LBB2_2:
        test ebx, ebx
        je httpdemo_LBB2_19
        mov eax, dword[http+12]
        cmp eax, 8
        setb dl
        mov ecx, dword[http+8]
        cmp ecx, eax
        setb sil
        or sil, dl
        push -1
        pop r14
        jne httpdemo_LBB2_58
        mov r15, qword[http]
        cmp byte[r15], 71
        jne httpdemo_LBB2_58
        cmp byte[r15 + 1], 69
        jne httpdemo_LBB2_58
        cmp byte[r15 + 2], 84
        jne httpdemo_LBB2_58
        cmp byte[r15 + 3], 32
        jne httpdemo_LBB2_58
        mov eax, eax
        lea edx, [rax - 4]
        cmp byte[r15 + rdx], 13
        jne httpdemo_LBB2_58
        lea edx, [rax - 3]
        cmp byte[r15 + rdx], 10
        jne httpdemo_LBB2_58
        lea edx, [rax - 2]
        cmp byte[r15 + rdx], 13
        jne httpdemo_LBB2_58
        lea esi, [rax - 1]
        cmp byte[r15 + rsi], 10
        jne httpdemo_LBB2_58
        xor esi, esi
        lea r8, [cookie]
httpdemo_LBB2_13:
        mov edi, esi
        inc esi
        cmp byte[rdi + r8], 0
        jne httpdemo_LBB2_13
        sub ecx, eax
        add rdi, 138
        cmp rdi, rcx
        ja httpdemo_LBB2_58
httpdemo_LBB2_15:
        cmp rdx, 3
        jbe httpdemo_LBB2_16
        lea rcx, [rdx - 1]
        mov edi, ecx
        mov dil, byte[r15 + rdi]
        mov byte[r15 + rdx], dil
        mov rdx, rcx
        jmp httpdemo_LBB2_15
httpdemo_LBB2_16:
        mov dword[r15], 1414745936
        lea rdi, [r15 + rax]
        dec rdi
        cmp esi, 1
        je httpdemo_LBB2_18
        lea rsi, [httpdemo_L_str_5]
        call append_string
        lea rsi, [cookie]
        mov rdi, rax
        call append_string
        lea rsi, [httpdemo_L_str_6]
        mov rdi, rax
        call append_string
        mov rdi, rax
httpdemo_LBB2_18:
        lea rsi, [headers]
        call append_string
        lea rsi, [body]
        mov rdi, rax
        call append_string
        sub eax, r15d
        mov dword[http+12], eax
httpdemo_LBB2_19:
        lea rdi, [http]
        call start
        push -1
        pop r14
        test eax, eax
        je httpdemo_LBB2_20
httpdemo_LBB2_58:
        lea rdi, [http]
        call stop
httpdemo_LBB2_59:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
httpdemo_LBB2_20:
        push 17
        pop r13
        push 1
        pop r15
        push -2
        pop r14
        mov r12, -9223372036854775792
httpdemo_LBB2_21:
        lea rdi, [http]
        call receive
        test eax, eax
        js httpdemo_LBB2_22
        je httpdemo_LBB2_27
        push 15
        pop rdi
        mov rsi, r13
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, r12
        jne httpdemo_LBB2_58
        test al, 1
        je httpdemo_LBB2_21
        mov esi, 204
        push 13
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 27
        jne httpdemo_LBB2_21
        jmp httpdemo_LBB2_58
httpdemo_LBB2_22:
        push -1
        pop r14
        jmp httpdemo_LBB2_58
httpdemo_LBB2_27:
        mov eax, dword[http+28]
        test ebx, ebx
        je httpdemo_LBB2_28
        cmp eax, 302
        push -1
        pop r14
        jne httpdemo_LBB2_58
        lea rdi, [http]
        call response_target
        test rax, rax
        je httpdemo_LBB2_58
        cmp byte[rax], 0
        je httpdemo_LBB2_58
        xor ecx, ecx
        lea rdx, [result]
httpdemo_LBB2_54:
        cmp rcx, 4095
        je httpdemo_LBB2_57
        mov sil, byte[rax + rcx]
        test sil, sil
        je httpdemo_LBB2_57
        mov byte[rcx + rdx], sil
        inc rcx
        jmp httpdemo_LBB2_54
httpdemo_LBB2_28:
        add eax, -200
        cmp eax, 99
        push -1
        pop r10
        ja httpdemo_LBB2_49
        mov eax, dword[http+36]
        xor edx, edx
        lea rcx, [httpdemo_L_str_7]
httpdemo_LBB2_30:
        cmp edx, eax
        jae httpdemo_LBB2_47
        mov esi, edx
        mov rdx, rsi
httpdemo_LBB2_32:
        cmp rax, rdx
        je httpdemo_LBB2_49
        lea rdi, [http]
        cmp byte[rdx + rdi + 4136], 0
        je httpdemo_LBB2_35
        inc rdx
        jmp httpdemo_LBB2_32
httpdemo_LBB2_35:
        lea rdi, [http]
        add rdi, rsi
        add rdi, 4136
        inc rdx
        xor r8d, r8d
httpdemo_LBB2_36:
        cmp r8, 11
        je httpdemo_LBB2_38
        mov r9b, byte[rdi + r8]
        or r9b, 32
        cmp r9b, byte[r8 + rcx]
        lea r8, [r8 + 1]
        jne httpdemo_LBB2_30
        jmp httpdemo_LBB2_36
httpdemo_LBB2_57:
        xor r14d, r14d
        mov byte[rcx + rdx], r14b
        cmp r14b, byte[rax + rcx]
        sbb r14d, r14d
        jmp httpdemo_LBB2_58
httpdemo_LBB2_38:
        lea rax, [http]
        add rax, rsi
        add rax, 4148
httpdemo_LBB2_39:
        movzx ecx, byte[rax - 1]
        cmp ecx, 9
        je httpdemo_LBB2_61
        cmp ecx, 32
        jne httpdemo_LBB2_41
httpdemo_LBB2_61:
        inc rax
        jmp httpdemo_LBB2_39
httpdemo_LBB2_41:
        xor edx, edx
        push 1
        pop rdi
        lea rsi, [cookie]
        xor r8d, r8d
httpdemo_LBB2_42:
        test cl, cl
        je httpdemo_LBB2_48
        movzx r9d, cl
        cmp r9d, 59
        je httpdemo_LBB2_48
        cmp rdx, 1022
        ja httpdemo_LBB2_49
        lea r9d, [rcx - 127]
        cmp r9b, -95
        jb httpdemo_LBB2_49
        cmp cl, 61
        mov r9d, r8d
        cmove r9d, edi
        test rdx, rdx
        cmovne r8d, r9d
        mov byte[rdx + rsi], cl
        inc rdx
        mov cl, byte[rax]
        inc rax
        jmp httpdemo_LBB2_42
httpdemo_LBB2_48:
        mov byte[rdx + rsi], 0
        xor r14d, r14d
        test r8d, r8d
        jne httpdemo_LBB2_58
httpdemo_LBB2_49:
        mov r14d, r10d
        jmp httpdemo_LBB2_58
httpdemo_LBB2_47:
        mov byte[cookie], 0
        xor r14d, r14d
        jmp httpdemo_LBB2_58
append_string:
        push rbp
        mov rbp, rsp
        mov rax, rdi
httpdemo_LBB3_1:
        mov cl, byte[rsi]
        test cl, cl
        je httpdemo_LBB3_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp httpdemo_LBB3_1
httpdemo_LBB3_3:
        pop rbp
        ret
httpdemo_L_str:
        db 72,84,84,80,32,80,79,83,84,0
httpdemo_L_str_1:
        db 104,116,116,112,58,47,47,112,97,115,116,101,46,107,111,108,105,98,114,105,111,115,46,111,114,103,47,0
httpdemo_L_str_2:
        db 71,101,116,116,105,110,103,32,115,101,115,115,105,111,110,46,46,46,0
httpdemo_L_str_3:
        db 80,111,115,116,105,110,103,32,102,111,114,109,46,46,46,0
httpdemo_L_str_4:
        db 80,97,115,116,101,32,102,97,105,108,101,100,33,0
httpdemo_L_str_5:
        db 67,111,111,107,105,101,58,32,0
httpdemo_L_str_6:
        db 13,10,0
        align 16
headers:
        db 67,111,110,116,101,110,116,45,84,121,112,101,58,32,97,112,112,108,105,99,97,116,105,111,110,47,120,45,119,119,119,45,102,111,114,109,45,117,114,108,101,110,99,111,100,101,100,13,10,67,111,110,116,101,110,116,45,76,101,110,103,116,104,58,32,53,53,13,10,13,10,0
        align 16
body:
        db 99,111,100,101,61,116,101,115,116,43,102,114,111,109,43,75,111,108,105,98,114,105,79,83,43,50,37,48,68,37,48,65,38,108,97,110,103,117,97,103,101,61,116,101,120,116,38,119,101,98,112,97,103,101,61,0
httpdemo_L_str_7:
        db 115,101,116,45,99,111,111,107,105,101,58,0
virtual at app_data
        align 16
result:
        rb 4096
        align 4
screen:
        rb 183048
        align 8
http:
        rb 36904
        align 16
cookie:
        rb 1024
        align 4
notify.notice:
        rb 140
assert $ <= 0x1007ef000
end virtual
