; Generated native x86-64 assembly.
taskbar_argument:
        or dword[rdi + 22104], -1
        test rsi, rsi
        je menu_LBB0_1
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor eax, eax
menu_LBB0_4:
        cmp rax, 6
        je menu_LBB0_13
        lea rcx, [rsi + 4]
        xor edx, edx
        xor r8d, r8d
menu_LBB0_6:
        cmp edx, 4
        je menu_LBB0_12
        movzx r9d, byte[rsi + rdx]
        lea r10d, [r9 - 48]
        cmp r10d, 10
        jb menu_LBB0_11
        or r9d, 32
        lea r10d, [r9 - 97]
        cmp r10d, 5
        ja menu_LBB0_9
        add r9d, -87
        mov r10d, r9d
menu_LBB0_11:
        shl r8d, 4
        add r8d, r10d
        inc rdx
        jmp menu_LBB0_6
menu_LBB0_12:
        mov dword[rbp + 4*rax - 32], r8d
        inc rax
        mov rsi, rcx
        jmp menu_LBB0_4
menu_LBB0_9:
        xor eax, eax
menu_LBB0_19:
        add rsp, 32
        pop rbp
        ret
menu_LBB0_1:
        xor eax, eax
        ret
menu_LBB0_13:
        xor eax, eax
        cmp byte[rsi], 0
        jne menu_LBB0_19
        cmp dword[rbp - 28], 0
        je menu_LBB0_19
        cmp dword[rbp - 20], 0
        je menu_LBB0_19
        cmp dword[rbp - 16], 0
        je menu_LBB0_19
        mov ecx, dword[rbp - 12]
        cmp ecx, 1
        ja menu_LBB0_19
        mov dword[rdi + 22104], ecx
        push 1
        pop rax
        jmp menu_LBB0_19
        align 16
menu_LCPI1_0:
        dd 0
        dd 0
        dd 4
        dd 0
parse_menu:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rsi
        mov rbx, rdi
        and dword[rdi + 13488], 0
        movaps xmm0, dqword[menu_LCPI1_0]
        movups dqword[rdi + 13888], xmm0
        push 8
        pop rax
        mov ecx, 4294967295
menu_LBB1_1:
        cmp rax, 1208
        je menu_LBB1_2
        mov qword[rbx + rax - 8], rcx
        and dword[rbx + rax], 0
        add rax, 12
        jmp menu_LBB1_1
menu_LBB1_2:
        push -1
        pop rdx
        xor esi, esi
menu_LBB1_3:
        cmp byte[r14], 0
        je menu_LBB1_4
        mov qword[rbp - 48], r14
        mov rcx, r14
menu_LBB1_6:
        movzx eax, byte[rcx]
        test eax, eax
        je menu_LBB1_11
        cmp eax, 10
        je menu_LBB1_10
        cmp eax, 13
        je menu_LBB1_10
        inc rcx
        jmp menu_LBB1_6
menu_LBB1_10:
        mov byte[rcx], 0
        inc rcx
        mov rax, qword[rbp - 48]
        jmp menu_LBB1_12
menu_LBB1_11:
        mov rax, r14
menu_LBB1_12:
        mov r14, rcx
        movzx ecx, byte[rax]
        test ecx, ecx
        je menu_LBB1_3
        cmp ecx, 35
        jne menu_LBB1_29
        lea rcx, [rax + 1]
        mov qword[rbp - 48], rcx
        cmp byte[rax + 1], 35
        jne menu_LBB1_25
        cmp byte[rax + 2], 0
        je menu_LBB1_16
menu_LBB1_25:
        mov r12, rsi
        lea rdi, [rbp - 48]
        call id
        xor r15d, r15d
        test eax, eax
        js menu_LBB1_23
        mov edx, eax
        mov rax, qword[rbp - 48]
        movzx eax, byte[rax]
        test al, -33
        jne menu_LBB1_23
        mov eax, edx
        imul rax, rax, 12
        cmp dword[rbx + rax], 0
        jns menu_LBB1_23
        mov rsi, r12
        add rax, rbx
        mov dword[rax], esi
        jmp menu_LBB1_3
