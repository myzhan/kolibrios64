; Generated native x86-64 assembly.
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        movsxd rax, dword[curcol_scheme]
        imul rdx, rax, 24
        lea rax, [color_schemes]
        mov qword[rbp - 88], rax
        mov ebx, dword[rdx + rax]
        lea rax, [path]
        lea rcx, [cmm_L_str_37]
        lea r14, [cmm_L_str_1]
        cmp byte[from_docpack], 0
        cmovne r14, rcx
        cmp byte[path], 0
        cmovne r14, rax
        mov r15d, dword[frame_w]
        test r15d, r15d
        je cmm_LBB0_2
        mov r12d, dword[frame_h]
        jmp cmm_LBB0_11
cmm_LBB0_2:
        mov qword[rbp - 104], rdx
        mov dword[rbp - 56], ebx
        xor ecx, ecx
        cmp byte[_ZL12cmm_min_size], 0
        mov eax, 16384640
        cmove eax, ecx
        je cmm_LBB0_63
        mov r15d, dword[Form+12]
        movzx ecx, ax
        cmp r15d, ecx
        jl cmm_LBB0_63
        mov r12d, dword[Form+16]
        cmp r12d, 65535
        jg cmm_LBB0_63
        cmp r15d, 65535
        ja cmm_LBB0_63
        shr eax, 16
        cmp r12d, eax
        jl cmm_LBB0_63
        mov r13d, dword[Form+4]
        mov ebx, dword[Form+8]
        mov rdi, r12
        imul rdi, r15
        call _ZL18cmm_reserve_canvasl
        test eax, eax
        je cmm_LBB0_63
        mov rdx, r12
        shl rdx, 16
        or rdx, r15
        mov dword[rbp - 64], r13d
        movzx eax, r13w
        mov dword[rbp - 96], ebx
        mov ecx, ebx
        shl ecx, 16
        or ecx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_63
        xor eax, eax
        cmp byte[_ZL12cmm_min_size], 0
        mov r8d, 16384640
        cmove r8, rax
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        xor ecx, ecx
        call cmm_call
        test rax, rax
        js cmm_LBB0_63
        mov eax, dword[rbp - 64]
        mov dword[_ZL8cmm_left], eax
        mov eax, dword[rbp - 96]
        mov dword[_ZL7cmm_top], eax
        mov dword[frame_w], r15d
        mov dword[frame_h], r12d
        mov ebx, dword[rbp - 56]
        mov rdx, qword[rbp - 104]
cmm_LBB0_11:
        add qword[rbp - 88], rdx
        push -1
        pop rcx
cmm_LBB0_12:
        cmp byte[r14 + rcx + 1], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB0_12
        xor r13d, r13d
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, r15d
        mov ecx, r12d
        mov r8d, ebx
        call _ZL7DrawBariiiij
        mov r14d, dword[Form+12]
        mov ebx, dword[Form+16]
        call _ZL14GetProcessInfomi
        cmp dword[Form+12], r14d
        jne cmm_LBB0_15
        cmp dword[Form+16], ebx
        je cmm_LBB0_18
cmm_LBB0_15:
        mov eax, dword[first]
        cmp eax, dword[lines+8]
        jae cmm_LBB0_17
        mov rcx, qword[lines]
        mov r13d, dword[rcx + 4*rax]
cmm_LBB0_17:
        call _Z5Parsev
        mov edi, r13d
        call _Z6row_atj
        mov dword[first], eax
        and dword[dragging], 0
        mov r14d, dword[Form+12]
cmm_LBB0_18:
        cmp dword[bar], 0
        push 38
        pop rax
        push 72
        pop rcx
        cmove ecx, eax
        mov r8d, dword[_ZL2sc+20]
        xor ebx, ebx
        xor edi, edi
        xor esi, esi
        mov edx, r14d
        call _ZL7DrawBariiiij
        lea r8, [cmm_L_str_38]
        push 6
        pop r14
        push 54
        pop r15
        push 2
        pop rcx
        mov edi, r14d
        mov esi, r14d
        mov edx, r15d
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_39]
        push 64
        pop rdi
        push 11
        pop rcx
        mov esi, r14d
        mov edx, r15d
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_40]
        push 122
        pop rdi
        push 32
        pop r12
        mov esi, r14d
        mov edx, r12d
        mov ecx, r14d
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_41]
        push 7
        pop rcx
        mov edi, 158
        mov esi, r14d
        mov edx, r12d
        call _Z6buttoniiiiPKc
        lea r13, [cmm_L_str_42]
        push 60
        pop rdx
        push 3
        pop rcx
        mov edi, 194
        mov esi, r14d
        mov r8, r13
        call _Z6buttoniiiiPKc
        cmp dword[curcol_scheme], 0
        lea rax, [cmm_L_str_44]
        lea r8, [cmm_L_str_43]
        cmove r8, rax
        push 78
        pop r12
        push 9
        pop rcx
        mov edi, 258
        mov esi, r14d
        mov edx, r12d
        call _Z6buttoniiiiPKc
        movsxd rax, dword[user_encoding]
        imul r8, rax, 10
        lea rax, [_ZL8charsets]
        add r8, rax
        push 82
        pop rdx
        push 8
        pop rcx
        mov edi, 340
        mov esi, r14d
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_45]
        push 10
        pop rcx
        mov edi, 426
        mov esi, r14d
        mov edx, r12d
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_46]
        push 12
        pop rcx
        mov edi, 508
        mov esi, r14d
        mov edx, r15d
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_47]
        push 15
        pop rcx
        mov edi, 566
        mov esi, r14d
        push 64
        pop rdx
        call _Z6buttoniiiiPKc
        mov eax, dword[bar]
        test eax, eax
        je cmm_LBB0_22
        mov ecx, dword[_ZL2sc+32]
        cmp eax, 2
        lea rax, [cmm_L_str_48]
        cmove r13, rax
        push 9
        pop rdi
        push 46
        pop rsi
        mov edx, 144
        mov r8, r13
        call _ZL9WriteTextiiijPKc
        call _ZL11edit_canvasm
        lea rdi, [field]
        mov rsi, rax
        call qword[_ZL7cmm_box+8]
        cmp dword[bar], 2
        lea r8, [cmm_L_str_49]
        lea rax, [cmm_L_str_38]
        cmove r8, rax
        push 42
        pop rsi
        push 60
        pop rdx
        push 13
        pop rcx
        mov edi, 474
        call _Z6buttoniiiiPKc
        cmp dword[bar], 3
        jne cmm_LBB0_21
        lea r8, [cmm_L_str_50]
        push 42
        pop rsi
        push 54
        pop rdx
        push 4
        pop rcx
        mov edi, 539
        call _Z6buttoniiiiPKc
cmm_LBB0_21:
        lea r8, [cmm_L_str_51]
        push 42
        pop rsi
        push 32
        pop rdx
        push 14
        pop rcx
        mov edi, 598
        call _Z6buttoniiiiPKc
cmm_LBB0_22:
        mov r8d, dword[lines+8]
        mov ecx, dword[visible]
        mov eax, r8d
        mov qword[rbp - 80], rcx
        sub eax, ecx
        test eax, eax
        mov r10d, 0
        mov dword[rbp - 124], eax
        cmovg r10d, eax
        mov eax, dword[first]
        cmp eax, r10d
        cmovl r10d, eax
        test eax, eax
        cmovs r10d, ebx
        mov dword[first], r10d
        mov eax, dword[anchor]
        mov dword[rbp - 68], eax
        mov eax, dword[caret]
        mov qword[rbp - 112], rax
        mov eax, dword[found+8]
        mov rcx, qword[found]
        mov qword[rbp - 64], rcx
        mov rcx, qword[lines]
        mov qword[rbp - 120], rcx
        mov dword[rbp - 96], eax
        mov qword[rbp - 104], r10
cmm_LBB0_23:
        cmp ebx, eax
        jae cmm_LBB0_31
        mov r15d, r8d
        mov qword[rbp - 56], rax
        lea r13d, [rbx + rax]
        shr r13d, 1
        xor r12d, r12d
        mov r14d, 0
        cmp r13d, dword[rbp - 96]
        jae cmm_LBB0_26
        mov eax, r13d
        mov rcx, qword[rbp - 64]
        mov r14d, dword[rcx + 4*rax]
cmm_LBB0_26:
        lea rdi, [query]
        call _ZL10cmm_lengthPKc
        mov r8d, r15d
        mov r10, qword[rbp - 104]
        cmp r10d, r15d
        jae cmm_LBB0_28
        mov rcx, qword[rbp - 120]
        mov r12d, dword[rcx + 4*r10]
cmm_LBB0_28:
        add eax, r14d
        cmp eax, r12d
        ja cmm_LBB0_29
        inc r13d
        mov ebx, r13d
        mov rax, qword[rbp - 56]
        jmp cmm_LBB0_23
cmm_LBB0_29:
        mov eax, r13d
        jmp cmm_LBB0_23
cmm_LBB0_31:
        mov rax, qword[rbp - 112]
        mov edx, dword[rbp - 68]
        cmp edx, eax
        mov ecx, eax
        cmova ecx, edx
        mov qword[rbp - 136], rcx
        cmovb eax, edx
        mov qword[rbp - 112], rax
        lea rax, [rbp - 42]
        mov byte[rax + 1], 0
        mov r12d, r10d
        mov r15, qword[rbp - 88]
        mov rax, qword[rbp - 80]
cmm_LBB0_32:
        mov r9, rax
        add eax, r10d
        cmp r12d, eax
        jge cmm_LBB0_34
        cmp r12d, r8d
        jge cmm_LBB0_34
        mov ecx, r12d
        sub ecx, r10d
        imul ecx, dword[ch]
        lea eax, [rcx + 72]
        add ecx, 38
        cmp dword[bar], 0
        cmovne ecx, eax
        mov qword[rbp - 80], rcx
        xor r14d, r14d
        cmp r12d, r8d
        jae cmm_LBB0_38
        mov rax, qword[lines]
        mov ecx, r12d
        mov r14d, dword[rax + 4*rcx]
cmm_LBB0_38:
        mov dword[rbp - 68], r12d
        mov edi, r12d
        call _Z7row_endi
        mov rcx, qword[rbp - 80]
        inc ecx
        mov dword[rbp - 120], ecx
        mov r12d, r14d
        mov eax, eax
        mov qword[rbp - 96], rax
        mov qword[rbp - 64], r12
cmm_LBB0_39:
        cmp r12, qword[rbp - 96]
        jae cmm_LBB0_40
        mov ecx, dword[cw]
        mov eax, r12d
        sub eax, dword[rbp - 64]
        mov dword[rbp - 104], ecx
        imul eax, ecx
        add eax, 5
        mov dword[rbp - 56], eax
        mov r15d, dword[found+8]
        mov r14, qword[found]
        mov ebx, ebx
cmm_LBB0_46:
        cmp rbx, r15
        jae cmm_LBB0_51
        mov r13d, dword[r14 + 4*rbx]
        lea rdi, [query]
        call _ZL10cmm_lengthPKc
        add eax, r13d
        cmp r12, rax
        jb cmm_LBB0_49
        inc rbx
        jmp cmm_LBB0_46
cmm_LBB0_51:
        cmp r12, qword[rbp - 112]
        setae al
        cmp r12, qword[rbp - 136]
        setb cl
        test al, cl
        jne cmm_LBB0_50
        mov r15, qword[rbp - 88]
        jmp cmm_LBB0_54
cmm_LBB0_49:
        cmp r12, qword[rbp - 112]
        setb al
        cmp r12, qword[rbp - 136]
        setae cl
        or cl, al
        jne cmm_LBB0_53
cmm_LBB0_50:
        mov r15, qword[rbp - 88]
        mov r14d, dword[rbp - 56]
        mov ecx, dword[ch]
        mov r8d, dword[r15 + 12]
cmm_LBB0_56:
        mov edi, r14d
        mov rsi, qword[rbp - 80]
        mov edx, dword[rbp - 104]
        call _ZL7DrawBariiiij
        jmp cmm_LBB0_57
cmm_LBB0_53:
        mov eax, ebx
        mov eax, dword[r14 + 4*rax]
        cmp r12, rax
        mov r15, qword[rbp - 88]
        jae cmm_LBB0_55
cmm_LBB0_54:
        mov r14d, dword[rbp - 56]
cmm_LBB0_57:
        mov rax, qword[textbuf]
        mov al, byte[rax + r12]
        mov byte[rbp - 42], al
        mov edx, dword[style]
        mov ecx, dword[r15 + 4]
        mov edi, r14d
        mov esi, dword[rbp - 120]
        lea r8, [rbp - 42]
        call _ZL9WriteTextiiijPKc
        inc r12
        jmp cmm_LBB0_39
cmm_LBB0_55:
        mov ecx, dword[ch]
        xor eax, eax
        cmp dword[match_index], ebx
        sete al
        mov r8d, dword[r15 + 8*rax + 12]
        mov r14d, dword[rbp - 56]
        jmp cmm_LBB0_56
cmm_LBB0_40:
        mov r14d, dword[caret]
        cmp r14d, dword[rbp - 64]
        mov r12d, dword[rbp - 68]
        jb cmm_LBB0_44
        cmp r14d, dword[rbp - 96]
        ja cmm_LBB0_44
        mov edi, r14d
        call _Z6row_atj
        cmp eax, r12d
        jne cmm_LBB0_44
        sub r14d, dword[rbp - 64]
        imul r14d, dword[cw]
        add r14d, 3
        mov ecx, dword[ch]
        mov r8d, dword[r15 + 16]
        mov edi, r14d
        mov rsi, qword[rbp - 80]
        push 2
        pop rdx
        call _ZL7DrawBariiiij
cmm_LBB0_44:
        inc r12d
        mov r10d, dword[first]
        mov eax, dword[visible]
        mov r8d, dword[lines+8]
        jmp cmm_LBB0_32
cmm_LBB0_34:
        mov ebx, dword[Form+16]
        mov rsi, r15
        lea r15d, [rbx - 20]
        mov edx, dword[Form+12]
        movzx eax, word[scroll]
        mov ecx, edx
        sub cx, ax
        cmp dword[bar], 0
        push 72
        pop rdi
        push 38
        pop rax
        cmove edi, eax
        mov eax, r15d
        sub eax, edi
        mov dword[scroll+16], r8d
        mov dword[scroll+20], r9d
        mov dword[scroll+24], r10d
        mov word[scroll+2], cx
        mov word[scroll+6], di
        mov word[scroll+4], ax
        mov eax, dword[rsi]
        mov dword[scroll+28], eax
        mov eax, dword[rsi + 8]
        mov dword[scroll+36], eax
        mov dword[scroll+32], eax
        cmp dword[rbp - 124], 0
        jle cmm_LBB0_58
        call _ZL13scroll_canvasv
        lea rdi, [scroll]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        call qword[_ZL10cmm_scroll]
        mov edx, dword[Form+12]
        jmp cmm_LBB0_59
cmm_LBB0_58:
        and word[scroll+46], 0
cmm_LBB0_59:
        mov r8d, dword[_ZL2sc+20]
        push 20
        pop rcx
        xor edi, edi
        mov esi, r15d
        call _ZL7DrawBariiiij
        add ebx, -18
        mov ecx, dword[_ZL2sc+32]
        lea rax, [cmm_L_str_52]
        lea r8, [cmm_L_str_53]
        cmp byte[details], 0
        cmovne r8, rax
        push 6
        pop rdi
        mov esi, ebx
        mov edx, 144
        call _ZL9WriteTextiiijPKc
        mov r14d, dword[_ZL2sc+32]
        cmp byte[details], 1
        jne cmm_LBB0_61
        mov edi, dword[source_size]
        jmp cmm_LBB0_62
cmm_LBB0_61:
        mov edi, dword[caret]
        call _Z6row_atj
        mov edi, eax
        inc edi
cmm_LBB0_62:
        call _ZL4itoai
        push 58
        pop rdi
        mov esi, ebx
        mov edx, 144
        mov ecx, r14d
        mov r8, rax
        call _ZL9WriteTextiiijPKc
        mov ecx, dword[_ZL2sc+32]
        movsxd rax, dword[real_encoding]
        imul rax, rax, 10
        lea r8, [_ZL8charsets]
        add r8, rax
        mov edi, 130
        mov esi, ebx
        mov edx, 144
        call _ZL9WriteTextiiijPKc
        mov ecx, dword[_ZL2sc+32]
        lea r8, [cmm_L_str_54]
        mov edi, 218
        mov esi, ebx
        mov edx, 144
        call _ZL9WriteTextiiijPKc
        mov r14d, dword[_ZL2sc+32]
        mov edi, dword[found+8]
        call _ZL4itoai
        mov edi, 286
        mov esi, ebx
        mov edx, 144
        mov ecx, r14d
        mov r8, rax
        call _ZL9WriteTextiiijPKc
        mov ecx, dword[_ZL2sc+32]
        mov r8, qword[status]
        mov edi, 356
        mov esi, ebx
        mov edx, 144
        call _ZL9WriteTextiiijPKc
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_63:
        call _ZL11ExitProcessv
_Z15LoadIniSettingsv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [ini]
        lea rsi, [cmm_L_str_2]
        push 1
        pop rdx
        mov rdi, rbx
        call _ZNK4_ini6GetIntEPKci
        mov dword[font_size], eax
        lea rsi, [cmm_L_str_3]
        push 6
        pop rdx
        mov rdi, rbx
        call _ZNK4_ini6GetIntEPKci
        mov dword[user_encoding], eax
        lea rsi, [cmm_L_str_4]
        mov rdi, rbx
        xor edx, edx
        call _ZNK4_ini6GetIntEPKci
        mov dword[curcol_scheme], eax
        lea rsi, [cmm_L_str_5]
        mov rdi, rbx
        mov edx, 150
        call _ZNK4_ini6GetIntEPKci
        mov dword[Form+4], eax
        lea rsi, [cmm_L_str_6]
        push 50
        pop rdx
        mov rdi, rbx
        call _ZNK4_ini6GetIntEPKci
        mov dword[Form+8], eax
        lea rsi, [cmm_L_str_7]
        mov rdi, rbx
        mov edx, 640
        call _ZNK4_ini6GetIntEPKci
        mov dword[Form+12], eax
        lea rsi, [cmm_L_str_8]
        mov rdi, rbx
        mov edx, 563
        call _ZNK4_ini6GetIntEPKci
        mov dword[Form+16], eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZNK4_ini6GetIntEPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        call _ZL12cmm_load_inib
        mov rax, qword[_ZL7cmm_ini+24]
        mov rdi, qword[r15]
        mov rsi, qword[r15 + 8]
        mov rdx, r14
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp rax
_Z15SaveIniSettingsv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edx, dword[font_size]
        lea rbx, [ini]
        lea rsi, [cmm_L_str_2]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[user_encoding]
        lea rsi, [cmm_L_str_3]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[curcol_scheme]
        lea rsi, [cmm_L_str_4]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[Form+4]
        lea rsi, [cmm_L_str_5]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[Form+8]
        lea rsi, [cmm_L_str_6]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[Form+12]
        lea rsi, [cmm_L_str_7]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[Form+16]
        lea rsi, [cmm_L_str_8]
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZNK4_ini6SetIntEPKci
        align 2, 0x90
_ZNK4_ini6SetIntEPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        call _ZL12cmm_load_inib
        mov rax, qword[_ZL7cmm_ini+40]
        mov rdi, qword[r15]
        mov rsi, qword[r15 + 8]
        mov rdx, r14
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp rax
_Z5clampiii:
        push rbp
        mov rbp, rsp
        mov eax, edx
        cmp edi, edx
        cmovl eax, edi
        cmp edi, esi
        cmovl eax, esi
        pop rbp
        ret
_Z4foldh:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea ecx, [rax - 65]
        cmp cl, 25
        jbe cmm_LBB6_1
        cmp al, -113
        jg cmm_LBB6_3
cmm_LBB6_1:
        or al, 32
cmm_LBB6_6:
        pop rbp
        ret
