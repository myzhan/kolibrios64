; Generated native x86-64 assembly.
demo_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        lea rdx, [bgi_L_str]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        push 1
        pop r15
        test rax, rax
        jle bgi_LBB0_131
        mov rbx, rax
        lea rcx, [bgi_L_str_1]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov qword[open], rax
        test rax, rax
        jle bgi_LBB0_131
        lea rcx, [bgi_L_str_2]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov qword[close], rax
        test rax, rax
        jle bgi_LBB0_131
        lea rcx, [bgi_L_str_3]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov qword[bind], rax
        test rax, rax
        jle bgi_LBB0_131
        lea rcx, [bgi_L_str_4]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov qword[pen_color], rax
        test rax, rax
        jle bgi_LBB0_131
        lea rcx, [bgi_L_str_5]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov qword[brush_color], rax
        test rax, rax
        jle bgi_LBB0_131
        lea rcx, [bgi_L_str_6]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov qword[line], rax
        test rax, rax
        jle bgi_LBB0_131
        lea rcx, [bgi_L_str_7]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov qword[move_to], rax
        test rax, rax
        jle bgi_LBB0_131
        lea rcx, [bgi_L_str_8]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov qword[line_to], rax
        test rax, rax
        jle bgi_LBB0_131
        lea rcx, [bgi_L_str_9]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov qword[fillrect], rax
        test rax, rax
        jle bgi_LBB0_131
        push 10
        pop rdi
        push 48
        pop rsi
        mov edx, 1363200
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov qword[frame], rax
        push 1
        pop r15
        mov edi, r15d
        call qword[open]
        mov qword[ctx], rax
        mov rsi, qword[frame]
        test rsi, rsi
        setg cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne bgi_LBB0_131
        mov rdi, rax
        mov edx, 710
        mov ecx, 480
        call qword[bind]
        test eax, eax
        je bgi_LBB0_131
        mov qword[rbp - 72], rbx
        lea r13, [bgi_L_str_10]
        lea r15, [fonts+52]
        lea r12, [fonts+63]
        xor eax, eax
        lea rbx, [bgi_L_str_11]
bgi_LBB0_13:
        cmp rax, 11
        je bgi_LBB0_58
        mov qword[rbp - 48], rax
        imul rax, rax, 72
        lea rcx, [fonts]
        lea rdx, [rcx + rax]
        mov qword[rbp - 80], rdx
        lea rdx, [rax + rcx]
        add rdx, 52
        xor eax, eax
bgi_LBB0_15:
        cmp rax, 20
        je bgi_LBB0_16
        mov cl, byte[rax + rbx]
        mov byte[r15 + rax], cl
        inc rax
        jmp bgi_LBB0_15
bgi_LBB0_16:
        xor r14d, r14d
bgi_LBB0_17:
        cmp r14, 4
        je bgi_LBB0_18
        mov al, byte[r13 + r14]
        mov byte[r12 + r14], al
        inc r14
        jmp bgi_LBB0_17
bgi_LBB0_18:
        push 10
        pop rdi
        push 51
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        test rax, rax
        jle bgi_LBB0_57
        lea rcx, [rdx - 131073]
        cmp rcx, -131057
        jb bgi_LBB0_56
        cmp word[rax], 19280
        jne bgi_LBB0_56
        cmp word[rax + 2], 2056
        jne bgi_LBB0_56
        mov ecx, 256
        cmp rdx, rcx
        mov esi, 256
        cmovb rsi, rdx
        push 4
        pop rcx
bgi_LBB0_23:
        cmp rsi, rcx
        je bgi_LBB0_27
        cmp byte[rax + rcx], 26
        je bgi_LBB0_25
        inc rcx
        jmp bgi_LBB0_23
bgi_LBB0_27:
        cmp rdx, 255
        jbe bgi_LBB0_28
        jmp bgi_LBB0_56
bgi_LBB0_25:
        mov rsi, rcx
bgi_LBB0_28:
        lea ecx, [rsi + 9]
        cmp rdx, rcx
        jae bgi_LBB0_29
bgi_LBB0_56:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, rax
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
bgi_LBB0_57:
        add r13, r14
        mov rax, qword[rbp - 48]
        inc rax
        add r15, 72
        add r12, 72
        jmp bgi_LBB0_13
bgi_LBB0_29:
        movzx r8d, word[rax + rsi + 1]
        cmp ecx, r8d
        ja bgi_LBB0_56
        movzx edi, word[rax + rsi + 7]
        cmp di, 16
        jb bgi_LBB0_56
        movzx ecx, di
        lea r9d, [rcx + r8]
        cmp rdx, r9
        jb bgi_LBB0_56
        add rsi, rax
        xor edx, edx