menu_LBB1_29:
        xor r15d, r15d
        test edx, edx
        js menu_LBB1_23
        cmp esi, 512
        je menu_LBB1_23
        movsx ecx, cl
        add ecx, -58
        cmp ecx, -10
        jb menu_LBB1_23
        movsx eax, byte[rax + 1]
        add eax, -58
        cmp eax, -10
        jb menu_LBB1_23
        mov dword[rbp - 52], edx
        mov r13, rsi
        movsxd rax, esi
        imul r12, rax, 24
        lea rdi, [rbp - 48]
        call id
        mov dword[rbx + r12 + 1216], eax
        mov rcx, qword[rbp - 48]
        cmp byte[rcx], 32
        jne menu_LBB1_23
        cmp eax, 74
        jg menu_LBB1_23
        mov rsi, r13
        inc esi
        lea rax, [rbx + r12]
        add rax, 1200
        mov dl, 32
menu_LBB1_37:
        cmp dl, 32
        jne menu_LBB1_38
        mov dl, byte[rcx + 1]
        inc rcx
        jmp menu_LBB1_37
menu_LBB1_38:
        mov qword[rax], rcx
        xor eax, eax
menu_LBB1_39:
        movzx edx, byte[rcx + rax]
        test edx, edx
        je menu_LBB1_23
        cmp edx, 124
        je menu_LBB1_42
        inc rax
        jmp menu_LBB1_39
menu_LBB1_42:
        test rax, rax
        mov edx, dword[rbp - 52]
        je menu_LBB1_23
        add rax, rcx
        inc rax
        mov qword[rbp - 48], rax
        mov byte[rax - 1], 0
menu_LBB1_44:
        movzx ecx, byte[rax]
        cmp ecx, 32
        jne menu_LBB1_45
        inc rax
        jmp menu_LBB1_44
menu_LBB1_45:
        test ecx, ecx
        je menu_LBB1_23
        mov qword[rbp - 48], rax
        mov qword[rbx + r12 + 1208], rax
        or dword[rbx + r12 + 1220], -1
        cmp byte[rax], 64
        jne menu_LBB1_49
        mov r13, rsi
        add r12, rbx
        add r12, 1220
        inc rax
        mov qword[rbp - 48], rax
        lea rdi, [rbp - 48]
        call id
        mov dword[r12], eax
        test eax, eax
        js menu_LBB1_23
        mov rax, qword[rbp - 48]
        cmp byte[rax], 0
        mov rsi, r13
        mov edx, dword[rbp - 52]
        jne menu_LBB1_23
menu_LBB1_49:
        mov eax, edx
        imul rax, rax, 12
        inc dword[rbx + rax + 4]
        jmp menu_LBB1_3
menu_LBB1_4:
        xor eax, eax
        jmp menu_LBB1_24
menu_LBB1_16:
        xor eax, eax
        test esi, esi
        cmovle esi, eax
        imul rcx, rsi, 24
menu_LBB1_17:
        cmp rcx, rax
        je menu_LBB1_22
        mov edx, dword[rbx + rax + 1220]
        test edx, edx
        js menu_LBB1_21
        imul rdx, rdx, 12
        cmp dword[rbx + rdx + 4], 0
        je menu_LBB1_20
menu_LBB1_21:
        add rax, 24
        jmp menu_LBB1_17
menu_LBB1_22:
        mov r15d, dword[rbx + 4]
        jmp menu_LBB1_23
menu_LBB1_20:
        xor r15d, r15d
menu_LBB1_23:
        mov eax, r15d
menu_LBB1_24:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
id:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        movsx eax, byte[rcx]
        add eax, -58
        cmp eax, -10
        jae menu_LBB2_2
        push -1
        pop rax
        jmp menu_LBB2_4
menu_LBB2_2:
        lea rax, [rcx + 1]
        mov qword[rdi], rax
        movsx eax, byte[rcx]
        add eax, -48
        movsx edx, byte[rcx + 1]
        add edx, -58
        cmp edx, -10
        jb menu_LBB2_4
        imul eax, eax, 10
        lea rdx, [rcx + 2]
        mov qword[rdi], rdx
        movsx ecx, byte[rcx + 1]
        add eax, ecx
        add eax, -48
menu_LBB2_4:
        pop rbp
        ret
installed:
        push rbp
        mov rbp, rsp
        lea rax, [rdi + 18008]
        pop rbp
        ret
set_width:
        push rbp
        mov rbp, rsp
        mov ecx, 198
        mov eax, esi
        xor edx, edx
        div ecx
        cmp eax, 4
        push 4
        pop rdx
        cmovb edx, eax
        cmp esi, ecx
        push 1
        pop rax
        cmovae eax, edx
        mov dword[rdi + 13896], eax
        pop rbp
        ret
