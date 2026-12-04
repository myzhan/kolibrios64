; Generated native x86-64 assembly.
notes_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je notes_LBB0_1
        mov rax, rdi
        cmp byte[rdi], 0
        lea rdi, [notes_L_str]
        cmovne rdi, rax
        jmp notes_LBB0_3
notes_LBB0_1:
        lea rdi, [notes_L_str]
notes_LBB0_3:
        mov qword[path], rdi
        lea rsi, [contents]
        mov edx, 4096
        call load_bounded
        cmp rax, -3
        je notes_LBB0_32
        mov r14, rax
        cmp rax, 5
        jl notes_LBB0_31
        lea rbx, [contents]
        lea rdx, [notes_L_str_2]
        push 5
        pop r15
        mov rdi, rbx
        mov esi, r15d
        call equals
        test eax, eax
        je notes_LBB0_31
        mov eax, r14d
        lea rcx, [notes]
        xor edx, edx
        mov rsi, rcx
notes_LBB0_7:
        mov r8d, r15d
        cmp rdx, 12
        ja notes_LBB0_12
        cmp r15d, r14d
        jae notes_LBB0_12
        xor edi, edi
        cmp byte[r8 + rbx], 13
        sete dil
        add rdi, r8
        cmp byte[rbx + rdi], 10
        jne notes_LBB0_31
        lea r8d, [rdi + 1]
        cmp r8d, r14d
        je notes_LBB0_11
        mov r8d, r8d
        movzx r8d, byte[r8 + rbx]
        cmp r8d, 45
        je notes_LBB0_18
        cmp r8d, 43
        jne notes_LBB0_31
notes_LBB0_18:
        lea r9d, [rdi + 2]
        cmp byte[r9 + rbx], 32
        jne notes_LBB0_31
        add edi, 3
        xor r9d, r9d
        cmp r8b, 43
        sete r9b
        imul r8, rdx, 132
        mov dword[r8 + rcx + 128], r9d
        cmp edi, r14d
        mov r15d, edi
        cmovbe r15d, r14d
        xor r8d, r8d
notes_LBB0_20:
        lea r9, [rdi + r8]
        cmp r9, rax
        jae notes_LBB0_27
        movzx r9d, byte[rbx + r9]
        cmp r9d, 10
        je notes_LBB0_26
        cmp r9d, 13
        je notes_LBB0_26
        cmp r8, 126
        ja notes_LBB0_31
        test r9b, r9b
        je notes_LBB0_31
        mov byte[rsi + r8], r9b
        inc r8
        jmp notes_LBB0_20
notes_LBB0_26:
        add r8d, edi
        mov r15d, r8d
notes_LBB0_27:
        inc rdx
        add rsi, 132
        jmp notes_LBB0_7
notes_LBB0_11:
        mov r8, rax
        jmp notes_LBB0_12
notes_LBB0_13:
        movzx ecx, byte[r8 + rbx]
        cmp ecx, 13
        je notes_LBB0_15
        cmp ecx, 10
        jne notes_LBB0_28
notes_LBB0_15:
        inc r8
notes_LBB0_12:
        cmp r8, rax
        jae notes_LBB0_32
        jmp notes_LBB0_13
notes_LBB0_28:
        add r14d, -2
        cmp r14d, r8d
        jne notes_LBB0_31
        cmp cl, 45
        jne notes_LBB0_31
        inc r8d
        cmp byte[r8 + rbx], 32
        je notes_LBB0_32
notes_LBB0_31:
        mov byte[locked], 1
notes_LBB0_32:
        mov dword[left], 150
        mov dword[top], 50
        xor edi, edi
        call geometry
        lea rbx, [notes_L_str_1]
        mov rdi, rbx
        call length
        mov ecx, eax
        push 13
        pop r14
        push 35
        pop rsi
        mov rdi, r14
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov eax, dword[top]
        shl eax, 16
        or eax, dword[left]
        movsxd rcx, eax
        push 31
        pop rsi
        mov edx, 20971790
        mov rdi, r14
        xor r8d, r8d
        call native_call
notes_LBB0_33:
        call draw
        push 13
        pop r15
notes_LBB0_34:
        push 15
        pop rdi
        push 7
        pop rsi
        push 25
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov rdi, r15
        push 40
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js notes_LBB0_39
        mov rcx, rax
        shr rcx, 16
        add ecx, -24
        js notes_LBB0_39
        movzx eax, ax
        cmp dword[left], eax
        jne notes_LBB0_38
        cmp dword[top], ecx
        je notes_LBB0_39
