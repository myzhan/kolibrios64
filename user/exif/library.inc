; Generated native x86-64 assembly.
exif_get_app1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        push -1
        pop rbx
        test rsi, rsi
        je exiflib_LBB0_20
        mov r14, rdx
        mov r15, rsi
        mov r12, rdi
        xorps xmm0, xmm0
        movups dqword[rsi + 16], xmm0
        movups dqword[rsi], xmm0
        test rdi, rdi
        sete al
        mov rcx, rdx
        shr rcx, 32
        setne cl
        or cl, al
        jne exiflib_LBB0_20
        mov esi, r14d
        lea rdx, [exiflib_L_str]
        push 2
        pop r13
        mov rdi, r12
        mov qword[rbp - 64], rsi
        mov ecx, r13d
        call starts
        test eax, eax
        je exiflib_LBB0_20
        lea esi, [r14 - 1]
exiflib_LBB0_4:
        xor ebx, ebx
        cmp r13d, r14d
        jae exiflib_LBB0_20
        mov ebx, r13d
        cmp byte[r12 + rbx], -1
        jne exiflib_LBB0_6
exiflib_LBB0_7:
        cmp r14, rbx
        je exiflib_LBB0_6
        cmp byte[r12 + rbx], -1
        jne exiflib_LBB0_10
        inc rbx
        jmp exiflib_LBB0_7
exiflib_LBB0_10:
        mov eax, ebx
        mov al, byte[r12 + rax]
        lea ecx, [rax + 39]
        cmp cl, 2
        jb exiflib_LBB0_6
        lea r13, [rbx + 1]
        cmp al, 1
        setne cl
        mov edx, eax
        and dl, -8
        cmp dl, -48
        setne dl
        test cl, dl
        je exiflib_LBB0_4
        mov rcx, rsi
        sub rcx, rbx
        cmp ecx, 2
        jb exiflib_LBB0_6
        mov edx, r13d
        movzx r13d, byte[r12 + rdx]
        shl r13d, 8
        movzx edx, byte[r12 + rdx + 1]
        lea r8d, [rdx + r13]
        cmp r8d, 2
        jb exiflib_LBB0_6
        cmp r8d, ecx
        ja exiflib_LBB0_6
        cmp al, -31
        jne exiflib_LBB0_21
        cmp r8d, 16
        jb exiflib_LBB0_21
        mov qword[rbp - 48], rdx
        lea edx, [rbx + 3]
        lea ecx, [r8 - 2]
        mov rdi, r12
        mov qword[rbp - 56], rsi
        mov rsi, qword[rbp - 64]
        mov qword[rbp - 72], r8
        call slice
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [exiflib_L_str_1]
        push 6
        pop rcx
        call starts
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 48]
        mov rsi, qword[rbp - 56]
        test eax, eax
        je exiflib_LBB0_21
        lea edx, [rbx + 9]
        add ecx, -8
        mov rdi, r12
        mov rsi, qword[rbp - 64]
        call slice
        lea rdi, [rbp - 104]
        mov rsi, rax
        xor ecx, ecx
        call tiff
        mov rdx, qword[rbp - 48]
        push 1
        pop rax
        mov rsi, qword[rbp - 56]
        movups xmm0, dqword[rbp - 104]
        movups xmm1, dqword[rbp - 88]
        movups dqword[r15 + 16], xmm1
        movups dqword[r15], xmm0
        cmp qword[r15], 0
        jne exiflib_LBB0_19
exiflib_LBB0_21:
        add r13d, edx
        add r13d, ebx
        inc r13d
        jmp exiflib_LBB0_4
exiflib_LBB0_6:
        xor ebx, ebx
exiflib_LBB0_20:
        mov eax, ebx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
exiflib_LBB0_19:
        mov ebx, eax
        jmp exiflib_LBB0_20
starts:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp ecx, esi
        ja exiflib_LBB1_5
        mov ecx, ecx
        xor eax, eax
exiflib_LBB1_2:
        mov rsi, rax
        cmp rcx, rax
        je exiflib_LBB1_4
        mov r8b, byte[rdi + rsi]
        lea rax, [rsi + 1]
        cmp r8b, byte[rdx + rsi]
        je exiflib_LBB1_2
exiflib_LBB1_4:
        xor eax, eax
        cmp rsi, rcx
        setae al
exiflib_LBB1_5:
        pop rbp
        ret
slice:
        push rbp
        mov rbp, rsp
        mov r8, -4294967296
        and r8, rsi
        test rdi, rdi
        sete al
        sub esi, edx
        setb r9b
        or r9b, al
        cmp ecx, esi
        seta sil
        or sil, r9b
        mov eax, edx
        add rax, rdi
        mov edx, ecx
        or rdx, r8
        xor ecx, ecx
        test sil, sil
        cmovne rax, rcx
        cmovne rdx, rcx
        pop rbp
        ret