anchor_menu:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test esi, esi
        setne al
        xor ecx, ecx
        cmp dword[rdi + 22104], 0
        sete cl
        cmovs ecx, eax
        movzx eax, cl
        mov dword[rdi + 13900], eax
        pop rbp
        ret
pointer_move:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov r14d, r8d
        mov rbx, rdi
        mov edi, 65535
        mov eax, esi
        and eax, edi
        mov r8d, edx
        and r8d, edi
        sub eax, r8d
        and edi, ecx
        cmp eax, edi
        jae menu_LBB6_2
        shr esi, 16
        shr edx, 16
        sub esi, edx
        shr ecx, 16
        cmp esi, ecx
        jae menu_LBB6_2
        cmp r9d, 2
        jne menu_LBB6_5
        test r14d, r14d
        setne cl
        cmp eax, 396
        setae al
        cmp esi, 26
        setae dl
        or dl, al
        and dl, cl
        movzx eax, dl
        neg eax
        jmp menu_LBB6_10
menu_LBB6_5:
        shl esi, 16
        or esi, eax
        lea rdx, [rbp - 20]
        mov rdi, rbx
        call hit
        test eax, eax
        js menu_LBB6_2
        mov ecx, eax
        xor eax, eax
        test r14d, r14d
        jne menu_LBB6_10
        cmp ecx, dword[rbx + 13888]
        jne menu_LBB6_10
        mov ecx, ecx
        movsxd rdx, dword[rbx + 4*rcx + 13488]
        mov ecx, dword[rbp - 20]
        imul rdx, rdx, 12
        cmp ecx, dword[rbx + rdx + 8]
        je menu_LBB6_10
        lea rax, [rbx + rdx]
        add rax, 8
        mov dword[rax], ecx
        and dword[rbx + 13892], 0
        push 1
        pop rax
        jmp menu_LBB6_10
menu_LBB6_2:
        xor eax, eax
        neg r14d
        sbb eax, eax
menu_LBB6_10:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
hit:
        push -1
        pop rcx
        cmp esi, 27262975
        ja menu_LBB7_7
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r15d, esi
        mov eax, esi
        and eax, 65528
        cmp eax, 791
        ja menu_LBB7_6
        mov rbx, rdx
        mov r14, rdi
        mov cx, 198
        mov eax, r15d
        xor edx, edx
        div cx
        movzx r12d, ax
        lea rsi, [rbp - 48]
        call layout
        mov esi, eax
        add esi, r12d
        push -1
        pop rcx
        cmp esi, dword[r14 + 13888]
        jg menu_LBB7_6
        xor edi, edi
        mov r8d, 1703936
        mov eax, r15d
        xor edx, edx
        div r8d
        sub eax, dword[rbp + 4*r12 - 48]
        js menu_LBB7_6
        movsxd rdx, esi
        movsxd rdx, dword[r14 + 4*rdx + 13488]
        imul r8, rdx, 12
        mov r9d, dword[r14 + r8 + 8]
        lea edx, [r9 - 15]
        cmp r9d, 16
        cmovl edx, edi
        add edx, eax
        cmp edx, dword[r14 + r8 + 4]
        jge menu_LBB7_6
        mov dword[rbx], edx
        mov ecx, esi
menu_LBB7_6:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
menu_LBB7_7:
        mov eax, ecx
        ret
navigate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        movsxd rax, dword[rdi + 13888]
        movsxd rcx, dword[rdi + 4*rax + 13488]
        and dword[rdi + 13892], 0
        cmp esi, 1
        je menu_LBB8_8
        cmp esi, 14
        je menu_LBB8_8
        cmp esi, 72
        je menu_LBB8_10
        cmp esi, 75
        je menu_LBB8_8
        cmp esi, 80
        je menu_LBB8_12
        cmp esi, 256
        jne menu_LBB8_14
        lea rax, [rbp - 28]
        mov rdi, rbx
        mov esi, edx
        mov rdx, rax
        call hit
        test eax, eax
        js menu_LBB8_21
        mov dword[rbx + 13888], eax
        mov ecx, eax
        movsxd rcx, dword[rbx + 4*rcx + 13488]
        imul rcx, rcx, 12
        lea rdx, [rbx + rcx]
        mov esi, dword[rbp - 28]
        mov dword[rbx + rcx + 8], esi
        mov cl, 1
        jmp menu_LBB8_16
menu_LBB8_8:
        test eax, eax
        je menu_LBB8_21
        dec eax
        mov dword[rbx + 13888], eax
        jmp menu_LBB8_21