bgi_LBB0_33:
        cmp rdx, 4
        je bgi_LBB0_35
        movzx r9d, byte[rsi + rdx + 3]
        movsx r10d, byte[r12 + rdx]
        inc rdx
        cmp r9d, r10d
        je bgi_LBB0_33
        jmp bgi_LBB0_56
bgi_LBB0_35:
        cmp byte[rax + r8], 43
        jne bgi_LBB0_56
        mov r9, rax
        add r9, r8
        movzx r8d, word[r9 + 1]
        test r8d, r8d
        je bgi_LBB0_56
        movzx esi, byte[r9 + 4]
        lea edx, [rsi + r8]
        cmp edx, 256
        ja bgi_LBB0_56
        movzx edx, word[r9 + 5]
        lea r10d, [r8 + 2*r8]
        add r10d, 16
        cmp r10d, edx
        ja bgi_LBB0_56
        cmp dx, di
        ja bgi_LBB0_56
        mov rdi, qword[rbp - 80]
        mov dword[rdi + 36], esi
        movzx esi, byte[r9 + 8]
        mov dword[rdi + 40], esi
        mov dword[rdi + 32], r8d
        lea rsi, [r9 + 16]
        mov qword[rbp - 64], rsi
        mov qword[rdi + 8], rsi
        lea rsi, [r9 + 2*r8]
        add rsi, 16
        mov qword[rdi + 16], rsi
        mov esi, edx
        add rsi, r9
        mov qword[rdi + 24], rsi
        sub ecx, edx
        mov dword[rdi + 44], ecx
        mov edi, r8d
        xor r11d, r11d
        xor r9d, r9d
bgi_LBB0_41:
        cmp r11, rdi
        je bgi_LBB0_134
        mov rdx, qword[rbp - 64]
        movzx r8d, word[rdx + 2*r11]
        cmp ecx, r8d
        jb bgi_LBB0_56
        mov edx, r8d
        and edx, 1
        jne bgi_LBB0_56
        cmp r9d, r8d
        ja bgi_LBB0_56
        lea r9, [r11 + 1]
        mov r10d, ecx
        cmp r9, rdi
        jae bgi_LBB0_47
        mov rdx, qword[rbp - 64]
        movzx r10d, word[rdx + 2*r11 + 2]
bgi_LBB0_47:
        cmp r10d, ecx
        ja bgi_LBB0_56
        lea edx, [r8 + 4]
        cmp r10d, edx
        jb bgi_LBB0_56
        mov edx, r10d
        and edx, 1
        jne bgi_LBB0_56
        xor edx, edx
bgi_LBB0_51:
        lea r11d, [r8 + rdx]
        cmp r11d, r10d
        jae bgi_LBB0_54
        mov r11d, r11d
        movzx r11d, word[rsi + r11]
        test r11w, -32640
        je bgi_LBB0_54
        add edx, 2
        jmp bgi_LBB0_51
bgi_LBB0_54:
        test edx, edx
        je bgi_LBB0_56
        sub r10d, r8d
        mov r11, r9
        mov r9d, r8d
        cmp r10d, edx
        jne bgi_LBB0_41
        jmp bgi_LBB0_56
bgi_LBB0_134:
        mov rdx, qword[rbp - 80]
        mov qword[rdx], rax
        movsxd rax, dword[loaded]
        lea ecx, [rax + 4]
        mov dword[rdx + 48], ecx
        lea ecx, [rax + 1]
        mov dword[loaded], ecx
        lea rcx, [selection]
        mov rdx, qword[rbp - 48]
        mov dword[rcx + 4*rax], edx
        jmp bgi_LBB0_57
bgi_LBB0_58:
        call reset
        push 13
        pop r15
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, r15
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        push 31
        pop rsi
        mov edx, 31457990
        mov ecx, 6553610
        mov rdi, r15
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        test rax, rax
        mov r14, qword[rbp - 72]
        push 1
        pop r15
        js bgi_LBB0_131
        push 13
        pop r12
        mov esi, 164
        mov rdi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        add rdx, 300
        mov qword[rbp - 48], rdx
bgi_LBB0_60:
        mov rdi, qword[ctx]
        mov esi, 2494994
        call qword[brush_color]
        mov rdi, qword[ctx]
        xor esi, esi
        xor edx, edx
        mov ecx, 709
        mov r8d, 479
        call qword[fillrect]
        mov eax, dword[page]
        cmp eax, 1
        je bgi_LBB0_65
        test eax, eax
        jne bgi_LBB0_67
        mov rbx, -418
        lea r15, [fonts]
