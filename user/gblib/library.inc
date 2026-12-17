; Generated native x86-64 assembly.
gb_pixel_set:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14d, edx
        mov r12d, esi
        mov r15, rdi
        call valid
        test eax, eax
        je gb_LBB0_1
        movsxd rsi, r12d
        movsxd rdx, r14d
        mov rdi, r15
        mov ecx, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp plot
gb_LBB0_1:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
valid:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test rdi, rdi
        je gb_LBB1_4
        cmp qword[rdi + 8], 0
        je gb_LBB1_4
        cmp dword[rdi], 0
        jle gb_LBB1_4
        xor eax, eax
        cmp dword[rdi + 4], 0
        setg al
gb_LBB1_4:
        pop rbp
        ret
plot:
        test rsi, rsi
        js gb_LBB2_4
        movsxd rax, dword[rdi]
        cmp rsi, rax
        setge r8b
        test rdx, rdx
        sets r9b
        or r9b, r8b
        jne gb_LBB2_4
        movsxd r8, dword[rdi + 4]
        cmp rdx, r8
        jge gb_LBB2_4
        push rbp
        mov rbp, rsp
        mov rdi, qword[rdi + 8]
        imul rdx, rax
        add rdx, rsi
        lea rax, [rdx + 2*rdx]
        mov byte[rdi + rax], cl
        mov byte[rdi + rax + 1], ch
        shr ecx, 16
        mov byte[rdi + rax + 2], cl
        pop rbp
gb_LBB2_4:
        ret
gb_pixel_get:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r15d, edx
        mov r12d, esi
        mov r14, rdi
        call valid
        mov ecx, eax
        xor eax, eax
        test r12d, r12d
        js gb_LBB3_6
        test rbx, rbx
        je gb_LBB3_6
        test ecx, ecx
        je gb_LBB3_6
        mov ecx, dword[r14]
        cmp r12d, ecx
        setge dl
        test r15d, r15d
        sets sil
        or sil, dl
        jne gb_LBB3_6
        cmp r15d, dword[r14 + 4]
        jge gb_LBB3_6
        mov eax, r12d
        mov edx, r15d
        mov rsi, qword[r14 + 8]
        imul rcx, rdx
        add rcx, rax
        lea rax, [rcx + 2*rcx]
        movzx ecx, word[rsi + rax + 1]
        shl ecx, 8
        movzx eax, byte[rsi + rax]
        or eax, ecx
        mov dword[rbx], eax
        push 1
        pop rax
gb_LBB3_6:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
gb_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 44], r9d
        mov ebx, r8d
        mov r14d, ecx
        mov r15d, edx
        mov r13d, esi
        mov qword[rbp - 56], rdi
        call valid
        test eax, eax
        je gb_LBB4_11
        movsxd rsi, r13d
        mov eax, r14d
        sub eax, esi
        mov edx, esi
        sub edx, r14d
        cmovl edx, eax
        movsxd rcx, r15d
        mov eax, ebx
        sub eax, ecx
        mov edi, ecx
        sub edi, ebx
        cmovl edi, eax
        cmp rdx, rdi
        mov r10, rdi
        cmovg r10, rdx
        test r10, r10
        je gb_LBB4_12
        movsxd r8, r14d
        sub r8, rsi
        movsxd r9, ebx
        sub r9, rcx
        sar r8, 63
        or r8, 1
        sar r9, 63
        or r9, 1
        xor eax, eax
        mov qword[rbp - 104], rdx
        mov qword[rbp - 96], rdi
        cmp rdx, rdi
        setl al
        mov rdx, rsi
        cmovl rdx, rcx
        mov qword[rbp - 88], r8
        mov edi, r8d
        mov qword[rbp - 80], r9
        cmovl edi, r9d
        mov r8, qword[rbp - 56]
        movsxd rax, dword[r8 + 4*rax]
        mov r8, rdx
        sub r8, rax
        mov r9, rdx
        not r9
        add r9, rax
        mov rax, rdx
        neg rax
        inc r8
        test edi, edi
        cmovg r8, rax
        cmovle r9, rdx
        xor r11d, r11d
        test r8, r8
        cmovg r11, r8
        cmp r10, r9
        mov qword[rbp - 72], r10
        cmovl r9, r10
        mov qword[rbp - 112], r9
        cmp r11, r9
        jle gb_LBB4_3
