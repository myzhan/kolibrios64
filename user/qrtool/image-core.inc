; Generated native x86-64 assembly.
qr_image_read:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov rbx, rsi
        mov rsi, rdi
        xor r14d, r14d
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        test r12d, r12d
        js qrimage_LBB0_60
        mov r15d, r12d
        and r15d, 2147483647
        xor r14d, r14d
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, r15
        xor edx, edx
        xor r8d, r8d
        call native_call
        cmp rax, 8
        jl qrimage_LBB0_58
        mov r13, rax
        xor r14d, r14d
        push 7
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne qrimage_LBB0_58
        cmp r13, 54
        push 54
        pop rdx
        cmovb rdx, r13
        lea rsi, [rbp - 224]
        mov edi, r12d
        call read_exact
        test eax, eax
        je qrimage_LBB0_4
        mov eax, dword[rbp - 224]
        mov ecx, dword[rbp - 220]
        mov edx, eax
        xor edx, 1196314761
        mov esi, ecx
        xor esi, 169478669
        or esi, edx
        sete dil
        jne qrimage_LBB0_6
        cmp r13, 54
        jb qrimage_LBB0_4
        mov edx, dword[rbp - 208]
        mov r8d, dword[rbp - 204]
        bswap edx
        bswap r8d
        jmp qrimage_LBB0_11
qrimage_LBB0_6:
        cmp ax, 19778
        jne qrimage_LBB0_42
        cmp r13, 54
        jb qrimage_LBB0_4
        mov edx, dword[rbp - 206]
        mov r8d, dword[rbp - 202]
qrimage_LBB0_11:
        mov esi, r8d
        neg esi
        cmovs esi, r8d
        test dil, dil
        cmovne esi, r8d
        lea eax, [rdx - 1]
        lea ecx, [rsi - 1]
        or ecx, eax
        cmp ecx, 8191
        ja qrimage_LBB0_4
        mov eax, esi
        imul eax, edx
        cmp eax, 4194304
        mov r14d, 0
        ja qrimage_LBB0_58
        mov dword[rbp - 56], r8d
        mov r14d, edi
        mov qword[rbp - 80], rdx
        mov edi, edx
        mov qword[rbp - 104], rsi
        mov eax, esi
        mov qword[rbp - 128], rdi
        mov qword[rbp - 64], rax
        imul rdi, rax
        shl rdi, 2
        call k64_image_resize
        test rax, rax
        jle qrimage_LBB0_4
        test r14b, r14b
        je qrimage_LBB0_17
        mov edi, r12d
        mov rsi, r13
        mov rdx, rax
        mov r13, qword[rbp - 80]
        mov ecx, r13d
        mov r8d, dword[rbp - 56]
        mov r14, rax
        call decode_png
        test eax, eax
        jne qrimage_LBB0_4
qrimage_LBB0_16:
        mov dword[rbx], r13d
        mov rax, qword[rbp - 104]
        mov dword[rbx + 4], eax
        jmp qrimage_LBB0_58
qrimage_LBB0_42:
        cmp ax, -9985
        jne qrimage_LBB0_44
        lea rcx, [rbp - 160]
        mov edi, r12d
        mov rsi, r13
        xor edx, edx
        mov r8d, 8192
        mov r9d, 4194304
        call k64_jpeg_file
        jmp qrimage_LBB0_53
qrimage_LBB0_44:
        cmp eax, 2771273
        je qrimage_LBB0_47
        cmp eax, 1886218599
        je qrimage_LBB0_48
        cmp eax, 704662861
        jne qrimage_LBB0_50
qrimage_LBB0_47:
        lea rcx, [rbp - 160]
        mov edi, r12d
        mov rsi, r13
        xor edx, edx
        mov r8d, 8192
        mov r9d, 4194304
        call k64_tiff_file
        jmp qrimage_LBB0_53
qrimage_LBB0_17:
        mov edx, dword[rbp - 210]
        cmp rdx, 40
        jb qrimage_LBB0_4
        mov r10d, dword[rbp - 214]
        lea r8, [rdx + 14]
        cmp r8, r10
        ja qrimage_LBB0_4
        cmp word[rbp - 198], 1
        jne qrimage_LBB0_4
        cmp dword[rbp - 194], 0
        mov r14d, 0
        mov rdi, qword[rbp - 80]
        jne qrimage_LBB0_58
        movzx ecx, word[rbp - 196]
        mov word[rbp - 48], cx
        movzx r9d, cx
        mov ecx, dword[rbp - 202]
        mov dword[rbp - 120], ecx
        mov ecx, r9d
        and ecx, -17
        cmp ecx, 8
        je qrimage_LBB0_24
        cmp r9d, 32
        ja qrimage_LBB0_4
        mov ecx, r9d
        mov rsi, 4294967314
        bt rsi, rcx
        mov r14d, 0
        jae qrimage_LBB0_58