cmm_LBB6_3:
        mov ecx, eax
        and cl, -16
        cmp cl, -112
        jne cmm_LBB6_5
        add al, 80
        jmp cmm_LBB6_6
cmm_LBB6_5:
        cmp al, -16
        movzx ecx, al
        mov eax, 241
        cmovne eax, ecx
        jmp cmm_LBB6_6
_Z8find_allv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        and dword[found+8], 0
        or dword[match_index], -1
        lea rbx, [query]
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov qword[rbp - 56], rax
        test eax, eax
        je cmm_LBB7_11
        mov r15d, dword[rbp - 56]
        xor eax, eax
cmm_LBB7_2:
        mov edx, dword[textbuf+8]
        mov rsi, qword[textbuf]
        mov ecx, eax
        mov dword[rbp - 44], edx
        mov qword[rbp - 72], rsi
cmm_LBB7_3:
        mov rax, qword[rbp - 56]
        add eax, ecx
        cmp eax, edx
        ja cmm_LBB7_11
        mov qword[rbp - 80], rax
        mov qword[rbp - 64], rcx
        mov r14d, ecx
        add r14, rsi
        xor r12d, r12d
cmm_LBB7_5:
        cmp r15, r12
        je cmm_LBB7_9
        movzx edi, byte[r14 + r12]
        call _Z4foldh
        mov r13d, eax
        movzx edi, byte[r12 + rbx]
        call _Z4foldh
        cmp r13b, al
        jne cmm_LBB7_8
        inc r12
        jmp cmm_LBB7_5
cmm_LBB7_8:
        cmp r15d, r12d
        je cmm_LBB7_9
        mov rcx, qword[rbp - 64]
        inc ecx
        mov edx, dword[rbp - 44]
        mov rsi, qword[rbp - 72]
        jmp cmm_LBB7_3
cmm_LBB7_9:
        lea rdi, [found]
        mov rsi, qword[rbp - 64]
        call _ZN9CmmVectorIjE3addEj
        mov rax, qword[rbp - 80]
        jmp cmm_LBB7_2
cmm_LBB7_11:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN9CmmVectorIjE3addEj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        mov ecx, dword[rdi + 8]
        cmp ecx, dword[rdi + 12]
        jne cmm_LBB8_1
        lea eax, [rcx + rcx]
        test ecx, ecx
        push 16
        pop rdi
        cmovne edi, eax
        mov dword[r14 + 12], edi
        shl rdi, 2
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB8_9
        mov rdx, qword[r14]
        xor esi, esi
cmm_LBB8_4:
        mov ecx, dword[r14 + 8]
        cmp rsi, rcx
        jae cmm_LBB8_5
        mov ecx, dword[rdx + 4*rsi]
        mov dword[rax + 4*rsi], ecx
        inc rsi
        jmp cmm_LBB8_4
cmm_LBB8_1:
        mov rax, qword[r14]
        jmp cmm_LBB8_8
cmm_LBB8_5:
        mov rdx, qword[r14]
        test rdx, rdx
        je cmm_LBB8_7
        mov esi, dword[rdx - 16]
        lea rdi, [_ZL8cmm_bins]
        mov r8, qword[rdi + 8*rsi]
        mov qword[rdx], r8
        mov qword[rdi + 8*rsi], rdx
cmm_LBB8_7:
        mov qword[r14], rax
cmm_LBB8_8:
        mov edx, ecx
        inc edx
        mov dword[r14 + 8], edx
        mov dword[rax + 4*rcx], ebx
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB8_9:
        call _ZL11ExitProcessv
_Z6row_atj:
        push rbp
        mov rbp, rsp
        mov ecx, dword[lines+8]
        xor eax, eax
        mov rdx, qword[lines]
        mov esi, ecx
cmm_LBB9_1:
        lea r8d, [rax + 1]
        cmp r8d, esi
        jge cmm_LBB9_7
        lea r8d, [rax + rsi]
        shr r8d, 1
        xor r9d, r9d
        cmp r8d, ecx
        jae cmm_LBB9_4
        mov r9d, r8d
        mov r9d, dword[rdx + 4*r9]
cmm_LBB9_4:
        cmp r9d, edi
        jbe cmm_LBB9_6
        mov esi, r8d
        mov r8d, eax
cmm_LBB9_6:
        mov eax, r8d
        jmp cmm_LBB9_1
cmm_LBB9_7:
        pop rbp
        ret
_Z7row_endi:
        push rbp
        mov rbp, rsp
        lea edx, [rdi + 1]
        mov ecx, dword[lines+8]
        cmp edx, ecx
        jge cmm_LBB10_3
        xor eax, eax
        cmp edx, ecx
        jae cmm_LBB10_4
        mov rax, qword[lines]
        mov edx, edx
        mov eax, dword[rax + 4*rdx]
        jmp cmm_LBB10_4
cmm_LBB10_3:
        mov eax, dword[textbuf+8]
cmm_LBB10_4:
        xor edx, edx
        cmp edi, ecx
        jae cmm_LBB10_6
        mov rcx, qword[lines]
        mov edx, edi
        mov edx, dword[rcx + 4*rdx]
cmm_LBB10_6:
        cmp eax, edx
        jbe cmm_LBB10_8
        mov rcx, qword[textbuf]
        mov edx, eax
        xor esi, esi
        cmp byte[rdx + rcx - 1], 10
        sete sil
        sub eax, esi
cmm_LBB10_8:
        pop rbp
        ret
_Z6revealv:
        push rbp
        mov rbp, rsp
        mov edi, dword[caret]
        call _Z6row_atj
        mov ecx, dword[first]
        cmp ecx, eax
        jle cmm_LBB11_2
        mov dword[first], eax
        mov ecx, eax
cmm_LBB11_2:
        mov edx, dword[visible]
        add ecx, edx
        cmp ecx, eax
        jg cmm_LBB11_4
        sub eax, edx
        inc eax
        mov dword[first], eax
cmm_LBB11_4:
        pop rbp
        ret
_Z5Parsev:
        mov ecx, dword[font_size]
        test cl, 1
        jne cmm_LBB12_2
        sar ecx, 1
        lea edx, [rcx + 128]
        push 6
        pop rsi
        push 9
        jmp cmm_LBB12_3
cmm_LBB12_2:
        push 2
        pop rsi
        mov eax, ecx
        cdq
        idiv esi
        mov ecx, eax
        mov edx, eax
        add edx, 144
        push 8
        pop rsi
        push 16
cmm_LBB12_3:
        pop rax
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov dword[style], edx
        inc ecx
        imul esi, ecx
        mov dword[cw], esi
        imul ecx, eax
        add ecx, 2
        mov dword[ch], ecx
        mov eax, dword[Form+16]
        mov edx, dword[bar]
        test edx, edx
        push -34
        pop rdi
        cmove edi, edx
        add eax, edi
        add eax, -58
        cdq
        idiv ecx
        mov dword[visible], eax
        mov eax, dword[Form+12]
        add eax, -24
        cdq
        idiv esi
        mov dword[cols], eax
        and dword[lines+8], 0
        lea rbx, [lines]
        xor r14d, r14d
        mov rdi, rbx
        xor esi, esi
        call _ZN9CmmVectorIjE3addEj
        xor eax, eax
cmm_LBB12_5:
        mov ecx, dword[textbuf+8]
        cmp r14, rcx
        jae cmm_LBB12_15
        mov rcx, qword[textbuf]
        mov r15b, byte[r14 + rcx]
        cmp r15b, 10
        jne cmm_LBB12_8
        lea esi, [r14 + 1]
        mov rdi, rbx
        call _ZN9CmmVectorIjE3addEj
        xor ecx, ecx
        jmp cmm_LBB12_14
cmm_LBB12_8:
        mov ecx, dword[lines+8]
        test ecx, ecx
        je cmm_LBB12_10
        dec ecx
        mov rdx, qword[lines]
        mov ecx, dword[rdx + 4*rcx]
        jmp cmm_LBB12_11
cmm_LBB12_10:
        xor ecx, ecx
cmm_LBB12_11:
        mov edx, r14d
        sub edx, ecx
        cmp edx, dword[cols]
        jb cmm_LBB12_13
        test eax, eax
        mov esi, r14d
        cmovne esi, eax
        mov rdi, rbx
        call _ZN9CmmVectorIjE3addEj
        xor eax, eax
cmm_LBB12_13:
        lea ecx, [r14 + 1]
        cmp r15b, 32
        cmovne ecx, eax
cmm_LBB12_14:
        inc r14
        mov eax, ecx
        jmp cmm_LBB12_5
cmm_LBB12_15:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _Z6revealv
_Z11EncodeToDosv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rdi, qword[textbuf]
        mov rsi, qword[source]
        mov edx, dword[source_size]
        call _ZL6memmovmmj
        mov rax, qword[textbuf]
        mov ecx, dword[source_size]
        mov byte[rax + rcx], 0
        mov r15d, dword[user_encoding]
        mov dword[real_encoding], r15d
        cmp r15d, 6
        jne cmm_LBB13_2
        mov rdi, qword[source]
        mov esi, dword[source_size]
        call _ZL18cmm_detect_charsetPKhj
        mov r15d, eax
        mov dword[real_encoding], eax
cmm_LBB13_2:
        mov rbx, qword[textbuf]
        test rbx, rbx
        sete al
        cmp r15d, 7
        setae cl
        or cl, al
        jne cmm_LBB13_22
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov r14d, eax
        test r15d, r15d
        je cmm_LBB13_10
        cmp r15d, 5
        je cmm_LBB13_22
        dec r15d
        mov eax, r14d
        xor ecx, ecx
        shl r15, 7
        lea rdx, [_ZZL13ChangeCharsetiimE5pages]
        add rdx, r15
cmm_LBB13_6:
        cmp rax, rcx
        je cmm_LBB13_22
        movzx esi, byte[rbx + rcx]
        test sil, sil
        jns cmm_LBB13_9
        and esi, 127
        mov sil, byte[rsi + rdx]
        mov byte[rbx + rcx], sil
cmm_LBB13_9:
        inc rcx
        jmp cmm_LBB13_6
cmm_LBB13_10:
        lea r15, [rbp - 44]
        and dword[r15], 0
        xor eax, eax
        xor r13d, r13d
cmm_LBB13_11:
        mov r12d, r13d
        cmp eax, r14d
        jae cmm_LBB13_21
        mov rdi, rbx
        mov esi, r14d
        mov rdx, r15
        call _ZL10cmm_scalarPKhjRj
        mov edx, eax
        xor edx, 65279
        xor ecx, ecx
        or edx, r13d
        je cmm_LBB13_20
        cmp eax, 128
        jb cmm_LBB13_19
        mov ecx, 128
        lea rdx, [_ZZL13ChangeCharsetiimE3oem]
        mov esi, 128
cmm_LBB13_15:
        sub rsi, 1
        jb cmm_LBB13_16
        movzx edi, word[rdx]
        cmp eax, edi
        je cmm_LBB13_18
        add rdx, 2
        mov rcx, rsi
        jmp cmm_LBB13_15
cmm_LBB13_16:
        mov al, 63
        jmp cmm_LBB13_19
cmm_LBB13_18:
        neg cl
        mov eax, ecx
cmm_LBB13_19:
        inc r13d
        mov byte[rbx + r12], al
        mov ecx, r13d
cmm_LBB13_20:
        mov eax, dword[rbp - 44]
        mov r13d, ecx
        jmp cmm_LBB13_11
cmm_LBB13_21:
        mov byte[rbx + r12], 0
cmm_LBB13_22:
        xor eax, eax
        mov rcx, qword[textbuf]
        xor edx, edx
cmm_LBB13_23:
        mov edx, edx
        movzx edi, byte[rcx + rdx]
        mov esi, eax
        cmp edi, 9
        je cmm_LBB13_28
        cmp edi, 13
        je cmm_LBB13_27
        test edi, edi
        je cmm_LBB13_26
        jmp cmm_LBB13_29
cmm_LBB13_27:
        mov dil, 10
        cmp byte[rcx + rdx + 1], 10
        jne cmm_LBB13_29
        jmp cmm_LBB13_30
cmm_LBB13_28:
        mov dil, 32
cmm_LBB13_29:
        inc eax
        mov byte[rcx + rsi], dil
        mov rcx, qword[textbuf]
cmm_LBB13_30:
        inc edx
        jmp cmm_LBB13_23
cmm_LBB13_26:
        mov byte[rcx + rsi], 0
        and dword[anchor], 0
        and dword[caret], 0
        mov dword[textbuf+8], eax
        and dword[first], 0
        call _Z5Parsev
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z8find_allv
_ZL6memmovmmj:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        cmp rdi, rsi
        jbe cmm_LBB14_1
        mov rdx, rcx
cmm_LBB14_5:
        sub rdx, 1
        jb cmm_LBB14_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB14_5
cmm_LBB14_1:
        xor edx, edx
cmm_LBB14_2:
        cmp rcx, rdx
        je cmm_LBB14_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB14_2
cmm_LBB14_7:
        pop rbp
        ret
_ZL18cmm_detect_charsetPKhj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, esi
        mov rbx, rdi
        lea r15, [rbp - 28]
        and dword[r15], 0
cmm_LBB15_1:
        cmp dword[rbp - 28], r14d
        jae cmm_LBB15_2
        mov rdi, rbx
        mov esi, r14d
        mov rdx, r15
        call _ZL10cmm_scalarPKhjRj
        test eax, eax
        jns cmm_LBB15_1
        mov ecx, r14d
        mov rdx, rcx
        neg rdx
        xor esi, esi
        push 1
        pop r8
        push 5
        pop rax
        push 2
        pop rdi
cmm_LBB15_5:
        lea r9, [rdx + r8]
        cmp r9, 1
        je cmm_LBB15_14
        movzx r9d, byte[rbx + r8 - 1]
        cmp r9d, 239
        je cmm_LBB15_11
        cmp r9d, 246
        jne cmm_LBB15_10
        cmp esi, 4
        ja cmm_LBB15_13
        inc esi
        jmp cmm_LBB15_10
cmm_LBB15_11:
        cmp r8, rcx
        jae cmm_LBB15_10
        cmp byte[rbx + r8], -16
        je cmm_LBB15_13
cmm_LBB15_10:
        inc r8
        jmp cmm_LBB15_5
cmm_LBB15_2:
        xor eax, eax
        jmp cmm_LBB15_14
cmm_LBB15_13:
        mov eax, edi
cmm_LBB15_14:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z8LoadFilePc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        mov r12b, byte[rdi]
        cmp r12b, 42
        sete r13b
        jne cmm_LBB16_9
        mov edi, 524288
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB16_25
        mov r14, rax
        mov edx, 524288
        mov rdi, rbx
        mov rsi, rax
        call docpack_receive
        test rax, rax
        jle cmm_LBB16_26
        mov r15, rax
cmm_LBB16_4:
        cmp byte[rbx], 0
        je cmm_LBB16_16
        mov eax, r15d
        xor ecx, ecx
cmm_LBB16_6:
        cmp rax, rcx
        je cmm_LBB16_16
        cmp byte[r14 + rcx], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB16_6
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
        lea rax, [cmm_L_str_14]
        jmp cmm_LBB16_27
cmm_LBB16_9:
        test r12b, r12b
        je cmm_LBB16_15
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        lea r14, [cmm_L_str_11]
        cmp eax, 4095
        ja cmm_LBB16_33
        push 11
        pop rdi
        push 34
        pop rsi
        lea rcx, [rbp - 80]
        push 40
        pop r8
        mov rdx, rbx
        xor r9d, r9d
        call cmm_call_at
        test eax, eax
        jne cmm_LBB16_33
        test byte[rbp - 80], 24
        jne cmm_LBB16_33
        cmp qword[rbp - 48], 2097152
        jbe cmm_LBB16_30
        lea r14, [cmm_L_str_12]
        jmp cmm_LBB16_33
cmm_LBB16_15:
        mov r15d, 275
        lea r14, [intro]
cmm_LBB16_16:
        lea edi, [r15 + 1]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB16_23
        mov rdx, qword[source]
        test rdx, rdx
        sete cl
        lea rsi, [intro]
        cmp rdx, rsi
        sete sil
        or sil, cl
        lea rcx, [_ZL8cmm_bins]
        jne cmm_LBB16_19
        mov esi, dword[rdx - 16]
        mov rdi, qword[rcx + 8*rsi]
        mov qword[rdx], rdi
        mov qword[rcx + 8*rsi], rdx
cmm_LBB16_19:
        mov rdx, qword[textbuf]
        test rdx, rdx
        je cmm_LBB16_21
        mov esi, dword[rdx - 16]
        mov rdi, qword[rcx + 8*rsi]
        mov qword[rdx], rdi
        mov qword[rcx + 8*rsi], rdx
cmm_LBB16_21:
        mov qword[textbuf], rax
        mov qword[source], r14
        mov dword[source_size], r15d
        mov byte[from_docpack], r13b
        cmp r12b, 42
        jne cmm_LBB16_28
        mov byte[path], 0
        jmp cmm_LBB16_29
cmm_LBB16_23:
        cmp byte[rbx], 0
        je cmm_LBB16_25
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
cmm_LBB16_25:
        lea rax, [cmm_L_str_9]
        jmp cmm_LBB16_27
cmm_LBB16_26:
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
        lea rax, [cmm_L_str_10]
cmm_LBB16_27:
        mov qword[status], rax
        jmp cmm_LBB16_34
cmm_LBB16_28:
        lea rdi, [path]
        mov esi, 4096
        mov rdx, rbx
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB16_29:
        and dword[bar], 0
        mov byte[query], 0
        call _Z11EncodeToDosv
        mov al, 1
        jmp cmm_LBB16_35
cmm_LBB16_30:
        lea rdi, [_ZL2io]
        mov rsi, rbx
        mov edx, 2097152
        call _ZN5CmmIO9read_pathEPKcj
        test rax, rax
        je cmm_LBB16_32
        mov r14, rax
        mov r15d, dword[_ZL2io+32]
        jmp cmm_LBB16_4
cmm_LBB16_32:
        lea r14, [cmm_L_str_13]
cmm_LBB16_33:
        mov qword[status], r14
cmm_LBB16_34:
        xor eax, eax
cmm_LBB16_35:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL16cmm_try_allocatem:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        push 16
        pop rcx
        lea rdx, [_ZL8cmm_bins]
        xor ebx, ebx
cmm_LBB17_1:
        cmp rcx, rdi
        jae cmm_LBB17_4
        cmp ebx, 22
        je cmm_LBB17_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB17_1
cmm_LBB17_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB17_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB17_11
cmm_LBB17_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB17_7
        lea rdx, [r14 + 65535]
        and rdx, -65536
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rdx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB17_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB17_10
cmm_LBB17_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB17_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB17_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB17_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB17_11
        align 2, 0x90
_ZN5CmmIO9read_pathEPKcj:
        and qword[rdi + 24], 0
        and qword[rdi + 32], 0
        test rsi, rsi
        je cmm_LBB18_1
        cmp byte[rsi], 0
        je cmm_LBB18_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12d, edx
        mov rbx, rdi
        mov rdi, rsi
        call cmm_load_file
        test rax, rax
        js cmm_LBB18_5
        mov r14, rax
        mov r15, rdx
        mov eax, r12d
        cmp rdx, rax
        ja cmm_LBB18_11
        lea rdi, [r15 + 1]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB18_11
        xor ecx, ecx
cmm_LBB18_9:
        cmp r15, rcx
        je cmm_LBB18_10
        mov dl, byte[r14 + rcx]
        mov byte[rax + rcx], dl
        inc rcx
        jmp cmm_LBB18_9
cmm_LBB18_1:
        xor eax, eax
        ret
cmm_LBB18_5:
        xor eax, eax
        jmp cmm_LBB18_12
cmm_LBB18_10:
        mov byte[rax + r15], 0
        mov ecx, r15d
        mov qword[rbx + 32], rcx
        mov qword[rbx + 24], rax