tiff:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12, rdx
        mov rbx, rdi
        test r12d, -8
        je exiflib_LBB3_3
        mov r14d, ecx
        mov r15, rsi
        lea rdx, [exiflib_L_str_2]
        push 2
        pop rcx
        mov rdi, rsi
        mov rsi, r12
        call starts
        test eax, eax
        jne exiflib_LBB3_5
        lea rdx, [exiflib_L_str_3]
        push 2
        pop rcx
        mov rdi, r15
        mov rsi, r12
        call starts
        test eax, eax
        je exiflib_LBB3_3
exiflib_LBB3_5:
        mov r13b, byte[r15]
        xor esi, esi
        cmp r13b, 77
        sete sil
        lea rdi, [r15 + 4]
        call u32
        cmp r13b, 77
        jne exiflib_LBB3_7
        movzx ecx, word[r15 + 2]
        rol cx, 8
        movzx ecx, cx
        jmp exiflib_LBB3_8
exiflib_LBB3_7:
        movzx ecx, word[r15 + 2]
exiflib_LBB3_8:
        cmp ecx, 42
        setne cl
        cmp eax, 8
        setb dl
        or dl, cl
        cmp dl, 1
        jne exiflib_LBB3_9
exiflib_LBB3_3:
        xorps xmm0, xmm0
        movups dqword[rbx + 16], xmm0
        movups dqword[rbx], xmm0
        jmp exiflib_LBB3_4
exiflib_LBB3_9:
        mov ecx, r12d
        xor edx, edx
        cmp r13b, 77
        sete dl
        shl rdx, 32
        or rdx, rcx
        mov rdi, rbx
        mov rsi, r15
        mov ecx, eax
        mov r8d, r14d
        call directory
exiflib_LBB3_4:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
exif_get_child:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rbx, rsi
        test rsi, rsi
        je exiflib_LBB4_4
        mov rsi, rdi
        cmp edx, 34665
        je exiflib_LBB4_5
        cmp edx, 34853
        jne exiflib_LBB4_7
        push 3
        jmp exiflib_LBB4_6
exiflib_LBB4_4:
        xor eax, eax
        jmp exiflib_LBB4_12
exiflib_LBB4_5:
        push 1
exiflib_LBB4_6:
        pop rcx
        jmp exiflib_LBB4_8
exiflib_LBB4_7:
        xor ecx, ecx
        cmp edx, 40965
        sete cl
        add ecx, ecx
exiflib_LBB4_8:
        test rsi, rsi
        je exiflib_LBB4_10
        lea r14, [rbp - 48]
        mov rdi, r14
        call child
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rbx + 16], xmm1
        jmp exiflib_LBB4_11
exiflib_LBB4_10:
        xorps xmm0, xmm0
        movups dqword[rbx + 16], xmm0
exiflib_LBB4_11:
        movups dqword[rbx], xmm0
        xor eax, eax
        cmp qword[rbx], 0
        setne al
exiflib_LBB4_12:
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
child:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, ecx
        mov r15, rsi
        mov rbx, rdi
        mov rdi, rsi
        mov esi, edx
        call number
        test eax, eax
        je exiflib_LBB5_2
        mov rsi, qword[r15]
        mov rdx, qword[r15 + 8]
        mov rdi, rbx
        mov ecx, eax
        mov r8d, r14d
        call directory
        jmp exiflib_LBB5_3
exiflib_LBB5_2:
        xorps xmm0, xmm0
        movups dqword[rbx + 16], xmm0
        movups dqword[rbx], xmm0
exiflib_LBB5_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
exif_get_app2:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rbx, rsi
        test rsi, rsi
        je exiflib_LBB6_1
        mov rsi, rdi
        test rdi, rdi
        je exiflib_LBB6_4
        lea r14, [rbp - 48]
        mov rdi, r14
        call maker_note
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rbx + 16], xmm1
        jmp exiflib_LBB6_5
exiflib_LBB6_1:
        xor eax, eax
        jmp exiflib_LBB6_6
exiflib_LBB6_4:
        xorps xmm0, xmm0
        movups dqword[rbx + 16], xmm0
exiflib_LBB6_5:
        movups dqword[rbx], xmm0
        xor eax, eax
        cmp qword[rbx], 0
        setne al
exiflib_LBB6_6:
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
maker_note:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r12, rsi
        mov r13, rdi
        lea r14, [rbp - 112]
        push 1
        pop rcx
        mov rdi, r14
        mov edx, 34665
        call child
        lea rbx, [rbp - 80]
        mov rdi, rbx
        mov rsi, r12
        mov edx, 271
        call find
        mov rax, qword[rbx]
        mov qword[rbp - 48], rax
        mov rbx, qword[rbx + 8]
        lea r15, [rbp - 80]
        mov rdi, r15
        mov rsi, r14
        mov edx, 37500
        call find
        mov r14, qword[r15]
        test r14, r14
        je exiflib_LBB7_20
        mov r15, qword[rbp - 72]
        lea rdx, [exiflib_L_str_4]
        push 3
        pop rcx
        mov rdi, qword[rbp - 48]
        mov rsi, rbx
        call starts
        test eax, eax
        jne exiflib_LBB7_3
        lea rdx, [exiflib_L_str_5]
        push 3
        pop rcx
        mov rdi, qword[rbp - 48]
        mov rsi, rbx
        call starts
        test eax, eax
        je exiflib_LBB7_8
