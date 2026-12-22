; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        test rdi, rdi
        je cmm_LBB0_117
        mov r14, rdi
        cmp byte[rdi], 64
        jne cmm_LBB0_117
        push 1
        pop rax
        xor r12d, r12d
        push -48
        pop rcx
        push -87
        pop rdx
cmm_LBB0_3:
        cmp rax, 12
        je cmm_LBB0_7
        movzx esi, byte[r14 + rax]
        lea r8d, [rsi - 48]
        mov rdi, rcx
        cmp r8b, 10
        jb cmm_LBB0_6
        lea r8d, [rsi - 97]
        mov rdi, rdx
        cmp r8b, 5
        ja cmm_LBB0_117
cmm_LBB0_6:
        shl r12, 4
        add r12, rdi
        add r12, rsi
        inc rax
        jmp cmm_LBB0_3
cmm_LBB0_7:
        movzx ebx, r12b
        test r12w, 3072
        setne al
        cmp ebx, 129
        setae cl
        or cl, al
        jne cmm_LBB0_117
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        movzx r8d, ax
        cmp r8d, 128
        setb cl
        cmp eax, 3407872
        setb dl
        or dl, cl
        jne cmm_LBB0_117
        mov edx, eax
        shr edx, 16
        mov ecx, 800
        cmp r8d, ecx
        cmovb ecx, r8d
        mov dword[frame_w], ecx
        lea ecx, [rdx - 24]
        cmp eax, 40960000
        mov eax, 600
        cmovb eax, ecx
        mov dword[frame_h], eax
        and qword[cmm_popup+7192], 0
        and dword[cmm_popup+7184], 0
        cmp eax, 28
        jl cmm_LBB0_117
        mov r9, r12
        shr r9, 28
        mov eax, r12d
        shr eax, 12
        movzx esi, ax
        xor eax, eax
        lea rdi, [cmm_popup]
cmm_LBB0_11:
        mov cl, byte[r14 + rax + 12]
        test cl, cl
        je cmm_LBB0_14
        cmp rax, 4095
        je cmm_LBB0_34
        mov byte[rax + rdi], cl
        inc rax
        jmp cmm_LBB0_11
cmm_LBB0_14:
        lea r14, [cmm_popup]
        mov byte[rax + r14], 0
        mov qword[rbp - 56], 0
        mov r15d, 9217
        mov dword[rbp - 64], 0
        xor r11d, r11d
        xor r10d, r10d
        mov qword[rbp - 80], rdx
        mov dword[rbp - 72], esi
cmm_LBB0_15:
        mov al, byte[r14]
        test al, al
        je cmm_LBB0_32
        mov rdi, r14
        inc r14
        xor r13d, r13d
cmm_LBB0_17:
        cmp al, 13
        ja cmm_LBB0_23
        movzx ecx, al
        bt r15d, ecx
        jb cmm_LBB0_19
cmm_LBB0_23:
        cmp al, 124
        setne al
        test r13, r13
        setne cl
        or cl, al
        jne cmm_LBB0_25
        mov byte[r14 - 1], 0
        mov r13, r14
cmm_LBB0_25:
        mov al, byte[r14]
        inc r14
        jmp cmm_LBB0_17
cmm_LBB0_19:
        dec r14
cmm_LBB0_20:
        cmp al, 13
        je cmm_LBB0_22
        movzx eax, al
        cmp eax, 10
        jne cmm_LBB0_26
cmm_LBB0_22:
        mov byte[r14], 0
        mov al, byte[r14 + 1]
        inc r14
        jmp cmm_LBB0_20
cmm_LBB0_26:
        movzx eax, byte[rdi]
        test eax, eax
        je cmm_LBB0_15
        cmp eax, 45
        jne cmm_LBB0_30
        cmp byte[rdi + 1], 0
        jne cmm_LBB0_30
        add r11d, 4
        jmp cmm_LBB0_15