cmm_LBB18_11:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rax, qword[rbx + 24]
cmm_LBB18_12:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL16cmm_string_write9CmmOutputmbm:
        test rdx, rdx
        setne al
        test rsi, rsi
        setne cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB19_5
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor r14d, r14d
cmm_LBB19_2:
        cmp rsi, r14
        je cmm_LBB19_7
        cmp byte[rdx + r14], 0
        je cmm_LBB19_8
        inc r14
        jmp cmm_LBB19_2
cmm_LBB19_5:
        xor eax, eax
        ret
cmm_LBB19_7:
        xor eax, eax
        jmp cmm_LBB19_9
cmm_LBB19_8:
        mov rdi, rbx
        mov rsi, rdx
        mov edx, r14d
        call _ZL6memmovmmj
        mov byte[rbx + r14], 0
        mov al, 1
cmm_LBB19_9:
        pop rbx
        pop r14
        pop rbp
        ret
_Z6prompti:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov dword[bar], edi
        xor eax, eax
        cmp edi, 2
        sete al
        mov ecx, 4095
        push 63
        pop rdx
        cmove edx, ecx
        mov dword[field+32], edx
        lea rcx, [path]
        lea rbx, [query]
        cmove rbx, rcx
        lea r14, [field]
        shl eax, 16
        or eax, 16386
        mov dword[field+56], eax
        call _ZL11edit_canvasm
        mov rdi, r14
        mov rsi, rax
        mov rdx, rbx
        call qword[_ZL7cmm_box+16]
        or byte[field+56], 4
        mov eax, dword[field+60]
        mov dword[field+64], eax
        and word[field+76], 0
        pop rbx
        pop r14
        pop rbp
        jmp _Z5Parsev
_Z11search_stepi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp dword[bar], 3
        jne cmm_LBB21_8
        xor eax, eax
        lea rcx, [input]
        lea rdx, [query]
cmm_LBB21_2:
        mov sil, byte[rax + rcx]
        mov dil, byte[rax + rdx]
        test sil, sil
        je cmm_LBB21_5
        cmp sil, dil
        jne cmm_LBB21_5
        inc rax
        jmp cmm_LBB21_2
cmm_LBB21_5:
        cmp sil, dil
        je cmm_LBB21_8
        lea rdi, [query]
        lea rdx, [input]
        push 64
        pop rsi
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB21_8
        call _Z8find_allv
cmm_LBB21_8:
        cmp byte[query], 0
        je cmm_LBB21_16
        mov ecx, dword[found+8]
        test ecx, ecx
        je cmm_LBB21_17
        mov eax, dword[match_index]
        test eax, eax
        js cmm_LBB21_11
        add ebx, ecx
        add ebx, eax
        mov eax, ebx
        cdq
        idiv ecx
        jmp cmm_LBB21_13
cmm_LBB21_16:
        push 3
        pop rdi
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z6prompti
cmm_LBB21_17:
        lea rax, [cmm_L_str_15]
        mov qword[status], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB21_11:
        lea eax, [rcx - 1]
        xor edx, edx
        test ebx, ebx
        cmovle edx, eax
cmm_LBB21_13:
        mov dword[match_index], edx
        xor eax, eax
        cmp edx, ecx
        jae cmm_LBB21_15
        mov rax, qword[found]
        mov ecx, edx
        mov eax, dword[rax + 4*rcx]
cmm_LBB21_15:
        mov dword[anchor], eax
        mov dword[caret], eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z6revealv
_Z9EventCopyv:
        mov eax, dword[anchor]
        mov ecx, dword[caret]
        mov esi, eax
        sub esi, ecx
        jne cmm_LBB22_2
        lea rax, [cmm_L_str_16]
        jmp cmm_LBB22_3
cmm_LBB22_2:
        push rbp
        mov rbp, rsp
        mov edx, ecx
        cmovb edx, eax
        add rdx, qword[textbuf]
        sub ecx, eax
        cmovb ecx, esi
        push 13
        pop rdi
        push 1
        pop r8
        mov esi, 131
        call cmm_call
        test rax, rax
        lea rcx, [cmm_L_str_18]
        lea rax, [cmm_L_str_17]
        cmove rax, rcx
        pop rbp
cmm_LBB22_3:
        mov qword[status], rax
        ret
_Z17EventShowFileInfov:
        cmp byte[path], 0
        je cmm_LBB23_1
        push rbp
        mov rbp, rsp
        sub rsp, 4096
        lea rdx, [cmm_L_str_19]
        lea rdi, [rbp - 4096]
        mov esi, 4096
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdi, [rbp - 4093]
        lea rdx, [path]
        mov esi, 4093
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB23_3
        lea rdx, [cmm_L_str_21]
        push 10
        pop rdi
        push 26
        pop rsi
        lea rcx, [rbp - 4096]
        xor r8d, r8d
        call cmm_call
        test eax, eax
        jns cmm_LBB23_7
        xor byte[details], 1
        lea rax, [cmm_L_str_22]
        jmp cmm_LBB23_6
cmm_LBB23_1:
        xor byte[details], 1
        ret
cmm_LBB23_3:
        lea rax, [cmm_L_str_20]
cmm_LBB23_6:
        mov qword[status], rax
cmm_LBB23_7:
        add rsp, 4096
        pop rbp
        ret
_Z15EventOpenDialogv:
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        call _ZL10cmm_dialogP10opendialogb
        cmp dword[o_dialog+72], 0
        je cmm_LBB24_1
        lea rdi, [openfile_path]
        pop rbp
        jmp _Z8LoadFilePc
cmm_LBB24_1:
        cmp eax, 2
        jne cmm_LBB24_3
        push 2
        pop rdi
        call _Z6prompti
        lea rax, [cmm_L_str_23]
        mov qword[status], rax
cmm_LBB24_3:
        pop rbp
        ret
_Z6actioni:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 4096
        mov ebx, edi
        lea rax, [cmm_L_str_24]
        mov qword[status], rax
        cmp edi, 2
        je cmm_LBB25_8
        cmp ebx, 3
        je cmm_LBB25_7
        cmp ebx, 13
        je cmm_LBB25_9
        cmp ebx, 14
        je cmm_LBB25_11
        cmp ebx, 1
        je cmm_LBB25_46
        mov r14d, ebx
        and r14d, -2
        cmp r14d, 4
        jne cmm_LBB25_14
        xor eax, eax
        cmp ebx, 5
        sete al
        lea edi, [2*rax - 1]
        call _Z11search_stepi
        push 4
        pop r14
        jmp cmm_LBB25_14
cmm_LBB25_7:
        push 3
        pop rdi
        call _Z6prompti
        jmp cmm_LBB25_13
cmm_LBB25_8:
        call _Z15EventOpenDialogv
        jmp cmm_LBB25_13
cmm_LBB25_9:
        cmp dword[bar], 2
        jne cmm_LBB25_12
        lea rdi, [input]
        call _Z8LoadFilePc
        jmp cmm_LBB25_13
cmm_LBB25_11:
        and dword[bar], 0
        call _Z5Parsev
        jmp cmm_LBB25_13
cmm_LBB25_12:
        push 1
        pop rdi
        call _Z11search_stepi
cmm_LBB25_13:
        mov r14d, ebx
        and r14d, -2
cmm_LBB25_14:
        cmp ebx, 8
        je cmm_LBB25_21
        cmp ebx, 12
        je cmm_LBB25_19
        cmp ebx, 11
        je cmm_LBB25_20
        cmp ebx, 9
        jne cmm_LBB25_23
        mov dword[menu_id], 9
        mov ecx, dword[curcol_scheme]
        inc ecx
        lea r8, [color_scheme_names]
        push 30
        pop rsi
        mov edi, 258
        xor edx, edx
        jmp cmm_LBB25_22
cmm_LBB25_19:
        call _Z9EventCopyv
        jmp cmm_LBB25_23
cmm_LBB25_20:
        call _Z17EventShowFileInfov
        jmp cmm_LBB25_23
cmm_LBB25_21:
        mov dword[menu_id], 8
        mov edi, dword[Form+12]
        add edi, -4
        mov esi, dword[Form+16]
        add esi, -6
        mov ecx, dword[user_encoding]
        inc ecx
        lea r8, [cmm_L_str_25]
        push 3
        pop rdx
cmm_LBB25_22:
        call _ZL16cmm_launch_lmenuiiiiPKc
cmm_LBB25_23:
        cmp r14d, 6
        jne cmm_LBB25_25
        xor eax, eax
        cmp ebx, 7
        sete al
        mov ecx, dword[font_size]
        lea eax, [rcx + 2*rax]
        dec eax
        xor ecx, ecx
        test eax, eax
        cmovg ecx, eax
        cmp ecx, 5
        push 5
        pop rax
        cmovl eax, ecx
        mov dword[font_size], eax
        call _Z5Parsev
cmm_LBB25_25:
        cmp ebx, 29
        jg cmm_LBB25_28
        cmp ebx, 16
        ja cmm_LBB25_43
        mov eax, 99328
        bt eax, ebx
        jae cmm_LBB25_43
cmm_LBB25_28:
        cmp byte[path], 0
        je cmm_LBB25_33
        cmp ebx, 16
        je cmm_LBB25_36
        cmp ebx, 15
        je cmm_LBB25_35
        cmp ebx, 10
        jne cmm_LBB25_37
        mov dword[menu_id], 10
        lea r8, [cmm_L_str_27]
        push 30
        pop rsi
        mov edi, 426
        xor edx, edx
        xor ecx, ecx
        add rsp, 4096
        pop rbx
        pop r14
        pop rbp
        jmp _ZL16cmm_launch_lmenuiiiiPKc
cmm_LBB25_33:
        lea rax, [cmm_L_str_26]
cmm_LBB25_34:
        mov qword[status], rax
        jmp cmm_LBB25_43