bgi_LBB0_63:
        test rbx, rbx
        je bgi_LBB0_69
        lea rsi, [r15 + 52]
        lea ecx, [rbx + 491]
        mov rdi, r15
        mov edx, 250
        mov r8d, 12058855
        xor r9d, r9d
        call text
        add rbx, 38
        add r15, 72
        jmp bgi_LBB0_63
bgi_LBB0_65:
        cmp dword[loaded], 0
        je bgi_LBB0_69
        call help_text
        jmp bgi_LBB0_69
bgi_LBB0_67:
        cmp dword[loaded], 0
        je bgi_LBB0_69
        mov rdi, qword[ctx]
        mov esi, 4928282
        call qword[pen_color]
        mov rdi, qword[ctx]
        push 30
        pop rbx
        mov esi, ebx
        mov edx, 240
        mov ecx, 650
        mov r8d, 240
        call qword[line]
        mov rdi, qword[ctx]
        mov esi, 340
        mov edx, ebx
        mov ecx, 340
        mov r8d, 450
        call qword[line]
        movsxd rax, dword[current]
        imul rdi, rax, 72
        lea rax, [fonts]
        add rdi, rax
        lea rsi, [bgi_L_str_12]
        mov edx, 340
        mov ecx, 240
        mov r8d, 12058855
        push 1
        pop r9
        call text
bgi_LBB0_69:
        mov rdx, qword[frame]
        mov esi, 154
        mov ecx, 46531040
        mov rdi, r12
        xor r8d, r8d
        push 32
        pop r9
        call native_call
        mov eax, dword[page]
        cmp eax, 1
        jne bgi_LBB0_70
        cmp dword[loaded], 0
        mov rbx, qword[rbp - 48]
        jne bgi_LBB0_73
        call help_text
        mov eax, dword[page]
        jmp bgi_LBB0_73
bgi_LBB0_70:
        mov rbx, qword[rbp - 48]
bgi_LBB0_73:
        test eax, eax
        jne bgi_LBB0_84
        lea rdi, [bgi_L_str_13]
        push 10
        pop rsi
        push 30
        pop rbx
        mov edx, ebx
        mov ecx, 7209207
        call pixel_text
        lea rdi, [bgi_L_str_14]
        push 95
        pop rsi
        mov edx, ebx
        mov ecx, 7209207
        call pixel_text
        lea rdi, [bgi_L_str_15]
        mov esi, 180
        mov edx, ebx
        mov ecx, 7209207
        call pixel_text
        lea rdi, [bgi_L_str_16]
        mov esi, 265
        mov edx, ebx
        mov ecx, 7209207
        call pixel_text
        lea rbx, [fonts+63]
        xor r12d, r12d
bgi_LBB0_75:
        cmp r12, 11
        je bgi_LBB0_83
        imul rax, r12, 72
        lea rcx, [fonts]
        lea r14, [rcx + rax]
        lea r13, [rax + rcx]
        add r13, 52
        xor eax, eax
bgi_LBB0_77:
        cmp rax, 4
        je bgi_LBB0_78
        mov cl, byte[rbx + rax]
        mov byte[rbp + rax - 53], cl
        inc rax
        jmp bgi_LBB0_77
bgi_LBB0_78:
        mov byte[rbp - 49], 0
        mov eax, dword[r14 + 48]
        lea rcx, [bgi_L_str_17]
        mov al, byte[rax + rcx]
        mov byte[rbp - 112], al
        push 1
        pop rax
bgi_LBB0_79:
        cmp rax, 8
        je bgi_LBB0_80
        mov byte[rbp + rax - 112], 48
        inc rax
        jmp bgi_LBB0_79
bgi_LBB0_80:
        mov byte[rbp - 104], 0
        imul r15d, r12d, 38
        add r15d, 55
        lea rdi, [rbp - 53]
        push 20
        pop rsi
        mov edx, r15d
        mov ecx, 7831468
        call pixel_text
        cmp qword[r14], 0
        lea rdi, [bgi_L_str_18]
        lea rax, [bgi_L_str_19]
        cmove rdi, rax
        mov ecx, 61440
        mov eax, 15728656
        cmove ecx, eax
        push 90
        pop rsi
        mov edx, r15d
        call pixel_text
        lea rdi, [rbp - 112]
        mov esi, 170
        mov edx, r15d
        mov ecx, 16777215
        call pixel_text
        cmp qword[r14], 0
        jne bgi_LBB0_82
        mov rdi, r13
        mov esi, 250
        mov edx, r15d
        mov ecx, 12058855
        call pixel_text