notes_LBB0_38:
        mov dword[left], eax
        mov dword[top], ecx
        push 1
        pop rdi
        call geometry
notes_LBB0_39:
        test bl, 6
        je notes_LBB0_57
        call notes_pointer
        mov r14, rax
        movzx r12d, r14w
        shr rax, 40
        and eax, 1
        cmp r14d, 1441792
        setb cl
        lea edx, [r12 - 247]
        cmp edx, 16
        setb dl
        and dl, cl
        test dl, al
        jne notes_LBB0_92
        mov r13, r14
        shr r13, 32
        test r13w, 768
        sete al
        lea ecx, [r14 - 1966080]
        cmp ecx, 18743296
        setae cl
        or cl, al
        jne notes_LBB0_57
        mov eax, r14d
        shr eax, 16
        add eax, -30
        xor edx, edx
        push 22
        pop rcx
        div ecx
        mov sil, byte[locked]
        mov edx, dword[active]
        mov ecx, eax
        test sil, sil
        jne notes_LBB0_48
        test byte[confirm], 1
        je notes_LBB0_48
        bt r13d, 8
        jae notes_LBB0_48
        cmp eax, edx
        jne notes_LBB0_48
        cmp r12d, 218
        jb notes_LBB0_48
        imul rax, rcx, 132
        xor ecx, ecx
        lea rdx, [notes]
        mov byte[rax + rdx], cl
        and dword[rax + rdx + 128], 0
        and dword[cursor], 0
        mov byte[confirm], cl
        call save_notes
        jmp notes_LBB0_56
notes_LBB0_48:
        mov byte[rbp - 48], sil
        mov qword[rbp - 64], rcx
        mov ecx, dword[cursor]
        lea r15d, [rcx - 38]
        cmp ecx, 39
        mov ecx, 0
        cmovl r15d, ecx
        cmp edx, eax
        cmovne r15d, ecx
        mov dword[rbp - 52], eax
        mov edi, eax
        call select_row
        bt r13d, 9
        jb notes_LBB0_49
        lea eax, [r12 - 29]
        cmp eax, -12
        setb al
        or byte[rbp - 48], al
        je notes_LBB0_51
        xor eax, eax
        cmp r12d, 30
        jb notes_LBB0_54
        add r14d, -30
        mov eax, r14d
        xor edx, edx
        mov cx, 6
        div cx
        movzx eax, ax
notes_LBB0_54:
        add eax, r15d
        mov dword[cursor], eax
        mov edi, dword[rbp - 52]
        call select_row
        jmp notes_LBB0_55
notes_LBB0_49:
        mov byte[confirm], 1
        jmp notes_LBB0_55
notes_LBB0_51:
        imul rax, qword[rbp - 64], 132
        lea rcx, [notes]
        xor byte[rax + rcx + 128], 1
        call save_notes
notes_LBB0_55:
        push 13
        pop r15
notes_LBB0_56:
        call draw
notes_LBB0_57:
        test bl, 1
        je notes_LBB0_34
        call key_event
        mov ebx, eax
        test bx, bx
        js notes_LBB0_34
        mov r12d, ebx
        sar r12d, 8
        cmp r12d, 1
        je notes_LBB0_92
        mov r15d, dword[active]
        imul r14, r15, 132
        lea rax, [notes]
        lea r13, [rax + r14]
        mov rdi, r13
        call length
        mov byte[confirm], 0
        cmp r12d, 327
        je notes_LBB0_67
        cmp r12d, 336
        je notes_LBB0_66
        cmp r12d, 335
        je notes_LBB0_68
        cmp r12d, 328
        jne notes_LBB0_69
        dec r15d
        jmp notes_LBB0_65
notes_LBB0_66:
        inc r15d
notes_LBB0_65:
        mov edi, r15d
        call select_row
        jmp notes_LBB0_33
notes_LBB0_68:
        mov dword[cursor], eax
        jmp notes_LBB0_33
notes_LBB0_67:
        and dword[cursor], 0
        jmp notes_LBB0_33
notes_LBB0_69:
        cmp r12d, 331
        sete cl
        mov edi, dword[cursor]
        test edi, edi
        setne dl
        and dl, cl
        cmp dl, 1
        jne notes_LBB0_71
        dec edi
        mov dword[cursor], edi
        jmp notes_LBB0_33
