; Generated native x86-64 assembly.
editor_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov edi, 640
        mov esi, 400
        call blank
        test eax, eax
        je animage_LBB0_132
        mov dword[brush], 1
        cmp byte[rbx], 0
        je animage_LBB0_4
        mov rdi, rbx
        call load_file
        test eax, eax
        jne animage_LBB0_4
        lea rax, [animage_L_str]
        mov qword[status], rax
animage_LBB0_4:
        call draw
        push 2
        pop rbx
        push 15
        pop r14
animage_LBB0_5:
        cmp byte[quit], 0
        jne animage_LBB0_132
        call pick_pending
        test eax, eax
        je animage_LBB0_11
        call pick_result
        test rax, rax
        je animage_LBB0_11
        mov rdi, rax
        call load_file
        test eax, eax
        jne animage_LBB0_10
        lea rax, [animage_L_str]
        mov qword[status], rax
animage_LBB0_10:
        call draw
animage_LBB0_11:
        cmp dword[dragging], 0
        mov rdx, rbx
        jne animage_LBB0_13
        call pick_pending
        xor ecx, ecx
        cmp eax, 1
        setae cl
        lea rdx, [rcx + 2*rcx]
        dec rdx
animage_LBB0_13:
        mov rdi, r14
        push 3
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        test r12b, 1
        je animage_LBB0_66
        call key_event
        mov r14d, eax
        test r14w, r14w
        js animage_LBB0_65
        mov r13d, r14d
        sar r13d, 8
        mov r15d, dword[modal]
        cmp r13d, 1
        jne animage_LBB0_22
        test r15d, r15d
        jne animage_LBB0_20
        cmp dword[menu], 0
        jne animage_LBB0_20
        test byte[sel], 1
        jne animage_LBB0_20
        test byte[poly], 1
        jne animage_LBB0_20
        mov byte[quit], 1
        jmp animage_LBB0_65
animage_LBB0_22:
        movzx ebx, r14b
        test r15d, r15d
        lea rdx, [zoom_key.keys]
        je animage_LBB0_23
        cmp r13d, 28
        jne animage_LBB0_29
        call accept
        jmp animage_LBB0_65
animage_LBB0_20:
        xor eax, eax
        mov byte[poly], al
        and dword[menu], 0
        mov byte[sel], al
        and dword[modal], 0
        jmp animage_LBB0_65
animage_LBB0_23:
        xor eax, eax
animage_LBB0_24:
        cmp rax, 6
        je animage_LBB0_50
        movsx ecx, byte[rax + rdx]
        cmp ebx, ecx
        je animage_LBB0_49
        inc rax
        jmp animage_LBB0_24
animage_LBB0_29:
        cmp r15d, 3
        jne animage_LBB0_38
        lea rdi, [edit]
        call count
        cmp r13d, 339
        jne animage_LBB0_32
        mov byte[edit], 0
        jmp animage_LBB0_65
animage_LBB0_49:
        and dword[pan_y], 0
        mov dword[zoom_index], eax
        and dword[pan_x], 0
animage_LBB0_50:
        cmp r13d, 60
        je animage_LBB0_59
        cmp r13d, 328
        je animage_LBB0_57
        cmp r13d, 336
        je animage_LBB0_58
        cmp r13d, 333
        je animage_LBB0_56
        cmp r13d, 331
        jne animage_LBB0_60
        add dword[pan_x], -20
        jmp animage_LBB0_60
animage_LBB0_38:
        mov eax, r13d
        xor eax, 15
        mov ecx, r15d
        xor ecx, 2
        or ecx, eax
        jne animage_LBB0_40
        xor byte[field], 1
        jmp animage_LBB0_65
animage_LBB0_32:
        cmp r13d, 14
        sete cl
        test eax, eax
        setne dl
        and dl, cl
        cmp dl, 1
        jne animage_LBB0_34
        dec eax
        lea rcx, [edit]
        mov byte[rax + rcx], 0
        jmp animage_LBB0_65
animage_LBB0_40:
        cmp dword[field], 0
        lea rdi, [height_text]
        lea rax, [width_text]
        cmove rdi, rax
        cmp r15d, 1
        lea rax, [edit]
        cmove rdi, rax
        mov qword[rbp - 48], rdi
        call count
        cmp r13d, 14
        jne animage_LBB0_43
        test eax, eax
        je animage_LBB0_43
        dec eax
        mov rcx, qword[rbp - 48]
        mov byte[rcx + rax], 0
        jmp animage_LBB0_65
animage_LBB0_57:
        add dword[pan_y], -20
        jmp animage_LBB0_60
animage_LBB0_56:
        add dword[pan_x], 20
        jmp animage_LBB0_60
animage_LBB0_58:
        add dword[pan_y], 20
        jmp animage_LBB0_60
animage_LBB0_59:
        xor edi, edi
        push 2
        pop rsi
        call action
animage_LBB0_60:
        cmp r14b, 25
        je animage_LBB0_63
        movzx eax, r14b
        cmp eax, 26
        jne animage_LBB0_65
        push 1
        pop rdi
        xor esi, esi
        jmp animage_LBB0_64
animage_LBB0_63:
        push 1
        pop rdi
        mov esi, edi
animage_LBB0_64:
        call action
animage_LBB0_65:
        call draw
        push 2
        pop rbx
        push 15
        pop r14
animage_LBB0_66:
        test r12b, 2
        jne animage_LBB0_68
        cmp dword[dragging], 0
        je animage_LBB0_5
animage_LBB0_68:
        call pointer_state
        test eax, eax
        js animage_LBB0_131
        mov r15, rax
        shr r15, 32
        movzx r12d, ax
        mov r13d, eax
        shr r13d, 16
        bt r15d, 8
        jb animage_LBB0_70
        mov eax, dword[dragging]
        cmp eax, 1
        jne animage_LBB0_126
        mov eax, dword[zoom_index]
        lea rcx, [zooms]
        mov ecx, dword[rcx + 4*rax]
        lea eax, [r12 - 3]
        cdq
        idiv ecx
        add eax, dword[pan_x]
        mov edi, dword[width]
        dec edi
        cmp eax, edi
        cmovl edi, eax
        test eax, eax
        mov r8d, 0
        cmovs edi, r8d
        lea eax, [r13 - 74]
        cdq
        idiv ecx
        add eax, dword[pan_y]
        mov esi, dword[height]
        dec esi
        cmp eax, esi
        cmovl esi, eax
        test eax, eax
        cmovs esi, r8d
        cmp edi, dword[last_x]
        jne animage_LBB0_122
        cmp esi, dword[last_y]
        jne animage_LBB0_122
        cmp dword[tool], 2
        setne al
        test r15b, 1
        sete cl
        or cl, al
        jne animage_LBB0_125
animage_LBB0_122:
        xor edx, edx
animage_LBB0_123:
        call stroke
        jmp animage_LBB0_124
animage_LBB0_70:
        mov ecx, dword[modal]
        test ecx, ecx
        lea r8, [menu_x]
        je animage_LBB0_81
        cmp ecx, 3
        jne animage_LBB0_78
        lea eax, [r12 - 109]
        cmp eax, 144
        setb dl
        lea ecx, [r13 - 71]
        cmp ecx, 36
        setb sil
        and sil, dl
        cmp sil, 1
        jne animage_LBB0_74
        movzx eax, al
        mov dl, 18
        div dl
        xor edx, edx
        cmp ecx, 18
        setae dl
        movzx eax, al
        lea eax, [rax + 8*rdx]
        lea rcx, [colors]
        mov eax, dword[rcx + 4*rax]
        mov dword[ink], eax
animage_LBB0_77:
        and dword[modal], 0
        jmp animage_LBB0_124
animage_LBB0_81:
        cmp eax, 1179647
        ja animage_LBB0_88
        push 4
        pop rcx
        mov edx, ecx
animage_LBB0_83:
        dec edx
        js animage_LBB0_88
        mov esi, edx
        mov esi, dword[r8 + 4*rsi]
        cmp r12d, esi
        jl animage_LBB0_86
        lea edi, [rsi + 49]
        add esi, 84
        cmp ecx, 3
        cmovne esi, edi
        cmp r12d, esi
        jl animage_LBB0_87
animage_LBB0_86:
        mov ecx, edx
        jmp animage_LBB0_83
animage_LBB0_78:
        lea edx, [r12 - 218]
        cmp edx, 60
        setb dl
        lea esi, [r13 - 154]
        cmp esi, 23
        setb sil
        and sil, dl
        cmp sil, 1
        je animage_LBB0_75
        cmp ecx, 2
        sete cl
        lea edx, [r12 - 219]
        cmp edx, 103
        setb dl
        lea esi, [r13 - 95]
        cmp esi, 45
        setb sil
        and sil, dl
        and sil, cl
        cmp sil, 1
        jne animage_LBB0_124
        xor ecx, ecx
        cmp eax, 7864320
        setae cl
        mov dword[field], ecx
        jmp animage_LBB0_124
animage_LBB0_88:
        mov edi, dword[menu]
        test edi, edi
        je animage_LBB0_94
        and dword[menu], 0
        dec edi
        mov ecx, dword[r8 + 4*rdi]
        cmp r12d, ecx
        jl animage_LBB0_124
        cmp eax, 1245184
        jb animage_LBB0_124
        add ecx, 104
        cmp r12d, ecx
        jge animage_LBB0_124
        lea rax, [lengths]
        imul eax, dword[rax + 4*rdi], 18
        add eax, 19
        cmp r13d, eax
        jge animage_LBB0_124
        lea eax, [r13 - 19]
        xor edx, edx
        push 18
        pop rcx
        div ecx
        mov esi, eax
        call action
        jmp animage_LBB0_124
animage_LBB0_74:
        lea eax, [r13 - 110]
        cmp eax, 21
        setb al
        lea ecx, [r12 - 198]
        cmp ecx, 51
        setb cl
        and cl, al
        cmp cl, 1
        jne animage_LBB0_76
animage_LBB0_75:
        call accept
animage_LBB0_124:
        call draw
animage_LBB0_125:
        mov eax, dword[dragging]
animage_LBB0_126:
        cmp eax, 2
        jne animage_LBB0_128
        add r12d, -3
        imul r12d, dword[width]
        mov eax, r12d
        cdq
        mov ecx, 553
        idiv ecx
        mov ecx, eax
        mov eax, dword[zoom_index]
        lea rdx, [zooms]
        mov esi, dword[rdx + 4*rax]
        add esi, esi
        mov eax, 553
        xor edx, edx
        idiv esi
        sub ecx, eax
        mov dword[pan_x], ecx
        call draw
        mov eax, dword[dragging]
animage_LBB0_128:
        cmp eax, 3
        jne animage_LBB0_130
        add r13d, -74
        imul r13d, dword[height]
        mov eax, r13d
        cdq
        mov ecx, 283
        idiv ecx
        mov ecx, eax
        mov eax, dword[zoom_index]
        lea rdx, [zooms]
        mov esi, dword[rdx + 4*rax]
        add esi, esi
        mov eax, 283
        xor edx, edx
        idiv esi
        sub ecx, eax
        mov dword[pan_y], ecx
        call draw
animage_LBB0_130:
        test r15b, 1
        jne animage_LBB0_5
animage_LBB0_131:
        and dword[dragging], 0
        jmp animage_LBB0_5
