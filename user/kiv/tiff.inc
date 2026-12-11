; Generated native x86-64 assembly.
k64_tiff_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 520
        mov r12d, r9d
        mov r13d, r8d
        mov rbx, rcx
        mov r14, rdx
        mov r15, rsi
        call k64_read_image_file
        test rax, rax
        je tiff_LBB0_16
        mov rsi, rax
        mov dword[rbp - 72], r13d
        mov dword[rbp - 48], r12d
        mov qword[rbp - 224], rbx
        lea rdx, [rbp - 544]
        push 80
        pop rcx
        xor eax, eax
        mov rdi, rdx
        rep stosd
        mov qword[rbp - 184], rsi
        mov qword[rbp - 192], r14
        lea r12, [rsi + r14]
        mov qword[rdx - 16], r12
        mov qword[rdx - 8], r15
        mov qword[rbp - 64], r15
        cmp r15, 8
        jb tiff_LBB0_15
        movzx eax, byte[r12]
        cmp eax, 77
        je tiff_LBB0_6
        cmp eax, 73
        jne tiff_LBB0_15
        cmp byte[r12 + 1], 73
        jne tiff_LBB0_15
        movzx eax, word[r12 + 2]
        mov dword[rbp - 56], 0
        mov dword[rbp - 88], 0
        jmp tiff_LBB0_8
tiff_LBB0_6:
        cmp byte[r12 + 1], 77
        jne tiff_LBB0_15
        push 1
        pop rax
        mov dword[rbp - 56], eax
        mov dword[rbp - 544], 1
        movzx eax, word[r12 + 2]
        rol ax, 8
        mov cl, 1
        mov dword[rbp - 88], ecx
tiff_LBB0_8:
        cmp ax, 42
        jne tiff_LBB0_15
        lea rdi, [r12 + 4]
        mov esi, dword[rbp - 56]
        call tiff_dword
        mov eax, eax
        mov rcx, qword[rbp - 64]
        sub rcx, rax
        setb dl
        cmp rcx, 2
        setb sil
        or sil, dl
        jne tiff_LBB0_15
        cmp eax, 8
        jb tiff_LBB0_15
        cmp byte[rbp - 88], 0
        je tiff_LBB0_13
        movzx edx, word[r12 + rax]
        rol dx, 8
        jmp tiff_LBB0_14
tiff_LBB0_13:
        movzx edx, word[r12 + rax]
tiff_LBB0_14:
        movzx edx, dx
        mov rsi, rdx
        imul rdx, rdx, 12
        add rdx, 6
        cmp rdx, rcx
        jbe tiff_LBB0_18
tiff_LBB0_15:
        mov rdi, qword[rbp - 192]
        call k64_image_resize
tiff_LBB0_16:
        push -1
        pop rax
tiff_LBB0_17:
        add rsp, 520
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tiff_LBB0_18:
        add rax, qword[rbp - 192]
        mov rcx, qword[rbp - 184]
        lea rdi, [rcx + rax]
        add rdi, 10
        mov rcx, rsi
tiff_LBB0_19:
        sub ecx, 1
        jb tiff_LBB0_68
        cmp byte[rbp - 88], 0
        je tiff_LBB0_22
        movzx eax, word[rdi - 8]
        rol ax, 8
        jmp tiff_LBB0_23
tiff_LBB0_22:
        movzx eax, word[rdi - 8]
tiff_LBB0_23:
        cmp ax, 256
        mov qword[rbp - 104], rcx
        je tiff_LBB0_46
        movzx eax, ax
        cmp eax, 339
        je tiff_LBB0_40
        cmp eax, 258
        je tiff_LBB0_52
        cmp eax, 259
        je tiff_LBB0_43
        cmp eax, 262
        je tiff_LBB0_41
        cmp eax, 266
        je tiff_LBB0_42
        cmp eax, 273
        je tiff_LBB0_54
        cmp eax, 274
        je tiff_LBB0_53
        cmp eax, 277
        je tiff_LBB0_45
        cmp eax, 278
        je tiff_LBB0_51
        cmp eax, 279
        je tiff_LBB0_49
        cmp eax, 284
        je tiff_LBB0_50
        cmp eax, 317
        je tiff_LBB0_48
        cmp eax, 320
        je tiff_LBB0_44
        cmp eax, 338
        je tiff_LBB0_47
        cmp eax, 257
        jne tiff_LBB0_67
        push 1
        jmp tiff_LBB0_55
tiff_LBB0_40:
        push 15
        jmp tiff_LBB0_55
tiff_LBB0_41:
        push 4
        jmp tiff_LBB0_55
tiff_LBB0_42:
        push 5
        jmp tiff_LBB0_55
tiff_LBB0_43:
        push 3
        jmp tiff_LBB0_55
tiff_LBB0_44:
        push 13
        jmp tiff_LBB0_55
tiff_LBB0_45:
        push 8
        jmp tiff_LBB0_55
tiff_LBB0_46:
        xor r14d, r14d
        jmp tiff_LBB0_56
tiff_LBB0_47:
        push 14
        jmp tiff_LBB0_55
tiff_LBB0_48:
        push 12
        jmp tiff_LBB0_55
tiff_LBB0_49:
        push 10
        jmp tiff_LBB0_55
tiff_LBB0_50:
        push 11
        jmp tiff_LBB0_55
tiff_LBB0_51:
        push 9
        jmp tiff_LBB0_55
tiff_LBB0_52:
        push 2
        jmp tiff_LBB0_55
tiff_LBB0_53:
        push 7
        jmp tiff_LBB0_55
tiff_LBB0_54:
        push 6
tiff_LBB0_55:
        pop r14
tiff_LBB0_56:
        cmp byte[rbp - 88], 0
        je tiff_LBB0_58
        movzx r13d, word[rdi - 6]
        rol r13w, 8
        jmp tiff_LBB0_59
tiff_LBB0_58:
        movzx r13d, word[rdi - 6]
