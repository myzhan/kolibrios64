; Generated native x86-64 assembly.
lib_init:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
inet_addr:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [rbp - 12]
        mov rsi, rbx
        call address
        xor ecx, ecx
        cmp eax, 1
        sbb ecx, ecx
        or ecx, dword[rbx]
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop rbp
        ret
address:
        test rdi, rdi
        je net_LBB2_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor r9d, r9d
        push 10
        pop r10
        xor ecx, ecx
net_LBB2_4:
        cmp byte[rdi], 48
        jne net_LBB2_5
        mov al, byte[rdi + 1]
        and al, -33
        xor edx, edx
        cmp al, 88
        sete dl
        lea rdi, [rdi + 2*rdx]
        lea ebx, [8*rdx + 8]
        jmp net_LBB2_7
net_LBB2_5:
        mov ebx, r10d
net_LBB2_7:
        inc rdi
        mov al, 1
        xor r11d, r11d
net_LBB2_8:
        movzx r14d, byte[rdi - 1]
        test r14d, r14d
        je net_LBB2_18
        cmp r14d, 46
        je net_LBB2_18
        lea eax, [r14 - 48]
        cmp al, 9
        ja net_LBB2_12
        add r14d, -48
        jmp net_LBB2_15
net_LBB2_12:
        or r14d, 32
        lea eax, [r14 - 97]
        cmp eax, 5
        ja net_LBB2_13
        add r14d, -87
net_LBB2_15:
        cmp r14d, ebx
        jae net_LBB2_13
        mov eax, r14d
        not eax
        xor r8d, r8d
        xor edx, edx
        div ebx
        cmp r11d, eax
        ja net_LBB2_22
        imul r11d, ebx
        add r14d, r11d
        inc rdi
        xor eax, eax
        mov r11d, r14d
        jmp net_LBB2_8
net_LBB2_18:
        xor r8d, r8d
        test al, 1
        jne net_LBB2_22
        test r14d, r14d
        je net_LBB2_20
        cmp ecx, 3
        je net_LBB2_22
        cmp r11d, 255
        ja net_LBB2_22
        lea edx, [rcx + 1]
        shl ecx, 3
        mov al, 24
        sub al, cl
        mov ecx, eax
        shl r11d, cl
        or r9d, r11d
        mov ecx, edx
        jmp net_LBB2_4
net_LBB2_1:
        xor r8d, r8d
        jmp net_LBB2_2
net_LBB2_13:
        xor r8d, r8d
net_LBB2_22:
        pop rbx
        pop r14
        pop rbp
net_LBB2_2:
        mov eax, r8d
        ret
net_LBB2_20:
        shl ecx, 3
        push -1
        pop rax
        shr eax, cl
        cmp r11d, eax
        ja net_LBB2_22
        or r11d, r9d
        bswap r11d
        mov dword[rsi], r11d
        push 1
        pop r8
        jmp net_LBB2_22
inet_ntoa:
        push rbp
        mov rbp, rsp
        lea rcx, [buffer]
        push 4
        pop rax
        mov dl, 100
        mov sil, 10
        mov r8d, eax
net_LBB3_1:
        sub r8d, 1
        jb net_LBB3_9
        cmp eax, 4
        je net_LBB3_4
        mov byte[rcx], 46
        inc rcx
net_LBB3_4:
        movzx eax, dil
        cmp eax, 100
        jb net_LBB3_6
        movzx eax, dil
        div dl
        or al, 48
        mov byte[rcx], al
        inc rcx
        jmp net_LBB3_7
net_LBB3_6:
        cmp eax, 10
        jb net_LBB3_8
net_LBB3_7:
        movzx eax, dil
        div sil
        movzx eax, al
        div sil
        movzx eax, ah
        or al, 48
        mov byte[rcx], al
        inc rcx
net_LBB3_8:
        movzx eax, dil
        div sil
        movzx eax, ah
        or al, 48
        mov byte[rcx], al
        inc rcx
        shr edi, 8
        mov eax, r8d
        jmp net_LBB3_1