menu_LBB8_10:
        imul rax, rcx, 12
        mov ecx, dword[rbx + rax + 8]
        lea edx, [rcx - 1]
        mov dword[rbx + rax + 8], edx
        test ecx, ecx
        jg menu_LBB8_21
        add rax, rbx
        add rax, 8
        mov ecx, dword[rax - 4]
        dec ecx
        mov dword[rax], ecx
        jmp menu_LBB8_21
menu_LBB8_12:
        imul rcx, rcx, 12
        mov edx, dword[rbx + rcx + 8]
        inc edx
        xor eax, eax
        cmp edx, dword[rbx + rcx + 4]
        cmovge edx, eax
        mov dword[rbx + rcx + 8], edx
        jmp menu_LBB8_13
menu_LBB8_14:
        imul rdx, rcx, 12
        add rdx, rbx
        cmp esi, 28
        sete cl
        cmp esi, 77
        je menu_LBB8_16
        cmp esi, 28
        jne menu_LBB8_21
menu_LBB8_16:
        movsxd rsi, dword[rdx]
        movsxd rdx, dword[rdx + 8]
        add rdx, rsi
        imul rsi, rdx, 24
        mov edx, dword[rbx + rsi + 1220]
        test edx, edx
        js menu_LBB8_23
        cdqe
        xor ecx, ecx
menu_LBB8_18:
        cmp rcx, rax
        jg menu_LBB8_22
        lea rsi, [rcx + 1]
        cmp dword[rbx + 4*rcx + 13488], edx
        mov rcx, rsi
        jne menu_LBB8_18
menu_LBB8_20:
        mov dword[rbx + 13892], 1
        jmp menu_LBB8_21
menu_LBB8_23:
        test cl, cl
        je menu_LBB8_21
        mov r14, qword[rbx + rsi + 1208]
        movsx ecx, byte[r14]
        mov eax, 18008
        cmp ecx, 47
        je menu_LBB8_25
        add ecx, -58
        cmp ecx, -10
        jb menu_LBB8_32
        cmp byte[r14 + 1], 58
        jne menu_LBB8_32
        cmp byte[r14 + 2], 47
        je menu_LBB8_25
menu_LBB8_32:
        xor eax, eax
        lea rcx, [menu_L_str_30]
menu_LBB8_33:
        cmp rax, 5
        je menu_LBB8_34
        mov dl, byte[rax + rcx]
        mov byte[rbx + rax + 18008], dl
        inc rax
        jmp menu_LBB8_33
menu_LBB8_22:
        lea ecx, [rax + 1]
        mov dword[rbx + 13888], ecx
        mov dword[rbx + 4*rax + 13492], edx
menu_LBB8_21:
        xor eax, eax
menu_LBB8_13:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
menu_LBB8_34:
        mov eax, 18013
menu_LBB8_25:
        mov ecx, 22103
        sub rcx, rax
        add rax, rbx
        xor edx, edx
menu_LBB8_26:
        mov sil, byte[r14 + rdx]
        test sil, sil
        je menu_LBB8_36
        cmp rcx, rdx
        je menu_LBB8_20
        mov byte[rax + rdx], sil
        inc rdx
        jmp menu_LBB8_26
menu_LBB8_36:
        mov byte[rdx + rax], 0
        lea rax, [menu_L_str_3]
        mov qword[rbx + 13904], rax
        lea rsi, [menu_L_str_4]
        mov rdi, r14
        call same
        test eax, eax
        je menu_LBB8_38
        mov qword[rbx + 13904], r14
        lea rax, [menu_L_str_5]
        jmp menu_LBB8_13
menu_LBB8_38:
        lea rsi, [menu_L_str_6]
        mov rdi, r14
        call same
        test eax, eax
        je menu_LBB8_40
        lea rax, [menu_L_str_7]
        mov qword[rbx + 13904], rax
        lea rax, [menu_L_str_8]
        jmp menu_LBB8_13
menu_LBB8_40:
        lea rsi, [menu_L_str_9]
        mov rdi, r14
        call same
        test eax, eax
        je menu_LBB8_42
        lea rax, [menu_L_str_10]
        mov qword[rbx + 13904], rax
        lea rax, [menu_L_str_11]
        jmp menu_LBB8_13
menu_LBB8_42:
        lea rsi, [menu_L_str_12]
        mov rdi, r14
        call same
        test eax, eax
        je menu_LBB8_44
        lea rax, [menu_L_str_13]
        jmp menu_LBB8_13