tiff_LBB0_59:
        mov qword[rbp - 80], rdi
        add rdi, -4
        mov esi, dword[rbp - 56]
        call tiff_dword
        mov r15d, eax
        shl r14d, 4
        lea rax, [rbp - 536]
        cmp qword[rax + r14], 0
        jne tiff_LBB0_15
        test r15d, r15d
        je tiff_LBB0_15
        lea eax, [r13 - 5]
        cmp ax, -2
        jb tiff_LBB0_15
        xor ebx, ebx
        cmp r13w, 3
        sete al
        setne dl
        mov r13d, r15d
        mov cl, 2
        sub cl, al
        shl r13, cl
        mov rdi, qword[rbp - 80]
        mov rax, rdi
        cmp r13, 5
        jb tiff_LBB0_66
        mov byte[rbp - 96], dl
        mov esi, dword[rbp - 56]
        call tiff_dword
        mov eax, eax
        mov rcx, qword[rbp - 64]
        sub rcx, rax
        jb tiff_LBB0_15
        cmp r13, rcx
        ja tiff_LBB0_15
        add rax, r12
        mov rdi, qword[rbp - 80]
        mov dl, byte[rbp - 96]
tiff_LBB0_66:
        lea rcx, [rbp - 536]
        add r14, rcx
        mov bl, dl
        lea ecx, [2*rbx + 2]
        mov qword[r14], rax
        mov dword[r14 + 8], r15d
        mov dword[r14 + 12], ecx
        mov rcx, qword[rbp - 104]
tiff_LBB0_67:
        add rdi, 12
        jmp tiff_LBB0_19
tiff_LBB0_68:
        lea r14, [rbp - 560]
        mov rdi, r14
        xor esi, esi
        xor edx, edx
        call tiff_scalar
        mov r15d, eax
        mov dword[r14 + 280], eax
        push 1
        pop rbx
        mov rdi, r14
        mov esi, ebx
        xor edx, edx
        call tiff_scalar
        mov r12d, eax
        mov dword[r14 + 284], eax
        push 8
        pop rsi
        mov rdi, r14
        mov edx, ebx
        call tiff_scalar
        mov qword[rbp - 96], rax
        mov dword[r14 + 308], eax
        push 4
        pop rsi
        push -1
        pop rdx
        mov rdi, r14
        call tiff_scalar
        mov dword[rbp - 104], eax
        mov dword[r14 + 296], eax
        push 3
        pop rsi
        mov rdi, r14
        mov edx, ebx
        call tiff_scalar
        mov dword[rbp - 112], eax
        mov dword[r14 + 292], eax
        push 11
        pop rsi
        mov rdi, r14
        mov edx, ebx
        call tiff_scalar
        mov qword[rbp - 160], rax
        mov dword[r14 + 316], eax
        push 5
        pop rsi
        mov rdi, r14
        mov edx, ebx
        call tiff_scalar
        mov dword[rbp - 132], eax
        mov dword[r14 + 300], eax
        push 12
        pop rsi
        mov rdi, r14
        mov edx, ebx
        call tiff_scalar
        mov qword[rbp - 152], rax
        mov dword[r14 + 320], eax
        push 7
        pop rsi
        mov rdi, r14
        mov r13d, ebx
        mov edx, ebx
        call tiff_scalar
        mov ebx, eax
        mov dword[r14 + 304], eax
        push 9
        pop rsi
        mov rdi, r14
        mov qword[rbp - 56], r12
        mov edx, r12d
        call tiff_scalar
        mov dword[rbp - 88], eax
        mov dword[r14 + 312], eax
        push 14
        pop rsi
        mov rdi, r14
        xor edx, edx
        call tiff_scalar
        mov dword[r14 + 324], eax
        mov qword[rbp - 80], r15
        test r15d, r15d
        je tiff_LBB0_15
        mov r8d, eax
        mov ecx, dword[rbp - 72]
        mov rdx, qword[rbp - 80]
        cmp edx, ecx
        seta al
        mov rsi, qword[rbp - 56]
        lea edi, [rsi - 1]
        mov dword[rbp - 144], edi
        cmp edi, ecx
        setae cl
        mov edx, edx
        mov r15d, esi
        imul r15, rdx
        mov edx, dword[rbp - 48]
        cmp r15, rdx
        seta dl
        or cl, al
        cmp dword[rbp - 88], 0
        sete al
        or al, cl
        or al, dl
        jne tiff_LBB0_15
        cmp dword[rbp - 384], 2
        setae al
        cmp dword[rbp - 104], 4
        setae cl
        or cl, al
        jne tiff_LBB0_15
        mov rax, qword[rbp - 96]
        add eax, -5
        cmp eax, -4
        setb al
        cmp r8d, 3
        setae cl
        add ebx, -9
        cmp ebx, -8
        setb dl
        or dl, al
        mov rax, qword[rbp - 160]
        add eax, -3
        cmp eax, -2
        setb al
        or al, cl
        or al, dl
        jne tiff_LBB0_15
        mov ecx, dword[rbp - 132]
        cmp ecx, 1
        jne tiff_LBB0_77
        mov rax, qword[rbp - 152]
        dec eax
        cmp eax, 1
        ja tiff_LBB0_15
        cmp dword[rbp - 112], 5
        ja tiff_LBB0_76
        push 38
        pop rax
        mov ecx, dword[rbp - 112]
        bt eax, ecx
        jb tiff_LBB0_78
tiff_LBB0_76:
        cmp dword[rbp - 112], 32773
        jne tiff_LBB0_15
        jmp tiff_LBB0_78
tiff_LBB0_77:
        mov eax, dword[rbp - 112]
        xor eax, 2
        xor ecx, 2
        or ecx, eax
        sete al
        mov rcx, qword[rbp - 152]
        dec ecx
        cmp ecx, 2
        setb cl
        test al, cl
        je tiff_LBB0_15
tiff_LBB0_78:
        mov r12d, dword[rbp - 496]
        mov eax, r13d
        test r12d, r12d
        mov dword[rbp - 72], r8d
        je tiff_LBB0_81
        cmp r12d, dword[rbp - 96]
        jne tiff_LBB0_15
        lea rdi, [rbp - 560]
        push 2
        pop rsi
        xor edx, edx
        call tiff_value
tiff_LBB0_81:
        mov dword[rbp - 48], eax
        mov dword[r14 + 288], eax
tiff_LBB0_82:
        cmp r13d, r12d
        jae tiff_LBB0_84
        mov rdi, r14
        push 2
        pop rsi
        mov edx, r13d
        call tiff_value
        inc r13d
        cmp eax, dword[rbp - 48]
        jne tiff_LBB0_15
        jmp tiff_LBB0_82
tiff_LBB0_84:
        mov r12d, dword[rbp - 288]
        test r12d, r12d
        sete al
        cmp r12d, dword[rbp - 96]
        sete cl
        or cl, al
        cmp cl, 1
        jne tiff_LBB0_15
        xor r14d, r14d
        lea rbx, [rbp - 560]
        push 15
        pop r13
