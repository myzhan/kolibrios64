; Generated native x86-64 assembly.
strWidth:
        push rbp
        mov rbp, rsp
        mov eax, esi
        shr eax, 1
        imul eax, edi
        pop rbp
        ret
charsFit:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp esi, 2
        jb rw_LBB1_2
        shr esi, 1
        mov eax, edi
        xor edx, edx
        div esi
rw_LBB1_2:
        pop rbp
        ret
countUTF8Z:
        xor eax, eax
        test rdi, rdi
        je rw_LBB2_30
        cmp esi, -1
        jl rw_LBB2_30
        push rbp
        mov rbp, rsp
        push rbx
        xor ecx, ecx
        push 1
        pop rdx
        push 3
        pop r8
        xor eax, eax
rw_LBB2_3:
        test esi, esi
        je rw_LBB2_29
        movzx r10d, byte[rdi]
        test r10d, r10d
        je rw_LBB2_29
        xor r9d, r9d
        test esi, esi
        setg r9b
        sub esi, r9d
        inc rdi
        test r10b, r10b
        jns rw_LBB2_6
        lea r9d, [r10 + 11]
        cmp r9b, -51
        jb rw_LBB2_3
        cmp r10b, -16
        mov r11d, r8d
        sbb r11d, 0
        cmp r10b, -32
        cmovb r11d, edx
        test esi, esi
        js rw_LBB2_11
        cmp esi, r11d
        jb rw_LBB2_29
rw_LBB2_11:
        xor r9d, r9d
rw_LBB2_12:
        cmp r11, r9
        je rw_LBB2_17
        mov bl, byte[rdi + r9]
        and bl, -64
        cmp bl, -128
        jne rw_LBB2_15
        inc r9
        jmp rw_LBB2_12
rw_LBB2_6:
        mov r10d, edx
        jmp rw_LBB2_7
rw_LBB2_17:
        mov r9d, r11d
        jmp rw_LBB2_18
rw_LBB2_15:
        cmp r11d, r9d
        jne rw_LBB2_16
rw_LBB2_18:
        cmp r10d, 244
        je rw_LBB2_26
        cmp r10d, 237
        je rw_LBB2_24
        cmp r10d, 240
        je rw_LBB2_25
        cmp r10d, 224
        jne rw_LBB2_22
        xor r10d, r10d
        cmp byte[rdi], -96
        jae rw_LBB2_27
        jmp rw_LBB2_28
rw_LBB2_16:
        xor r10d, r10d
        jmp rw_LBB2_28
rw_LBB2_24:
        xor r10d, r10d
        cmp byte[rdi], -97
        jbe rw_LBB2_27
        jmp rw_LBB2_28
rw_LBB2_25:
        xor r10d, r10d
        cmp byte[rdi], -112
        jae rw_LBB2_27
        jmp rw_LBB2_28
rw_LBB2_26:
        cmp byte[rdi], -112
        setae r10b
        jmp rw_LBB2_27
rw_LBB2_22:
        xor r10d, r10d
rw_LBB2_27:
        xor r10b, 1
rw_LBB2_28:
        movzx r10d, r10b
        mov r11d, r9d
        add rdi, r11
        test esi, esi
        cmovle r9d, ecx
        sub esi, r9d
rw_LBB2_7:
        add eax, r10d
        jmp rw_LBB2_3
rw_LBB2_29:
        pop rbx
        pop rbp
rw_LBB2_30:
        ret
drawText:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        mov dword[rbp - 60], r9d
        mov r14, rcx
        mov r11d, edx
        mov edx, dword[rbp + 16]
        mov eax, 255
        mov r13d, edx
        shr r13d, 16
        and r13d, eax
        lea ecx, [r13 - 4]
        xor r12d, r12d
        cmp ecx, -3
        jb rw_LBB3_13
        cmp r8d, 2048
        ja rw_LBB3_13
        test r8d, r8d
        je rw_LBB3_13
        test rdi, rdi
        je rw_LBB3_13
        test r14, r14
        je rw_LBB3_13
        mov qword[rbp - 48], r8
        mov ecx, edx
        mov edx, 0
        and ecx, eax
        mov qword[rbp - 112], rcx
        je rw_LBB3_68
        mov ecx, dword[rdi + 4]
        cmp ecx, r11d
        jbe rw_LBB3_7
        mov qword[rbp - 80], rdi
        mov edi, dword[rdi]
        or ecx, edi
        js rw_LBB3_7
        mov r10d, dword[rbp + 16]
        mov r9d, r10d
        shr r9d, 8
        and r9d, eax
        mov rax, qword[rbp - 112]
        mov ebx, eax
        shr ebx, 1
        test r9d, r9d
        cmove r9d, ebx
        bt r10d, 30
        jae rw_LBB3_11
        movzx eax, si
        shr esi, 16
        cmp eax, esi
        mov ecx, esi
        cmovb ecx, eax
        cmova esi, eax
        cmp esi, edi
        cmovb edi, esi
        mov esi, ecx