animage_LBB0_94:
        and qword[status], 0
        lea eax, [r13 - 24]
        cmp eax, 20
        setb al
        lea ecx, [r12 - 3]
        cmp ecx, 416
        setb dl
        and dl, al
        cmp dl, 1
        jne animage_LBB0_100
        mov eax, ecx
        xor edx, edx
        mov si, 22
        div si
        cmp dx, 18
        ja animage_LBB0_124
        cmp ecx, 263
        ja animage_LBB0_98
        movzx eax, ax
        mov dword[tool], eax
        mov byte[poly], 0
        jmp animage_LBB0_124
animage_LBB0_76:
        lea eax, [r12 - 253]
        cmp eax, -146
        setb al
        lea ecx, [r13 - 134]
        cmp ecx, -65
        setb cl
        or cl, al
        cmp cl, 1
        je animage_LBB0_77
        jmp animage_LBB0_124
animage_LBB0_87:
        cmp dword[menu], ecx
        mov eax, 0
        cmove ecx, eax
        mov dword[menu], ecx
        jmp animage_LBB0_124
animage_LBB0_100:
        lea eax, [r13 - 48]
        cmp eax, 21
        ja animage_LBB0_110
        cmp ecx, 94
        ja animage_LBB0_103
        movzx eax, cl
        mov cl, 19
        div cl
        inc al
        movzx eax, al
        mov dword[brush], eax
        jmp animage_LBB0_124
animage_LBB0_43:
        cmp r13d, 339
        jne animage_LBB0_45
        mov rax, qword[rbp - 48]
        mov byte[rax], 0
        jmp animage_LBB0_65
animage_LBB0_34:
        cmp eax, 5
        ja animage_LBB0_65
        lea ecx, [rbx - 48]
        cmp ecx, 10
        jb animage_LBB0_37
        or ebx, 32
        add ebx, -97
        cmp ebx, 5
        ja animage_LBB0_65
animage_LBB0_37:
        mov eax, eax
        lea rcx, [edit]
        mov byte[rax + rcx], r14b
        mov byte[rax + rcx + 1], 0
        jmp animage_LBB0_65
animage_LBB0_110:
        cmp ecx, 553
        setb al
        lea edx, [r13 - 357]
        cmp edx, 19
        setb dl
        and dl, al
        cmp dl, 1
        jne animage_LBB0_112
        mov dword[dragging], 2
        jmp animage_LBB0_124
animage_LBB0_45:
        lea edx, [rbx - 32]
        cmp r15d, 1
        push 5
        pop rcx
        push 127
        pop rsi
        cmove ecx, esi
        cmp edx, 94
        ja animage_LBB0_65
        cmp eax, ecx
        jae animage_LBB0_65
        cmp r15d, 1
        sete cl
        add ebx, -48
        cmp ebx, 10
        setb dl
        or dl, cl
        cmp dl, 1
        jne animage_LBB0_65
        mov eax, eax
        mov rcx, qword[rbp - 48]
        mov byte[rcx + rax], r14b
        mov byte[rcx + rax + 1], 0
        jmp animage_LBB0_65
animage_LBB0_98:
        lea eax, [r12 - 289]
        cmp eax, 43
        ja animage_LBB0_124
        lea eax, [r12 - 311]
        xor edi, edi
        cmp eax, 22
        setb dil
        call reflect
        jmp animage_LBB0_124
animage_LBB0_103:
        lea eax, [r12 - 107]
        cmp eax, 44
        ja animage_LBB0_108
        mov eax, dword[ink]
        push 20
        pop rcx
        xor edx, edx
        lea rdi, [click.hex]
animage_LBB0_105:
        cmp rdx, 6
        je animage_LBB0_106
        mov esi, eax
        shr esi, cl
        and esi, 15
        mov sil, byte[rsi + rdi]
        lea r8, [edit]
        mov byte[rdx + r8], sil
        inc rdx
        add ecx, -4
        jmp animage_LBB0_105
animage_LBB0_112:
        lea esi, [r13 - 74]
        cmp esi, 283
        setb al
        lea edx, [r12 - 556]
        cmp edx, 19
        setb dl
        and dl, al
        cmp dl, 1
        jne animage_LBB0_114
        mov dword[dragging], 3
        jmp animage_LBB0_124
animage_LBB0_108:
        lea eax, [r12 - 177]
        cmp eax, 113
        ja animage_LBB0_124
        movzx eax, al
        mov cl, 19
        div cl
        movzx eax, al
        and dword[pan_y], 0
        mov dword[zoom_index], eax
        and dword[pan_x], 0
        jmp animage_LBB0_124
animage_LBB0_106:
        mov byte[edit+6], 0
        mov dword[modal], 3
        jmp animage_LBB0_124
animage_LBB0_114:
        cmp esi, 283
        setae al
        cmp ecx, 553
        setae dl
        or dl, al
        jne animage_LBB0_124
        mov eax, dword[zoom_index]
        lea rdx, [zooms]
        mov r8d, dword[rdx + 4*rax]
        mov eax, ecx
        cdq
        idiv r8d
        mov edi, eax
        add edi, dword[pan_x]
        mov eax, esi
        cdq
        idiv r8d
        cmp edi, dword[width]
        jge animage_LBB0_124
        add eax, dword[pan_y]
        cmp eax, dword[height]
        jge animage_LBB0_124
        mov dword[dragging], 1
        mov esi, eax
        push 1
        pop rdx
        jmp animage_LBB0_123
animage_LBB0_132:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
blank:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r15d, edi
        lea eax, [r15 - 1]
        lea ecx, [rbx - 1]
        or ecx, eax
        xor r14d, r14d
        cmp ecx, 4095
        ja animage_LBB1_6
        mov edi, ebx
        imul edi, r15d
        cmp edi, 2097152
        ja animage_LBB1_6
        shl edi, 4
        add edi, 28
        call allocate
        test eax, eax
        je animage_LBB1_6
        mov edi, r15d
        mov esi, ebx
        call install
        mov eax, dword[area]
        mov rcx, qword[canvas]
        xor edx, edx
animage_LBB1_4:
        cmp rax, rdx
        je animage_LBB1_5
        mov dword[rcx + 4*rdx], 16777215
        inc rdx
        jmp animage_LBB1_4
animage_LBB1_5:
        mov byte[filename], 0
        and qword[status], 0
        push 1
        pop r14
animage_LBB1_6:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
load_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov r14, rdi
        xor r13d, r13d
        push 4
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r15d, r15d
        js animage_LBB2_47
        mov ebx, r15d
        and ebx, 2147483647
        xor r13d, r13d
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rbx
        xor edx, edx
        xor r8d, r8d
        call native_call
        cmp rax, 54
        jl animage_LBB2_46
        mov r12, rax
        xor r13d, r13d
        push 7
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je animage_LBB2_3
animage_LBB2_46:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
animage_LBB2_47:
        mov eax, r13d
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
animage_LBB2_3:
        lea rsi, [rbp - 176]
        push 54
        pop rdx
        mov edi, r15d
        call read_exact
        test eax, eax
        je animage_LBB2_46
        cmp word[rbp - 176], -9985
        jne animage_LBB2_8
        mov eax, dword[area]
        imul rax, rax, 12
        mov edx, dword[scratch_capacity]
        add rdx, rax
        lea rcx, [rbp - 224]
        mov edi, r15d
        mov r15, rdx
        mov rsi, r12
        mov r8d, 4096
        mov r9d, 2097152
        call k64_jpeg_file
        xor r13d, r13d
        test eax, eax
        jne animage_LBB2_46
        lea rdi, [rbp - 224]
        mov eax, dword[rdi + 16]
        mov esi, dword[rdi + 20]
        imul rsi, rax
        shl rsi, 4
        add rsi, 28
        mov rdx, r15
        call k64_install_image
        test eax, eax
        jne animage_LBB2_46
        mov rax, qword[rbp - 224]
        mov qword[arena], rax
        mov edi, dword[rbp - 208]
        mov esi, dword[rbp - 204]
        call install
        lea rdi, [filename]
        mov rsi, r14
        call copy_name
        and qword[status], 0
        push 1
        pop r13
        jmp animage_LBB2_46
animage_LBB2_8:
        mov eax, dword[rbp - 176]
        mov ecx, dword[rbp - 172]
        mov edx, eax
        xor edx, 1196314761
        xor ecx, 169478669
        or ecx, edx
        sete r9b
        jne animage_LBB2_10
        mov edx, dword[rbp - 160]
        mov r8d, dword[rbp - 156]
        bswap edx
        bswap r8d
        jmp animage_LBB2_11
animage_LBB2_10:
        mov edx, dword[rbp - 158]
        mov r8d, dword[rbp - 154]
animage_LBB2_11:
        mov edi, r8d
        neg edi
        cmovs edi, r8d
        test r9b, r9b
        mov esi, edi
        cmovne esi, r8d
        mov ecx, r9d
        not cl
        cmp ax, 19778
        setne al
        test cl, al
        jne animage_LBB2_46
        lea eax, [rdx - 1]
        lea ecx, [rsi - 1]
        or ecx, eax
        cmp ecx, 4095
        ja animage_LBB2_46
        mov ecx, esi
        imul ecx, edx
        cmp ecx, 2097152
        ja animage_LBB2_46
        mov byte[rbp - 80], r9b
        mov dword[rbp - 52], r8d
        mov dword[rbp - 72], edi
        mov qword[rbp - 88], rsi
        mov qword[rbp - 64], rdx
        mov eax, dword[area]
        cmp eax, ecx
        cmovle eax, ecx
        lea eax, [rax + 2*rax]
        mov qword[rbp - 192], rcx
        mov qword[rbp - 96], rax
        add eax, ecx
        lea edi, [4*rax + 28]
        call allocate
        test eax, eax
        je animage_LBB2_46
        mov r9d, dword[rbp - 96]
        shl r9, 2
        add r9, qword[arena]
        push 1
        pop rdi
        cmp byte[rbp - 80], 0
        je animage_LBB2_18
        mov edi, r15d
        mov rsi, r12
        mov rdx, r9
        mov r13, qword[rbp - 64]
        mov ecx, r13d
        mov r8d, dword[rbp - 52]
        mov r12, r9
        call decode_png
        test eax, eax
        je animage_LBB2_44
animage_LBB2_17:
        xor r13d, r13d
        jmp animage_LBB2_45
animage_LBB2_18:
        mov edx, dword[rbp - 162]
        xor r13d, r13d
        cmp rdx, 40
        jb animage_LBB2_45
        mov r11d, dword[rbp - 166]
        lea rax, [rdx + 14]
        cmp rax, r11
        ja animage_LBB2_45
        cmp word[rbp - 150], 1
        jne animage_LBB2_45
        cmp dword[rbp - 146], 0
        jne animage_LBB2_45
        movzx r8d, word[rbp - 148]
        movzx r10d, r8w
        mov ecx, dword[rbp - 154]
        mov dword[rbp - 100], ecx
        mov ecx, r10d
        and ecx, -17
        cmp ecx, 8
        je animage_LBB2_25
        cmp r10d, 32
        ja animage_LBB2_45
        mov ecx, r10d
        mov rsi, 4294967314
        bt rsi, rcx
        jae animage_LBB2_45