notes_LBB0_71:
        cmp r12d, 333
        sete cl
        cmp edi, eax
        setl dl
        and dl, cl
        cmp dl, 1
        jne notes_LBB0_73
        inc edi
        mov dword[cursor], edi
        jmp notes_LBB0_33
notes_LBB0_73:
        mov qword[rbp - 48], r13
        movzx r13d, bl
        movsxd rcx, edi
        cmp byte[locked], 0
        jne notes_LBB0_33
        movsxd r15, eax
        cmp r12d, 57
        jne notes_LBB0_81
        mov r12d, eax
        call notes_modifiers
        test al, 12
        je notes_LBB0_76
        mov eax, dword[active]
        imul rax, rax, 132
        lea rcx, [notes]
        xor dword[rax + rcx + 128], 1
        jmp notes_LBB0_91
notes_LBB0_81:
        test edi, edi
        setne dl
        cmp r12d, 14
        sete sil
        and sil, dl
        cmp sil, 1
        jne notes_LBB0_85
        dec edi
        mov dword[cursor], edi
        movsxd rcx, edi
        lea rax, [notes]
        add rax, r14
        inc rax
notes_LBB0_83:
        cmp rcx, r15
        jge notes_LBB0_91
        mov dl, byte[rax + rcx]
        mov byte[rax + rcx - 1], dl
        inc rcx
        jmp notes_LBB0_83
notes_LBB0_85:
        cmp edi, eax
        setl dl
        cmp r12d, 339
        sete sil
        and sil, dl
        cmp sil, 1
        jne notes_LBB0_77
        lea rax, [notes]
        add rax, r14
        inc rax
notes_LBB0_87:
        cmp rcx, r15
        jge notes_LBB0_91
        mov dl, byte[rax + rcx]
        mov byte[rax + rcx - 1], dl
        inc rcx
        jmp notes_LBB0_87
notes_LBB0_76:
        mov edi, dword[cursor]
        mov eax, r12d
notes_LBB0_77:
        cmp r13d, 32
        setae cl
        cmp r13d, 127
        setne dl
        and dl, cl
        cmp eax, 127
        setl cl
        and cl, dl
        cmp cl, 1
        jne notes_LBB0_33
        movsxd rax, edi
        lea rcx, [notes]
        add rcx, r14
        inc rcx
        mov rsi, qword[rbp - 48]
notes_LBB0_79:
        cmp r15, rax
        jl notes_LBB0_80
        mov dl, byte[rcx + r15 - 1]
        mov byte[rcx + r15], dl
        dec r15
        jmp notes_LBB0_79
notes_LBB0_80:
        lea ecx, [rax + 1]
        mov dword[cursor], ecx
        mov byte[rsi + rax], bl
notes_LBB0_91:
        call save_notes
        jmp notes_LBB0_33
notes_LBB0_92:
        cmp dword[save_failed], 0
        je notes_LBB0_93
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp save_notes
notes_LBB0_93:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
geometry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 60], edi
        lea rdi, [notes_L_str_3]
        lea rsi, [settings]
        mov edx, 8192
        call load_bounded
        mov rdx, rax
        test rax, rax
        sets al
        cmp rdx, -3
        setne cl
        test al, cl
        jne notes_LBB1_62
        xor edi, edi
        test rdx, rdx
        cmovle rdx, rdi
        mov r11d, edx
        mov cl, 1
        mov dword[rbp - 64], ecx
        mov qword[rbp - 96], 0
        xor ebx, ebx
        xor r9d, r9d
        mov rax, rdx
        mov qword[rbp - 72], rdx
        mov qword[rbp - 56], r11
notes_LBB1_2:
        lea r10, [settings]
notes_LBB1_3:
        mov qword[rbp - 88], rdi
        mov qword[rbp - 80], rbx
        mov r13d, r9d
notes_LBB1_4:
        mov r8, rax
        cmp r13d, r8d
        jae notes_LBB1_50
        mov r15d, r13d
        mov esi, r13d
        neg esi
        mov rcx, r15
notes_LBB1_6:
        cmp r11, rcx
        je notes_LBB1_7
        movzx edx, byte[rcx + r10]
        cmp edx, 10
        je notes_LBB1_11
        cmp edx, 13
        je notes_LBB1_11
        inc rcx
        dec esi
        jmp notes_LBB1_6