exiflib_LBB7_3:
        lea rdx, [exiflib_L_str_6]
        push 7
        pop rcx
        mov rdi, r14
        mov rsi, r15
        call starts
        cmp r15d, 10
        setae cl
        and cl, al
        cmp cl, 1
        jne exiflib_LBB7_5
        lea edx, [r15 - 10]
        mov rax, -4294967296
        and rax, r15
        add r14, 10
        or rdx, rax
        push 4
        pop rcx
        mov rdi, r13
        mov rsi, r14
        call tiff
        jmp exiflib_LBB7_21
exiflib_LBB7_5:
        lea rdx, [exiflib_L_str_7]
        push 6
        pop rcx
        mov rdi, r14
        mov rsi, r15
        call starts
        test eax, eax
        je exiflib_LBB7_7
        push 8
        pop rcx
        push 4
        jmp exiflib_LBB7_10
exiflib_LBB7_7:
        push 4
        jmp exiflib_LBB7_15
exiflib_LBB7_8:
        lea rdx, [exiflib_L_str_8]
        push 4
        pop rcx
        mov rdi, qword[rbp - 48]
        mov rsi, rbx
        call starts
        test eax, eax
        je exiflib_LBB7_12
        lea rdx, [exiflib_L_str_9]
        push 9
        pop rcx
        mov rdi, r14
        mov rsi, r15
        call starts
        test eax, eax
        push 12
        pop rcx
        cmove ecx, eax
        push 5
exiflib_LBB7_10:
        pop r8
        mov rdi, r13
        mov rsi, r14
        mov rdx, r15
        jmp exiflib_LBB7_17
exiflib_LBB7_12:
        lea rdx, [exiflib_L_str_10]
        push 4
        pop rcx
        mov rdi, qword[rbp - 48]
        mov rsi, rbx
        call starts
        test eax, eax
        jne exiflib_LBB7_14
        lea rdx, [exiflib_L_str_11]
        push 4
        pop rcx
        mov rdi, qword[rbp - 48]
        mov rsi, rbx
        call starts
        test eax, eax
        je exiflib_LBB7_18
exiflib_LBB7_14:
        push 7
exiflib_LBB7_15:
        pop r8
        mov rdi, r13
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
exiflib_LBB7_17:
        call directory
        jmp exiflib_LBB7_21
exiflib_LBB7_18:
        lea rdx, [exiflib_L_str_12]
        push 4
        pop rcx
        mov rdi, qword[rbp - 48]
        mov rsi, rbx
        call starts
        test eax, eax
        je exiflib_LBB7_20
        mov rsi, qword[r12]
        mov eax, dword[r12 + 12]
        shl rax, 32
        sub r14d, esi
        add r15d, r14d
        or r15, rax
        push 6
        pop r8
        mov rdi, r13
        mov rdx, r15
        mov ecx, r14d
        jmp exiflib_LBB7_17
exiflib_LBB7_20:
        xorps xmm0, xmm0
        movups dqword[r13 + 16], xmm0
        movups dqword[r13], xmm0
exiflib_LBB7_21:
        mov rax, r13
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
exif_get_thumbnail:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        xor r14d, r14d
        test rsi, rsi
        je exiflib_LBB8_6
        mov rbx, rsi
        mov r15, rdi
        xorps xmm0, xmm0
        movups dqword[rsi], xmm0
        test rdi, rdi
        je exiflib_LBB8_6
        lea r12, [rbp - 104]
        mov rdi, r12
        mov rsi, r15
        call maker_note
        lea r13, [rbp - 72]
        push 17
        pop rdx
        xor r14d, r14d
        mov rdi, r13
        mov rsi, r12
        xor ecx, ecx
        call child
        mov rdi, r13
        call thumbnail
        mov qword[rbx], rax
        mov qword[rbx + 8], rdx
        test rax, rax
        je exiflib_LBB8_4
        push 1
        pop r14
        jmp exiflib_LBB8_6
exiflib_LBB8_4:
        mov ecx, dword[r15 + 24]
        test ecx, ecx
        je exiflib_LBB8_6
        mov rsi, qword[r15]
        mov rdx, qword[r15 + 8]
        lea r14, [rbp - 72]
        mov rdi, r14
        xor r8d, r8d
        call directory
        mov rdi, r14
        call thumbnail
        mov qword[rbx], rax
        mov qword[rbx + 8], rdx
        xor r14d, r14d
        test rax, rax
        setne r14b
