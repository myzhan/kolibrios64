; Generated native x86-64 assembly.
InputBox:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rbx, rdx
        mov r13, qword[rbp + 24]
        movq xmm0, r13
        movq xmm1, rdi
        punpcklqdq xmm1, xmm0
        movq xmm0, rdx
        movq xmm2, rsi
        punpcklqdq xmm2, xmm0
        test rcx, rcx
        sete al
        pxor xmm0, xmm0
        pcmpeqd xmm2, xmm0
        pcmpeqd xmm1, xmm0
        movdqa xmm0, xmm1
        shufps xmm0, xmm2, 221
        shufps xmm1, xmm2, 136
        andps xmm1, xmm0
        movmskps edx, xmm1
        test edx, edx
        setne dl
        push 3
        pop r12
        or dl, al
        jne ib_LBB0_1
        push 2
        pop r15
        test r9d, r9d
        je ib_LBB0_41
        mov r14, rsi
        mov dword[rbp - 48], r8d
        mov dword[rbp - 44], r9d
        mov qword[rbp - 64], rdi
        mov qword[rbp - 72], rcx
        mov rdi, rcx
        mov esi, 1000
        call ft_length
        cmp eax, 1000
        je ib_LBB0_41
        push 1
        pop rax
        xchg dword[busy], eax
        mov r15d, r12d
        test eax, eax
        jne ib_LBB0_41
        lea rax, [input_worker]
        mov qword[rbp - 120], rax
        mov qword[rbp - 112], r14
        mov qword[rbp - 104], rbx
        mov rax, qword[rbp - 72]
        mov qword[rbp - 96], rax
        mov dword[rbp - 76], -1
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        movzx r14d, r15w
        cmp r14d, 1025
        mov edi, 1024
        cmovae edi, r14d
        mov r8d, edi
        shr r8d, 2
        mov dword[rbp - 80], r8d
        mov r12d, r14d
        shr r12d, 1
        mov ebx, r15d
        shr ebx, 17
        mov eax, dword[rbp - 48]
        test al, 16
        jne ib_LBB0_6
        test al, 8
        jne ib_LBB0_10
        mov ebx, edi
        push 13
        pop rdi
        push 11
        pop rsi
        xor edx, edx
        xor ecx, ecx
        mov r12d, r8d
        xor r8d, r8d
        call native_call
        mov r8d, r12d
        mov edi, ebx
        mov rbx, rax
        movzx r12d, bx
        shr ebx, 16
        jmp ib_LBB0_10
ib_LBB0_1:
        mov r15d, r12d
ib_LBB0_41:
        mov eax, r15d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ib_LBB0_6:
        mov dword[rbp - 56], edi
        push 13
        pop rdi
        push 40
        pop rsi
        xor edx, edx
        xor ecx, ecx
        mov dword[rbp - 52], r8d
        xor r8d, r8d
        call native_call
        mov r8d, dword[rbp - 52]
        mov edi, dword[rbp - 56]
        test rax, rax
        js ib_LBB0_10
        mov rcx, rax
        movzx eax, cx
        mov r12d, edx
        shr r12d, 1
        and r12d, 32767
        add r12d, eax
        shr rcx, 16
        shr rdx, 16
        add edx, -24
        push 2
        pop rsi
        mov eax, edx
        cdq
        idiv esi
        add ecx, eax
        mov ebx, ecx
ib_LBB0_10:
        shr r15d, 16
        shr edi, 3
        sub r12d, edi
        sub r14d, r8d
        cmp r12d, r14d
        cmovl r14d, r12d
        xor eax, eax
        test r12d, r12d
        cmovs r14d, eax
        lea rcx, [rbp - 120]
        mov dword[rcx + 32], r14d
        lea edx, [rbx - 57]
        add r15d, -114
        cmp edx, r15d
        cmovl r15d, edx
        cmp ebx, 57
        cmovl r15d, eax
        mov dword[rcx + 36], r15d
        push 10
        pop rdi
        push 55
        pop rsi
        mov rdx, r13
        xor r8d, r8d
        call native_call
        push 3
        pop r15
        test rax, rax
        jle ib_LBB0_40
        mov r14, rax
        push 3
        pop rbx
ib_LBB0_12:
        push 10
        pop rdi
        push 36
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js ib_LBB0_21
        cmp qword[rbp + 16], 0
        sete r12b
        mov esi, 2051
        push 15
        pop rdi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13, rax
        bt r13d, 11
        setae al
        or al, r12b
        jne ib_LBB0_15
        call qword[rbp + 16]
