; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        and dword[srcfile], 0
        push 1
        pop rbx
        mov dword[dstfile], ebx
        mov dword[spare], 2
        mov dword[shownums], ebx
        lea r15, [input_text]
cmm_LBB0_1:
        cmp ebx, 3
        je cmm_LBB0_12
        cmp byte[r14], 34
        jne cmm_LBB0_12
        and dword[typed], 0
        xor eax, eax
cmm_LBB0_4:
        mov cl, byte[r14 + rax + 1]
        cmp cl, 34
        je cmm_LBB0_8
        test cl, cl
        je cmm_LBB0_12
        cmp rax, 127
        je cmm_LBB0_12
        mov byte[rax + r15], cl
        inc rax
        mov dword[typed], eax
        jmp cmm_LBB0_4
cmm_LBB0_8:
        test rax, rax
        je cmm_LBB0_12
        add r14, rax
        inc r14
        mov byte[rax + r15], 0
        mov edi, ebx
        call load_side
cmm_LBB0_10:
        cmp byte[r14 + 1], 32
        lea r14, [r14 + 1]
        je cmm_LBB0_10
        inc ebx
        jmp cmm_LBB0_1
cmm_LBB0_12:
        call printpanel
cmm_LBB0_13:
        call wait_input
        mov rcx, rax
        shr rcx, 32
        test rax, rax
        js cmm_LBB0_20
        test cl, cl
        js cmm_LBB0_13
        movzx esi, cx
        mov edi, dword[prompt]
        test edi, edi
        je cmm_LBB0_26
        cmp esi, 1
        je cmm_LBB0_64
        cmp esi, 28
        sete dl
        mov ecx, dword[typed]
        test ecx, ecx
        setne r8b
        and r8b, dl
        cmp r8b, 1
        je cmm_LBB0_63
        movsxd rdx, ecx
        test edx, edx
        setne dil
        cmp esi, 14
        sete sil
        and sil, dil
        cmp sil, 1
        je cmm_LBB0_67
        lea esi, [rax - 32]
        cmp sil, 95
        setb sil
        cmp edx, 127
        setl dil
        and dil, sil
        cmp dil, 1
        jne cmm_LBB0_13
        jmp cmm_LBB0_68
cmm_LBB0_20:
        cmp dword[prompt], 0
        setne dl
        bt ecx, 8
        setae cl
        or cl, dl
        jne cmm_LBB0_13
        lea ecx, [rax - 2293760]
        cmp ecx, 2621439
        jbe cmm_LBB0_65
        mov ecx, eax
        shr ecx, 16
        mov edx, dword[verthoriz]
        test edx, edx
        je cmm_LBB0_25
        cmp eax, 12582912
        jae cmm_LBB0_41
        add ecx, 3
cmm_LBB0_25:
        cmp ecx, 96
        jb cmm_LBB0_13
        jmp cmm_LBB0_42
cmm_LBB0_26:
        cmp esi, 1
        je cmm_LBB0_87
        cmp cx, 65
        je cmm_LBB0_48
        movzx eax, cx
        cmp eax, 66
        je cmm_LBB0_52
        cmp eax, 327
        je cmm_LBB0_46
        cmp eax, 328
        je cmm_LBB0_56
        cmp eax, 329
        je cmm_LBB0_61
        cmp eax, 331
        je cmm_LBB0_44
        cmp eax, 333
        je cmm_LBB0_58
        cmp eax, 335
        je cmm_LBB0_57
        cmp eax, 336
        je cmm_LBB0_45
        cmp eax, 337
        je cmm_LBB0_47
        cmp eax, 61
        je cmm_LBB0_75
        cmp eax, 62
        je cmm_LBB0_76
        cmp eax, 63
        je cmm_LBB0_73
        cmp eax, 64
        jne cmm_LBB0_13
        jmp cmm_LBB0_72
cmm_LBB0_41:
        add ecx, -96
cmm_LBB0_42:
        test edx, edx
        mov eax, 288
        mov edx, 192
        cmove edx, eax
        cmp ecx, edx
        jae cmm_LBB0_13
        add ecx, -96
        shr ecx, 4
        add ecx, dword[page]
        mov eax, dword[rows]
        cmp ecx, eax
        setge dl
        test eax, eax
        sete sil
        or sil, dl
        jne cmm_LBB0_13
        jmp cmm_LBB0_70
cmm_LBB0_44:
        push -1
        jmp cmm_LBB0_59
cmm_LBB0_45:
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_13
        jmp cmm_LBB0_80
cmm_LBB0_46:
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_13
        jmp cmm_LBB0_77
cmm_LBB0_47:
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_13
        jmp cmm_LBB0_81
cmm_LBB0_48:
        mov eax, dword[diffcount]
        mov ecx, dword[cursor]
        xor edx, edx
        test eax, eax
        cmovle eax, edx
        shl rax, 2
cmm_LBB0_49:
        cmp rax, rdx
        je cmm_LBB0_13
        lea rsi, [diffs]
        mov esi, dword[rdx + rsi]
        add rdx, 4
        cmp esi, ecx
        jle cmm_LBB0_49
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_13
        jmp cmm_LBB0_86
