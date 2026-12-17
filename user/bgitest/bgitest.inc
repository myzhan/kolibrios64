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
        pop r14
        test rax, rax
        jle bgi_LBB0_129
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
        jle bgi_LBB0_129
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
        jle bgi_LBB0_129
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
        jle bgi_LBB0_129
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
        jle bgi_LBB0_129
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
        jle bgi_LBB0_129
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
        jle bgi_LBB0_129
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
        jle bgi_LBB0_129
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
        jle bgi_LBB0_129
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
        jle bgi_LBB0_129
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
        pop r14
        mov edi, r14d
        call qword[open]
        mov qword[ctx], rax
        mov rsi, qword[frame]
        test rsi, rsi
        setg cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne bgi_LBB0_129
        mov rdi, rax
        mov edx, 710
        mov ecx, 480
        call qword[bind]
        test eax, eax
        je bgi_LBB0_129
        mov qword[rbp - 72], rbx
        lea r12, [bgi_L_str_10]
        lea r14, [fonts+48]
        lea r13, [fonts+59]
        xor eax, eax
        lea rbx, [bgi_L_str_11]
bgi_LBB0_13:
        cmp rax, 11
        je bgi_LBB0_47
        mov qword[rbp - 56], rax
        imul rax, rax, 72
        lea rcx, [fonts]
        lea rdx, [rcx + rax]
        mov qword[rbp - 64], rdx
        lea rdx, [rax + rcx]
        add rdx, 48
        xor eax, eax
bgi_LBB0_15:
        cmp rax, 20
        je bgi_LBB0_16
        mov cl, byte[rax + rbx]
        mov byte[r14 + rax], cl
        inc rax
        jmp bgi_LBB0_15
bgi_LBB0_16:
        xor r15d, r15d
bgi_LBB0_17:
        cmp r15, 4
        je bgi_LBB0_18
        mov al, byte[r12 + r15]
        mov byte[r13 + r15], al
        inc r15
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
        jle bgi_LBB0_46
        lea rcx, [rdx - 131073]
        cmp rcx, -131057
        jb bgi_LBB0_45
        cmp word[rax], 19280
        jne bgi_LBB0_45
        cmp word[rax + 2], 2056
        jne bgi_LBB0_45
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
        jmp bgi_LBB0_45
bgi_LBB0_25:
        mov rsi, rcx
bgi_LBB0_28:
        lea ecx, [rsi + 9]
        cmp rdx, rcx
        jae bgi_LBB0_29
bgi_LBB0_45:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, rax
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
bgi_LBB0_46:
        add r12, r15
        mov rax, qword[rbp - 56]
        inc rax
        add r14, 72
        add r13, 72
        jmp bgi_LBB0_13
bgi_LBB0_29:
        movzx r8d, word[rax + rsi + 1]
        cmp ecx, r8d
        ja bgi_LBB0_45
        movzx edi, word[rax + rsi + 7]
        cmp di, 16
        jb bgi_LBB0_45
        movzx ecx, di
        lea r9d, [rcx + r8]
        cmp rdx, r9
        jb bgi_LBB0_45
        add rsi, rax
        xor edx, edx
bgi_LBB0_33:
        cmp rdx, 4
        je bgi_LBB0_35
        movzx r9d, byte[rsi + rdx + 3]
        movsx r10d, byte[r13 + rdx]
        inc rdx
        cmp r9d, r10d
        je bgi_LBB0_33
        jmp bgi_LBB0_45