net_LBB3_9:
        mov byte[rcx], 0
        lea rax, [buffer]
        pop rbp
        ret
freeaddrinfo:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rdx, rdi
        push 10
        pop rbx
        push 49
        pop r14
net_LBB4_1:
        test rdx, rdx
        je net_LBB4_3
        mov r15, qword[rdx + 40]
        mov rdi, rbx
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdx, r15
        jmp net_LBB4_1
net_LBB4_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
getaddrinfo_abort:
        test rdi, rdi
        je net_LBB5_4
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov edx, dword[rdi + 28]
        test rdx, rdx
        je net_LBB5_3
        push 13
        pop rdi
        mov esi, 190
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and dword[rbx + 28], 0
net_LBB5_3:
        add rsp, 8
        pop rbx
        pop rbp
net_LBB5_4:
        ret
getaddrinfo_start:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, r8
        mov r15, rcx
        test rcx, rcx
        je net_LBB6_2
        and qword[r15], 0
net_LBB6_2:
        test rbx, rbx
        je net_LBB6_5
        and dword[rbx + 28], 0
        push 3
        pop r14
        test rdx, rdx
        je net_LBB6_7
        mov r13d, dword[rdx]
        mov dword[rbx + 16], r13d
        test r13d, -1040
        je net_LBB6_8
        jmp net_LBB6_40
net_LBB6_5:
        push 12
net_LBB6_6:
        pop r14
        jmp net_LBB6_40
net_LBB6_7:
        and dword[rbx + 16], 0
        xor r13d, r13d
net_LBB6_8:
        test rdi, rdi
        sete al
        mov ecx, r13d
        and ecx, 2
        shr ecx, 1
        test al, cl
        jne net_LBB6_40
        push 8
        pop rax
        mov rcx, rdi
        or rcx, rsi
        je net_LBB6_39
        test rdx, rdx
        je net_LBB6_16
        test dword[rdx + 4], -3
        jne net_LBB6_24
        mov ecx, dword[rdx + 8]
        mov edx, dword[rdx + 12]
        test ecx, ecx
        sete r8b
        test edx, edx
        setne r9b
        and r9b, r8b
        push 10
        pop r14
        cmp r9b, 1
        jne net_LBB6_25
        cmp edx, 6
        je net_LBB6_28
        cmp edx, 17
        jne net_LBB6_41
        push 2
        pop rcx
        jmp net_LBB6_17
net_LBB6_16:
        xor ecx, ecx
net_LBB6_17:
        or dword[rbx + 24], -1
        mov dword[rbx + 20], ecx
        test rsi, rsi
        je net_LBB6_30
        mov dl, byte[rsi]
        test dl, dl
        je net_LBB6_39
        inc rsi
        xor ecx, ecx
net_LBB6_20:
        test dl, dl
        je net_LBB6_29
        movzx edx, dl
        add edx, -48
        cmp edx, 9
        ja net_LBB6_39
        imul ecx, ecx, 10
        add ecx, edx
        cmp ecx, 65536
        jge net_LBB6_39
        mov dl, byte[rsi]
        inc rsi
        jmp net_LBB6_20
net_LBB6_24:
        push 5
        jmp net_LBB6_6
net_LBB6_25:
        cmp ecx, 2
        ja net_LBB6_40
        test edx, edx
        je net_LBB6_17
        cmp ecx, 1
        jne net_LBB6_48
net_LBB6_28:
        push 6
        pop r8
        push 1
        pop rcx
        jmp net_LBB6_49
net_LBB6_29:
        mov dword[rbx + 24], ecx
net_LBB6_30:
        xor eax, eax
        test r13b, 1
        mov ecx, 16777343
        cmovne ecx, eax
        mov dword[rbp - 44], ecx
        test rdi, rdi
        je net_LBB6_35
        lea rcx, [rbx + 32]
        xor r12d, r12d
        push 8
        pop r14