menu_LBB8_44:
        lea rsi, [menu_L_str_14]
        mov rdi, r14
        call same
        test eax, eax
        je menu_LBB8_46
        lea rax, [menu_L_str_15]
        jmp menu_LBB8_13
menu_LBB8_46:
        lea rsi, [menu_L_str_16]
        mov rdi, r14
        call same
        test eax, eax
        je menu_LBB8_48
        lea rax, [menu_L_str_17]
        jmp menu_LBB8_13
menu_LBB8_48:
        lea rsi, [menu_L_str_18]
        mov rdi, r14
        call same
        test eax, eax
        je menu_LBB8_50
        lea rax, [menu_L_str_19]
        jmp menu_LBB8_13
menu_LBB8_50:
        lea rsi, [menu_L_str_20]
        mov rdi, r14
        call same
        test eax, eax
        je menu_LBB8_52
        lea rax, [menu_L_str_21]
        jmp menu_LBB8_13
menu_LBB8_52:
        lea rsi, [menu_L_str_22]
        mov rdi, r14
        call same
        test eax, eax
        je menu_LBB8_54
        lea rax, [menu_L_str_23]
        jmp menu_LBB8_13
menu_LBB8_54:
        mov r15b, byte[r14]
        cmp r15b, 47
        jne menu_LBB8_60
        lea rsi, [menu_L_str_24]
        mov rdi, r14
        call same
        test eax, eax
        jne menu_LBB8_60
        lea rsi, [menu_L_str_25]
        mov rdi, r14
        call same
        test eax, eax
        jne menu_LBB8_60
        lea rsi, [menu_L_str_26]
        mov rdi, r14
        call same
        test eax, eax
        jne menu_LBB8_60
        lea rsi, [menu_L_str_27]
        mov rdi, r14
        call same
        test eax, eax
        je menu_LBB8_59
menu_LBB8_60:
        lea rax, [r14 + 1]
menu_LBB8_61:
        cmp r15b, 47
        je menu_LBB8_71
        movzx ecx, r15b
        test ecx, ecx
        jne menu_LBB8_72
        jmp menu_LBB8_63
menu_LBB8_71:
        mov r14, rax
menu_LBB8_72:
        mov r15b, byte[rax]
        inc rax
        jmp menu_LBB8_61
menu_LBB8_63:
        cmp byte[r14], 0
        je menu_LBB8_20
        xor eax, eax
        lea rcx, [menu_L_str_28]
menu_LBB8_65:
        cmp rax, 10
        je menu_LBB8_66
        mov dl, byte[rax + rcx]
        mov byte[rbx + rax + 13912], dl
        inc rax
        jmp menu_LBB8_65
menu_LBB8_66:
        lea rax, [rbx + 13912]
        xor ecx, ecx
menu_LBB8_67:
        mov dl, byte[r14 + rcx]
        test dl, dl
        je menu_LBB8_68
        cmp rcx, 4081
        je menu_LBB8_20
        mov byte[rbx + rcx + 13922], dl
        inc rcx
        jmp menu_LBB8_67
menu_LBB8_68:
        lea rsi, [rbx + 13922]
        xor edx, edx
        lea rdi, [menu_L_str_29]
menu_LBB8_69:
        cmp rdx, 4
        je menu_LBB8_70
        lea r8, [rsi + rdx]
        mov r9b, byte[rdx + rdi]
        mov byte[r8 + rcx], r9b
        inc rdx
        jmp menu_LBB8_69
menu_LBB8_70:
        add rbx, rdx
        mov byte[rcx + rbx + 13922], 0
        jmp menu_LBB8_13
menu_LBB8_59:
        mov rax, r14
        jmp menu_LBB8_13
arguments:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 13904]
        pop rbp
        ret
make_shape:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        xor eax, eax
menu_LBB10_1:
        cmp rax, 87120
        je menu_LBB10_2
        mov byte[r14 + rax], 0
        inc rax
        jmp menu_LBB10_1
menu_LBB10_2:
        cmp ebx, 2
        jne menu_LBB10_5
        push 1
        pop rcx
        xor eax, eax
        jmp menu_LBB10_6
menu_LBB10_5:
        lea rsi, [rbp - 48]
        mov rdi, r15
        call layout
        movsxd rcx, dword[r15 + 13888]
        cdqe
menu_LBB10_6:
        push 1
        pop rdx
        push 16
        pop rsi
        push -99
        pop rdi
        mov r8, rax
