; Generated native x86-64 assembly.
qr_main:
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
        push 31
        pop rsi
        mov edx, 19399306
        mov ecx, 13107380
        xor r8d, r8d
        call native_call
        call layout
        test rbx, rbx
        je qrui_LBB0_3
        cmp byte[rbx], 0
        je qrui_LBB0_3
        mov rdi, rbx
        call load_image
qrui_LBB0_3:
        push 15
        pop rbx
        push 13
        pop r14
qrui_LBB0_4:
        call refresh
        xor eax, eax
        cmp dword[dragging], 1
        setae al
        lea rdx, [rax + 2*rax]
        dec rdx
        mov esi, 2059
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js qrui_LBB0_90
        mov r13, rax
        test r13b, 1
        je qrui_LBB0_38
        call key_event
        mov ecx, eax
        and ecx, -256
        cmp ecx, 256
        je qrui_LBB0_90
        mov r12d, eax
        sar r12d, 8
        mov edx, r12d
        and edx, -129
        cmp edx, 29
        je qrui_LBB0_12
        push 1
        pop rcx
        cmp edx, 42
        je qrui_LBB0_14
        cmp edx, 54
        jne qrui_LBB0_13
        push 2
        jmp qrui_LBB0_11
qrui_LBB0_12:
        push 4
qrui_LBB0_11:
        pop rcx
        jmp qrui_LBB0_14
qrui_LBB0_13:
        xor ecx, ecx
        cmp edx, 285
        sete cl
        shl ecx, 3
qrui_LBB0_14:
        test ax, ax
        js qrui_LBB0_17
        test ecx, ecx
        je qrui_LBB0_18
        or dword[mods], ecx
        jmp qrui_LBB0_38
qrui_LBB0_17:
        not ecx
        and dword[mods], ecx
        jmp qrui_LBB0_38
qrui_LBB0_18:
        cmp r12d, 61
        je qrui_LBB0_20
        mov r15d, dword[mods]
        test r15b, 12
        sete cl
        cmp r12d, 24
        setne dl
        or dl, cl
        jne qrui_LBB0_21
qrui_LBB0_20:
        call choose
        jmp qrui_LBB0_38
qrui_LBB0_21:
        mov byte[editing], 1
        test r15b, 12
        je qrui_LBB0_24
        cmp r12d, 30
        jne qrui_LBB0_31
        and dword[anchor], 0
        mov eax, dword[length]
        mov dword[cursor], eax
        jmp qrui_LBB0_37
qrui_LBB0_24:
        cmp r12d, 339
        je qrui_LBB0_26
        cmp r12d, 14
        jne qrui_LBB0_63
qrui_LBB0_26:
        mov eax, dword[cursor]
        cmp eax, dword[anchor]
        jne qrui_LBB0_35
        cmp r12d, 14
        sete dl
        test eax, eax
        setg sil
        push -1
        pop rcx
        test dl, sil
        jne qrui_LBB0_30
        cmp r12d, 339
        jne qrui_LBB0_35
        push 1
        pop rcx
        cmp eax, dword[length]
        jge qrui_LBB0_35
qrui_LBB0_30:
        add ecx, eax
        mov dword[anchor], ecx
        jmp qrui_LBB0_35
qrui_LBB0_31:
        lea eax, [r12 - 45]
        cmp eax, 1
        ja qrui_LBB0_57
        mov ecx, dword[cursor]
        mov eax, dword[anchor]
        mov esi, ecx
        sub esi, eax
        je qrui_LBB0_37
        mov edx, eax
        cmovl edx, ecx
        movsxd rdx, edx
        lea rdi, [qr_text]
        add rdx, rdi
        sub eax, ecx
        cmovl eax, esi
        movsxd rcx, eax
        mov rdi, r14
        push 6
        pop rsi
        xor r8d, r8d
        call native_call
        cmp r12d, 45
        jne qrui_LBB0_37
        test rax, rax
        js qrui_LBB0_37
qrui_LBB0_35:
        xor edi, edi
        xor esi, esi
qrui_LBB0_36:
        call replace
qrui_LBB0_37:
        call follow
qrui_LBB0_38:
        test r13b, 2
        jne qrui_LBB0_40
        cmp dword[dragging], 0
        je qrui_LBB0_53