ib_LBB0_15:
        test r13b, 2
        je ib_LBB0_17
        mov esi, 1129074260
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
ib_LBB0_17:
        test r13b, 1
        je ib_LBB0_19
        push 2
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
ib_LBB0_19:
        test r13b, 3
        je ib_LBB0_12
        push 13
        pop rdi
        push 99
        pop rsi
        push 4
        pop rdx
        mov rcx, r14
        xor r8d, r8d
        call native_call
        jmp ib_LBB0_12
ib_LBB0_21:
        push 13
        pop rdi
        push 99
        pop rsi
        push 4
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp dword[rbp - 76], 0
        js ib_LBB0_40
        cmp dword[rbp - 76], 0
        lea rbx, [prompt]
        cmove rbx, qword[rbp - 72]
        test byte[rbp - 48], 1
        jne ib_LBB0_23
        mov rdi, rbx
        mov esi, 1000
        call ft_length
        mov ecx, eax
        mov esi, dword[rbp - 44]
        cmp eax, esi
        mov rdi, qword[rbp - 64]
        jb ib_LBB0_36
        mov edx, esi
        dec rdx
        mov ecx, esi
ib_LBB0_33:
        test edx, edx
        je ib_LBB0_34
        mov esi, edx
        dec rdx
        dec ecx
        cmp byte[rbx + rsi], -64
        jl ib_LBB0_33
        jmp ib_LBB0_36
ib_LBB0_23:
        mov cl, byte[rbx]
        xor esi, esi
        cmp cl, 45
        sete sil
        add rsi, rbx
        xor edi, edi
        mov r9d, dword[rbp - 44]
        push 10
        pop r10
ib_LBB0_24:
        mov al, byte[rsi]
        add al, -48
        cmp al, 9
        ja ib_LBB0_27
        inc rsi
        movzx eax, al
        imul r8, rdi, 10
        add r8, rax
        not rax
        xor edx, edx
        div r10
        cmp rdi, rax
        mov rdi, r8
        jbe ib_LBB0_24
        push 1
        pop r15
        jmp ib_LBB0_40
ib_LBB0_27:
        mov rax, rdi
        neg rax
        cmp cl, 45
        cmovne rax, rdi
        cmp r9d, 8
        push 8
        pop rcx
        cmovb ecx, r9d
        xor edx, edx
        mov rsi, qword[rbp - 64]
ib_LBB0_28:
        cmp rcx, rdx
        je ib_LBB0_29
        mov byte[rsi + rdx], al
        shr rax, 8
        inc rdx
        jmp ib_LBB0_28
ib_LBB0_29:
        xor r15d, r15d
        test rax, rax
        setne r15b
        jmp ib_LBB0_39
ib_LBB0_34:
        xor ecx, ecx
ib_LBB0_36:
        mov ecx, ecx
        xor edx, edx
ib_LBB0_37:
        cmp rcx, rdx
        je ib_LBB0_38
        mov sil, byte[rbx + rdx]
        mov byte[rdi + rdx], sil
        inc rdx
        jmp ib_LBB0_37
ib_LBB0_38:
        mov byte[rdi + rcx], 0
        xor r15d, r15d
        cmp ecx, eax
        setb r15b
ib_LBB0_39:
        add r15d, r15d
ib_LBB0_40:
        mov dword[busy], 0
        jmp ib_LBB0_41
ft_length:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
ib_LBB1_1:
        cmp rcx, rax
        je ib_LBB1_4
        cmp byte[rdi + rax], 0
        je ib_LBB1_5
        inc rax
        jmp ib_LBB1_1
ib_LBB1_4:
        mov eax, ecx
ib_LBB1_5:
        pop rbp
        ret