menu_LBB10_7:
        cmp r8, rcx
        jg menu_LBB10_16
        xor r9d, r9d
        mov r10d, edx
        cmp ebx, 2
        je menu_LBB10_10
        mov r9, r8
        sub r9, rax
        mov r9d, dword[rbp + 4*r9 - 48]
        movsxd r10, dword[r15 + 4*r8 + 13488]
        imul r10, r10, 12
        mov r10d, dword[r15 + r10 + 4]
menu_LBB10_10:
        cmp r10d, 16
        cmovge r10d, esi
        imul r11d, r9d, 26
        add r11d, 24
        sar r11d, 1
        add r10d, r9d
        imul r10d, r10d, 26
        add r10d, 24
        sar r10d, 1
        movsxd r9, r11d
        movsxd r10, r10d
        imul r11, r9, 396
        add r11, r14
menu_LBB10_11:
        cmp r9, r10
        jge menu_LBB10_17
        mov r12, rdi
menu_LBB10_13:
        test r12, r12
        je menu_LBB10_14
        mov byte[r11 + r12 + 99], 1
        inc r12
        jmp menu_LBB10_13
menu_LBB10_14:
        inc r9
        add r11, 396
        jmp menu_LBB10_11
menu_LBB10_17:
        inc r8
        add r14, 99
        jmp menu_LBB10_7
menu_LBB10_16:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
layout:
        push rbp
        mov rbp, rsp
        push rbx
        mov r10d, dword[rdi + 13888]
        xor ecx, ecx
        mov eax, r10d
        sub eax, dword[rdi + 13896]
        lea eax, [rax + 1]
        cmovl eax, ecx
        xor edx, edx
        cmp dword[rdi + 13900], 0
        sete dl
        shl edx, 4
        movsxd r8, eax
        push 15
        pop r9
menu_LBB11_1:
        movsxd r10, r10d
        cmp r8, r10
        jg menu_LBB11_2
        movsxd r10, dword[rdi + 4*r8 + 13488]
        imul r10, r10, 12
        mov r11d, dword[rdi + r10 + 4]
        lea ebx, [r11 - 16]
        neg ebx
        cmp r11d, 16
        cmovge ebx, ecx
        cmp edx, ebx
        cmovl ebx, edx
        mov dword[rsi], ebx
        mov edx, dword[rdi + r10 + 8]
        cmp edx, 15
        cmovge edx, r9d
        add edx, ebx
        inc r8
        mov r10d, dword[rdi + 13888]
        add rsi, 4
        jmp menu_LBB11_1
menu_LBB11_2:
        pop rbx
        pop rbp
        ret
at_root:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp dword[rdi + 13888], 0
        sete al
        pop rbp
        ret
draw_menu:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov qword[rbp - 64], rcx
        mov rbx, rsi
        mov dword[rbp - 52], r8d
        cmp r8d, 2
        jne menu_LBB13_4
        xor eax, eax
menu_LBB13_2:
        cmp rax, 20592
        je menu_LBB13_30
        mov dword[rbx + 4*rax], 14538703
        inc rax
        jmp menu_LBB13_2
menu_LBB13_4:
        mov r12, rdx
        mov r14, rdi
        lea rsi, [rbp - 160]
        call layout
        movsxd rcx, eax
        lea rax, [rbx + 12684]
        mov qword[rbp - 80], rax
        xor edx, edx
        mov rax, rbx
        mov ebx, 10065295
        mov r15d, 15921132
        mov qword[rbp - 104], rax
        mov qword[rbp - 72], rax
        mov qword[rbp - 48], r14
        mov qword[rbp - 96], rcx
menu_LBB13_5:
        movsxd rax, dword[r14 + 13888]
        sub rax, rcx
        cmp rdx, rax
        jg menu_LBB13_31
        lea rax, [rdx + rcx]
        mov qword[rbp - 112], rax
        movsxd rax, dword[r14 + 4*rax + 13488]
        imul rax, rax, 12
        lea rcx, [r14 + rax]
        mov qword[rbp - 128], rcx
        lea r8, [r14 + rax]
        add r8, 8
        mov eax, dword[r8]
        lea ecx, [rax - 15]
        xor r13d, r13d
        cmp eax, 16
        cmovl ecx, r13d
        mov qword[rbp - 144], rcx
        imul rax, rdx, 792
        add rax, qword[rbp - 104]
        mov qword[rbp - 120], rax
        mov qword[rbp - 136], rdx
        mov qword[rbp - 88], r8