rw_LBB3_11:
        mov rax, qword[rbp - 48]
        mov ecx, edi
        sub ecx, esi
        jbe rw_LBB3_7
        mov dword[rbp - 52], r11d
        lea r8d, [rax + 1]
        xor r12d, r12d
        mov eax, ecx
        xor edx, edx
        div r8d
        cmp r9d, eax
        cmovb eax, r9d
        cmp eax, 21
        push 21
        pop rdx
        cmovb edx, eax
        test eax, eax
        je rw_LBB3_13
        mov eax, edx
        imul eax, r8d
        bt r10d, 29
        jb rw_LBB3_15
        sub edi, eax
        bt r10d, 28
        cmovae edi, esi
        mov ecx, edi
        jmp rw_LBB3_17
rw_LBB3_7:
        xor r12d, r12d
rw_LBB3_13:
        xor edx, edx
rw_LBB3_68:
        mov rax, r12
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rw_LBB3_15:
        sub ecx, eax
        shr ecx, 1
        add ecx, esi
rw_LBB3_17:
        mov r12d, edx
        mov ecx, ecx
        cmp dword[rbp - 60], 16777216
        jae rw_LBB3_19
        mov rdx, rcx
        jmp rw_LBB3_68
rw_LBB3_19:
        mov dword[rbp - 56], ebx
        mov qword[rbp - 152], rcx
        mov qword[rbp - 192], r12
        mov qword[rbp - 96], rdx
        lea r15d, [rdx + 2*rdx]
        add r15d, 7
        mov ecx, r15d
        shr ecx, 3
        and r15d, 248
        imul r15d, r8d
        mov qword[rbp - 120], rcx
        mov ebx, ecx
        shl ebx, 4
        mov edx, r15d
        imul edx, ebx
        mov eax, eax
        mov qword[rbp - 264], rax
        lea rcx, [rax + 2*rax]
        mov qword[rbp - 144], rcx
        lea eax, [rcx + r15]
        mov qword[rbp - 104], rdx
        lea edx, [rax + 4*rdx]
        add edx, 10
        xor r12d, r12d
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edx, 0
        test rax, rax
        jle rw_LBB3_68
        mov qword[rbp - 168], r15
        mov dword[rax], r15d
        mov dword[rbp - 84], ebx
        mov dword[rax + 4], ebx
        shl r13d, 28
        mov rbx, qword[rbp - 120]
        lea r12d, [rbx - 1]
        mov ecx, r12d
        shl ecx, 24
        or ecx, r13d
        or ecx, 150994943
        mov qword[rbp - 136], rax
        mov rdi, rax
        mov rsi, r14
        mov rdx, qword[rbp - 48]
        call render_glyphs
        mov rdi, qword[rbp - 80]
        mov qword[rbp - 184], rax
        test rax, rax
        js rw_LBB3_67
        mov rax, qword[rbp - 96]
        lea ecx, [rax + 7]
        shr ecx, 3
        mov rax, qword[rbp - 112]
        add eax, 15
        shr eax, 4
        mov esi, dword[rbp + 16]
        bt esi, 24
        mov edx, ecx
        cmovae edx, eax
        cmp edx, ebx
        mov ebx, esi
        cmovb r12d, eax
        mov r13, qword[rbp - 136]
        add r13, 8
        bt esi, 24
        cmovb r12d, ecx
        mov r14, qword[rbp - 168]
        mov ecx, r14d
        mov qword[rbp - 72], rcx
        mov r15d, dword[rbp - 84]
        mov ecx, r15d
        jb rw_LBB3_22
        xor edx, edx
rw_LBB3_33:
        cmp rdx, qword[rbp - 72]
        je rw_LBB3_42
        lea rsi, [4*rdx]
        add rsi, r13
        mov rdi, rcx
        xor r8d, r8d
        mov r9d, r12d
rw_LBB3_35:
        sub rdi, 1
        jb rw_LBB3_36
        mov r11, r8
        imul r11, qword[rbp - 72]
        cmp dword[rsi + 4*r11], 0
        mov r10d, r12d
        je rw_LBB3_41
        test r9d, r9d
        je rw_LBB3_39
        and dword[rsi + 4*r11], 0
        dec r9d
        mov r10d, r9d
        jmp rw_LBB3_41
rw_LBB3_39:
        xor r10d, r10d