bgi_LBB0_82:
        inc r12
        add rbx, 72
        jmp bgi_LBB0_75
bgi_LBB0_83:
        mov eax, dword[page]
        mov r14, qword[rbp - 72]
        push 13
        pop r12
        mov rbx, qword[rbp - 48]
bgi_LBB0_84:
        cmp dword[loaded], 0
        jne bgi_LBB0_87
        cmp eax, 1
        je bgi_LBB0_87
        lea rdi, [bgi_L_str_20]
        mov esi, 420
        mov edx, 180
        mov ecx, 16711680
        call pixel_text
        lea rdi, [bgi_L_str_21]
        mov esi, 420
        mov edx, 205
        mov ecx, 16711680
        call pixel_text
bgi_LBB0_87:
        xor eax, eax
        lea rdx, [bgi_L_str_22]
bgi_LBB0_88:
        cmp rax, 29
        je bgi_LBB0_89
        mov cl, byte[rax + rdx]
        mov byte[rbp + rax - 112], cl
        inc rax
        jmp bgi_LBB0_88
bgi_LBB0_89:
        cmp dword[page], 2
        push 16
        pop rcx
        jne bgi_LBB0_94
        cmp dword[loaded], 0
        je bgi_LBB0_94
        movsxd rax, dword[current]
        imul rax, rax, 72
        lea rcx, [fonts]
        add rax, rcx
        add rax, 63
        xor ecx, ecx
bgi_LBB0_92:
        cmp rcx, 4
        je bgi_LBB0_93
        mov dl, byte[rax + rcx]
        mov byte[rbp + rcx - 93], dl
        inc rcx
        jmp bgi_LBB0_92
bgi_LBB0_93:
        push 28
        pop rcx
bgi_LBB0_94:
        mov rdi, r12
        push 35
        pop rsi
        lea rdx, [rbp - 112]
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        push -1
        pop rdx
        test rbx, rbx
        je bgi_LBB0_97
        mov esi, 164
        mov rdi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov rax, rdx
        mov rdx, rbx
        sub rdx, rax
        test rdx, rdx
        jle bgi_LBB0_96
bgi_LBB0_97:
        mov esi, 2065
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov rcx, -9223372036854775792
        test rax, rcx
        jne bgi_LBB0_130
        test rbx, rbx
        je bgi_LBB0_100
        test rax, rax
        jne bgi_LBB0_100
bgi_LBB0_96:
        mov dword[page], 1
        mov qword[rbp - 48], 0
        jmp bgi_LBB0_60
bgi_LBB0_100:
        test al, 1
        je bgi_LBB0_60
        push 2
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        cmp rdx, 1
        je bgi_LBB0_130
        mov rcx, rax
        cmp rax, 27
        je bgi_LBB0_130
        mov rsi, rdx
        test sil, sil
        js bgi_LBB0_60
        movzx ebx, cl
        mov eax, dword[page]
        cmp ebx, 32
        jne bgi_LBB0_106
        inc eax
        xor edx, edx
        push 3
        pop rcx
        div ecx
        mov dword[page], edx
        mov qword[rbp - 48], 0
        jmp bgi_LBB0_60
bgi_LBB0_106:
        cmp eax, 2
        sete al
        mov edi, dword[loaded]
        test edi, edi
        setne dl
        and dl, al
        cmp dl, 1
        jne bgi_LBB0_60
        push -5
        pop rax
        cmp esi, 331
        je bgi_LBB0_110
        cmp esi, 333
        jne bgi_LBB0_111
        push 5
        pop rax
bgi_LBB0_110:
        add eax, dword[angle]
        cdq
        mov r8d, 360
        idiv r8d
        mov dword[angle], edx
bgi_LBB0_111:
        lea eax, [rsi - 59]
        cmp eax, 10
        push -1
        pop rdx
        cmovae eax, edx
        cmp esi, 87
        push 10
        pop rdx
        cmove eax, edx
        lea edx, [rbx - 49]
        cmp edx, 9
        cmovb eax, edx
        cmp ebx, 48
        push 9
        pop rdx
        cmove eax, edx
        test eax, eax
        setns dl
        cmp eax, edi
        setl sil
        and sil, dl
        cmp sil, 1
        jne bgi_LBB0_113
        mov eax, eax
        lea rdx, [selection]
        mov eax, dword[rdx + 4*rax]
        mov dword[current], eax