exiflib_LBB8_6:
        mov eax, r14d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
thumbnail:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov esi, 513
        call number
        mov r14d, eax
        mov rdi, rbx
        mov esi, 514
        call number
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 8]
        mov edx, r14d
        mov ecx, eax
        call slice
        mov rbx, rax
        mov r14, rdx
        lea rdx, [exiflib_L_str]
        push 2
        pop rcx
        mov rdi, rax
        mov rsi, r14
        call starts
        xor ecx, ecx
        test eax, eax
        cmove rbx, rcx
        cmove r14, rcx
        mov rax, rbx
        mov rdx, r14
        pop rbx
        pop r14
        pop rbp
        ret
directory:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r13d, r8d
        mov r14d, ecx
        mov r15, rdx
        mov r12, rsi
        mov rbx, rdi
        push 2
        pop rcx
        mov rdi, rsi
        mov rsi, rdx
        mov edx, r14d
        call slice
        test rax, rax
        je exiflib_LBB10_1
        mov rsi, r15
        shr rsi, 32
        jne exiflib_LBB10_4
        movzx edi, word[rax]
        jmp exiflib_LBB10_6
exiflib_LBB10_4:
        movzx eax, word[rax]
        rol ax, 8
        movzx edi, ax
exiflib_LBB10_6:
        mov eax, r15d
        sub eax, r14d
        add eax, -2
        push 12
        pop rcx
        xor edx, edx
        div ecx
        cmp edi, eax
        jbe exiflib_LBB10_7
exiflib_LBB10_1:
        xorps xmm0, xmm0
        movups dqword[rbx + 16], xmm0
        movups dqword[rbx], xmm0
        jmp exiflib_LBB10_2
exiflib_LBB10_7:
        mov qword[rbp - 56], rsi
        mov dword[rbp - 44], r13d
        imul eax, edi, 12
        mov r13d, r14d
        add r13d, 2
        lea edx, [rax + r14]
        add edx, 2
        push 4
        pop rcx
        mov r14d, edi
        mov rdi, r12
        mov rsi, r15
        call slice
        xor ecx, ecx
        mov qword[rbx], r12
        mov qword[rbx + 8], r15
        mov dword[rbx + 16], r13d
        mov dword[rbx + 20], r14d
        test rax, rax
        je exiflib_LBB10_9
        mov rdi, rax
        mov rsi, qword[rbp - 56]
        call u32
        mov ecx, eax
exiflib_LBB10_9:
        mov dword[rbx + 24], ecx
        mov eax, dword[rbp - 44]
        mov dword[rbx + 28], eax
exiflib_LBB10_2:
        mov rax, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
exif_get_tag:
        mov r8d, esi
        mov rsi, rdi
        test rdx, rdx
        sete dil
        test ecx, ecx
        sete r9b
        xor eax, eax
        or r9b, dil
        jne exiflib_LBB11_63
        mov byte[rdx], 0
        test rsi, rsi
        sete dil
        test r8d, r8d
        sete r9b
        or r9b, dil
        jne exiflib_LBB11_63
        cmp r8d, dword[rsi + 20]
        ja exiflib_LBB11_63
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov qword[rbp - 56], rdx
        dec ecx
        mov dword[rbp - 44], ecx
        mov r12d, dword[rsi + 28]
        dec r8d
        lea rbx, [rbp - 120]
        mov rdi, rbx
        mov edx, r8d
        call entry
        mov rax, rbx
        mov rbx, qword[rbx]
        mov r14d, dword[rax + 12]
        mov r15d, dword[rax + 16]
        mov r13d, dword[rax + 20]
        mov eax, dword[rax + 24]
        mov dword[rbp - 60], eax
        and dword[rbp - 48], 0
        lea rsi, [tags]
exiflib_LBB11_4:
        movzx eax, byte[rsi]
        cmp eax, 255
        je exiflib_LBB11_9
        cmp r12d, eax
        jne exiflib_LBB11_7
        movzx eax, word[rsi + 1]
        rol ax, 8
        movzx eax, ax
        cmp eax, r15d
        je exiflib_LBB11_10
exiflib_LBB11_7:
        add rsi, 3
        mov rax, rsi
exiflib_LBB11_8:
        lea rsi, [rax + 1]
        cmp byte[rax], 0
        mov rax, rsi
        jne exiflib_LBB11_8
        jmp exiflib_LBB11_4
exiflib_LBB11_9:
        lea rsi, [exiflib_L_str_13]
        lea r12, [rbp - 56]
        mov rdi, r12
        call append
        push 4
        pop rdx
        mov rdi, r12
        mov esi, r15d
        call hex
        jmp exiflib_LBB11_11