qrimage_LBB0_24:
        mov dword[rbp - 96], r9d
        imul edi, r9d
        add edi, 31
        shr edi, 3
        and edi, -4
        mov rsi, qword[rbp - 64]
        imul rsi, rdi
        add rsi, r10
        xor ecx, ecx
        cmp rsi, r13
        ja qrimage_LBB0_4
        cmp word[rbp - 48], 8
        mov qword[rbp - 112], rax
        ja qrimage_LBB0_30
        mov eax, dword[rbp - 178]
        push 1
        pop rsi
        mov ecx, dword[rbp - 96]
        shl esi, cl
        test eax, eax
        cmove eax, esi
        cmp eax, esi
        ja qrimage_LBB0_4
        mov qword[rbp - 88], rdi
        mov qword[rbp - 64], rax
        lea r13d, [4*rax]
        add r8, r13
        mov qword[rbp - 56], r10
        cmp r8, r10
        ja qrimage_LBB0_4
        add edx, 14
        xor r14d, r14d
        push 7
        pop rdi
        mov rsi, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js qrimage_LBB0_58
        lea rsi, [palette]
        mov edi, r12d
        mov edx, r13d
        call read_exact
        mov r10, qword[rbp - 56]
        test eax, eax
        mov rdi, qword[rbp - 88]
        mov rcx, qword[rbp - 64]
        je qrimage_LBB0_4
qrimage_LBB0_30:
        mov qword[rbp - 64], rcx
        mov qword[rbp - 88], rdi
        xor r14d, r14d
        push 7
        pop rdi
        mov rsi, r15
        mov rdx, r10
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r10, qword[rbp - 104]
        test rax, rax
        mov ecx, dword[rbp - 96]
        js qrimage_LBB0_58
        push -1
        pop rax
        shl eax, cl
        not eax
        mov dword[rbp - 68], eax
        shr ecx, 3
        mov dword[rbp - 56], ecx
        xor eax, eax
qrimage_LBB0_32:
        mov dword[rbp - 44], eax
        cmp eax, r10d
        mov r13, qword[rbp - 80]
        mov r14, qword[rbp - 112]
        je qrimage_LBB0_16
        mov edi, r12d
        lea rsi, [row_bytes]
        mov rdx, qword[rbp - 88]
        call read_exact
        test eax, eax
        mov r11, qword[rbp - 128]
        je qrimage_LBB0_4
        mov ecx, dword[rbp - 44]
        mov eax, ecx
        not eax
        mov r10, qword[rbp - 104]
        add eax, r10d
        cmp dword[rbp - 120], 0
        cmovle eax, ecx
        imul eax, dword[rbp - 80]
        mov rcx, qword[rbp - 112]
        lea rax, [rcx + 4*rax]
        xor edx, edx
        xor esi, esi
        xor edi, edi
        movzx r14d, word[rbp - 48]
        mov r13d, dword[rbp - 96]
qrimage_LBB0_35:
        cmp r11, rdi
        je qrimage_LBB0_41
        cmp r14w, 24
        jb qrimage_LBB0_38
        mov ecx, esi
        lea r9, [row_bytes]
        movzx r8d, word[rcx + r9]
        movzx ecx, byte[rcx + r9 + 2]
        shl ecx, 16
        or ecx, r8d
        jmp qrimage_LBB0_40
qrimage_LBB0_38:
        mov r9d, edx
        and r9d, 7
        add r9d, r13d
        mov ecx, edx
        shr ecx, 3
        lea r8, [row_bytes]
        movzx r8d, byte[rcx + r8]
        mov cl, 8
        sub cl, r9b
        shr r8d, cl
        and r8d, dword[rbp - 68]
        cmp r8d, dword[rbp - 64]
        jae qrimage_LBB0_4
        mov ecx, r8d
        lea r8, [palette]
        mov ecx, dword[r8 + 4*rcx]
        mov r8d, 16777215
        and ecx, r8d
qrimage_LBB0_40:
        mov dword[rax + 4*rdi], ecx
        inc rdi
        add esi, dword[rbp - 56]
        add edx, r13d
        jmp qrimage_LBB0_35
qrimage_LBB0_41:
        mov eax, dword[rbp - 44]
        inc eax
        jmp qrimage_LBB0_32
qrimage_LBB0_48:
        cmp ecx, 1717794848
        jne qrimage_LBB0_4
        lea rcx, [rbp - 160]
        mov edi, r12d
        mov rsi, r13
        xor edx, edx
        mov r8d, 8192
        mov r9d, 4194304
        call k64_xcf_file
        jmp qrimage_LBB0_53
qrimage_LBB0_50:
        xor r14d, r14d
        cmp al, 47
        ja qrimage_LBB0_58
        movzx eax, al
        mov rcx, 140776143062016
        bt rcx, rax
        jae qrimage_LBB0_58
        lea rcx, [rbp - 160]
        mov edi, r12d
        mov rsi, r13
        xor edx, edx
        call k64_xbm_file
qrimage_LBB0_53:
        test eax, eax
        je qrimage_LBB0_54
qrimage_LBB0_4:
        xor r14d, r14d