animage_LBB2_25:
        mov rcx, qword[rbp - 64]
        mov esi, ecx
        mov dword[rbp - 48], r10d
        imul esi, r10d
        add esi, 31
        shr esi, 3
        and esi, -4
        mov ecx, dword[rbp - 72]
        mov qword[rbp - 184], rsi
        imul rcx, rsi
        add rcx, r11
        cmp rcx, r12
        ja animage_LBB2_45
        mov qword[rbp - 112], 0
        cmp r8w, 8
        mov qword[rbp - 72], r9
        mov word[rbp - 54], r8w
        ja animage_LBB2_31
        mov r8d, dword[rbp - 130]
        mov esi, edi
        mov ecx, dword[rbp - 48]
        shl esi, cl
        test r8d, r8d
        cmove r8d, esi
        cmp r8d, esi
        ja animage_LBB2_17
        mov qword[rbp - 112], r8
        lea r12d, [4*r8]
        add rax, r12
        mov qword[rbp - 80], r11
        cmp rax, r11
        ja animage_LBB2_17
        add edx, 14
        xor r13d, r13d
        push 7
        pop rdi
        mov rsi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js animage_LBB2_45
        lea rsi, [palette]
        mov edi, r15d
        mov edx, r12d
        call read_exact
        test eax, eax
        mov r11, qword[rbp - 80]
        je animage_LBB2_45
animage_LBB2_31:
        push 7
        pop rdi
        mov rsi, rbx
        mov rdx, r11
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdx, qword[rbp - 64]
        mov r13d, 0
        test rax, rax
        js animage_LBB2_45
        push -1
        pop rax
        mov ecx, dword[rbp - 48]
        shl eax, cl
        not eax
        mov dword[rbp - 52], eax
        shr ecx, 3
        mov dword[rbp - 96], ecx
        mov eax, edx
        mov qword[rbp - 80], rax
        xor eax, eax
        mov r10, qword[rbp - 88]
animage_LBB2_33:
        mov dword[rbp - 44], eax
        cmp eax, r10d
        mov r13, qword[rbp - 64]
        mov r12, qword[rbp - 72]
        je animage_LBB2_44
        mov edi, r15d
        lea rsi, [row_bytes]
        mov rdx, qword[rbp - 184]
        call read_exact
        test eax, eax
        mov r10, qword[rbp - 88]
        movzx r11d, word[rbp - 54]
        mov r12d, dword[rbp - 48]
        mov r13, qword[rbp - 112]
        je animage_LBB2_43
        mov ecx, dword[rbp - 44]
        mov eax, ecx
        not eax
        add eax, r10d
        cmp dword[rbp - 100], 0
        cmovle eax, ecx
        imul eax, dword[rbp - 64]
        mov rcx, qword[rbp - 72]
        lea rax, [rcx + 4*rax]
        xor edx, edx
        xor esi, esi
        xor edi, edi
animage_LBB2_36:
        cmp qword[rbp - 80], rdi
        je animage_LBB2_42
        cmp r11w, 24
        jb animage_LBB2_39
        mov ecx, esi
        lea r9, [row_bytes]
        movzx r8d, word[rcx + r9]
        movzx ecx, byte[rcx + r9 + 2]
        shl ecx, 16
        or ecx, r8d
        jmp animage_LBB2_41
animage_LBB2_39:
        mov r9d, edx
        and r9d, 7
        add r9d, r12d
        mov ecx, edx
        shr ecx, 3
        lea r8, [row_bytes]
        movzx r8d, byte[rcx + r8]
        mov cl, 8
        sub cl, r9b
        shr r8d, cl
        and r8d, dword[rbp - 52]
        cmp r8d, r13d
        jae animage_LBB2_43
        mov ecx, r8d
        lea r8, [palette]
        mov ecx, dword[r8 + 4*rcx]
        mov r8d, 16777215
        and ecx, r8d
animage_LBB2_41:
        mov dword[rax + 4*rdi], ecx
        inc rdi
        add esi, dword[rbp - 96]
        add edx, r12d
        jmp animage_LBB2_36
animage_LBB2_42:
        mov eax, dword[rbp - 44]
        inc eax
        jmp animage_LBB2_33
animage_LBB2_43:
        cmp dword[rbp - 44], r10d
        mov r13, qword[rbp - 64]
        mov r12, qword[rbp - 72]
        jb animage_LBB2_17
animage_LBB2_44:
        mov rdi, qword[arena]
        mov rdx, qword[rbp - 192]
        shl edx, 2
        mov rsi, r12
        call memcpy
        mov edi, r13d
        mov rsi, qword[rbp - 88]
        call install
        lea rdi, [filename]
        mov rsi, r14
        call copy_name
        and qword[status], 0
        push 1
        pop rax
        mov r13d, eax
animage_LBB2_45:
        mov edi, dword[area]
        shl edi, 4
        add edi, 28
        call allocate
        mov eax, dword[area]
        lea eax, [4*rax + 28]
        mov dword[scratch_capacity], eax
        jmp animage_LBB2_46
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov eax, dword[zoom_index]
        lea rcx, [zooms]
        mov r13d, dword[rcx + 4*rax]
        mov ecx, dword[pan_x]
        mov esi, dword[width]
        lea eax, [r13 + 552]
        cdq
        idiv r13d
        sub esi, eax
        xor r14d, r14d
        test esi, esi
        cmovle esi, r14d
        cmp ecx, esi
        cmovl esi, ecx
        test ecx, ecx
        cmovs esi, r14d
        mov dword[pan_x], esi
        mov ecx, dword[pan_y]
        mov esi, dword[height]
        lea eax, [r13 + 282]
        cdq
        idiv r13d
        sub esi, eax
        test esi, esi
        cmovle esi, r14d
        cmp ecx, esi
        cmovl esi, ecx
        test ecx, ecx
        cmovs esi, r14d
        mov dword[pan_y], esi
        xor edi, edi
        xor esi, esi
        mov edx, 575
        mov ecx, 376
        mov r8d, 14011851
        call box
        push 20
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 575
        mov r8d, 15132390
        call box
        lea r12, [menu_x]
        lea r15, [menus.rel]
        push 5
        pop rbx
animage_LBB3_1:
        cmp r14, 16
        je animage_LBB3_2
        mov edi, dword[r14 + r12]
        add edi, 5
        movsxd rdx, dword[r14 + r15]
        add rdx, r15
        mov esi, ebx
        xor ecx, ecx
        call draw_label
        add r14, 4
        jmp animage_LBB3_1
animage_LBB3_2:
        lea r8, [tools_atlas]
        push 2
        pop rdi
        push 23
        pop rsi
        push 46
        pop rcx
        mov dword[rbp - 44], esi
        mov edx, 417
        call pixmap
        mov eax, dword[zoom_index]
        imul edi, eax, 19
        add edi, 177
        imul rax, rax, 1512
        lea r8, [zoom_atlas]
        add r8, rax
        push 48
        pop r12
        push 18
        pop r14
        push 21
        pop r15
        mov esi, r12d
        mov edx, r14d
        mov ecx, r15d
        call pixmap
        mov r8d, dword[ink]
        mov edi, 130
        mov esi, r12d
        mov edx, r15d
        mov ecx, r15d
        call box
        push 26
        pop rsi
        push 53
        pop rbx
        mov edi, 500
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 8947848
        mov r9d, 16777215
        call border
        mov edi, 500
        mov esi, r12d
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 8947848
        mov r9d, 16777215
        call border
        lea rdx, [animage_L_str_2]
        push 31
        pop r15
        xor r14d, r14d
        mov edi, 505
        mov esi, r15d
        xor ecx, ecx
        call draw_label
        mov esi, dword[last_x]
        lea r12, [rbp - 60]
        mov rdi, r12
        call digits
        mov edi, 519
        mov esi, r15d
        mov rdx, r12
        xor ecx, ecx
        call draw_label
        lea rdx, [animage_L_str_3]
        mov edi, 505
        mov esi, ebx
        xor ecx, ecx
        call draw_label
        mov esi, dword[last_y]
        mov rdi, r12
        call digits
        mov edi, 519
        mov esi, ebx
        mov rdx, r12
        xor ecx, ecx
        call draw_label
        mov rdi, 4301428964
animage_LBB3_3:
        mov r12d, dword[height]
        mov r15d, dword[pan_y]
        cmp r14, 283
        je animage_LBB3_20
        mov eax, r14d
        cdq
        idiv r13d
        mov ecx, eax
        add ecx, r15d
        cmp ecx, r12d
        jge animage_LBB3_20
        mov r8, qword[canvas]
        xor esi, esi
animage_LBB3_6:
        cmp rsi, 553
        je animage_LBB3_19
        mov eax, esi
        cdq
        idiv r13d
        add eax, dword[pan_x]
        mov edx, dword[width]
        cmp eax, edx
        jge animage_LBB3_19
        imul edx, ecx
        add edx, eax
        movsxd rdx, edx
        mov edx, dword[r8 + 4*rdx]
        cmp byte[sel], 1
        jne animage_LBB3_18
        mov r9d, dword[x1]
        cmp eax, r9d
        jl animage_LBB3_18
        mov r10d, dword[x2]
        cmp eax, r10d
        jg animage_LBB3_18
        mov r11d, dword[y1]
        cmp ecx, r11d
        jl animage_LBB3_18
        mov ebx, dword[y2]
        cmp ecx, ebx
        jg animage_LBB3_18
        cmp eax, r9d
        je animage_LBB3_17
        cmp eax, r10d
        je animage_LBB3_17
        cmp ecx, r11d
        je animage_LBB3_17
        cmp ecx, ebx
        jne animage_LBB3_18
animage_LBB3_17:
        lea eax, [r14 + rsi]
        mov r9d, edx
        xor r9d, 16777215
        test al, 2
        cmove edx, r9d
animage_LBB3_18:
        mov dword[rdi + 4*rsi], edx
        inc rsi
        jmp animage_LBB3_6
animage_LBB3_19:
        inc r14
        add rdi, 2300
        jmp animage_LBB3_3
animage_LBB3_20:
        push 3
        pop rdi
        push 15
        pop r14
        mov esi, 359
        mov edx, 553
        mov ecx, r14d
        mov r8d, 8947848
        mov r9d, 13421772
        call border
        push 74
        pop rsi
        mov edi, 558
        mov edx, r14d
        mov ecx, 283
        mov r8d, 8947848
        mov r9d, 13421772
        call border
        mov esi, dword[width]
        imul esi, r13d
        mov eax, 305809
        xor edx, edx
        idiv esi
        cmp eax, 13
        push 12
        pop r14
        cmovl eax, r14d
        mov ecx, 549
        cmp eax, ecx
        cmovl ecx, eax
        imul r12d, r13d
        mov eax, 80089
        xor edx, edx
        idiv r12d
        cmp eax, 13
        cmovge r14d, eax
        mov eax, 279
        cmp r14d, eax
        cmovge r14d, eax
        mov eax, dword[pan_x]
        imul eax, r13d
        imul eax, eax, 549
        cdq
        idiv esi
        lea edi, [rax + 5]
        push 11
        pop rbx
        mov esi, 361
        mov edx, ecx
        mov ecx, ebx
        mov r8d, 11184810
        call box
        imul r15d, r13d
        imul eax, r15d, 279
        cdq
        idiv r12d
        lea esi, [rax + 76]
        mov edi, 560
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 11184810
        call box
        mov rdx, qword[status]
        test rdx, rdx
        je animage_LBB3_22
        push 5
        pop rsi
        mov edi, 253
        mov ecx, 8921600
        call draw_label