tiff_LBB0_86:
        cmp r12d, r14d
        je tiff_LBB0_88
        mov rdi, rbx
        mov esi, r13d
        mov edx, r14d
        call tiff_value
        inc r14d
        cmp eax, 1
        jne tiff_LBB0_15
        jmp tiff_LBB0_86
tiff_LBB0_88:
        cmp dword[rbp - 48], 16
        ja tiff_LBB0_15
        mov eax, 65814
        mov ecx, dword[rbp - 48]
        bt eax, ecx
        jae tiff_LBB0_15
        cmp dword[rbp - 112], 2
        jne tiff_LBB0_92
        mov eax, dword[rbp - 48]
        xor eax, 1
        cmp dword[rbp - 104], 2
        setb cl
        mov rdx, qword[rbp - 96]
        xor edx, 1
        or edx, eax
        mov rax, qword[rbp - 152]
        xor eax, 1
        or eax, edx
        sete al
        test al, cl
        mov edi, dword[rbp - 72]
        je tiff_LBB0_15
        jmp tiff_LBB0_100
tiff_LBB0_92:
        cmp dword[rbp - 96], 1
        jbe tiff_LBB0_94
        cmp dword[rbp - 48], 8
        mov edi, dword[rbp - 72]
        jb tiff_LBB0_15
        jmp tiff_LBB0_95
tiff_LBB0_94:
        cmp dword[rbp - 152], 2
        sete al
        cmp dword[rbp - 48], 8
        setb cl
        test al, cl
        mov edi, dword[rbp - 72]
        jne tiff_LBB0_15
tiff_LBB0_95:
        cmp dword[rbp - 104], 3
        jne tiff_LBB0_100
        cmp dword[rbp - 48], 16
        je tiff_LBB0_15
        cmp dword[rbp - 96], 1
        jne tiff_LBB0_15
        cmp dword[rbp - 316], 2
        jne tiff_LBB0_15
        mov ecx, dword[rbp - 48]
        push 3
        pop rax
        shl eax, cl
        cmp dword[rbp - 320], eax
        jne tiff_LBB0_15
tiff_LBB0_100:
        xor ecx, ecx
        cmp dword[rbp - 104], 2
        sete cl
        lea eax, [2*rcx + 1]
        mov rsi, qword[rbp - 96]
        cmp esi, eax
        setb dl
        lea ecx, [2*rcx + 2]
        cmp esi, ecx
        seta cl
        or cl, dl
        jne tiff_LBB0_15
        test edi, edi
        setne cl
        cmp dword[rbp - 96], eax
        sete al
        test al, cl
        jne tiff_LBB0_15
        mov rax, qword[rbp - 56]
        cmp dword[rbp - 88], eax
        jbe tiff_LBB0_104
        mov rbx, qword[rbp - 56]
        mov dword[rbp - 248], ebx
        mov dword[rbp - 88], ebx
tiff_LBB0_104:
        mov eax, dword[rbp - 144]
        xor edx, edx
        div dword[rbp - 88]
        mov r14d, eax
        inc r14d
        mov dword[rbp - 232], r14d
        cmp dword[rbp - 160], 2
        push 1
        pop rcx
        cmove ecx, dword[rbp - 96]
        mov eax, r14d
        mov dword[rbp - 196], ecx
        imul eax, ecx
        cmp dword[rbp - 432], eax
        jne tiff_LBB0_15
        cmp dword[rbp - 368], eax
        jne tiff_LBB0_15
        cmp dword[rbp - 160], 2
        mov rbx, qword[rbp - 96]
        push 1
        pop rax
        cmove ebx, eax
        mov r13, qword[rbp - 80]
        imul r13d, dword[rbp - 48]
        mov qword[rbp - 96], rbx
        imul r13d, ebx
        add r13d, 7
        shr r13d, 3
        mov dword[rbp - 228], r13d
        mov rax, qword[rbp - 192]
        mov rcx, qword[rbp - 64]
        add rax, rcx
        add rax, 3
        and rax, -4
        mov qword[rbp - 104], rax
        lea rcx, [rax + 4*r15]
        mov eax, dword[rbp - 88]
        imul rax, r13
        mov qword[rbp - 120], rcx
        lea rbx, [rax + rcx]
        inc rbx
        and rbx, -2
        xor edi, edi
        cmp dword[rbp - 112], 5
        sete dil
        shl edi, 14
        add rdi, rbx
        cmp rdi, 67108864
        ja tiff_LBB0_15
        call k64_image_resize
        test rax, rax
        js tiff_LBB0_15
        mov rax, qword[rbp - 184]
        add qword[rbp - 104], rax
        add qword[rbp - 120], rax
        lea rcx, [rax + rbx]
        mov qword[rbp - 176], rcx
        add rax, rbx
        add rax, 12287
        mov qword[rbp - 208], rax
        mov qword[rbp - 88], 0
tiff_LBB0_109:
        mov rax, qword[rbp - 88]
        cmp eax, dword[rbp - 196]
        je tiff_LBB0_226
        mov rax, qword[rbp - 88]
        lea eax, [8*rax]
        push 16
        pop rcx
        sub ecx, eax
        mov dword[rbp - 152], ecx
        mov dword[rbp - 124], 0
        mov dword[rbp - 128], 0
tiff_LBB0_111:
        cmp dword[rbp - 128], r14d
        jae tiff_LBB0_225
        imul r14d, dword[rbp - 88]
        mov r12d, dword[rbp - 128]
        add r14d, r12d
        lea r15, [rbp - 560]
        mov rdi, r15
        push 10
        pop rsi
        mov edx, r14d
        call tiff_value
        mov ebx, eax
        mov rdi, r15
        push 6
        pop rsi
        mov edx, r14d
        call tiff_value
        mov ecx, eax
        mov rdx, qword[rbp - 552]
        mov r15d, dword[rbp - 248]
        mov esi, r15d
        imul esi, r12d
        mov eax, dword[rbp - 276]
        mov qword[rbp - 168], rax
        mov qword[rbp - 216], rsi
        sub eax, esi
        cmp eax, r15d
        cmovae eax, r15d
        sub rdx, rcx
        jb tiff_LBB0_15
        mov r12d, ebx
        cmp rdx, r12
        jb tiff_LBB0_15
        mov r13, qword[rbp - 560]
        test r13, r13
        je tiff_LBB0_15
        test ebx, ebx
        je tiff_LBB0_15
        add r13, rcx
        mov ecx, dword[rbp - 228]
        mov rdx, rax
        imul rdx, rcx
        mov qword[rbp - 64], rdx
        mov edx, dword[rbp - 268]
        cmp edx, 1
        je tiff_LBB0_152
        cmp edx, 2
        je tiff_LBB0_132
        cmp edx, 32773
        jne tiff_LBB0_154
        mov qword[rbp - 48], 0
        xor ebx, ebx