net_LBB6_32:
        mov al, byte[rdi + r12]
        test al, al
        je net_LBB6_36
        cmp r12d, 253
        je net_LBB6_40
        mov byte[rbx + r12 + 32], al
        inc r12
        jmp net_LBB6_32
net_LBB6_35:
        lea rdx, [rbp - 44]
        push 1
        pop rcx
        mov rdi, rbx
        mov rsi, r15
        xor r8d, r8d
        jmp net_LBB6_38
net_LBB6_36:
        mov qword[rbp - 56], rcx
        mov byte[rbx + r12 + 32], 0
        lea rsi, [rbp - 44]
        call address
        test eax, eax
        je net_LBB6_42
        lea rdx, [rbp - 44]
        push 1
        pop rcx
        mov rdi, rbx
        mov rsi, r15
        mov r8, qword[rbp - 56]
net_LBB6_38:
        call generate
net_LBB6_39:
        mov r14d, eax
net_LBB6_40:
        mov eax, r14d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
net_LBB6_41:
        push 9
        jmp net_LBB6_6
net_LBB6_42:
        test r13b, 4
        mov rdi, qword[rbp - 56]
        jne net_LBB6_40
        test r12d, r12d
        je net_LBB6_46
        dec r12d
        cmp byte[rdi + r12], 46
        jne net_LBB6_46
        mov byte[rdi + r12], 0
net_LBB6_46:
        lea rsi, [net_L_str]
        mov r12, rdi
        call equal
        test eax, eax
        je net_LBB6_50
        lea rdx, [rbp - 44]
        mov dword[rdx], 16777343
        push 1
        pop rcx
        mov rdi, rbx
        mov rsi, r15
        mov r8, r12
        jmp net_LBB6_38
net_LBB6_48:
        push 17
        pop r8
net_LBB6_49:
        cmp edx, r8d
        je net_LBB6_17
        jmp net_LBB6_40
net_LBB6_50:
        lea r15, [rbx + 286]
        mov eax, 286
net_LBB6_51:
        cmp rax, 298
        je net_LBB6_53
        mov byte[rbx + rax], 0
        inc rax
        jmp net_LBB6_51
net_LBB6_53:
        mov al, 1
        mov byte[rbx + 291], al
        mov byte[rbx + 288], al
        push 12
        pop rcx
        xor eax, eax
net_LBB6_54:
        lea rdx, [rax + 13]
        movzx esi, byte[r12 + rax]
        cmp esi, 46
        je net_LBB6_56
        test esi, esi
        jne net_LBB6_62
net_LBB6_56:
        lea edi, [rcx + 1]
        cmp edx, edi
        je net_LBB6_40
        lea r8d, [rcx + 64]
        cmp edx, r8d
        ja net_LBB6_40
        mov edi, edi
        cmp byte[r15 + rdi], 45
        je net_LBB6_40
        lea edi, [rax + 12]
        cmp byte[r15 + rdi], 45
        je net_LBB6_40
        mov edi, ecx
        neg dil
        movzx edi, dil
        add edi, eax
        add dil, 12
        mov ecx, ecx
        mov byte[r15 + rcx], dil
        test sil, sil
        je net_LBB6_65
        mov ecx, edx
        jmp net_LBB6_64
net_LBB6_62:
        lea edi, [rsi - 127]
        cmp dil, -94
        jb net_LBB6_40
        mov edx, edx
        mov byte[r15 + rdx], sil
net_LBB6_64:
        inc rax
        jmp net_LBB6_54