qrui_LBB0_40:
        call qr_pointer
        mov rcx, rax
        movzx r8d, cx
        mov r15, rax
        shr r15, 32
        bt r15d, 8
        jb qrui_LBB0_42
        cmp dword[dragging], 0
        setne al
        jmp qrui_LBB0_45
qrui_LBB0_42:
        lea eax, [r8 - 280]
        cmp eax, 100
        setae dl
        lea esi, [rcx - 655360]
        cmp esi, 1966080
        setae sil
        or sil, dl
        jne qrui_LBB0_44
        call choose
        jmp qrui_LBB0_53
qrui_LBB0_44:
        cmp eax, 340
        setb dl
        lea eax, [rcx - 6553600]
        cmp eax, 9830400
        setb al
        and al, dl
        movzx edx, al
        mov dword[dragging], edx
qrui_LBB0_45:
        cmp r8d, 65535
        je qrui_LBB0_51
        test al, al
        je qrui_LBB0_51
        mov eax, ecx
        shr eax, 16
        mov byte[editing], 1
        mov esi, dword[scroll]
        add eax, -104
        cdq
        push 16
        pop rdi
        idiv edi
        mov edx, esi
        neg edx
        mov edi, 0
        sbb edi, edi
        or edi, eax
        cmp ecx, 6815744
        cmovae edi, eax
        cmp ecx, 15204352
        push 8
        pop rax
        cmovae edi, eax
        add edi, esi
        lea esi, [r8 - 280]
        shr esi, 3
        cmp r8d, 284
        mov eax, 0
        cmovb esi, eax
        call index_at
        bt r15d, 8
        mov dword[cursor], eax
        jae qrui_LBB0_50
        test byte[mods], 3
        jne qrui_LBB0_50
        mov dword[anchor], eax
qrui_LBB0_50:
        call follow
qrui_LBB0_51:
        test r15b, 1
        jne qrui_LBB0_53
        and dword[dragging], 0
qrui_LBB0_53:
        test r13b, 8
        je qrui_LBB0_4
        mov rdi, r14
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        add eax, dword[scroll]
        mov ecx, dword[count]
        add ecx, -8
        cmp eax, ecx
        cmovl ecx, eax
        test ecx, ecx
        jg qrui_LBB0_56
        xor ecx, ecx
qrui_LBB0_56:
        mov dword[scroll], ecx
        jmp qrui_LBB0_4
qrui_LBB0_57:
        cmp r12d, 335
        je qrui_LBB0_68
        cmp r12d, 327
        je qrui_LBB0_68
        cmp r12d, 47
        jne qrui_LBB0_37
        mov rdi, r14
        push 4
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle qrui_LBB0_37
        dec rax
        lea rdi, [qr_clip]
        mov rsi, rax
        call qr_paste
        lea rcx, [rax - 1]
        cmp rcx, 2046
        ja qrui_LBB0_37
        lea r15, [qr_clip]
        mov rdi, r15
        mov esi, eax
        call normalize
        mov rdi, r15
        mov esi, eax
        jmp qrui_LBB0_36
qrui_LBB0_63:
        lea ecx, [r12 - 327]
        cmp ecx, 10
        ja qrui_LBB0_72
        mov edi, dword[cursor]
        mov dword[rbp - 56], edi
        call row_of
        mov edi, eax
        cdqe
        lea rcx, [lines]
        movzx eax, word[rcx + 2*rax]
        cmp r12d, 327
        je qrui_LBB0_78
        cmp r12d, 335
        jne qrui_LBB0_75
        push 41
        pop rsi
qrui_LBB0_67:
        call index_at
        jmp qrui_LBB0_78
qrui_LBB0_68:
        xor eax, eax
        cmp r12d, 327
        je qrui_LBB0_70
        mov eax, dword[length]
qrui_LBB0_70:
        mov dword[cursor], eax
        test r15b, 3
        jne qrui_LBB0_37
        mov dword[anchor], eax
        jmp qrui_LBB0_37
qrui_LBB0_72:
        test al, -32
        jne qrui_LBB0_74
        or r12d, 256
        cmp r12d, 284
        jne qrui_LBB0_37
qrui_LBB0_74:
        mov ecx, eax
        and ecx, -98560
        cmp ecx, 7168
        push 10
        pop rcx
        cmove eax, ecx
        mov byte[rbp - 41], al
        lea rdi, [rbp - 41]
        push 1
        pop rsi
        jmp qrui_LBB0_36