tiff_LBB0_120:
        cmp rbx, r12
        jae tiff_LBB0_185
        movzx eax, byte[r13 + rbx]
        inc rbx
        cmp eax, 128
        je tiff_LBB0_120
        mov ecx, 257
        sub ecx, eax
        mov r14d, eax
        inc r14d
        test al, al
        cmovs r14d, ecx
        mov rcx, qword[rbp - 64]
        sub rcx, qword[rbp - 48]
        cmp rcx, r14
        jb tiff_LBB0_15
        test al, al
        js tiff_LBB0_126
        mov rax, r12
        sub rax, rbx
        cmp rax, r14
        jb tiff_LBB0_15
        mov rax, qword[rbp - 120]
        mov rcx, qword[rbp - 48]
        lea rdi, [rax + rcx]
        lea rsi, [rbx + r13]
        mov rdx, r14
        call tiff_copy
        add rbx, r14
        jmp tiff_LBB0_131
tiff_LBB0_126:
        cmp r12, rbx
        je tiff_LBB0_15
        mov al, byte[r13 + rbx]
        mov rcx, qword[rbp - 120]
        mov rdx, qword[rbp - 48]
        add rcx, rdx
        xor edx, edx
tiff_LBB0_128:
        cmp r14, rdx
        je tiff_LBB0_130
        mov byte[rcx + rdx], al
        inc rdx
        jmp tiff_LBB0_128
tiff_LBB0_130:
        inc rbx
tiff_LBB0_131:
        add qword[rbp - 48], r14
        jmp tiff_LBB0_120
tiff_LBB0_132:
        shl r12, 3
        xor r8d, r8d
        cmp dword[rbp - 260], 1
        mov esi, 0
        push 7
        pop rdx
        cmove esi, edx
        mov edx, r15d
        imul edx, dword[rbp - 124]
        add edx, dword[rbp - 168]
        cmp r15d, edx
        cmovb edx, r15d
        mov dword[rbp - 72], edx
        mov dword[rbp - 48], 0
        mov r9, qword[rbp - 120]
tiff_LBB0_133:
        cmp dword[rbp - 48], eax
        je tiff_LBB0_184
        xor edi, edi
tiff_LBB0_135:
        mov ecx, ecx
        cmp rdi, rcx
        jae tiff_LBB0_137
        mov byte[r9 + rdi], 0
        inc rdi
        mov ecx, dword[rbp - 228]
        jmp tiff_LBB0_135
tiff_LBB0_137:
        mov qword[rbp - 64], 0
        mov dword[rbp - 56], 0
tiff_LBB0_138:
        mov ecx, dword[rbp - 280]
        cmp dword[rbp - 64], ecx
        jae tiff_LBB0_151
        cmp dword[rbp - 56], 0
        lea r14, [tiff_ccitt_black]
        lea rdx, [tiff_ccitt_white]
        cmove r14, rdx
        xor ebx, ebx
tiff_LBB0_140:
        mov rdi, r8
        xor r10d, r10d
tiff_LBB0_141:
        cmp r12, rdi
        je tiff_LBB0_183
        lea r8, [rdi + 1]
        mov r11d, edi
        and r11d, 7
        xor r11d, esi
        mov r10d, r10d
        shr rdi, 3
        movzx edi, byte[r13 + rdi]
        xor edx, edx
        bt edi, r11d
        setb dl
        lea rdi, [r14 + 4*r10]
        movsx r10d, word[rdi + 2*rdx]
        mov rdi, r8
        test r10d, r10d
        jg tiff_LBB0_141
        test r10w, r10w
        jns tiff_LBB0_183
        mov edi, r10d
        not edi
        mov rdx, qword[rbp - 64]
        add edx, ebx
        mov r11d, ecx
        sub r11d, edx
        cmp r11d, edi
        jb tiff_LBB0_183
        add ebx, edi
        cmp r10w, -64
        jb tiff_LBB0_140
        test ebx, ebx
        setne cl
        mov edx, dword[rbp - 56]
        or edx, dword[rbp - 64]
        sete dl
        or dl, cl
        cmp dl, 1
        jne tiff_LBB0_183
        add ebx, dword[rbp - 64]
        cmp dword[rbp - 56], 0
        je tiff_LBB0_150
tiff_LBB0_148:
        cmp dword[rbp - 64], ebx
        jae tiff_LBB0_150
        mov rdi, qword[rbp - 64]
        mov ecx, edi
        and cl, 7
        mov edx, 128
        shr edx, cl
        mov ecx, edi
        shr ecx, 3
        or byte[r9 + rcx], dl
        inc edi
        mov qword[rbp - 64], rdi
        jmp tiff_LBB0_148
tiff_LBB0_150:
        xor dword[rbp - 56], 1
        mov qword[rbp - 64], rbx
        jmp tiff_LBB0_138
tiff_LBB0_151:
        add r8, 7
        and r8, -8
        inc dword[rbp - 48]
        mov ecx, dword[rbp - 228]
        add r9, rcx
        jmp tiff_LBB0_133
tiff_LBB0_152:
        cmp qword[rbp - 64], r12
        ja tiff_LBB0_15
        mov rdi, qword[rbp - 120]
        mov rsi, r13
        mov rdx, qword[rbp - 64]
        call tiff_copy
        jmp tiff_LBB0_187
tiff_LBB0_154:
        cmp r12d, 2
        jb tiff_LBB0_15
        xor eax, eax
        cmp al, byte[r13]
        jno tiff_LBB0_15
        cmp byte[r13 + 1], 0
        js tiff_LBB0_15
        mov r14d, 4096
        mov dword[rbp - 48], 258
        xor esi, esi
        mov qword[rbp - 80], 0
        xor r10d, r10d
        xor r9d, r9d
        push 9
        pop r11
        mov dword[rbp - 72], 0