animage_LBB3_22:
        mov eax, dword[menu]
        mov r12, rax
        test eax, eax
        lea rax, [menu_x]
        je animage_LBB3_26
        dec r12d
        mov ebx, dword[rax + 4*r12]
        lea rax, [lengths]
        mov r15d, dword[rax + 4*r12]
        imul ecx, r15d, 18
        add ecx, 2
        push 18
        pop rsi
        push 104
        pop rdx
        mov edi, ebx
        mov r8d, 8947848
        mov r9d, 15790320
        call border
        add ebx, 6
        mov dword[rbp - 48], ebx
        shl r12, 2
        xor r13d, r13d
        test r15d, r15d
        cmovle r15d, r13d
        shl r15, 3
        lea rbx, [entries.rel]
animage_LBB3_24:
        cmp r15, r13
        je animage_LBB3_26
        movsxd rax, dword[r12 + rbx]
        add rax, r13
        mov rdx, qword[rbx + rax]
        mov edi, dword[rbp - 48]
        mov r14d, dword[rbp - 44]
        mov esi, r14d
        xor ecx, ecx
        call draw_label
        add r14d, 18
        mov dword[rbp - 44], r14d
        add r13, 8
        jmp animage_LBB3_24
animage_LBB3_26:
        mov ebx, dword[modal]
        lea eax, [rbx - 1]
        cmp eax, 1
        ja animage_LBB3_33
        push 96
        pop rdi
        push 83
        pop rsi
        push 108
        pop rcx
        mov edx, 365
        mov r8d, 7829367
        mov r9d, 15263460
        call border
        cmp ebx, 1
        jne animage_LBB3_29
        lea rdx, [animage_L_str_4]
        push 110
        pop rdi
        push 93
        pop rsi
        xor r14d, r14d
        xor ecx, ecx
        call draw_label
        push 109
        pop rdi
        push 111
        pop rsi
        push 20
        pop rcx
        mov edx, 338
        mov r8d, 7829367
        mov r9d, 16777215
        call border
        lea rbx, [edit]
        mov rdi, rbx
        call count
        sub eax, 53
        cmovb eax, r14d
        add rbx, rax
        push 113
        pop rdi
        push 117
        pop rsi
        mov rdx, rbx
        jmp animage_LBB3_30
animage_LBB3_33:
        cmp ebx, 3
        jne animage_LBB3_32
        push 107
        pop rdi
        push 69
        pop rsi
        push 65
        pop rcx
        mov edx, 146
        mov r8d, 5592405
        mov r9d, 14011851
        call border
        push 110
        pop rbx
        push 83
        pop rdx
        push 21
        pop r14
        mov edi, ebx
        mov esi, ebx
        mov ecx, r14d
        mov r8d, 7829367
        mov r9d, 16777215
        call border
        lea rdx, [edit]
        push 114
        pop rdi
        push 116
        pop r15
        xor r12d, r12d
        mov esi, r15d
        xor ecx, ecx
        call draw_label
        push 51
        pop rdx
        mov edi, 198
        mov esi, ebx
        mov ecx, r14d
        mov r8d, 7829367
        mov r9d, 13421772
        call border
        lea rdx, [animage_L_str_7]
        mov edi, 215
        mov esi, r15d
        xor ecx, ecx
        call draw_label
        lea r14, [colors]
        push 16
        pop rbx
animage_LBB3_35:
        cmp r12, 16
        je animage_LBB3_32
        mov eax, r12d
        and eax, 7
        imul edi, eax, 18
        add edi, 109
        mov eax, r12d
        shr eax, 3
        imul esi, eax, 18
        add esi, 71
        mov r8d, dword[r14]
        mov edx, ebx
        mov ecx, ebx
        call box
        inc r12
        add r14, 4
        jmp animage_LBB3_35
animage_LBB3_29:
        lea rdx, [animage_L_str_5]
        push 110
        pop r15
        push 101
        pop rsi
        mov edi, r15d
        xor ecx, ecx
        call draw_label
        lea rdx, [animage_L_str_6]
        push 126
        pop rsi
        mov edi, r15d
        xor ecx, ecx
        call draw_label
        mov ebx, dword[field]
        test ebx, ebx
        mov r14d, 2258858
        mov r15d, 8947848
        mov r8d, 8947848
        cmove r8d, r14d
        push 95
        pop rsi
        push 102
        pop r12
        push 20
        pop r13
        mov edi, 219
        mov edx, r12d
        mov ecx, r13d
        mov r9d, 16777215
        call border
        cmp ebx, 1
        cmove r15d, r14d
        push 120
        pop rsi
        mov edi, 219
        mov edx, r12d
        mov ecx, r13d
        mov r8d, r15d
        mov r9d, 16777215
        call border
        lea rdx, [width_text]
        mov edi, 225
        push 101
        pop rsi
        xor ecx, ecx
        call draw_label
        lea rdx, [height_text]
        mov edi, 225
        push 126
        pop rsi
animage_LBB3_30:
        xor ecx, ecx
        call draw_label
        push 60
        pop rdx
        push 23
        pop rcx
        mov edi, 218
        mov esi, 154
        mov r8d, 7829367
        mov r9d, 13421772
        call border
        lea rdx, [animage_L_str_7]
        mov edi, 241
        mov esi, 161
        xor ecx, ecx
        call draw_label
        mov rdx, qword[status]
        test rdx, rdx
        je animage_LBB3_32
        push 109
        pop rdi
        mov esi, 179
        mov ecx, 8921600
        call draw_label
animage_LBB3_32:
        mov edi, 575
        mov esi, 376
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
        align 8
animage_LCPI4_0:
        dq 0x3fe0000000000000
stroke:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15d, edx
        mov ebx, esi
        mov r14d, edi
        mov eax, dword[tool]
        test edx, edx
        je animage_LBB4_8
        mov dword[first_x], r14d
        mov dword[first_y], ebx
        cmp eax, 5
        je animage_LBB4_4
        cmp eax, 11
        je animage_LBB4_4
        call snapshot
        mov eax, dword[tool]
animage_LBB4_4:
        cmp eax, 10
        jne animage_LBB4_7
        test byte[poly], 1
        je animage_LBB4_7
animage_LBB4_6:
        mov edi, dword[last_x]
        mov esi, dword[last_y]
        mov r8d, dword[ink]
        mov edx, r14d
        mov ecx, ebx
        call line
        mov byte[poly], 1
        jmp animage_LBB4_44
animage_LBB4_7:
        mov dword[last_x], r14d
        mov dword[last_y], ebx
animage_LBB4_8:
        lea ecx, [rax - 6]
        cmp ecx, 4
        jb animage_LBB4_17
        cmp eax, 2
        jb animage_LBB4_16
        je animage_LBB4_36
        cmp eax, 11
        je animage_LBB4_39
        cmp eax, 4
        je animage_LBB4_25
        cmp eax, 5
        je animage_LBB4_37
        cmp eax, 10
        je animage_LBB4_38
        cmp eax, 3
        jne animage_LBB4_44
animage_LBB4_16:
        mov edi, dword[last_x]
        mov esi, dword[last_y]
        mov r8d, 16777215
        cmp eax, 3
        jne animage_LBB4_22
        jmp animage_LBB4_23
animage_LBB4_17:
        mov rdi, qword[canvas]
        mov eax, dword[slot]
        add eax, 2
        push 3
        pop rcx
        xor edx, edx
        div ecx
        mov eax, dword[area]
        imul edx, eax
        lea rsi, [4*rdx]
        add rsi, qword[arena]
        shl eax, 2
        mov rdx, rax
        call memcpy
        mov eax, dword[tool]
        cmp eax, 9
        je animage_LBB4_42
        cmp eax, 7
        je animage_LBB4_40
        cmp eax, 8
        je animage_LBB4_41
        cmp eax, 6
        jne animage_LBB4_44
        mov edi, dword[first_x]
        mov esi, dword[first_y]
animage_LBB4_22:
        mov r8d, dword[ink]
animage_LBB4_23:
        mov edx, r14d
        mov ecx, ebx
animage_LBB4_24:
        call line
        jmp animage_LBB4_44
animage_LBB4_25:
        test r15d, r15d
        je animage_LBB4_44
        mov rsi, qword[canvas]
        mov edi, dword[width]
        mov eax, edi
        imul eax, ebx
        add eax, r14d
        movsxd rcx, eax
        mov r8d, dword[rsi + 4*rcx]
        mov r9d, dword[ink]
        cmp r8d, r9d
        je animage_LBB4_44
        mov rcx, qword[arena]
        mov r10d, dword[area]
        lea edx, [r10 + 2*r10]
        lea r11, [rcx + 4*rdx]
        mov dword[r11], eax
        mov eax, eax
        mov dword[rsi + 4*rax], r9d
        push 1
        pop r15
        xor r12d, r12d
animage_LBB4_28:
        mov eax, r15d
        cmp r12, rax
        jae animage_LBB4_44
        mov ecx, dword[r11 + 4*r12]
        mov eax, ecx
        cdq
        idiv edi
        lea eax, [rcx - 1]
        cmp edx, 1
        mov r13d, 0
        sbb r13d, r13d
        or r13d, eax
        inc edx
        lea eax, [rcx + 1]
        cmp edx, edi
        push -1
        pop rdx
        cmovge eax, edx
        mov dword[rbp - 64], r13d
        mov dword[rbp - 60], eax
        mov eax, ecx
        sub eax, edi
        mov dword[rbp - 56], eax
        add ecx, edi
        mov dword[rbp - 52], ecx
        xor eax, eax
animage_LBB4_30:
        cmp rax, 4
        je animage_LBB4_35
        mov ecx, dword[rbp + 4*rax - 64]
        cmp ecx, r10d
        jae animage_LBB4_34
        movsxd rdx, ecx
        cmp dword[rsi + 4*rdx], r8d
        jne animage_LBB4_34
        mov dword[rsi + 4*rdx], r9d
        mov edx, r15d
        inc r15d
        mov dword[r11 + 4*rdx], ecx
animage_LBB4_34:
        inc rax
        jmp animage_LBB4_30
animage_LBB4_35:
        inc r12
        jmp animage_LBB4_28
animage_LBB4_36:
        mov edx, dword[ink]
        mov edi, r14d
        mov esi, ebx
        call stamp
        jmp animage_LBB4_44
animage_LBB4_37:
        mov rax, qword[canvas]
        mov ecx, dword[width]
        imul ecx, ebx
        add ecx, r14d
        movsxd rcx, ecx
        mov edx, 16777215
        and edx, dword[rax + 4*rcx]
        mov dword[ink], edx
        jmp animage_LBB4_44
animage_LBB4_38:
        test r15d, r15d
        jne animage_LBB4_6
        jmp animage_LBB4_44
animage_LBB4_39:
        mov eax, dword[first_x]
        mov ecx, dword[first_y]
        mov byte[sel], 1
        cmp eax, r14d
        mov edx, r14d
        cmovl edx, eax
        mov dword[x1], edx
        cmovle eax, r14d
        mov dword[x2], eax
        cmp ecx, ebx
        mov eax, ebx
        cmovl eax, ecx
        mov dword[y1], eax
        cmovle ecx, ebx
        mov dword[y2], ecx
        jmp animage_LBB4_44