gb_LBB4_11:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gb_LBB4_12:
        mov rdi, qword[rbp - 56]
        mov rdx, rcx
        mov ecx, dword[rbp - 44]
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp plot
gb_LBB4_3:
        lea rdi, [r11 + 1]
        mov r8, rdi
        imul r8, qword[rbp - 104]
        dec r8
        xor r12d, r12d
        cmp r14d, r13d
        mov rax, r8
        cmove rax, r12
        imul rdi, qword[rbp - 96]
        dec rdi
        mov dword[rbp - 60], r15d
        cmp ebx, r15d
        mov r9, rdi
        cmove r9, r12
        xor edx, edx
        mov r10d, r14d
        mov r14, qword[rbp - 72]
        div r14
        mov r15, rax
        mov rax, r9
        xor edx, edx
        div r14
        mov edx, r13d
        mov r13, rax
        cmp r10d, edx
        je gb_LBB4_5
        mov rax, r8
        xor edx, edx
        div r14
        mov r12, rdx
        inc r12
gb_LBB4_5:
        imul r15, qword[rbp - 88]
        imul r13, qword[rbp - 80]
        cmp ebx, dword[rbp - 60]
        jne gb_LBB4_7
        xor ebx, ebx
        jmp gb_LBB4_8
gb_LBB4_7:
        mov rax, rdi
        xor edx, edx
        div r14
        mov rbx, rdx
        inc rbx
gb_LBB4_8:
        add r15, rsi
        add r13, rcx
gb_LBB4_9:
        cmp r11, qword[rbp - 112]
        jg gb_LBB4_11
        mov rdi, qword[rbp - 56]
        mov rsi, r15
        mov rdx, r13
        mov ecx, dword[rbp - 44]
        mov r14, r11
        call plot
        mov r11, r14
        add r12, qword[rbp - 104]
        add rbx, qword[rbp - 96]
        mov rdx, qword[rbp - 72]
        cmp r12, rdx
        mov eax, 0
        cmovg rax, qword[rbp - 88]
        mov ecx, 0
        cmovg rcx, rdx
        add r15, rax
        sub r12, rcx
        cmp rbx, rdx
        mov eax, 0
        cmovg rax, qword[rbp - 80]
        mov ecx, 0
        cmovg rcx, rdx
        add r13, rax
        sub rbx, rcx
        inc r11
        jmp gb_LBB4_9
gb_bar:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r9d
        mov r15d, r8d
        mov r13d, ecx
        mov dword[rbp - 44], edx
        mov r12d, esi
        mov r14, rdi
        call valid
        test r15d, r15d
        jle gb_LBB5_10
        test r13d, r13d
        jle gb_LBB5_10
        test eax, eax
        je gb_LBB5_10
        movsxd rdx, r12d
        xor eax, eax
        test rdx, rdx
        cmovg rax, rdx
        movsxd rsi, dword[r14]
        mov ecx, r13d
        add rcx, rdx
        cmp rsi, rcx
        cmovl rcx, rsi
        movsxd rdi, dword[rbp - 44]
        movsxd rsi, dword[r14 + 4]
        mov edx, r15d
        add rdx, rdi
        cmp rsi, rdx
        cmovl rdx, rsi
        sub rcx, rax
        jle gb_LBB5_10
        xor esi, esi
        test rdi, rdi
        cmovg rsi, rdi
        mov edi, ebx
        shr edi, 8
        mov r8d, ebx
        shr r8d, 16
gb_LBB5_5:
        cmp rsi, rdx
        jge gb_LBB5_10
        movsxd r9, dword[r14]
        imul r9, rsi
        add r9, rax
        lea r9, [r9 + 2*r9]
        add r9, qword[r14 + 8]
        mov r10, rcx
gb_LBB5_7:
        sub r10, 1
        jb gb_LBB5_8
        mov byte[r9], bl
        mov byte[r9 + 1], dil
        mov byte[r9 + 2], r8b
        add r9, 3
        jmp gb_LBB5_7
gb_LBB5_8:
        inc rsi
        jmp gb_LBB5_5