cmm_LBB25_35:
        lea rdx, [cmm_L_str_21]
        lea rcx, [path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        add rsp, 4096
        pop rbx
        pop r14
        pop rbp
        jmp cmm_call
cmm_LBB25_36:
        lea rbx, [path]
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov ecx, eax
        push 13
        pop rdi
        mov esi, 131
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        lea rax, [cmm_L_str_28]
        lea rcx, [cmm_L_str_17]
        cmove rcx, rax
        mov qword[status], rcx
        jmp cmm_LBB25_43
cmm_LBB25_37:
        cmp ebx, 30
        jl cmm_LBB25_43
        cmp ebx, 35
        jne cmm_LBB25_41
        lea rdi, [rbp - 4111]
        mov byte[rdi - 1], 126
        lea rdx, [path]
        mov esi, 4095
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB25_45
        lea rdx, [cmm_L_str_29]
        push 10
        pop rdi
        push 26
        pop rsi
        lea rcx, [rbp - 4112]
        jmp cmm_LBB25_42
cmm_LBB25_41:
        cmp ebx, 36
        lea rax, [cmm_L_str_32]
        lea rcx, [cmm_L_str_31]
        cmove rcx, rax
        cmp ebx, 31
        lea rax, [cmm_L_str_33]
        cmovne rax, rcx
        cmp ebx, 32
        lea rcx, [cmm_L_str_34]
        cmovne rcx, rax
        cmp ebx, 33
        lea rax, [cmm_L_str_35]
        cmovne rax, rcx
        cmp ebx, 34
        lea rdx, [cmm_L_str_36]
        cmovne rdx, rax
        lea rcx, [path]
        push 10
        pop rdi
        push 26
        pop rsi
cmm_LBB25_42:
        xor r8d, r8d
        call cmm_call
        test eax, eax
        js cmm_LBB25_44
cmm_LBB25_43:
        add rsp, 4096
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB25_44:
        lea rax, [cmm_L_str_30]
        jmp cmm_LBB25_34
cmm_LBB25_45:
        lea rax, [cmm_L_str_20]
        jmp cmm_LBB25_34
cmm_LBB25_46:
        call _ZL14GetProcessInfomi
        call _Z15SaveIniSettingsv
        call _ZL11ExitProcessv
_ZL14GetProcessInfomi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 10
        pop rdi
        push 1
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[Form], eax
        push 13
        pop rdi
        push 40
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB26_1
        mov rbx, rax
        movsx eax, bx
        mov dword[_ZL8cmm_left], eax
        sar ebx, 16
        call cmm_workarea
        shr rax, 32
        sub ebx, eax
        mov dword[_ZL7cmm_top], ebx
        jmp cmm_LBB26_3
cmm_LBB26_1:
        mov ebx, dword[_ZL7cmm_top]
cmm_LBB26_3:
        mov eax, dword[_ZL8cmm_left]
        mov dword[Form+4], eax
        mov dword[Form+8], ebx
        mov eax, dword[frame_w]
        mov dword[Form+12], eax
        mov eax, dword[frame_h]
        mov dword[Form+16], eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_ZL16cmm_launch_lmenuiiiiPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        test r8, r8
        je cmm_LBB28_14
        cmp qword[_ZL15menu_process_id], 0
        jne cmm_LBB28_14
        mov r13, r8
        cmp byte[r8], 0
        je cmm_LBB28_14
        cmp dword[frame_w], 0
        je cmm_LBB28_14
        cmp dword[frame_h], 0
        je cmm_LBB28_14
        and dword[_ZL9cmm_popup+7196], 0
        xor r14d, r14d
        lea rbx, [_ZZL16cmm_launch_lmenuiiiiPKcE4args]
cmm_LBB28_6:
        cmp r14, 4084
        je cmm_LBB28_9
        mov al, byte[r13 + r14]
        test al, al
        je cmm_LBB28_9
        mov byte[r14 + rbx + 12], al
        inc r14
        jmp cmm_LBB28_6
cmm_LBB28_9:
        mov dword[rbp - 44], edi
        mov dword[rbp - 48], edx
        mov dword[rbp - 52], esi
        mov qword[rbp - 72], rcx
        cmp r14, 4084
        setae r15b
        call cmm_menu_geometry
        mov rcx, rax
        test rax, rax
        sete al
        or al, r15b
        jne cmm_LBB28_15
        movsxd rsi, dword[frame_w]
        mov rax, rcx
        shr rax, 32
        movzx edx, ax
        movzx r8d, cx
        xor edi, edi
        mov r9d, dword[rbp - 44]
        test r9d, r9d
        mov eax, 0
        cmovg eax, r9d
        cmp eax, esi
        cmovge eax, esi
        cdqe
        imul rax, rdx
        cqo
        idiv rsi
        mov rsi, rax
        add esi, r8d
        movsxd r8, dword[frame_h]
        mov rdx, rcx
        shr rdx, 48
        shr ecx, 16
        mov eax, dword[rbp - 52]
        test eax, eax
        cmovg edi, eax
        cmp edi, r8d
        cmovge edi, r8d
        movsxd rax, edi
        imul rax, rdx
        cqo
        idiv r8
        add eax, ecx
        movsxd rcx, esi
        shl rcx, 28
        movsxd rdx, eax
        shl rdx, 12
        mov esi, dword[rbp - 48]
        shl esi, 8
        movzx eax, byte[rbp - 72]
        or eax, esi
        or rax, rcx
        or rax, rdx
        mov byte[_ZZL16cmm_launch_lmenuiiiiPKcE4args], 64
        push 11
        pop rdx
        lea rcx, [cmm_L_str_64]
        mov rsi, rdx
cmm_LBB28_11:
        sub rsi, 1
        jb cmm_LBB28_12
        mov edi, eax
        and edi, 15
        mov dil, byte[rdi + rcx]
        mov byte[rdx + rbx], dil
        shr rax, 4
        mov rdx, rsi
        jmp cmm_LBB28_11
cmm_LBB28_12:
        mov byte[r14 + rbx + 12], 0
        lea rdx, [cmm_L_str_65]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB28_15
        mov qword[_ZL15menu_process_id], rax
        jmp cmm_LBB28_14
cmm_LBB28_15:
        and qword[_ZL9cmm_popup+7192], 0
        and dword[_ZL9cmm_popup+7184], 0
        cmp dword[frame_w], 32
        mov r8d, dword[rbp - 52]
        mov r9d, dword[rbp - 48]
        mov r10d, dword[rbp - 44]
        jb cmm_LBB28_14
        cmp dword[frame_h], 28
        jl cmm_LBB28_14
        xor eax, eax
        lea r15, [_ZL9cmm_popup]
cmm_LBB28_18:
        mov cl, byte[r13 + rax]
        test cl, cl
        je cmm_LBB28_21
        cmp rax, 4095
        je cmm_LBB28_14
        mov byte[rax + r15], cl
        inc rax
        jmp cmm_LBB28_18
cmm_LBB28_21:
        mov byte[rax + r15], 0
        xor edx, edx
        mov r14d, 9217
        mov rbx, r15
        xor esi, esi
        xor r11d, r11d
        xor r13d, r13d
cmm_LBB28_22:
        mov al, byte[rbx]
        test al, al
        je cmm_LBB28_39
        mov rdi, rbx
        inc rbx
        xor r12d, r12d
cmm_LBB28_24:
        cmp al, 13
        ja cmm_LBB28_30
        movzx ecx, al
        bt r14d, ecx
        jb cmm_LBB28_26
cmm_LBB28_30:
        cmp al, 124
        setne al
        test r12, r12
        setne cl
        or cl, al
        jne cmm_LBB28_32
        mov byte[rbx - 1], 0
        mov r12, rbx
cmm_LBB28_32:
        mov al, byte[rbx]
        inc rbx
        jmp cmm_LBB28_24
cmm_LBB28_26:
        dec rbx
cmm_LBB28_27:
        cmp al, 13
        je cmm_LBB28_29
        movzx eax, al
        cmp eax, 10
        jne cmm_LBB28_33
cmm_LBB28_29:
        mov byte[rbx], 0
        mov al, byte[rbx + 1]
        inc rbx
        jmp cmm_LBB28_27
cmm_LBB28_33:
        movzx eax, byte[rdi]
        test eax, eax
        je cmm_LBB28_22
        cmp eax, 45
        jne cmm_LBB28_37
        cmp byte[rdi + 1], 0
        jne cmm_LBB28_37
        add r11d, 4
        jmp cmm_LBB28_22
cmm_LBB28_37:
        cmp r13d, 128
        je cmm_LBB28_14
        mov eax, r13d
        inc r13d
        mov dword[rbp - 64], r13d
        imul rax, rax, 24
        mov qword[rax + r15 + 4096], rdi
        mov qword[rax + r15 + 4104], r12
        mov dword[rax + r15 + 4112], r11d
        add r11d, 24
        mov dword[rbp - 60], r11d
        mov qword[rbp - 80], rdx
        mov dword[rbp - 56], esi
        call _ZL10cmm_lengthPKc
        mov r13d, eax
        mov rdi, r12
        call _ZL10cmm_lengthPKc
        mov esi, dword[rbp - 56]
        mov rdx, qword[rbp - 80]
        mov r11d, dword[rbp - 60]
        mov r10d, dword[rbp - 44]
        mov r9d, dword[rbp - 48]
        mov r8d, dword[rbp - 52]
        cmp r13d, esi
        cmovg esi, r13d
        mov r13d, dword[rbp - 64]
        cmp eax, edx
        cmovg edx, eax
        jmp cmm_LBB28_22
cmm_LBB28_39:
        test r13d, r13d
        je cmm_LBB28_14
        lea eax, [rdx + 2]
        test edx, edx
        cmove eax, edx
        add eax, esi
        lea esi, [8*rax + 30]
        mov edx, dword[frame_w]
        cmp esi, edx
        cmovge esi, edx
        mov dword[_ZL9cmm_popup+7176], esi
        add r11d, 4
        mov eax, dword[frame_h]
        cmp r11d, eax
        cmovge r11d, eax
        mov dword[_ZL9cmm_popup+7180], r11d
        xor ecx, ecx
        mov edi, 0
        test r10d, r10d
        jle cmm_LBB28_43
        mov edi, r9d
        and edi, 1
        neg edi
        and edi, esi
        sub r10d, edi
        mov edi, 0
        js cmm_LBB28_43
        sub edx, esi
        cmp r10d, edx
        cmovl edx, r10d
        mov edi, edx
cmm_LBB28_43:
        mov dword[_ZL9cmm_popup+7168], edi
        test r8d, r8d
        jle cmm_LBB28_46
        xor ecx, ecx
        cmp r9d, 2
        mov edx, r11d
        cmovb edx, ecx
        sub r8d, edx
        js cmm_LBB28_46
        sub eax, r11d
        cmp r8d, eax
        cmovl eax, r8d
        mov ecx, eax
cmm_LBB28_46:
        mov dword[_ZL9cmm_popup+7172], ecx
        xor ebx, ebx
        push 15
        pop rdi
        mov esi, 67108864
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[_ZL9cmm_popup+7184], r13d
        mov rax, qword[rbp - 72]
        lea edi, [rax - 1]
        cmp eax, r13d
        cmovg edi, ebx
        test eax, eax
        cmovle edi, ebx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL15cmm_menu_selecti
cmm_LBB28_14:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z14EventMenuClickv:
        push rbp
        mov rbp, rsp
        mov edi, dword[_ZL9cmm_popup+7196]
        and dword[_ZL9cmm_popup+7196], 0
        test edi, edi
        je cmm_LBB29_7
        mov eax, dword[menu_id]
        and dword[menu_id], 0
        cmp eax, 20
        je cmm_LBB29_10
        cmp eax, 9
        je cmm_LBB29_6
        cmp eax, 10
        je cmm_LBB29_8
        cmp eax, 8
        jne cmm_LBB29_7
        dec edi
        mov dword[user_encoding], edi
        pop rbp
        jmp _Z11EncodeToDosv
cmm_LBB29_6:
        dec edi
        mov dword[curcol_scheme], edi
cmm_LBB29_7:
        pop rbp
        ret
cmm_LBB29_8:
        add edi, 29
        jmp cmm_LBB29_9
cmm_LBB29_10:
        cmp edi, 3
        je cmm_LBB29_16
        cmp edi, 2
        je cmm_LBB29_15
        cmp edi, 1
        jne cmm_LBB29_7
        push 12
        jmp cmm_LBB29_14
cmm_LBB29_15:
        push 15
        jmp cmm_LBB29_14
cmm_LBB29_16:
        push 16
cmm_LBB29_14:
        pop rdi
cmm_LBB29_9:
        pop rbp
        jmp _Z6actioni
_Z6buttoniiiiPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, r8
        mov r12d, ecx
        mov r13d, edx
        mov r15d, esi
        mov r14d, dword[_ZL2sc+24]
        mov eax, dword[_ZL2sc+28]
        mov dword[rbp - 44], eax
        test ecx, ecx
        mov qword[rbp - 56], rdi
        js cmm_LBB30_1
        test r13d, r13d
        jle cmm_LBB30_19
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB30_9:
        cmp rax, rcx
        je cmm_LBB30_12
        cmp dword[rdx], r12d
        je cmm_LBB30_13
        inc rcx
        add rdx, 20
        jmp cmm_LBB30_9
cmm_LBB30_1:
        mov eax, dword[_ZL9cmm_count]
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB30_2:
        cmp rax, rcx
        je cmm_LBB30_6
        mov edi, dword[rcx + rdx + 16]
        xor edi, r12d
        test edi, 16777215
        je cmm_LBB30_5
        lea rdi, [rdx + rcx]
        mov r8d, esi
        inc esi
        imul r8, r8, 20
        mov r9d, dword[rdi + 16]
        mov dword[r8 + rdx + 16], r9d
        mov r9, qword[rdi]
        mov rdi, qword[rdi + 8]
        mov qword[r8 + rdx + 8], rdi
        mov qword[r8 + rdx], r9
cmm_LBB30_5:
        add rcx, 20
        jmp cmm_LBB30_2
cmm_LBB30_6:
        mov dword[_ZL9cmm_count], esi
        jmp cmm_LBB30_19
cmm_LBB30_12:
        mov ecx, eax
cmm_LBB30_13:
        cmp ecx, 512
        je cmm_LBB30_19
        cmp ecx, eax
        jne cmm_LBB30_16
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB30_16:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov dword[rax + rcx], edi
        mov dword[rax + rcx + 4], r15d
        mov dword[rax + rcx + 8], r13d
        mov dword[rax + rcx + 12], 24
        mov dword[rax + rcx + 16], r12d
        cmp r12d, 1073741823
        ja cmm_LBB30_19
        push 24
        pop rcx
        mov esi, r15d
        mov edx, r13d
        mov r8d, r14d
        call _ZL7DrawBariiiij
        mov rdi, qword[rbp - 56]
        cmp r12d, 536870911
        ja cmm_LBB30_19
        lea edx, [r13 - 1]
        push 23
        pop rcx
        mov esi, r15d
        mov r8d, 16777215
        mov r9d, 8421504
        call _ZL15DrawRectangle3Diiiijj
cmm_LBB30_19:
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov r9, qword[rbp - 56]
        mov esi, eax
        mov di, 255
        xor r8d, r8d
        xor ecx, ecx
cmm_LBB30_20:
        cmp ecx, 23
        ja cmm_LBB30_22
        mov eax, r14d
        shr eax, cl
        movzx eax, al
        imul eax, eax, 230
        xor edx, edx
        div di
        movzx eax, ax
        shl eax, cl
        or r8d, eax
        add ecx, 8
        jmp cmm_LBB30_20
cmm_LBB30_22:
        lea r14d, [r15 + 6]
        shl esi, 3
        sub r13d, esi
        push 2
        pop rcx
        mov eax, r13d
        cdq
        idiv ecx
        lea r12d, [r9 + rax]
        inc r12d
        lea edi, [r9 + rax]
        add edi, 2
        add r15d, 7
        mov esi, r15d
        mov edx, 144
        mov ecx, r8d
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        mov edi, r12d
        mov esi, r14d
        mov edx, 144
        mov ecx, dword[rbp - 44]
        mov r8, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_Z8page_topv:
        push rbp
        mov rbp, rsp
        cmp dword[bar], 0
        push 38
        pop rcx
        push 72
        pop rax
        cmove eax, ecx
        pop rbp
        ret
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB32_10
        push rbp
        mov rbp, rsp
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
cmm_LBB32_2:
        cmp rcx, rsi
        jle cmm_LBB32_9
        movsxd rdi, dword[frame_h]
        cmp rsi, rdi
        jge cmm_LBB32_9
        mov rdi, qword[frame]
        mov r9, rax
cmm_LBB32_5:
        cmp rdx, r9
        jle cmm_LBB32_7
        mov r10d, dword[frame_w]
        movsxd r11, r10d
        cmp r9, r11
        jge cmm_LBB32_7
        imul r10d, esi
        add r10d, r9d
        mov dword[rdi + 4*r10], r8d
        inc r9
        jmp cmm_LBB32_5
cmm_LBB32_7:
        inc rsi
        jmp cmm_LBB32_2
cmm_LBB32_9:
        mov byte[_ZL9cmm_dirty], 1
        pop rbp
cmm_LBB32_10:
        ret
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov dword[rbp - 80], ecx
        test r8, r8
        setne cl
        mov qword[rbp - 176], rsi
        cmp esi, dword[frame_h]
        setl sil
        mov eax, dword[frame_w]
        mov dword[rbp - 44], edi
        cmp edi, eax
        setl dil
        and dil, sil
        and dil, cl
        cmp dil, 1
        jne cmm_LBB33_43
        mov ecx, edx
        and ecx, 15
        mov qword[rbp - 120], rcx
        lea esi, [rcx + 1]
        and edx, 16
        mov edi, edx
        shr edi, 3
        add edi, 6
        test edx, edx
        push 9
        pop rcx
        push 16
        pop rdx
        cmove edx, ecx
        lea rcx, [cmm_font6]
        lea r9, [cmm_font8]
        cmove r9, rcx
        mov qword[rbp - 168], r9
        mov rcx, r8
        mov qword[rbp - 64], rdx
        imul edx, esi
        mov dword[rbp - 160], edx
        mov dword[rbp - 128], edi
        mov dword[rbp - 48], esi
        imul edi, esi
        mov dword[rbp - 124], edi
cmm_LBB33_2:
        movzx esi, byte[rcx]
        test esi, esi
        je cmm_LBB33_43
        cmp dword[rbp - 44], eax
        jge cmm_LBB33_43
        mov rdx, rsi
        imul edx, dword[rbp - 64]
        add rdx, qword[rbp - 168]
        mov qword[rbp - 96], rdx
        xor eax, eax
        mov qword[rbp - 112], rcx
cmm_LBB33_5:
        cmp rax, qword[rbp - 64]
        je cmm_LBB33_44
        mov rdx, rax
        mov rax, qword[rbp - 96]
        movzx eax, byte[rax + rdx]
        mov dword[rbp - 68], eax
        mov eax, dword[rbp - 48]
        mov esi, eax
        mov qword[rbp - 104], rdx
        imul esi, edx
        mov rax, qword[rbp - 176]
        mov qword[rbp - 200], rsi
        add eax, esi
        mov dword[rbp - 84], eax
        xor ebx, ebx
cmm_LBB33_7:
        cmp ebx, dword[rbp - 128]
        je cmm_LBB33_8
        push 1
        pop rax
        mov ecx, ebx
        shl eax, cl
        mov ecx, eax
        mov eax, dword[rbp - 68]
        bt eax, ebx
        jae cmm_LBB33_12
        mov edi, ebx
        mov ecx, dword[rbp - 48]
        imul edi, ecx
        add edi, dword[rbp - 44]
        mov esi, dword[rbp - 84]
        mov edx, ecx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
        mov rcx, qword[rbp - 112]
cmm_LBB33_11:
        inc ebx
        jmp cmm_LBB33_7
cmm_LBB33_12:
        mov dword[rbp - 76], ecx
        cmp dword[rbp - 120], 0
        mov rcx, qword[rbp - 112]
        je cmm_LBB33_11
        mov eax, ebx
        imul eax, dword[rbp - 48]
        add eax, dword[rbp - 44]
        mov dword[rbp - 136], eax
        push -1
        pop rax
        mov edi, eax
        mov qword[rbp - 184], rbx
cmm_LBB33_14:
        cmp edi, 1
        jg cmm_LBB33_11
        lea eax, [rdi + rbx]
        mov dword[rbp - 72], eax
        cmp eax, 7
        ja cmm_LBB33_42
        push 1
        pop rax
        mov ecx, dword[rbp - 72]
        shl eax, cl
        mov dword[rbp - 52], eax
        mov eax, dword[rbp - 68]
        bt eax, ecx
        jae cmm_LBB33_42
        mov ecx, ebx
        sub ecx, edi
        push 1
        pop rax
        mov dword[rbp - 56], ecx
        shl eax, cl
        mov dword[rbp - 132], eax
        push -1
        pop rax
        mov r13d, eax
        mov qword[rbp - 192], rdi
cmm_LBB33_18:
        cmp r13d, 1
        jg cmm_LBB33_42
        cmp ebx, 7
        ja cmm_LBB33_27
        mov rax, qword[rbp - 104]
        add eax, r13d
        cmp eax, dword[rbp - 64]
        jae cmm_LBB33_27
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 76], eax
        je cmm_LBB33_27
        mov rcx, qword[rbp - 104]
        mov esi, ecx
        sub esi, r13d
        mov edx, eax
        mov ecx, dword[rbp - 72]
        shr edx, cl
        cmp esi, dword[rbp - 64]
        jae cmm_LBB33_45
        mov ecx, esi
        mov rsi, qword[rbp - 96]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB33_24
        push 1
        pop rbx
        test dword[rbp - 52], ecx
        je cmm_LBB33_34
        and ecx, dword[rbp - 76]
        jne cmm_LBB33_34
        mov rax, qword[rbp - 104]
        sub eax, r13d
        sub eax, r13d
        push 2
        pop rbx
        cmp eax, dword[rbp - 64]
        jae cmm_LBB33_34
        mov esi, dword[rbp - 56]
        cmp esi, 8
        setb dl
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        xor ebx, ebx
        test dword[rbp - 52], eax
        sete cl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB33_32
        bt eax, esi
        push 2
        pop rbx
        sbb ebx, 0
        jmp cmm_LBB33_34
cmm_LBB33_45:
        cmp dword[rbp - 56], 8
        setb cl
        push 1
        pop rbx
        test dl, cl
        je cmm_LBB33_34
cmm_LBB33_26:
        test dword[rbp - 132], eax
        jne cmm_LBB33_27
        jmp cmm_LBB33_34
cmm_LBB33_24:
        test dword[rbp - 52], ecx
        je cmm_LBB33_25
cmm_LBB33_27:
        add r13d, 2
        mov rbx, qword[rbp - 184]
        jmp cmm_LBB33_18
cmm_LBB33_25:
        push 1
        pop rbx
        cmp dword[rbp - 56], 7
        jbe cmm_LBB33_26
        jmp cmm_LBB33_34
cmm_LBB33_32:
        mov bl, cl
        inc ebx
cmm_LBB33_34:
        xor r15d, r15d
        mov rax, qword[rbp - 120]
        mov r14d, eax
        xor ecx, ecx
        mov dword[rbp - 140], ebx
cmm_LBB33_35:
        mov rax, qword[rbp - 120]
        mov r12d, eax
        sub r12d, ecx
        je cmm_LBB33_27
        mov dword[rbp - 144], ecx
        mov ecx, dword[rbp - 48]
        sub ecx, r12d
        test edi, edi
        mov eax, 0
        cmovs ecx, eax
        add ecx, dword[rbp - 136]
        mov dword[rbp - 156], ecx
        mov dword[rbp - 148], r14d
        mov dword[rbp - 152], r15d
cmm_LBB33_37:
        sub ebx, 1
        jb cmm_LBB33_38
        test r13d, r13d
        mov esi, r14d
        cmovs esi, r15d
        mov rax, qword[rbp - 200]
        add eax, esi
        cmp eax, dword[rbp - 160]
        jae cmm_LBB33_41
        add esi, dword[rbp - 84]
        mov edi, dword[rbp - 156]
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
cmm_LBB33_41:
        inc r15d
        dec r14d
        jmp cmm_LBB33_37
cmm_LBB33_38:
        mov ecx, dword[rbp - 144]
        inc ecx
        mov ebx, dword[rbp - 140]
        mov r15d, dword[rbp - 152]
        add r15d, ebx
        mov r14d, dword[rbp - 148]
        sub r14d, ebx
        mov rdi, qword[rbp - 192]
        jmp cmm_LBB33_35
cmm_LBB33_42:
        add edi, 2
        mov rcx, qword[rbp - 112]
        jmp cmm_LBB33_14
cmm_LBB33_8:
        mov rax, qword[rbp - 104]
        inc rax
        jmp cmm_LBB33_5
cmm_LBB33_44:
        inc rcx
        mov eax, dword[rbp - 124]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB33_2
cmm_LBB33_43:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL4itoai:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [_ZZL4itoaiE3buf+10]
        push 10
        pop r8
cmm_LBB34_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB34_1
        test edi, edi
        js cmm_LBB34_4
        inc rcx
        jmp cmm_LBB34_5
cmm_LBB34_4:
        mov byte[rcx], 45
cmm_LBB34_5:
        mov rax, rcx
        pop rbp
        ret
_Z14HandleKeyEventv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        call _ZL6GetKeyv
        mov r12d, dword[_ZL12key_scancode]
        cmp r12d, 127
        setg al
        test r12d, r12d
        sete cl
        or cl, al
        jne cmm_LBB35_109
        cmp r12d, 1
        jne cmm_LBB35_3
        cmp dword[bar], 0
        push 1
        pop rax
        push 14
        pop rdi
        cmove edi, eax
        jmp cmm_LBB35_7
cmm_LBB35_3:
        mov r15d, dword[_ZL12key_modifier]
        cmp r12d, 61
        sete cl
        mov eax, dword[bar]
        cmp eax, 2
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB35_5
        and r15d, 3
        xor edi, edi
        cmp r15d, 1
        adc edi, 4
        jmp cmm_LBB35_7
cmm_LBB35_5:
        test eax, eax
        sete cl
        cmp r12d, 28
        setne dl
        or dl, cl
        jne cmm_LBB35_8
        test r15b, 3
        sete cl
        cmp eax, 3
        setne al
        or al, cl
        movzx eax, al
        lea edi, [rax + 8*rax]
        add edi, 4
        jmp cmm_LBB35_7
cmm_LBB35_8:
        test r15b, 12
        je cmm_LBB35_20
        cmp r12d, 12
        je cmm_LBB35_29
        cmp r12d, 13
        je cmm_LBB35_28
        cmp r12d, 15
        je cmm_LBB35_40
        cmp r12d, 18
        je cmm_LBB35_36
        cmp r12d, 23
        je cmm_LBB35_39
        cmp r12d, 24
        je cmm_LBB35_37
        cmp r12d, 33
        je cmm_LBB35_35
        cmp r12d, 80
        je cmm_LBB35_29
        cmp r12d, 72
        je cmm_LBB35_28
        cmp r12d, 38
        jne cmm_LBB35_20
        push 2
        pop rdi
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z6prompti
cmm_LBB35_20:
        test eax, eax
        je cmm_LBB35_22
        test byte[field+56], 2
        jne cmm_LBB35_26
cmm_LBB35_22:
        test r15b, 12
        sete al
        cmp r12d, 30
        setne cl
        or cl, al
        jne cmm_LBB35_24
        and dword[anchor], 0
        mov eax, dword[textbuf+8]
        mov dword[caret], eax
        jmp cmm_LBB35_85
cmm_LBB35_24:
        test r15b, 12
        sete al
        cmp r12d, 46
        setne cl
        or cl, al
        jne cmm_LBB35_30
        push 12
        jmp cmm_LBB35_38
cmm_LBB35_26:
        mov r12d, dword[_ZL11key_editbox]
        mov r14d, r12d
        shr r14d, 16
        mov ebx, r12d
        shr ebx, 8
        mov r13d, ebx
        and r13d, 255
        je cmm_LBB35_41
        xor r15d, r15d
        xor edi, edi
        mov esi, r14d
        call _ZL17cmm_key_characterhh
        cmp al, bl
        cmove r13d, r15d
        jmp cmm_LBB35_42
cmm_LBB35_28:
        push 7
        jmp cmm_LBB35_38
cmm_LBB35_29:
        push 6
        jmp cmm_LBB35_38
cmm_LBB35_30:
        mov ebx, dword[caret]
        mov edi, ebx
        call _Z6row_atj
        mov ecx, dword[lines+8]
        xor esi, esi
        mov edx, eax
        cmp eax, ecx
        jae cmm_LBB35_32
        mov rsi, qword[lines]
        mov esi, dword[rsi + 4*rdx]
cmm_LBB35_32:
        cmp r12d, 75
        setne dil
        test ebx, ebx
        sete r8b
        or r8b, dil
        jne cmm_LBB35_52
        dec ebx
        jmp cmm_LBB35_34
cmm_LBB35_35:
        push 3
        jmp cmm_LBB35_38
cmm_LBB35_36:
        push 10
        jmp cmm_LBB35_38
cmm_LBB35_37:
        push 2
        jmp cmm_LBB35_38
cmm_LBB35_39:
        push 11
        jmp cmm_LBB35_38
cmm_LBB35_40:
        push 8
cmm_LBB35_38:
        pop rdi
cmm_LBB35_7:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z6actioni
cmm_LBB35_41:
        xor r13d, r13d
