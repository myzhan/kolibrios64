; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        and dword[srcfile], 0
        mov dword[dstfile], 1
        mov dword[spare], 2
        push 1
        pop r14
        lea r15, [input_text]
cmm_LBB0_1:
        cmp r14d, 3
        je cmm_LBB0_12
        cmp byte[rbx], 34
        jne cmm_LBB0_12
        and dword[typed], 0
        xor eax, eax
cmm_LBB0_4:
        mov cl, byte[rbx + rax + 1]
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
        add rbx, rax
        inc rbx
        mov byte[rax + r15], 0
        mov edi, r14d
        call load_side
cmm_LBB0_10:
        cmp byte[rbx + 1], 32
        lea rbx, [rbx + 1]
        je cmm_LBB0_10
        inc r14d
        jmp cmm_LBB0_1
cmm_LBB0_12:
        call printpanel
cmm_LBB0_13:
        call wait_input
        mov rcx, rax
        shr rcx, 32
        test rax, rax
        js cmm_LBB0_14
        test cl, cl
        js cmm_LBB0_13
        movzx esi, cx
        mov edi, dword[prompt]
        test edi, edi
        je cmm_LBB0_30
        cmp esi, 1
        je cmm_LBB0_22
        cmp esi, 28
        sete dl
        mov ecx, dword[typed]
        test ecx, ecx
        setne r8b
        and r8b, dl
        cmp r8b, 1
        je cmm_LBB0_24
        movsxd rdx, ecx
        test edx, edx
        setne dil
        cmp esi, 14
        sete sil
        and sil, dil
        cmp sil, 1
        je cmm_LBB0_26
        lea esi, [rax - 32]
        cmp sil, 95
        setb sil
        cmp edx, 127
        setl dil
        and dil, sil
        cmp dil, 1
        jne cmm_LBB0_13
        jmp cmm_LBB0_28
cmm_LBB0_14:
        cmp dword[prompt], 0
        setne dl
        bt ecx, 8
        setae cl
        or cl, dl
        jne cmm_LBB0_13
        lea ecx, [rax - 2293760]
        cmp ecx, 2621439
        jbe cmm_LBB0_16
        mov ecx, eax
        shr ecx, 16
        add eax, -18874368
        cmp eax, -12582912
        jb cmm_LBB0_13
        add ecx, -96
        shr ecx, 4
        add ecx, dword[page]
        xor eax, eax
        test ecx, ecx
        cmovg eax, ecx
cmm_LBB0_57:
        cmp eax, dword[rows]
        jge cmm_LBB0_13
        jmp cmm_LBB0_48
cmm_LBB0_30:
        cmp esi, 1
        je cmm_LBB0_62
        cmp cx, 65
        je cmm_LBB0_53
        movzx eax, cx
        cmp eax, 66
        je cmm_LBB0_58
        cmp eax, 327
        je cmm_LBB0_44
        cmp eax, 328
        je cmm_LBB0_49
        cmp eax, 329
        je cmm_LBB0_51
        cmp eax, 335
        je cmm_LBB0_46
        cmp eax, 336
        je cmm_LBB0_50
        cmp eax, 337
        je cmm_LBB0_52
        cmp eax, 61
        je cmm_LBB0_42
        cmp eax, 62
        jne cmm_LBB0_13
        jmp cmm_LBB0_41
cmm_LBB0_46:
        mov eax, dword[rows]
        test eax, eax
        jle cmm_LBB0_13
        jmp cmm_LBB0_47
cmm_LBB0_52:
        mov ecx, dword[cursor]
        cmp ecx, -11
        push -12
        pop rax
        cmovge eax, ecx
        add eax, 12
        jmp cmm_LBB0_57
cmm_LBB0_50:
        mov ecx, dword[cursor]
        test ecx, ecx
        push -1
        pop rax
        cmovns eax, ecx
        inc eax
        jmp cmm_LBB0_57
cmm_LBB0_49:
        mov ecx, dword[cursor]
        cmp ecx, 2
        push 1
        pop rax
        cmovge eax, ecx
        cmp eax, dword[rows]
        jg cmm_LBB0_13
        jmp cmm_LBB0_47