bgi_LBB0_113:
        cmp cl, 98
        je bgi_LBB0_119
        movzx eax, cl
        cmp eax, 104
        je bgi_LBB0_121
        cmp eax, 105
        je bgi_LBB0_120
        cmp eax, 118
        je bgi_LBB0_122
        cmp eax, 114
        jne bgi_LBB0_123
        call reset
        jmp bgi_LBB0_123
bgi_LBB0_121:
        mov eax, dword[horizontal]
        inc eax
        xor edx, edx
        push 3
        pop rcx
        div ecx
        mov dword[horizontal], edx
        jmp bgi_LBB0_123
bgi_LBB0_122:
        mov eax, dword[vertical]
        inc eax
        xor edx, edx
        push 3
        pop rcx
        div ecx
        mov dword[vertical], edx
        jmp bgi_LBB0_123
bgi_LBB0_120:
        xor byte[italic], 1
        jmp bgi_LBB0_123
bgi_LBB0_119:
        xor byte[bold], 1
bgi_LBB0_123:
        cmp ebx, 91
        sete dl
        mov eax, dword[sx]
        cmp eax, -179
        setge sil
        push -3
        pop rcx
        test dl, sil
        jne bgi_LBB0_125
        cmp ebx, 93
        sete cl
        cmp eax, 180
        setl dl
        and dl, cl
        push 3
        pop rcx
        cmp dl, 1
        jne bgi_LBB0_126
bgi_LBB0_125:
        add ecx, eax
        mov dword[sx], ecx
bgi_LBB0_126:
        cmp ebx, 122
        sete cl
        mov eax, dword[sy]
        cmp eax, -179
        setge dl
        and dl, cl
        cmp dl, 1
        jne bgi_LBB0_128
        add eax, -3
        mov dword[sy], eax
        jmp bgi_LBB0_60
bgi_LBB0_128:
        cmp ebx, 97
        sete cl
        cmp eax, 180
        setl dl
        and dl, cl
        cmp dl, 1
        jne bgi_LBB0_60
        add eax, 3
        mov dword[sy], eax
        jmp bgi_LBB0_60
bgi_LBB0_130:
        mov rdi, qword[ctx]
        call qword[close]
        xor r15d, r15d
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
bgi_LBB0_131:
        mov eax, r15d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
reset:
        push rbp
        mov rbp, rsp
        and dword[italic], 0
        and dword[bold], 0
        and dword[angle], 0
        mov eax, dword[selection]
        mov dword[current], eax
        push 20
        pop rax
        mov dword[sy], eax
        mov dword[sx], eax
        push 2
        pop rax
        mov dword[vertical], eax
        mov dword[horizontal], eax
        pop rbp
        ret
        align 4
bgi_LCPI2_0:
        dd 0x3c8ef998
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 44], ecx
        mov qword[rbp - 64], rdx
        cmp qword[rdi], 0
        je bgi_LBB2_34
        mov r15d, r9d
        mov r12d, r8d
        mov rbx, rsi
        mov r14, rdi
        and dword[rbp - 52], 0
        mov dword[rbp - 56], 1065353216
        test r9d, r9d
        setne cl
        mov eax, dword[angle]
        test eax, eax
        setne dl
        and dl, cl
        cmp dl, 1
        jne bgi_LBB2_3
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[bgi_LCPI2_0]
        lea rdi, [rbp - 56]
        lea rsi, [rbp - 52]
        call rotation
bgi_LBB2_3:
        xor edi, edi
        mov rax, rbx
bgi_LBB2_4:
        movzx ecx, byte[rax]
        test ecx, ecx
        je bgi_LBB2_5
        sub ecx, dword[r14 + 36]
        cmp ecx, dword[r14 + 32]
        jb bgi_LBB2_13
        xor ecx, ecx
bgi_LBB2_13:
        mov rdx, qword[r14 + 16]
        movsxd rcx, ecx
        movzx ecx, byte[rdx + rcx]
        add edi, ecx
        inc rax
        jmp bgi_LBB2_4
bgi_LBB2_5:
        xor ecx, ecx
        cmp dword[page], 0
        setne al
        test r15d, r15d
        je bgi_LBB2_6
        mov ecx, dword[horizontal]
        mov eax, dword[vertical]
        jmp bgi_LBB2_8
bgi_LBB2_6:
        mov cl, al
        add ecx, ecx
        mov eax, r15d
bgi_LBB2_8:
        cmp ecx, 1
        je bgi_LBB2_15
        cmp ecx, 2
        jne bgi_LBB2_14
        shr edi, 1
        jmp bgi_LBB2_15