cmm_LBB0_52:
        mov eax, dword[diffcount]
        mov ecx, dword[cursor]
cmm_LBB0_53:
        test eax, eax
        jle cmm_LBB0_13
        lea rdx, [diffs]
        mov edx, dword[rdx + 4*rax - 4]
        dec rax
        cmp edx, ecx
        jge cmm_LBB0_53
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_13
        jmp cmm_LBB0_84
cmm_LBB0_56:
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_13
        jmp cmm_LBB0_79
cmm_LBB0_57:
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_13
        jmp cmm_LBB0_78
cmm_LBB0_58:
        push 1
cmm_LBB0_59:
        pop rdi
        add edi, dword[linex]
        call scroll_column
        test eax, eax
        jne cmm_LBB0_12
        jmp cmm_LBB0_13
cmm_LBB0_61:
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_13
        cmp dword[verthoriz], 0
        push -12
        pop rcx
        push -6
        jmp cmm_LBB0_82
cmm_LBB0_63:
        call load_side
cmm_LBB0_64:
        and dword[prompt], 0
        jmp cmm_LBB0_69
cmm_LBB0_65:
        cmp eax, 3604480
        push 2
        pop rax
        sbb eax, 0
        mov dword[prompt], eax
cmm_LBB0_66:
        and dword[typed], 0
        mov byte[input_text], 0
        jmp cmm_LBB0_12
cmm_LBB0_67:
        lea eax, [rcx - 1]
        mov dword[typed], eax
        jmp cmm_LBB0_69
cmm_LBB0_68:
        inc ecx
        mov dword[typed], ecx
        mov byte[rdx + r15], al
cmm_LBB0_69:
        movsxd rax, dword[typed]
        mov byte[rax + r15], 0
        jmp cmm_LBB0_12
cmm_LBB0_70:
        xor edx, edx
        test ecx, ecx
        cmovg edx, ecx
cmm_LBB0_71:
        dec eax
        cmp edx, eax
        cmovl eax, edx
        mov dword[cursor], eax
        jmp cmm_LBB0_12
cmm_LBB0_72:
        xor eax, eax
        cmp dword[shownums], 0
        sete al
        mov dword[shownums], eax
        jmp cmm_LBB0_74
cmm_LBB0_73:
        xor eax, eax
        cmp dword[verthoriz], 0
        sete al
        mov dword[verthoriz], eax
cmm_LBB0_74:
        mov edi, dword[linex]
        call scroll_column
        jmp cmm_LBB0_12
cmm_LBB0_75:
        mov dword[prompt], 1
        jmp cmm_LBB0_66
cmm_LBB0_76:
        mov dword[prompt], 2
        jmp cmm_LBB0_66
cmm_LBB0_77:
        push 1
        pop rcx
        cmovle ecx, eax
        dec ecx
        mov dword[cursor], ecx
        jmp cmm_LBB0_12
cmm_LBB0_78:
        dec eax
        mov dword[cursor], eax
        jmp cmm_LBB0_12
cmm_LBB0_79:
        mov ecx, dword[cursor]
        cmp ecx, 2
        push 1
        pop rdx
        cmovge edx, ecx
        cmp edx, eax
        cmovge edx, eax
        dec edx
        mov dword[cursor], edx
        jmp cmm_LBB0_12
cmm_LBB0_80:
        mov ecx, dword[cursor]
        test ecx, ecx
        push -1
        pop rdx
        cmovns edx, ecx
        inc edx
        jmp cmm_LBB0_71
cmm_LBB0_81:
        cmp dword[verthoriz], 0
        push 12
        pop rcx
        push 6
cmm_LBB0_82:
        pop rdx
        cmove edx, ecx
        add edx, dword[cursor]
cmm_LBB0_84:
        xor ecx, ecx
        test edx, edx
        cmovg ecx, edx
cmm_LBB0_85:
        dec eax
        cmp ecx, eax
        cmovl eax, ecx
        mov dword[cursor], eax
        jmp cmm_LBB0_12
cmm_LBB0_86:
        xor ecx, ecx
        test esi, esi
        cmovg ecx, esi
        jmp cmm_LBB0_85
cmm_LBB0_87:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
load_side:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1064
        mov ebx, edi
        movsxd rax, dword[spare]
        imul r13, rax, 180360
        lea r12, [files]
        lea r14, [r12 + r13]
        lea r15, [input_text]
        mov edx, 131072
        mov rdi, r15
        mov rsi, r14
        call load_bounded
        test rax, rax
        js cmm_LBB1_43
        and qword[r14 + 131200], 0
        movsxd rcx, eax
        xor edx, edx
cmm_LBB1_2:
        cmp edx, eax
        jge cmm_LBB1_3
        movsxd rdi, dword[r14 + 131200]
        cmp rdi, 4096
        je cmm_LBB1_43
        lea esi, [rdi + 1]
        mov dword[r14 + 131200], esi
        mov dword[r14 + 4*rdi + 131208], edx
        movsxd rsi, edx