net_LBB6_65:
        lea ecx, [rax + 13]
        lea edx, [rax + 14]
        xor esi, esi
        mov byte[rbx + rcx + 286], sil
        lea ecx, [rax + 15]
        mov byte[rbx + rdx + 286], sil
        lea edx, [rax + 16]
        mov dil, 1
        mov byte[rbx + rcx + 286], dil
        lea ecx, [rax + 17]
        mov byte[rbx + rdx + 286], sil
        add eax, 18
        mov byte[rbx + rcx + 286], dil
        mov dword[rbx + 12], eax
        push 13
        pop rdi
        push 25
        pop rsi
        lea r14, [rbp - 80]
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        sets cl
        mov eax, dword[r14 + 12]
        test eax, eax
        sete dl
        or dl, cl
        push 2
        pop r14
        jne net_LBB6_40
        mov dword[rbx + 8], eax
        push 13
        pop rdi
        mov esi, 187
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle net_LBB6_40
        mov r12, rdx
        mov dword[rbx + 28], eax
        call ticks
        xor r12d, eax
        rol r12w, 8
        mov word[rbx + 286], r12w
        add rax, 500
        mov qword[rbx], rax
        mov edx, dword[rbx + 8]
        mov esi, dword[rbx + 12]
        mov ecx, dword[rbx + 28]
        mov rdi, r15
        call dns_send
        test rax, rax
        js net_LBB6_69
        push -1
        jmp net_LBB6_6
net_LBB6_69:
        mov rdi, rbx
        call getaddrinfo_abort
        jmp net_LBB6_40
generate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 88], r8
        mov qword[rbp - 96], rdx
        mov qword[rbp - 56], rsi
        test rsi, rsi
        je net_LBB7_1
        mov r12, rdi
        mov edx, dword[rdi + 20]
        mov eax, edx
        mov dword[rbp - 44], edx
        test edx, edx
        jne net_LBB7_4
        xor eax, eax
        cmp dword[r12 + 24], 0
        setns al
        lea edx, [rax + rax]
        mov dword[rbp - 44], edx
net_LBB7_4:
        mov ecx, ecx
        xor edx, edx
        mov r13, qword[rbp - 56]
        mov qword[rbp - 80], rax
        mov qword[rbp - 72], rcx
net_LBB7_5:
        cmp rdx, rcx
        je net_LBB7_1
        mov qword[rbp - 64], rdx
        mov r15d, eax
net_LBB7_7:
        cmp r15d, dword[rbp - 44]
        ja net_LBB7_17
        mov edx, 320
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle net_LBB7_9
        mov r14, rax
        and qword[rax + 40], 0
        and qword[rax + 24], 0
        lea rbx, [rax + 40]
        mov eax, dword[r12 + 16]
        mov dword[r14], eax
        mov dword[r14 + 4], 2
        cmp r15d, 2
        mov eax, 0
        push 17
        pop rcx
        cmove eax, ecx
        mov dword[r14 + 8], r15d
        cmp r15d, 1
        push 6
        pop rcx
        cmove eax, ecx
        mov dword[r14 + 12], eax
        mov dword[r14 + 16], 16
        lea rax, [r14 + 48]
        mov qword[r14 + 32], rax
        mov word[r14 + 48], 2
        mov rax, qword[rbp - 96]
        mov rcx, qword[rbp - 64]
        mov eax, dword[rax + 4*rcx]
        mov dword[r14 + 52], eax
        mov eax, dword[r12 + 24]
        mov ecx, eax
        rol cx, 8
        test eax, eax
        mov eax, 0
        cmovs ecx, eax
        mov word[r14 + 50], cx
        push 56
        pop rax
net_LBB7_12:
        cmp rax, 64
        je net_LBB7_13
        mov byte[r14 + rax], 0
        inc rax
        jmp net_LBB7_12
net_LBB7_13:
        cmp r13, qword[rbp - 56]
        jne net_LBB7_16
        test byte[r12 + 16], 2
        je net_LBB7_16
        mov rdi, r14
        add rdi, 64
        mov qword[r14 + 24], rdi
        mov rsi, qword[rbp - 88]
        call copy
net_LBB7_16:
        mov qword[r13], r14
        inc r15d
        mov r13, rbx
        jmp net_LBB7_7
net_LBB7_17:
        mov rdx, qword[rbp - 64]
        inc rdx
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 72]
        jmp net_LBB7_5