cmm_LBB0_30:
        cmp r10d, 128
        je cmm_LBB0_34
        mov eax, r10d
        inc r10d
        mov dword[rbp - 92], r10d
        imul rax, rax, 24
        lea rcx, [cmm_popup]
        mov qword[rax + rcx + 4096], rdi
        mov qword[rax + rcx + 4104], r13
        mov dword[rax + rcx + 4112], r11d
        and dword[rax + rcx + 4116], 0
        add r11d, 24
        mov dword[rbp - 88], r11d
        mov dword[rbp - 44], r8d
        mov qword[rbp - 104], r9
        call cmm_length
        mov dword[rbp - 84], eax
        mov rdi, r13
        call cmm_length
        mov r11d, dword[rbp - 88]
        mov r10d, dword[rbp - 92]
        mov r9, qword[rbp - 104]
        mov esi, dword[rbp - 72]
        mov rdx, qword[rbp - 80]
        mov r8d, dword[rbp - 44]
        mov ecx, dword[rbp - 64]
        mov edi, dword[rbp - 84]
        cmp edi, ecx
        cmovg ecx, edi
        mov dword[rbp - 64], ecx
        mov rcx, qword[rbp - 56]
        cmp eax, ecx
        cmovg ecx, eax
        mov qword[rbp - 56], rcx
        jmp cmm_LBB0_15
cmm_LBB0_32:
        test r10d, r10d
        je cmm_LBB0_34
        mov rcx, qword[rbp - 56]
        lea eax, [rcx + 2]
        test ecx, ecx
        cmove eax, ecx
        add eax, dword[rbp - 64]
        lea eax, [8*rax + 30]
        mov ecx, dword[frame_w]
        cmp eax, ecx
        cmovl ecx, eax
        mov dword[cmm_popup+7176], ecx
        add r11d, 4
        mov eax, dword[frame_h]
        cmp r11d, eax
        cmovge r11d, eax
        mov dword[cmm_popup+7180], r11d
        and qword[cmm_popup+7168], 0
        push 15
        pop rdi
        mov esi, 67108864
        xor edx, edx
        xor ecx, ecx
        mov r15d, r8d
        xor r8d, r8d
        mov r14, r9
        mov r13d, r10d
        call cmm_call
        mov dword[cmm_popup+7184], r13d
        dec ebx
        cmp ebx, r13d
        mov eax, 0
        cmovae ebx, eax
        mov edi, ebx
        call cmm_menu_select
        mov r9, r14
        mov esi, dword[rbp - 72]
        mov rdx, qword[rbp - 80]
        mov r8d, r15d
cmm_LBB0_34:
        cmp dword[cmm_popup+7184], 0
        je cmm_LBB0_117
        mov ebx, dword[cmm_popup+7176]
        xor ecx, ecx
        mov eax, 0
        test r9d, r9d
        jle cmm_LBB0_38
        mov eax, r12d
        shl eax, 23
        sar eax, 31
        and eax, ebx
        sub r9d, eax
        mov eax, 0
        js cmm_LBB0_38
        mov eax, r8d
        sub eax, ebx
        cmp r9d, eax
        cmovl eax, r9d
cmm_LBB0_38:
        mov r14d, dword[cmm_popup+7180]
        test esi, esi
        je cmm_LBB0_41
        shl r12d, 22
        sar r12d, 31
        and r12d, r14d
        sub esi, r12d
        js cmm_LBB0_41
        sub edx, r14d
        cmp esi, edx
        cmovl edx, esi
        mov ecx, edx