cmm_LBB1_8:
        cmp rcx, rsi
        je cmm_LBB1_9
        lea r8, [rsi + r13]
        movzx r8d, byte[r12 + r8]
        cmp r8d, 10
        je cmm_LBB1_13
        cmp r8d, 13
        je cmm_LBB1_13
        inc rsi
        jmp cmm_LBB1_8
cmm_LBB1_13:
        cmp rsi, rcx
        setl r8b
        jmp cmm_LBB1_14
cmm_LBB1_9:
        xor r8d, r8d
        mov esi, eax
cmm_LBB1_14:
        mov r9d, esi
        sub r9d, edx
        mov dword[r14 + 4*rdi + 147592], r9d
        cmp r9d, dword[r14 + 131204]
        jle cmm_LBB1_16
        mov dword[r14 + 131204], r9d
cmm_LBB1_16:
        mov edx, esi
        test r8b, r8b
        je cmm_LBB1_2
        movsxd rdi, esi
        lea rdx, [rdi + 1]
        cmp byte[r14 + rdi], 13
        jne cmm_LBB1_2
        cmp edx, eax
        jge cmm_LBB1_2
        add esi, 2
        cmp byte[r14 + rdx], 10
        cmovne esi, edx
        mov edx, esi
        jmp cmm_LBB1_2
cmm_LBB1_43:
        mov byte[failed], 1
cmm_LBB1_44:
        add rsp, 1064
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB1_3:
        xor eax, eax
cmm_LBB1_4:
        cmp rax, 256
        je cmm_LBB1_20
        or dword[rbp + 4*rax - 1104], -1
        inc rax
        jmp cmm_LBB1_4
cmm_LBB1_20:
        movsxd rdx, dword[r14 + 131200]
        lea eax, [rdx - 1]
        lea rcx, [r12 + r13]
        add rcx, 163972
        mov rsi, rdx
cmm_LBB1_21:
        sub rsi, 1
        jb cmm_LBB1_26
        cmp dword[rcx + 4*rsi - 16380], 0
        je cmm_LBB1_23
        movsxd rdi, dword[rcx + 4*rsi - 32764]
        movzx edi, byte[r14 + rdi]
        jmp cmm_LBB1_25
cmm_LBB1_23:
        xor edi, edi
cmm_LBB1_25:
        mov r8d, dword[rbp + 4*rdi - 1104]
        mov dword[rcx + 4*rdx], r8d
        mov dword[rbp + 4*rdi - 1104], eax
        dec eax
        mov rdx, rsi
        jmp cmm_LBB1_21
cmm_LBB1_26:
        mov byte[failed], 0
        movsxd rax, dword[typed]
        xor ecx, ecx
cmm_LBB1_27:
        cmp rcx, rax
        jg cmm_LBB1_28
        mov dl, byte[rcx + r15]
        mov byte[r14 + rcx + 131072], dl
        inc rcx
        jmp cmm_LBB1_27
cmm_LBB1_28:
        mov eax, dword[spare]
        cmp ebx, 1
        jne cmm_LBB1_30
        mov edx, dword[srcfile]
        mov dword[srcfile], eax
        mov ecx, dword[dstfile]
        jmp cmm_LBB1_31
cmm_LBB1_30:
        mov edx, dword[dstfile]
        mov dword[dstfile], eax
        mov ecx, eax
        mov eax, dword[srcfile]
cmm_LBB1_31:
        mov dword[spare], edx
        cdqe
        imul rax, rax, 180360
        and dword[linex], 0
        lea rsi, [r12 + rax]
        and dword[page], 0
        movsxd rcx, ecx
        and dword[cursor], 0
        imul rcx, rcx, 180360
        and dword[diffcount], 0
        lea rdx, [r12 + rcx]
        mov r8d, dword[rax + r12 + 131200]
        mov r9d, dword[rcx + r12 + 131200]
        xor r14d, r14d
        lea r10, [diffs]
        lea r11, [srcfilenums]
        xor r13d, r13d
        mov dword[rbp - 44], 0
        xor r15d, r15d
        xor r12d, r12d
        mov dword[rbp - 52], r8d
        mov dword[rbp - 48], r9d
        mov qword[rbp - 64], rsi
        mov qword[rbp - 80], rdx
cmm_LBB1_32:
        mov dword[rows], r14d
        movsxd rbx, dword[rbp - 44]
        cmp r12d, r8d
        jge cmm_LBB1_33
        cmp r15d, r9d
        jge cmm_LBB1_34
        mov rdi, rsi
        mov esi, r12d
        mov ecx, r15d
        call equal
        test eax, eax
        je cmm_LBB1_40
        lea eax, [r12 + 1]
        mov cl, 1
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 80]
        mov r8d, dword[rbp - 52]
        mov r9d, dword[rbp - 48]
        lea r10, [diffs]
        lea r11, [srcfilenums]
        jmp cmm_LBB1_41
cmm_LBB1_33:
        cmp r15d, r9d
        jge cmm_LBB1_44
cmm_LBB1_34:
        xor eax, eax
        cmp r12d, r8d
        setl al
        lea ecx, [rbx + 1]
        add eax, r12d
        mov dword[rbp - 44], ecx
        mov dword[diffcount], ecx
        mov dword[r10 + 4*rbx], r14d
        mov cl, 1
        cmp r12d, r8d
        jge cmm_LBB1_35
        xor ecx, ecx