net_LBB7_9:
        mov rbx, qword[rbp - 56]
        mov rdi, qword[rbx]
        call freeaddrinfo
        and qword[rbx], 0
        push 6
        pop rax
        jmp net_LBB7_10
net_LBB7_1:
        xor eax, eax
net_LBB7_10:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
net_LBB8_1:
        movsx eax, byte[rdi + rcx]
        test eax, eax
        je net_LBB8_5
        lea edx, [rax - 65]
        lea r8d, [rax + 32]
        cmp edx, 26
        cmovae r8d, eax
        movsx eax, byte[rsi + rcx]
        lea edx, [rax - 65]
        lea r9d, [rax + 32]
        cmp edx, 26
        cmovae r9d, eax
        cmp r8d, r9d
        jne net_LBB8_3
        inc rcx
        jmp net_LBB8_1
net_LBB8_5:
        xor eax, eax
        cmp byte[rsi + rcx], 0
        sete al
        jmp net_LBB8_6
net_LBB8_3:
        xor eax, eax
net_LBB8_6:
        pop rbp
        ret
ticks:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        mov esi, 164
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rax, rdx
        pop rbp
        ret
getaddrinfo_process:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 3560
        mov r14, rsi
        mov rbx, rdi
        test rsi, rsi
        je net_LBB10_2
        and qword[r14], 0
net_LBB10_2:
        push 12
        pop rax
        test rbx, rbx
        je net_LBB10_7
        cmp dword[rbx + 28], 0
        je net_LBB10_7
        call ticks
        push 2
        pop r12
        cmp rax, qword[rbx]
        js net_LBB10_6
net_LBB10_5:
        mov rdi, rbx
        call getaddrinfo_abort
        mov eax, r12d
        jmp net_LBB10_7
net_LBB10_6:
        mov esi, dword[rbx + 8]
        mov edx, dword[rbx + 28]
        lea rdi, [rbp - 3088]
        call dns_receive
        mov r15, rax
        push -1
        pop rax
        cmp r15, -12
        jne net_LBB10_8
net_LBB10_7:
        add rsp, 3560
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
net_LBB10_8:
        lea rcx, [r15 - 1]
        cmp rcx, 1471
        ja net_LBB10_5
        mov r13d, dword[rbx + 12]
        cmp r13d, r15d
        ja net_LBB10_7
        movzx ecx, word[rbp - 3088]
        rol cx, 8
        movzx ecx, cx
        movzx edx, word[rbx + 286]
        rol dx, 8
        movzx edx, dx
        cmp ecx, edx
        jne net_LBB10_7
        mov cl, byte[rbp - 3086]
        cmp cl, -121
        jg net_LBB10_7
        movzx edx, word[rbp - 3084]
        rol dx, 8
        cmp dx, 1
        jne net_LBB10_7
        mov edx, 298
net_LBB10_14:
        lea rsi, [rdx - 286]
        cmp rsi, r13
        jae net_LBB10_16
        mov sil, byte[rbp + rdx - 3374]
        cmp sil, byte[rbx + rdx]
        lea rdx, [rdx + 1]
        je net_LBB10_14
        jmp net_LBB10_7
net_LBB10_16:
        test cl, 2
        jne net_LBB10_33
        movzx eax, byte[rbp - 3085]
        and eax, 15
        je net_LBB10_20
        cmp eax, 3
        jne net_LBB10_35
net_LBB10_19:
        push 8
        jmp net_LBB10_34
net_LBB10_20:
        lea rsi, [rbx + 32]
        lea rdi, [rbp - 592]
        call copy
        lea rax, [rbp - 3088]
        movzx eax, word[rax + 6]
        rol ax, 8
        movzx ecx, ax
        xor r8d, r8d
        push 4
        pop r12