menu_LBB13_7:
        cmp r13d, 16
        je menu_LBB13_9
        mov rax, qword[rbp - 144]
        add eax, r13d
        cmp eax, dword[r8 - 4]
        jge menu_LBB13_9
        mov rcx, qword[rbp - 128]
        mov ecx, dword[rcx]
        add ecx, eax
        movsxd rcx, ecx
        mov edx, dword[rbp + 4*rdx - 160]
        add edx, r13d
        imul edx, edx, 20592
        movsxd rsi, edx
        mov rdx, qword[rbp - 120]
        lea rdi, [rdx + 4*rsi]
        cmp eax, dword[r8]
        mov edx, 14538703
        mov r8d, 16249321
        cmove edx, r8d
        mov r8, qword[rbp - 72]
        lea r8, [r8 + 4*rsi]
        xor r9d, r9d
menu_LBB13_11:
        cmp r9, 26
        je menu_LBB13_12
        xor r10d, r10d
menu_LBB13_18:
        cmp r10, 198
        je menu_LBB13_19
        cmp r10, 197
        mov r11d, edx
        cmove r11d, ebx
        cmp r9, 25
        cmove r11d, ebx
        test r10, r10
        cmove r11d, r15d
        test r9, r9
        cmove r11d, r15d
        mov dword[r8 + 4*r10], r11d
        inc r10
        jmp menu_LBB13_18
menu_LBB13_19:
        inc r9
        add r8, 3168
        jmp menu_LBB13_11
menu_LBB13_12:
        imul rcx, rcx, 24
        mov rdx, qword[rbp - 48]
        add rdx, rcx
        add rdx, 1216
        mov r8, qword[rbp - 80]
        lea rsi, [r8 + 4*rsi]
        xor r8d, r8d
        xor r9d, r9d
menu_LBB13_13:
        cmp r9, 18
        je menu_LBB13_21
        xor r10d, r10d
menu_LBB13_15:
        cmp r10, 18
        je menu_LBB13_16
        imul r11d, dword[rdx], 324
        add r11d, r8d
        add r11d, r10d
        movsxd r11, r11d
        mov r11d, dword[r12 + 4*r11]
        cmp r11d, 16777215
        ja menu_LBB13_29
        mov dword[rsi + 4*r10], r11d
menu_LBB13_29:
        inc r10
        jmp menu_LBB13_15
menu_LBB13_16:
        inc r9
        add rsi, 3168
        add r8, 18
        jmp menu_LBB13_13
menu_LBB13_21:
        mov rsi, qword[rbp - 48]
        mov rcx, qword[rsi + rcx + 1200]
        mov rdx, qword[rbp - 88]
        cmp eax, dword[rdx]
        jne menu_LBB13_25
        lea rdx, [menu_L_str_1]
        mov rax, qword[rbp - 112]
        cmp dword[rsi + 13888], eax
        cmovne rdx, rcx
        jne menu_LBB13_26
        cmp dword[rbp - 52], 0
        jne menu_LBB13_26
        mov rax, qword[rbp - 48]
        cmp dword[rax + 13892], 0
        lea rax, [menu_L_str_2]
        cmovne rcx, rax
menu_LBB13_25:
        mov rdx, rcx
menu_LBB13_26:
        add rdi, 15928
        mov rsi, qword[rbp - 64]
        push 21
        pop rcx
        call draw_label
        inc r13d
        mov rdx, qword[rbp - 136]
        mov r8, qword[rbp - 88]
        jmp menu_LBB13_7
menu_LBB13_9:
        inc rdx
        mov eax, 792
        add qword[rbp - 72], rax
        add qword[rbp - 80], rax
        mov r14, qword[rbp - 48]
        mov rcx, qword[rbp - 96]
        jmp menu_LBB13_5
menu_LBB13_30:
        add rbx, 15864
        lea rdx, [menu_L_str]
        push 46
        pop rcx
        mov rdi, rbx
        mov rsi, qword[rbp - 64]
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_label
menu_LBB13_31:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
draw_label:
        push rbp
        mov rbp, rsp
        mov eax, ecx
menu_LBB14_1:
        sub eax, 1
        jb menu_LBB14_11
        movzx r8d, byte[rdx]
        test r8, r8
        je menu_LBB14_11
        shl r8d, 4
        add r8, rsi
        mov r9, rdi
        xor r10d, r10d
menu_LBB14_4:
        cmp r10, 16
        je menu_LBB14_12
        xor ecx, ecx