cmm_LBB1_41:
        mov edi, r12d
        jmp cmm_LBB1_42
cmm_LBB1_35:
        push -1
        pop rdi
cmm_LBB1_42:
        mov dword[r13 + r11], edi
        movzx edi, cl
        and cl, 1
        and edi, 1
        add edi, r15d
        cmp cl, 1
        mov ecx, 0
        sbb ecx, ecx
        or ecx, r15d
        lea rbx, [dstfilenums]
        mov dword[r13 + rbx], ecx
        add r13, 4
        inc r14d
        mov r15d, edi
        mov r12d, eax
        jmp cmm_LBB1_32
cmm_LBB1_40:
        lea eax, [rbx + 1]
        mov dword[rbp - 44], eax
        mov dword[diffcount], eax
        lea rax, [diffs]
        mov dword[rax + 4*rbx], r14d
        mov rdi, qword[rbp - 64]
        mov esi, r12d
        mov rbx, qword[rbp - 80]
        mov rdx, rbx
        mov ecx, r15d
        call findline
        mov dword[rbp - 68], eax
        mov rdi, rbx
        mov esi, r15d
        mov rdx, qword[rbp - 64]
        mov ecx, r12d
        call findline
        lea r10, [diffs]
        mov ecx, dword[rbp - 68]
        cmp ecx, 101
        setge dl
        cmp ecx, eax
        setg cl
        or cl, dl
        cmp eax, 101
        setge al
        mov edx, ecx
        xor dl, 1
        or dl, al
        movzx esi, dl
        lea eax, [r12 + rsi]
        push -1
        pop rdi
        cmp sil, 1
        mov rsi, qword[rbp - 64]
        mov rdx, rbx
        mov r8d, dword[rbp - 52]
        mov r9d, dword[rbp - 48]
        lea r11, [srcfilenums]
        je cmm_LBB1_41
        jmp cmm_LBB1_42
equal:
        movsxd r8, esi
        mov esi, dword[rdi + 4*r8 + 147592]
        movsxd rcx, ecx
        xor eax, eax
        cmp esi, dword[rdx + 4*rcx + 147592]
        jne cmm_LBB2_5
        push rbp
        mov rbp, rsp
        push rbx
        xor r10d, r10d
        test esi, esi
        mov eax, 0
        cmovg eax, esi
cmm_LBB2_2:
        mov r9d, r10d
        cmp eax, r10d
        je cmm_LBB2_4
        mov r10d, dword[rdi + 4*r8 + 131208]
        add r10d, r9d
        movsxd r10, r10d
        mov r11b, byte[rdi + r10]
        mov r10d, dword[rdx + 4*rcx + 131208]
        add r10d, r9d
        movsxd rbx, r10d
        lea r10d, [r9 + 1]
        cmp r11b, byte[rdx + rbx]
        je cmm_LBB2_2
cmm_LBB2_4:
        xor eax, eax
        cmp r9d, esi
        setge al
        pop rbx
        pop rbp
cmm_LBB2_5:
        ret
findline:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r8d, esi
        mov r12, rdi
        mov dword[rbp - 44], ecx
        movsxd rax, ecx
        cmp dword[rdx + 4*rax + 147592], 0
        je cmm_LBB3_1
        movsxd rax, dword[rdx + 4*rax + 131208]
        movzx r15d, byte[rdx + rax]
        jmp cmm_LBB3_3
cmm_LBB3_1:
        xor r15d, r15d
cmm_LBB3_3:
        lea esi, [r8 + 1]
        mov qword[rbp - 56], r8
cmm_LBB3_4:
        cmp esi, -1
        je cmm_LBB3_5
        mov r13d, esi
        sub r13d, r8d
        cmp r13d, 100
        jg cmm_LBB3_5
        cmp esi, dword[r12 + 131200]
        jge cmm_LBB3_5
        movsxd r14, esi
        cmp dword[r12 + 4*r14 + 147592], 0
        je cmm_LBB3_10
        movsxd rax, dword[r12 + 4*r14 + 131208]
        movzx eax, byte[r12 + rax]
        jmp cmm_LBB3_12
cmm_LBB3_10:
        xor eax, eax
cmm_LBB3_12:
        cmp eax, r15d
        jne cmm_LBB3_15
        mov rdi, r12
        mov rbx, rdx
        mov ecx, dword[rbp - 44]
        call equal
        test eax, eax
        jne cmm_LBB3_6
        mov esi, dword[r12 + 4*r14 + 163976]
        mov rdx, rbx
        mov r8, qword[rbp - 56]
        jmp cmm_LBB3_4
cmm_LBB3_15:
        inc esi
        jmp cmm_LBB3_4
cmm_LBB3_5:
        push 101
        pop r13
cmm_LBB3_6:
        mov eax, r13d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