exiflib_LBB11_10:
        add rsi, 3
        lea rdi, [rbp - 56]
        call append
exiflib_LBB11_11:
        lea rsi, [exiflib_L_str_14]
        lea rdi, [rbp - 56]
        call append
        test rbx, rbx
        mov r15d, dword[rbp - 60]
        je exiflib_LBB11_61
        cmp r13d, 7
        lea rax, [exiflib_L_str_16]
        lea rcx, [exiflib_L_str_17]
        cmove rcx, rax
        mov qword[rbp - 88], rcx
        xor eax, eax
        xor ecx, ecx
        test r14d, r14d
        setne al
        sete cl
        shl ecx, 2
        mov qword[rbp - 72], rcx
        shl eax, 2
        mov qword[rbp - 80], rax
        xor edi, edi
exiflib_LBB11_13:
        cmp edi, r15d
        je exiflib_LBB11_62
        mov eax, dword[rbp - 48]
        cmp eax, dword[rbp - 44]
        jae exiflib_LBB11_62
        cmp r13d, 2
        setne al
        test edi, edi
        setne cl
        and cl, al
        cmp cl, 1
        mov r12d, edi
        jne exiflib_LBB11_17
        lea rdi, [rbp - 56]
        mov rsi, qword[rbp - 88]
        call append
        mov edi, r12d
exiflib_LBB11_17:
        cmp r13d, 1
        je exiflib_LBB11_50
        cmp r13d, 2
        je exiflib_LBB11_41
        cmp r13d, 3
        je exiflib_LBB11_39
        cmp r13d, 4
        je exiflib_LBB11_38
        cmp r13d, 5
        je exiflib_LBB11_30
        cmp r13d, 6
        je exiflib_LBB11_53
        cmp r13d, 7
        je exiflib_LBB11_47
        cmp r13d, 8
        je exiflib_LBB11_51
        cmp r13d, 9
        je exiflib_LBB11_48
        cmp r13d, 13
        je exiflib_LBB11_38
        cmp r13d, 11
        je exiflib_LBB11_46
        cmp r13d, 12
        je exiflib_LBB11_45
        cmp r13d, 10
        mov edi, r12d
        jne exiflib_LBB11_60
exiflib_LBB11_30:
        xor r15d, r15d
exiflib_LBB11_31:
        test r15d, r15d
        je exiflib_LBB11_36
        cmp r15d, 2
        je exiflib_LBB11_37
        mov ecx, dword[rbp - 48]
        mov rax, qword[rbp - 56]
        cmp ecx, dword[rbp - 44]
        jae exiflib_LBB11_35
        mov edx, ecx
        inc edx
        mov dword[rbp - 48], edx
        mov byte[rax + rcx], 47
        mov ecx, edx
exiflib_LBB11_35:
        mov ecx, ecx
        mov byte[rax + rcx], 0
exiflib_LBB11_36:
        mov rdi, rbx
        mov esi, r14d
        call u32
        cmp r13d, 10
        cdqe
        mov esi, eax
        cmove rsi, rax
        lea rdi, [rbp - 56]
        call decimal
        mov edi, r12d
        add rbx, 4
        inc r15d
        jmp exiflib_LBB11_31
exiflib_LBB11_37:
        mov r15d, dword[rbp - 60]
        jmp exiflib_LBB11_60
exiflib_LBB11_38:
        mov rdi, rbx
        mov esi, r14d
        call u32
        mov esi, eax
        jmp exiflib_LBB11_49
exiflib_LBB11_39:
        test r14d, r14d
        je exiflib_LBB11_55
        movzx eax, word[rbx]
        rol ax, 8
        movzx esi, ax
        jmp exiflib_LBB11_58
exiflib_LBB11_41:
        mov dl, byte[rbx]
        test dl, dl
        je exiflib_LBB11_62
        mov ecx, dword[rbp - 48]
        mov rax, qword[rbp - 56]
        cmp ecx, dword[rbp - 44]
        jae exiflib_LBB11_44
        movzx esi, dl
        cmp dl, 33
        push 32
        pop rdx
        cmovb esi, edx
        mov edx, ecx
        inc edx
        mov dword[rbp - 48], edx
        mov byte[rax + rcx], sil
        mov ecx, edx
exiflib_LBB11_44:
        mov ecx, ecx
        mov byte[rax + rcx], 0
        inc rbx
        jmp exiflib_LBB11_60
exiflib_LBB11_45:
        mov rax, qword[rbp - 72]
        lea rdi, [rbx + rax]
        mov esi, r14d
        call u32
        shl rax, 32
        mov r15, rax
        mov rax, qword[rbp - 80]
        lea rdi, [rbx + rax]
        mov esi, r14d
        call u32
        mov eax, eax
        or rax, r15
        mov r15d, dword[rbp - 60]
        movq xmm0, rax
        lea rdi, [rbp - 56]
        call real
        add rbx, 8
        jmp exiflib_LBB11_59