net_LBB10_21:
        mov dword[rbp - 56], r8d
        mov eax, r8d
        mov qword[rbp - 72], rax
        sub ecx, 1
        mov dword[rbp - 64], ecx
        jb net_LBB10_36
        lea rdi, [rbp - 3088]
        mov esi, r15d
        mov edx, r13d
        lea rcx, [rbp - 336]
        call decode
        test eax, eax
        je net_LBB10_5
        lea edx, [rax + 10]
        cmp edx, r15d
        ja net_LBB10_5
        mov esi, eax
        movzx ecx, word[rbp + rsi - 3080]
        rol cx, 8
        movzx ecx, cx
        add ecx, edx
        cmp ecx, r15d
        ja net_LBB10_5
        movzx edi, word[rbp + rsi - 3086]
        rol di, 8
        cmp di, 1
        jne net_LBB10_31
        movzx esi, word[rbp + rsi - 3088]
        rol si, 8
        movzx edi, si
        mov r8d, edi
        and r8d, -5
        cmp r8d, 1
        jne net_LBB10_31
        mov r8d, dword[rbp - 56]
        cmp r8d, 128
        je net_LBB10_33
        add eax, 14
        cmp ecx, eax
        je net_LBB10_30
        cmp edi, 1
        je net_LBB10_5
net_LBB10_30:
        inc r8d
        mov rax, qword[rbp - 72]
        mov word[rbp + 8*rax - 1616], r13w
        mov word[rbp + 8*rax - 1614], si
        mov word[rbp + 8*rax - 1612], dx
        mov word[rbp + 8*rax - 1610], cx
        jmp net_LBB10_32
net_LBB10_31:
        mov r8d, dword[rbp - 56]
net_LBB10_32:
        mov r13d, ecx
        mov ecx, dword[rbp - 64]
        jmp net_LBB10_21
net_LBB10_33:
        push 14
        jmp net_LBB10_34
net_LBB10_35:
        push 4
net_LBB10_34:
        pop r12
        jmp net_LBB10_5
net_LBB10_36:
        mov qword[rbp - 80], 0
net_LBB10_37:
        xor r13d, r13d
        mov rax, qword[rbp - 72]
net_LBB10_38:
        cmp rax, r13
        je net_LBB10_45
        cmp word[rbp + 8*r13 - 1614], 5
        jne net_LBB10_42
        movzx eax, word[rbp + 8*r13 - 1612]
        mov dword[rbp - 44], eax
        movzx eax, word[rbp + 8*r13 - 1610]
        mov dword[rbp - 64], eax
        movzx edx, word[rbp + 8*r13 - 1616]
        lea rdi, [rbp - 3088]
        mov esi, r15d
        lea rcx, [rbp - 336]
        call decode
        test eax, eax
        je net_LBB10_5
        lea rdi, [rbp - 336]
        lea rsi, [rbp - 592]
        call equal
        test eax, eax
        mov rax, qword[rbp - 72]
        jne net_LBB10_43
net_LBB10_42:
        inc r13
        jmp net_LBB10_38
net_LBB10_43:
        mov rax, qword[rbp - 80]
        cmp eax, dword[rbp - 56]
        je net_LBB10_5
        lea rdi, [rbp - 3088]
        mov esi, r15d
        mov edx, dword[rbp - 44]
        lea rcx, [rbp - 592]
        call decode
        mov rcx, qword[rbp - 80]
        inc ecx
        mov qword[rbp - 80], rcx
        cmp eax, dword[rbp - 64]
        je net_LBB10_37
        jmp net_LBB10_5
net_LBB10_45:
        xor ecx, ecx
        lea r13, [rbp - 336]
        push 4
        pop r12
        mov dword[rbp - 44], 0
net_LBB10_46:
        cmp rax, rcx
        je net_LBB10_53
        cmp word[rbp + 8*rcx - 1614], 1
        jne net_LBB10_52
        movzx eax, word[rbp + 8*rcx - 1612]
        mov qword[rbp - 64], rax
        mov qword[rbp - 56], rcx
        movzx edx, word[rbp + 8*rcx - 1616]
        lea rdi, [rbp - 3088]
        mov esi, r15d
        mov rcx, r13
        call decode
        test eax, eax
        je net_LBB10_5
        mov rdi, r13
        lea rsi, [rbp - 592]
        call equal
        test eax, eax
        je net_LBB10_51
        mov rax, qword[rbp - 64]
        mov eax, dword[rbp + rax - 3088]
        mov edx, dword[rbp - 44]
        mov ecx, edx
        inc edx
        mov dword[rbp - 44], edx
        mov dword[rbp + 4*rcx - 3600], eax