cmm_LBB0_41:
        cmp ecx, 25
        push 24
        pop rsi
        cmovge esi, ecx
        cmp ebx, 129
        mov r15d, 128
        cmovge r15d, ebx
        lea ecx, [rax + r15]
        mov edi, r8d
        sub edi, r15d
        cmp ecx, r8d
        cmovle edi, eax
        sub eax, edi
        mov dword[cmm_popup+7168], eax
        mov dword[frame_w], r15d
        mov dword[frame_h], r14d
        mov eax, r14d
        shl eax, 16
        or eax, r15d
        movsxd rdx, eax
        shl esi, 16
        add esi, -1572864
        or esi, edi
        movsxd rcx, esi
        push 13
        pop rdi
        push 31
        pop rsi
        push 1
        pop r8
        call cmm_call
        test rax, rax
        jne cmm_LBB0_117
        cmp r14d, -23
        push -24
        pop rax
        cmovge eax, r14d
        add eax, 24
        mov ecx, r15d
        xor edx, edx
        lea rsi, [frame]
cmm_LBB0_43:
        cmp edx, eax
        je cmm_LBB0_116
        xor edi, edi
cmm_LBB0_45:
        cmp ecx, edi
        je cmm_LBB0_46
        cmp edx, 24
        jb cmm_LBB0_48
        mov r8d, dword[cmm_popup+7168]
        cmp edi, r8d
        jge cmm_LBB0_50
cmm_LBB0_48:
        xor r8d, r8d
        jmp cmm_LBB0_51
cmm_LBB0_50:
        add r8d, ebx
        cmp edi, r8d
        setl r8b
cmm_LBB0_51:
        mov byte[rsi + rdi], r8b
        inc rdi
        jmp cmm_LBB0_45
cmm_LBB0_46:
        inc edx
        add rsi, rdi
        jmp cmm_LBB0_43
cmm_LBB0_116:
        lea rdx, [frame]
        push 13
        pop rdi
        push 100
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB0_52
cmm_LBB0_117:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_52:
        lea rdx, [sc]
        push 13
        pop rbx
        push 120
        pop rsi
        push 40
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB0_53:
        cmp dword[cmm_popup+7184], 0
        je cmm_LBB0_115
        mov r15d, dword[cmm_popup+7168]
        mov r13d, dword[cmm_popup+7172]
        mov r12d, dword[cmm_popup+7176]
        mov ebx, dword[cmm_popup+7180]
        mov r8d, dword[sc+20]
        mov edi, r15d
        mov esi, r13d
        mov edx, r12d
        mov ecx, ebx
        call DrawBar
        lea eax, [r12 - 1]
        mov dword[rbp - 56], eax
        lea eax, [rbx - 1]
        mov dword[rbp - 64], eax
        mov qword[rbp - 72], rbx
        mov r8d, dword[sc+12]
        mov dword[rbp - 44], r8d
        mov eax, dword[sc+8]
        mov dword[rbp - 80], eax
        mov edi, r15d
        mov esi, r13d
        mov edx, r12d
        push 1
        pop rcx
        call DrawBar
        lea r14d, [r13 + 1]
        lea ecx, [rbx - 2]
        mov edi, r15d
        mov esi, r14d
        push 1
        pop rbx
        mov edx, ebx
        mov r8d, dword[rbp - 44]
        call DrawBar
        lea edi, [r12 + r15]
        dec edi
        mov esi, r14d
        mov edx, ebx
        mov ecx, dword[rbp - 64]
        mov r14d, dword[rbp - 80]
        mov r8d, r14d
        call DrawBar
        mov rbx, qword[rbp - 72]
        lea esi, [rbx + r13]
        dec esi
        mov edi, r15d
        mov edx, dword[rbp - 56]
        push 1
        pop rcx
        mov r8d, r14d
        call DrawBar
        lea eax, [r13 + 2]
        mov qword[rbp - 64], rax
        mov eax, r13d
        add eax, 6
        mov dword[rbp - 44], eax
        lea eax, [rbx + r13]
        add eax, -2
        mov dword[rbp - 72], eax
        lea eax, [r15 + 4]
        mov dword[rbp - 104], eax
        lea eax, [r12 - 8]
        mov dword[rbp - 92], eax
        lea eax, [r15 + 2]
        mov dword[rbp - 112], eax
        mov eax, r12d
        add eax, -4
        mov dword[rbp - 108], eax
        mov eax, r15d
        add eax, 13
        mov dword[rbp - 88], eax
        lea eax, [r15 + r12]
        add eax, -13
        mov dword[rbp - 84], eax
        xor edx, edx
        lea r14, [cmm_popup+4112]
        xor eax, eax