gb_LBB5_10:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gb_rect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, r9d
        mov r13d, r8d
        mov ebx, ecx
        mov dword[rbp - 44], edx
        mov r15d, esi
        mov r12, rdi
        call valid
        test r13d, r13d
        jle gb_LBB6_6
        test ebx, ebx
        jle gb_LBB6_6
        test eax, eax
        je gb_LBB6_6
        movsxd rsi, r15d
        mov dword[rbp - 48], r15d
        mov r15d, ebx
        add r15, rsi
        movsxd rdx, dword[rbp - 44]
        mov dword[rbp - 52], r13d
        mov r13d, r13d
        add r13, rdx
        push 1
        pop r8
        mov rdi, r12
        mov ecx, ebx
        mov r9d, r14d
        call gb_bar
        movsxd rax, dword[r12 + 4]
        cmp r13, rax
        jg gb_LBB6_5
        dec r13d
        push 1
        pop r8
        mov rdi, r12
        mov esi, dword[rbp - 48]
        mov edx, r13d
        mov ecx, ebx
        mov r9d, r14d
        call gb_bar
gb_LBB6_5:
        push 1
        pop rcx
        mov rdi, r12
        mov esi, dword[rbp - 48]
        mov edx, dword[rbp - 44]
        mov ebx, dword[rbp - 52]
        mov r8d, ebx
        mov r9d, r14d
        call gb_bar
        movsxd rax, dword[r12]
        cmp r15, rax
        jle gb_LBB6_7
gb_LBB6_6:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gb_LBB6_7:
        dec r15d
        push 1
        pop rcx
        mov rdi, r12
        mov esi, r15d
        mov edx, dword[rbp - 44]
        mov r8d, ebx
        mov r9d, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gb_bar
gb_circle:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12d, r8d
        mov r13d, ecx
        mov ebx, edx
        mov r15d, esi
        mov r14, rdi
        call valid
        test r13d, r13d
        js gb_LBB7_7
        test eax, eax
        je gb_LBB7_7
        mov edi, r12d
        movsxd r15, r15d
        mov rcx, r15
        neg rcx
        movsxd rax, dword[r14]
        mov r8, r15
        sub r8, rax
        inc r8
        cmp rcx, r8
        cmovg r8, rcx
        xor ecx, ecx
        test r8, r8
        cmovle r8, rcx
        movsxd rbx, ebx
        mov rdx, rbx
        neg rdx
        movsxd rsi, dword[r14 + 4]
        mov r10d, r13d
        mov r13, rbx
        sub r13, rsi
        inc r13
        cmp rdx, r13
        cmovg r13, rdx
        test r13, r13
        cmovle r13, rcx
        mov r9, r15
        not r9
        add r9, rax
        cmp r15, r9
        cmovg r9, r15
        mov r12, rbx
        not r12
        add r12, rsi
        cmp rbx, r12
        cmovg r12, rbx
        mov ecx, r10d
        cmp r8, r12
        jg gb_LBB7_4
        cmp r13, r9
        jg gb_LBB7_4
        cmp r8, r13
        cmovb r13, r8
        cmp r9, r12
        cmova r12, r9
        mov dword[rsp], edi
        mov rdi, r14
        mov rsi, r15
        mov rdx, rbx
        jmp gb_LBB7_6
gb_LBB7_4:
        mov dword[rbp - 44], edi
        mov dword[rsp], edi
        mov rdi, r14
        mov rsi, r15
        mov rdx, rbx
        mov qword[rbp - 56], rcx
        call octants
        mov eax, dword[rbp - 44]
        mov dword[rsp], eax
        mov rdi, r14
        mov rsi, r15
        mov rdx, rbx
        mov rcx, qword[rbp - 56]
gb_LBB7_6:
        mov r8, r13
        mov r9, r12
        call octants
gb_LBB7_7:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
octants:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov r15, rcx
        mov qword[rbp - 72], rdx
        mov qword[rbp - 64], rsi
        mov qword[rbp - 104], rdi
        mov rax, rcx
        sub rax, r8
        setl cl
        mov qword[rbp - 112], r9
        mov qword[rbp - 48], r8
        cmp r8, r9
        setg dl
        or dl, cl
        je gb_LBB8_1
gb_LBB8_12:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gb_LBB8_1:
        mov rdx, qword[rbp - 48]
        lea rcx, [rdx + r15]
        imul rcx, rax
        test rdx, rdx
        je gb_LBB8_5
        xor esi, esi
        push 2
        pop rdi