tiff_LBB0_158:
        mov edx, r10d
        mov eax, r11d
        mov ecx, dword[rbp - 48]
        mov ebx, r14d
tiff_LBB0_159:
        mov dword[rbp - 56], ebx
        mov dword[rbp - 48], ecx
        mov r11d, eax
        mov r10d, edx
tiff_LBB0_160:
        sub edx, r11d
        jae tiff_LBB0_163
        cmp r12, rsi
        je tiff_LBB0_15
        shl r9d, 8
        movzx eax, byte[r13 + rsi]
        inc rsi
        or r9d, eax
        add r10d, 8
        mov edx, r10d
        jmp tiff_LBB0_160
tiff_LBB0_163:
        mov r14d, r9d
        mov ecx, edx
        shr r14d, cl
        push -1
        pop rdi
        mov ecx, r11d
        shl edi, cl
        not edi
        and r14d, edi
        mov ebx, 4096
        mov ecx, 258
        push 9
        pop rax
        cmp r14d, 256
        je tiff_LBB0_159
        cmp r14d, 257
        je tiff_LBB0_224
        cmp dword[rbp - 48], 4095
        ja tiff_LBB0_169
        cmp dword[rbp - 56], 4096
        je tiff_LBB0_169
        cmp r14d, dword[rbp - 48]
        jne tiff_LBB0_169
        mov rax, qword[rbp - 176]
        mov ecx, dword[rbp - 72]
        mov byte[rax + 12288], cl
        push 1
        pop rcx
        mov eax, dword[rbp - 56]
        mov dword[rbp - 72], eax
        jmp tiff_LBB0_171
tiff_LBB0_169:
        cmp r14d, dword[rbp - 48]
        jae tiff_LBB0_15
        xor ecx, ecx
        mov dword[rbp - 72], r14d
tiff_LBB0_171:
        sub r10d, r11d
tiff_LBB0_172:
        cmp dword[rbp - 72], 258
        jb tiff_LBB0_175
        cmp rcx, 4095
        je tiff_LBB0_15
        mov eax, dword[rbp - 72]
        mov rbx, qword[rbp - 176]
        mov dl, byte[rbx + rax + 8192]
        mov byte[rbx + rcx + 12288], dl
        inc rcx
        movzx eax, word[rbx + 2*rax]
        mov dword[rbp - 72], eax
        jmp tiff_LBB0_172
tiff_LBB0_175:
        cmp dword[rbp - 72], 255
        ja tiff_LBB0_15
        lea rax, [rcx + 1]
        mov rdx, qword[rbp - 64]
        sub rdx, qword[rbp - 80]
        cmp rdx, rax
        jb tiff_LBB0_15
        inc qword[rbp - 80]
        mov eax, dword[rbp - 72]
        mov ebx, eax
        mov rdx, rcx
tiff_LBB0_178:
        mov rax, qword[rbp - 120]
        mov r8, qword[rbp - 80]
        mov byte[rax + r8 - 1], bl
        sub rdx, 1
        jb tiff_LBB0_180
        mov rax, qword[rbp - 208]
        mov bl, byte[rax + rcx]
        inc qword[rbp - 80]
        mov rcx, rdx
        jmp tiff_LBB0_178
tiff_LBB0_180:
        cmp dword[rbp - 48], 4095
        ja tiff_LBB0_158
        cmp dword[rbp - 56], 4096
        je tiff_LBB0_158
        mov edx, dword[rbp - 48]
        mov eax, edx
        mov rcx, qword[rbp - 176]
        mov r8d, dword[rbp - 56]
        mov word[rcx + 2*rax], r8w
        inc edx
        mov r8d, dword[rbp - 72]
        mov byte[rcx + rax + 8192], r8b
        cmp r11d, 12
        setb al
        mov dword[rbp - 48], edx
        cmp edx, edi
        sete cl
        and cl, al
        movzx eax, cl
        add r11d, eax
        jmp tiff_LBB0_158
tiff_LBB0_183:
        mov ecx, dword[rbp - 48]
        mov dword[rbp - 72], ecx
tiff_LBB0_184:
        cmp dword[rbp - 72], eax
        jb tiff_LBB0_15
        jmp tiff_LBB0_187
tiff_LBB0_185:
        mov rax, qword[rbp - 48]
tiff_LBB0_186:
        cmp qword[rbp - 64], rax
        jne tiff_LBB0_15
tiff_LBB0_187:
        mov eax, r15d
        imul eax, dword[rbp - 124]
        mov rcx, qword[rbp - 168]
        add ecx, eax
        cmp r15d, ecx
        cmovb ecx, r15d
        mov qword[rbp - 168], rcx
        mov qword[rbp - 144], 0
tiff_LBB0_188:
        mov rax, qword[rbp - 144]
        cmp rax, qword[rbp - 168]
        je tiff_LBB0_223
        mov esi, dword[rbp - 228]
        mov rax, qword[rbp - 144]
        imul rax, rsi
        add rax, qword[rbp - 120]
        mov qword[rbp - 48], rax
        cmp dword[rbp - 240], 2
        jne tiff_LBB0_199
        mov edi, dword[rbp - 272]
        mov eax, edi
        shr eax, 3
        imul eax, dword[rbp - 96]
        mov r10, rax
        neg r10
        mov edx, eax
tiff_LBB0_191:
        cmp edx, esi
        jae tiff_LBB0_199
        mov esi, edx
        cmp edi, 8
        jne tiff_LBB0_194
        mov edi, edx
        sub edi, eax
        mov r8, qword[rbp - 48]
        mov dil, byte[r8 + rdi]
        add byte[r8 + rsi], dil
        jmp tiff_LBB0_198
tiff_LBB0_194:
        mov rdi, qword[rbp - 48]
        lea r9, [rdi + rsi]
        mov edi, dword[rbp - 544]
        test edi, edi
        je tiff_LBB0_196
        movzx r8d, word[r9]
        rol r8w, 8
        movzx r8d, r8w
        movzx r9d, word[r9 + r10]
        rol r9w, 8
        jmp tiff_LBB0_197
tiff_LBB0_196:
        movzx r8d, word[r9]
        movzx r9d, word[r9 + r10]
tiff_LBB0_197:
        movzx ebx, r9w
        add ebx, r8d
        add edi, edx
        mov rcx, qword[rbp - 48]
        mov byte[rcx + rdi], bl
        cmp dword[rbp - 544], 1
        adc rsi, 0
        mov byte[rcx + rsi], bh