qrimage_LBB0_58:
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r14, r14
        je qrimage_LBB0_59
        mov eax, dword[rbx]
        mov ecx, dword[rbx + 4]
        dec ecx
        mov dword[rbp - 44], ecx
        shl ecx, 8
        mov dword[rbp - 88], ecx
        mov qword[rbp - 112], rax
        dec eax
        mov dword[rbp - 68], eax
        shl eax, 8
        mov dword[rbp - 48], eax
        lea rax, [qr_preview]
        mov qword[rbp - 56], rax
        xor ecx, ecx
        mov qword[rbp - 120], r14
qrimage_LBB0_62:
        cmp rcx, 256
        je qrimage_LBB0_60
        mov eax, dword[rbp - 88]
        mov qword[rbp - 96], rcx
        imul eax, ecx
        xor edi, edi
        xor edx, edx
        mov esi, 255
        div esi
        mov r8d, eax
        shr r8d, 8
        mov ecx, r8d
        mov rdx, qword[rbp - 112]
        imul ecx, edx
        lea rcx, [r14 + 4*rcx]
        mov qword[rbp - 64], rcx
        inc r8d
        mov ecx, dword[rbp - 44]
        cmp r8d, ecx
        cmovae r8d, ecx
        imul r8d, edx
        lea rcx, [r14 + 4*r8]
        mov qword[rbp - 128], rcx
        and eax, esi
        mov dword[rbp - 104], eax
        xor r14d, r14d
qrimage_LBB0_64:
        cmp r14, 256
        je qrimage_LBB0_65
        mov eax, edi
        xor edx, edx
        mov ecx, 255
        div ecx
        mov r12d, eax
        mov r15d, eax
        shr r15d, 8
        lea ebx, [r15 + 1]
        mov eax, dword[rbp - 68]
        cmp ebx, eax
        cmovae ebx, eax
        shl r15d, 2
        mov qword[rbp - 80], rdi
        mov rax, qword[rbp - 64]
        mov edi, dword[rax + r15]
        shl ebx, 2
        mov esi, dword[rax + rbx]
        and r12d, ecx
        mov edx, r12d
        call blend
        mov r13d, eax
        mov rax, qword[rbp - 128]
        mov edi, dword[rax + r15]
        mov esi, dword[rax + rbx]
        mov edx, r12d
        call blend
        mov edi, r13d
        mov esi, eax
        mov edx, dword[rbp - 104]
        call blend
        mov rdi, qword[rbp - 80]
        mov rcx, qword[rbp - 56]
        mov dword[rcx + 4*r14], eax
        inc r14
        add edi, dword[rbp - 48]
        jmp qrimage_LBB0_64
qrimage_LBB0_65:
        mov rcx, qword[rbp - 96]
        inc rcx
        add qword[rbp - 56], 1024
        mov r14, qword[rbp - 120]
        jmp qrimage_LBB0_62
qrimage_LBB0_59:
        xor r14d, r14d
        xor edi, edi
        call k64_image_resize
qrimage_LBB0_60:
        mov rax, r14
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
qrimage_LBB0_54:
        mov esi, dword[rbp - 144]
        mov eax, dword[rbp - 140]
        lea ecx, [rsi - 1]
        lea edx, [rax - 1]
        or edx, ecx
        xor r14d, r14d
        cmp edx, 8191
        ja qrimage_LBB0_58
        mov ecx, eax
        imul ecx, esi
        cmp ecx, 4194304
        ja qrimage_LBB0_58
        imul rsi, rax
        shl rsi, 2
        xor r14d, r14d
        lea rdi, [rbp - 160]
        xor edx, edx
        call k64_install_image
        test eax, eax
        jne qrimage_LBB0_58
        mov rax, qword[rbp - 144]
        mov qword[rbx], rax
        mov r14, qword[rbp - 160]
        jmp qrimage_LBB0_58
blend:
        push rbp
        mov rbp, rsp
        mov eax, 16711935
        mov ecx, edi
        and ecx, eax
        mov r8d, 256
        sub r8d, edx
        imul ecx, r8d
        mov r9d, esi
        and r9d, eax
        imul r9d, edx
        shr edi, 8
        mov r10d, 255
        and edi, r10d
        imul edi, r8d
        shr esi, 8
        and esi, r10d
        imul esi, edx
        add ecx, r9d
        add ecx, 8388736
        shr ecx, 8
        and ecx, eax
        lea eax, [rsi + rdi]
        add eax, 128
        and eax, 65280
        or eax, ecx
        pop rbp
        ret
read_exact:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15d, edi
        push 5
        pop r12
qrimage_LBB2_1:
        test ebx, ebx
        je qrimage_LBB2_2
        mov eax, 32768
        cmp ebx, eax
        mov ecx, 32768
        cmovb ecx, ebx
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        sub ebx, eax
        add r14, rax
        test rax, rax
        jg qrimage_LBB2_1
        jmp qrimage_LBB2_4
qrimage_LBB2_2:
        push 1
        pop rax
        mov r13d, eax
qrimage_LBB2_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
virtual at qrimage_bss
        align 16
palette:
        rb 1024
        align 16
row_bytes:
        rb 32768
end virtual