notes_LBB1_11:
        mov r14d, esi
        neg r14d
        xor ecx, ecx
        cmp dl, 13
        sete cl
        mov r9d, ecx
        sub r9d, esi
        cmp r9d, r8d
        jae notes_LBB1_13
        mov edx, r9d
        xor r9d, r9d
        cmp byte[rdx + r10], 10
        sete r9b
        add r9d, ecx
        sub r9d, esi
        jmp notes_LBB1_13
notes_LBB1_7:
        mov r14d, r8d
        mov r9d, r8d
notes_LBB1_13:
        lea rdi, [r10 + r15]
        cmp byte[r15 + r10], 91
        jne notes_LBB1_15
        mov esi, r14d
        sub esi, r13d
        lea rdx, [notes_L_str_4]
        mov ebx, r9d
        mov r12, rdi
        call equals
        mov rdi, r12
        mov r9d, ebx
        mov r11, qword[rbp - 56]
        mov r8, qword[rbp - 72]
        lea r10, [settings]
        mov qword[rbp - 88], rax
notes_LBB1_15:
        mov edx, r14d
        mov esi, r13d
        not esi
        mov qword[rbp - 112], r14
        add r14d, esi
        mov r12d, r13d
        xor ebx, ebx
        mov r13, qword[rbp - 88]
notes_LBB1_16:
        lea rcx, [r15 + rbx]
        cmp rcx, rdx
        jae notes_LBB1_17
        cmp byte[r10 + rcx], 61
        je notes_LBB1_26
        inc rbx
        inc r12d
        dec r14d
        jmp notes_LBB1_16
notes_LBB1_17:
        mov rax, r8
        test r13d, r13d
        sete r8b
        jmp notes_LBB1_18
notes_LBB1_26:
        test r13d, r13d
        je notes_LBB1_27
        mov qword[rbp - 104], rsi
        mov dword[rbp - 44], r9d
        mov esi, ebx
        lea rdx, [notes_L_str_5]
        mov r13, rdi
        call equals
        test eax, eax
        jne notes_LBB1_31
        mov rdi, r13
        mov esi, ebx
        lea rdx, [notes_L_str_6]
        call equals
        test eax, eax
        je notes_LBB1_30
notes_LBB1_31:
        mov edx, dword[rbp - 44]
        mov r13d, edx
        cmp dword[rbp - 60], 0
        lea r10, [settings]
        mov rax, qword[rbp - 72]
        mov r11, qword[rbp - 56]
        jne notes_LBB1_4
        lea ecx, [r15 + rbx]
        dec ecx
        mov cl, byte[rcx + r10]
        and cl, -33
        cmp cl, 88
        lea r15, [top]
        lea rcx, [left]
        cmove r15, rcx
        mov rsi, qword[rbp - 104]
        add esi, dword[rbp - 112]
        mov ecx, dword[r15]
        cmp esi, ebx
        je notes_LBB1_41
        mov edx, r12d
        add rdx, r10
        inc rdx
        mov esi, r14d
        xor edi, edi
        xor r8d, r8d
notes_LBB1_34:
        cmp rsi, rdi
        je notes_LBB1_39
        movsx r9d, byte[rdx + rdi]
        cmp r9d, 48
        jl notes_LBB1_40
        cmp r9b, 57
        ja notes_LBB1_40
        cmp r8d, 3276
        jg notes_LBB1_40
        imul r8d, r8d, 10
        add r8d, r9d
        add r8d, -48
        inc rdi
        jmp notes_LBB1_34
notes_LBB1_27:
        mov rax, r8
        mov r8b, 1
notes_LBB1_18:
        mov r13d, r9d
        cmp dword[rbp - 60], 0
        je notes_LBB1_4
        jmp notes_LBB1_19
notes_LBB1_30:
        xor r8d, r8d
        lea r10, [settings]
        mov rax, qword[rbp - 72]
        mov r11, qword[rbp - 56]
        mov r9d, dword[rbp - 44]
        jmp notes_LBB1_18
notes_LBB1_39:
        cmp r8d, 32768
        cmovl ecx, r8d
notes_LBB1_40:
        mov r11, qword[rbp - 56]
        mov edx, dword[rbp - 44]
notes_LBB1_41:
        mov dword[r15], ecx
        mov r13d, edx
        jmp notes_LBB1_4
notes_LBB1_19:
        mov ecx, r9d
        lea r14, [updated]
        mov rbx, qword[rbp - 80]
        mov rdi, qword[rbp - 88]
notes_LBB1_20:
        cmp r15, rcx
        jae notes_LBB1_21
        mov dl, byte[r15 + r10]
        mov esi, ebx
        inc ebx
        mov byte[rsi + r14], dl
        inc r15
        jmp notes_LBB1_20