exiflib_LBB11_46:
        mov rdi, rbx
        mov esi, r14d
        call u32
        movd xmm0, eax
        cvtss2sd xmm0, xmm0
        lea rdi, [rbp - 56]
        call real
        add rbx, 4
        jmp exiflib_LBB11_59
exiflib_LBB11_47:
        movzx esi, byte[rbx]
        inc rbx
        lea rdi, [rbp - 56]
        push 2
        pop rdx
        call hex
        jmp exiflib_LBB11_59
exiflib_LBB11_48:
        mov rdi, rbx
        mov esi, r14d
        call u32
        movsxd rsi, eax
exiflib_LBB11_49:
        lea rdi, [rbp - 56]
        call decimal
        mov edi, r12d
        add rbx, 4
        jmp exiflib_LBB11_60
exiflib_LBB11_50:
        movzx esi, byte[rbx]
        jmp exiflib_LBB11_54
exiflib_LBB11_51:
        test r14d, r14d
        je exiflib_LBB11_56
        movzx eax, word[rbx]
        rol ax, 8
        movzx eax, ax
        jmp exiflib_LBB11_57
exiflib_LBB11_53:
        movsx rsi, byte[rbx]
exiflib_LBB11_54:
        inc rbx
        lea rdi, [rbp - 56]
        call decimal
        jmp exiflib_LBB11_59
exiflib_LBB11_55:
        movzx esi, word[rbx]
        jmp exiflib_LBB11_58
exiflib_LBB11_56:
        movzx eax, word[rbx]
exiflib_LBB11_57:
        movsx rsi, ax
exiflib_LBB11_58:
        lea rdi, [rbp - 56]
        call decimal
        add rbx, 2
exiflib_LBB11_59:
        mov edi, r12d
exiflib_LBB11_60:
        inc edi
        jmp exiflib_LBB11_13
exiflib_LBB11_61:
        lea rsi, [exiflib_L_str_15]
        lea rdi, [rbp - 56]
        call append
exiflib_LBB11_62:
        mov eax, dword[rbp - 48]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
exiflib_LBB11_63:
        ret
entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        cmp edx, dword[rsi + 20]
        jae exiflib_LBB12_1
        mov r14, rsi
        imul ecx, edx, 12
        add ecx, dword[rsi + 16]
        mov rax, qword[rsi]
        mov qword[rbp - 56], rax
        lea r15, [rcx + rax]
        mov r12d, dword[rsi + 12]
        test r12d, r12d
        mov qword[rbp - 48], rcx
        je exiflib_LBB12_4
        movzx eax, word[r15 + 2]
        rol ax, 8
        movzx r13d, ax
        jmp exiflib_LBB12_5
exiflib_LBB12_1:
        xorps xmm0, xmm0
        movups dqword[rbx + 16], xmm0
        movups dqword[rbx], xmm0
exiflib_LBB12_15:
        mov rax, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
exiflib_LBB12_4:
        movzx r13d, word[r15 + 2]
exiflib_LBB12_5:
        lea rdi, [r15 + 4]
        mov esi, r12d
        call u32
        mov esi, r12d
        mov r12d, eax
        xorps xmm0, xmm0
        movups dqword[rbx], xmm0
        test esi, esi
        je exiflib_LBB12_7
        movzx eax, word[r15]
        rol ax, 8
        movzx eax, ax
        jmp exiflib_LBB12_8
exiflib_LBB12_7:
        movzx eax, word[r15]
exiflib_LBB12_8:
        mov dword[rbx + 16], eax
        mov dword[rbx + 20], r13d
        mov dword[rbx + 24], r12d
        and dword[rbx + 28], 0
        lea eax, [r13 - 1]
        cmp eax, 12
        ja exiflib_LBB12_15
        test r12d, r12d
        je exiflib_LBB12_15
        mov ecx, r13d
        mov eax, dword[r14 + 8]
        lea rdx, [entry.size]
        movzx ecx, byte[rcx + rdx]
        xor edx, edx
        div ecx
        cmp r12d, eax
        ja exiflib_LBB12_15
        imul r12d, ecx
        cmp r12d, 5
        jb exiflib_LBB12_13
        add r15, 8
        mov rdi, r15
        call u32
        mov edx, eax
        jmp exiflib_LBB12_14
exiflib_LBB12_13:
        mov rdx, qword[rbp - 48]
        add edx, 8
exiflib_LBB12_14:
        mov rsi, qword[r14 + 8]
        mov rdi, qword[rbp - 56]
        mov ecx, r12d
        call slice
        mov qword[rbx], rax
        mov qword[rbx + 8], rdx
        jmp exiflib_LBB12_15