printpanel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov ecx, dword[cursor]
        mov edx, dword[page]
        cmp ecx, edx
        setge sil
        cmovl edx, ecx
        lea edi, [rcx - 6]
        lea eax, [rcx - 12]
        cmp dword[verthoriz], 0
        push 12
        pop r8
        push 6
        pop r9
        cmove r9d, r8d
        cmovne eax, edi
        mov qword[rbp - 48], r9
        lea edi, [rdx + r9]
        inc eax
        cmp ecx, edi
        setl cl
        cmovl eax, edx
        test sil, cl
        jne cmm_LBB4_2
        mov dword[page], eax
cmm_LBB4_2:
        mov edx, dword[rows]
        mov ecx, edx
        sub ecx, dword[rbp - 48]
        cmp eax, ecx
        jle cmm_LBB4_4
        xor eax, eax
        cmp edx, dword[rbp - 48]
        cmovg eax, ecx
        mov dword[page], eax
cmm_LBB4_4:
        call clear_canvas
        lea rcx, [cmm_L_str]
        push 20
        pop rdi
        push 14
        pop r14
        mov esi, r14d
        mov edx, 11397364
        call draw_text
        cmp dword[verthoriz], 0
        lea rax, [cmm_L_str_2]
        lea rcx, [cmm_L_str_1]
        cmove rcx, rax
        push 125
        pop rdi
        mov esi, r14d
        mov edx, 11320525
        call draw_text
        cmp dword[shownums], 0
        lea rax, [cmm_L_str_4]
        lea rcx, [cmm_L_str_3]
        cmove rcx, rax
        mov edi, 282
        mov esi, r14d
        mov edx, 11320525
        call draw_text
        mov esi, dword[linex]
        inc esi
        lea rbx, [rbp - 100]
        mov rdi, rbx
        call decimal_text
        lea rcx, [cmm_L_str_5]
        mov edi, 478
        mov esi, r14d
        mov edx, 11320525
        call draw_text
        mov edi, 542
        mov esi, r14d
        mov edx, 11397364
        mov rcx, rbx
        call draw_text
        push 16
        pop rbx
        push 34
        pop rsi
        push 18
        pop r14
        mov edi, ebx
        mov edx, 608
        mov ecx, 2505548
        mov r8d, r14d
        call fill_box
        push 54
        pop rsi
        mov edi, ebx
        mov edx, 608
        mov ecx, 2505548
        mov r8d, r14d
        call fill_box
        cmp dword[verthoriz], 0
        lea rax, [cmm_L_str_7]
        lea rcx, [cmm_L_str_6]
        cmove rcx, rax
        push 24
        pop rbx
        push 35
        pop r14
        mov edi, ebx
        mov esi, r14d
        mov edx, 11320525
        call draw_text
        cmp dword[verthoriz], 0
        lea rax, [cmm_L_str_9]
        lea rcx, [cmm_L_str_8]
        cmove rcx, rax
        push 55
        pop r15
        mov edi, ebx
        mov esi, r15d
        mov edx, 11320525
        call draw_text
        mov esi, dword[srcfile]
        lea rdx, [srcfilenums]
        mov edi, r14d
        call drawpath
        mov esi, dword[dstfile]
        lea rdx, [dstfilenums]
        mov edi, r15d
        call drawpath
        cmp dword[verthoriz], 0
        je cmm_LBB4_5
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 72], rax
        lea esi, [rax + 93]
        push 14
        pop rdi
        push 3
        pop r8
        mov edx, 611
        mov ecx, 2505548
        call fill_box
        jmp cmm_LBB4_7
cmm_LBB4_5:
        push 91
        pop rsi
        push 3
        pop rdx
        mov edi, 318
        mov ecx, 2505548
        mov r8d, 197
        call fill_box
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 72], rax
cmm_LBB4_7:
        movsxd r13, dword[page]
        mov edx, r13d
        shl edx, 4
        add edx, 96
        lea rdi, [4*r13]
cmm_LBB4_8:
        movsxd rax, dword[rows]
        cmp r13, rax
        jge cmm_LBB4_10
        mov eax, dword[page]
        mov rcx, qword[rbp - 48]
        add ecx, eax
        movsxd rcx, ecx
        cmp r13, rcx
        jge cmm_LBB4_10
        mov qword[rbp - 88], r13
        shl eax, 4
        mov ecx, edx
        sub ecx, eax
        mov r15d, dword[verthoriz]
        lea ebx, [rcx - 3]
        test r15d, r15d
        cmove ebx, ecx
        cmovne r15d, dword[rbp - 72]
        push 14
        pop r14
        mov eax, 323
        cmove r14d, eax
        mov r13d, 611
        mov eax, 302
        cmove r13d, eax
        add r15d, ecx
        lea rax, [srcfilenums]
        mov esi, dword[rdi + rax]
        lea rax, [dstfilenums]
        mov ecx, dword[rdi + rax]
        mov eax, esi
        or eax, ecx
        mov dword[rbp - 60], edx
        mov qword[rbp - 80], rdi
        mov dword[rbp - 56], esi
        mov dword[rbp - 52], ecx
        js cmm_LBB4_13
        movsxd rax, dword[srcfile]
        imul rdi, rax, 180360
        lea r8, [files]
        add rdi, r8
        movsxd rax, dword[dstfile]
        imul rdx, rax, 180360
        add rdx, r8
        call equal
        xor r12d, r12d
        test eax, eax
        jne cmm_LBB4_19
        push 14
        pop rdi
        mov esi, ebx
        mov edx, r13d
        mov ecx, 3028042
        push 16
        pop r12
        mov r8d, r12d
        call fill_box
        mov edi, r14d
        mov esi, r15d
        mov edx, r13d
        mov ecx, 3028042
        mov r8d, r12d
        call fill_box
        push 1
        pop r12
        jmp cmm_LBB4_19