notes_LBB1_21:
        or r8b, byte[rbp - 96]
        test r8b, 1
        jne notes_LBB1_3
        test ebx, ebx
        je notes_LBB1_23
        lea ecx, [rbx - 1]
        mov sil, 10
        cmp byte[rcx + r14], 10
        mov edx, 0
        mov ecx, 0
        jne notes_LBB1_44
        jmp notes_LBB1_45
notes_LBB1_23:
        xor ebx, ebx
        xor ecx, ecx
        jmp notes_LBB1_45
notes_LBB1_44:
        mov ecx, ebx
        inc ebx
        mov byte[rcx + r14], sil
        mov rcx, rdx
notes_LBB1_45:
        cmp rcx, 5
        jne notes_LBB1_63
        mov r12d, r9d
        mov r15, rdi
        mov edi, ebx
        add rdi, r14
        mov esi, dword[left]
        call decimal
        add eax, ebx
        mov dl, 10
        push -5
        pop rcx
        lea rdi, [notes_L_str_8]
notes_LBB1_47:
        lea esi, [rax + rcx]
        add esi, 5
        mov byte[rsi + r14], dl
        test rcx, rcx
        je notes_LBB1_48
        mov dl, byte[rcx + rdi + 5]
        inc rcx
        jmp notes_LBB1_47
notes_LBB1_63:
        lea rdx, [notes_L_str_7]
        mov sil, byte[rcx + rdx]
        inc rcx
        mov rdx, rcx
        jmp notes_LBB1_44
notes_LBB1_48:
        lea ebx, [rcx + rax]
        lea edi, [rax + rcx]
        add edi, 6
        add rdi, r14
        mov esi, dword[top]
        call decimal
        lea ecx, [rax + rbx]
        add ecx, 6
        lea ebx, [rax + rbx + 7]
        mov byte[rcx + r14], 10
        mov al, 1
        mov qword[rbp - 96], rax
        mov dword[rbp - 64], 0
        mov rax, qword[rbp - 72]
        mov r11, qword[rbp - 56]
        mov rdi, r15
        mov r9d, r12d
        jmp notes_LBB1_2
notes_LBB1_50:
        cmp dword[rbp - 60], 0
        je notes_LBB1_62
        test byte[rbp - 64], 1
        je notes_LBB1_52
        mov rbx, qword[rbp - 80]
        test ebx, ebx
        je notes_LBB1_54
        lea edx, [rbx - 1]
        mov cl, 10
        xor eax, eax
        lea r14, [updated]
        cmp byte[rdx + r14], 10
        jne notes_LBB1_56
        jmp notes_LBB1_57
notes_LBB1_62:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
notes_LBB1_52:
        mov rdx, qword[rbp - 80]
        jmp notes_LBB1_61
notes_LBB1_54:
        xor ebx, ebx
        xor eax, eax
        lea r14, [updated]
        jmp notes_LBB1_57
notes_LBB1_56:
        mov edx, ebx
        inc ebx
        mov byte[rdx + r14], cl
notes_LBB1_57:
        cmp rax, 13
        je notes_LBB1_58
        lea rcx, [notes_L_str_9]
        mov cl, byte[rax + rcx]
        inc rax
        jmp notes_LBB1_56
notes_LBB1_58:
        mov edi, ebx
        add rdi, r14
        mov esi, dword[left]
        call decimal
        add eax, ebx
        mov ebx, eax
        neg ebx
        xor ecx, ecx
        lea rdx, [notes_L_str_10]
notes_LBB1_59:
        cmp rcx, 6
        je notes_LBB1_60
        lea rsi, [rax + rcx]
        mov dil, byte[rcx + rdx]
        inc rcx
        mov esi, esi
        mov byte[rsi + r14], dil
        dec ebx
        jmp notes_LBB1_59
notes_LBB1_60:
        add eax, ecx
        add rax, r14
        mov esi, dword[top]
        mov rdi, rax
        call decimal
        sub eax, ebx
        lea edx, [rax + 1]
        mov byte[rax + r14], 10