input_worker:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        push 13
        pop rdi
        push 99
        pop rsi
        push 14
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js ib_LBB2_76
        xor r12d, r12d
        push 13
        pop r14
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, qword[rbx + 8]
        mov r13d, 255
        mov rdi, r15
        mov esi, 255
        call ft_length
        mov ecx, eax
        push 35
        pop rsi
        mov rdi, r14
        mov rdx, r15
        xor r8d, r8d
        call native_call
        movzx edx, word[rbx + 40]
        or rdx, 5898240
        movzx eax, word[rbx + 32]
        mov ecx, dword[rbx + 36]
        shl ecx, 16
        or ecx, eax
        push 31
        pop rsi
        mov rdi, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        js ib_LBB2_76
        mov eax, dword[rbx + 40]
        add eax, -32
        push 8
        pop rcx
        cdq
        idiv ecx
        cmp eax, r13d
        cmovb r13d, eax
        mov dword[cells], r13d
        mov r15, qword[rbx + 24]
        mov rdi, r15
        mov esi, 1000
        call ft_length
        cmp eax, 1000
        cmove eax, r12d
        lea r14, [prompt]
ib_LBB2_3:
        cmp rax, r12
        je ib_LBB2_5
        mov cl, byte[r15 + r12]
        mov byte[r12 + r14], cl
        inc r12
        jmp ib_LBB2_3
ib_LBB2_5:
        and dword[view_start], 0
        mov byte[rax + r14], 0
        and dword[anchor], 0
        mov dword[caret], eax
        and qword[edit_error], 0
        mov rdi, rbx
        call draw
        push 15
        pop r12
        push -1
        pop r15
        mov qword[rbp - 56], rbx
ib_LBB2_6:
        mov esi, 2067
        mov rdi, r12
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13, rax
        mov rax, -9223372036854775792
        test r13, rax
        jne ib_LBB2_70
        bt r13d, 11
        jae ib_LBB2_9
        mov rdi, rbx
        call draw
ib_LBB2_9:
        test r13b, 2
        je ib_LBB2_23
        mov esi, 1129074260
        push 3
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        bt edx, 8
        jae ib_LBB2_23
        mov edx, dword[rbx + 40]
        movzx ecx, ax
        mov esi, ecx
        sub esi, edx
        lea edi, [rsi + 144]
        cmp edi, 63
        ja ib_LBB2_13
        mov rsi, rax
        shr rsi, 16
        add esi, -84
        cmp esi, -24
        jb ib_LBB2_15
        jmp ib_LBB2_74
ib_LBB2_13:
        add esi, 72
        cmp esi, 63
        ja ib_LBB2_15
        mov rsi, rax
        shr rsi, 16
        add esi, -84
        cmp esi, -25
        ja ib_LBB2_70
ib_LBB2_15:
        add edx, -16
        add ecx, -8
        cmp ecx, edx
        jae ib_LBB2_23
        shr rax, 16
        add eax, -55
        cmp eax, -24
        jb ib_LBB2_23
        mov eax, ecx
        cdq
        push 8
        pop rcx
        idiv ecx
        mov r15d, eax
        mov r12d, dword[view_start]
ib_LBB2_18:
        mov dword[caret], r12d
        test r15d, r15d
        je ib_LBB2_22
        mov edi, r12d
        cmp byte[rdi + r14], 0
        je ib_LBB2_22
        add rdi, r14
        call name_cells
        sub r15d, eax
        jb ib_LBB2_22
        mov edi, r12d
        call next_char
        mov r12d, eax
        jmp ib_LBB2_18
ib_LBB2_22:
        mov dword[anchor], r12d
        mov rbx, qword[rbp - 56]
        mov rdi, rbx
        call field
        push 15
        pop r12
        push -1
        pop r15
ib_LBB2_23:
        test r13b, 1
        je ib_LBB2_6
        mov rbx, r15
        call text_key_event
        mov r15, rax
        mov rcx, -1103806595072
        and rax, rcx
        mov rcx, 120259084288
        cmp rax, rcx
        je ib_LBB2_71
        mov r13, r15
        shr r13, 32
        cmp r13d, 1
        je ib_LBB2_72
        push 13
        pop rdi
        push 41
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test dl, 4
        jne ib_LBB2_35
ib_LBB2_27:
        test dl, 3
        je ib_LBB2_29
        mov edi, r13d
        push 1
        pop rsi
        call move_editor
        test eax, eax
        jne ib_LBB2_63
ib_LBB2_29:
        and qword[edit_error], 0
        mov edi, r13d
        xor esi, esi
        call move_editor
        test eax, eax
        jne ib_LBB2_63
        cmp r13d, 339
        je ib_LBB2_32
        cmp r13d, 14
        jne ib_LBB2_50
ib_LBB2_32:
        mov edi, dword[caret]
        cmp edi, dword[anchor]
        jne ib_LBB2_61
        cmp r13d, 14
        jne ib_LBB2_59
        call prev_char
        jmp ib_LBB2_60