bgi_LBB2_14:
        xor edi, edi
bgi_LBB2_15:
        cmp eax, 2
        je bgi_LBB2_18
        xor esi, esi
        cmp eax, 1
        jne bgi_LBB2_19
        mov esi, dword[r14 + 40]
        jmp bgi_LBB2_19
bgi_LBB2_18:
        mov esi, dword[r14 + 40]
        shr esi, 1
bgi_LBB2_19:
        movss xmm0, dword[rbp - 56]
        movss xmm1, dword[rbp - 52]
        mov edx, r15d
        call transform
        mov rcx, qword[rbp - 64]
        sub ecx, eax
        mov qword[rbp - 64], rcx
        shr rax, 32
        sub dword[rbp - 44], eax
        mov rdi, qword[ctx]
        mov esi, r12d
        call qword[pen_color]
        mov qword[rbp - 96], r14
bgi_LBB2_20:
        movzx ecx, byte[rbx]
        test ecx, ecx
        je bgi_LBB2_34
        sub ecx, dword[r14 + 36]
        mov esi, dword[r14 + 32]
        cmp ecx, esi
        mov eax, 0
        cmovae ecx, eax
        mov rax, qword[r14 + 8]
        lea edx, [rcx + rcx]
        inc ecx
        cmp ecx, esi
        mov qword[rbp - 88], rbx
        jae bgi_LBB2_23
        movzx ecx, word[rax + rdx + 2]
        jmp bgi_LBB2_24
bgi_LBB2_23:
        mov ecx, dword[r14 + 44]
bgi_LBB2_24:
        mov dword[rbp - 68], ecx
        movzx ebx, word[rax + rdx]
        mov eax, dword[rbp - 44]
        mov dword[rbp - 48], eax
        mov rax, qword[rbp - 64]
        mov qword[rbp - 80], rax
bgi_LBB2_25:
        lea eax, [rbx + 1]
        cmp eax, dword[rbp - 68]
        jae bgi_LBB2_33
        mov rax, qword[r14 + 24]
        mov ecx, ebx
        movzx edi, word[rax + rcx]
        mov r12d, edi
        and r12w, -32640
        je bgi_LBB2_33
        mov esi, edi
        shr esi, 8
        and edi, 127
        xor edi, 64
        add edi, -64
        and esi, 127
        xor esi, 64
        add esi, -64
        movss xmm0, dword[rbp - 56]
        movss xmm1, dword[rbp - 52]
        mov r14d, r15d
        mov edx, r15d
        call transform
        mov r15, rax
        mov rcx, qword[rbp - 64]
        lea r13d, [rcx + rax]
        shr r15, 32
        add r15d, dword[rbp - 44]
        cmp r12w, -32640
        jne bgi_LBB2_32
        test r14d, r14d
        mov r12d, dword[rbp - 48]
        je bgi_LBB2_31
        cmp dword[bold], 0
        je bgi_LBB2_31
        mov rdi, qword[ctx]
        mov rax, qword[rbp - 80]
        lea esi, [rax + 1]
        lea ecx, [r13 + 1]
        mov edx, r12d
        mov r8d, r15d
        call qword[line]
bgi_LBB2_31:
        mov rdi, qword[ctx]
        mov rsi, qword[rbp - 80]
        mov edx, r12d
        call qword[move_to]
        mov rdi, qword[ctx]
        mov esi, r13d
        mov edx, r15d
        call qword[line_to]
bgi_LBB2_32:
        add ebx, 2
        mov dword[rbp - 48], r15d
        mov qword[rbp - 80], r13
        mov r15d, r14d
        mov r14, qword[rbp - 96]
        jmp bgi_LBB2_25
bgi_LBB2_33:
        mov rbx, qword[rbp - 88]
        inc rbx
        mov eax, dword[rbp - 48]
        mov dword[rbp - 44], eax
        mov rax, qword[rbp - 80]
        mov qword[rbp - 64], rax
        jmp bgi_LBB2_20
bgi_LBB2_34:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
help_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor r14d, r14d
        lea rbx, [bgi_L_str_23]
        lea r15, [fonts]
bgi_LBB3_1:
        cmp byte[rbx], 0
        je bgi_LBB3_7
        cmp dword[loaded], 0
        je bgi_LBB3_4
        movsxd rax, dword[selection]
        imul rdi, rax, 72
        add rdi, r15
        imul ecx, r14d, 40
        add ecx, 60
        mov rsi, rbx
        mov edx, 340
        mov r8d, 4956176
        xor r9d, r9d
        call text
        jmp bgi_LBB3_5