bgi_LBB0_35:
        cmp byte[rax + r8], 43
        jne bgi_LBB0_45
        mov r9, rax
        add r9, r8
        movzx edx, word[r9 + 1]
        test edx, edx
        je bgi_LBB0_45
        movzx esi, byte[r9 + 4]
        lea r8d, [rsi + rdx]
        cmp r8d, 256
        ja bgi_LBB0_45
        movzx r8d, word[r9 + 5]
        lea r10d, [rdx + 2*rdx]
        add r10d, 16
        cmp r10d, r8d
        ja bgi_LBB0_45
        cmp r8w, di
        ja bgi_LBB0_45
        mov r10, qword[rbp - 64]
        mov dword[r10 + 36], esi
        movzx esi, byte[r9 + 8]
        mov dword[r10 + 40], esi
        mov dword[r10 + 32], edx
        lea rsi, [r9 + 16]
        mov qword[r10 + 8], rsi
        lea rdi, [r9 + 2*rdx]
        add rdi, 16
        mov qword[r10 + 16], rdi
        mov edi, r8d
        add rdi, r9
        mov qword[r10 + 24], rdi
        sub ecx, r8d
        mov dword[r10 + 44], ecx
        mov edx, edx
        xor edi, edi
        xor r8d, r8d
bgi_LBB0_41:
        cmp rdx, rdi
        je bgi_LBB0_132
        movzx r9d, word[rsi + 2*rdi]
        cmp ecx, r9d
        jb bgi_LBB0_45
        mov r10d, r9d
        and r10d, 1
        jne bgi_LBB0_45
        inc rdi
        cmp r8d, r9d
        mov r8d, r9d
        jbe bgi_LBB0_41
        jmp bgi_LBB0_45
bgi_LBB0_132:
        mov rcx, qword[rbp - 64]
        mov qword[rcx], rax
        inc dword[loaded]
        jmp bgi_LBB0_46
bgi_LBB0_47:
        call reset
        push 13
        pop r14
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        push 31
        pop rsi
        mov edx, 31457990
        mov ecx, 6553610
        mov rdi, r14
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        test rax, rax
        push 1
        pop r14
        js bgi_LBB0_129
        xor r15d, r15d
        push 13
        pop r12
        mov esi, 164
        mov rdi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov r14, rdx
        add r14, 300
bgi_LBB0_49:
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
        test eax, eax
        mov qword[rbp - 56], r14
        je bgi_LBB0_50
        cmp eax, 1
        sete dl
        mov ecx, dword[loaded]
        test ecx, ecx
        setne sil
        and sil, dl
        cmp sil, 1
        jne bgi_LBB0_59
        xor ebx, ebx
        lea r14, [bgi_L_str_12]
bgi_LBB0_55:
        cmp byte[r14], 0
        je bgi_LBB0_61
        cmp qword[fonts], 0
        mov eax, dword[current]
        cmovne rax, r15
        imul rdi, rax, 72
        lea rax, [fonts]
        add rdi, rax
        imul ecx, ebx, 40
        add ecx, 60
        mov rsi, r14
        mov edx, 340
        mov r8d, 4956176
        xor r9d, r9d
        call text
bgi_LBB0_57:
        cmp byte[r14], 0
        lea r14, [r14 + 1]
        jne bgi_LBB0_57
        inc ebx
        jmp bgi_LBB0_55
bgi_LBB0_50:
        mov rbx, -418
        lea r14, [fonts]
bgi_LBB0_51:
        test rbx, rbx
        je bgi_LBB0_61
        lea rsi, [r14 + 48]
        lea ecx, [rbx + 491]
        mov rdi, r14
        mov edx, 250
        mov r8d, 12058855
        xor r9d, r9d
        call text
        add rbx, 38
        add r14, 72
        jmp bgi_LBB0_51
bgi_LBB0_59:
        test ecx, ecx
        setne cl
        cmp eax, 2
        sete al
        and al, cl
        cmp al, 1
        jne bgi_LBB0_61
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
        mov eax, dword[current]
        imul rdi, rax, 72
        lea rax, [fonts]
        add rdi, rax
        lea rsi, [bgi_L_str_13]
        mov edx, 340
        mov ecx, 240
        mov r8d, 12058855
        push 1
        pop r9
        call text
bgi_LBB0_61:
        mov rdx, qword[frame]
        mov esi, 154
        mov ecx, 46531040
        mov rdi, r12
        xor r8d, r8d
        push 32
        pop r9
        call native_call
        cmp dword[page], 0
        je bgi_LBB0_62
bgi_LBB0_72:
        cmp dword[loaded], 0
        mov r14, qword[rbp - 56]
        jne bgi_LBB0_74
        lea rdi, [bgi_L_str_18]
        mov esi, 370
        mov edx, 180
        mov ecx, 16711680
        call pixel_text