animage_LBB4_40:
        mov r15d, dword[first_x]
        mov r12d, dword[first_y]
        mov r13d, dword[ink]
        mov edi, r15d
        mov esi, r12d
        mov edx, r14d
        mov ecx, r12d
        mov r8d, r13d
        call line
        mov edi, r14d
        mov esi, r12d
        mov edx, r14d
        mov ecx, ebx
        mov r8d, r13d
        call line
        mov edi, r14d
        mov esi, ebx
        mov edx, r15d
        mov ecx, ebx
        mov r8d, r13d
        call line
        mov edi, r15d
        mov esi, ebx
        mov edx, r15d
        mov ecx, r12d
        mov r8d, r13d
        jmp animage_LBB4_24
animage_LBB4_41:
        mov edi, dword[first_x]
        mov ecx, r14d
        sub ecx, edi
        mov r8d, dword[first_y]
        mov esi, ebx
        sub esi, r8d
        push 2
        pop r9
        mov eax, ecx
        cdq
        idiv r9d
        add edi, eax
        mov eax, esi
        cdq
        idiv r9d
        imul ecx, ecx
        imul esi, esi
        add esi, ecx
        cvtsi2sd xmm0, esi
        sqrtsd xmm0, xmm0
        addsd xmm0, qword[animage_LCPI4_0]
        add r8d, eax
        cvttsd2si eax, xmm0
        cdq
        idiv r9d
        cmp edi, r8d
        mov ecx, r8d
        cmovl ecx, edi
        mov edx, dword[width]
        mov esi, dword[brush]
        sub edx, edi
        sub edx, esi
        mov r9d, dword[height]
        add esi, r8d
        sub r9d, esi
        cmp edx, r9d
        cmovl r9d, edx
        cmp ecx, r9d
        cmovl r9d, ecx
        cmp eax, r9d
        cmovl r9d, eax
        xor ecx, ecx
        test r9d, r9d
        cmovg ecx, r9d
        mov esi, r8d
        sub esi, ecx
        lea edx, [rcx + rdi]
        sub edi, ecx
        add ecx, r8d
        jmp animage_LBB4_43
animage_LBB4_42:
        mov edi, dword[first_x]
        mov esi, dword[first_y]
        mov edx, r14d
        mov ecx, ebx
animage_LBB4_43:
        call ellipse
animage_LBB4_44:
        mov dword[last_x], r14d
        mov dword[last_y], ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edx, edi
        xor ebx, ebx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js animage_LBB5_1
        mov qword[arena], rax
        push 1
        pop rbx
        jmp animage_LBB5_3
animage_LBB5_1:
        lea rax, [animage_L_str_1]
        mov qword[status], rax
animage_LBB5_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
install:
        push rbp
        mov rbp, rsp
        mov dword[width], edi
        and dword[forward], 0
        mov dword[height], esi
        and dword[back], 0
        imul esi, edi
        and dword[slot], 0
        mov dword[area], esi
        and dword[zoom_index], 0
        mov rax, qword[arena]
        and dword[pan_y], 0
        mov qword[canvas], rax
        and dword[pan_x], 0
        and dword[dragging], 0
        xor eax, eax
        mov byte[poly], al
        mov byte[sel], al
        lea eax, [4*rsi + 28]
        mov dword[scratch_capacity], eax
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
animage_LBB7_1:
        test ebx, ebx
        je animage_LBB7_2
        mov eax, 32768
        cmp ebx, eax
        mov ecx, 32768
        cmovl ecx, ebx
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        sub ebx, eax
        add r14, rax
        test rax, rax
        jg animage_LBB7_1
        jmp animage_LBB7_4
animage_LBB7_2:
        push 1
        pop rax
        mov r13d, eax
animage_LBB7_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
copy_name:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call count
        cmp eax, 127
        push 127
        pop r15
        cmovb r15d, eax
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r15
        call memcpy
        mov byte[r14 + r15], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
count:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
animage_LBB9_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne animage_LBB9_1
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add edx, edi
        mov eax, 575
        cmp edx, eax
        cmovge edx, eax
        add ecx, esi
        mov eax, 376
        cmp ecx, eax
        cmovge ecx, eax
        xor eax, eax
        test esi, esi
        cmovle esi, eax
        test edi, edi
        cmovg eax, edi
        movsxd rdx, edx
        movsxd rcx, ecx
        imul r9, rsi, 2300
        mov rdi, 4301258752
        add rdi, r9
animage_LBB10_1:
        cmp rsi, rcx
        jge animage_LBB10_6
        mov r9, rax
animage_LBB10_3:
        cmp r9, rdx
        jge animage_LBB10_4
        mov dword[rdi + 4*r9], r8d
        inc r9
        jmp animage_LBB10_3
animage_LBB10_4:
        inc rsi
        add rdi, 2300
        jmp animage_LBB10_1
animage_LBB10_6:
        pop rbp
        ret
draw_label:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdx
        mov r15d, esi
        mov r12d, edi
        call glyphs
        movsxd rdx, r15d
        movsxd rcx, r12d
        imul rdx, rdx, 2300
        lea rsi, [rdx + 4*rcx]
        mov rdx, 4301258752
        add rdx, rsi
animage_LBB11_1:
        cmp byte[r14], 0
        je animage_LBB11_11
        cmp rcx, 569
        jg animage_LBB11_11
        mov rsi, rdx
        xor edi, edi
animage_LBB11_4:
        cmp rdi, 9
        je animage_LBB11_12
        xor r8d, r8d
animage_LBB11_6:
        cmp r8, 5
        je animage_LBB11_7
        movzx r9d, byte[r14]
        lea r9d, [r9 + 8*r9]
        add r9d, edi
        movzx r9d, byte[rax + r9]
        bt r9d, r8d
        jae animage_LBB11_10
        mov dword[rsi + 4*r8], ebx
animage_LBB11_10:
        inc r8
        jmp animage_LBB11_6
animage_LBB11_7:
        inc rdi
        add rsi, 2300
        jmp animage_LBB11_4
animage_LBB11_12:
        inc r14
        add rcx, 6
        add rdx, 24
        jmp animage_LBB11_1
animage_LBB11_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
pixmap:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, r8
        mov r14d, edx
        mov eax, edi
        shl r14d, 2
        mov edx, esi
        mov r12d, ecx
        imul rcx, rdx, 2300
        lea rax, [rcx + 4*rax]
        mov r15, 4301258752
        add r15, rax
animage_LBB12_1:
        sub r12, 1
        jb animage_LBB12_2
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        add r15, 2300
        add rbx, r14
        jmp animage_LBB12_1
animage_LBB12_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
border:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r9d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        call box
        inc r13d
        inc r12d
        add r15d, -2
        add r14d, -2
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp box
digits:
        xor ecx, ecx
        push 10
        pop r8
animage_LBB14_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rdi + rcx], dl
        inc rcx
        cmp esi, 9
        mov esi, eax
        ja animage_LBB14_1
        push rbp
        mov rbp, rsp
        mov rax, rcx
        shr rax, 1
        neg rax
        lea edx, [rcx - 1]
        movsxd rdx, edx
        add rdx, rdi
        xor esi, esi
        mov r8, rdi
animage_LBB14_3:
        cmp rax, rsi
        je animage_LBB14_4
        mov r9b, byte[r8]
        mov r10b, byte[rdx + rsi]
        mov byte[r8], r10b
        mov byte[rdx + rsi], r9b
        dec rsi
        inc r8
        jmp animage_LBB14_3
animage_LBB14_4:
        mov byte[rdi + rcx], 0
        pop rbp
        ret
accept:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[modal]
        cmp eax, 1
        je animage_LBB15_9
        cmp eax, 2
        je animage_LBB15_11
        cmp eax, 3
        jne animage_LBB15_13
        lea rbx, [edit]
        mov rdi, rbx
        call count
        cmp eax, 6
        jne animage_LBB15_13
        xor eax, eax
        xor ecx, ecx
animage_LBB15_5:
        cmp rax, 6
        je animage_LBB15_8
        movsx edx, byte[rax + rbx]
        lea esi, [rdx - 48]
        lea edi, [rdx - 48]
        or edx, 32
        add edx, -87
        cmp sil, 10
        cmovb edx, edi
        cmp edx, 15
        ja animage_LBB15_13
        shl ecx, 4
        or edx, ecx
        inc rax
        mov ecx, edx
        jmp animage_LBB15_5
animage_LBB15_11:
        lea rdi, [width_text]
        call parse
        mov ebx, eax
        lea rdi, [height_text]
        call parse
        mov edi, ebx
        mov esi, eax
        call blank
        test eax, eax
        jne animage_LBB15_10
        lea rax, [animage_L_str_36]
        mov qword[status], rax
        jmp animage_LBB15_13
animage_LBB15_9:
        lea rdi, [edit]
        call save_file
        test eax, eax
        jne animage_LBB15_10
        jmp animage_LBB15_13
animage_LBB15_8:
        mov dword[ink], ecx
animage_LBB15_10:
        and dword[modal], 0
animage_LBB15_13:
        add rsp, 8
        pop rbx
        pop rbp
        ret
action:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        and dword[menu], 0
        and qword[status], 0
        mov r12d, esi
        mov byte[poly], 0
        cmp edi, 2
        je animage_LBB16_79
        cmp edi, 1
        je animage_LBB16_19
        test edi, edi
        jne animage_LBB16_78
        cmp r12d, 1
        je animage_LBB16_6
        test r12d, r12d
        jne animage_LBB16_7
        mov dword[modal], 2
        and dword[field], 0
        mov esi, dword[width]
        lea rdi, [width_text]
        call digits
        mov esi, dword[height]
        lea rdi, [height_text]
        call digits
        jmp animage_LBB16_7
animage_LBB16_19:
        cmp r12d, 1
        ja animage_LBB16_26
        test r12d, r12d
        setne al
        mov ecx, dword[forward]
        test ecx, ecx
        setne dl
        and dl, al
        push 3
        pop rsi
        cmp dl, 1
        jne animage_LBB16_22
        mov eax, dword[slot]
        inc eax
        xor edx, edx
        div esi
        mov dword[slot], edx
        dec ecx
        mov dword[forward], ecx
        lea rax, [back]
        mov ecx, dword[back]
        jmp animage_LBB16_24
animage_LBB16_79:
        mov dword[tool], r12d
        jmp animage_LBB16_80
animage_LBB16_78:
        mov edi, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp reflect
animage_LBB16_6:
        call open_file_dialog
animage_LBB16_7:
        cmp r12d, 2
        setne cl
        mov al, byte[filename]
        test al, al
        sete dl
        or dl, cl
        jne animage_LBB16_9
        lea rdi, [filename]
        call save_file
        mov al, byte[filename]
        jmp animage_LBB16_10
animage_LBB16_9:
        cmp r12d, 3
        jne animage_LBB16_10
        mov dword[modal], 1
        test al, al
        je animage_LBB16_13
        lea rsi, [filename]
        jmp animage_LBB16_16
animage_LBB16_10:
        cmp r12d, 2
        jne animage_LBB16_17
        test al, al
        jne animage_LBB16_17
        mov dword[modal], 1
animage_LBB16_13:
        lea rsi, [animage_L_str_42]
animage_LBB16_16:
        lea rdi, [edit]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp copy_name
animage_LBB16_17:
        cmp r12d, 4
        jne animage_LBB16_80
        mov byte[quit], 1
        jmp animage_LBB16_80