bgi_LBB3_4:
        imul edx, r14d, 40
        add edx, 60
        mov rdi, rbx
        mov esi, 260
        mov ecx, 4956176
        call pixel_text
bgi_LBB3_5:
        cmp byte[rbx], 0
        lea rbx, [rbx + 1]
        jne bgi_LBB3_5
        inc r14d
        jmp bgi_LBB3_1
bgi_LBB3_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pixel_text:
        push rbp
        mov rbp, rsp
        mov r8, rdi
        shl esi, 16
        or esi, edx
        movsxd rdx, esi
        or ecx, -1879048192
        push 13
        pop rdi
        mov esi, 159
        xor r9d, r9d
        pop rbp
        jmp native_call
        align 4
bgi_LCPI5_0:
        dd 0x3ecccccd
bgi_LCPI5_1:
        dd 0x3d4ccccd
transform:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov ebx, esi
        test edx, edx
        je bgi_LBB5_1
        movss dword[rbp - 20], xmm0
        movss dword[rbp - 24], xmm1
        cvtsi2ss xmm2, edi
        cmp dword[italic], 0
        xorps xmm1, xmm1
        je bgi_LBB5_4
        cvtsi2ss xmm1, ebx
        mulss xmm1, dword[bgi_LCPI5_0]
bgi_LBB5_4:
        cvtsi2ss xmm0, dword[sx]
        addss xmm1, xmm2
        mulss xmm0, dword[bgi_LCPI5_1]
        mulss xmm0, xmm1
        call nearest
        neg ebx
        cvtsi2ss xmm1, ebx
        cvtsi2ss xmm0, dword[sy]
        mov ebx, eax
        mulss xmm0, dword[bgi_LCPI5_1]
        mulss xmm0, xmm1
        call nearest
        cvtsi2ss xmm1, ebx
        movss dword[rbp - 32], xmm1
        movss xmm0, dword[rbp - 20]
        cvtsi2ss xmm2, eax
        movss dword[rbp - 28], xmm2
        mulss xmm0, xmm1
        movss xmm1, dword[rbp - 24]
        mulss xmm1, xmm2
        subss xmm0, xmm1
        call nearest
        mov r14d, eax
        movss xmm0, dword[rbp - 20]
        mulss xmm0, dword[rbp - 28]
        movss xmm1, dword[rbp - 24]
        mulss xmm1, dword[rbp - 32]
        addss xmm1, xmm0
        movaps xmm0, xmm1
        call nearest
        jmp bgi_LBB5_5
bgi_LBB5_1:
        lea r14d, [rdi + 2*rdi]
        add r14d, 2
        sar r14d, 2
        lea eax, [rbx + 2*rbx]
        add eax, 2
        sar eax, 2
        neg eax
bgi_LBB5_5:
        shl rax, 32
        mov ecx, r14d
        or rcx, rax
        mov rax, rcx
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
        align 4
bgi_LCPI6_0:
        dd 0x3f000000
bgi_LCPI6_1:
        dd 0xbf000000
nearest:
        push rbp
        mov rbp, rsp
        cvttss2si eax, xmm0
        cvttps2dq xmm1, xmm0
        cvtdq2ps xmm1, xmm1
        subss xmm0, xmm1
        ucomiss xmm0, dword[bgi_LCPI6_0]
        ja bgi_LBB6_3
        test al, 1
        je bgi_LBB6_4
        ucomiss xmm0, dword[bgi_LCPI6_0]
        jne bgi_LBB6_4
        jp bgi_LBB6_4
bgi_LBB6_3:
        inc eax
bgi_LBB6_4:
        movss xmm1, dword[bgi_LCPI6_1]
        ucomiss xmm1, xmm0
        ja bgi_LBB6_6
        ucomiss xmm0, dword[bgi_LCPI6_1]
        setp cl
        setne dl
        or dl, cl
        test al, 1
        sete cl
        or cl, dl
        jne bgi_LBB6_7
bgi_LBB6_6:
        dec eax
bgi_LBB6_7:
        pop rbp
        ret
bgi_L_str:
        db 47,76,73,66,47,76,73,66,71,70,88,46,75,54,52,0
bgi_L_str_1:
        db 103,102,120,95,111,112,101,110,0
bgi_L_str_2:
        db 103,102,120,95,99,108,111,115,101,0
bgi_L_str_3:
        db 103,102,120,95,98,105,110,100,0
bgi_L_str_4:
        db 103,102,120,95,112,101,110,95,99,111,108,111,114,0