bgi_LBB0_74:
        xor eax, eax
        mov rbx, qword[rbp - 72]
        push 13
        pop r12
        lea rdx, [bgi_L_str_19]
bgi_LBB0_75:
        cmp rax, 29
        je bgi_LBB0_76
        mov cl, byte[rax + rdx]
        mov byte[rbp + rax - 112], cl
        inc rax
        jmp bgi_LBB0_75
bgi_LBB0_76:
        cmp dword[page], 2
        push 16
        pop rcx
        mov r15d, 0
        jne bgi_LBB0_81
        cmp dword[loaded], 0
        je bgi_LBB0_81
        mov eax, dword[current]
        imul rax, rax, 72
        lea rcx, [fonts]
        add rax, rcx
        add rax, 59
        xor ecx, ecx
bgi_LBB0_79:
        cmp rcx, 4
        je bgi_LBB0_80
        mov dl, byte[rax + rcx]
        mov byte[rbp + rcx - 93], dl
        inc rcx
        jmp bgi_LBB0_79
bgi_LBB0_80:
        push 28
        pop rcx
bgi_LBB0_81:
        mov rdi, r12
        push 35
        pop rsi
        lea rdx, [rbp - 112]
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        push -1
        pop rdx
        test r14, r14
        je bgi_LBB0_84
        mov esi, 164
        mov rdi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov rax, rdx
        mov rdx, r14
        sub rdx, rax
        test rdx, rdx
        jle bgi_LBB0_83
bgi_LBB0_84:
        mov esi, 2065
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov rcx, -9223372036854775792
        test rax, rcx
        jne bgi_LBB0_128
        test r14, r14
        je bgi_LBB0_87
        test rax, rax
        jne bgi_LBB0_87
bgi_LBB0_83:
        mov dword[page], 1
        xor r14d, r14d
        jmp bgi_LBB0_49
bgi_LBB0_62:
        lea rdi, [bgi_L_str_14]
        push 10
        pop rsi
        push 30
        pop rdx
        mov ecx, 9856759
        call pixel_text
        lea rbx, [fonts+59]
        xor r13d, r13d
bgi_LBB0_63:
        cmp r13, 11
        je bgi_LBB0_72
        imul rax, r13, 72
        lea rcx, [fonts]
        lea r15, [rcx + rax]
        lea r14, [rax + rcx]
        add r14, 48
        xor eax, eax
bgi_LBB0_65:
        cmp rax, 4
        je bgi_LBB0_66
        mov cl, byte[rbx + rax]
        mov byte[rbp + rax - 45], cl
        inc rax
        jmp bgi_LBB0_65
bgi_LBB0_66:
        mov byte[rbp - 41], 0
        lea rax, [bgi_L_str_15]
        mov al, byte[r13 + rax]
        mov byte[rbp - 112], al
        push 1
        pop rax
bgi_LBB0_67:
        cmp rax, 8
        je bgi_LBB0_68
        mov byte[rbp + rax - 112], 48
        inc rax
        jmp bgi_LBB0_67
bgi_LBB0_68:
        mov byte[rbp - 104], 0
        imul r12d, r13d, 38
        add r12d, 55
        lea rdi, [rbp - 45]
        push 20
        pop rsi
        mov edx, r12d
        mov ecx, 7831468
        call pixel_text
        cmp qword[r15], 0
        lea rdi, [bgi_L_str_16]
        lea rax, [bgi_L_str_17]
        cmove rdi, rax
        mov ecx, 61440
        mov eax, 15728656
        cmove ecx, eax
        push 90
        pop rsi
        mov edx, r12d
        call pixel_text
        cmp qword[r15], 0
        je bgi_LBB0_70
        lea rdi, [rbp - 112]
        mov esi, 170
        mov edx, r12d
        mov ecx, 16777215
        jmp bgi_LBB0_71
bgi_LBB0_70:
        mov rdi, r14
        mov esi, 250
        mov edx, r12d
        mov ecx, 12058855