menu_LBB14_6:
        cmp rcx, 8
        je menu_LBB14_7
        movzx r11d, byte[r8 + r10]
        shl r11d, cl
        test r11b, r11b
        jns menu_LBB14_10
        mov dword[r9 + 4*rcx], 1381653
menu_LBB14_10:
        inc rcx
        jmp menu_LBB14_6
menu_LBB14_7:
        inc r10
        add r9, 3168
        jmp menu_LBB14_4
menu_LBB14_12:
        inc rdx
        add rdi, 32
        jmp menu_LBB14_1
menu_LBB14_11:
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
menu_LBB15_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je menu_LBB15_4
        cmp cl, dl
        jne menu_LBB15_4
        inc rax
        jmp menu_LBB15_1
menu_LBB15_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
menu_L_str:
        db 67,97,110,110,111,116,32,108,111,97,100,32,77,69,78,85,46,68,65,84,32,32,45,32,32,69,115,99,32,116,111,32,99,108,111,115,101,0
menu_L_str_1:
        db 67,97,110,110,111,116,32,115,116,97,114,116,32,112,114,111,103,114,97,109,0
menu_L_str_2:
        db 73,110,118,97,108,105,100,32,109,101,110,117,32,116,97,114,103,101,116,0
menu_L_str_3:
        db 1 dup 0
menu_L_str_4:
        db 47,115,121,115,47,119,101,108,99,111,109,101,46,104,116,109,0
menu_L_str_5:
        db 47,80,82,79,71,82,65,77,83,47,87,69,66,86,73,69,87,46,66,73,78,0
menu_L_str_6:
        db 47,115,121,115,47,101,120,97,109,112,108,101,46,97,115,109,0
menu_L_str_7:
        db 47,69,88,65,77,80,76,69,46,65,83,77,0
menu_L_str_8:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
menu_L_str_9:
        db 97,108,108,103,97,109,101,115,0
menu_L_str_10:
        db 47,115,101,116,116,105,110,103,115,47,103,97,109,101,115,46,105,110,105,0
menu_L_str_11:
        db 47,80,82,79,71,82,65,77,83,47,83,89,83,80,65,78,69,76,46,66,73,78,0
menu_L_str_12:
        db 47,115,121,115,47,64,114,101,115,104,97,114,101,0
menu_L_str_13:
        db 47,80,82,79,71,82,65,77,83,47,82,69,83,72,65,82,69,46,66,73,78,0
menu_L_str_14:
        db 100,101,118,101,108,111,112,47,112,105,112,101,116,0
menu_L_str_15:
        db 47,83,89,83,47,68,69,86,69,76,79,80,47,80,73,80,69,84,0
menu_L_str_16:
        db 116,101,114,109,105,110,97,108,0
menu_L_str_17:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
menu_L_str_18:
        db 70,105,108,101,32,77,97,110,97,103,101,114,115,47,107,102,97,114,0
menu_L_str_19:
        db 47,80,82,79,71,82,65,77,83,47,75,70,65,82,46,66,73,78,0
menu_L_str_20:
        db 70,105,108,101,32,77,97,110,97,103,101,114,115,47,107,102,109,50,0
menu_L_str_21:
        db 47,80,82,79,71,82,65,77,83,47,75,70,77,50,46,66,73,78,0
menu_L_str_22:
        db 70,105,108,101,32,77,97,110,97,103,101,114,115,47,69,111,108,105,116,101,0
menu_L_str_23:
        db 47,80,82,79,71,82,65,77,83,47,69,79,76,73,84,69,46,66,73,78,0
menu_L_str_24:
        db 47,107,111,108,105,98,114,105,111,115,47,109,101,100,105,97,47,122,115,101,97,47,122,115,101,97,0
menu_L_str_25:
        db 47,107,111,108,105,98,114,105,111,115,47,109,101,100,105,97,47,73,109,103,70,47,73,109,103,70,0
menu_L_str_26:
        db 47,107,111,108,105,98,114,105,111,115,47,109,101,100,105,97,47,102,112,108,97,121,0
menu_L_str_27:
        db 47,107,111,108,105,98,114,105,111,115,47,101,109,117,108,47,101,56,48,47,101,56,48,0
menu_L_str_28:
        db 47,80,82,79,71,82,65,77,83,47,0
menu_L_str_29:
        db 46,66,73,78,0
menu_L_str_30:
        db 47,83,89,83,47,0
virtual at scratch_end

end virtual