cmm_LBB35_42:
        call _ZL11edit_canvasm
        mov rbx, rax
        mov rax, qword[_ZL7cmm_key]
        mov rcx, rax
        shr rcx, 40
        mov esi, dword[field+56]
        mov r15d, esi
        and r15d, 65536
        shr eax, 8
        and eax, 2097151
        cmove eax, r13d
        cmp r12d, dword[_ZL11key_editbox]
        cmovne eax, r13d
        test r15d, r15d
        cmove eax, r13d
        mov edi, ecx
        and edi, 12
        xor edi, 4
        mov rdx, qword[field+40]
        test rdx, rdx
        setne r8b
        mov r9d, esi
        and r9d, 2050
        xor r9d, 2
        or r9d, edi
        sete dil
        and dil, r8b
        cmp dil, 1
        jne cmm_LBB35_65
        lea edi, [r14 - 45]
        cmp edi, 1
        ja cmm_LBB35_54
        test sil, 4
        je cmm_LBB35_109
        mov eax, dword[field+64]
        movzx ecx, word[field+76]
        cmp eax, ecx
        je cmm_LBB35_109
        mov esi, dword[field+60]
        cmp esi, ecx
        jb cmm_LBB35_109
        cmp eax, esi
        ja cmm_LBB35_109
        cmp esi, dword[field+32]
        ja cmm_LBB35_109
        mov esi, eax
        sub esi, ecx
        mov edi, ecx
        cmovb edi, eax
        add rdx, rdi
        sub ecx, eax
        cmovb ecx, esi
        shr r15d, 16
        xor r15, 1
        push 13
        pop rdi
        mov esi, 131
        mov r8, r15
        call cmm_call
        cmp r14d, 45
        jne cmm_LBB35_109
        test rax, rax
        jne cmm_LBB35_109
        mov rax, qword[_ZL7cmm_box+24]
        lea rdi, [field]
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
cmm_LBB35_52:
        cmp r12d, 77
        sete dil
        mov r14d, dword[textbuf+8]
        cmp ebx, r14d
        setb r8b
        and r8b, dil
        cmp r8b, 1
        jne cmm_LBB35_66
        inc ebx
cmm_LBB35_34:
        mov r14d, ebx
cmm_LBB35_83:
        mov dword[caret], r14d
        test r15b, 3
        jne cmm_LBB35_85
        mov dword[anchor], r14d
cmm_LBB35_85:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z6revealv
cmm_LBB35_54:
        cmp r14d, 47
        jne cmm_LBB35_65
        lea rdi, [rbp - 64]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB35_109
        mov r12, rax
        sub r12d, 1
        jb cmm_LBB35_109
        mov rcx, qword[rbp - 64]
        lea r8, [rbp - 56]
        mov edi, r12d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        mov r13, rax
        add rax, -8388609
        cmp rax, -8388608
        jb cmm_LBB35_109
        cmp r13, 196605
        ja cmm_LBB35_109
        mov eax, dword[rbp - 56]
        and eax, -5
        jne cmm_LBB35_109
        lea rdi, [r13 + 13]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB35_109
        mov r14, rax
        mov rsi, rax
        add rsi, 12
        mov rcx, qword[rbp - 64]
        lea r8, [rbp - 56]
        mov edi, r12d
        mov qword[rbp - 48], rsi
        mov rdx, r13
        call cmm_clip_read
        cmp rax, r13
        jne cmm_LBB35_108
        lea eax, [r13 + 12]
        mov dword[r14], eax
        mov ecx, dword[rbp - 56]
        test ecx, ecx
        je cmm_LBB35_86
        cmp ecx, 4
        jne cmm_LBB35_87
        push 1
        pop rax
        jmp cmm_LBB35_88
cmm_LBB35_65:
        movzx r8d, cl
        mov r9, qword[_ZL7cmm_box+32]
        lea rdi, [field]
        mov rsi, rbx
        mov edx, eax
        mov ecx, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp r9
cmm_LBB35_66:
        cmp r12d, 81
        je cmm_LBB35_74
        cmp r12d, 72
        je cmm_LBB35_78
        cmp r12d, 73
        je cmm_LBB35_74
        cmp r12d, 79
        je cmm_LBB35_76
        cmp r12d, 80
        je cmm_LBB35_75
        cmp r12d, 71
        jne cmm_LBB35_109
        cmp eax, ecx
        setae al
        test r15b, 12
        setne cl
        xor r14d, r14d
        or cl, al
        jne cmm_LBB35_83
        mov rax, qword[lines]
        mov r14d, dword[rax + 4*rdx]
        jmp cmm_LBB35_83
cmm_LBB35_74:
        mov edi, dword[visible]
        mov edx, edi
        neg edx
        cmp r12d, 73
        cmovne edx, edi
        jmp cmm_LBB35_80
cmm_LBB35_75:
        push 1
        jmp cmm_LBB35_79
cmm_LBB35_76:
        test r15b, 12
        jne cmm_LBB35_83
        mov edi, eax
        call _Z7row_endi
        mov r14d, eax
        jmp cmm_LBB35_83
cmm_LBB35_78:
        push -1
cmm_LBB35_79:
        pop rdx
cmm_LBB35_80:
        sub ebx, esi
        add edx, eax
        lea edi, [rcx - 1]
        cmp edx, edi
        cmovl edi, edx
        xor r14d, r14d
        test edx, edx
        cmovs edi, r14d
        cmp edi, ecx
        jae cmm_LBB35_82
        mov rax, qword[lines]
        mov ecx, edi
        mov r14d, dword[rax + 4*rcx]
cmm_LBB35_82:
        add r14d, ebx
        mov dword[caret], r14d
        call _Z7row_endi
        cmp r14d, eax
        cmovae r14d, eax
        jmp cmm_LBB35_83
cmm_LBB35_86:
        xor eax, eax
        jmp cmm_LBB35_88
cmm_LBB35_87:
        xor eax, eax
        cmp ecx, 1
        sete al
        xor eax, 3
cmm_LBB35_88:
        mov dword[r14 + 4], eax
        mov r12d, dword[rbp - 52]
        mov dword[r14 + 8], r12d
        mov byte[r14 + r13 + 12], 0
        mov eax, dword[r14]
        mov r13d, eax
        add r13d, -12
        je cmm_LBB35_90
        add eax, -13
        mov rcx, qword[rbp - 48]
        cmp byte[rcx + rax], 0
        cmove r13d, eax
        jmp cmm_LBB35_91
cmm_LBB35_90:
        xor r13d, r13d
cmm_LBB35_91:
        test r15d, r15d
        je cmm_LBB35_98
        test r12d, r12d
        je cmm_LBB35_102
        lea eax, [r13 - 1]
        cmp eax, dword[field+32]
        jae cmm_LBB35_108
        mov r12d, r13d
        imul rdi, r12, 6
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB35_108
        mov r15, rax
        xor eax, eax
cmm_LBB35_96:
        cmp r12, rax
        je cmm_LBB35_105
        mov rcx, qword[rbp - 48]
        mov cl, byte[rcx + rax]
        mov byte[r15 + rax], cl
        inc rax
        jmp cmm_LBB35_96
cmm_LBB35_98:
        mov ecx, r13d
        cmp r12d, 1
        je cmm_LBB35_103
        test r13d, r13d
        je cmm_LBB35_103
        mov rdi, rcx
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB35_108
        mov r15, rax
        mov rdi, qword[rbp - 48]
        mov rsi, rax
        mov edx, r13d
        mov ecx, r12d
        call cmm_clip_convert
        mov rcx, rax
        mov eax, dword[r15 - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rax]
        mov qword[r15], rsi
        mov qword[rdx + 8*rax], r15
        jmp cmm_LBB35_103
cmm_LBB35_102:
        mov ecx, r13d
cmm_LBB35_103:
        test rcx, rcx
        jle cmm_LBB35_108
        lea rdi, [field]
        mov rsi, rbx
        mov rdx, qword[rbp - 48]
        call qword[_ZL7cmm_box+24]
        jmp cmm_LBB35_108
cmm_LBB35_105:
        lea eax, [r13 + 2*r13]
        mov rsi, r15
        add rsi, rax
        mov ecx, dword[r14 + 8]
        mov rdi, r15
        mov edx, r13d
        call cmm_clip_expand
        test rax, rax
        jle cmm_LBB35_107
        lea rdi, [field]
        mov rsi, rbx
        mov rdx, r15
        mov ecx, eax
        call qword[_ZL7cmm_box+24]
cmm_LBB35_107:
        mov eax, dword[r15 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r15], rdx
        mov qword[rcx + 8*rax], r15
cmm_LBB35_108:
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
cmm_LBB35_109:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z16HandleMouseEventv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call _ZL13cmm_mouse_getv
        mov al, byte[_ZL5mouse.3]
        shr al, 1
        mov ecx, dword[_ZL5mouse.8]
        test ecx, ecx
        setne dl
        and dl, al
        push 38
        pop rdi
        push 72
        pop r8
        cmp dl, 1
        jne cmm_LBB36_3
        mov esi, dword[_ZL5mouse.1]
        cmp dword[bar], 0
        mov eax, r8d
        cmove eax, edi
        cmp esi, eax
        jl cmm_LBB36_3
        mov eax, dword[Form+16]
        add eax, -20
        cmp esi, eax
        jge cmm_LBB36_3
        and dword[dragging], 0
        mov dword[menu_id], 20
        mov edi, dword[_ZL5mouse.0]
        lea r8, [rmb_menu]
        xor edx, edx
        xor ecx, ecx
        pop rbx
        pop r14
        pop rbp
        jmp _ZL16cmm_launch_lmenuiiiiPKc
cmm_LBB36_3:
        mov eax, dword[_ZL5mouse.19]
        test eax, eax
        je cmm_LBB36_5
        imul eax, eax, 7
        add dword[first], eax
cmm_LBB36_28:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB36_5:
        mov edx, dword[bar]
        test edx, edx
        je cmm_LBB36_7
        test byte[field+57], 1
        jne cmm_LBB36_10
cmm_LBB36_7:
        mov ebx, dword[_ZL5mouse.7]
        test ebx, ebx
        je cmm_LBB36_16
        and dword[dragging], 0
        test edx, edx
        mov eax, dword[_ZL5mouse.1]
        cmove r8d, edi
        cmp eax, r8d
        jge cmm_LBB36_11
        test edx, edx
        je cmm_LBB36_28
cmm_LBB36_10:
        pop rbx
        pop r14
        pop rbp
        jmp _ZL14edit_box_mousem
cmm_LBB36_16:
        cmp dword[dragging], 0
        je cmm_LBB36_14
        xor eax, eax
        jmp cmm_LBB36_18
cmm_LBB36_11:
        mov esi, dword[Form+16]
        add esi, -20
        cmp eax, esi
        jge cmm_LBB36_28
        and dword[field+56], 65536
        cmp dword[_ZL5mouse.4], 0
        je cmm_LBB36_14
        movzx esi, word[scroll+2]
        cmp dword[_ZL5mouse.0], esi
        jge cmm_LBB36_14
        mov dword[dragging], 1
        test ecx, ecx
        jne cmm_LBB36_27
        jmp cmm_LBB36_21
cmm_LBB36_14:
        mov esi, dword[scroll+16]
        mov al, 1
        cmp esi, dword[scroll+20]
        jbe cmm_LBB36_18
        call _ZL13scroll_canvasv
        mov edx, dword[_ZL5mouse.0]
        mov ecx, dword[_ZL5mouse.1]
        mov r8d, dword[_ZL5mouse.2]
        lea rdi, [scroll]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        call qword[_ZL10cmm_scroll+16]
        mov eax, dword[scroll+24]
        mov dword[first], eax
        jmp cmm_LBB36_28
cmm_LBB36_18:
        test ecx, ecx
        setne cl
        cmp dword[_ZL5mouse.4], 0
        sete sil
        or sil, cl
        je cmm_LBB36_19
cmm_LBB36_27:
        and dword[dragging], 0
        jmp cmm_LBB36_28
cmm_LBB36_19:
        test al, al
        jne cmm_LBB36_28
        mov eax, dword[_ZL5mouse.1]
cmm_LBB36_21:
        lea ecx, [rax - 72]
        add eax, -38
        test edx, edx
        cmovne eax, ecx
        cdq
        idiv dword[ch]
        add eax, dword[first]
        mov ecx, dword[lines+8]
        lea edi, [rcx - 1]
        cmp eax, edi
        cmovl edi, eax
        xor esi, esi
        test eax, eax
        cmovs edi, esi
        mov r8d, 0
        cmp edi, ecx
        jae cmm_LBB36_23
        mov rax, qword[lines]
        mov ecx, edi
        mov r8d, dword[rax + 4*rcx]
cmm_LBB36_23:
        mov r9d, dword[_ZL5mouse.0]
        mov ecx, dword[cw]
        push 2
        pop r10
        mov eax, ecx
        cdq
        idiv r10d
        add eax, r9d
        add eax, -5
        cdq
        idiv ecx
        mov r14d, dword[cols]
        cmp eax, r14d
        cmovl r14d, eax
        test eax, eax
        cmovs r14d, esi
        add r14d, r8d
        mov dword[caret], r14d
        call _Z7row_endi
        cmp r14d, eax
        cmovae r14d, eax
        mov dword[caret], r14d
        test ebx, ebx
        je cmm_LBB36_25
        mov dword[anchor], r14d
cmm_LBB36_25:
        pop rbx
        pop r14
        pop rbp
        jmp _Z6revealv
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB37_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB37_2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[_ZL5mouse.19], 0
        push 3
        pop rdi
        call cmm_read_input
        mov rbx, rax
        movsx r15d, bx
        mov r12d, ebx
        sar r12d, 16
        mov rdi, rax
        shr rdi, 40
        shr rbx, 32
        mov r13d, ebx
        or r13d, edi
        and r13d, 7
        mov ecx, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        mov esi, dword[_ZL5mouse.14]
        test esi, esi
        setne al
        test r13d, r13d
        sete r8b
        and r8b, al
        mov eax, r13d
        cmovne eax, esi
        mov dword[_ZL5mouse.3], eax
        mov r9d, eax
        and r9d, 1
        xor r10d, r10d
        movzx eax, r8b
        mov dword[_ZL5mouse.8], eax
        mov dword[_ZL5mouse.4], r9d
        test dil, 7
        setne r10b
        mov dword[_ZL5mouse.7], r10d
        je cmm_LBB37_4
        mov byte[_ZL5mouse.10], 0
        mov cl, 1
        jmp cmm_LBB37_8
cmm_LBB37_4:
        xor ecx, r15d
        xor edx, r12d
        or edx, ecx
        setne cl
        test esi, esi
        je cmm_LBB37_6
        test cl, cl
        je cmm_LBB37_6
        mov byte[_ZL5mouse.10], 1
        xor ecx, ecx
        jmp cmm_LBB37_8
cmm_LBB37_6:
        mov cl, byte[_ZL5mouse.10]
        xor cl, 1
cmm_LBB37_8:
        mov byte[_ZL5mouse.12], 0
        test eax, eax
        je cmm_LBB37_16
        test cl, 1
        je cmm_LBB37_16
        call cmm_ticks
        mov r14, rax
        push 13
        pop rdi
        push 49
        pop rsi
        push 2
        pop rdx
        push -1
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov ecx, dword[_ZL5mouse.3]
        cmp dword[_ZL5mouse.15], ecx
        jne cmm_LBB37_15
        cmp r15d, dword[_ZL5mouse.16]
        jne cmm_LBB37_15
        cmp r12d, dword[_ZL5mouse.17]
        sete dl
        test rax, rax
        setg sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB37_15
        mov rdx, r14
        sub rdx, qword[_ZL5mouse.18]
        cmp rdx, rax
        ja cmm_LBB37_15
        mov byte[_ZL5mouse.12], 1
cmm_LBB37_15:
        mov qword[_ZL5mouse.18], r14
        mov dword[_ZL5mouse.16], r15d
        mov dword[_ZL5mouse.17], r12d
        cmp byte[_ZL5mouse.12], 0
        mov eax, 0
        cmovne ecx, eax
        mov dword[_ZL5mouse.15], ecx
        mov eax, dword[_ZL5mouse.8]
cmm_LBB37_16:
        test eax, eax
        je cmm_LBB37_18
        mov byte[_ZL5mouse.10], 0
cmm_LBB37_18:
        mov dword[_ZL5mouse.14], r13d
        mov dword[_ZL5mouse.0], r15d
        mov dword[_ZL5mouse.1], r12d
        mov dword[_ZL5mouse.2], ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL14edit_box_mousem:
        push rbp
        mov rbp, rsp
        call _ZL11edit_canvasm
        mov r9, qword[_ZL7cmm_box+40]
        mov edx, dword[_ZL5mouse.0]
        mov ecx, dword[_ZL5mouse.1]
        mov r8d, dword[_ZL5mouse.2]
        lea rdi, [field]
        mov rsi, rax
        pop rbp
        jmp r9
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov qword[rbp - 48], rdi
        call _ZL10cmm_sc_getv
        call _Z15LoadIniSettingsv
        call _ZL13cmm_load_proci
        xor r13d, r13d
        xor edi, edi
        call _ZL10cmm_dialogP10opendialogb
        mov eax, dword[font_size]
        test eax, eax
        cmovle eax, r13d
        cmp eax, 5
        push 5
        pop rcx
        cmovl ecx, eax
        mov dword[font_size], ecx
        mov eax, dword[user_encoding]
        test eax, eax
        cmovle eax, r13d
        cmp eax, 6
        push 6
        pop rcx
        cmovl ecx, eax
        mov dword[user_encoding], ecx
        xor eax, eax
        cmp dword[curcol_scheme], r13d
        setg al
        mov dword[curcol_scheme], eax
        call cmm_workarea
        mov r14, rax
        shr r14d, 16
        call cmm_workarea
        mov r15, rax
        mov ebx, 65535
        and r15d, ebx
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r12, rax
        and r12d, ebx
        call cmm_workarea
        shr rax, 32
        add eax, r14d
        sub r15d, eax
        inc r15d
        cmp r12d, 641
        mov eax, 640
        cmovb r12d, eax
        cmp r15d, 251
        mov ecx, 250
        cmovl r15d, ecx
        mov edx, dword[Form+12]
        cmp edx, r12d
        mov esi, r12d
        cmovl esi, edx
        cmp edx, eax
        cmovl esi, eax
        mov dword[Form+12], esi
        mov eax, dword[Form+16]
        cmp eax, r15d
        mov edx, r15d
        cmovl edx, eax
        cmp eax, ecx
        cmovl edx, ecx
        mov dword[Form+16], edx
        mov eax, dword[Form+4]
        sub r12d, esi
        cmp eax, r12d
        cmovl r12d, eax
        test eax, eax
        cmovs r12d, r13d
        mov dword[Form+4], r12d
        mov eax, dword[Form+8]
        add r15d, r14d
        sub r15d, edx
        cmp eax, r15d
        cmovl r15d, eax
        cmp eax, r14d
        cmovl r15d, r14d
        mov dword[Form+8], r15d
        lea rax, [cmm_L_str_24]
        mov qword[status], rax
        mov rdi, qword[rbp - 48]
        call _Z8LoadFilePc
        test al, al
        jne cmm_LBB39_2
        lea rdi, [cmm_L_str_24]
        call _Z8LoadFilePc
        test al, al
        je cmm_LBB39_86
cmm_LBB39_2:
        cmp dword[frame_w], 0
        jne cmm_LBB39_4
        mov byte[_ZL12cmm_min_size], 1
cmm_LBB39_4:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB39_5
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB39_28
        cmp dword[_ZL9cmm_popup+7184], 0
        je cmm_LBB39_20
        mov ebx, dword[_ZL9cmm_popup+7168]
        mov r13d, dword[_ZL9cmm_popup+7172]
        mov r14d, dword[_ZL9cmm_popup+7176]
        mov r15d, dword[_ZL9cmm_popup+7180]
        mov r8d, dword[_ZL2sc+20]
        mov edi, ebx
        mov esi, r13d
        mov edx, r14d
        mov ecx, r15d
        call _ZL7DrawBariiiij
        lea edx, [r14 - 1]
        lea ecx, [r15 - 1]
        mov r8d, dword[_ZL2sc+12]
        mov r9d, dword[_ZL2sc+8]
        mov edi, ebx
        mov esi, r13d
        call _ZL15DrawRectangle3Diiiijj
        lea eax, [r13 + 2]
        mov qword[rbp - 72], rax
        mov eax, r13d
        add eax, 6
        mov dword[rbp - 100], eax
        lea eax, [r15 + r13]
        add eax, -2
        mov dword[rbp - 56], eax
        lea eax, [rbx + 4]
        mov dword[rbp - 96], eax
        lea eax, [r14 - 8]
        mov dword[rbp - 92], eax
        lea eax, [rbx + 2]
        mov dword[rbp - 80], eax
        mov eax, r14d
        add eax, -4
        mov dword[rbp - 76], eax
        mov eax, ebx
        add eax, 13
        mov dword[rbp - 88], eax
        lea eax, [rbx + r14]
        add eax, -13
        mov dword[rbp - 84], eax
        xor edx, edx
        lea r15, [_ZL9cmm_popup+4112]
        xor eax, eax