gb_LBB8_3:
        cmp rsi, r15
        jge gb_LBB8_5
        lea rax, [rsi + r15]
        cqo
        idiv rdi
        lea rdx, [rax + 1]
        mov r8, rdx
        imul r8, rax
        cmp r8, rcx
        cmovge r15, rax
        cmovl rsi, rdx
        jmp gb_LBB8_3
gb_LBB8_5:
        lea rax, [r15 - 1]
        imul rax, r15
        sub rax, rcx
        mov rsi, qword[rbp - 48]
        lea rcx, [4*rsi]
        lea rcx, [rcx + 2*rax]
        add rcx, 3
        lea rdx, [4*rsi + 6]
        mov r14, qword[rbp - 72]
        sub r14, rsi
        mov rax, qword[rbp - 64]
        sub rax, rsi
        mov qword[rbp - 88], rax
        mov r12, qword[rbp - 104]
gb_LBB8_6:
        mov rbx, qword[rbp - 48]
        sub rbx, r15
        jg gb_LBB8_12
        mov rax, qword[rbp - 48]
        cmp rax, qword[rbp - 112]
        jg gb_LBB8_12
        mov qword[rbp - 80], rdx
        mov rdx, qword[rbp - 48]
        mov rax, qword[rbp - 64]
        lea rsi, [rax + rdx]
        mov qword[rbp - 120], rsi
        mov r13, qword[rbp - 72]
        lea rdx, [r15 + r13]
        mov qword[rbp - 56], rdx
        mov rdi, r12
        mov eax, dword[rbp + 16]
        mov qword[rbp - 136], rcx
        mov ecx, eax
        mov qword[rbp - 128], r15
        call plot
        mov qword[rbp - 96], r14
        mov r14, r13
        sub r14, r15
        mov rdi, r12
        mov rsi, qword[rbp - 120]
        mov rdx, r14
        mov r13d, dword[rbp + 16]
        mov ecx, r13d
        call plot
        mov rdi, r12
        mov r15, qword[rbp - 88]
        mov rsi, r15
        mov rdx, qword[rbp - 56]
        mov ecx, r13d
        call plot
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        mov ecx, r13d
        call plot
        mov r15, qword[rbp - 64]
        mov r13, qword[rbp - 128]
        lea r14, [r15 + r13]
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        lea rdx, [rcx + rax]
        mov qword[rbp - 56], rdx
        mov rdi, r12
        mov rsi, r14
        mov ecx, dword[rbp + 16]
        call plot
        mov rdi, r12
        mov rsi, r14
        mov rdx, qword[rbp - 96]
        mov ecx, dword[rbp + 16]
        call plot
        mov r14, r15
        mov r15, r13
        sub r14, r13
        mov rdi, r12
        mov rsi, r14
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rbp + 16]
        mov r13d, ecx
        call plot
        mov rdi, r12
        mov rsi, r14
        mov r14, qword[rbp - 96]
        mov rdx, r14
        mov ecx, r13d
        call plot
        mov rcx, qword[rbp - 136]
        test rcx, rcx
        js gb_LBB8_9
        lea rax, [4*rbx + 10]
        dec r15
        mov rdx, qword[rbp - 80]
        jmp gb_LBB8_11
gb_LBB8_9:
        mov rdx, qword[rbp - 80]
        mov rax, rdx
gb_LBB8_11:
        add rcx, rax
        inc qword[rbp - 48]
        add rdx, 4
        dec r14
        dec qword[rbp - 88]
        jmp gb_LBB8_6
gb_image_set:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[rbp + 16]
        movsxd r10, dword[rbp + 24]
        movsxd rsi, esi
        movsxd rdx, edx
        movsxd r8, r8d
        movsxd r9, r9d
        push 0
        push 0
        push r10
        push rax
        call image
        add rsp, 32
        pop rbp
        ret
image:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov qword[rbp - 80], r9
        mov rbx, r8
        mov qword[rbp - 48], rcx
        mov qword[rbp - 72], rdx
        mov qword[rbp - 96], rsi
        mov qword[rbp - 88], rdi
        call valid
        test eax, eax
        je gb_LBB10_15
        mov rdi, qword[rbp - 48]
        call valid
        test eax, eax
        je gb_LBB10_15
        mov r10, qword[rbp - 96]
        cmp rbx, r10
        mov r11, r10
        cmovl r11, rbx
        neg r11
        xor eax, eax
        test r11, r11
        cmovle r11, rax
        mov rsi, qword[rbp - 80]
        mov r9, qword[rbp - 72]
        cmp rsi, r9
        mov rcx, r9
        cmovl rcx, rsi
        neg rcx
        test rcx, rcx
        cmovle rcx, rax
        mov qword[rbp - 64], rcx
        mov r8, qword[rbp - 48]
        movsxd rax, dword[r8]
        mov rdx, rax
        sub rdx, rbx
        mov rdi, qword[rbp - 88]
        movsxd rcx, dword[rdi]
        mov r14, rcx
        sub r14, r10
        cmp rdx, r14
        cmovl r14, rdx
        mov rdx, qword[rbp + 16]
        cmp rdx, r14
        cmovl r14, rdx
        movsxd rdx, dword[r8 + 4]
        sub rdx, rsi
        movsxd rsi, dword[rdi + 4]
        sub rsi, r9
        cmp rdx, rsi
        cmovl rsi, rdx
        mov rdx, qword[rbp + 24]
        cmp rdx, rsi
        cmovl rsi, rdx
        mov qword[rbp - 56], rsi
        mov qword[rbp - 112], r14
        cmp r11, r14
        jge gb_LBB10_15
        mov rdx, qword[rbp - 56]
        cmp qword[rbp - 64], rdx
        jge gb_LBB10_15
        mov r15, r11
        mov rdx, qword[rbp - 88]
        mov rdx, qword[rdx + 8]
        mov rsi, qword[rbp - 48]
        cmp rdx, qword[rsi + 8]
        sete dl
        cmp ecx, eax
        sete al
        and al, dl
        mov rcx, qword[rbp - 72]
        cmp rcx, qword[rbp - 80]
        setg cl
        sete dl
        and cl, al
        cmp qword[rbp - 96], rbx
        setg sil
        and sil, dl
        and sil, al
        mov rax, qword[rbp - 56]
        lea rdx, [rax - 1]
        test cl, cl
        cmove rdx, qword[rbp - 64]
        mov rax, qword[rbp - 112]
        dec rax
        test sil, sil
        cmove rax, r11
        movzx r12d, sil
        neg r12
        or r12, 1
        movzx ecx, cl
        neg rcx
        or rcx, 1
        mov qword[rbp - 120], rcx
        mov qword[rbp - 128], rax
        add ebx, eax
        mov qword[rbp - 136], rbx
gb_LBB10_5:
        cmp rdx, qword[rbp - 64]
        jl gb_LBB10_15
        cmp rdx, qword[rbp - 56]
        jge gb_LBB10_15
        mov rax, qword[rbp - 80]
        lea r14d, [rdx + rax]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 144], rdx
        add rax, rdx
        mov qword[rbp - 152], rax
        mov rax, qword[rbp - 136]
        mov ebx, eax
        mov r13, qword[rbp - 128]
gb_LBB10_8:
        cmp r13, r15
        jl gb_LBB10_10
        cmp r13, qword[rbp - 112]
        jge gb_LBB10_10
        mov rdi, qword[rbp - 48]
        mov esi, ebx
        mov edx, r14d
        lea rcx, [rbp - 100]
        call gb_pixel_get
        test eax, eax
        je gb_LBB10_14
        cmp dword[rbp + 32], 0
        setne al
        mov ecx, dword[rbp - 100]
        cmp ecx, dword[rbp + 40]
        sete dl
        test al, dl
        jne gb_LBB10_14
        mov rax, qword[rbp - 96]
        lea rsi, [rax + r13]
        mov rdi, qword[rbp - 88]
        mov rdx, qword[rbp - 152]
        call plot
gb_LBB10_14:
        add r13, r12
        add ebx, r12d
        jmp gb_LBB10_8
gb_LBB10_10:
        mov rdx, qword[rbp - 144]
        add rdx, qword[rbp - 120]
        jmp gb_LBB10_5
gb_LBB10_15:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gb_image_set_t:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[rbp + 16]
        movsxd r10, dword[rbp + 24]
        mov r11d, dword[rbp + 32]
        movsxd rsi, esi
        movsxd rdx, edx
        movsxd r8, r8d
        movsxd r9, r9d
        push r11
        push 1
        push r10
        push rax
        call image
        add rsp, 32
        pop rbp
        ret
virtual at image_end

assert $ - image_end <= 0
end virtual