animage_LBB16_22:
        test r12d, r12d
        sete al
        mov edi, dword[back]
        test edi, edi
        setne r8b
        and r8b, al
        mov edx, dword[slot]
        cmp r8b, 1
        jne animage_LBB16_25
        add edx, 2
        mov eax, edx
        xor edx, edx
        div esi
        mov dword[slot], edx
        dec edi
        mov dword[back], edi
        lea rax, [forward]
animage_LBB16_24:
        inc ecx
        mov dword[rax], ecx
animage_LBB16_25:
        imul edx, dword[area]
        shl rdx, 2
        add rdx, qword[arena]
        mov qword[canvas], rdx
        mov byte[poly], 0
animage_LBB16_26:
        cmp r12d, 2
        je animage_LBB16_31
        cmp r12d, 3
        je animage_LBB16_44
        cmp r12d, 6
        je animage_LBB16_77
        cmp r12d, 5
        je animage_LBB16_74
        cmp r12d, 4
        jne animage_LBB16_80
animage_LBB16_31:
        cmp byte[sel], 1
        jne animage_LBB16_39
        mov rax, qword[arena]
        mov qword[rbp - 64], rax
        imul r14d, dword[area], 3
        lea rdi, [rax + 4*r14]
        mov qword[rbp - 56], rdi
        mov r13d, dword[x2]
        sub r13d, dword[x1]
        inc r13d
        mov ebx, dword[y2]
        sub ebx, dword[y1]
        inc ebx
        mov eax, r13d
        imul eax, ebx
        lea r15d, [rax + 2*rax]
        add r15d, 28
        push 28
        pop rdx
        xor esi, esi
        call memset
        mov rdi, qword[rbp - 56]
        mov dword[rbp - 44], r15d
        mov esi, r15d
        call put32
        mov r15, qword[rbp - 64]
        lea rdi, [r15 + 4*r14]
        add rdi, 4
        push 1
        pop rsi
        call put32
        lea rdi, [r15 + 4*r14]
        add rdi, 8
        mov esi, r13d
        call put32
        lea rdi, [r15 + 4*r14]
        add rdi, 12
        mov esi, ebx
        call put32
        lea rdi, [r15 + 4*r14]
        add rdi, 16
        push 24
        pop rsi
        call put32
        lea rax, [r15 + 4*r14]
        add rax, 28
        movsxd rcx, dword[y1]
        movsxd rdx, dword[y2]
        movsxd rsi, dword[x1]
        movsxd rdi, dword[x2]
        movsxd r8, dword[width]
        mov r9, rcx
        imul r9, r8
        shl r9, 2
        add r9, qword[canvas]
        shl r8, 2
animage_LBB16_33:
        cmp rcx, rdx
        jg animage_LBB16_38
        mov r10, rsi
animage_LBB16_35:
        cmp r10, rdi
        jg animage_LBB16_36
        mov ebx, dword[r9 + 4*r10]
        mov byte[rax], bl
        mov byte[rax + 1], bh
        shr ebx, 16
        mov byte[rax + 2], bl
        add rax, 3
        inc r10
        jmp animage_LBB16_35
animage_LBB16_36:
        inc rcx
        add r9, r8
        jmp animage_LBB16_33
animage_LBB16_38:
        mov ecx, dword[rbp - 44]
        push 13
        pop rdi
        push 6
        pop rsi
        push 1
        pop r8
        mov rdx, qword[rbp - 56]
        call native_call
        test rax, rax
        js animage_LBB16_39
        cmp r12d, 6
        je animage_LBB16_77
        cmp r12d, 4
        je animage_LBB16_66
        cmp r12d, 5
        je animage_LBB16_74
        cmp r12d, 3
        jne animage_LBB16_80
animage_LBB16_44:
        push 13
        pop rdi
        push 4
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle animage_LBB16_80
        mov rbx, rax
        dec rbx
        mov edi, ebx
        call image_item_size
        mov r15, rax
        add rax, -8388609
        cmp rax, -8388581
        jb animage_LBB16_80
        mov eax, dword[scratch_capacity]
        cmp r15, rax
        jbe animage_LBB16_49
        imul eax, dword[area], 12
        lea edi, [r15 + rax]
        call allocate
        test eax, eax
        je animage_LBB16_80
        mov dword[scratch_capacity], r15d
animage_LBB16_49:
        imul r14d, dword[area], 3
        shl r14, 2
        add r14, qword[arena]
        push 13
        pop rdi
        push 5
        pop rsi
        mov rdx, rbx
        mov rcx, r14
        mov r8, r15
        call native_call
        cmp rax, r15
        jne animage_LBB16_80
        mov eax, dword[r14]
        cmp r15, rax
        jne animage_LBB16_80
        cmp dword[r14 + 4], 1
        jne animage_LBB16_80
        mov esi, dword[r14 + 8]
        mov r13d, dword[r14 + 12]
        lea eax, [rsi - 1]
        lea ecx, [r13 - 1]
        or ecx, eax
        cmp ecx, 4096
        setae cl
        mov eax, r13d
        imul eax, esi
        cmp eax, 2097153
        setae dl
        or dl, cl
        jne animage_LBB16_80
        cmp dword[r14 + 16], 24
        jne animage_LBB16_80
        lea eax, [rax + 2*rax]
        add eax, 28
        cmp eax, r15d
        jne animage_LBB16_80
        mov qword[rbp - 64], rsi
        xor r15d, r15d
        cmp byte[sel], 0
        mov dword[rbp - 44], 0
        mov ebx, 0
        je animage_LBB16_57
        mov eax, dword[x1]
        mov dword[rbp - 44], eax
        mov ebx, dword[y1]
animage_LBB16_57:
        call snapshot
        mov eax, dword[height]
        sub eax, ebx
        cmp r13d, eax
        cmovl eax, r13d
        mov ecx, dword[width]
        mov edx, ecx
        mov r8d, dword[rbp - 44]
        sub edx, r8d
        mov rdi, qword[rbp - 64]
        cmp edi, edx
        cmovl edx, edi
        test edx, edx
        cmovle edx, r15d
        mov rsi, qword[canvas]
        test eax, eax
        cmovle eax, r15d
        mov dword[rbp - 56], ecx
        imul ebx, ecx
        add ebx, r8d
        lea edi, [rdi + 2*rdi]
        xor r8d, r8d
animage_LBB16_58:
        cmp r8d, eax
        je animage_LBB16_63
        mov r9, rdx
        mov r10d, r15d
        mov r11d, ebx
animage_LBB16_60:
        sub r9, 1
        jb animage_LBB16_61
        mov r13d, r10d
        movzx ecx, word[r14 + r13 + 28]
        movzx r13d, byte[r14 + r13 + 30]
        shl r13d, 16
        or r13d, ecx
        movsxd r11, r11d
        mov dword[rsi + 4*r11], r13d
        inc r11d
        add r10d, 3
        jmp animage_LBB16_60
animage_LBB16_61:
        inc r8d
        add ebx, dword[rbp - 56]
        add r15d, edi
        jmp animage_LBB16_58
animage_LBB16_39:
        lea rax, [animage_L_str_43]
        mov qword[status], rax
        jmp animage_LBB16_80
animage_LBB16_63:
        cmp r12d, 6
        je animage_LBB16_77
        cmp r12d, 5
        je animage_LBB16_74
        cmp r12d, 4
        jne animage_LBB16_80
animage_LBB16_66:
        call snapshot
        mov r14d, dword[y1]
        mov ebx, dword[y2]
        mov eax, dword[x1]
        mov dword[rbp - 56], eax
        mov r13d, dword[x2]
animage_LBB16_67:
        cmp r14d, ebx
        jg animage_LBB16_72
        mov r15d, dword[rbp - 56]
animage_LBB16_69:
        cmp r15d, r13d
        jg animage_LBB16_70
        mov edi, r15d
        mov esi, r14d
        mov edx, 16777215
        call dot
        inc r15d
        jmp animage_LBB16_69
animage_LBB16_70:
        inc r14d
        jmp animage_LBB16_67
animage_LBB16_72:
        cmp r12d, 6
        je animage_LBB16_77
        cmp r12d, 5
        jne animage_LBB16_80
animage_LBB16_74:
        call snapshot
        mov eax, dword[area]
        mov rcx, qword[canvas]
        xor edx, edx
animage_LBB16_75:
        cmp rax, rdx
        je animage_LBB16_76
        mov dword[rcx + 4*rdx], 16777215
        inc rdx
        jmp animage_LBB16_75
animage_LBB16_76:
        mov byte[sel], 0
        cmp r12d, 6
        jne animage_LBB16_80
animage_LBB16_77:
        mov eax, dword[width]
        dec eax
        mov ecx, dword[height]
        dec ecx
        mov byte[sel], 1
        mov edx, eax
        sar edx, 31
        and edx, eax
        xor esi, esi
        test eax, eax
        mov dword[x1], edx
        cmovle eax, esi
        mov dword[x2], eax
        mov eax, ecx
        sar eax, 31
        and eax, ecx
        test ecx, ecx
        mov dword[y1], eax
        cmovle ecx, esi
        mov dword[y2], ecx
animage_LBB16_80:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
save_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r15, rdi
        lea rsi, [animage_L_str_37]
        call suffix
        test eax, eax
        jne animage_LBB17_3
        lea rsi, [animage_L_str_38]
        mov rdi, r15
        call suffix
        test eax, eax
        je animage_LBB17_2
animage_LBB17_3:
        xor ebx, ebx
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r12, [animage_L_str_41]
        test rax, rax
        js animage_LBB17_20
        lea rsi, [animage_L_str_38]
        mov rdi, r15
        call suffix
        mov r14, qword[canvas]
        mov r13d, dword[width]
        mov edx, dword[height]
        test eax, eax
        je animage_LBB17_8
        mov rdi, r14
        mov esi, r13d
        call encode_png
        test eax, eax
        je animage_LBB17_6
        jmp animage_LBB17_7
animage_LBB17_8:
        mov qword[rbp - 56], r15
        xorps xmm0, xmm0
        lea rdi, [rbp - 126]
        movaps dqword[rdi + 30], xmm0
        and qword[rdi + 44], 0
        movaps dqword[rdi - 2], xmm0
        movaps dqword[rdi + 14], xmm0
        lea r15d, [r13 + 2*r13 + 3]
        and r15d, -4
        mov word[rdi - 2], 19778
        mov ebx, r15d
        imul ebx, edx
        lea esi, [rbx + 54]
        mov r12, rdx
        call put32
        lea rdi, [rbp - 118]
        push 54
        pop rsi
        call put32
        lea rdi, [rbp - 114]
        push 40
        pop rsi
        call put32
        lea rdi, [rbp - 110]
        mov qword[rbp - 48], r13
        mov esi, r13d
        call put32
        lea r13, [rbp - 106]
        mov rdi, r13
        mov esi, r12d
        call put32
        mov byte[r13 + 4], 1
        mov byte[r13 + 6], 24
        lea rdi, [rbp - 94]
        mov esi, ebx
        call put32
        push 11
        pop rdi
        push 7
        pop rsi
        lea rdx, [rbp - 128]
        push 54
        pop rcx
        xor r8d, r8d
        call native_call
        test rax, rax
        js animage_LBB17_17
        mov rdx, r12
        mov rcx, qword[rbp - 48]
        lea eax, [rcx + 2*rcx]
        mov r13d, r15d
        mov eax, eax
        mov qword[rbp - 64], rax
        lea r15d, [r12 - 1]
        imul r15d, ecx
        lea r12, [rcx + 2*rcx]
        lea rbx, [row_bytes]