bgi_LBB0_71:
        call pixel_text
        inc r13
        add rbx, 72
        jmp bgi_LBB0_63
bgi_LBB0_87:
        test al, 1
        je bgi_LBB0_49
        push 2
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        cmp rdx, 1
        je bgi_LBB0_128
        mov rcx, rax
        cmp rax, 27
        je bgi_LBB0_128
        movzx ebx, cl
        mov eax, dword[page]
        cmp ebx, 32
        jne bgi_LBB0_92
        inc eax
        xor edx, edx
        push 3
        pop rcx
        div ecx
        mov dword[page], edx
        xor r14d, r14d
        jmp bgi_LBB0_49
bgi_LBB0_92:
        cmp eax, 2
        jne bgi_LBB0_49
        cmp dword[loaded], 0
        je bgi_LBB0_49
        mov rsi, rdx
        cmp esi, 333
        je bgi_LBB0_98
        cmp esi, 331
        jne bgi_LBB0_99
        mov eax, dword[angle]
        add eax, -5
        jmp bgi_LBB0_97
bgi_LBB0_98:
        mov eax, dword[angle]
        add eax, 5
bgi_LBB0_97:
        cdq
        mov edi, 360
        idiv edi
        mov dword[angle], edx
bgi_LBB0_102:
        cmp esi, 87
        jne bgi_LBB0_105
        cmp qword[fonts+720], 0
        je bgi_LBB0_105
        mov dword[current], 10
bgi_LBB0_105:
        lea eax, [rbx - 49]
        cmp eax, 8
        ja bgi_LBB0_108
        mov edx, eax
        imul rdx, rdx, 72
        lea rsi, [fonts]
        cmp qword[rdx + rsi], 0
        je bgi_LBB0_108
        mov dword[current], eax
bgi_LBB0_108:
        cmp ebx, 48
        jne bgi_LBB0_111
        cmp qword[fonts+648], 0
        je bgi_LBB0_111
        mov dword[current], 9
bgi_LBB0_121:
        cmp ebx, 91
        sete dl
        mov eax, dword[sx]
        cmp eax, -179
        setge sil
        push -3
        pop rcx
        test dl, sil
        jne bgi_LBB0_123
        cmp ebx, 93
        sete cl
        cmp eax, 180
        setl dl
        and dl, cl
        push 3
        pop rcx
        cmp dl, 1
        jne bgi_LBB0_124
bgi_LBB0_123:
        add ecx, eax
        mov dword[sx], ecx
bgi_LBB0_124:
        cmp ebx, 122
        sete cl
        mov eax, dword[sy]
        cmp eax, -179
        setge dl
        and dl, cl
        cmp dl, 1
        jne bgi_LBB0_126
        add eax, -3
        mov dword[sy], eax
        jmp bgi_LBB0_49
bgi_LBB0_111:
        cmp cl, 98
        je bgi_LBB0_117
        movzx eax, cl
        cmp eax, 104
        je bgi_LBB0_119
        cmp eax, 105
        je bgi_LBB0_118
        cmp eax, 118
        je bgi_LBB0_120
        cmp eax, 114
        jne bgi_LBB0_121
        call reset
        jmp bgi_LBB0_121
bgi_LBB0_126:
        cmp ebx, 97
        sete cl
        cmp eax, 180
        setl dl
        and dl, cl
        cmp dl, 1
        jne bgi_LBB0_49
        add eax, 3
        mov dword[sy], eax
        jmp bgi_LBB0_49
bgi_LBB0_99:
        lea eax, [rsi - 59]
        cmp eax, 9
        ja bgi_LBB0_102
        mov edx, eax
        imul rdx, rdx, 72
        lea rdi, [fonts]
        cmp qword[rdx + rdi], 0
        je bgi_LBB0_102
        mov dword[current], eax
        jmp bgi_LBB0_102
bgi_LBB0_119:
        mov eax, dword[horizontal]
        inc eax
        xor edx, edx
        push 3
        pop rcx
        div ecx
        mov dword[horizontal], edx
        jmp bgi_LBB0_121