tiff_LBB0_198:
        mov edi, dword[rbp - 272]
        mov esi, dword[rbp - 228]
        mov r8d, edi
        shr r8d, 3
        add edx, r8d
        jmp tiff_LBB0_191
tiff_LBB0_199:
        cmp dword[rbp - 244], 2
        push 1
        pop rax
        mov dword[rbp - 56], eax
        je tiff_LBB0_201
        mov eax, dword[rbp - 252]
        mov dword[rbp - 56], eax
tiff_LBB0_201:
        mov rax, qword[rbp - 216]
        mov rcx, qword[rbp - 144]
        add eax, ecx
        mov dword[rbp - 160], eax
        not eax
        mov qword[rbp - 112], rax
        xor r13d, r13d
        push 1
        pop rax
        mov r8d, eax
        push -1
        pop rax
        mov r9d, eax
tiff_LBB0_202:
        mov eax, dword[rbp - 280]
        cmp r13d, eax
        jae tiff_LBB0_222
        mov ecx, dword[rbp - 256]
        cmp ecx, 5
        mov qword[rbp - 72], r9
        mov edx, ecx
        jb tiff_LBB0_205
        and edx, -2
        mov esi, dword[rbp - 276]
        mov rdi, qword[rbp - 112]
        lea ebx, [rsi + rdi]
        cmp edx, 6
        cmovne ebx, dword[rbp - 160]
        add eax, r9d
        cmp ecx, 7
        mov ecx, eax
        cmovb ecx, r13d
        mov eax, esi
        jmp tiff_LBB0_208
tiff_LBB0_205:
        and edx, 6
        lea ebx, [r9 + rax]
        cmp edx, 2
        cmovne ebx, r13d
        cmp ecx, 3
        jb tiff_LBB0_207
        mov ecx, dword[rbp - 276]
        add ecx, dword[rbp - 112]
        jmp tiff_LBB0_208
tiff_LBB0_207:
        mov ecx, dword[rbp - 160]
tiff_LBB0_208:
        mov ecx, ecx
        mov r15d, eax
        imul r15, rcx
        mov qword[rbp - 64], r8
        lea edx, [r8 - 1]
        lea rdi, [rbp - 560]
        mov rsi, qword[rbp - 48]
        call tiff_sample
        mov r14d, eax
        mov edx, ebx
        mov rax, qword[rbp - 104]
        lea r12, [rax + 4*r15]
        mov eax, dword[rbp - 264]
        cmp dword[rbp - 88], 0
        je tiff_LBB0_211
        cmp dword[rbp - 244], 2
        jne tiff_LBB0_211
        cmp eax, 2
        push 24
        pop rax
        mov ecx, eax
        cmove ecx, dword[rbp - 152]
        cmp dword[rbp - 88], 3
        cmovae ecx, eax
        shl r14d, cl
        or r14d, dword[r12 + 4*rdx]
        jmp tiff_LBB0_220
tiff_LBB0_211:
        mov qword[rbp - 80], rdx
        cmp eax, 3
        je tiff_LBB0_216
        cmp eax, 2
        jne tiff_LBB0_217
        shl r14d, 16
        mov rax, qword[rbp - 80]
        mov dword[r12 + 4*rax], r14d
        cmp dword[rbp - 56], 3
        jb tiff_LBB0_221
        lea rdi, [rbp - 560]
        mov rsi, qword[rbp - 48]
        mov r15, qword[rbp - 64]
        mov edx, r15d
        call tiff_sample
        mov ebx, eax
        shl ebx, 8
        lea edx, [r15 + 1]
        lea rdi, [rbp - 560]
        mov rsi, qword[rbp - 48]
        call tiff_sample
        mov r15d, eax
        or r15d, ebx
        or r15d, r14d
        mov rax, qword[rbp - 80]
        mov dword[r12 + 4*rax], r15d
        cmp dword[rbp - 56], 4
        jne tiff_LBB0_221
        mov rax, qword[rbp - 64]
        lea edx, [rax + 2]
        lea rdi, [rbp - 560]
        mov rsi, qword[rbp - 48]
        call tiff_sample
        mov r14d, eax
        shl r14d, 24
        or r14d, r15d
        jmp tiff_LBB0_219
tiff_LBB0_216:
        mov cl, byte[rbp - 272]
        mov byte[rbp - 132], cl
        push 1
        pop rbx
        shl ebx, cl
        lea rdi, [rbp - 560]
        push 13
        pop rsi
        mov edx, r14d
        call tiff_value
        mov r15d, eax
        add ebx, r14d
        lea rdi, [rbp - 560]
        push 13
        pop rsi
        mov edx, ebx
        call tiff_value
        mov ebx, eax
        and ebx, -256
        push 2
        pop rdx
        mov cl, byte[rbp - 132]
        shl edx, cl
        add edx, r14d
        lea rdi, [rbp - 560]
        push 13
        pop rsi
        call tiff_value
        shr eax, 8
        shl r15d, 8
        and r15d, -65536
        or r15d, ebx
        or r15d, eax
        mov r14d, r15d
        jmp tiff_LBB0_219
tiff_LBB0_217:
        mov ecx, dword[rbp - 272]
        push -1
        pop rsi
        shl esi, cl
        cmp ecx, 9
        not esi
        mov ecx, 255
        cmovae esi, ecx
        mov ecx, esi
        sub ecx, r14d
        test eax, eax
        cmovne ecx, r14d
        imul eax, ecx, 255
        xor edx, edx
        div esi
        imul ebx, eax, 65793
        mov rax, qword[rbp - 80]
        mov dword[r12 + 4*rax], ebx
        cmp dword[rbp - 56], 2
        jne tiff_LBB0_221
        lea rdi, [rbp - 560]
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        call tiff_sample
        mov r14d, eax
        shl r14d, 24
        or r14d, ebx
tiff_LBB0_219:
        mov rdx, qword[rbp - 80]
tiff_LBB0_220:
        mov dword[r12 + 4*rdx], r14d
tiff_LBB0_221:
        inc r13d
        mov r9, qword[rbp - 72]
        dec r9d
        mov r8, qword[rbp - 64]
        add r8d, dword[rbp - 56]
        jmp tiff_LBB0_202
tiff_LBB0_222:
        inc qword[rbp - 144]
        jmp tiff_LBB0_188