cmm_LBB39_9:
        movsxd rcx, dword[_ZL9cmm_popup+7184]
        cmp rdx, rcx
        jge cmm_LBB39_20
        mov r12, qword[r15 - 16]
        mov rcx, qword[r15 - 8]
        mov qword[rbp - 64], rcx
        mov r13d, dword[r15]
        mov rcx, qword[rbp - 72]
        lea ebx, [rcx + r13]
        sub ebx, dword[_ZL9cmm_popup+7192]
        cmp r13d, eax
        mov qword[rbp - 48], rdx
        jle cmm_LBB39_14
        cmp ebx, dword[rbp - 100]
        jl cmm_LBB39_14
        cmp ebx, dword[rbp - 56]
        jge cmm_LBB39_14
        lea esi, [rbx - 2]
        mov r8d, dword[_ZL2sc+8]
        mov edi, dword[rbp - 96]
        mov edx, dword[rbp - 92]
        push 1
        pop rcx
        call _ZL7DrawBariiiij
        mov rdx, qword[rbp - 48]
cmm_LBB39_14:
        cmp ebx, dword[rbp - 72]
        setl al
        lea ecx, [rbx + 24]
        cmp ecx, dword[rbp - 56]
        setg cl
        or cl, al
        jne cmm_LBB39_19
        mov r14d, dword[_ZL9cmm_popup+7188]
        cmp rdx, r14
        jne cmm_LBB39_17
        mov r8d, dword[_ZL2sc+24]
        mov edi, dword[rbp - 80]
        mov esi, ebx
        mov edx, dword[rbp - 76]
        push 24
        pop rcx
        call _ZL7DrawBariiiij
        mov rdx, qword[rbp - 48]
cmm_LBB39_17:
        xor eax, eax
        cmp rdx, r14
        setne al
        add ebx, 4
        lea rcx, [_ZL2sc]
        mov ecx, dword[rcx + 4*rax + 28]
        mov edi, dword[rbp - 88]
        mov esi, ebx
        mov edx, 144
        mov r8, r12
        call _ZL9WriteTextiiijPKc
        mov rdx, qword[rbp - 48]
        cmp qword[rbp - 64], 0
        je cmm_LBB39_19
        xor r12d, r12d
        cmp rdx, r14
        setne r12b
        mov r14, qword[rbp - 64]
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        shl eax, 3
        mov edi, dword[rbp - 84]
        sub edi, eax
        lea rax, [_ZL2sc]
        mov ecx, dword[rax + 8*r12 + 28]
        mov esi, ebx
        mov edx, 144
        mov r8, r14
        call _ZL9WriteTextiiijPKc
        mov rdx, qword[rbp - 48]
cmm_LBB39_19:
        add r13d, 24
        inc rdx
        add r15, 24
        mov eax, r13d
        jmp cmm_LBB39_9
cmm_LBB39_5:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB39_84
cmm_LBB39_20:
        cmp dword[frame_w], 0
        push -4
        pop r10
        je cmm_LBB39_27
        xor eax, eax
        push 9
        pop rcx
        push -2
        pop rdx
cmm_LBB39_22:
        cmp eax, 3
        je cmm_LBB39_27
        mov rsi, qword[frame]
        mov edi, r10d
cmm_LBB39_24:
        lea r8d, [rcx + rdi]
        cmp r8d, -4
        je cmm_LBB39_25
        mov r8d, dword[frame_h]
        add r8d, edx
        imul r8d, dword[frame_w]
        lea r9d, [rdi + r8]
        add r8d, edi
        inc r8d
        mov dword[rsi + 4*r8], 7898768
        mov dword[rsi + 4*r9], 12634319
        add edi, -3
        jmp cmm_LBB39_24
cmm_LBB39_25:
        inc eax
        add edx, -3
        add ecx, -3
        jmp cmm_LBB39_22
cmm_LBB39_27:
        mov rdi, qword[frame]
        call cmm_present_buffer
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB39_28:
        cmp dword[frame_w], 0
        push 16
        pop rcx
        push -1
        pop rbx
        mov r14, rbx
        je cmm_LBB39_30
        call cmm_ticks
        mov r14, qword[_ZL12cmm_retry_at]
        xor ecx, ecx
        sub r14, rax
        cmovbe r14, rbx
        setbe cl
        shl ecx, 12
        or ecx, 16
cmm_LBB39_30:
        mov eax, ecx
        or eax, 67108879
        cmp dword[_ZL9cmm_popup+7184], 0
        cmove eax, ecx
        mov rcx, qword[_ZL15menu_process_id]
        mov edx, eax
        or edx, 256
        mov qword[rbp - 48], rcx
        test rcx, rcx
        cmove edx, eax
        or edx, 33557007
        mov qword[rbp - 64], rdx
        mov byte[_ZL17cmm_pending_mouse], 0
        mov r12d, dword[_ZL5mouse.14]
        mov rax, r14
cmm_LBB39_31:
        add rax, -1
        mov qword[rbp - 56], rax
        mov rcx, r14
        push 1
        pop rax
        cmovb rcx, rax
        test r12d, r12d
        cmove rcx, r14
        mov qword[rbp - 72], rcx
cmm_LBB39_32:
        push 15
        pop rdi
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 72]
        xor ecx, ecx
        mov r8, qword[rbp - 48]
        call cmm_call
        mov rbx, rax
        test r12d, r12d
        je cmm_LBB39_44
        test rbx, rbx
        jne cmm_LBB39_44
        mov r15, r14
        mov r13d, dword[_ZL5mouse.0]
        mov r14d, dword[_ZL5mouse.1]
        mov ebx, dword[_ZL5mouse.14]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp r13d, dword[_ZL5mouse.0]
        jne cmm_LBB39_50
        cmp r14d, dword[_ZL5mouse.1]
        jne cmm_LBB39_50
        mov eax, dword[_ZL5mouse.2]
        mov ecx, eax
        and ecx, 7
        cmp ebx, ecx
        jne cmm_LBB39_50
        and eax, 1792
        jne cmm_LBB39_50
        mov r14, r15
        test r15, r15
        js cmm_LBB39_32
        cmp r14, 2
        mov rax, qword[rbp - 56]
        mov r14, rax
        jb cmm_LBB39_4
        jmp cmm_LBB39_31
cmm_LBB39_50:
        mov byte[_ZL17cmm_pending_mouse], 1
        mov eax, dword[_ZL9cmm_popup+7184]
        push 2
        pop rbx
cmm_LBB39_51:
        test eax, eax
        je cmm_LBB39_54
        mov eax, ebx
        and eax, 67108879
        je cmm_LBB39_54
        mov rdi, rbx
cmm_LBB39_83:
        call _ZL14cmm_menu_eventl
cmm_LBB39_84:
        call _ZL10cmm_sc_getv
        call _Z14EventMenuClickv
cmm_LBB39_85:
        call _Z11draw_windowv
        jmp cmm_LBB39_4
cmm_LBB39_54:
        mov r12, rbx
        or r12, 2
        test ebx, 67108868
        cmove r12, rbx
        mov eax, r12d
        and eax, 514
        cmp eax, 512
        jne cmm_LBB39_56
        call _ZL13cmm_mouse_getv
        push 13
        pop rdi
        push 102
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB39_77:
        mov byte[_ZL17cmm_pending_mouse], 1
        call _Z16HandleMouseEventv
        jmp cmm_LBB39_85
cmm_LBB39_44:
        cmp qword[rbp - 48], 0
        je cmm_LBB39_45
        xor eax, eax
        cmp rbx, -3
        je cmm_LBB39_43
        mov rax, -9223372036854775792
        add rax, 240
        and rax, rbx
        cmp rax, 256
        jne cmm_LBB39_45
        mov rdi, qword[rbp - 48]
        call cmm_menu_result
cmm_LBB39_43:
        and qword[_ZL15menu_process_id], 0
        mov dword[_ZL9cmm_popup+7196], eax
        mov rax, rbx
        mov rcx, -9223372036854775792
        and rax, rcx
        cmp rax, 16
        jne cmm_LBB39_84
        jmp cmm_LBB39_46
cmm_LBB39_56:
        bt r12d, 12
        jae cmm_LBB39_64
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        and qword[_ZL12cmm_retry_at], 0
        test rax, rax
        jle cmm_LBB39_64
        mov rbx, rax
        mov r13d, ebx
        shr r13d, 16
        mov eax, dword[frame_w]
        movsxd r14, dword[frame_h]
        imul r14, rax
        movzx eax, bx
        mov r15, r13
        imul r15, rax
        cmp r15, r14
        jle cmm_LBB39_60
        mov rdi, r15
        call _ZL18cmm_reserve_canvasl
        push 25
        pop rcx
        test eax, eax
        je cmm_LBB39_63
cmm_LBB39_60:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, rbx
        call cmm_call
        cmp rax, rbx
        jne cmm_LBB39_61
        movzx eax, bx
        mov dword[frame_w], eax
        mov dword[frame_h], r13d
        cmp r15, r14
        jge cmm_LBB39_74
        mov rdi, r15
        call _ZL18cmm_reserve_canvasl
cmm_LBB39_74:
        and dword[_ZL9cmm_count], 0
        jmp cmm_LBB39_84
cmm_LBB39_45:
        test rbx, rbx
        js cmm_LBB39_86
cmm_LBB39_46:
        push 1
        pop rdi
        test bl, 16
        jne cmm_LBB39_81
        bt ebx, 25
        mov eax, dword[_ZL9cmm_popup+7184]
        jae cmm_LBB39_51
        and dword[_ZL5mouse.2], 0
        mov byte[_ZL5mouse.10], 0
        and dword[_ZL5mouse.15], 0
        and dword[_ZL5mouse.14], 0
        test eax, eax
        je cmm_LBB39_49
        mov edi, 33554432
        jmp cmm_LBB39_83
cmm_LBB39_49:
        xor eax, eax
        jmp cmm_LBB39_51
cmm_LBB39_61:
        push 5
        pop rcx
        cmp r15, r14
        jle cmm_LBB39_63
        mov rdi, r14
        call _ZL18cmm_reserve_canvasl
        push 5
        pop rcx
cmm_LBB39_63:
        mov rbx, rcx
        call cmm_ticks
        add rax, rbx
        mov qword[_ZL12cmm_retry_at], rax
cmm_LBB39_64:
        bt r12d, 11
        jb cmm_LBB39_84
        test r12b, 2
        jne cmm_LBB39_66
        test r12b, 8
        jne cmm_LBB39_76
        test r12b, 1
        je cmm_LBB39_4
        call _Z14HandleKeyEventv
        jmp cmm_LBB39_85
cmm_LBB39_66:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        lea rdi, [_ZL11cmm_buttons]
        je cmm_LBB39_77
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        imul rcx, rcx, 20
cmm_LBB39_68:
        test rcx, rcx
        je cmm_LBB39_77
        mov esi, eax
        sub esi, dword[rcx + rdi - 20]
        cmp esi, dword[rcx + rdi - 12]
        jae cmm_LBB39_71
        mov esi, edx
        sub esi, dword[rcx + rdi - 16]
        cmp esi, dword[rcx + rdi - 8]
        jb cmm_LBB39_80
cmm_LBB39_71:
        add rcx, -20
        jmp cmm_LBB39_68
cmm_LBB39_76:
        call _ZL13cmm_mouse_getv
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[_ZL5mouse.19], eax
        jmp cmm_LBB39_77
cmm_LBB39_80:
        movzx edi, word[rcx + rdi - 4]
cmm_LBB39_81:
        call _Z6actioni
        jmp cmm_LBB39_85
cmm_LBB39_86:
        call _ZL11ExitProcessv
_ZL10cmm_sc_getv:
        push rbp
        mov rbp, rsp
        lea rdx, [_ZL2sc]
        push 13
        pop rdi
        push 120
        pop rsi
        push 40
        pop rcx
        xor r8d, r8d
        pop rbp
        jmp cmm_call
_ZL13cmm_load_proci:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov bl, 1
        cmp qword[_ZL8cmm_proc], 0
        je cmm_LBB41_1
cmm_LBB41_7:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB41_1:
        lea rdx, [cmm_L_str_79]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB41_2
        mov r14, rax
        lea rcx, [cmm_L_str_80]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB41_5
        mov qword[_ZL8cmm_proc+8], rax
        lea rcx, [cmm_L_str_81]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB41_5
        mov qword[_ZL8cmm_proc+16], rax
        mov qword[_ZL8cmm_proc], r14
        jmp cmm_LBB41_7
cmm_LBB41_5:
        xor ebx, ebx
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB41_7
cmm_LBB41_2:
        xor ebx, ebx
        jmp cmm_LBB41_7
_ZL12cmm_load_inib:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_ini], 0
        jne cmm_LBB42_11
        lea rdx, [cmm_L_str_55]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB42_16
        mov rbx, rax
        lea rcx, [cmm_L_str_56]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB42_15
        mov qword[_ZL7cmm_ini+16], rax
        lea rcx, [cmm_L_str_57]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB42_15
        mov qword[_ZL7cmm_ini+32], rax
        lea rsi, [cmm_L_str_58]
        lea rdx, [_ZL7cmm_ini+24]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB42_15
        lea rcx, [cmm_L_str_59]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB42_15
        mov qword[_ZL7cmm_ini+48], rax
        lea rsi, [cmm_L_str_60]
        lea rdx, [_ZL7cmm_ini+40]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB42_15
        lea rsi, [cmm_L_str_61]
        lea rdx, [_ZL7cmm_ini+72]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB42_15
        lea rcx, [cmm_L_str_62]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB42_15
        mov qword[_ZL7cmm_ini+56], rax
        lea rcx, [cmm_L_str_63]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB42_15
        mov qword[_ZL7cmm_ini+64], rax
        mov qword[_ZL7cmm_ini], rbx
cmm_LBB42_11:
        cmp byte[_ZL7cmm_ini+8], 0
        jne cmm_LBB42_14
        call qword[_ZL7cmm_ini+16]
        test eax, eax
        jne cmm_LBB42_16
        mov byte[_ZL7cmm_ini+8], 1
cmm_LBB42_14:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB42_15:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB42_16:
        call _ZL11ExitProcessv
_ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB43_2
        mov qword[rbx], rax
cmm_LBB43_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB44_1
        push -1
        pop rax
cmm_LBB44_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB44_3
        jmp cmm_LBB44_4
cmm_LBB44_1:
        xor eax, eax
cmm_LBB44_4:
        pop rbp
        ret
_ZL10cmm_scalarPKhjRj:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdx]
        lea r9d, [rax + 1]
        mov dword[rdx], r9d
        movzx r8d, byte[rdi + rax]
        test r8b, r8b
        js cmm_LBB45_2
        mov eax, r8d
        jmp cmm_LBB45_13
cmm_LBB45_2:
        lea ecx, [r8 + 11]
        push -1
        pop rax
        cmp cl, -51
        jb cmm_LBB45_13
        cmp r8b, -16
        push 3
        pop r10
        sbb r10d, 0
        cmp r8b, -32
        push 1
        pop rcx
        cmovae ecx, r10d
        sub esi, r9d
        cmp ecx, esi
        ja cmm_LBB45_13
        push 63
        pop rsi
        shr esi, cl
        and esi, r8d
        mov r10d, ecx
cmm_LBB45_5:
        sub r10d, 1
        jb cmm_LBB45_8
        mov r11d, r9d
        cmp byte[rdi + r11], -65
        jg cmm_LBB45_13
        shl esi, 6
        inc r9d
        mov dword[rdx], r9d
        movzx r11d, byte[rdi + r11]
        and r11d, 63
        or esi, r11d
        jmp cmm_LBB45_5
cmm_LBB45_8:
        and r8b, -16
        cmp r8b, -32
        jne cmm_LBB45_10
        cmp esi, 2048
        jl cmm_LBB45_13
cmm_LBB45_10:
        cmp ecx, 3
        jne cmm_LBB45_12
        cmp esi, 65536
        jl cmm_LBB45_13
cmm_LBB45_12:
        mov eax, esi
        and eax, -2048
        cmp eax, 55296
        push -1
        pop rcx
        mov eax, esi
        cmove eax, ecx
        cmp esi, 1114112
        cmovge eax, ecx
cmm_LBB45_13:
        pop rbp
        ret
_ZL10cmm_dialogP10opendialogb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        and dword[o_dialog+72], 0
        push 2
        pop r15
        cmp qword[o_dialog+80], 0
        je cmm_LBB46_1
        cmp dword[o_dialog], 2
        ja cmm_LBB46_1
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB46_1
        mov ebx, edi
        call _ZL13cmm_load_proci
        test al, al
        je cmm_LBB46_1
        mov eax, dword[o_dialog]
        mov dword[_ZL8cmm_proc+32], eax
        mov rax, qword[o_dialog+48]
        mov qword[_ZL8cmm_proc+9256], rax
        and qword[_ZL8cmm_proc+9264], 0
        mov rsi, qword[o_dialog+80]
        mov rdx, qword[o_dialog+88]
        lea rdi, [_ZL8cmm_proc+40]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB46_1
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+8]
        cmp dword[_ZL8cmm_proc+36], 2
        je cmm_LBB46_1
        test bl, bl
        je cmm_LBB46_26
        mov rsi, qword[o_dialog+32]
        test rsi, rsi
        je cmm_LBB46_10
        mov rdx, qword[o_dialog+40]
        lea rdi, [_ZL8cmm_proc+4136]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB46_1
cmm_LBB46_10:
        mov rax, qword[o_dialog+96]
        test rax, rax
        je cmm_LBB46_15
        mov rdx, qword[o_dialog+104]
        mov byte[_ZL8cmm_proc+8232], 0
        mov ecx, 1024
        cmp rdx, rcx
        cmovb rcx, rdx
        mov rdx, rcx
        neg rdx
        push -1
        pop rsi
        lea rdi, [_ZL8cmm_proc]
cmm_LBB46_12:
        lea r8, [rdx + rsi]
        cmp r8, -1
        je cmm_LBB46_1
        mov r8b, byte[rax + rsi + 1]
        mov byte[rsi + rdi + 8233], r8b
        inc rsi
        test r8b, r8b
        jne cmm_LBB46_12
        cmp rsi, rcx
        jae cmm_LBB46_1
cmm_LBB46_15:
        mov rax, qword[o_dialog+112]
        cmp dword[_ZL8cmm_proc+32], 0
        sete cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB46_25
        mov ecx, dword[rax]
        test ecx, ecx
        je cmm_LBB46_25
        lea edx, [rcx - 95]
        cmp edx, -90
        jb cmm_LBB46_1
        lea edx, [rcx - 5]
        cmp byte[rax + rdx + 4], 0
        jne cmm_LBB46_1
        mov rsi, rax
        add rsi, 4
        add ecx, -4
        push 1
        pop rdx
cmm_LBB46_20:
        cmp rcx, 2
        jb cmm_LBB46_24
        cmp byte[rax + rcx + 2], 0
        jne cmm_LBB46_23
        dec rcx
        jmp cmm_LBB46_20
cmm_LBB46_23:
        mov edx, ecx
cmm_LBB46_24:
        mov dword[_ZL8cmm_proc+9280], edx
        lea r14, [_ZL8cmm_proc+9280]
        lea rdi, [_ZL8cmm_proc+9284]
        call _ZL6memmovmmj
        mov qword[_ZL8cmm_proc+9264], r14
cmm_LBB46_25:
        mov rax, qword[o_dialog+64]
        mov qword[_ZL8cmm_proc+24], rax
        test rax, rax
        lea rcx, [_ZL17cmm_dialog_redrawv]
        cmove rcx, rax
        mov qword[_ZL8cmm_proc+9272], rcx
        mov byte[_ZL8cmm_proc+9376], 1
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+16]
        mov byte[_ZL8cmm_proc+9376], 0
        cmp eax, 1
        jne cmm_LBB46_32