rw_LBB3_41:
        inc r8
        mov r9d, r10d
        jmp rw_LBB3_35
rw_LBB3_36:
        inc rdx
        mov rdi, qword[rbp - 80]
        jmp rw_LBB3_33
rw_LBB3_22:
        xor edx, edx
rw_LBB3_23:
        cmp rdx, rcx
        je rw_LBB3_42
        mov rsi, rdx
        mov r8, qword[rbp - 72]
        imul rsi, r8
        lea rsi, [4*rsi]
        add rsi, r13
        xor edi, edi
        xor r9d, r9d
rw_LBB3_25:
        sub r8, 1
        jb rw_LBB3_26
        cmp dword[rsi + 4*rdi], 0
        mov r10d, r12d
        jne rw_LBB3_31
        test r9d, r9d
        je rw_LBB3_29
        or dword[rsi + 4*rdi], -1
        dec r9d
        mov r10d, r9d
        jmp rw_LBB3_31
rw_LBB3_29:
        xor r10d, r10d
rw_LBB3_31:
        inc rdi
        mov r9d, r10d
        jmp rw_LBB3_25
rw_LBB3_26:
        inc rdx
        mov rdi, qword[rbp - 80]
        jmp rw_LBB3_23
rw_LBB3_42:
        bt ebx, 25
        mov esi, dword[rbp - 52]
        jb rw_LBB3_43
rw_LBB3_51:
        mov ecx, dword[rbp - 104]
        mov qword[rbp - 240], r13
        lea rdx, [4*rcx]
        add rdx, r13
        mov rcx, qword[rbp - 72]
        lea r8, [rdx + rcx]
        mov qword[rbp - 104], r8
        xor r8d, r8d
        test ebx, ebx
        sets r8b
        add r8, 3
        mov qword[rbp - 176], r8
        lea r8, [rdi + 8]
        mov qword[rbp - 232], r8
        mov r8d, esi
        mov qword[rbp - 224], r8
        lea r8d, [4*r14]
        mov dword[rbp - 124], r8d
        movsxd r8, dword[rbp - 144]
        mov qword[rbp - 216], r8
        mov qword[rbp - 120], rdx
        add rcx, rdx
        add rcx, 3
        mov qword[rbp - 256], rcx
        mov rcx, qword[rbp - 96]
        imul ecx, dword[rbp - 48]
        mov qword[rbp - 96], rcx
        mov ebx, dword[rbp - 60]
        shr ebx, 24
        mov ecx, dword[rbp - 56]
        mov qword[rbp - 200], rcx
        mov eax, eax
        mov qword[rbp - 208], rax
        mov eax, dword[rbp - 112]
        mov qword[rbp - 160], rax
        mov r12d, 255
        xor r8d, r8d
rw_LBB3_52:
        cmp r8, qword[rbp - 160]
        je rw_LBB3_67
        mov eax, dword[rdi + 4]
        sub eax, esi
        cmp r8, rax
        jae rw_LBB3_67
        mov rax, qword[rbp - 224]
        mov qword[rbp - 48], r8
        add rax, r8
        mov ecx, dword[rdi]
        imul rcx, rax
        add rcx, qword[rbp - 152]
        mov qword[rbp - 248], rcx
        mov r15, qword[rbp - 72]
        mov r14, qword[rbp - 240]
        xor r13d, r13d
rw_LBB3_55:
        sub r15, 1
        jb rw_LBB3_56
        mov rdi, r14
        mov esi, dword[rbp - 124]
        mov edx, dword[rbp - 84]
        mov rcx, qword[rbp - 112]
        mov r8, qword[rbp - 48]
        call coverage
        mov rcx, qword[rbp - 120]
        mov byte[rcx + r13], al
        inc r13
        add r14, 4
        jmp rw_LBB3_55
rw_LBB3_56:
        xor r14d, r14d
        mov r15, qword[rbp - 144]
        mov r13w, 255
rw_LBB3_57:
        cmp r15, r14
        je rw_LBB3_58
        mov rdi, qword[rbp - 120]
        push 1
        pop rsi
        mov rdx, qword[rbp - 168]
        mov ecx, r15d
        mov r8d, r14d
        call coverage
        mov rcx, qword[rbp - 104]
        mov byte[rcx + r14 + 1], al
        inc r14
        jmp rw_LBB3_57