cmm_LBB0_55:
        movsxd rcx, dword[cmm_popup+7184]
        cmp rdx, rcx
        jge cmm_LBB0_66
        mov rbx, qword[r14 - 16]
        mov rcx, qword[r14 - 8]
        mov qword[rbp - 80], rcx
        mov r13d, dword[r14]
        mov rcx, qword[rbp - 64]
        lea r15d, [rcx + r13]
        sub r15d, dword[cmm_popup+7192]
        cmp r13d, eax
        mov qword[rbp - 56], rdx
        jle cmm_LBB0_60
        cmp r15d, dword[rbp - 44]
        jl cmm_LBB0_60
        cmp r15d, dword[rbp - 72]
        jge cmm_LBB0_60
        lea esi, [r15 - 2]
        mov r8d, dword[sc+8]
        mov edi, dword[rbp - 104]
        mov edx, dword[rbp - 92]
        push 1
        pop rcx
        call DrawBar
        mov rdx, qword[rbp - 56]
cmm_LBB0_60:
        cmp r15d, dword[rbp - 64]
        setl al
        lea ecx, [r15 + 24]
        cmp ecx, dword[rbp - 72]
        setg cl
        or cl, al
        jne cmm_LBB0_65
        mov r12d, dword[cmm_popup+7188]
        cmp rdx, r12
        jne cmm_LBB0_63
        mov r8d, dword[sc+24]
        mov edi, dword[rbp - 112]
        mov esi, r15d
        mov edx, dword[rbp - 108]
        push 24
        pop rcx
        call DrawBar
        mov rdx, qword[rbp - 56]
cmm_LBB0_63:
        xor eax, eax
        cmp rdx, r12
        setne al
        add r15d, 4
        lea rcx, [sc]
        mov edx, dword[rcx + 4*rax + 28]
        mov edi, dword[rbp - 88]
        mov esi, r15d
        mov rcx, rbx
        call WriteText
        mov rdx, qword[rbp - 56]
        cmp qword[rbp - 80], 0
        je cmm_LBB0_65
        xor ebx, ebx
        cmp rdx, r12
        setne bl
        mov r12, qword[rbp - 80]
        mov rdi, r12
        call cmm_length
        shl eax, 3
        mov edi, dword[rbp - 84]
        sub edi, eax
        lea rax, [sc]
        mov edx, dword[rax + 8*rbx + 28]
        mov esi, r15d
        mov rcx, r12
        call WriteText
        mov rdx, qword[rbp - 56]
cmm_LBB0_65:
        add r13d, 24
        inc rdx
        add r14, 24
        mov eax, r13d
        jmp cmm_LBB0_55
cmm_LBB0_66:
        call cmm_present
        mov esi, 100665375
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r14, rax
        mov rax, -9223372036854775792
        test r14, rax
        jne cmm_LBB0_117
        test r14d, 100663311
        je cmm_LBB0_53
        bt r14d, 25
        jb cmm_LBB0_69
        mov r13d, dword[cmm_popup+7184]
        test r14d, 67108870
        je cmm_LBB0_91
        push 3
        pop rdi
        call cmm_read_input
        mov rbx, rax
        shr rbx, 32
        test bx, 1792
        sete cl
        bt r14d, 26
        setae dl
        test dl, cl
        jne cmm_LBB0_53
        mov ecx, eax
        cwde
        sub eax, dword[cmm_popup+7168]
        sar ecx, 16
        sub ecx, dword[cmm_popup+7172]
        test bx, 1792
        je cmm_LBB0_74
        mov edx, ebx
        shr edx, 8
        cmp eax, 2
        setge sil
        test dl, sil
        je cmm_LBB0_114
        jmp cmm_LBB0_75
