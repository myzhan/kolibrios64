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
        test rdi, rdi
        sete cl
        cmp esi, -1
        setl dl
        xor eax, eax
        or dl, cl
        jne rw_LBB2_29
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rdx
        push 3
        pop r8
        xor eax, eax
rw_LBB2_2:
        test esi, esi
        je rw_LBB2_28
        movzx r9d, byte[rdi]
        test r9d, r9d
        je rw_LBB2_28
        xor r10d, r10d
        test esi, esi
        setg r10b
        sub esi, r10d
        inc rdi
        test r9b, r9b
        jns rw_LBB2_12
        lea r10d, [r9 + 11]
        cmp r10b, -51
        jb rw_LBB2_2
        cmp r9b, -16
        mov r11d, r8d
        sbb r11d, 0
        cmp r9b, -32
        cmovb r11d, edx
        test esi, esi
        js rw_LBB2_8
        cmp esi, r11d
        jb rw_LBB2_28
rw_LBB2_8:
        xor r10d, r10d
rw_LBB2_9:
        cmp r11, r10
        je rw_LBB2_13
        cmp byte[rdi + r10], -65
        jg rw_LBB2_14
        inc r10
        jmp rw_LBB2_9
rw_LBB2_12:
        mov r9d, edx
        jmp rw_LBB2_27
rw_LBB2_13:
        mov r10d, r11d
        jmp rw_LBB2_15
rw_LBB2_14:
        cmp r11d, r10d
        jne rw_LBB2_21
rw_LBB2_15:
        cmp r9d, 244
        je rw_LBB2_24
        cmp r9d, 237
        je rw_LBB2_22
        cmp r9d, 240
        je rw_LBB2_23
        mov r11b, 1
        cmp r9d, 224
        jne rw_LBB2_26
        cmp byte[rdi], -96
        jmp rw_LBB2_20
rw_LBB2_21:
        xor r11d, r11d
        jmp rw_LBB2_26
rw_LBB2_22:
        cmp byte[rdi], -96
        jmp rw_LBB2_25
rw_LBB2_23:
        cmp byte[rdi], -112
rw_LBB2_20:
        setae r11b
        jmp rw_LBB2_26
rw_LBB2_24:
        cmp byte[rdi], -112
rw_LBB2_25:
        setb r11b
rw_LBB2_26:
        movzx r9d, r11b
        mov r11d, r10d
        add rdi, r11
        test esi, esi
        cmovle r10d, ecx
        sub esi, r10d
rw_LBB2_27:
        add eax, r9d
        jmp rw_LBB2_2
rw_LBB2_28:
        pop rbp
rw_LBB2_29:
        ret
drawText:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov dword[rbp - 56], r9d
        mov r14, rcx
        mov r10d, edx
        mov ebx, dword[rbp + 16]
        mov eax, 255
        mov r13d, ebx
        shr r13d, 16
        test rdi, rdi
        sete cl
        test r14, r14
        sete dl
        or dl, cl
        mov ecx, ebx
        and ecx, eax
        mov qword[rbp - 104], rcx
        sete cl
        lea r9d, [r8 - 2049]
        cmp r9d, -2048
        setb r9b
        or r9b, dl
        or r9b, cl
        and r13d, eax
        sete cl
        or cl, r9b
        cmp r13d, 4
        setae dl
        or dl, cl
        jne rw_LBB3_1
        mov ecx, dword[rdi + 4]
        cmp r10d, ecx
        jae rw_LBB3_1
        mov r11d, dword[rdi]
        or ecx, r11d
        js rw_LBB3_1
        mov r9d, ebx
        shr r9d, 8
        and r9d, eax
        mov rax, qword[rbp - 104]
        mov edx, eax
        shr edx, 1
        test r9d, r9d
        cmove r9d, edx
        bt ebx, 30
        jae rw_LBB3_6
        movzx eax, si
        shr esi, 16
        cmp eax, esi
        mov ecx, esi
        cmovb ecx, eax
        cmova esi, eax
        cmp esi, r11d
        cmovb r11d, esi
        mov esi, ecx