bgi_L_str_5:
        db 103,102,120,95,98,114,117,115,104,95,99,111,108,111,114,0
bgi_L_str_6:
        db 103,102,120,95,108,105,110,101,0
bgi_L_str_7:
        db 103,102,120,95,109,111,118,101,95,116,111,0
bgi_L_str_8:
        db 103,102,120,95,108,105,110,101,95,116,111,0
bgi_L_str_9:
        db 103,102,120,95,102,105,108,108,114,101,99,116,0
bgi_L_str_10:
        db 76,67,79,77,69,85,82,79,71,79,84,72,76,73,84,84,84,82,73,80,83,67,82,73,83,77,65,76,84,83,67,82,83,65,78,83,83,73,77,80,66,79,76,68,0
bgi_L_str_11:
        db 47,83,89,83,47,70,79,78,84,83,47,120,120,120,120,46,67,72,82,0
bgi_L_str_12:
        db 84,104,105,115,32,105,115,32,97,32,83,97,109,112,108,101,32,116,101,120,116,33,0
bgi_L_str_13:
        db 70,111,110,116,32,110,97,109,101,0
bgi_L_str_14:
        db 83,116,97,116,117,115,0
bgi_L_str_15:
        db 73,68,0
bgi_L_str_16:
        db 70,105,108,101,110,97,109,101,0
bgi_L_str_17:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
bgi_L_str_18:
        db 108,111,97,100,101,100,0
bgi_L_str_19:
        db 110,111,116,32,102,111,117,110,100,0
bgi_L_str_20:
        db 83,111,114,114,121,44,32,110,111,32,118,101,99,116,111,114,32,102,111,110,116,32,42,46,67,72,82,32,102,111,117,110,100,46,0
bgi_L_str_21:
        db 67,104,101,99,107,32,47,83,89,83,47,70,79,78,84,83,32,97,110,100,32,114,101,115,116,97,114,116,46,0
bgi_L_str_22:
        db 66,71,73,70,79,78,84,46,73,78,67,32,100,101,109,111,32,45,32,70,79,78,84,32,102,111,110,116,0
bgi_L_str_23:
        db 72,79,84,32,75,69,89,83,58,0,83,112,97,99,101,32,45,32,102,111,110,116,32,108,105,115,116,47,116,104,105,115,32,109,101,115,115,97,103,101,47,100,101,109,111,59,0,60,45,62,32,97,114,114,111,119,115,32,45,32,114,111,116,97,116,101,32,116,101,120,116,32,115,116,114,105,110,103,59,0,86,32,45,32,116,111,103,103,108,101,32,118,101,114,116,105,99,97,108,32,97,108,105,103,110,109,101,110,116,59,0,72,32,45,32,116,111,103,103,108,101,32,104,111,114,105,122,111,110,116,97,108,32,97,108,105,103,110,109,101,110,116,59,0,91,44,93,32,45,32,115,99,97,108,101,32,111,110,32,88,32,97,120,105,115,59,0,65,44,90,32,45,32,115,99,97,108,101,32,111,110,32,89,32,97,120,105,115,59,0,66,44,73,32,45,32,116,111,103,103,108,101,32,98,111,108,100,32,38,32,105,116,97,108,105,99,32,109,111,100,101,59,0,82,32,45,32,114,101,115,101,116,32,102,111,110,116,32,111,112,116,105,111,110,115,59,0,70,49,46,46,70,49,49,32,45,32,115,101,108,101,99,116,32,102,111,110,116,59,0,69,115,99,32,45,32,99,108,111,115,101,32,100,101,109,111,32,58,45,40,0,0
virtual at scratch
        align 8
open:
        rb 8
        align 8
close:
        rb 8
        align 8
bind:
        rb 8
        align 8
pen_color:
        rb 8
        align 8
brush_color:
        rb 8
        align 8
line:
        rb 8
        align 8
move_to:
        rb 8
        align 8
line_to:
        rb 8
        align 8
fillrect:
        rb 8
        align 8
frame:
        rb 8
        align 8
ctx:
        rb 8
        align 4
page:
        rb 4
        align 16
fonts:
        rb 792
        align 4
loaded:
        rb 4
        align 16
selection:
        rb 44
        align 4
current:
        rb 4
        align 4
italic:
        rb 4
        align 4
bold:
        rb 4
        align 4
angle:
        rb 4
        align 4
sy:
        rb 4
        align 4
sx:
        rb 4
        align 4
vertical:
        rb 4
        align 4
horizontal:
        rb 4
assert $ - scratch <= 65536
end virtual