animage_LBB17_10:
        dec edx
        js animage_LBB17_11
        mov qword[rbp - 72], rdx
        mov eax, r15d
        xor ecx, ecx
animage_LBB17_13:
        cmp r12, rcx
        je animage_LBB17_14
        mov edx, eax
        mov edx, dword[r14 + 4*rdx]
        mov byte[rcx + rbx], dl
        mov byte[rcx + rbx + 1], dh
        shr edx, 16
        mov byte[rcx + rbx + 2], dl
        add rcx, 3
        inc eax
        jmp animage_LBB17_13
animage_LBB17_14:
        mov rax, qword[rbp - 64]
animage_LBB17_15:
        cmp rax, r13
        jae animage_LBB17_16
        mov byte[rax + rbx], 0
        inc rax
        jmp animage_LBB17_15
animage_LBB17_16:
        push 11
        pop rdi
        push 7
        pop rsi
        mov rdx, rbx
        mov rcx, r13
        xor r8d, r8d
        call native_call
        sub r15d, dword[rbp - 48]
        test rax, rax
        mov rdx, qword[rbp - 72]
        jns animage_LBB17_10
animage_LBB17_17:
        lea r12, [animage_L_str_41]
        jmp animage_LBB17_7
animage_LBB17_2:
        xor ebx, ebx
        lea r12, [animage_L_str_39]
        jmp animage_LBB17_20
animage_LBB17_11:
        mov r15, qword[rbp - 56]
        lea r12, [animage_L_str_41]
animage_LBB17_6:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je animage_LBB17_19
animage_LBB17_7:
        xor ebx, ebx
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
animage_LBB17_20:
        mov qword[status], r12
        mov eax, ebx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
animage_LBB17_19:
        lea rdi, [filename]
        mov rsi, r15
        call copy_name
        push 1
        pop rbx
        lea r12, [animage_L_str_40]
        jmp animage_LBB17_20
parse:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
animage_LBB18_1:
        movsx edx, byte[rdi]
        test edx, edx
        je animage_LBB18_2
        xor eax, eax
        cmp dl, 48
        jl animage_LBB18_3
        cmp dl, 57
        ja animage_LBB18_3
        cmp ecx, 4096
        ja animage_LBB18_3
        imul eax, ecx, 10
        inc rdi
        lea ecx, [rax + rdx]
        add ecx, -48
        jmp animage_LBB18_1
animage_LBB18_2:
        mov eax, ecx
animage_LBB18_3:
        pop rbp
        ret
suffix:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        call count
        mov r15d, eax
        mov rdi, rbx
        call count
        xor ecx, ecx
        sub r15d, eax
        jl animage_LBB19_5
        movsxd rdx, eax
        movsxd rsi, r15d
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        add r14, rsi
animage_LBB19_2:
        mov rsi, rcx
        cmp rax, rcx
        je animage_LBB19_4
        mov dil, byte[rbx + rsi]
        xor dil, byte[r14 + rsi]
        lea rcx, [rsi + 1]
        test dil, -33
        je animage_LBB19_2
animage_LBB19_4:
        xor ecx, ecx
        cmp rsi, rdx
        setge cl
animage_LBB19_5:
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
put32:
        push rbp
        mov rbp, rsp
        xor eax, eax
animage_LBB20_1:
        cmp rax, 4
        je animage_LBB20_2
        mov byte[rdi + rax], sil
        shr esi, 8
        inc rax
        jmp animage_LBB20_1
animage_LBB20_2:
        pop rbp
        ret
snapshot:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[slot]
        inc eax
        push 3
        pop rcx
        xor edx, edx
        div ecx
        mov ebx, edx
        mov dword[slot], edx
        mov edx, dword[area]
        imul ebx, edx
        shl rbx, 2
        add rbx, qword[arena]
        mov rsi, qword[canvas]
        shl edx, 2
        mov rdi, rbx
        call memcpy
        mov qword[canvas], rbx
        mov eax, dword[back]
        cmp eax, 1
        jg animage_LBB21_2
        inc eax
        mov dword[back], eax
animage_LBB21_2:
        and dword[forward], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
dot:
        mov eax, dword[width]
        cmp edi, eax
        jae animage_LBB22_3
        cmp esi, dword[height]
        jae animage_LBB22_3
        push rbp
        mov rbp, rsp
        mov rcx, qword[canvas]
        imul eax, esi
        add eax, edi
        cdqe
        mov dword[rcx + 4*rax], edx
        pop rbp
animage_LBB22_3:
        ret
reflect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, edi
        call snapshot
        mov ecx, dword[width]
        cmp byte[sel], 0
        je animage_LBB23_1
        mov r13d, dword[x1]
        mov edi, dword[x2]
        mov r9d, dword[y1]
        mov r11d, dword[y2]
        jmp animage_LBB23_3
animage_LBB23_1:
        lea edi, [rcx - 1]
        mov r11d, dword[height]
        dec r11d
        xor r13d, r13d
        xor r9d, r9d
animage_LBB23_3:
        lea eax, [r11 + r9]
        mov dword[rbp - 44], eax
        lea eax, [r11 + r9]
        dec eax
        push 2
        pop r8
        cdq
        idiv r8d
        mov esi, eax
        lea eax, [rdi + r13]
        dec eax
        cdq
        idiv r8d
        test ebx, ebx
        mov rdx, qword[canvas]
        cmove esi, r11d
        mov dword[rbp - 48], esi
        mov r11d, r9d
        imul r11d, ecx
        lea r8d, [rdi + r11]
        mov qword[rbp - 64], rcx
        mov qword[rbp - 56], r13
animage_LBB23_4:
        cmp r9d, dword[rbp - 48]
        jg animage_LBB23_12
        mov esi, dword[rbp - 44]
        mov r15d, esi
        sub r15d, r9d
        imul r15d, ecx
        mov r14d, r8d
animage_LBB23_6:
        test ebx, ebx
        je animage_LBB23_7
        cmp r13d, edi
        jg animage_LBB23_9
        lea r12d, [r15 + r13]
        jmp animage_LBB23_11
animage_LBB23_7:
        mov r12d, r14d
        cmp r13d, eax
        jg animage_LBB23_9
animage_LBB23_11:
        lea r10d, [r11 + r13]
        mov ecx, dword[rdx + 4*r10]
        mov r12d, r12d
        mov esi, dword[rdx + 4*r12]
        mov dword[rdx + 4*r10], esi
        mov dword[rdx + 4*r12], ecx
        inc r13d
        dec r14d
        jmp animage_LBB23_6
animage_LBB23_9:
        inc r9d
        mov rcx, qword[rbp - 64]
        add r8d, ecx
        add r11d, ecx
        mov r13, qword[rbp - 56]
        jmp animage_LBB23_4
animage_LBB23_12:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 68], r8d
        mov r12d, edi
        xor eax, eax
        mov edi, edx
        sub edi, r12d
        setg al
        mov r15d, r12d
        mov dword[rbp - 44], edx
        sub r15d, edx
        cmovl r15d, edi
        mov r13d, esi
        lea eax, [2*rax - 1]
        mov dword[rbp - 60], eax
        xor eax, eax
        mov edx, ecx
        sub edx, esi
        setg al
        mov dword[rbp - 64], ecx
        sub esi, ecx
        cmovl esi, edx
        mov ecx, esi
        neg ecx
        mov dword[rbp - 52], ecx
        lea eax, [2*rax - 1]
        mov dword[rbp - 48], eax
        mov r14d, r15d
        mov dword[rbp - 56], esi
        sub r14d, esi
        xor ebx, ebx
animage_LBB24_1:
        mov edi, r12d
        mov esi, r13d
        mov edx, dword[rbp - 68]
        call stamp
        cmp r13d, dword[rbp - 64]
        jne animage_LBB24_3
        cmp r12d, dword[rbp - 44]
        je animage_LBB24_4
animage_LBB24_3:
        lea eax, [r14 + r14]
        cmp eax, dword[rbp - 52]
        mov ecx, dword[rbp - 56]
        cmovl ecx, ebx
        mov edx, dword[rbp - 60]
        cmovl edx, ebx
        sub r14d, ecx
        add r12d, edx
        cmp eax, r15d
        mov eax, dword[rbp - 48]
        cmovg eax, ebx
        mov ecx, r15d
        cmovg ecx, ebx
        add r13d, eax
        add ecx, r14d
        mov r14d, ecx
        jmp animage_LBB24_1
animage_LBB24_4:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stamp:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, edx
        mov eax, dword[tool]
        test eax, eax
        je animage_LBB25_19
        cmp eax, 3
        ja animage_LBB25_10
        movsxd rcx, dword[brush]
        lea rdx, [rcx - 1]
        imul rdx, rdx, 400
        lea r8, [brush_masks]
        add r8, rdx
        cmp eax, 2
        lea r15, [spray_mask]
        cmovne r15, r8
        mov r12d, dword[width]
        lea rax, [stamp.bx]
        sub r12d, dword[rax + 4*rcx - 4]
        xor edx, edx
        test r12d, r12d
        cmovle r12d, edx
        cmp edi, r12d
        cmovb r12d, edi
        test edi, edi
        cmovs r12d, edx
        mov edi, dword[height]
        lea rax, [stamp.by]
        sub edi, dword[rax + 4*rcx - 4]
        test edi, edi
        cmovle edi, edx
        cmp esi, edi
        cmovb edi, esi
        test esi, esi
        cmovs edi, edx
        mov qword[rbp - 48], rdi
animage_LBB25_3:
        cmp rdx, 20
        je animage_LBB25_18
        mov qword[rbp - 56], rdx
        mov rax, qword[rbp - 48]
        lea r14d, [rax + rdx]
        xor r13d, r13d
animage_LBB25_5:
        cmp r13, 20
        je animage_LBB25_6
        cmp byte[r15 + r13], 0
        je animage_LBB25_9
        lea edi, [r12 + r13]
        mov esi, r14d
        mov edx, ebx
        call dot
animage_LBB25_9:
        inc r13
        jmp animage_LBB25_5
animage_LBB25_6:
        mov rdx, qword[rbp - 56]
        inc rdx
        add r15, 20
        jmp animage_LBB25_3
animage_LBB25_19:
        mov edx, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp dot
animage_LBB25_10:
        xor ecx, ecx
        cmp eax, 7
        sete cl
        mov eax, dword[brush]
        dec eax
        cdqe
        imul rcx, rcx, 125
        lea rdx, [width_masks]
        imul r12, rax, 25
        add r12, rdx
        add r12, rcx
        mov r13d, edi
        xor eax, eax
        mov qword[rbp - 48], rsi
animage_LBB25_11:
        cmp rax, 5
        je animage_LBB25_18
        mov qword[rbp - 56], rax
        lea r15d, [rsi + rax]
        xor r14d, r14d
animage_LBB25_13:
        cmp r14, 5
        je animage_LBB25_14
        cmp byte[r12 + r14], 0
        je animage_LBB25_17
        lea edi, [r14 + r13]
        mov esi, r15d
        mov edx, ebx
        call dot
animage_LBB25_17:
        inc r14
        jmp animage_LBB25_13