notes_LBB1_61:
        lea rdi, [notes_L_str_3]
        lea rsi, [updated]
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp replace
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
notes_LBB2_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne notes_LBB2_1
        pop rbp
        ret
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        xor edi, edi
        xor esi, esi
        mov edx, 270
        mov ecx, 320
        mov r8d, 12303291
        call box
        push 1
        pop r15
        push 22
        pop rcx
        mov edi, r15d
        mov esi, r15d
        mov edx, 268
        mov r8d, 14715998
        call box
        cmp dword[save_failed], 0
        lea rax, [notes_L_str_1]
        lea rcx, [notes_L_str_12]
        cmove rcx, rax
        lea rdx, [notes_L_str_11]
        cmp byte[locked], 0
        cmove rdx, rcx
        push 8
        pop r14
        push 32
        pop rcx
        mov edi, r14d
        mov esi, r14d
        mov r8d, 16777215
        call text
        push 4
        pop rsi
        push 16
        pop rcx
        mov edi, 247
        mov edx, ecx
        mov r8d, 13199410
        call box
        lea rdx, [notes_L_str_13]
        mov edi, 252
        mov esi, r14d
        mov ecx, r15d
        mov r8d, 16777215
        call text
        lea r9, [edge]
        push 24
        pop rsi
        push 6
        pop rcx
        mov edi, r15d
        mov edx, 268
        mov r8d, 292
        call blit
        mov rbx, -286
        lea r14, [notes]
        mov qword[rbp - 64], 0
notes_LBB3_1:
        test rbx, rbx
        je notes_LBB3_9
        lea r13, [rbx + 316]
        mov edi, r15d
        mov esi, r13d
        mov edx, 268
        push 21
        pop r12
        mov ecx, r12d
        mov r8d, 16777215
        call box
        mov eax, dword[active]
        mov qword[rbp - 56], rax
        mov qword[rbp - 48], rbx
        mov ebx, r15d
        mov r15, qword[rbp - 64]
        cmp r15, rax
        mov r8d, 16777215
        mov eax, 16773289
        cmove r8d, eax
        push 23
        pop rdi
        mov esi, r13d
        mov edx, 246
        mov ecx, r12d
        call box
        mov rax, qword[rbp - 48]
        lea esi, [rax + 337]
        mov edi, ebx
        mov edx, 268
        mov ecx, ebx
        mov r8d, 15265780
        call box
        push 22
        pop rcx
        mov edi, ecx
        mov qword[rbp - 88], r13
        mov esi, r13d
        mov edx, ebx
        mov r8d, 15976905
        call box
        movsxd rax, dword[r14 + 128]
        imul r9, rax, 432
        lea rax, [checkbox]
        add r9, rax
        mov rax, qword[rbp - 48]
        lea rsi, [rax + 321]
        push 17
        pop rdi
        mov qword[rbp - 80], rsi
        push 12
        pop rcx
        mov edx, ecx
        mov r8d, ecx
        call blit
        mov eax, dword[cursor]
        lea r12d, [rax - 38]
        cmp eax, 39
        mov eax, 0
        cmovl r12d, eax
        cmp r15, qword[rbp - 56]
        cmovne r12d, eax
        movsxd r13, r12d
        add r13, r14
        mov r8d, dword[r14 + 128]
        test r8d, r8d
        mov eax, 7829367
        cmovne r8d, eax
        mov rax, qword[rbp - 48]
        lea rsi, [rax + 323]
        mov rbx, qword[rbp - 48]
        push 30
        pop r15
        mov edi, r15d
        mov qword[rbp - 72], rsi
        mov rdx, r13
        push 39
        pop rcx
        call text
        mov qword[rbp - 56], r14
        cmp dword[r14 + 128], 0
        je notes_LBB3_4
        mov rdi, r13
        call length
        cmp eax, 39
        push 39
        pop rcx
        cmovge eax, ecx
        imul edx, eax, 6
        lea esi, [rbx + 327]
        mov edi, r15d
        push 1
        pop rcx
        mov r8d, 4473924
        call box
notes_LBB3_4:
        mov r13d, dword[active]
        mov r14, qword[rbp - 64]
        cmp r14, r13
        setne al
        mov r15b, byte[confirm]
        or al, r15b
        test al, 1
        jne notes_LBB3_6
        mov eax, dword[cursor]
        sub eax, r12d
        imul edi, eax, 6
        add edi, 30
        mov rsi, qword[rbp - 80]
        push 1
        pop rdx
        push 13
        pop rcx
        mov r8d, 4473924
        call box
notes_LBB3_6:
        cmp r14, r13
        sete al
        and al, r15b
        cmp al, 1
        jne notes_LBB3_8
        mov edi, 218
        mov rsi, qword[rbp - 88]
        push 51
        pop rdx
        push 21
        pop rcx
        mov r8d, 16711680
        call box
        mov edi, 224
        mov rsi, qword[rbp - 72]
        lea rdx, [notes_L_str_14]
        push 6
        pop rcx
        mov r8d, 16777215
        call text