exif_get_tag_id:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 44], ecx
        mov qword[rbp - 56], rdx
        mov r15, rdi
        test rdi, rdi
        je exiflib_LBB13_1
        mov r12d, esi
        mov r14d, dword[r15 + 20]
        lea rbx, [rbp - 88]
        xor r13d, r13d
exiflib_LBB13_3:
        cmp r14d, r13d
        je exiflib_LBB13_1
        mov rdi, rbx
        mov rsi, r15
        mov edx, r13d
        call entry
        inc r13d
        cmp dword[rbp - 72], r12d
        jne exiflib_LBB13_3
        jmp exiflib_LBB13_5
exiflib_LBB13_1:
        xor r13d, r13d
exiflib_LBB13_5:
        mov rdi, r15
        mov esi, r13d
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rbp - 44]
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp exif_get_tag
u32:
        push rbp
        mov rbp, rsp
        test esi, esi
        je exiflib_LBB14_2
        movzx eax, word[rdi]
        movzx edx, word[rdi + 2]
        rol ax, 8
        movzx ecx, ax
        rol dx, 8
        movzx eax, dx
        jmp exiflib_LBB14_3
exiflib_LBB14_2:
        movzx ecx, word[rdi]
        movzx eax, word[rdi + 2]
exiflib_LBB14_3:
        mov edx, ecx
        shl edx, 16
        or edx, eax
        shl eax, 16
        or eax, ecx
        test esi, esi
        cmovne eax, edx
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        mov edx, esi
        mov rsi, rdi
        lea rbx, [rbp - 40]
        mov rdi, rbx
        call find
        mov rdi, qword[rbx]
        xor eax, eax
        test rdi, rdi
        je exiflib_LBB15_9
        cmp dword[rbp - 16], 1
        jne exiflib_LBB15_9
        mov ecx, dword[rbp - 20]
        cmp ecx, 13
        je exiflib_LBB15_7
        cmp ecx, 4
        je exiflib_LBB15_7
        cmp ecx, 3
        jne exiflib_LBB15_9
        cmp dword[rbp - 28], 0
        je exiflib_LBB15_8
        movzx eax, word[rdi]
        rol ax, 8
        movzx eax, ax
        jmp exiflib_LBB15_9
exiflib_LBB15_7:
        mov esi, dword[rbp - 28]
        add rsp, 40
        pop rbx
        pop rbp
        jmp u32
exiflib_LBB15_8:
        movzx eax, word[rdi]
exiflib_LBB15_9:
        add rsp, 40
        pop rbx
        pop rbp
        ret
find:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edx
        mov r15, rsi
        mov rbx, rdi
        mov r13d, dword[rsi + 20]
        xor r12d, r12d
exiflib_LBB16_1:
        cmp r13d, r12d
        je exiflib_LBB16_3
        mov rdi, rbx
        mov rsi, r15
        mov edx, r12d
        call entry
        inc r12d
        cmp dword[rbx + 16], r14d
        jne exiflib_LBB16_1
        jmp exiflib_LBB16_4
exiflib_LBB16_3:
        xorps xmm0, xmm0
        movups dqword[rbx + 16], xmm0
        movups dqword[rbx], xmm0
exiflib_LBB16_4:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
append:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
exiflib_LBB17_1:
        movsx esi, byte[rbx]
        test esi, esi
        je exiflib_LBB17_3
        inc rbx
        mov rdi, r14
        call put
        jmp exiflib_LBB17_1
exiflib_LBB17_3:
        pop rbx
        pop r14
        pop rbp
        ret
hex:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14, rdi
        lea r15d, [4*rdx - 4]
        lea r12, [exiflib_L_str_18]
exiflib_LBB18_1:
        cmp r15d, -4
        je exiflib_LBB18_3
        mov eax, ebx
        mov ecx, r15d
        shr eax, cl
        and eax, 15
        movsx esi, byte[rax + r12]
        mov rdi, r14
        call put
        add r15d, -4
        jmp exiflib_LBB18_1
exiflib_LBB18_3:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
decimal:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov r14, rsi
        mov rbx, rdi
        test rsi, rsi
        jns exiflib_LBB19_2
        push 45
        pop rsi
        mov rdi, rbx
        call put
        neg r14
exiflib_LBB19_2:
        xor ecx, ecx
        push 10
        pop rsi
exiflib_LBB19_3:
        mov rax, r14
        xor edx, edx
        div rsi
        or dl, 48
        mov byte[rbp + rcx - 48], dl
        inc rcx
        cmp r14, 9
        mov r14, rax
        ja exiflib_LBB19_3
        movsxd rax, ecx
        mov r14, rax
exiflib_LBB19_5:
        sub r14, 1
        jb exiflib_LBB19_7
        movsx esi, byte[rbp + rax - 49]
        mov rdi, rbx
        call put
        mov rax, r14
        jmp exiflib_LBB19_5