tiff_LBB0_223:
        inc dword[rbp - 128]
        dec dword[rbp - 124]
        mov r14d, dword[rbp - 232]
        jmp tiff_LBB0_111
tiff_LBB0_224:
        mov rax, qword[rbp - 80]
        jmp tiff_LBB0_186
tiff_LBB0_225:
        mov rax, qword[rbp - 88]
        inc eax
        mov qword[rbp - 88], rax
        jmp tiff_LBB0_109
tiff_LBB0_226:
        mov esi, dword[rbp - 236]
        test esi, esi
        je tiff_LBB0_237
        mov eax, dword[rbp - 280]
        mov edi, dword[rbp - 276]
        imul rdi, rax
        xor r8d, r8d
        mov r9d, 255
tiff_LBB0_228:
        cmp r8, rdi
        je tiff_LBB0_242
        mov rax, qword[rbp - 104]
        mov r10d, dword[rax + 4*r8]
        mov r11d, r10d
        shr r11d, 24
        mov ebx, r11d
        xor ebx, 255
        xor r14d, r14d
        xor ecx, ecx
tiff_LBB0_230:
        cmp ecx, 24
        jae tiff_LBB0_236
        mov eax, r10d
        shr eax, cl
        movzx eax, al
        cmp esi, 2
        jne tiff_LBB0_233
        imul eax, r11d
        add eax, 127
        xor edx, edx
        div r9d
tiff_LBB0_233:
        add eax, ebx
        mov edx, 255
        cmp eax, edx
        jb tiff_LBB0_235
        mov eax, 255
tiff_LBB0_235:
        shl eax, cl
        or r14d, eax
        add ecx, 8
        jmp tiff_LBB0_230
tiff_LBB0_236:
        mov rax, qword[rbp - 104]
        mov dword[rax + 4*r8], r14d
        inc r8
        jmp tiff_LBB0_228
tiff_LBB0_237:
        mov eax, dword[rbp - 252]
        cmp eax, 4
        je tiff_LBB0_239
        cmp eax, 2
        jne tiff_LBB0_242
tiff_LBB0_239:
        xor eax, eax
tiff_LBB0_240:
        mov ecx, dword[rbp - 280]
        mov edx, dword[rbp - 276]
        imul rdx, rcx
        cmp rax, rdx
        jae tiff_LBB0_242
        mov rcx, qword[rbp - 104]
        mov byte[rcx + 4*rax + 3], 0
        inc rax
        jmp tiff_LBB0_240
tiff_LBB0_242:
        mov eax, dword[rbp - 280]
        mov ecx, dword[rbp - 276]
        cmp dword[rbp - 256], 5
        mov edx, ecx
        cmovae edx, eax
        cmovae eax, ecx
        mov ecx, dword[rbp - 252]
        imul ecx, dword[rbp - 272]
        mov rsi, qword[rbp - 224]
        mov rdi, qword[rbp - 184]
        mov qword[rsi], rdi
        mov rdi, qword[rbp - 104]
        mov qword[rsi + 8], rdi
        mov dword[rsi + 16], eax
        mov dword[rsi + 20], edx
        mov dword[rsi + 24], ecx
        and dword[rsi + 28], 0
        xor eax, eax
        jmp tiff_LBB0_17
tiff_dword:
        push rbp
        mov rbp, rsp
        test esi, esi
        je tiff_LBB1_2
        mov eax, dword[rdi]
        bswap eax
        jmp tiff_LBB1_3
tiff_LBB1_2:
        mov eax, dword[rdi]
tiff_LBB1_3:
        pop rbp
        ret
tiff_scalar:
        push rbp
        mov rbp, rsp
        mov eax, esi
        shl rax, 4
        mov ecx, dword[rdi + rax + 32]
        cmp ecx, 1
        jne tiff_LBB2_1
        xor edx, edx
        pop rbp
        jmp tiff_value
tiff_LBB2_1:
        xor eax, eax
        neg ecx
        sbb eax, eax
        or eax, edx
        pop rbp
        ret
tiff_value:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, esi
        shl rcx, 4
        mov edi, edx
        mov edx, dword[rax + rcx + 36]
        imul rdi, rdx
        add rdi, qword[rax + rcx + 24]
        mov esi, dword[rax + 16]
        cmp rdx, 2
        jne tiff_LBB3_5
        test esi, esi
        je tiff_LBB3_3
        movzx eax, word[rdi]
        rol ax, 8
        jmp tiff_LBB3_4
tiff_LBB3_5:
        pop rbp
        jmp tiff_dword
tiff_LBB3_3:
        movzx eax, word[rdi]
tiff_LBB3_4:
        movzx eax, ax
        pop rbp
        ret
tiff_copy:
        push rbp
        mov rbp, rsp
        xor eax, eax
tiff_LBB4_1:
        cmp rdx, rax
        je tiff_LBB4_2
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        jmp tiff_LBB4_1
tiff_LBB4_2:
        pop rbp
        ret
tiff_sample:
        push rbp
        mov rbp, rsp
        mov r8d, dword[rdi + 288]
        cmp r8d, 8
        je tiff_LBB5_6
        cmp r8d, 16
        jne tiff_LBB5_7
        add edx, edx
        cmp dword[rdi + 16], 0
        je tiff_LBB5_4
        movzx eax, byte[rsi + rdx]
        jmp tiff_LBB5_5
tiff_LBB5_6:
        mov eax, edx
        movzx eax, byte[rsi + rax]
        jmp tiff_LBB5_8
tiff_LBB5_7:
        imul edx, r8d
        mov eax, edx
        shr eax, 3
        movzx esi, byte[rsi + rax]
        and edx, 7
        add edx, r8d
        mov cl, 8
        sub cl, dl
        shr esi, cl
        push -1
        pop rax
        mov ecx, r8d
        shl eax, cl
        not eax
        and eax, esi
        jmp tiff_LBB5_8
tiff_LBB5_4:
        movzx eax, byte[rsi + rdx + 1]
tiff_LBB5_5:
        movzx eax, ax
tiff_LBB5_8:
        pop rbp
        ret
        align 16