bgi_LBB0_120:
        mov eax, dword[vertical]
        inc eax
        xor edx, edx
        push 3
        pop rcx
        div ecx
        mov dword[vertical], edx
        jmp bgi_LBB0_121
bgi_LBB0_118:
        xor byte[italic], 1
        jmp bgi_LBB0_121
bgi_LBB0_117:
        xor byte[bold], 1
        jmp bgi_LBB0_121
bgi_LBB0_128:
        mov rdi, qword[ctx]
        call qword[close]
        xor r14d, r14d
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
bgi_LBB0_129:
        mov eax, r14d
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
        lea rdx, [fonts]
        xor ecx, ecx
        push 10
        pop rax
bgi_LBB1_1:
        cmp rcx, 10
        je bgi_LBB1_5
        cmp qword[rdx], 0
        jne bgi_LBB1_4
        inc rcx
        add rdx, 72
        jmp bgi_LBB1_1
bgi_LBB1_4:
        mov eax, ecx
bgi_LBB1_5:
        and dword[italic], 0
        and dword[bold], 0
        and dword[angle], 0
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
        dd 0x3c8efa35
bgi_LCPI2_3:
        dd 0x3ecccccd
bgi_LCPI2_4:
        dd 0xbf000000
bgi_LCPI2_5:
        dd 0x3f000000
        align 16
bgi_LCPI2_1:
        dd 0x3d4ccccd
        dd 0x3d4ccccd
        db 4 dup 0
        db 4 dup 0
bgi_LCPI2_2:
        dd 0x3f400000
        dd 0x3f400000
        db 4 dup 0
        db 4 dup 0
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 80], ecx
        mov dword[rbp - 76], edx
        cmp qword[rdi], 0
        je bgi_LBB2_38
        mov r15d, r8d
        mov rbx, rsi
        and dword[rbp - 56], 0
        mov dword[rbp - 60], 1065353216
        test r9d, r9d
        setne cl
        mov eax, dword[angle]
        test eax, eax
        setne dl
        and dl, cl
        cmp dl, 1
        mov dword[rbp - 48], r9d
        mov qword[rbp - 72], rdi
        jne bgi_LBB2_3
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[bgi_LCPI2_0]
        lea rdi, [rbp - 60]
        lea rsi, [rbp - 56]
        call rotation
        mov rdi, qword[rbp - 72]
        mov r9d, dword[rbp - 48]
bgi_LBB2_3:
        xor eax, eax
        mov rcx, rbx
bgi_LBB2_4:
        movzx edx, byte[rcx]
        test edx, edx
        je bgi_LBB2_5
        sub edx, dword[rdi + 36]
        cmp edx, dword[rdi + 32]
        jb bgi_LBB2_17
        xor edx, edx
bgi_LBB2_17:
        mov rsi, qword[rdi + 16]
        movsxd rdx, edx
        movzx edx, byte[rsi + rdx]
        add eax, edx
        inc rcx
        jmp bgi_LBB2_4
bgi_LBB2_5:
        xor edx, edx
        cmp dword[page], 0
        setne cl
        test r9d, r9d
        je bgi_LBB2_6
        mov edx, dword[horizontal]
        mov ecx, dword[vertical]
        jmp bgi_LBB2_8
bgi_LBB2_6:
        mov dl, cl
        add edx, edx
        mov ecx, r9d
bgi_LBB2_8:
        cmp edx, 1
        je bgi_LBB2_11
        xor r14d, r14d
        cmp edx, 2
        jne bgi_LBB2_12
        shr eax, 1
bgi_LBB2_11:
        neg eax
        mov r14d, eax
bgi_LBB2_12:
        cmp ecx, 2
        je bgi_LBB2_18
        mov dword[rbp - 44], 0
        cmp ecx, 1
        jne bgi_LBB2_20
        mov eax, dword[rdi + 40]
        jmp bgi_LBB2_19
bgi_LBB2_18:
        mov eax, dword[rdi + 40]
        shr eax, 1
bgi_LBB2_19:
        mov dword[rbp - 44], eax