cmm_LBB0_51:
        mov ecx, dword[cursor]
        cmp ecx, 13
        push 12
        pop rax
        cmovge eax, ecx
        add eax, -12
        jmp cmm_LBB0_57
cmm_LBB0_58:
        mov eax, dword[diffcount]
        mov ecx, dword[cursor]
cmm_LBB0_59:
        test eax, eax
        jle cmm_LBB0_13
        lea rdx, [diffs]
        mov edx, dword[rdx + 4*rax - 4]
        dec rax
        cmp edx, ecx
        jge cmm_LBB0_59
        xor eax, eax
        test edx, edx
        cmovg eax, edx
        jmp cmm_LBB0_57
cmm_LBB0_44:
        cmp dword[rows], 0
        jle cmm_LBB0_13
        jmp cmm_LBB0_45
cmm_LBB0_53:
        mov eax, dword[diffcount]
        mov ecx, dword[cursor]
        xor edx, edx
        test eax, eax
        cmovle eax, edx
        shl rax, 2
cmm_LBB0_54:
        cmp rax, rdx
        je cmm_LBB0_13
        lea rsi, [diffs]
        mov esi, dword[rdx + rsi]
        add rdx, 4
        cmp esi, ecx
        jle cmm_LBB0_54
        xor eax, eax
        test esi, esi
        cmovg eax, esi
        jmp cmm_LBB0_57
cmm_LBB0_24:
        call load_side
cmm_LBB0_22:
        and dword[prompt], 0
        jmp cmm_LBB0_29
cmm_LBB0_16:
        cmp eax, 3604480
        push 2
        pop rax
        sbb eax, 0
        mov dword[prompt], eax
cmm_LBB0_43:
        and dword[typed], 0
        mov byte[input_text], 0
        jmp cmm_LBB0_12
cmm_LBB0_26:
        lea eax, [rcx - 1]
        mov dword[typed], eax
        jmp cmm_LBB0_29
cmm_LBB0_28:
        inc ecx
        mov dword[typed], ecx
        mov byte[rdx + r15], al
cmm_LBB0_29:
        movsxd rax, dword[typed]
        mov byte[rax + r15], 0
        jmp cmm_LBB0_12
cmm_LBB0_47:
        dec eax
cmm_LBB0_48:
        mov dword[cursor], eax
        jmp cmm_LBB0_12
cmm_LBB0_42:
        mov dword[prompt], 1
        jmp cmm_LBB0_43
cmm_LBB0_41:
        mov dword[prompt], 2
        jmp cmm_LBB0_43
cmm_LBB0_45:
        and dword[cursor], 0
        jmp cmm_LBB0_12
cmm_LBB0_62:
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
        imul r13, rax, 180356
        lea r12, [files]
        lea r14, [r12 + r13]
        lea r15, [input_text]
        mov edx, 131072
        mov rdi, r15
        mov rsi, r14
        call load_bounded
        test rax, rax
        js cmm_LBB1_39
        and dword[r14 + 131200], 0
        movsxd rcx, eax
        xor edi, edi
cmm_LBB1_2:
        mov edx, eax
        sub edx, edi
        jle cmm_LBB1_3
        movsxd rsi, dword[r14 + 131200]
        cmp rsi, 4096
        je cmm_LBB1_39
        lea r8d, [rsi + 1]
        mov dword[r14 + 131200], r8d
        mov dword[r14 + 4*rsi + 131204], edi
        movsxd r8, edi
        add edi, 2
        lea r9, [r14 + r8]
        mov r11, rcx
        sub r11, r8
        xor r10d, r10d
        mov r8d, edi
cmm_LBB1_8:
        cmp r11, r10
        je cmm_LBB1_15
        movzx edi, byte[r9 + r10]
        cmp edi, 10
        je cmm_LBB1_12
        cmp edi, 13
        je cmm_LBB1_12
        inc r8d
        inc r10
        jmp cmm_LBB1_8
cmm_LBB1_12:
        mov dword[r14 + 4*rsi + 147588], r10d
        lea edi, [r8 - 1]
        cmp byte[r10 + r9], 13
        jne cmm_LBB1_2
        cmp edi, eax
        jge cmm_LBB1_2
        movsxd rdx, edi
        cmp byte[r14 + rdx], 10
        cmovne r8d, edi
        mov edi, r8d
        jmp cmm_LBB1_2