qrui_LBB0_75:
        cmp r12d, 331
        setne cl
        mov r8d, dword[rbp - 56]
        test r8d, r8d
        setle dl
        or dl, cl
        jne qrui_LBB0_81
        dec r8d
qrui_LBB0_77:
        mov eax, r8d
qrui_LBB0_78:
        mov dword[cursor], eax
        mov r8d, eax
qrui_LBB0_79:
        test r15b, 3
        jne qrui_LBB0_37
        mov dword[anchor], r8d
        jmp qrui_LBB0_37
qrui_LBB0_81:
        mov esi, r8d
        sub esi, eax
        cmp r12d, 328
        je qrui_LBB0_88
        cmp r12d, 329
        je qrui_LBB0_89
        cmp r12d, 337
        je qrui_LBB0_89
        cmp r12d, 336
        je qrui_LBB0_88
        cmp r12d, 333
        jne qrui_LBB0_79
        cmp r8d, dword[length]
        jge qrui_LBB0_79
        inc r8d
        jmp qrui_LBB0_77
qrui_LBB0_88:
        xor eax, eax
        cmp r12d, 328
        setne al
        mov qword[rbp - 56], rdi
        mov rcx, qword[rbp - 56]
        lea edi, [rcx + 2*rax]
        dec edi
        mov dword[rbp - 60], esi
        call index_at
        mov esi, dword[rbp - 60]
        mov rdi, qword[rbp - 56]
        mov r8d, eax
        mov dword[cursor], eax
        cmp r12d, 329
        jne qrui_LBB0_79
qrui_LBB0_89:
        xor eax, eax
        cmp r12d, 329
        setne al
        shl eax, 4
        add edi, eax
        add edi, -8
        jmp qrui_LBB0_67
qrui_LBB0_90:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
layout:
        push rbp
        mov rbp, rsp
        and word[lines], 0
        mov dword[count], 1
        mov eax, dword[length]
        xor ecx, ecx
        test eax, eax
        cmovg ecx, eax
        neg rcx
        push 1
        pop r8
        push 1
        pop rsi
        lea rdi, [qr_text]
        lea rdx, [lines]
qrui_LBB1_1:
        lea r10, [rcx + rsi]
        movsxd r9, r8d
        cmp r10, 1
        je qrui_LBB1_7
        cmp byte[rsi + rdi - 1], 10
        jne qrui_LBB1_3
qrui_LBB1_5:
        lea r8d, [r9 + 1]
        mov dword[count], r8d
        mov word[rdx + 2*r9], si
        jmp qrui_LBB1_6
qrui_LBB1_3:
        movzx r10d, word[rdx + 2*r9 - 2]
        mov r11d, esi
        sub r11d, r10d
        cmp r11d, 41
        jne qrui_LBB1_6
        cmp byte[rsi + rdi], 10
        jne qrui_LBB1_5
qrui_LBB1_6:
        inc rsi
        jmp qrui_LBB1_1
qrui_LBB1_7:
        mov word[rdx + 2*r9], ax
        pop rbp
        ret
load_image:
        test rdi, rdi
        je qrui_LBB2_7
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [qr_text]
        mov rsi, rbx
        call qr_recognize
        xor ecx, ecx
        test rax, rax
        setns cl
        mov dword[has_image], ecx
        js qrui_LBB2_3
        lea rdi, [qr_text]
        mov esi, eax
        call normalize
        jmp qrui_LBB2_6
qrui_LBB2_7:
        ret
qrui_LBB2_3:
        cmp rax, -2
        lea rax, [qrui_L_str]
        lea rcx, [qrui_L_str_1]
        cmove rcx, rax
        xor eax, eax
qrui_LBB2_4:
        mov dl, byte[rcx + rax]
        mov byte[rax + rbx], dl
        inc rax
        test dl, dl
        jne qrui_LBB2_4
        dec eax
qrui_LBB2_6:
        and dword[dragging], 0
        and dword[cursor], 0
        mov dword[length], eax
        and dword[anchor], 0
        mov byte[editing], 0
        and dword[scroll], 0
        add rsp, 8
        pop rbx
        pop rbp
        jmp layout