rw_LBB3_6:
        mov ecx, r11d
        sub ecx, esi
        jbe rw_LBB3_1
        mov dword[rbp - 48], edx
        lea r15d, [r8 + 1]
        xor r12d, r12d
        mov eax, ecx
        xor edx, edx
        div r15d
        cmp r9d, eax
        cmovb eax, r9d
        cmp eax, 21
        push 21
        pop rdx
        cmovb edx, eax
        test eax, eax
        je rw_LBB3_8
        mov eax, edx
        imul eax, r15d
        bt ebx, 29
        jb rw_LBB3_10
        sub r11d, eax
        bt ebx, 28
        cmovae r11d, esi
        mov ecx, r11d
        jmp rw_LBB3_12
rw_LBB3_1:
        xor r12d, r12d
rw_LBB3_8:
        xor edx, edx
rw_LBB3_65:
        mov rax, r12
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rw_LBB3_10:
        sub ecx, eax
        shr ecx, 1
        add ecx, esi
rw_LBB3_12:
        mov r12d, edx
        mov ecx, ecx
        cmp dword[rbp - 56], 16777216
        jae rw_LBB3_14
        mov rdx, rcx
        jmp rw_LBB3_65
rw_LBB3_14:
        mov qword[rbp - 88], r8
        mov qword[rbp - 144], rcx
        mov qword[rbp - 192], r12
        mov qword[rbp - 152], rdi
        mov dword[rbp - 52], r10d
        mov qword[rbp - 80], rdx
        lea ebx, [rdx + 2*rdx]
        add ebx, 7
        mov ecx, ebx
        shr ecx, 3
        and ebx, 248
        imul ebx, r15d
        mov qword[rbp - 112], rcx
        mov r15d, ecx
        shl r15d, 4
        mov ecx, ebx
        imul ecx, r15d
        mov eax, eax
        mov qword[rbp - 256], rax
        lea rax, [rax + 2*rax]
        mov qword[rbp - 232], rax
        add eax, ebx
        mov qword[rbp - 96], rcx
        lea edx, [rax + 4*rcx]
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
        jle rw_LBB3_65
        mov qword[rbp - 168], rbx
        mov dword[rax], ebx
        mov dword[rbp - 68], r15d
        mov dword[rax + 4], r15d
        shl r13d, 28
        mov rbx, qword[rbp - 112]
        lea r12d, [rbx - 1]
        mov ecx, r12d
        shl ecx, 24
        or ecx, r13d
        or ecx, 150994943
        mov qword[rbp - 136], rax
        mov rdi, rax
        mov rsi, r14
        mov rdx, qword[rbp - 88]
        call render_glyphs
        mov qword[rbp - 184], rax
        test rax, rax
        js rw_LBB3_64
        mov rax, qword[rbp - 80]
        lea ecx, [rax + 7]
        shr ecx, 3
        mov rax, qword[rbp - 104]
        add eax, 15
        shr eax, 4
        mov esi, dword[rbp + 16]
        bt esi, 24
        mov edx, ecx
        cmovae edx, eax
        cmp edx, ebx
        cmovb r12d, eax
        mov rdx, qword[rbp - 136]
        add rdx, 8
        mov qword[rbp - 64], rdx
        bt esi, 24
        cmovb r12d, ecx
        mov r14, qword[rbp - 168]
        mov r15d, r14d
        mov r13d, dword[rbp - 68]
        mov ecx, r13d
        jb rw_LBB3_17
        xor edx, edx
        mov ebx, dword[rbp - 52]
rw_LBB3_28:
        cmp rdx, r15
        je rw_LBB3_37
        mov rsi, qword[rbp - 64]
        lea rsi, [rsi + 4*rdx]
        mov rdi, rcx
        xor r8d, r8d
        mov r9d, r12d
rw_LBB3_30:
        sub rdi, 1
        jb rw_LBB3_31
        mov r11, r8
        imul r11, r15
        cmp dword[rsi + 4*r11], 0
        mov r10d, r12d
        je rw_LBB3_36
        test r9d, r9d
        je rw_LBB3_34
        and dword[rsi + 4*r11], 0
        dec r9d
        mov r10d, r9d
        jmp rw_LBB3_36
rw_LBB3_34:
        xor r10d, r10d