bgi_LBB2_20:
        xor eax, eax
        test r9d, r9d
        setne al
        movss xmm0, dword[sx]
        movss xmm1, dword[sy]
        unpcklps xmm1, xmm0
        cvtdq2ps xmm0, xmm1
        mulps xmm0, dqword[bgi_LCPI2_1]
        movd xmm1, eax
        pshufd xmm1, xmm1, 80
        pslld xmm1, 31
        psrad xmm1, 31
        andps xmm0, xmm1
        andnps xmm1, dqword[bgi_LCPI2_2]
        orps xmm1, xmm0
        movaps dqword[rbp - 128], xmm1
        mov rdi, qword[ctx]
        mov esi, r15d
        call qword[pen_color]
        mov rdi, qword[rbp - 72]
bgi_LBB2_21:
        movzx r8d, byte[rbx]
        test r8d, r8d
        je bgi_LBB2_38
        sub r8d, dword[rdi + 36]
        mov edx, dword[rdi + 32]
        cmp r8d, edx
        mov eax, 0
        cmovae r8d, eax
        mov rax, qword[rdi + 8]
        lea ecx, [r8 + r8]
        lea esi, [r8 + 1]
        cmp esi, edx
        mov qword[rbp - 112], rbx
        mov qword[rbp - 96], r8
        jae bgi_LBB2_24
        movzx edx, word[rax + rcx + 2]
        jmp bgi_LBB2_25
bgi_LBB2_24:
        mov edx, dword[rdi + 44]
bgi_LBB2_25:
        mov dword[rbp - 52], edx
        movzx r13d, word[rax + rcx]
        mov qword[rbp - 104], r14
        lea eax, [r14 - 64]
        mov dword[rbp - 84], eax
        xor eax, eax
        xor r12d, r12d
        xor r14d, r14d
bgi_LBB2_26:
        lea ecx, [r13 + 1]
        cmp ecx, dword[rbp - 52]
        jae bgi_LBB2_37
        mov rcx, qword[rdi + 24]
        mov edx, r13d
        movzx edx, word[rcx + rdx]
        mov ecx, edx
        and cx, -32640
        je bgi_LBB2_37
        mov r15d, r14d
        mov ebx, r12d
        mov esi, edx
        shr esi, 8
        and esi, 127
        xor esi, 64
        sub esi, dword[rbp - 44]
        lea edi, [rsi - 64]
        cvtsi2ss xmm1, edi
        cmp dword[italic], 0
        mulss xmm1, dword[bgi_LCPI2_3]
        xorps xmm0, xmm0
        jne bgi_LBB2_30
        xorps xmm1, xmm1
bgi_LBB2_30:
        mov edi, dword[rbp - 48]
        test edi, edi
        jne bgi_LBB2_32
        xorps xmm1, xmm1
bgi_LBB2_32:
        and edx, 127
        xor edx, 64
        add edx, dword[rbp - 84]
        cvtsi2ss xmm2, edx
        addss xmm2, xmm1
        push 64
        pop rdx
        sub edx, esi
        cvtsi2ss xmm1, edx
        unpcklps xmm1, xmm2
        mulps xmm1, dqword[rbp - 128]
        movss xmm2, dword[rbp - 60]
        movss xmm3, dword[rbp - 56]
        movaps xmm4, xmm3
        unpcklps xmm4, xmm2
        mulps xmm4, xmm1
        movaps xmm5, xmm4
        shufps xmm5, xmm4, 85
        subss xmm5, xmm4
        movaps xmm4, xmm5
        cmpltss xmm4, xmm0
        movaps xmm6, xmm4
        movss xmm7, dword[bgi_LCPI2_4]
        andps xmm6, xmm7
        movss xmm8, dword[bgi_LCPI2_5]
        andnps xmm4, xmm8
        orps xmm4, xmm6
        addss xmm4, xmm5
        cvttss2si r14d, xmm4
        unpcklps xmm2, xmm3
        mulps xmm2, xmm1
        movaps xmm1, xmm2
        shufps xmm1, xmm2, 85
        addss xmm1, xmm2
        movaps xmm2, xmm1
        cmpltss xmm2, xmm0
        movaps xmm0, xmm2
        andps xmm0, xmm7
        andnps xmm2, xmm8
        orps xmm2, xmm0
        addss xmm2, xmm1
        cvttss2si r12d, xmm2
        add r14d, dword[rbp - 76]
        add r12d, dword[rbp - 80]
        cmp cx, -32640
        setne cl
        not al
        or al, cl
        lea rcx, [move_to]
        test al, 1
        jne bgi_LBB2_36
        lea rcx, [line_to]
        test edi, edi
        je bgi_LBB2_36
        cmp dword[bold], 0
        lea rcx, [line_to]
        je bgi_LBB2_36
        mov rdi, qword[ctx]
        lea esi, [r15 + 1]
        lea ecx, [r14 + 1]
        mov edx, ebx
        mov r8d, r12d
        call qword[line]
        mov rdi, qword[ctx]
        mov esi, r15d
        mov edx, ebx
        call qword[move_to]
        lea rcx, [line_to]