refresh:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea rdx, [theme]
        push 13
        pop rdi
        push 120
        pop rsi
        push 40
        pop rcx
        xor r8d, r8d
        call native_call
        mov r8d, dword[theme+20]
        xor edi, edi
        xor esi, esi
        mov edx, 650
        mov ecx, 296
        call rect
        cmp dword[has_image], 0
        je qrui_LBB3_7
        lea rax, [qr_preview]
        lea rcx, [frame+26040]
        xor edx, edx
qrui_LBB3_2:
        cmp rdx, 256
        je qrui_LBB3_8
        xor esi, esi
qrui_LBB3_4:
        cmp rsi, 256
        je qrui_LBB3_5
        mov edi, dword[rax + 4*rsi]
        mov dword[rcx + 4*rsi], edi
        inc rsi
        jmp qrui_LBB3_4
qrui_LBB3_5:
        inc rdx
        add rax, 1024
        add rcx, 2600
        jmp qrui_LBB3_2
qrui_LBB3_7:
        push 10
        pop rdi
        mov esi, edi
        mov edx, 256
        mov ecx, 256
        mov r8d, 9539985
        call rect
qrui_LBB3_8:
        mov r8d, dword[theme+8]
        push 10
        pop rsi
        push 100
        pop rbx
        push 30
        pop rcx
        mov edi, 280
        mov edx, ebx
        call rect
        mov r8d, dword[theme+24]
        push 11
        pop rsi
        push 98
        pop rdx
        push 28
        pop rcx
        mov edi, 281
        call rect
        mov ecx, dword[theme+28]
        lea rdx, [qrui_L_str_2]
        push 17
        pop rsi
        mov edi, 292
        call qr_label
        mov ecx, dword[theme+32]
        lea rdx, [qrui_L_str_3]
        push 50
        pop rsi
        mov edi, 280
        call qr_label
        mov ecx, dword[theme+32]
        lea rdx, [qrui_L_str_4]
        push 70
        pop rsi
        mov edi, 280
        call qr_label
        mov edi, 280
        mov esi, ebx
        mov edx, 340
        mov ecx, 150
        mov r8d, 9539985
        call rect
        push 101
        pop rsi
        mov edi, 281
        mov edx, 338
        mov ecx, 148
        mov r8d, 16777215
        call rect
        mov edi, dword[cursor]
        call row_of
        mov ecx, dword[scroll]
        movsxd rdx, ecx
        mov qword[rbp - 56], rdx
        cdqe
        mov qword[rbp - 72], rax
        lea r14, [lines]
qrui_LBB3_9:
        mov rsi, qword[rbp - 56]
        movsxd rax, dword[count]
        cmp rsi, rax
        jge qrui_LBB3_25
        lea eax, [rcx + 8]
        cdqe
        cmp rsi, rax
        jge qrui_LBB3_25
        mov eax, esi
        sub eax, ecx
        shl eax, 4
        add eax, 104
        mov dword[rbp - 44], eax
        movzx r15d, word[r14 + 2*rsi]
        lea rax, [rsi + 1]
        mov qword[rbp - 56], rax
        lea ebx, [8*r15 + 284]
        mov qword[rbp - 64], rsi
qrui_LBB3_12:
        mov rax, qword[rbp - 56]
        movzx eax, word[r14 + 2*rax]
        cmp r15, rax
        jae qrui_LBB3_13
        mov r12, r14
        movzx eax, word[r14 + 2*rsi]
        shl eax, 3
        mov r13d, ebx
        sub r13d, eax
        mov eax, dword[cursor]
        mov ecx, dword[anchor]
        cmp eax, ecx
        mov edx, ecx
        cmovl edx, eax
        cmovg ecx, eax
        movsxd rax, edx
        cmp r15, rax
        setge al
        movsxd rcx, ecx
        cmp r15, rcx
        setl r14b
        and r14b, al
        cmp r14b, 1
        jne qrui_LBB3_20
        mov edi, r13d
        mov esi, dword[rbp - 44]
        push 8
        pop rdx
        push 16
        pop rcx
        mov r8d, 3561074
        call rect
        mov rsi, qword[rbp - 64]
qrui_LBB3_20:
        lea rax, [qr_text]
        mov al, byte[r15 + rax]
        cmp al, 10
        je qrui_LBB3_24
        mov ecx, 16777215
        test r14b, r14b
        jne qrui_LBB3_23
        xor ecx, ecx
qrui_LBB3_23:
        movzx edx, al
        mov edi, r13d
        mov esi, dword[rbp - 44]
        call glyph
        mov rsi, qword[rbp - 64]