rw_LBB3_36:
        inc r8
        mov r9d, r10d
        jmp rw_LBB3_30
rw_LBB3_31:
        inc rdx
        jmp rw_LBB3_28
rw_LBB3_17:
        xor edx, edx
        mov ebx, dword[rbp - 52]
rw_LBB3_18:
        cmp rdx, rcx
        je rw_LBB3_37
        mov rsi, rdx
        imul rsi, r15
        mov rdi, qword[rbp - 64]
        lea rsi, [rdi + 4*rsi]
        xor edi, edi
        mov r8, r15
        xor r9d, r9d
rw_LBB3_20:
        sub r8, 1
        jb rw_LBB3_21
        cmp dword[rsi + 4*rdi], 0
        mov r10d, r12d
        jne rw_LBB3_26
        test r9d, r9d
        je rw_LBB3_24
        or dword[rsi + 4*rdi], -1
        dec r9d
        mov r10d, r9d
        jmp rw_LBB3_26
rw_LBB3_24:
        xor r10d, r10d
rw_LBB3_26:
        inc rdi
        mov r9d, r10d
        jmp rw_LBB3_20
rw_LBB3_21:
        inc rdx
        jmp rw_LBB3_18
rw_LBB3_37:
        mov qword[rbp - 120], r15
        bt dword[rbp + 16], 25
        mov r15, qword[rbp - 80]
        jb rw_LBB3_38
rw_LBB3_46:
        mov ecx, dword[rbp - 96]
        mov rdx, qword[rbp - 64]
        lea rsi, [rdx + 4*rcx]
        mov rdx, qword[rbp - 120]
        lea rcx, [rsi + rdx]
        mov qword[rbp - 96], rcx
        xor ecx, ecx
        cmp dword[rbp + 16], 0
        sets cl
        add rcx, 3
        mov qword[rbp - 176], rcx
        mov rcx, qword[rbp - 152]
        add rcx, 8
        mov qword[rbp - 224], rcx
        mov ecx, ebx
        mov qword[rbp - 216], rcx
        lea ecx, [4*r14]
        mov dword[rbp - 124], ecx
        mov qword[rbp - 112], rsi
        lea rcx, [rdx + rsi]
        add rcx, 3
        mov qword[rbp - 248], rcx
        imul r15d, dword[rbp - 88]
        mov qword[rbp - 80], r15
        mov ebx, dword[rbp - 56]
        shr ebx, 24
        mov ecx, dword[rbp - 48]
        mov qword[rbp - 200], rcx
        mov eax, eax
        mov qword[rbp - 208], rax
        mov eax, dword[rbp - 104]
        mov qword[rbp - 160], rax
        mov r12d, 255
        xor edx, edx
rw_LBB3_47:
        cmp rdx, qword[rbp - 160]
        mov rcx, qword[rbp - 152]
        je rw_LBB3_64
        mov eax, dword[rcx + 4]
        sub eax, dword[rbp - 52]
        cmp rdx, rax
        jae rw_LBB3_64
        mov qword[rbp - 48], rdx
        mov eax, dword[rcx]
        mov qword[rbp - 240], rax
        mov r15, qword[rbp - 120]
        mov r14, qword[rbp - 64]
        xor r13d, r13d
rw_LBB3_50:
        sub r15, 1
        jb rw_LBB3_51
        mov rdi, r14
        mov esi, dword[rbp - 124]
        mov edx, dword[rbp - 68]
        mov rcx, qword[rbp - 104]
        mov r8, qword[rbp - 48]
        call coverage
        mov rcx, qword[rbp - 112]
        mov byte[rcx + r13], al
        inc r13
        add r14, 4
        jmp rw_LBB3_50
rw_LBB3_51:
        xor r14d, r14d
        mov r15, qword[rbp - 232]
        mov r13w, 255
rw_LBB3_52:
        cmp r15, r14
        mov rcx, r15
        je rw_LBB3_53
        mov rdi, qword[rbp - 112]
        push 1
        pop rsi
        mov rdx, qword[rbp - 168]
        mov r8d, r14d
        mov r15, rcx
        call coverage
        mov rcx, qword[rbp - 96]
        mov byte[rcx + r14 + 1], al
        inc r14
        jmp rw_LBB3_52