ib_LBB2_35:
        cmp r13d, 30
        jne ib_LBB2_39
        mov rdi, r14
        mov esi, 1000
        call ft_length
        mov dword[caret], eax
        and dword[anchor], 0
ib_LBB2_37:
        and qword[edit_error], 0
ib_LBB2_38:
        push 15
        pop r12
        jmp ib_LBB2_63
ib_LBB2_39:
        lea eax, [r13 - 45]
        cmp eax, 1
        ja ib_LBB2_42
        mov eax, dword[caret]
        mov r15d, dword[anchor]
        cmp eax, r15d
        jne ib_LBB2_45
        mov rdi, r14
        mov esi, 1000
        call ft_length
        mov r15d, eax
        xor r12d, r12d
        jmp ib_LBB2_46
ib_LBB2_42:
        cmp r13d, 47
        jne ib_LBB2_27
        mov esi, 1000
        lea r15, [name_shortcut.edit_scratch]
        mov rdi, r15
        call text_clip_read
        test rax, rax
        jle ib_LBB2_57
        mov rdi, r15
        mov esi, eax
        jmp ib_LBB2_62
ib_LBB2_45:
        mov r12d, r15d
        cmovb r12d, eax
        cmova r15d, eax
ib_LBB2_46:
        mov esi, r15d
        sub esi, r12d
        jbe ib_LBB2_48
        mov edi, r12d
        add rdi, r14
        call text_clip_push
        test rax, rax
        js ib_LBB2_58
ib_LBB2_48:
        cmp r13d, 45
        jne ib_LBB2_37
        mov dword[anchor], r12d
        mov dword[caret], r15d
        lea rdi, [ib_L_str_3]
        xor esi, esi
        call replace_text
        jmp ib_LBB2_37
ib_LBB2_50:
        lea eax, [r15 - 32]
        cmp eax, 1114080
        setb al
        lea ecx, [r15 - 57344]
        cmp ecx, -2048
        setb cl
        and cl, al
        cmp cl, 1
        jne ib_LBB2_63
        push 1
        pop rax
        cmp r15d, 128
        jb ib_LBB2_54
        push 2
        pop rax
        cmp r15d, 2048
        jb ib_LBB2_54
        cmp r15d, 65536
        push 4
        pop rax
        sbb eax, 0
ib_LBB2_54:
        mov esi, eax
        mov rax, rsi
ib_LBB2_55:
        cmp rax, 1
        jbe ib_LBB2_64
        mov ecx, r15d
        and cl, 63
        or cl, -128
        mov byte[rbp + rax - 45], cl
        dec rax
        shr r15d, 6
        jmp ib_LBB2_55
ib_LBB2_57:
        lea rax, [ib_L_str_4]
        mov qword[edit_error], rax
        jmp ib_LBB2_63
ib_LBB2_58:
        lea rax, [ib_L_str_2]
        mov qword[edit_error], rax
        jmp ib_LBB2_38
ib_LBB2_59:
        call next_char
ib_LBB2_60:
        mov dword[anchor], eax
ib_LBB2_61:
        lea rdi, [ib_L_str_3]
        xor esi, esi
ib_LBB2_62:
        call replace_text
ib_LBB2_63:
        mov r13, qword[rbp - 56]
        mov rdi, r13
        call field
        mov r15, rbx
        mov rbx, r13
        jmp ib_LBB2_6
ib_LBB2_64:
        cmp rsi, 1
        je ib_LBB2_67
        cmp esi, 2
        jne ib_LBB2_68
        mov eax, 192
        jmp ib_LBB2_69
ib_LBB2_67:
        xor eax, eax
        jmp ib_LBB2_69
ib_LBB2_68:
        xor eax, eax
        cmp esi, 3
        setne al
        or eax, 14
        shl eax, 4
ib_LBB2_69:
        or eax, r15d
        mov byte[rbp - 44], al
        lea rdi, [rbp - 44]
        jmp ib_LBB2_62
ib_LBB2_70:
        xor eax, eax
        jmp ib_LBB2_75
ib_LBB2_71:
        push 1
        pop rax
        jmp ib_LBB2_73
ib_LBB2_72:
        xor eax, eax
ib_LBB2_73:
        mov rbx, qword[rbp - 56]
ib_LBB2_75:
        mov dword[rbx + 44], eax