qrui_LBB3_24:
        inc r15
        add ebx, 8
        mov r14, r12
        jmp qrui_LBB3_12
qrui_LBB3_13:
        cmp byte[editing], 1
        jne qrui_LBB3_17
        cmp rsi, qword[rbp - 72]
        jne qrui_LBB3_17
        mov eax, dword[cursor]
        cmp eax, dword[anchor]
        jne qrui_LBB3_17
        movzx ecx, word[r14 + 2*rsi]
        sub eax, ecx
        lea edi, [8*rax + 284]
        mov esi, dword[rbp - 44]
        push 1
        pop rdx
        push 16
        pop rcx
        xor r8d, r8d
        call rect
qrui_LBB3_17:
        mov ecx, dword[scroll]
        jmp qrui_LBB3_9
qrui_LBB3_25:
        mov edi, 650
        mov esi, 296
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
normalize:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
qrui_LBB4_1:
        cmp ecx, esi
        jge qrui_LBB4_6
        movsxd r8, ecx
        mov dl, byte[rdi + r8]
        cmp dl, 13
        jne qrui_LBB4_5
        inc r8
        mov dl, 10
        cmp r8d, esi
        jge qrui_LBB4_5
        cmp byte[rdi + r8], 10
        cmove ecx, r8d
qrui_LBB4_5:
        mov byte[rdi + rax], dl
        inc rax
        inc ecx
        jmp qrui_LBB4_1
qrui_LBB4_6:
        mov ecx, eax
        mov byte[rdi + rcx], 0
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        movsxd rsi, esi
        movsxd rdi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 2600
        lea rsi, [rdx + 4*rdi]
        lea rdx, [frame]
        add rdx, rsi
        xor esi, esi
qrui_LBB5_1:
        cmp rsi, rax
        je qrui_LBB5_6
        xor edi, edi
qrui_LBB5_3:
        cmp rcx, rdi
        je qrui_LBB5_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp qrui_LBB5_3
qrui_LBB5_4:
        inc rsi
        add rdx, 2600
        jmp qrui_LBB5_1
qrui_LBB5_6:
        pop rbp
        ret
qr_label:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdx
        mov r15d, esi
        mov r12d, edi
qrui_LBB6_1:
        mov al, byte[r14]
        test al, al
        je qrui_LBB6_3
        movzx edx, al
        mov edi, r12d
        mov esi, r15d
        mov ecx, ebx
        call glyph
        inc r14
        add r12d, 8
        jmp qrui_LBB6_1
qrui_LBB6_3:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
row_of:
        push rbp
        mov rbp, rsp
        movsxd rcx, dword[count]
        push 1
        pop rsi
        lea rdx, [lines]
qrui_LBB7_1:
        mov rax, rsi
        cmp rsi, rcx
        jge qrui_LBB7_3
        movzx r8d, word[rdx + 2*rax]
        lea rsi, [rax + 1]
        cmp edi, r8d
        jge qrui_LBB7_1
qrui_LBB7_3:
        dec eax
        pop rbp
        ret
glyph:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14d, edx
        mov r15d, esi
        mov r12d, edi
        call glyphs
        shl r14d, 4
        add r14, rax
        movsxd rax, r15d
        movsxd rcx, r12d
        imul rax, rax, 2600
        lea rcx, [rax + 4*rcx]
        lea rax, [frame]
        add rax, rcx
        xor edx, edx
qrui_LBB8_1:
        cmp rdx, 16
        je qrui_LBB8_8
        xor ecx, ecx
qrui_LBB8_3:
        cmp rcx, 8
        je qrui_LBB8_4
        movzx esi, byte[r14 + rdx]
        shl esi, cl
        test sil, sil
        jns qrui_LBB8_7
        mov dword[rax + 4*rcx], ebx
qrui_LBB8_7:
        inc rcx
        jmp qrui_LBB8_3
qrui_LBB8_4:
        inc rdx
        add rax, 2600
        jmp qrui_LBB8_1
qrui_LBB8_8:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
choose:
        push rbp
        mov rbp, rsp
        and dword[dragging], 0
        and dword[mods], 0
        call qr_choose
        mov rdi, rax
        pop rbp
        jmp load_image