tiff_ccitt_black:
        dw 1
        dw 2
        dw 3
        dw 4
        dw 65532
        dw 65533
        dw 5
        dw 6
        dw 65534
        dw 65531
        dw 7
        dw 8
        dw 65529
        dw 65530
        dw 9
        dw 10
        dw 11
        dw 65528
        dw 12
        dw 13
        dw 14
        dw 15
        dw 65526
        dw 65527
        dw 16
        dw 17
        dw 18
        dw 19
        dw 65525
        dw 65524
        dw 20
        dw 65523
        dw 0
        dw 21
        dw 22
        dw 23
        dw 65522
        dw 24
        dw 25
        dw 65521
        dw 26
        dw 27
        dw 28
        dw 29
        dw 30
        dw 31
        dw 32
        dw 33
        dw 34
        dw 35
        dw 36
        dw 37
        dw 65520
        dw 38
        dw 39
        dw 40
        dw 41
        dw 42
        dw 43
        dw 44
        dw 65517
        dw 45
        dw 46
        dw 47
        dw 48
        dw 49
        dw 50
        dw 65471
        dw 51
        dw 52
        dw 53
        dw 65519
        dw 65518
        dw 54
        dw 55
        dw 56
        dw 57
        dw 58
        dw 59
        dw 60
        dw 61
        dw 65535
        dw 63743
        dw 62
        dw 63
        dw 64
        dw 63679
        dw 63615
        dw 65
        dw 66
        dw 67
        dw 68
        dw 69
        dw 70
        dw 71
        dw 65511
        dw 65510
        dw 72
        dw 73
        dw 74
        dw 75
        dw 76
        dw 65512
        dw 77
        dw 78
        dw 79
        dw 80
        dw 81
        dw 82
        dw 83
        dw 84
        dw 85
        dw 86
        dw 65513
        dw 87
        dw 88
        dw 89
        dw 65516
        dw 65515
        dw 90
        dw 91
        dw 92
        dw 65514
        dw 93
        dw 63551
        dw 63487
        dw 63423
        dw 63359
        dw 63295
        dw 63231
        dw 63167
        dw 63103
        dw 63039
        dw 62975
        dw 65483
        dw 94
        dw 95
        dw 65480
        dw 65479
        dw 96
        dw 97
        dw 65476
        dw 65475
        dw 98
        dw 99
        dw 65215
        dw 65151
        dw 65087
        dw 100
        dw 65482
        dw 65481
        dw 101
        dw 102
        dw 103
        dw 65485
        dw 65484
        dw 65491
        dw 65490
        dw 65489
        dw 65488
        dw 65478
        dw 65477
        dw 65474
        dw 65279
        dw 65487
        dw 65486
        dw 65473
        dw 65472
        dw 65505
        dw 65504
        dw 65503
        dw 65502
        dw 65495
        dw 65494
        dw 65407
        dw 65343
        dw 65509
        dw 65508
        dw 65507
        dw 65506
        dw 65501
        dw 65500
        dw 65499
        dw 65498
        dw 65497
        dw 65496
        dw 65493
        dw 65492
        dw 64895
        dw 64831
        dw 64767
        dw 64703
        dw 64255
        dw 64191
        dw 64127
        dw 64063
        dw 63999
        dw 63935
        dw 63871
        dw 63807
        dw 65023
        dw 64959
        dw 64639
        dw 64575
        dw 64511
        dw 64447
        dw 64383
        dw 64319
        align 16
tiff_ccitt_white:
        dw 1
        dw 2
        dw 3
        dw 4
        dw 5
        dw 6
        dw 7
        dw 8
        dw 9
        dw 10
        dw 11
        dw 12
        dw 13
        dw 14
        dw 15
        dw 16
        dw 17
        dw 18
        dw 19
        dw 20
        dw 21
        dw 65533
        dw 65532
        dw 22
        dw 23
        dw 65531
        dw 65530
        dw 24
        dw 65529
        dw 65528
        dw 25
        dw 26
        dw 27
        dw 28
        dw 29
        dw 30
        dw 31
        dw 65525
        dw 65524
        dw 32
        dw 33
        dw 34
        dw 35
        dw 36
        dw 65407
        dw 65527
        dw 65526
        dw 37
        dw 38
        dw 65471
        dw 39
        dw 40
        dw 41
        dw 65522
        dw 42
        dw 43
        dw 44
        dw 65534
        dw 65523
        dw 45
        dw 46
        dw 47
        dw 48
        dw 49
        dw 50
        dw 51
        dw 52
        dw 53
        dw 54
        dw 65343
        dw 63871
        dw 55
        dw 56
        dw 57
        dw 65519
        dw 65518
        dw 65521
        dw 65520
        dw 58
        dw 59
        dw 60
        dw 65513
        dw 65512
        dw 61
        dw 65515
        dw 62
        dw 63
        dw 64
        dw 65516
        dw 65
        dw 66
        dw 65509
        dw 67
        dw 68
        dw 69
        dw 65514
        dw 65507
        dw 70
        dw 71
        dw 72
        dw 65508
        dw 73
        dw 74
        dw 65517
        dw 65511
        dw 75
        dw 76
        dw 65510
        dw 77
        dw 78
        dw 79
        dw 80
        dw 81
        dw 82
        dw 83
        dw 65279
        dw 0
        dw 84
        dw 65506
        dw 65505
        dw 65490
        dw 65489
        dw 65488
        dw 65487
        dw 65502
        dw 65501
        dw 65500
        dw 65499
        dw 65498
        dw 65497
        dw 65504
        dw 65503
        dw 65482
        dw 65481
        dw 65496
        dw 65495
        dw 65494
        dw 65493
        dw 65492
        dw 65491
        dw 65474
        dw 65473
        dw 65472
        dw 65535
        dw 65215
        dw 65151
        dw 65476
        dw 65475
        dw 85
        dw 86
        dw 65486
        dw 65485
        dw 65484
        dw 65483
        dw 65480
        dw 65479
        dw 65478
        dw 65477
        dw 65087
        dw 65023
        dw 87
        dw 64895
        dw 64959
        dw 88
        dw 89
        dw 90
        dw 91
        dw 92
        dw 93
        dw 94
        dw 64063
        dw 63999
        dw 63935
        dw 63807
        dw 64831
        dw 64767
        dw 64703
        dw 64639
        dw 64575
        dw 64511
        dw 64447
        dw 64383
        dw 64319
        dw 64255
        dw 64191
        dw 64127
        dw 95
        dw 96
        dw 97
        dw 98
        dw 63743
        dw 99
        dw 100
        dw 101
        dw 63679
        dw 63615
        dw 102
        dw 103
        dw 63551
        dw 63487
        dw 63423
        dw 63359
        dw 63295
        dw 63231
        dw 63167
        dw 63103
        dw 63039
        dw 62975