ib_LBB2_76:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ib_LBB2_74:
        push 1
        pop rax
        jmp ib_LBB2_75
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov edx, dword[rdi + 40]
        push 90
        pop rcx
        xor edi, edi
        xor esi, esi
        mov r8d, 15265265
        call rect
        mov rdx, qword[rbx + 16]
        push 8
        pop rdi
        mov esi, edi
        call text
        mov edi, -144
        add edi, dword[rbx + 40]
        push 60
        pop r15
        push 64
        pop r14
        push 24
        pop r12
        mov esi, r15d
        mov edx, r14d
        mov ecx, r12d
        mov r8d, 10468050
        call rect
        mov edi, dword[rbx + 40]
        add edi, -72
        mov esi, r15d
        mov edx, r14d
        mov ecx, r12d
        mov r8d, 12175832
        call rect
        mov edi, dword[rbx + 40]
        add edi, -120
        lea rdx, [ib_L_str]
        mov esi, r14d
        call text
        mov edi, dword[rbx + 40]
        add edi, -64
        lea rdx, [ib_L_str_1]
        mov esi, r14d
        call text
        mov rdi, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp field
field:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1064
        mov qword[rbp - 80], rdi
        mov r15d, dword[view_start]
        mov ebx, dword[caret]
        cmp r15d, ebx
        jbe ib_LBB4_2
        and dword[view_start], 0
        xor r15d, r15d
ib_LBB4_2:
        xor r13d, r13d
        lea r14, [prompt]
        mov r12d, r15d
ib_LBB4_3:
        cmp r12d, ebx
        jae ib_LBB4_4
        mov edi, r12d
        add rdi, r14
        call name_cells
        add r13d, eax
        mov edi, r12d
        call next_char
        mov r12d, eax
        jmp ib_LBB4_3
ib_LBB4_4:
        mov dword[rbp - 44], ebx
        mov ebx, dword[cells]
ib_LBB4_5:
        mov r12d, r15d
        cmp r13d, ebx
        jbe ib_LBB4_7
        add r12, r14
        mov rdi, r12
        call name_cells
        sub r13d, eax
        mov edi, r15d
        call next_char
        mov r15d, eax
        mov dword[view_start], eax
        jmp ib_LBB4_5
ib_LBB4_7:
        mov qword[rbp - 88], r13
        mov ecx, dword[anchor]
        mov eax, dword[rbp - 44]
        cmp eax, ecx
        mov edx, ecx
        cmova edx, eax
        mov dword[rbp - 52], edx
        cmovb ecx, eax
        mov dword[rbp - 48], ecx
        mov qword[rbp - 64], 0
        mov dword[rbp - 44], 0
        xor eax, eax
        mov dword[rbp - 68], ebx
ib_LBB4_8:
        cmp r15d, dword[rbp - 52]
        jae ib_LBB4_11
        mov edi, r15d
        add rdi, r14
        mov ebx, eax
        call name_cells
        mov r13d, eax
        mov eax, ebx
        mov ebx, dword[rbp - 68]
        add r13d, eax
        cmp r13d, ebx
        ja ib_LBB4_11
        mov edi, r15d
        call next_char
        mov r15d, eax
        cmp eax, dword[rbp - 48]
        mov rax, qword[rbp - 64]
        cmovbe eax, r13d
        mov qword[rbp - 64], rax
        mov eax, dword[rbp - 44]
        cmovbe eax, r13d
        mov dword[rbp - 44], eax
        mov eax, r13d
        jmp ib_LBB4_8
ib_LBB4_11:
        mov dword[rbp - 52], eax
        sub eax, dword[rbp - 44]
        mov dword[rbp - 48], eax
        add r14, r12
        xor r12d, r12d
ib_LBB4_13:
        mov r15b, byte[r14]
        mov r13d, r12d
        test r15b, r15b
        je ib_LBB4_20
        test ebx, ebx
        je ib_LBB4_20
        mov rdi, r14
        call name_cells
        sub ebx, eax
        jb ib_LBB4_20
        mov byte[rbp + r13 - 1104], r15b
        lea ecx, [r12 + 1]
        xor eax, eax
ib_LBB4_17:
        cmp eax, 3
        je ib_LBB4_12
        mov dl, byte[r14 + rax + 1]
        cmp dl, -65
        jg ib_LBB4_12
        lea rsi, [rcx + rax]
        mov esi, esi
        mov byte[rbp + rsi - 1104], dl
        inc rax
        jmp ib_LBB4_17