exiflib_LBB19_7:
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
put:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 8]
        cmp eax, dword[rdi + 12]
        jae exiflib_LBB20_2
        mov rcx, qword[rdi]
        mov edx, eax
        inc edx
        mov dword[rdi + 8], edx
        mov byte[rcx + rax], sil
        mov eax, dword[rdi + 8]
exiflib_LBB20_2:
        mov rcx, qword[rdi]
        mov eax, eax
        mov byte[rcx + rax], 0
        pop rbp
        ret
        align 16
exiflib_LCPI21_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
exiflib_LCPI21_1:
        dq 0x412e848000000000
exiflib_LCPI21_2:
        dq 0x4024000000000000
exiflib_LCPI21_3:
        dq 0x3f50624dd2f1a9fc
exiflib_LCPI21_4:
        dq 0x3fe0000000000000
real:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        ucomisd xmm0, xmm0
        jp exiflib_LBB21_1
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe exiflib_LBB21_5
        push 45
        pop rsi
        mov rdi, rbx
        movapd dqword[rbp - 64], xmm0
        call put
        movapd xmm0, dqword[rbp - 64]
        xorpd xmm0, dqword[exiflib_LCPI21_0]
exiflib_LBB21_5:
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jne exiflib_LBB21_7
        lea rsi, [exiflib_L_str_20]
exiflib_LBB21_2:
        mov rdi, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp append
exiflib_LBB21_7:
        xor r12d, r12d
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jbe exiflib_LBB21_13
        xor r12d, r12d
        movsd xmm1, qword[exiflib_LCPI21_1]
        movsd xmm2, qword[exiflib_LCPI21_2]
exiflib_LBB21_9:
        ucomisd xmm0, xmm1
        jb exiflib_LBB21_10
        divsd xmm0, xmm2
        inc r12d
        jmp exiflib_LBB21_9
exiflib_LBB21_10:
        movsd xmm1, qword[exiflib_LCPI21_3]
exiflib_LBB21_11:
        ucomisd xmm1, xmm0
        jbe exiflib_LBB21_13
        mulsd xmm0, xmm2
        dec r12d
        jmp exiflib_LBB21_11
exiflib_LBB21_13:
        mulsd xmm0, qword[exiflib_LCPI21_1]
        addsd xmm0, qword[exiflib_LCPI21_4]
        cvttsd2si rax, xmm0
        mov ecx, 1000000
        cqo
        idiv rcx
        mov r14, rdx
        mov rdi, rbx
        mov rsi, rax
        call decimal
        test r14, r14
        je exiflib_LBB21_15
        push 46
        pop rsi
        mov rdi, rbx
        call put
exiflib_LBB21_15:
        mov r15d, 100000
        push 10
        pop r13
exiflib_LBB21_16:
        test r14, r14
        je exiflib_LBB21_18
        test r15d, r15d
        je exiflib_LBB21_18
        movsxd rcx, r15d
        mov rax, r14
        cqo
        idiv rcx
        lea esi, [rax + 48]
        mov r14, rdx
        mov rdi, rbx
        call put
        mov eax, r15d
        cdq
        idiv r13d
        mov r15d, eax
        jmp exiflib_LBB21_16
exiflib_LBB21_18:
        test r12d, r12d
        je exiflib_LBB21_19
        push 101
        pop rsi
        mov rdi, rbx
        call put
        movsxd rsi, r12d
        mov rdi, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp decimal
exiflib_LBB21_19:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
exiflib_LBB21_1:
        lea rsi, [exiflib_L_str_19]
        jmp exiflib_LBB21_2
exiflib_L_str:
        db 255,216,0
exiflib_L_str_1:
        db 69,120,105,102,0,0,0
exiflib_L_str_2:
        db 73,73,0
exiflib_L_str_3:
        db 77,77,0
exiflib_L_str_4:
        db 78,73,75,0
exiflib_L_str_5:
        db 78,105,107,0
exiflib_L_str_6:
        db 78,105,107,111,110,0,2,0
exiflib_L_str_7:
        db 78,105,107,111,110,0,0
exiflib_L_str_8:
        db 80,97,110,97,0
exiflib_L_str_9:
        db 80,97,110,97,115,111,110,105,99,0
exiflib_L_str_10:
        db 83,65,77,83,0
exiflib_L_str_11:
        db 115,97,109,115,0
exiflib_L_str_12:
        db 67,97,110,111,0
exiflib_L_str_13:
        db 84,97,103,32,48,120,0
exiflib_L_str_14:
        db 58,32,0
exiflib_L_str_15:
        db 91,105,110,118,97,108,105,100,93,0
exiflib_L_str_16:
        db 32,0
exiflib_L_str_17:
        db 44,32,0
exiflib_L_str_18:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
exiflib_L_str_19:
        db 78,97,78,0
exiflib_L_str_20:
        db 73,110,102,0
entry.size:
        db 0,1,1,2,4,8,1,1,2,4,8,4,8,4