bgi_LBB2_36:
        mov rdi, qword[ctx]
        mov esi, r14d
        mov edx, r12d
        call qword[rcx]
        add r13d, 2
        mov al, 1
        mov rdi, qword[rbp - 72]
        jmp bgi_LBB2_26
bgi_LBB2_37:
        mov rax, qword[rdi + 16]
        mov ecx, dword[rbp - 96]
        movzx eax, byte[rax + rcx]
        mov r14, qword[rbp - 104]
        add r14d, eax
        mov rbx, qword[rbp - 112]
        inc rbx
        jmp bgi_LBB2_21
bgi_LBB2_38:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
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
        db 72,79,84,32,75,69,89,83,58,0,83,112,97,99,101,32,45,32,102,111,110,116,32,108,105,115,116,47,116,104,105,115,32,109,101,115,115,97,103,101,47,100,101,109,111,59,0,60,45,62,32,97,114,114,111,119,115,32,45,32,114,111,116,97,116,101,32,116,101,120,116,32,115,116,114,105,110,103,59,0,86,32,45,32,116,111,103,103,108,101,32,118,101,114,116,105,99,97,108,32,97,108,105,103,110,109,101,110,116,59,0,72,32,45,32,116,111,103,103,108,101,32,104,111,114,105,122,111,110,116,97,108,32,97,108,105,103,110,109,101,110,116,59,0,91,44,93,32,45,32,115,99,97,108,101,32,111,110,32,88,32,97,120,105,115,59,0,65,44,90,32,45,32,115,99,97,108,101,32,111,110,32,89,32,97,120,105,115,59,0,66,44,73,32,45,32,116,111,103,103,108,101,32,98,111,108,100,32,38,32,105,116,97,108,105,99,32,109,111,100,101,59,0,82,32,45,32,114,101,115,101,116,32,102,111,110,116,32,111,112,116,105,111,110,115,59,0,70,49,46,46,70,49,49,32,45,32,115,101,108,101,99,116,32,102,111,110,116,59,0,69,115,99,32,45,32,99,108,111,115,101,32,100,101,109,111,32,58,45,40,0,0
bgi_L_str_13:
        db 84,104,105,115,32,105,115,32,97,32,83,97,109,112,108,101,32,116,101,120,116,33,0
bgi_L_str_14:
        db 70,111,110,116,32,110,97,109,101,32,32,83,116,97,116,117,115,32,32,73,68,32,32,32,70,105,108,101,110,97,109,101,0
bgi_L_str_15:
        db 52,53,54,55,56,57,65,66,67,68,69,0
bgi_L_str_16:
        db 108,111,97,100,101,100,0
bgi_L_str_17:
        db 110,111,116,32,102,111,117,110,100,0
bgi_L_str_18:
        db 83,111,114,114,121,44,32,110,111,32,118,101,99,116,111,114,32,102,111,110,116,32,42,46,67,72,82,32,102,111,117,110,100,46,0
bgi_L_str_19:
        db 66,71,73,70,79,78,84,46,73,78,67,32,100,101,109,111,32,45,32,70,79,78,84,32,102,111,110,116,0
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