cmm_LBB46_26:
        mov rdi, qword[o_dialog+80]
        mov rsi, qword[o_dialog+88]
        lea rdx, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB46_1
        mov r14, qword[o_dialog+32]
        mov rsi, qword[o_dialog+40]
        lea rdx, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB46_1
        mov rdi, qword[o_dialog+96]
        mov rsi, qword[o_dialog+104]
        lea rdx, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        mov ecx, eax
        mov eax, r15d
        test cl, cl
        je cmm_LBB46_32
        lea rsi, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[o_dialog+96]
        lea rsi, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[o_dialog+80]
        lea rsi, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        test bl, bl
        je cmm_LBB46_30
        push 1
        pop rax
        mov dword[o_dialog+72], 1
        jmp cmm_LBB46_32
cmm_LBB46_1:
        mov eax, r15d
cmm_LBB46_32:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB46_30:
        mov eax, dword[o_dialog+72]
        jmp cmm_LBB46_32
_ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer:
        mov byte[rdi], 0
        test rsi, rsi
        je cmm_LBB47_1
        push rbp
        mov rbp, rsp
        mov ecx, 4096
        cmp rdx, rcx
        cmovb rcx, rdx
        xor edx, edx
cmm_LBB47_4:
        cmp rcx, rdx
        setne al
        je cmm_LBB47_6
        mov r8b, byte[rsi + rdx]
        mov byte[rdi + rdx], r8b
        inc rdx
        test r8b, r8b
        jne cmm_LBB47_4
cmm_LBB47_6:
        pop rbp
        ret
cmm_LBB47_1:
        mov al, 1
        ret
_ZL17cmm_dialog_redrawv:
        push rbp
        mov rbp, rsp
        call qword[_ZL8cmm_proc+24]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB48_2
        mov rdi, qword[frame]
        call cmm_present_buffer
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB48_2:
        pop rbp
        ret
_ZL15cmm_dialog_fits15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB49_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        mov rdi, rdx
        call _ZL10cmm_lengthPKc
        mov eax, eax
        cmp rbx, rax
        seta al
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB49_1:
        mov al, 1
        ret
_ZL15cmm_dialog_copy15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB50_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call _ZL10cmm_lengthPKc
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZL6memmovmmj
cmm_LBB50_1:
        ret
_ZL15cmm_menu_selecti:
        push rbp
        mov rbp, rsp
        mov dword[_ZL9cmm_popup+7188], edi
        lea rax, [_ZL9cmm_popup]
        movsxd rcx, edi
        imul rcx, rcx, 24
        mov eax, dword[rcx + rax + 4112]
        mov ecx, dword[_ZL9cmm_popup+7192]
        cmp eax, ecx
        jge cmm_LBB51_2
        mov dword[_ZL9cmm_popup+7192], eax
        mov ecx, eax
cmm_LBB51_2:
        lea esi, [rax + 24]
        mov edx, dword[_ZL9cmm_popup+7180]
        add ecx, edx
        add ecx, -4
        cmp esi, ecx
        jle cmm_LBB51_4
        sub eax, edx
        add eax, 28
        mov dword[_ZL9cmm_popup+7192], eax
cmm_LBB51_4:
        mov byte[_ZL9cmm_dirty], 1
        pop rbp
        ret
_ZL15DrawRectangle3Diiiijj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 48], r9d
        mov dword[rbp - 44], r8d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        lea edx, [r15 + 1]
        push 1
        pop rcx
        call _ZL7DrawBariiiij
        lea ebx, [r12 + 1]
        lea ecx, [r14 - 1]
        mov edi, r13d
        mov esi, ebx
        push 1
        pop rdx
        mov r8d, dword[rbp - 44]
        call _ZL7DrawBariiiij
        lea edi, [r15 + r13]
        mov esi, ebx
        push 1
        pop rdx
        mov ecx, r14d
        mov ebx, dword[rbp - 48]
        mov r8d, ebx
        call _ZL7DrawBariiiij
        add r14d, r12d
        mov edi, r13d
        mov esi, r14d
        mov edx, r15d
        push 1
        pop rcx
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
_ZL18cmm_reserve_canvasl:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, qword[frame]
        lea rcx, [4*rdi]
        xor ebx, ebx
        push 10
        pop rdi
        push 50
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB53_2
        mov qword[frame], rax
        push 1
        pop rbx
cmm_LBB53_2:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL11edit_canvasm:
        push rbp
        mov rbp, rsp
        call _ZL10cmm_canvasv
        test byte[field+58], 1
        lea rcx, [_ZZL10cmm_canvasvE6canvas]
        lea rax, [_ZZL11edit_canvasmE7unicode]
        cmove rax, rcx
        pop rbp
        ret
_ZL10cmm_canvasv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB55_10
        lea rdx, [cmm_L_str_66]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB55_12
        mov rbx, rax
        lea rcx, [cmm_L_str_67]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB55_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_68]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB55_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_69]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB55_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_70]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB55_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_71]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB55_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_72]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB55_11
        lea rsi, [cmm_L_str_73]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB55_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB55_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB55_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB55_12:
        call _ZL11ExitProcessv
_ZL13WriteTextUTF8iiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 68], ecx
        mov dword[rbp - 52], edx
        mov dword[rbp - 64], esi
        mov dword[rbp - 60], edi
        mov qword[rbp - 80], r8
        test r8, r8
        je cmm_LBB56_55
        mov r10d, dword[rbp - 52]
        mov eax, r10d
        and eax, 16
        and r10d, 15
        inc r10d
        mov ecx, eax
        shr ecx, 3
        add ecx, 6
        mov dword[rbp - 84], ecx
        xor ecx, ecx
        test eax, eax
        sete cl
        push 9
        pop rax
        push 16
        pop rdx
        cmove edx, eax
        mov dword[rbp - 92], edx
        inc ecx
        mov dword[rbp - 96], ecx
        mov dword[rbp - 48], r10d
cmm_LBB56_2:
        mov r14d, dword[rbp - 60]
        mov rax, qword[rbp - 80]
        movzx esi, byte[rax]
        test esi, esi
        je cmm_LBB56_55
        mov eax, dword[frame_w]
        cmp r14d, eax
        jge cmm_LBB56_55
        test sil, sil
        js cmm_LBB56_6
        mov edx, esi
        push 1
        pop rcx
cmm_LBB56_17:
        mov edi, ecx
        mov r12d, edx
        jmp cmm_LBB56_18
cmm_LBB56_6:
        lea ecx, [rsi + 11]
        push 63
        pop rdx
        mov r12d, edx
        push 1
        pop rdi
        cmp cl, -51
        jb cmm_LBB56_18
        cmp sil, -16
        push 4
        pop rcx
        sbb ecx, 0
        cmp sil, -32
        push 2
        pop rdx
        cmovb ecx, edx
        push 127
        pop rdx
        shr edx, cl
        and edx, esi
cmm_LBB56_8:
        cmp rdi, rcx
        jae cmm_LBB56_12
        mov r8, qword[rbp - 80]
        movzx r8d, byte[r8 + rdi]
        mov r9d, r8d
        and r9d, -64
        cmp r9d, 128
        jne cmm_LBB56_10
        shl edx, 6
        and r8d, 63
        or edx, r8d
        inc rdi
        jmp cmm_LBB56_8
cmm_LBB56_12:
        and sil, -16
        cmp sil, -32
        jne cmm_LBB56_14
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp edx, 2048
        jb cmm_LBB56_18
cmm_LBB56_14:
        cmp ecx, 4
        jne cmm_LBB56_16
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp edx, 65536
        jb cmm_LBB56_18
cmm_LBB56_16:
        mov esi, edx
        and esi, -2048
        cmp esi, 55296
        sete sil
        cmp edx, 1114112
        setae dil
        or dil, sil
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        je cmm_LBB56_17
        jmp cmm_LBB56_18
cmm_LBB56_10:
        push 63
        pop rcx
        mov r12d, ecx
        push 1
        pop rdi
cmm_LBB56_18:
        lea r8d, [r12 - 12288]
        cmp r8d, 28672
        setb cl
        mov r9d, dword[rbp - 84]
        shl r9d, cl
        mov ecx, r9d
        imul ecx, r10d
        add ecx, r14d
        mov dword[rbp - 60], ecx
        cmp ecx, eax
        jg cmm_LBB56_55
        add qword[rbp - 80], rdi
        cmp r8d, 28671
        mov dword[rbp - 56], r8d
        ja cmm_LBB56_31
        cmp byte[_ZZL14cmm_wide_glyphjE5tried], 1
        jne cmm_LBB56_24
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        jmp cmm_LBB56_22
cmm_LBB56_31:
        cmp r12d, 128
        jb cmm_LBB56_30
        mov edi, r12d
        mov ebx, r9d
        call compact_unicode_glyph
        mov r9d, ebx
        mov r8d, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
        mov r11, rax
        jmp cmm_LBB56_33
cmm_LBB56_24:
        mov byte[_ZZL14cmm_wide_glyphjE5tried], 1
        mov edi, 917504
        mov ebx, r9d
        call _ZL16cmm_try_allocatem
        mov qword[_ZZL14cmm_wide_glyphjE5tiles], rax
        test rax, rax
        je cmm_LBB56_30
        mov edx, 917504
        lea rdi, [cmm_L_str_74]
        mov rsi, rax
        call load_bounded
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        cmp rax, 917504
        jne cmm_LBB56_27
        mov r10d, dword[rbp - 48]
        mov r8d, dword[rbp - 56]
        mov r9d, ebx
cmm_LBB56_22:
        test rcx, rcx
        je cmm_LBB56_30
        mov eax, r12d
        shl eax, 5
        lea r11, [rcx + rax]
        add r11, -393216
cmm_LBB56_33:
        test r11, r11
        je cmm_LBB56_30
        xor ebx, ebx
        mov dword[rbp - 88], r14d
        mov qword[rbp - 112], r11
cmm_LBB56_35:
        cmp ebx, dword[rbp - 92]
        je cmm_LBB56_2
        test byte[rbp - 52], 16
        jne cmm_LBB56_56
        cmp r8d, 28672
        jae cmm_LBB56_39
        mov esi, ebx
        shl esi, 4
        mov eax, esi
        xor edx, edx
        push 9
        pop rdi
        div edi
        mov ecx, eax
        add esi, 16
        mov eax, esi
        xor edx, edx
        div edi
        jmp cmm_LBB56_40
cmm_LBB56_56:
        lea eax, [rbx + 1]
        mov ecx, ebx
        jmp cmm_LBB56_40
cmm_LBB56_39:
        imul esi, ebx, 14
        mov eax, esi
        xor edx, edx
        push 9
        pop rdi
        div edi
        mov ecx, eax
        inc ecx
        add esi, 14
        mov eax, esi
        xor edx, edx
        div edi
        inc eax
cmm_LBB56_40:
        mov ecx, ecx
        cdqe
        xor r13d, r13d
cmm_LBB56_41:
        cmp rcx, rax
        jae cmm_LBB56_42
        cmp r8d, 28671
        ja cmm_LBB56_47
        movzx edx, word[r11 + 2*rcx]
        rol dx, 8
        movzx edx, dx
        jmp cmm_LBB56_48
cmm_LBB56_47:
        movzx edx, byte[r11 + rcx]
cmm_LBB56_48:
        or r13d, edx
        inc rcx
        jmp cmm_LBB56_41
cmm_LBB56_42:
        mov qword[rbp - 120], rbx
        mov eax, ebx
        imul eax, r10d
        add eax, dword[rbp - 64]
        mov dword[rbp - 100], eax
        xor ebx, ebx
        push 16
        pop rax
        mov r15d, eax
cmm_LBB56_43:
        cmp r9d, ebx
        je cmm_LBB56_44
        cmp r8d, 28671
        ja cmm_LBB56_51
        lea eax, [r15 - 16]
        xor edx, edx
        div r9d
        mov esi, 65535
        mov ecx, eax
        shr esi, cl
        mov eax, r15d
        xor edx, edx
        div r9d
        mov edx, 65535
        mov ecx, eax
        shr edx, cl
        xor edx, esi
        jmp cmm_LBB56_52
cmm_LBB56_51:
        mov edx, dword[rbp - 96]
        mov ecx, ebx
        shl edx, cl
cmm_LBB56_52:
        test edx, r13d
        je cmm_LBB56_54
        mov edi, r14d
        mov esi, dword[rbp - 100]
        mov edx, r10d
        mov ecx, r10d
        mov r8d, dword[rbp - 68]
        mov r12d, r9d
        call _ZL7DrawBariiiij
        mov r9d, r12d
        mov r8d, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
cmm_LBB56_54:
        inc ebx
        add r15d, 16
        add r14d, r10d
        jmp cmm_LBB56_43
cmm_LBB56_44:
        mov rbx, qword[rbp - 120]
        inc ebx
        mov r14d, dword[rbp - 88]
        mov r11, qword[rbp - 112]
        jmp cmm_LBB56_35
cmm_LBB56_27:
        test rcx, rcx
        je cmm_LBB56_29
        mov eax, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdx, qword[rsi + 8*rax]
        mov qword[rcx], rdx
        mov qword[rsi + 8*rax], rcx
cmm_LBB56_29:
        and qword[_ZZL14cmm_wide_glyphjE5tiles], 0
cmm_LBB56_30:
        cmp r12d, 128
        push 63
        pop rax
        cmovae r12d, eax
        mov byte[rbp - 42], r12b
        mov byte[rbp - 41], 0
        mov edi, r14d
        mov esi, dword[rbp - 64]
        mov edx, dword[rbp - 52]
        mov ecx, dword[rbp - 68]
        lea r8, [rbp - 42]
        call _ZL9WriteTextiiijPKc
        mov r10d, dword[rbp - 48]
        jmp cmm_LBB56_2
cmm_LBB56_55:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB57_2
        mov qword[rbx], rax
cmm_LBB57_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL13scroll_canvasv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call _ZL10cmm_canvasv
        cmp qword[_ZL10cmm_scroll], 0
        jne cmm_LBB58_5
        mov rbx, qword[_ZL7cmm_box]
        lea rsi, [cmm_L_str_75]
        lea rdx, [_ZL10cmm_scroll]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB58_6
        lea rsi, [cmm_L_str_76]
        lea rdx, [_ZL10cmm_scroll+8]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB58_6
        lea rsi, [cmm_L_str_77]
        lea rdx, [_ZL10cmm_scroll+16]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEiijEEblPKcRT_
        test al, al
        je cmm_LBB58_6
        lea rsi, [cmm_L_str_78]
        lea rdx, [_ZL10cmm_scroll+24]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEiijEEblPKcRT_
        test al, al
        je cmm_LBB58_6
cmm_LBB58_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB58_6:
        call _ZL11ExitProcessv
_ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEEEblPKcRT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB59_2
        mov qword[rbx], rax
cmm_LBB59_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEiijEEblPKcRT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB60_2
        mov qword[rbx], rax
cmm_LBB60_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL6GetKeyv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call cmm_box_event
        mov rbx, rax
        shr rax, 40
        mov ecx, eax
        shr ecx, 8
        and ecx, 63
        mov edx, eax
        and edx, 112
        mov esi, eax
        shr esi, 5
        and esi, 1536
        mov edi, eax
        and edi, 3
        or edi, esi
        lea edx, [rdi + 4*rdx]
        or edx, ecx
        mov ecx, eax
        and ecx, 3076
        mov esi, edx
        or esi, 4
        cmp ecx, 4
        cmovne esi, edx
        mov ecx, esi
        or ecx, 16
        test sil, 48
        cmovne ecx, esi
        test al, 8
        cmove ecx, esi
        mov qword[_ZL7cmm_key], rbx
        mov dword[_ZL12key_modifier], ecx
        mov r14, rbx
        shr r14, 32
        mov edi, 255
        and r14d, edi
        mov dword[_ZL12key_scancode], r14d
        and edi, ebx
        mov esi, r14d
        call _ZL17cmm_key_characterhh
        shr rbx, 56
        movzx eax, al
        shl eax, 8
        cmp r14d, 28
        mov ecx, 3328
        cmovne ecx, eax
        test bl, 1
        cmove ecx, eax
        cmp r14d, 53
        mov eax, 12032
        cmovne eax, ecx
        test bl, 1
        cmove eax, ecx
        shl r14d, 16
        or r14d, eax
        mov dword[_ZL11key_editbox], r14d
        pop rbx
        pop r14
        pop rbp
        ret
_ZL17cmm_key_characterhh:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je cmm_LBB62_1
cmm_LBB62_22:
        pop rbp
        ret
cmm_LBB62_1:
        cmp sil, 71
        je cmm_LBB62_15
        movzx eax, sil
        cmp eax, 72
        je cmm_LBB62_13
        cmp eax, 73
        je cmm_LBB62_17
        cmp eax, 75
        je cmm_LBB62_5
        cmp eax, 83
        je cmm_LBB62_19
        cmp eax, 79
        je cmm_LBB62_16
        cmp eax, 80
        je cmm_LBB62_14
        cmp eax, 81
        je cmm_LBB62_18
        cmp eax, 82
        je cmm_LBB62_20
        cmp eax, 77
        jne cmm_LBB62_21
        mov al, -77
        jmp cmm_LBB62_22
cmm_LBB62_14:
        mov al, -79
        jmp cmm_LBB62_22
cmm_LBB62_13:
        mov al, -78
        jmp cmm_LBB62_22
cmm_LBB62_20:
        mov al, -71
        jmp cmm_LBB62_22
cmm_LBB62_18:
        mov al, -73
        jmp cmm_LBB62_22
cmm_LBB62_5:
        mov al, -80
        jmp cmm_LBB62_22
cmm_LBB62_21:
        xor eax, eax
        jmp cmm_LBB62_22
cmm_LBB62_16:
        mov al, -75
        jmp cmm_LBB62_22
cmm_LBB62_19:
        mov al, -74
        jmp cmm_LBB62_22
cmm_LBB62_15:
        mov al, -76
        jmp cmm_LBB62_22
cmm_LBB62_17:
        mov al, -72
        jmp cmm_LBB62_22
_ZL14cmm_menu_eventl:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rdi
        bt r15d, 25
        jb cmm_LBB63_1
        mov ebx, dword[_ZL9cmm_popup+7184]
        test r15d, 67108870
        je cmm_LBB63_23
        call _ZL13cmm_mouse_getv
        mov r14d, dword[_ZL5mouse.2]
        test r14w, 1792
        sete al
        bt r15d, 26
        setae cl
        test cl, al
        jne cmm_LBB63_41
        mov ecx, dword[_ZL5mouse.0]
        sub ecx, dword[_ZL9cmm_popup+7168]
        mov eax, dword[_ZL5mouse.1]
        sub eax, dword[_ZL9cmm_popup+7172]
        test r14w, 1792
        je cmm_LBB63_6
        mov edx, r14d
        shr edx, 8
        cmp ecx, 2
        setge sil
        test dl, sil
        je cmm_LBB63_40
        jmp cmm_LBB63_7
cmm_LBB63_1:
        and dword[_ZL9cmm_popup+7196], 0
cmm_LBB63_40:
        and dword[_ZL9cmm_popup+7184], 0
cmm_LBB63_41:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB63_23:
        mov r14d, dword[_ZL9cmm_popup+7188]
        test r15b, 8
        jne cmm_LBB63_24
        call _ZL6GetKeyv
        mov eax, dword[_ZL12key_scancode]
        cmp al, 1
        je cmm_LBB63_40
        cmp eax, 80
        je cmm_LBB63_37
        cmp eax, 71
        je cmm_LBB63_32
        cmp eax, 72
        je cmm_LBB63_35
        cmp eax, 79
        je cmm_LBB63_34
        cmp eax, 28
        jne cmm_LBB63_41
        inc r14d
        mov dword[_ZL9cmm_popup+7196], r14d
        jmp cmm_LBB63_40
cmm_LBB63_24:
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        add r14d, ebx
        cdq
        idiv ebx
        add r14d, edx
cmm_LBB63_38:
        mov eax, r14d
cmm_LBB63_36:
        cdq
        idiv ebx
        mov edi, edx