notes_LBB3_8:
        inc r14
        mov qword[rbp - 64], r14
        add rbx, 22
        mov r14, qword[rbp - 56]
        add r14, 132
        push 1
        pop r15
        jmp notes_LBB3_1
notes_LBB3_9:
        mov edi, 270
        mov esi, 320
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
save_notes:
        cmp byte[locked], 0
        jne notes_LBB4_6
        xor ecx, ecx
        lea rdx, [notes_L_str_2]
        lea rax, [contents]
notes_LBB4_2:
        cmp rcx, 5
        je notes_LBB4_3
        mov sil, byte[rcx + rdx]
        mov byte[rcx + rax], sil
        inc rcx
        jmp notes_LBB4_2
notes_LBB4_3:
        push rbp
        mov rbp, rsp
        push 5
        pop rdx
        xor ecx, ecx
        lea rsi, [notes]
notes_LBB4_4:
        cmp rcx, 13
        je notes_LBB4_5
        lea r8d, [rdx + 1]
        mov edi, edx
        mov byte[rdi + rax], 10
        imul r9, rcx, 132
        lea rdi, [rsi + r9]
        cmp dword[r9 + rsi + 128], 0
        sete r9b
        add r9b, r9b
        add r9b, 43
        add edx, 2
        mov byte[r8 + rax], r9b
        mov r8b, 32
notes_LBB4_8:
        mov r9d, edx
        mov byte[r9 + rax], r8b
        mov r8b, byte[rdi]
        test r8b, r8b
        je notes_LBB4_9
        inc rdi
        inc edx
        jmp notes_LBB4_8
notes_LBB4_9:
        inc rcx
        inc edx
        jmp notes_LBB4_4
notes_LBB4_5:
        mov rdi, qword[path]
        lea rsi, [contents]
        call replace
        shr rax, 63
        mov dword[save_failed], eax
        pop rbp
notes_LBB4_6:
        ret
select_row:
        cmp edi, 12
        ja notes_LBB5_3
        push rbp
        mov rbp, rsp
        mov dword[active], edi
        mov byte[confirm], 0
        mov eax, edi
        imul rax, rax, 132
        lea rdi, [notes]
        add rdi, rax
        call length
        cmp dword[cursor], eax
        pop rbp
        jle notes_LBB5_3
        mov dword[cursor], eax
notes_LBB5_3:
        ret
equals:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor esi, esi
notes_LBB6_1:
        cmp rcx, rsi
        je notes_LBB6_6
        mov al, byte[rdx + rsi]
        test al, al
        je notes_LBB6_5
        xor al, byte[rdi + rsi]
        test al, -33
        jne notes_LBB6_5
        inc rsi
        jmp notes_LBB6_1
notes_LBB6_5:
        xor eax, eax
        cmp ecx, esi
        jne notes_LBB6_7
notes_LBB6_6:
        xor eax, eax
        cmp byte[rdx + rcx], 0
        sete al
notes_LBB6_7:
        pop rbp
        ret
decimal:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, esi
        mov rbx, rdi
        xor ecx, ecx
        push 10
        pop r15
        cmp esi, 10
        jb notes_LBB7_2
        mov eax, r14d
        xor edx, edx
        div r15d
        mov rdi, rbx
        mov esi, eax
        call decimal
        mov ecx, eax
notes_LBB7_2:
        mov eax, r14d
        xor edx, edx
        div r15d
        or dl, 48
        mov eax, ecx
        inc ecx
        mov byte[rbx + rax], dl
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
replace:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, edx
        mov r14, rsi
        mov rdx, rdi
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js notes_LBB8_1
        mov ecx, r15d
        push 11
        pop rdi
        push 7
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        js notes_LBB8_3
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        test rax, rax
        js notes_LBB8_5
        jmp notes_LBB8_6
notes_LBB8_1:
        mov rbx, rax
        jmp notes_LBB8_6
notes_LBB8_3:
        mov rbx, rax
notes_LBB8_5:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
notes_LBB8_6:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edx, edx
        cmovle edx, eax
        movsxd rsi, esi
        movsxd rdi, edi
        mov ecx, ecx
        imul rsi, rsi, 1080
        lea rdi, [rsi + 4*rdi]
        mov rsi, 4301258752
        add rsi, rdi