cmm_LBB0_69:
        and dword[cmm_popup+7196], 0
cmm_LBB0_114:
        and dword[cmm_popup+7184], 0
        jmp cmm_LBB0_53
cmm_LBB0_91:
        mov ebx, dword[cmm_popup+7188]
        test r14b, 8
        jne cmm_LBB0_92
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        je cmm_LBB0_94
        cmp dl, 1
        je cmm_LBB0_114
        cmp ecx, 80
        je cmm_LBB0_100
        cmp ecx, 71
        je cmm_LBB0_109
        cmp ecx, 72
        je cmm_LBB0_111
        cmp ecx, 79
        je cmm_LBB0_110
        cmp ecx, 28
        jne cmm_LBB0_53
        jmp cmm_LBB0_108
cmm_LBB0_92:
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        add ebx, r13d
        cdq
        idiv r13d
        add ebx, edx
cmm_LBB0_101:
        mov eax, ebx
cmm_LBB0_112:
        cdq
        idiv r13d
        mov edi, edx
        call cmm_menu_select
        jmp cmm_LBB0_53
cmm_LBB0_74:
        cmp eax, 2
        jl cmm_LBB0_53
cmm_LBB0_75:
        mov edx, dword[cmm_popup+7176]
        add edx, -2
        cmp eax, edx
        setl al
        cmp ecx, 2
        setge dl
        and dl, al
        cmp dl, 1
        jne cmm_LBB0_113
        mov eax, dword[cmm_popup+7180]
        lea edx, [rax - 2]
        cmp ecx, edx
        jge cmm_LBB0_113
        add ecx, -2
        mov edx, dword[cmm_popup+7192]
        add eax, -4
        test r13d, r13d
        mov esi, 0
        cmovle r13d, esi
        lea rsi, [cmm_popup+4112]
        xor edi, edi
cmm_LBB0_78:
        cmp r13, rdi
        je cmm_LBB0_79
        mov r8d, dword[rsi]
        sub r8d, edx
        js cmm_LBB0_90
        lea r9d, [r8 + 24]
        cmp r9d, eax
        jg cmm_LBB0_90
        cmp ecx, r8d
        jl cmm_LBB0_90
        cmp ecx, r9d
        jl cmm_LBB0_84
cmm_LBB0_90:
        inc rdi
        add rsi, 24
        jmp cmm_LBB0_78
cmm_LBB0_113:
        test bx, 1792
        je cmm_LBB0_53
        jmp cmm_LBB0_114
cmm_LBB0_94:
        cmp dl, 1
        je cmm_LBB0_114
        cmp ecx, 28
        je cmm_LBB0_108
        cmp ecx, 71
        je cmm_LBB0_109
        cmp ecx, 72
        je cmm_LBB0_111
        cmp ecx, 79
        je cmm_LBB0_110
        cmp ecx, 80
        jne cmm_LBB0_53
cmm_LBB0_100:
        inc ebx
        jmp cmm_LBB0_101
cmm_LBB0_109:
        xor edi, edi
        call cmm_menu_select
        jmp cmm_LBB0_53
cmm_LBB0_110:
        dec r13d
        mov edi, r13d
        call cmm_menu_select
        jmp cmm_LBB0_53
cmm_LBB0_111:
        lea eax, [rbx + r13]
        dec eax
        jmp cmm_LBB0_112
cmm_LBB0_108:
        inc ebx
        mov dword[cmm_popup+7196], ebx
        jmp cmm_LBB0_114
cmm_LBB0_84:
        test bx, 1792
        je cmm_LBB0_85
        inc edi
        mov dword[cmm_popup+7196], edi
cmm_LBB0_79:
        xor eax, eax