animage_LBB25_14:
        mov rax, qword[rbp - 56]
        inc rax
        add r12, 5
        mov rsi, qword[rbp - 48]
        jmp animage_LBB25_11
animage_LBB25_18:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ellipse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r15d, edx
        mov eax, ecx
        sub eax, esi
        setne r8b
        mov edx, esi
        sub edx, ecx
        cmovl edx, eax
        mov qword[rbp - 80], rdx
        mov edx, r15d
        sub edx, edi
        setne al
        test al, r8b
        je animage_LBB26_14
        cmp esi, ecx
        cmovl ecx, esi
        mov eax, edi
        sub eax, r15d
        cmovl eax, edx
        mov r12d, r15d
        cmovg r12d, edi
        cmovl r15d, edi
        mov rdi, qword[rbp - 80]
        lea ebx, [rdi + 1]
        shr ebx, 1
        add ebx, ecx
        mov ecx, edi
        and ecx, 1
        mov edx, ebx
        sub edx, ecx
        mov qword[rbp - 72], rdx
        push 1
        pop rdx
        sub edx, eax
        movsxd rdx, edx
        mov edi, edi
        imul rdi, rdi
        imul rdx, rdi
        lea r8d, [4*rcx + 4]
        imul ecx, eax
        imul rcx, rax
        imul rax, rax
        imul r8, rax
        lea rcx, [rcx + 4*rdx]
        shl rdx, 2
        add rcx, r8
        mov qword[rbp - 56], rcx
        shl rax, 3
        mov qword[rbp - 88], rax
        shl rdi, 3
        mov qword[rbp - 96], rdi
        mov r13d, dword[ink]
animage_LBB26_2:
        mov qword[rbp - 64], rdx
        mov edi, r12d
        mov esi, ebx
        mov edx, r13d
        mov r14, rbx
        mov rbx, r8
        call stamp
        mov edi, r15d
        mov esi, r14d
        mov edx, r13d
        call stamp
        mov dword[rbp - 48], r15d
        mov edi, r15d
        mov r15, qword[rbp - 72]
        mov esi, r15d
        mov edx, r13d
        call stamp
        mov dword[rbp - 44], r12d
        mov edi, r12d
        mov esi, r15d
        mov edx, r13d
        call stamp
        mov r8, rbx
        mov rdi, qword[rbp - 56]
        lea rax, [rdi + rdi]
        cmp rax, rbx
        jle animage_LBB26_4
        mov rcx, rax
        jmp animage_LBB26_5
animage_LBB26_4:
        inc r14d
        dec r15d
        mov qword[rbp - 72], r15
        add r8, qword[rbp - 88]
        add rdi, r8
        lea rcx, [rdi + rdi]
animage_LBB26_5:
        mov rbx, r14
        mov rdx, qword[rbp - 64]
        cmp rax, rdx
        mov r15d, dword[rbp - 48]
        jge animage_LBB26_8
        cmp rcx, r8
        jg animage_LBB26_8
        mov qword[rbp - 56], rdi
        mov r12d, dword[rbp - 44]
        jmp animage_LBB26_9
animage_LBB26_8:
        inc r15d
        mov r12d, dword[rbp - 44]
        dec r12d
        add rdx, qword[rbp - 96]
        add rdi, rdx
        mov qword[rbp - 56], rdi
animage_LBB26_9:
        cmp r15d, r12d
        jle animage_LBB26_2
        dec r15d
        mov dword[rbp - 48], r15d
        inc r12d
        mov dword[rbp - 44], r12d
        mov eax, ebx
        mov r14, qword[rbp - 72]
        sub eax, r14d
        mov r12d, dword[rbp - 44]
animage_LBB26_11:
        cmp eax, dword[rbp - 80]
        jge animage_LBB26_13
        mov r15d, dword[rbp - 48]
        mov edi, r15d
        mov esi, ebx
        mov edx, r13d
        mov dword[rbp - 56], eax
        call stamp
        lea eax, [rbx + 1]
        mov dword[rbp - 64], eax
        mov edi, r12d
        mov esi, ebx
        mov edx, r13d
        call stamp
        mov edi, r15d
        mov esi, r14d
        mov edx, r13d
        call stamp
        lea r15d, [r14 - 1]
        mov edi, r12d
        mov esi, r14d
        mov edx, r13d
        call stamp
        mov eax, dword[rbp - 56]
        add eax, 2
        mov ecx, dword[rbp - 64]
        mov ebx, ecx
        mov r14d, r15d
        jmp animage_LBB26_11
animage_LBB26_13:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
animage_LBB26_14:
        mov r8d, dword[ink]
        mov edx, r15d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp line
animage_L_str:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,109,97,103,101,0
        align 16
zooms:
        dd 1
        dd 2
        dd 3
        dd 4
        dd 8
        dd 16
animage_L_str_1:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
        align 16
menu_x:
        dd 0
        dd 38
        dd 77
        dd 165
        align 4
menus.rel:
        dd animage_L_str_8-menus.rel
        dd animage_L_str_9-menus.rel
        dd animage_L_str_10-menus.rel
        dd animage_L_str_11-menus.rel
animage_L_str_2:
        db 88,61,0
animage_L_str_3:
        db 89,61,0
        align 16
lengths:
        dd 5
        dd 7
        dd 11
        dd 2
        align 4
entries.rel:
        dd file_menu-entries.rel
        dd edit_menu-entries.rel
        dd instruments-entries.rel
        dd filters-entries.rel
animage_L_str_4:
        db 83,97,118,101,32,97,115,0
animage_L_str_5:
        db 80,73,67,84,85,82,69,32,83,73,90,69,32,88,0
animage_L_str_6:
        db 80,73,67,84,85,82,69,32,83,73,90,69,32,89,0
animage_L_str_7:
        db 79,75,0
        align 16
colors:
        dd 0
        dd 8421504
        dd 8388608
        dd 8421376
        dd 32768
        dd 32896
        dd 128
        dd 8388736
        dd 16777215
        dd 12632256
        dd 16711680
        dd 16776960
        dd 65280
        dd 65535
        dd 255
        dd 16711935
animage_L_str_8:
        db 70,105,108,101,0
animage_L_str_9:
        db 69,100,105,116,0
animage_L_str_10:
        db 73,110,115,116,114,117,109,101,110,116,115,0
animage_L_str_11:
        db 70,105,108,116,101,114,115,0
        align 16
file_menu:
        dq animage_L_str_12
        dq animage_L_str_13
        dq animage_L_str_14
        dq animage_L_str_4
        dq animage_L_str_15
        align 16
edit_menu:
        dq animage_L_str_16
        dq animage_L_str_17
        dq animage_L_str_18
        dq animage_L_str_19
        dq animage_L_str_20
        dq animage_L_str_21
        dq animage_L_str_22
        align 16
instruments:
        dq animage_L_str_23
        dq animage_L_str_24
        dq animage_L_str_25
        dq animage_L_str_26
        dq animage_L_str_27
        dq animage_L_str_28
        dq animage_L_str_29
        dq animage_L_str_30
        dq animage_L_str_31
        dq animage_L_str_32
        dq animage_L_str_33
        align 16
filters:
        dq animage_L_str_34
        dq animage_L_str_35
animage_L_str_12:
        db 78,101,119,0
animage_L_str_13:
        db 79,112,101,110,0
animage_L_str_14:
        db 83,97,118,101,0
animage_L_str_15:
        db 69,120,105,116,0
animage_L_str_16:
        db 85,110,100,111,0
animage_L_str_17:
        db 82,101,100,111,0
animage_L_str_18:
        db 67,111,112,121,0
animage_L_str_19:
        db 80,97,115,116,101,0
animage_L_str_20:
        db 67,117,116,0
animage_L_str_21:
        db 67,108,101,97,114,32,115,99,114,101,101,110,0
animage_L_str_22:
        db 83,101,108,101,99,116,32,97,108,108,0
animage_L_str_23:
        db 80,101,110,99,105,108,0
animage_L_str_24:
        db 66,114,117,115,104,0
animage_L_str_25:
        db 83,112,114,97,121,0
animage_L_str_26:
        db 76,97,115,116,105,107,0
animage_L_str_27:
        db 70,108,111,111,100,32,102,105,108,108,0
animage_L_str_28:
        db 80,105,112,101,116,107,97,0
animage_L_str_29:
        db 76,105,110,101,0
animage_L_str_30:
        db 82,101,99,116,97,110,103,108,101,0
animage_L_str_31:
        db 67,105,114,99,108,101,0
animage_L_str_32:
        db 69,108,108,105,112,115,0
animage_L_str_33:
        db 72,97,114,100,32,99,111,110,116,111,117,114,0
animage_L_str_34:
        db 82,101,102,108,101,99,116,105,111,110,32,124,0
animage_L_str_35:
        db 82,101,102,108,101,99,116,105,111,110,32,45,0
animage_L_str_36:
        db 73,110,118,97,108,105,100,32,112,105,99,116,117,114,101,32,115,105,122,101,0
animage_L_str_37:
        db 46,98,109,112,0
animage_L_str_38:
        db 46,112,110,103,0
animage_L_str_39:
        db 67,104,111,111,115,101,32,97,32,46,98,109,112,32,111,114,32,46,112,110,103,32,102,105,108,101,110,97,109,101,0
animage_L_str_40:
        db 83,97,118,101,100,0
animage_L_str_41:
        db 67,97,110,110,111,116,32,115,97,118,101,32,102,105,108,101,0
zoom_key.keys:
        db 49,50,51,52,56,48,0
animage_L_str_42:
        db 47,85,78,84,73,84,76,69,68,46,66,77,80,0
animage_L_str_43:
        db 83,101,108,101,99,116,32,97,110,32,97,114,101,97,32,116,111,32,99,111,112,121,0
        align 16
click.hex:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
        align 16
stamp.bx:
        dd 4
        dd 6
        dd 8
        dd 14
        dd 6
        align 16
stamp.by:
        dd 4
        dd 4
        dd 7
        dd 14
        dd 6
virtual at editor_bss
        align 4
brush:
        rb 4
        align 8
status:
        rb 8
        align 4
quit:
        rb 1
        align 4
dragging:
        rb 4
        align 4
zoom_index:
        rb 4
        align 4
pan_x:
        rb 4
        align 4
width:
        rb 4
        align 4
pan_y:
        rb 4
        align 4
height:
        rb 4
        align 4
last_x:
        rb 4
        align 4
last_y:
        rb 4
        align 4
tool:
        rb 4
        align 4
area:
        rb 4
        align 8
canvas:
        rb 8
        align 16
filename:
        rb 128
        align 8
arena:
        rb 8
        align 4
forward:
        rb 4
        align 4
back:
        rb 4
        align 4
slot:
        rb 4
        align 4
poly:
        rb 1
        align 4
sel:
        rb 1
        align 4
scratch_capacity:
        rb 4
        align 16
palette:
        rb 1024
        align 16
row_bytes:
        rb 16384
        align 4
ink:
        rb 4
        align 4
x1:
        rb 4
        align 4
x2:
        rb 4
        align 4
y1:
        rb 4
        align 4
y2:
        rb 4
        align 4
menu:
        rb 4
        align 4
modal:
        rb 4
        align 16
edit:
        rb 128
        align 4
field:
        rb 4
        align 1
width_text:
        rb 8
        align 1
height_text:
        rb 8
        align 4
first_x:
        rb 4
        align 4
first_y:
        rb 4
end virtual