ib_LBB4_12:
        add r12d, eax
        inc r12d
        add r14, rax
        inc r14
        jmp ib_LBB4_13
ib_LBB4_20:
        mov byte[rbp + r13 - 1104], 0
        mov rbx, qword[rbp - 80]
        mov edx, dword[rbx + 40]
        add edx, -16
        cmp qword[edit_error], 0
        mov eax, 4613761
        mov r8d, 12595248
        cmove r8d, eax
        push 8
        pop rdi
        push 31
        pop rsi
        push 24
        pop rcx
        call rect
        mov edx, dword[rbx + 40]
        add edx, -18
        push 9
        pop rdi
        push 32
        pop rsi
        push 22
        pop rcx
        mov r8d, 16777215
        call rect
        mov eax, dword[rbp - 52]
        cmp eax, dword[rbp - 44]
        je ib_LBB4_22
        mov rax, qword[rbp - 64]
        lea edi, [8*rax + 12]
        mov edx, dword[rbp - 48]
        shl edx, 3
        push 35
        pop rsi
        push 16
        pop rcx
        mov r8d, 11325418
        call rect
ib_LBB4_22:
        push 12
        pop rdi
        push 35
        pop rsi
        lea rdx, [rbp - 1104]
        call text
        mov rax, qword[rbp - 88]
        lea edi, [8*rax + 12]
        push 34
        pop rsi
        push 1
        pop rdx
        push 18
        pop rcx
        mov r8d, 2105376
        call rect
        add rsp, 1064
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
move_editor:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, esi
        xor eax, eax
        cmp edi, 327
        je ib_LBB5_13
        cmp edi, 331
        je ib_LBB5_5
        cmp edi, 333
        je ib_LBB5_9
        cmp edi, 335
        jne ib_LBB5_16
        lea rdi, [prompt]
        mov esi, 1000
        call ft_length
        jmp ib_LBB5_13
ib_LBB5_5:
        mov edi, dword[caret]
        test ebx, ebx
        jne ib_LBB5_8
        mov eax, dword[anchor]
        cmp eax, edi
        jne ib_LBB5_7
ib_LBB5_8:
        call prev_char
        jmp ib_LBB5_13
ib_LBB5_9:
        mov edi, dword[caret]
        test ebx, ebx
        jne ib_LBB5_12
        mov eax, dword[anchor]
        cmp eax, edi
        jne ib_LBB5_11
ib_LBB5_12:
        call next_char
ib_LBB5_13:
        mov dword[caret], eax
        test ebx, ebx
        jne ib_LBB5_15
        mov dword[anchor], eax
ib_LBB5_15:
        and qword[edit_error], 0
        push 1
        pop rax
ib_LBB5_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
ib_LBB5_7:
        cmova eax, edi
        jmp ib_LBB5_13
ib_LBB5_11:
        cmovb eax, edi
        jmp ib_LBB5_13
rect:
        push rbp
        mov rbp, rsp
        test edx, edx
        jle ib_LBB6_1
        shl edi, 16
        movzx edx, dx
        or edx, edi
        shl esi, 16
        or ecx, esi
        mov r8d, r8d
        push 13
        pop rdi
        mov esi, 157
        pop rbp
        jmp native_call
ib_LBB6_1:
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        mov r8, rdx
        mov edx, edi
        shl edx, 16
        or edx, esi
        push 13
        pop rdi
        mov esi, 159
        mov ecx, 2952790016
        pop rbp
        jmp native_call
name_cells:
        push rbp
        mov rbp, rsp
        mov cl, byte[rdi]
        add cl, 29
        push 1
        pop rax
        cmp cl, 6
        ja ib_LBB8_3
        cmp byte[rdi + 1], -65
        jg ib_LBB8_3
        xor eax, eax
        cmp byte[rdi + 2], -64
        setl al
        inc eax
ib_LBB8_3:
        pop rbp
        ret
next_char:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov edx, edi
        lea rcx, [prompt]
        cmp byte[rdx + rcx], 0
        je ib_LBB9_2
ib_LBB9_1:
        inc eax
        cmp byte[rax + rcx], -64
        jl ib_LBB9_1
ib_LBB9_2:
        pop rbp
        ret