cmm_LBB1_15:
        mov dword[r14 + 4*rsi + 147588], edx
        mov edi, eax
        jmp cmm_LBB1_2
cmm_LBB1_39:
        mov byte[failed], 1
cmm_LBB1_40:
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
        je cmm_LBB1_16
        or dword[rbp + 4*rax - 1104], -1
        inc rax
        jmp cmm_LBB1_4
cmm_LBB1_16:
        movsxd rdx, dword[r14 + 131200]
        lea eax, [rdx - 1]
        lea rcx, [r12 + r13]
        add rcx, 163968
        mov rsi, rdx
cmm_LBB1_17:
        sub rsi, 1
        jb cmm_LBB1_22
        cmp dword[rcx + 4*rsi - 16380], 0
        je cmm_LBB1_19
        movsxd rdi, dword[rcx + 4*rsi - 32764]
        movzx edi, byte[r14 + rdi]
        jmp cmm_LBB1_21
cmm_LBB1_19:
        xor edi, edi
cmm_LBB1_21:
        mov r8d, dword[rbp + 4*rdi - 1104]
        mov dword[rcx + 4*rdx], r8d
        mov dword[rbp + 4*rdi - 1104], eax
        dec eax
        mov rdx, rsi
        jmp cmm_LBB1_17
cmm_LBB1_22:
        mov byte[failed], 0
        movsxd rax, dword[typed]
        xor ecx, ecx
cmm_LBB1_23:
        cmp rcx, rax
        jg cmm_LBB1_24
        mov dl, byte[rcx + r15]
        mov byte[r14 + rcx + 131072], dl
        inc rcx
        jmp cmm_LBB1_23
cmm_LBB1_24:
        mov eax, dword[spare]
        cmp ebx, 1
        jne cmm_LBB1_26
        mov edx, dword[srcfile]
        mov dword[srcfile], eax
        mov ecx, dword[dstfile]
        jmp cmm_LBB1_27
cmm_LBB1_26:
        mov edx, dword[dstfile]
        mov dword[dstfile], eax
        mov ecx, eax
        mov eax, dword[srcfile]
cmm_LBB1_27:
        mov dword[spare], edx
        cdqe
        imul rax, rax, 180356
        lea rsi, [r12 + rax]
        and dword[page], 0
        movsxd rcx, ecx
        and dword[cursor], 0
        imul rcx, rcx, 180356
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
cmm_LBB1_28:
        mov dword[rows], r14d
        movsxd rbx, dword[rbp - 44]
        cmp r12d, r8d
        jge cmm_LBB1_29
        cmp r15d, r9d
        jge cmm_LBB1_30
        mov rdi, rsi
        mov esi, r12d
        mov ecx, r15d
        call equal
        test eax, eax
        je cmm_LBB1_36
        lea eax, [r12 + 1]
        mov cl, 1
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 80]
        mov r8d, dword[rbp - 52]
        mov r9d, dword[rbp - 48]
        lea r10, [diffs]
        lea r11, [srcfilenums]
        jmp cmm_LBB1_37
cmm_LBB1_29:
        cmp r15d, r9d
        jge cmm_LBB1_40
cmm_LBB1_30:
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
        jge cmm_LBB1_31
        xor ecx, ecx
cmm_LBB1_37:
        mov edi, r12d
        jmp cmm_LBB1_38
cmm_LBB1_31:
        push -1
        pop rdi
cmm_LBB1_38:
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
        jmp cmm_LBB1_28
cmm_LBB1_36:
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
        je cmm_LBB1_37
        jmp cmm_LBB1_38