replace:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r9d, dword[cursor]
        mov r10d, dword[anchor]
        mov edx, r9d
        sub edx, r10d
        mov eax, r10d
        cmovl eax, r9d
        mov r11d, r10d
        cmovg r11d, r9d
        movsxd rcx, dword[length]
        mov ebx, r10d
        sub ebx, r9d
        cmovl ebx, edx
        mov edx, ebx
        sub edx, ecx
        add edx, 2047
        cmp esi, edx
        cmovl edx, esi
        mov esi, edx
        lea r8, [qr_text]
        sub esi, ebx
        jle qrui_LBB10_4
        movsxd r11, r11d
        mov ebx, esi
        mov r14, rcx
qrui_LBB10_2:
        cmp r14, r11
        jl qrui_LBB10_4
        mov r15b, byte[r14 + r8]
        lea r12, [rbx + r14]
        mov byte[r8 + r12], r15b
        dec r14
        jmp qrui_LBB10_2
qrui_LBB10_4:
        test esi, esi
        js qrui_LBB10_5
qrui_LBB10_8:
        movsxd r9, eax
        xor r10d, r10d
        test edx, edx
        mov r11d, 0
        cmovg r11d, edx
qrui_LBB10_9:
        cmp r11, r10
        je qrui_LBB10_11
        mov bl, byte[rdi + r10]
        lea r14, [r9 + r10]
        mov byte[r8 + r14], bl
        inc r10
        jmp qrui_LBB10_9
qrui_LBB10_11:
        add esi, ecx
        mov dword[length], esi
        add edx, eax
        mov dword[cursor], edx
        mov dword[anchor], edx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp layout
qrui_LBB10_5:
        cmp r10d, r9d
        cmovg r9d, r10d
        movsxd r9, r9d
        movsxd r10, esi
qrui_LBB10_6:
        cmp r9, rcx
        jg qrui_LBB10_8
        mov r11b, byte[r9 + r8]
        lea rbx, [r10 + r9]
        mov byte[r8 + rbx], r11b
        inc r9
        jmp qrui_LBB10_6
index_at:
        push rbp
        mov rbp, rsp
        test edi, edi
        js qrui_LBB11_1
        mov eax, dword[count]
        cmp edi, eax
        jge qrui_LBB11_3
        lea rcx, [lines]
        mov edx, edi
        inc edi
        movzx r8d, word[rcx + 2*rdx + 2]
        cmp edi, eax
        sbb r8d, 0
        movzx eax, word[rcx + 2*rdx]
        add esi, eax
        cmp esi, r8d
        cmovge esi, r8d
        mov eax, esi
        jmp qrui_LBB11_5
qrui_LBB11_1:
        xor eax, eax
        jmp qrui_LBB11_5
qrui_LBB11_3:
        mov eax, dword[length]
qrui_LBB11_5:
        pop rbp
        ret
follow:
        push rbp
        mov rbp, rsp
        mov edi, dword[cursor]
        call row_of
        mov ecx, dword[scroll]
        cmp ecx, eax
        setle sil
        cmovge ecx, eax
        lea edx, [rcx + 8]
        cmp eax, edx
        setl dil
        test sil, dil
        jne qrui_LBB12_2
        lea esi, [rax - 7]
        cmp eax, edx
        cmovge ecx, esi
        mov dword[scroll], ecx
qrui_LBB12_2:
        pop rbp
        ret
qrui_L_str:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
qrui_L_str_1:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,109,97,103,101,0
qrui_L_str_2:
        db 79,112,101,110,32,105,109,97,103,101,0
qrui_L_str_3:
        db 82,101,99,111,103,110,105,116,105,111,110,32,114,101,115,117,108,116,115,32,98,101,108,111,119,46,0
qrui_L_str_4:
        db 83,101,108,101,99,116,105,111,110,32,38,32,67,116,114,108,43,67,32,97,118,97,105,108,97,98,108,101,46,0
virtual at qr_ui_bss
        align 4
dragging:
        rb 4
        align 4
scroll:
        rb 4
        align 4
count:
        rb 4
        align 16
lines:
        rb 4098
        align 4
length:
        rb 4
        align 16
qr_text:
        rb 2048
        align 4
has_image:
        rb 4
        align 4
editing:
        rb 1
        align 4
cursor:
        rb 4
        align 4
anchor:
        rb 4
        align 16
theme:
        rb 40
        align 4
mods:
        rb 4
        align 16
qr_clip:
        rb 2048
assert $ <= 0x100700000
end virtual