cmm_LBB4_13:
        cmp esi, -1
        je cmm_LBB4_14
        xor r12d, r12d
        cmp ecx, -1
        jne cmm_LBB4_19
        push 14
        pop rdi
        mov esi, ebx
        mov edx, r13d
        mov ecx, 4862007
        push 16
        pop r8
        call fill_box
        jmp cmm_LBB4_19
cmm_LBB4_14:
        mov edi, r14d
        mov esi, r15d
        mov edx, r13d
        mov ecx, 2116670
        push 16
        pop r8
        call fill_box
        xor r12d, r12d
cmm_LBB4_19:
        mov r13, qword[rbp - 88]
        cmp r13d, dword[cursor]
        jne cmm_LBB4_22
        push 6
        pop rdi
        mov esi, ebx
        push 4
        pop rdx
        mov ecx, 11397364
        push 16
        pop r8
        call fill_box
        cmp dword[verthoriz], 0
        je cmm_LBB4_22
        push 6
        pop rdi
        mov esi, r15d
        push 4
        pop rdx
        mov ecx, 11397364
        push 16
        pop r8
        call fill_box
cmm_LBB4_22:
        mov edx, dword[srcfile]
        mov r8d, dword[dstfile]
        mov dword[rsp], r12d
        push 20
        pop rdi
        mov esi, ebx
        mov ebx, dword[rbp - 56]
        mov ecx, ebx
        mov r14d, r12d
        mov r12d, dword[rbp - 52]
        mov r9d, r12d
        call drawline
        cmp dword[verthoriz], 0
        push 20
        pop rdi
        mov eax, 328
        cmove edi, eax
        mov edx, dword[dstfile]
        mov r8d, dword[srcfile]
        mov dword[rsp], r14d
        mov esi, r15d
        mov ecx, r12d
        mov r9d, ebx
        call drawline
        inc r13
        mov edx, dword[rbp - 60]
        add edx, 16
        mov rdi, qword[rbp - 80]
        add rdi, 4
        jmp cmm_LBB4_8
cmm_LBB4_10:
        cmp dword[prompt], 0
        je cmm_LBB4_23
        push 16
        pop rdi
        push 53
        pop r8
        mov esi, 261
        mov edx, 608
        mov ecx, 2505548
        call fill_box
        lea rcx, [cmm_L_str_10]
        push 24
        pop rbx
        mov edi, ebx
        mov esi, 267
        mov edx, 11397364
        call draw_text
        mov eax, dword[typed]
        cmp eax, 75
        push 74
        pop rcx
        cmovge ecx, eax
        lea rax, [input_text]
        add rcx, rax
        add rcx, -74
        mov edi, ebx
        mov esi, 289
        mov edx, 15330802
        jmp cmm_LBB4_29
cmm_LBB4_23:
        cmp byte[failed], 0
        je cmm_LBB4_25
        lea rcx, [cmm_L_str_11]
        jmp cmm_LBB4_28
cmm_LBB4_25:
        lea rcx, [cmm_L_str_13]
        cmp dword[diffcount], 0
        jne cmm_LBB4_28
        movsxd rax, dword[srcfile]
        imul rax, rax, 180360
        lea rdx, [files]
        cmp byte[rax + rdx + 131072], 0
        je cmm_LBB4_28
        movsxd rax, dword[dstfile]
        imul rax, rax, 180360
        cmp byte[rax + rdx + 131072], 0
        lea rax, [cmm_L_str_13]
        lea rcx, [cmm_L_str_12]
        cmove rcx, rax
cmm_LBB4_28:
        push 20
        pop rdi
        mov esi, 299
        mov edx, 11320525
cmm_LBB4_29:
        call draw_text
        call present_canvas
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drawpath:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rdx
        mov ebx, edi
        movsxd rax, esi
        imul rax, rax, 180360
        lea rsi, [files]
        lea r12, [rsi + rax]
        lea rcx, [rax + rsi]
        add rcx, 131072
        mov edx, dword[shownums]
        lea r15, [rax + rsi]
        add r15, 131074
        push -1
        pop rax
cmm_LBB5_1:
        inc eax
        cmp byte[r15 - 2], 0
        lea r15, [r15 + 1]
        jne cmm_LBB5_1
        test edx, edx
        push 56
        pop rdx
        push 63
        pop r13
        cmove r13d, edx
        cmp r13d, eax
        jae cmm_LBB5_4
        lea rcx, [cmm_L_str_14]
        push 112
        pop rdi
        mov esi, ebx
        mov edx, 15330802
        call draw_text
        mov eax, r13d
        sub r15, rax
        mov edi, 136
        mov esi, ebx
        mov edx, 15330802
        mov rcx, r15
        jmp cmm_LBB5_5