rw_LBB3_53:
        mov edx, dword[rbp + 16]
        mov esi, edx
        shr esi, 26
        mov rdi, rcx
        mov rax, qword[rbp - 208]
        mov rcx, qword[rbp - 48]
        add rax, rcx
        cmp rax, qword[rbp - 160]
        setae r11b
        and r11b, sil
        bt edx, 27
        mov rdx, qword[rbp - 96]
        mov cl, byte[rdx + 1]
        mov byte[rdx], cl
        mov cl, byte[rdx + rdi]
        mov byte[rdx + rdi + 1], cl
        jae rw_LBB3_54
        test r11b, r11b
        mov rsi, qword[rbp - 48]
        jne rw_LBB3_58
        mov rdx, qword[rbp - 200]
        cmp rsi, rdx
        setbe cl
        cmp rax, rdx
        seta r11b
        and r11b, cl
        jmp rw_LBB3_58
rw_LBB3_54:
        mov rsi, qword[rbp - 48]
rw_LBB3_58:
        mov rax, qword[rbp - 216]
        lea rdi, [rsi + rax]
        imul rdi, qword[rbp - 240]
        add rdi, qword[rbp - 144]
        imul rdi, qword[rbp - 176]
        add rdi, qword[rbp - 224]
        xor r8d, r8d
        mov byte[rbp - 88], r11b
rw_LBB3_59:
        cmp r8, qword[rbp - 256]
        je rw_LBB3_67
        lea r9, [r8 + 2*r8]
        add r9, qword[rbp - 248]
        cmp r8, qword[rbp - 80]
        setb r10b
        and r10b, r11b
        xor ecx, ecx
        mov r11, rdi
        xor r14d, r14d
rw_LBB3_61:
        cmp rcx, 24
        je rw_LBB3_62
        mov rax, r9
        sub rax, r14
        movzx edx, byte[rax - 1]
        movzx r15d, byte[rax]
        imul r15d, r15d, 6
        movzx eax, byte[rax + 1]
        add eax, edx
        lea eax, [rax + 4*rax]
        add eax, r15d
        shr eax, 4
        test r10b, r10b
        cmovne eax, r12d
        imul eax, ebx
        add eax, 127
        xor edx, edx
        div r13w
        mov edx, dword[rbp - 56]
        shr edx, cl
        movzx eax, ax
        and edx, r12d
        imul edx, eax
        movzx r15d, byte[r11]
        mov esi, 255
        sub esi, eax
        imul esi, r15d
        lea eax, [rdx + rsi]
        add eax, 127
        xor edx, edx
        div r12d
        mov byte[r11], al
        inc r14
        inc r11
        add rcx, 8
        jmp rw_LBB3_61
rw_LBB3_62:
        inc r8
        add rdi, qword[rbp - 176]
        mov r11b, byte[rbp - 88]
        jmp rw_LBB3_59
rw_LBB3_67:
        mov rdx, qword[rbp - 48]
        inc rdx
        jmp rw_LBB3_47
rw_LBB3_64:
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
        mov rdx, qword[rbp - 144]
        cmovs rdx, rbx
        jmp rw_LBB3_65
rw_LBB3_38:
        xor edx, edx
rw_LBB3_39:
        cmp rdx, rcx
        je rw_LBB3_46
        mov esi, edx
        not esi
        add esi, r13d
        shr esi, 2
        mov rdi, rdx
        mov r9, qword[rbp - 120]
        imul rdi, r9
        mov r8, qword[rbp - 64]
        lea rdi, [r8 + 4*rdi]
        mov r8, r9
rw_LBB3_41:
        sub r8, 1
        jb rw_LBB3_42
        xor r9d, r9d
        mov r10d, r8d
        sub r10d, esi
        jb rw_LBB3_45
        mov r9d, dword[rdi + 4*r10]
rw_LBB3_45:
        mov r10d, r8d
        mov dword[rdi + 4*r10], r9d
        jmp rw_LBB3_41
rw_LBB3_42:
        inc rdx
        jmp rw_LBB3_39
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