notes_LBB9_1:
        cmp rax, rcx
        je notes_LBB9_6
        xor edi, edi
notes_LBB9_3:
        cmp rdx, rdi
        je notes_LBB9_4
        mov dword[rsi + 4*rdi], r8d
        inc rdi
        jmp notes_LBB9_3
notes_LBB9_4:
        inc rax
        add rsi, 1080
        jmp notes_LBB9_1
notes_LBB9_6:
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14d, ecx
        mov r15, rdx
        mov r12d, esi
        mov r13d, edi
        call glyphs
        movsxd rdx, r12d
        mov ecx, r13d
        imul rdx, rdx, 1080
        lea rsi, [rdx + 4*rcx]
        mov rdx, 4301258752
        add rdx, rsi
notes_LBB10_1:
        sub r14d, 1
        jb notes_LBB10_12
        movzx esi, byte[r15]
        test rsi, rsi
        je notes_LBB10_12
        cmp rcx, 264
        ja notes_LBB10_12
        lea rsi, [rsi + 8*rsi]
        add rsi, rax
        mov rdi, rdx
        xor r8d, r8d
notes_LBB10_5:
        cmp r8, 9
        je notes_LBB10_13
        xor r9d, r9d
notes_LBB10_7:
        cmp r9, 6
        je notes_LBB10_8
        movzx r10d, byte[rsi + r8]
        bt r10d, r9d
        jae notes_LBB10_11
        mov dword[rdi + 4*r9], ebx
notes_LBB10_11:
        inc r9
        jmp notes_LBB10_7
notes_LBB10_8:
        inc r8
        add rdi, 1080
        jmp notes_LBB10_5
notes_LBB10_13:
        inc r15
        add rcx, 6
        add rdx, 24
        jmp notes_LBB10_1
notes_LBB10_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
blit:
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rsi, esi
        mov edi, edi
        mov r8d, r8d
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 1080
        lea rsi, [rdx + 4*rdi]
        mov rdx, 4301258752
        add rdx, rsi
        add r9, 2
        lea rsi, [r8 + 2*r8]
        xor edi, edi
notes_LBB11_1:
        cmp rdi, rax
        je notes_LBB11_6
        mov r8, r9
        xor r10d, r10d
notes_LBB11_3:
        cmp rcx, r10
        je notes_LBB11_4
        movzx r11d, word[r8 - 2]
        movzx ebx, byte[r8]
        shl ebx, 16
        or ebx, r11d
        mov dword[rdx + 4*r10], ebx
        inc r10
        add r8, 3
        jmp notes_LBB11_3
notes_LBB11_4:
        inc rdi
        add rdx, 1080
        add r9, rsi
        jmp notes_LBB11_1
notes_LBB11_6:
        pop rbx
        pop rbp
        ret
notes_L_str:
        db 47,83,89,83,47,78,79,84,69,83,46,84,88,84,0
notes_L_str_1:
        db 78,111,116,101,115,32,97,110,100,32,114,101,109,105,110,100,101,114,115,0
notes_L_str_2:
        db 110,111,116,101,115,0
notes_L_str_3:
        db 47,83,69,84,84,73,78,71,83,47,65,80,80,46,73,78,73,0
notes_L_str_4:
        db 91,78,111,116,101,115,93,0
notes_L_str_5:
        db 87,105,110,88,0
notes_L_str_6:
        db 87,105,110,89,0
notes_L_str_7:
        db 87,105,110,88,61,0
notes_L_str_8:
        db 87,105,110,89,61,0
notes_L_str_9:
        db 91,78,111,116,101,115,93,10,87,105,110,88,61,0
notes_L_str_10:
        db 10,87,105,110,89,61,0
notes_L_str_11:
        db 73,110,118,97,108,105,100,32,110,111,116,101,115,32,102,105,108,101,0
notes_L_str_12:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,110,111,116,101,115,0
notes_L_str_13:
        db 120,0
notes_L_str_14:
        db 68,101,108,101,116,101,0
virtual at notes_bss
        align 8
path:
        rb 8
        align 4
left:
        rb 4
        align 4
top:
        rb 4
        align 4
locked:
        rb 1
        align 4
confirm:
        rb 1
        align 4
active:
        rb 4
        align 16
notes:
        rb 1716
        align 4
cursor:
        rb 4
        align 4
save_failed:
        rb 4
        align 16
contents:
        rb 4097
        align 16
settings:
        rb 8193
        align 16
updated:
        rb 8300
end virtual