cmm_LBB5_4:
        push 112
        pop rdi
        mov esi, ebx
        mov edx, 15330802
cmm_LBB5_5:
        call draw_text
        cmp dword[shownums], 0
        jne cmm_LBB5_13
        movsxd rcx, dword[page]
        movsxd rdx, dword[rows]
        mov rax, rcx
        shl rax, 32
        mov rsi, 4294967296
cmm_LBB5_7:
        cmp rcx, rdx
        jge cmm_LBB5_11
        cmp dword[r14 + 4*rcx], 0
        jns cmm_LBB5_10
        inc rcx
        add rax, rsi
        jmp cmm_LBB5_7
cmm_LBB5_11:
        mov esi, dword[r12 + 131200]
        jmp cmm_LBB5_12
cmm_LBB5_10:
        sar rax, 30
        mov esi, dword[r14 + rax]
        inc esi
cmm_LBB5_12:
        lea r14, [rbp - 52]
        mov rdi, r14
        call decimal_text
        mov edi, 574
        mov esi, ebx
        mov edx, 11320525
        mov rcx, r14
        call draw_text
cmm_LBB5_13:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drawline:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov dword[rbp - 52], r9d
        mov dword[rbp - 48], esi
        mov qword[rbp - 64], rdi
        cmp ecx, -1
        je cmm_LBB6_26
        mov r12d, ecx
        movsxd rax, edx
        imul r13, rax, 180360
        lea r14, [files]
        add r13, r14
        movsxd rax, r8d
        imul rbx, rax, 180360
        cmp dword[shownums], 0
        je cmm_LBB6_3
        lea esi, [r12 + 1]
        lea r15, [rbp - 108]
        mov rdi, r15
        call decimal_text
        mov r14, qword[rbp - 64]
        mov edi, r14d
        mov esi, dword[rbp - 48]
        mov edx, 11320525
        mov rcx, r15
        call draw_text
        add r14d, 38
        mov qword[rbp - 64], r14
        lea r14, [files]
cmm_LBB6_3:
        add r14, rbx
        call visible_cols
        mov r9d, eax
        movsxd r10, r12d
        mov r11d, dword[r13 + 4*r10 + 147592]
        mov r15b, 1
        xor eax, eax
        mov r12d, dword[rbp - 52]
        test r12d, r12d
        mov qword[rbp - 88], r14
        js cmm_LBB6_4
        mov ecx, r12d
        mov ebx, dword[r14 + 4*rcx + 147592]
        cmp dword[rbp + 16], 0
        je cmm_LBB6_10
        test ebx, ebx
        je cmm_LBB6_10
        cmp r11d, ebx
        mov edx, ebx
        cmovl edx, r11d
        xor esi, esi
        test edx, edx
        cmovle edx, esi
cmm_LBB6_8:
        cmp edx, esi
        sete r15b
        je cmm_LBB6_10
        mov edi, dword[r13 + 4*r10 + 131208]
        add edi, esi
        movsxd rdi, edi
        mov dil, byte[r13 + rdi]
        mov r8d, dword[r14 + 4*rcx + 131208]
        add r8d, esi
        movsxd r8, r8d
        inc esi
        cmp dil, byte[r14 + r8]
        jne cmm_LBB6_8
        jmp cmm_LBB6_10
cmm_LBB6_4:
        xor ebx, ebx
cmm_LBB6_10:
        movsxd rcx, r12d
        mov qword[rbp - 80], rcx
        mov edx, 15330802
        xor r14d, r14d
        mov dword[rbp - 68], ebx
        mov byte[rbp - 41], r15b
        mov qword[rbp - 96], r13
cmm_LBB6_11:
        cmp r9d, r14d
        je cmm_LBB6_25
        mov ecx, dword[linex]
        lea rsi, [r14 + rcx]
        cmp esi, r11d
        jge cmm_LBB6_24
        mov edi, dword[r13 + 4*r10 + 131208]
        add edi, ecx
        add edi, r14d
        movsxd rdi, edi
        mov r12b, byte[r13 + rdi]
        mov edi, 15330802
        test r15b, r15b
        jne cmm_LBB6_17
        mov edi, 16767592
        cmp esi, ebx
        jge cmm_LBB6_17
        mov rsi, qword[rbp - 88]
        mov rdi, qword[rbp - 80]
        add ecx, dword[rsi + 4*rdi + 131208]
        add ecx, r14d
        movsxd rcx, ecx
        mov edi, 15330802
        cmp r12b, byte[rsi + rcx]
        je cmm_LBB6_17
        mov edi, 16767592