equal:
        movsxd r8, esi
        mov esi, dword[rdi + 4*r8 + 147588]
        movsxd rcx, ecx
        xor eax, eax
        cmp esi, dword[rdx + 4*rcx + 147588]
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
        mov r10d, dword[rdi + 4*r8 + 131204]
        add r10d, r9d
        movsxd r10, r10d
        mov r11b, byte[rdi + r10]
        mov r10d, dword[rdx + 4*rcx + 131204]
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
        cmp dword[rdx + 4*rax + 147588], 0
        je cmm_LBB3_1
        movsxd rax, dword[rdx + 4*rax + 131204]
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
        cmp dword[r12 + 4*r14 + 147588], 0
        je cmm_LBB3_10
        movsxd rax, dword[r12 + 4*r14 + 131204]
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
        mov esi, dword[r12 + 4*r14 + 163972]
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
        push rax
        mov ecx, dword[cursor]
        mov eax, dword[page]
        cmp ecx, eax
        setge sil
        cmovl eax, ecx
        lea edx, [rax + 12]
        cmp ecx, edx
        setl dil
        test sil, dil
        jne cmm_LBB4_2
        lea esi, [rcx - 11]
        cmp ecx, edx
        cmovge eax, esi
        mov dword[page], eax
cmm_LBB4_2:
        call clear_canvas
        lea rcx, [cmm_L_str]
        push 20
        pop rdi
        push 14
        pop rsi
        mov edx, 11397364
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
        lea rcx, [cmm_L_str_1]
        push 24
        pop r14
        push 35
        pop r12
        mov edi, r14d
        mov esi, r12d
        mov edx, 11320525
        call draw_text
        lea rcx, [cmm_L_str_2]
        push 55
        pop r13
        mov edi, r14d
        mov esi, r13d
        mov edx, 11320525
        call draw_text
        movsxd rax, dword[srcfile]
        imul rcx, rax, 180356
        lea rax, [files]
        lea rbx, [rax + 131072]
        add rcx, rbx
        push 112
        pop r14
        mov edi, r14d
        mov esi, r12d
        mov edx, 15330802
        call draw_text
        movsxd rax, dword[dstfile]
        imul rcx, rax, 180356
        add rcx, rbx
        mov edi, r14d
        mov esi, r13d
        mov edx, 15330802
        call draw_text
        push 91
        pop rsi
        push 3
        pop rdx
        mov edi, 318
        mov ecx, 2505548
        mov r8d, 197
        call fill_box
        mov eax, dword[page]
        movsxd rbx, eax
        mov r14d, ebx
        shl r14d, 4
        add r14d, 96
        lea r15, [4*rbx]
cmm_LBB4_3:
        movsxd rcx, dword[rows]
        cmp rbx, rcx
        jge cmm_LBB4_5
        lea ecx, [rax + 12]
        movsxd rcx, ecx
        cmp rbx, rcx
        jge cmm_LBB4_5
        shl eax, 4
        mov dword[rbp - 44], r14d
        sub r14d, eax
        lea rax, [srcfilenums]
        mov r13d, dword[r15 + rax]
        lea rax, [dstfilenums]
        mov r12d, dword[r15 + rax]
        cmp r13d, -1
        je cmm_LBB4_8
        cmp r12d, -1
        je cmm_LBB4_10
        movsxd rax, dword[srcfile]
        imul rdi, rax, 180356
        lea rcx, [files]
        add rdi, rcx
        movsxd rax, dword[dstfile]
        imul rdx, rax, 180356
        add rdx, rcx
        mov esi, r13d
        mov ecx, r12d
        call equal
        test eax, eax
        jne cmm_LBB4_14
        push 14
        pop rdi
        mov esi, r14d
        mov edx, 302
        mov ecx, 3028042
        push 16
        pop r8
        call fill_box
        mov edi, 323
        mov esi, r14d
        mov edx, 302
        mov ecx, 3028042
        jmp cmm_LBB4_13
cmm_LBB4_8:
        mov edi, 323
        mov esi, r14d
        mov edx, 302
        mov ecx, 2116670
        jmp cmm_LBB4_13
cmm_LBB4_10:
        push 14
        pop rdi
        mov esi, r14d
        mov edx, 302
        mov ecx, 4862007
cmm_LBB4_13:
        push 16
        pop r8
        call fill_box
cmm_LBB4_14:
        cmp ebx, dword[cursor]
        jne cmm_LBB4_16
        push 6
        pop rdi
        mov esi, r14d
        push 4
        pop rdx
        mov ecx, 11397364
        push 16
        pop r8
        call fill_box