cmm_LBB63_33:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZL15cmm_menu_selecti
cmm_LBB63_6:
        cmp ecx, 2
        jl cmm_LBB63_41
cmm_LBB63_7:
        mov edx, dword[_ZL9cmm_popup+7176]
        add edx, -2
        cmp ecx, edx
        setl cl
        cmp eax, 2
        setge dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB63_39
        mov ecx, dword[_ZL9cmm_popup+7180]
        lea edx, [rcx - 2]
        cmp eax, edx
        jge cmm_LBB63_39
        add eax, -2
        mov edx, dword[_ZL9cmm_popup+7192]
        add ecx, -4
        xor edi, edi
        test ebx, ebx
        cmovle ebx, edi
        lea rsi, [_ZL9cmm_popup+4112]
cmm_LBB63_10:
        cmp rbx, rdi
        je cmm_LBB63_11
        mov r8d, dword[rsi]
        sub r8d, edx
        js cmm_LBB63_22
        lea r9d, [r8 + 24]
        cmp r9d, ecx
        jg cmm_LBB63_22
        cmp eax, r8d
        jl cmm_LBB63_22
        cmp eax, r9d
        jl cmm_LBB63_16
cmm_LBB63_22:
        inc rdi
        add rsi, 24
        jmp cmm_LBB63_10
cmm_LBB63_39:
        test r14w, 1792
        jne cmm_LBB63_40
        jmp cmm_LBB63_41
cmm_LBB63_32:
        xor edi, edi
        jmp cmm_LBB63_33
cmm_LBB63_34:
        dec ebx
        mov edi, ebx
        jmp cmm_LBB63_33
cmm_LBB63_35:
        lea eax, [rbx + r14]
        dec eax
        jmp cmm_LBB63_36
cmm_LBB63_37:
        inc r14d
        jmp cmm_LBB63_38
cmm_LBB63_16:
        test r14w, 1792
        je cmm_LBB63_17
        inc edi
        mov dword[_ZL9cmm_popup+7196], edi
cmm_LBB63_11:
        xor eax, eax
cmm_LBB63_18:
        test r14w, 1792
        je cmm_LBB63_41
        test al, al
        jne cmm_LBB63_41
        cmp dword[_ZL9cmm_popup+7196], 0
        jne cmm_LBB63_40
        jmp cmm_LBB63_41
cmm_LBB63_17:
        call _ZL15cmm_menu_selecti
        mov al, 1
        jmp cmm_LBB63_18
cmm_L_str:
        db 47,83,69,84,84,73,78,71,83,47,65,80,80,46,73,78,73,0
cmm_L_str_1:
        db 81,117,97,114,107,0
cmm_L_str_2:
        db 70,111,110,116,83,105,122,101,0
cmm_L_str_3:
        db 69,110,99,111,100,105,110,103,0
cmm_L_str_4:
        db 67,111,108,111,114,83,99,104,101,109,101,0
cmm_L_str_5:
        db 87,105,110,88,0
cmm_L_str_6:
        db 87,105,110,89,0
cmm_L_str_7:
        db 87,105,110,87,0
cmm_L_str_8:
        db 87,105,110,72,0
cmm_L_str_9:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,0
cmm_L_str_10:
        db 73,80,67,32,102,97,105,108,101,100,0
cmm_L_str_11:
        db 67,97,110,110,111,116,32,111,112,101,110,32,102,105,108,101,0
cmm_L_str_12:
        db 70,105,108,101,32,101,120,99,101,101,100,115,32,50,32,77,105,66,0
cmm_L_str_13:
        db 82,101,97,100,32,102,97,105,108,101,100,32,111,114,32,100,101,99,111,100,101,100,32,116,101,120,116,32,101,120,99,101,101,100,115,32,50,32,77,105,66,0
cmm_L_str_14:
        db 78,111,116,32,97,32,116,101,120,116,32,102,105,108,101,0
cmm_L_str_15:
        db 78,111,32,109,97,116,99,104,101,115,0
cmm_L_str_16:
        db 78,111,32,115,101,108,101,99,116,105,111,110,0
cmm_L_str_17:
        db 67,111,112,121,32,102,97,105,108,101,100,0
cmm_L_str_18:
        db 67,111,112,105,101,100,0
cmm_L_str_19:
        db 45,112,32,0
cmm_L_str_20:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,0
cmm_L_str_21:
        db 47,80,82,79,71,82,65,77,83,47,69,79,76,73,84,69,46,66,73,78,0
cmm_L_str_22:
        db 67,97,110,110,111,116,32,111,112,101,110,32,112,114,111,112,101,114,116,105,101,115,0
cmm_L_str_23:
        db 69,110,116,101,114,32,112,97,116,104,32,109,97,110,117,97,108,108,121,0
cmm_L_str_24:
        db 1 dup 0
cmm_L_str_25:
        db 85,84,70,45,56,10,75,79,73,56,45,82,85,10,67,80,49,50,53,49,10,67,80,49,50,53,50,10,73,83,79,56,56,53,57,45,53,10,67,80,56,54,54,10,65,85,84,79,0
cmm_L_str_26:
        db 79,112,101,110,32,97,32,102,105,108,101,32,102,105,114,115,116,0
cmm_L_str_27:
        db 84,105,110,121,112,97,100,10,67,111,100,101,69,100,105,116,10,87,101,98,86,105,101,119,10,70,66,50,82,101,97,100,10,72,101,120,86,105,101,119,10,79,116,104,101,114,10,84,95,69,100,105,116,0
cmm_L_str_28:
        db 80,97,116,104,32,99,111,112,105,101,100,0
cmm_L_str_29:
        db 47,83,89,83,47,64,79,80,69,78,0
cmm_L_str_30:
        db 67,97,110,110,111,116,32,108,97,117,110,99,104,0
cmm_L_str_31:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
cmm_L_str_32:
        db 47,80,82,79,71,82,65,77,83,47,84,95,69,68,73,84,46,66,73,78,0
cmm_L_str_33:
        db 47,80,82,79,71,82,65,77,83,47,67,69,68,73,84,46,66,73,78,0
cmm_L_str_34:
        db 47,80,82,79,71,82,65,77,83,47,87,69,66,86,73,69,87,46,66,73,78,0
cmm_L_str_35:
        db 47,80,82,79,71,82,65,77,83,47,70,66,50,82,69,65,68,46,66,73,78,0
cmm_L_str_36:
        db 47,80,82,79,71,82,65,77,83,47,72,69,69,68,46,66,73,78,0
cmm_L_str_37:
        db 35,68,79,67,80,65,67,75,32,45,32,81,117,97,114,107,0
cmm_L_str_38:
        db 79,112,101,110,0
cmm_L_str_39:
        db 73,110,102,111,0
cmm_L_str_40:
        db 45,0
cmm_L_str_41:
        db 43,0
cmm_L_str_42:
        db 70,105,110,100,0
cmm_L_str_43:
        db 67,111,115,109,111,115,0
cmm_L_str_44:
        db 68,97,105,114,121,0
        align 16
_ZL8charsets:
        db 85,84,70,45,56,0,32,32,32,32,75,79,73,56,45,82,0,32,32,32,67,80,49,50,53,49,0,32,32,32,67,80,49,50,53,50,0,32,32,32,73,83,79,56,56,53,57,45,53,0,67,80,56,54,54,0,32,32,32,32,65,85,84,79,0
cmm_L_str_45:
        db 82,101,111,112,101,110,0
cmm_L_str_46:
        db 67,111,112,121,0
cmm_L_str_47:
        db 70,111,108,100,101,114,0
cmm_L_str_48:
        db 80,97,116,104,0
cmm_L_str_49:
        db 78,101,120,116,0
cmm_L_str_50:
        db 80,114,101,118,0
cmm_L_str_51:
        db 88,0
cmm_L_str_52:
        db 66,121,116,101,115,0
cmm_L_str_53:
        db 76,105,110,101,0
cmm_L_str_54:
        db 77,97,116,99,104,101,115,0
cmm_L_str_55:
        db 47,76,73,66,47,76,73,66,73,78,73,46,75,54,52,0
cmm_L_str_56:
        db 108,105,98,95,105,110,105,116,0
cmm_L_str_57:
        db 105,110,105,95,103,101,116,95,115,116,114,0
cmm_L_str_58:
        db 105,110,105,95,103,101,116,95,105,110,116,0
cmm_L_str_59:
        db 105,110,105,95,115,101,116,95,115,116,114,0
cmm_L_str_60:
        db 105,110,105,95,115,101,116,95,105,110,116,0
cmm_L_str_61:
        db 105,110,105,95,103,101,116,95,99,111,108,111,114,0
cmm_L_str_62:
        db 105,110,105,95,101,110,117,109,95,107,101,121,115,0
cmm_L_str_63:
        db 105,110,105,95,101,110,117,109,95,115,101,99,116,105,111,110,115,0
        align 16
_ZZL13ChangeCharsetiimE5pages:
        db 196,179,218,191,192,217,195,180,194,193,197,223,220,219,221,222,176,177,178,63,254,249,251,63,63,63,255,63,248,63,250,63,205,186,213,241,214,201,184,183,187,212,211,200,190,189,188,198,199,204,181,240,182,185,209,210,203,207,208,202,216,215,206,63,238,160,161,230,164,165,228,163,229,168,169,170,171,172,173,174,175,239,224,225,226,227,166,162,236,235,167,232,237,233,231,234,158,128,129,150,132,133,148,131,149,136,137,138,139,140,141,142,143,159,144,145,146,147,134,130,156,155,135,152,157,153,151,154
        db 63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,255,246,247,63,253,63,63,63,240,63,242,63,63,63,63,244,248,63,63,63,63,63,63,250,241,252,243,63,63,63,63,245,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239
        db 63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,255,63,63,63,253,63,63,63,63,63,63,63,63,63,63,63,248,63,63,63,63,63,63,250,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63
        db 63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,255,240,63,63,242,63,63,244,63,63,63,63,63,63,246,63,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239,252,241,63,63,243,63,63,245,63,63,63,63,63,63,247,63
        align 16
_ZZL13ChangeCharsetiimE3oem:
        dw 1040
        dw 1041
        dw 1042
        dw 1043
        dw 1044
        dw 1045
        dw 1046
        dw 1047
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1060
        dw 1061
        dw 1062
        dw 1063
        dw 1064
        dw 1065
        dw 1066
        dw 1067
        dw 1068
        dw 1069
        dw 1070
        dw 1071
        dw 1072
        dw 1073
        dw 1074
        dw 1075
        dw 1076
        dw 1077
        dw 1078
        dw 1079
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 9617
        dw 9618
        dw 9619
        dw 9474
        dw 9508
        dw 9569
        dw 9570
        dw 9558
        dw 9557
        dw 9571
        dw 9553
        dw 9559
        dw 9565
        dw 9564
        dw 9563
        dw 9488
        dw 9492
        dw 9524
        dw 9516
        dw 9500
        dw 9472
        dw 9532
        dw 9566
        dw 9567
        dw 9562
        dw 9556
        dw 9577
        dw 9574
        dw 9568
        dw 9552
        dw 9580
        dw 9575
        dw 9576
        dw 9572
        dw 9573
        dw 9561
        dw 9560
        dw 9554
        dw 9555
        dw 9579
        dw 9578
        dw 9496
        dw 9484
        dw 9608
        dw 9604
        dw 9612
        dw 9616
        dw 9600
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1092
        dw 1093
        dw 1094
        dw 1095
        dw 1096
        dw 1097
        dw 1098
        dw 1099
        dw 1100
        dw 1101
        dw 1102
        dw 1103
        dw 1025
        dw 1105
        dw 1028
        dw 1108
        dw 1031
        dw 1111
        dw 1038
        dw 1118
        dw 176
        dw 8729
        dw 183
        dw 8730
        dw 8470
        dw 164
        dw 9632
        dw 160
cmm_L_str_64:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
cmm_L_str_65:
        db 47,83,89,83,47,68,69,86,69,76,79,80,47,77,69,78,85,0
        align 8
_ZZL11edit_canvasmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_66:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_67:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_68:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_69:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_70:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_71:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_72:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_73:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_74:
        db 47,70,79,78,84,83,47,67,74,75,49,54,46,82,65,87,0
cmm_L_str_75:
        db 115,99,114,111,108,108,98,97,114,95,118,95,100,114,97,119,0
cmm_L_str_76:
        db 115,99,114,111,108,108,98,97,114,95,104,95,100,114,97,119,0
cmm_L_str_77:
        db 115,99,114,111,108,108,98,97,114,95,118,95,109,111,117,115,101,0
cmm_L_str_78:
        db 115,99,114,111,108,108,98,97,114,95,104,95,109,111,117,115,101,0
cmm_L_str_79:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
cmm_L_str_80:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
cmm_L_str_81:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
align 16
cmm_initial:
        default_dir = cmm_rw + ($ - cmm_initial)
        db 47,115,121,115,0
        align 16
        _ZL23communication_area_name = cmm_rw + ($ - cmm_initial)
        db 70,70,70,70,70,70,70,70,95,111,112,101,110,95,100,105,97,108,111,103,0
        align 16
        _ZL16open_dialog_path = cmm_rw + ($ - cmm_initial)
        db 47,115,121,115,47,70,105,108,101,32,77,97,110,97,103,101,114,115,47,79,80,69,78,68,73,65,76,0
        align 8
        o_dialog = cmm_rw + ($ - cmm_initial)
        dd 0
        db 4 dup 0
        dq pr_inf
        dq _ZL23communication_area_name
        dq 0
        dq opendir_path
        dq 3072
        dq default_dir
        dq _ZL16open_dialog_path
        dq _Z11draw_windowv
        dd 0
        db 4 dup 0
        dq openfile_path
        dq 4096
        dq filename_area
        dq 1024
        dq filter2
        dw 420
        dw 200
        dw 320
        dw 120
        align 4
        scroll = cmm_rw + ($ - cmm_initial)
        dw 15
        dw 200
        dw 398
        dw 44
        dd 0
        dd 2
        dd 115
        dd 15
        dd 0
        dd 15658734
        dd 12303291
        dd 15658734
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 1
        dd 1
        align 16
        intro = cmm_rw + ($ - cmm_initial)
        db 32,81,117,97,114,107,32,105,115,32,97,32,115,105,109,112,108,101,32,116,101,120,116,32,118,105,101,119,101,114,46,10,84,114,121,32,116,111,32,111,112,101,110,32,115,111,109,101,32,116,101,120,116,32,102,105,108,101,46,10,10,72,111,116,107,101,121,115,58,10,67,116,114,108,43,79,32,45,32,111,112,101,110,32,102,105,108,101,10,67,116,114,108,43,73,32,45,32,115,104,111,119,32,102,105,108,101,32,112,114,111,112,101,114,116,105,101,115,10,67,116,114,108,43,80,108,117,115,32,45,32,98,105,103,103,101,114,32,102,111,110,116,10,67,116,114,108,43,68,111,119,110,32,45,32,115,109,97,108,108,101,114,32,102,111,110,116,10,67,116,114,108,43,84,97,98,32,45,32,115,101,108,101,99,116,32,99,104,97,114,115,101,116,10,67,116,114,108,43,69,32,45,32,114,101,111,112,101,110,32,99,117,114,114,101,110,116,32,102,105,108,101,32,105,110,32,97,110,111,116,104,101,114,32,97,112,112,10,67,116,114,108,43,70,32,45,32,111,112,101,110,32,115,101,97,114,99,104,10,70,51,32,45,32,115,101,97,114,99,104,32,110,101,120,116,0
        align 16
        color_scheme_names = cmm_rw + ($ - cmm_initial)
        db 68,97,105,114,121,10,67,111,115,109,111,115,32,32,32,0
        align 16
        rmb_menu = cmm_rw + ($ - cmm_initial)
        db 67,111,112,121,124,67,116,114,108,43,67,10,45,10,82,101,118,101,97,108,32,105,110,32,102,111,108,100,101,114,10,67,111,112,121,32,102,105,108,101,32,112,97,116,104,0
        align 16
        color_schemes = cmm_rw + ($ - cmm_initial)
        dd 16576730
        dd 1512705
        dd 11709600
        dd 14207655
        dd 16711680
        dd 16696634
        dd 2631971
        dd 14211282
        dd 5592401
        dd 5920586
        dd 16777215
        dd 10321408
        align 8
        ini = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str
        dq cmm_L_str_1
        align 8
        field = cmm_rw + ($ - cmm_initial)
        dd 390
        dd 75
        dd 43
        dd 16777215
        dd 9744078
        dd 16777215
        dd 7829367
        dd 0
        dd 4095
        db 4 dup 0
        dq input
        dq 0
        dd 0
        dd 0
        dd 0
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
filter2:
        rb 96
        align 4
pr_inf:
        rb 20
        align 16
opendir_path:
        rb 3072
        align 16
openfile_path:
        rb 4096
        align 16
filename_area:
        rb 1024
        align 4
Form:
        rb 20
        align 4
font_size:
        dd 0
        align 4
user_encoding:
        dd 0
        align 4
real_encoding:
        dd 0
        align 4
curcol_scheme:
        dd 0
        align 16
path:
        rb 4096
        align 16
input:
        rb 4096
        align 16
query:
        rb 64
        align 8
source:
        dq 0
        align 4
source_size:
        dd 0
        align 8
textbuf:
        rb 16
        align 8
lines:
        rb 16
        align 8
found:
        rb 16
        align 4
first:
        dd 0
        align 4
visible:
        dd 0
        align 4
cols:
        dd 0
        align 4
cw:
        dd 0
        align 4
ch:
        dd 0
        align 4
style:
        dd 0
        align 4
bar:
        dd 0
        align 4
match_index:
        dd 0
        align 4
dragging:
        dd 0
        align 4
caret:
        dd 0
        align 4
anchor:
        dd 0
        align 8
status:
        dq 0
details:
        db 0
        align 4
menu_id:
        dd 0
from_docpack:
        db 0
        align 8
_ZL2io:
        rb 56
        align 4
_ZL2sc:
        rb 40
        align 4
_ZL12key_scancode:
        rb 4
        align 4
_ZL12key_modifier:
        rb 4
        align 4
_ZL11key_editbox:
        rb 4
        align 8
_ZL5mouse.0:
        rb 4
        align 4
_ZL5mouse.1:
        rb 4
        align 8
_ZL5mouse.2:
        rb 4
        align 4
_ZL5mouse.3:
        rb 4
        align 8
_ZL5mouse.4:
        rb 4
        align 4
_ZL5mouse.7:
        rb 4
        align 8
_ZL5mouse.8:
        rb 4
        align 8
_ZL5mouse.10:
        rb 1
        align 8
_ZL5mouse.12:
        rb 1
        align 8
_ZL5mouse.14:
        rb 4
        align 4
_ZL5mouse.15:
        rb 4
        align 8
_ZL5mouse.16:
        rb 4
        align 4
_ZL5mouse.17:
        rb 4
        align 8
_ZL5mouse.18:
        rb 8
        align 8
_ZL5mouse.19:
        rb 4
        align 8
_ZL7cmm_ini:
        rb 80
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 16
_ZL8cmm_bins:
        rb 184
        align 8
_ZL8cmm_proc:
        rb 9384
        align 4
_ZL9cmm_dirty:
        rb 1
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
        align 16
_ZZL16cmm_launch_lmenuiiiiPKcE4args:
        rb 4096
        align 8
_ZL15menu_process_id:
        rb 8
        align 8
_ZL9cmm_popup:
        rb 7200
        align 4
_ZL9cmm_count:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 4
_ZL12cmm_min_size:
        rb 1
        align 8
_ZL7cmm_box:
        rb 64
        align 8
_ZZL14cmm_wide_glyphjE5tiles:
        rb 8
        align 1
_ZZL14cmm_wide_glyphjE5tried:
        rb 1
        align 8
_ZL10cmm_scroll:
        rb 32
        align 1
_ZZL4itoaiE3buf:
        rb 12
        align 8
_ZL7cmm_key:
        rb 8
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 8
_ZL12cmm_retry_at:
        rb 8
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