cmm_LBB6_17:
        cmp r14d, eax
        jbe cmm_LBB6_20
        cmp edx, edi
        je cmm_LBB6_20
        mov ecx, r14d
        sub ecx, eax
        mov byte[rbp + rcx - 192], 0
        mov rcx, qword[rbp - 64]
        mov dword[rbp - 52], edi
        lea edi, [rcx + 8*rax]
        mov esi, dword[rbp - 48]
        lea rcx, [rbp - 192]
        mov r15, r9
        mov r13, r10
        mov ebx, r11d
        call draw_text
        mov edi, dword[rbp - 52]
        mov r11d, ebx
        mov ebx, dword[rbp - 68]
        mov r10, r13
        mov r13, qword[rbp - 96]
        mov r9, r15
        mov r15b, byte[rbp - 41]
        mov eax, r14d
cmm_LBB6_20:
        lea ecx, [r12 - 32]
        cmp cl, 95
        jb cmm_LBB6_21
        push 46
        pop rcx
        jmp cmm_LBB6_23
cmm_LBB6_21:
        movzx ecx, r12b
cmm_LBB6_23:
        mov edx, eax
        lea rsi, [rbp - 192]
        sub rsi, rdx
        mov byte[rsi + r14], cl
        inc r14
        mov edx, edi
        jmp cmm_LBB6_11
cmm_LBB6_24:
        mov r9d, r14d
cmm_LBB6_25:
        sub r9d, eax
        movsxd rcx, r9d
        mov byte[rbp + rcx - 192], 0
        mov rcx, qword[rbp - 64]
        lea edi, [rcx + 8*rax]
        lea rcx, [rbp - 192]
        mov esi, dword[rbp - 48]
        call draw_text
cmm_LBB6_26:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
visible_cols:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp dword[shownums], 0
        sete al
        cmp dword[verthoriz], 0
        lea ecx, [rax + 4*rax + 37]
        lea eax, [rax + 4*rax + 75]
        cmove eax, ecx
        add eax, -5
        pop rbp
        ret
scroll_column:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        movsxd rax, dword[srcfile]
        imul rax, rax, 180360
        lea rcx, [files]
        mov eax, dword[rax + rcx + 131204]
        movsxd rdx, dword[dstfile]
        imul rdx, rdx, 180360
        mov r14d, dword[rdx + rcx + 131204]
        cmp eax, r14d
        cmovg r14d, eax
        call visible_cols
        sub r14d, eax
        cmp ebx, r14d
        cmovl r14d, ebx
        xor eax, eax
        test r14d, r14d
        cmovle r14d, eax
        cmp r14d, dword[linex]
        je cmm_LBB8_2
        mov dword[linex], r14d
        push 1
        pop rax
cmm_LBB8_2:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_L_str:
        db 68,105,102,102,32,84,111,111,108,0
cmm_L_str_1:
        db 70,53,32,83,105,100,101,32,98,121,32,115,105,100,101,0
cmm_L_str_2:
        db 70,53,32,83,116,97,99,107,32,112,97,110,101,115,0
cmm_L_str_3:
        db 70,54,32,72,105,100,101,32,110,117,109,98,101,114,115,0
cmm_L_str_4:
        db 70,54,32,83,104,111,119,32,110,117,109,98,101,114,115,0
cmm_L_str_5:
        db 67,111,108,117,109,110,0
cmm_L_str_6:
        db 84,111,112,32,70,51,0
cmm_L_str_7:
        db 76,101,102,116,32,70,51,0
cmm_L_str_8:
        db 66,111,116,116,111,109,32,70,52,0
cmm_L_str_9:
        db 82,105,103,104,116,32,70,52,0
cmm_L_str_10:
        db 70,105,108,101,32,112,97,116,104,46,32,69,110,116,101,114,32,111,112,101,110,115,44,32,69,115,99,32,99,97,110,99,101,108,115,46,0
cmm_L_str_11:
        db 67,97,110,110,111,116,32,111,112,101,110,32,102,105,108,101,44,32,111,114,32,101,120,99,101,101,100,115,32,49,50,56,32,75,105,66,32,47,32,52,48,57,54,32,108,105,110,101,115,46,0
cmm_L_str_12:
        db 70,105,108,101,115,32,97,114,101,32,105,100,101,110,116,105,99,97,108,46,0
cmm_L_str_13:
        db 65,114,114,111,119,115,32,47,32,80,97,103,101,32,107,101,121,115,32,115,99,114,111,108,108,46,32,70,55,32,110,101,120,116,32,47,32,70,56,32,112,114,101,118,105,111,117,115,32,100,105,102,102,101,114,101,110,99,101,46,0
cmm_L_str_14:
        db 46,46,46,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
srcfile:
        rb 4
        align 4
dstfile:
        rb 4
        align 4
spare:
        rb 4
        align 4
shownums:
        rb 4
        align 4
prompt:
        rb 4
        align 4
verthoriz:
        rb 4
        align 4
page:
        rb 4
        align 4
rows:
        rb 4
        align 4
typed:
        rb 4
        align 16
input_text:
        rb 128
        align 16
files:
        rb 541080
        align 4
failed:
        rb 1
        align 4
linex:
        rb 4
        align 4
cursor:
        rb 4
        align 4
diffcount:
        rb 4
        align 16
diffs:
        rb 32768
        align 16
srcfilenums:
        rb 32768
        align 16
dstfilenums:
        rb 32768
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