cmm_LBB4_16:
        mov edx, dword[srcfile]
        push 20
        pop rdi
        mov esi, r14d
        mov ecx, r13d
        call drawline
        mov edx, dword[dstfile]
        mov edi, 328
        mov esi, r14d
        mov ecx, r12d
        call drawline
        inc rbx
        mov eax, dword[page]
        mov r14d, dword[rbp - 44]
        add r14d, 16
        add r15, 4
        jmp cmm_LBB4_3
cmm_LBB4_5:
        cmp dword[prompt], 0
        je cmm_LBB4_17
        push 16
        pop rdi
        push 53
        pop r8
        mov esi, 261
        mov edx, 608
        mov ecx, 2505548
        call fill_box
        lea rcx, [cmm_L_str_3]
        push 24
        pop rbx
        mov edi, ebx
        mov esi, 267
        mov edx, 11397364
        call draw_text
        lea rcx, [input_text]
        mov edi, ebx
        mov esi, 289
        mov edx, 15330802
        jmp cmm_LBB4_18
cmm_LBB4_17:
        lea rax, [cmm_L_str_4]
        lea rcx, [cmm_L_str_5]
        cmp byte[failed], 0
        cmovne rcx, rax
        push 20
        pop rdi
        mov esi, 299
        mov edx, 11320525
cmm_LBB4_18:
        call draw_text
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present_canvas
drawline:
        cmp ecx, -1
        je cmm_LBB5_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r15d, ecx
        mov ebx, esi
        mov r14d, edi
        movsxd rax, edx
        imul rax, rax, 180356
        lea r13, [files]
        add r13, rax
        lea esi, [r15 + 1]
        lea r12, [rbp - 92]
        mov rdi, r12
        call decimal_text
        mov edi, r14d
        mov esi, ebx
        mov edx, 11320525
        mov rcx, r12
        call draw_text
        movsxd rcx, r15d
        xor eax, eax
        push 46
        pop rdx
cmm_LBB5_2:
        cmp rax, 32
        je cmm_LBB5_7
        movsxd rsi, dword[r13 + 4*rcx + 147588]
        cmp rax, rsi
        jge cmm_LBB5_7
        movsxd rsi, dword[r13 + 4*rcx + 131204]
        add rsi, r13
        movzx esi, byte[rax + rsi]
        lea edi, [rsi - 32]
        cmp dil, 95
        jb cmm_LBB5_6
        mov esi, edx
cmm_LBB5_6:
        mov byte[rbp + rax - 80], sil
        inc rax
        jmp cmm_LBB5_2
cmm_LBB5_7:
        mov byte[rbp + rax - 80], 0
        add r14d, 38
        lea rcx, [rbp - 80]
        mov edi, r14d
        mov esi, ebx
        mov edx, 15330802
        call draw_text
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB5_8:
        ret
cmm_L_str:
        db 68,105,102,102,32,84,111,111,108,0
cmm_L_str_1:
        db 76,101,102,116,32,70,51,0
cmm_L_str_2:
        db 82,105,103,104,116,32,70,52,0
cmm_L_str_3:
        db 70,105,108,101,32,112,97,116,104,46,32,69,110,116,101,114,32,111,112,101,110,115,44,32,69,115,99,32,99,97,110,99,101,108,115,46,0
cmm_L_str_4:
        db 67,97,110,110,111,116,32,111,112,101,110,32,102,105,108,101,44,32,111,114,32,101,120,99,101,101,100,115,32,49,50,56,32,75,105,66,32,47,32,52,48,57,54,32,108,105,110,101,115,46,0
cmm_L_str_5:
        db 65,114,114,111,119,115,32,47,32,80,97,103,101,32,107,101,121,115,32,115,99,114,111,108,108,46,32,70,55,32,110,101,120,116,32,47,32,70,56,32,112,114,101,118,105,111,117,115,32,100,105,102,102,101,114,101,110,99,101,46,0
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
prompt:
        rb 4
        align 4
page:
        rb 4
        align 4
typed:
        rb 4
        align 16
input_text:
        rb 128
        align 16
files:
        rb 541068
        align 4
failed:
        rb 1
        align 4
cursor:
        rb 4
        align 4
diffcount:
        rb 4
        align 4
rows:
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