cmm_LBB0_86:
        mov ecx, dword[cmm_popup+7196]
        test bx, 1792
        je cmm_LBB0_53
        test al, al
        jne cmm_LBB0_53
        test ecx, ecx
        je cmm_LBB0_53
        jmp cmm_LBB0_114
cmm_LBB0_85:
        call cmm_menu_select
        mov al, 1
        jmp cmm_LBB0_86
cmm_LBB0_115:
        movsxd rsi, dword[cmm_popup+7196]
        and dword[cmm_popup+7196], 0
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp cmm_call
cmm_length:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB1_1
        push -1
        pop rax
cmm_LBB1_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB1_3
        jmp cmm_LBB1_4
cmm_LBB1_1:
        xor eax, eax
cmm_LBB1_4:
        pop rbp
        ret
cmm_menu_select:
        push rbp
        mov rbp, rsp
        mov dword[cmm_popup+7188], edi
        lea rax, [cmm_popup]
        movsxd rcx, edi
        imul rcx, rcx, 24
        mov eax, dword[rcx + rax + 4112]
        mov ecx, dword[cmm_popup+7192]
        cmp eax, ecx
        jge cmm_LBB2_2
        mov dword[cmm_popup+7192], eax
        mov ecx, eax
cmm_LBB2_2:
        lea esi, [rax + 24]
        mov edx, dword[cmm_popup+7180]
        add ecx, edx
        add ecx, -4
        cmp esi, ecx
        jle cmm_LBB2_4
        sub eax, edx
        add eax, 28
        mov dword[cmm_popup+7192], eax
cmm_LBB2_4:
        pop rbp
        ret
DrawBar:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB3_8
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rax, edi
        mov edx, edx
        add rdx, rax
        movsxd rdi, esi
        mov ecx, ecx
        add rcx, rdi
        xor esi, esi
        test eax, eax
        cmovle eax, esi
        test edi, edi
        cmovg esi, edi
        mov edi, dword[frame_w]
        movsxd r9, dword[frame_h]
        cmp rcx, r9
        cmovge rcx, r9
        movsxd r9, edi
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, esi
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB3_2:
        cmp rsi, rcx
        jge cmm_LBB3_7
        mov r11, rax
cmm_LBB3_4:
        cmp r11, rdx
        jge cmm_LBB3_5
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB3_4
cmm_LBB3_5:
        inc rsi
        add rdi, r9
        jmp cmm_LBB3_2
cmm_LBB3_7:
        pop rbx
        pop rbp
cmm_LBB3_8:
        ret
WriteText:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 52], edx
        test rcx, rcx
        setne r8b
        mov qword[rbp - 64], rsi
        cmp esi, dword[frame_h]
        setl dl
        mov eax, dword[frame_w]
        cmp edi, eax
        setl sil
        and sil, dl
        and sil, r8b
        cmp sil, 1
        jne cmm_LBB4_12
        mov r12d, edi
        push 1
        pop r13
cmm_LBB4_2:
        movzx edx, byte[rcx]
        mov qword[rbp - 48], rdx
        test rdx, rdx
        je cmm_LBB4_12
        cmp r12d, eax
        jge cmm_LBB4_12
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 48], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB4_5:
        cmp rdx, 16
        je cmm_LBB4_13
        mov rax, qword[rbp - 48]
        add rax, rdx
        lea rcx, [cmm_font8]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 80], rdx
        lea ebx, [rax + rdx]
        xor r14d, r14d
cmm_LBB4_7:
        cmp r14d, 8
        je cmm_LBB4_8
        bt r15d, r14d
        jae cmm_LBB4_11
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 52]
        call DrawBar
cmm_LBB4_11:
        inc r14d
        jmp cmm_LBB4_7
cmm_LBB4_8:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 72]
        jmp cmm_LBB4_5
cmm_LBB4_13:
        inc rcx
        add r12d, 8
        mov eax, dword[frame_w]
        jmp cmm_LBB4_2
cmm_LBB4_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
cmm_popup:
        rb 7200
        align 4
sc:
        rb 40
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