replace_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, esi
        mov rbx, rdi
        lea r14, [prompt]
        mov rdi, r14
        mov esi, 1000
        call ft_length
        mov ecx, dword[caret]
        mov edi, dword[anchor]
        cmp ecx, edi
        mov edx, edi
        cmovb edx, ecx
        mov r9d, edi
        cmova r9d, ecx
        mov esi, r15d
        mov r8d, eax
        sub r8d, r9d
        add r8d, edx
        mov r10d, 1000
        sub r10, r8
        cmp r10, rsi
        jbe ib_LBB10_1
        xor r10d, r10d
        lea r8, [ib_L_str_7]
ib_LBB10_3:
        cmp rsi, r10
        je ib_LBB10_6
        mov r11b, byte[rbx + r10]
        cmp r11b, 32
        jb ib_LBB10_16
        inc r10
        cmp r11b, 127
        jne ib_LBB10_3
        jmp ib_LBB10_16
ib_LBB10_1:
        lea r8, [ib_L_str_5]
        jmp ib_LBB10_16
ib_LBB10_6:
        lea r8d, [rdx + r15]
        cmp r8d, r9d
        jbe ib_LBB10_10
        lea r10d, [rax + 1]
        mov r11d, r9d
        add r15d, eax
        add r15d, edx
        sub r15d, r9d
ib_LBB10_8:
        cmp r10, r11
        jbe ib_LBB10_11
        mov al, byte[r10 + r14 - 1]
        dec r10
        mov r9d, r15d
        mov byte[r9 + r14], al
        dec r15d
        jmp ib_LBB10_8
ib_LBB10_10:
        jae ib_LBB10_11
        mov r10d, r8d
ib_LBB10_18:
        cmp r9d, eax
        ja ib_LBB10_11
        mov r11d, r9d
        mov r11b, byte[r11 + r14]
        mov r15d, r10d
        mov byte[r15 + r14], r11b
        inc r9d
        inc r10d
        jmp ib_LBB10_18
ib_LBB10_11:
        cmp rdi, rcx
        cmovb rcx, rdi
        xor eax, eax
ib_LBB10_12:
        cmp rsi, rax
        je ib_LBB10_13
        mov dil, byte[rbx + rax]
        lea r9d, [rcx + rax]
        mov byte[r9 + r14], dil
        inc rax
        jmp ib_LBB10_12
ib_LBB10_13:
        cmp dword[view_start], edx
        jbe ib_LBB10_15
        mov dword[view_start], edx
ib_LBB10_15:
        mov dword[anchor], r8d
        mov dword[caret], r8d
        xor r8d, r8d
ib_LBB10_16:
        mov qword[edit_error], r8
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
prev_char:
        push rbp
        mov rbp, rsp
        test edi, edi
        je ib_LBB11_1
        mov eax, edi
        mov ecx, edi
        dec rcx
        lea rdx, [prompt]
ib_LBB11_3:
        test ecx, ecx
        je ib_LBB11_1
        mov esi, ecx
        dec rcx
        dec eax
        cmp byte[rsi + rdx], -64
        jl ib_LBB11_3
        jmp ib_LBB11_5
ib_LBB11_1:
        xor eax, eax
ib_LBB11_5:
        pop rbp
        ret
ib_L_str:
        db 79,75,0
ib_L_str_1:
        db 67,97,110,99,101,108,0
ib_L_str_2:
        db 67,111,117,108,100,32,110,111,116,32,99,111,112,121,32,116,104,101,32,116,101,120,116,46,0
ib_L_str_3:
        db 1 dup 0
ib_L_str_4:
        db 67,97,110,110,111,116,32,112,97,115,116,101,32,116,104,105,115,32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,97,115,32,116,101,120,116,46,0
ib_L_str_5:
        db 84,101,120,116,32,116,111,111,32,108,111,110,103,46,0
ib_L_str_7:
        db 79,110,108,121,32,115,105,110,103,108,101,45,108,105,110,101,32,116,101,120,116,32,105,115,32,97,108,108,111,119,101,100,46,0
virtual at image_end
        align 4
busy:
        rb 4
        align 16
prompt:
        rb 1000
        align 4
cells:
        rb 4
        align 4
caret:
        rb 4
        align 4
view_start:
        rb 4
        align 4
anchor:
        rb 4
        align 8
edit_error:
        rb 8
        align 16
name_shortcut.edit_scratch:
        rb 2000
assert $ - image_end <= 4096
end virtual