rw_LBB3_58:
        mov edx, dword[rbp + 16]
        mov ecx, edx
        shr ecx, 26
        mov rax, qword[rbp - 208]
        mov r8, qword[rbp - 48]
        add rax, r8
        cmp rax, qword[rbp - 160]
        setae r10b
        and r10b, cl
        bt edx, 27
        mov rdx, qword[rbp - 104]
        mov cl, byte[rdx + 1]
        mov byte[rdx], cl
        mov cl, byte[rdx + r15]
        mov rdi, qword[rbp - 216]
        mov byte[rdx + rdi + 1], cl
        jae rw_LBB3_61
        test r10b, r10b
        jne rw_LBB3_61
        mov rdx, qword[rbp - 200]
        cmp r8, rdx
        setbe cl
        cmp rax, rdx
        seta r10b
        and r10b, cl
rw_LBB3_61:
        mov rsi, qword[rbp - 248]
        imul rsi, qword[rbp - 176]
        add rsi, qword[rbp - 232]
        xor edi, edi
        mov byte[rbp - 56], r10b
rw_LBB3_62:
        cmp rdi, qword[rbp - 264]
        je rw_LBB3_71
        lea r8, [rdi + 2*rdi]
        add r8, qword[rbp - 256]
        cmp rdi, qword[rbp - 96]
        setb r9b
        and r9b, r10b
        xor ecx, ecx
        mov r10, rsi
        xor r11d, r11d
rw_LBB3_64:
        cmp rcx, 24
        je rw_LBB3_65
        mov rax, r8
        sub rax, r11
        movzx edx, byte[rax - 1]
        movzx r14d, byte[rax]
        imul r14d, r14d, 6
        movzx eax, byte[rax + 1]
        add eax, edx
        lea eax, [rax + 4*rax]
        add eax, r14d
        shr eax, 4
        test r9b, r9b
        cmovne eax, r12d
        imul eax, ebx
        add eax, 127
        xor edx, edx
        div r13w
        mov edx, dword[rbp - 60]
        shr edx, cl
        movzx eax, ax
        and edx, r12d
        imul edx, eax
        movzx r14d, byte[r10]
        mov r15d, 255
        sub r15d, eax
        imul r15d, r14d
        lea eax, [rdx + r15]
        add eax, 127
        xor edx, edx
        div r12d
        mov byte[r10], al
        inc r11
        inc r10
        add rcx, 8
        jmp rw_LBB3_64
rw_LBB3_65:
        inc rdi
        add rsi, qword[rbp - 176]
        mov r8, qword[rbp - 48]
        mov r10b, byte[rbp - 56]
        jmp rw_LBB3_62
rw_LBB3_71:
        inc r8
        mov esi, dword[rbp - 52]
        mov rdi, qword[rbp - 80]
        jmp rw_LBB3_52
rw_LBB3_67:
        xor ebx, ebx
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, qword[rbp - 136]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp qword[rbp - 184], 0
        mov r12, qword[rbp - 192]
        cmovs r12, rbx
        mov rdx, qword[rbp - 152]
        cmovs rdx, rbx
        jmp rw_LBB3_68
rw_LBB3_43:
        xor edx, edx
rw_LBB3_44:
        cmp rdx, rcx
        je rw_LBB3_51
        mov esi, edx
        not esi
        add esi, r15d
        shr esi, 2
        mov rdi, rdx
        mov r8, qword[rbp - 72]
        imul rdi, r8
        lea rdi, [4*rdi]
        add rdi, r13
rw_LBB3_46:
        sub r8, 1
        jb rw_LBB3_47
        xor r9d, r9d
        mov r10d, r8d
        sub r10d, esi
        jb rw_LBB3_50
        mov r9d, dword[rdi + 4*r10]
rw_LBB3_50:
        mov r10d, r8d
        mov dword[rdi + 4*r10], r9d
        jmp rw_LBB3_46
rw_LBB3_47:
        inc rdx
        mov esi, dword[rbp - 52]
        mov rdi, qword[rbp - 80]
        jmp rw_LBB3_44
coverage:
        push rbp
        mov rbp, rsp
        push rbx
        mov r10d, edx
        mov r9d, r8d
        mov r11d, edx
        imul r9, r11
        add r11, r9
        mov ecx, ecx
        xor r8d, r8d
rw_LBB4_1:
        cmp r9, r11
        jae rw_LBB4_3
        mov rax, r9
        xor edx, edx
        div rcx
        mov edx, eax
        inc rdx
        imul rdx, rcx
        cmp rdx, r11
        cmovae rdx, r11
        mov ebx, edx
        sub ebx, r9d
        imul eax, esi
        movzx eax, byte[rdi + rax]
        imul eax, ebx
        add r8d, eax
        mov r9, rdx
        jmp rw_LBB4_1
rw_LBB4_3:
        mov eax, r8d
        xor edx, edx
        div r10d
        pop rbx
        pop rbp
        ret
virtual at image_end

assert $ - image_end <= 0
end virtual