net_LBB10_51:
        mov rax, qword[rbp - 72]
        lea r13, [rbp - 336]
        mov rcx, qword[rbp - 56]
net_LBB10_52:
        inc rcx
        jmp net_LBB10_46
net_LBB10_53:
        cmp dword[rbp - 44], 0
        je net_LBB10_19
        lea rdx, [rbp - 3600]
        lea r8, [rbp - 592]
        mov rdi, rbx
        mov rsi, r14
        mov ecx, dword[rbp - 44]
        call generate
        mov r12d, eax
        jmp net_LBB10_5
getaddrinfo:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 568
        mov rbx, rcx
        lea r14, [rbp - 600]
        mov r8, r14
        call getaddrinfo_start
        push 10
        pop r15
        push 4
        pop r12
        push 1
        pop r13
net_LBB11_1:
        test eax, eax
        jns net_LBB11_3
        mov rdi, r15
        mov rsi, r12
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, r14
        mov rsi, rbx
        call getaddrinfo_process
        jmp net_LBB11_1
net_LBB11_3:
        add rsp, 568
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        xor eax, eax
net_LBB12_1:
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        test cl, cl
        jne net_LBB12_1
        pop rbp
        ret
decode:
        push rbp
        mov rbp, rsp
        push rbx
        xor r8d, r8d
        xor r10d, r10d
net_LBB13_1:
        mov r11d, edx
net_LBB13_2:
        xor eax, eax
        cmp r11d, esi
        jae net_LBB13_5
        mov edx, r11d
        movzx r9d, byte[rdi + rdx]
        inc rdx
        mov ebx, r10d
        test r9d, r9d
        je net_LBB13_4
        cmp r9b, -64
        jae net_LBB13_7
        cmp r9b, 63
        ja net_LBB13_5
        lea r11d, [rdx + r9]
        cmp r11d, esi
        ja net_LBB13_5
        xor eax, eax
        mov r11d, 0
        test r10d, r10d
        je net_LBB13_15
        inc r10d
        mov byte[rcx + rbx], 46
        mov r11d, r10d
net_LBB13_15:
        lea r10d, [r11 + r9]
        cmp r10d, 253
        ja net_LBB13_5
net_LBB13_16:
        sub r9d, 1
        jb net_LBB13_17
        mov r10d, edx
        mov r10b, byte[rdi + r10]
        cmp r10b, 46
        je net_LBB13_5
        lea ebx, [r10 - 33]
        cmp bl, 93
        ja net_LBB13_5
        inc edx
        mov ebx, r11d
        inc r11d
        mov byte[rcx + rbx], r10b
        jmp net_LBB13_16
net_LBB13_17:
        mov r10d, r11d
        mov r11d, edx
        jmp net_LBB13_2
net_LBB13_7:
        cmp edx, esi
        je net_LBB13_5
        and r9d, 63
        shl r9d, 8
        movzx edx, byte[rdi + rdx]
        or edx, r9d
        cmp edx, 12
        jb net_LBB13_5
        cmp edx, r11d
        jae net_LBB13_5
        lea eax, [r11 + 2]
        test r8d, r8d
        cmove r8d, eax
        mov esi, r11d
        jmp net_LBB13_1
net_LBB13_4:
        mov byte[rcx + rbx], 0
        test r8d, r8d
        cmovne edx, r8d
        mov eax, edx
net_LBB13_5:
        pop rbx
        pop rbp
        ret
net_L_str:
        db 108,111,99,97,108,104,111,115,116,0
virtual at image_end
        align 16
buffer:
        rb 16
assert $ - image_end <= 4096
end virtual
