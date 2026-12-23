; Generated native x86-64 assembly.
SDL_GetError:
        push rbp
        mov rbp, rsp
        mov rcx, qword[video+2336]
        test rcx, rcx
        lea rax, [sdl_L_str]
        cmovne rax, rcx
        pop rbp
        ret
SDL_GetTicks:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        mov esi, 164
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        imul eax, edx, 10
        sub eax, dword[video+2184]
        pop rbp
        ret
SDL_Delay:
        push rbp
        mov rbp, rsp
        mov eax, edi
        add rax, 9
        push 10
        pop rdi
        xor edx, edx
        div rdi
        push 4
        pop rsi
        mov rdx, rax
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp sdl_sys
SDL_WM_SetCaption:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        test rdi, rdi
        je sdl_LBB3_5
        lea rax, [video]
sdl_LBB3_2:
        cmp rcx, 127
        je sdl_LBB3_5
        mov dl, byte[rdi + rcx]
        test dl, dl
        je sdl_LBB3_5
        mov byte[rcx + rax + 2204], dl
        inc rcx
        jmp sdl_LBB3_2
sdl_LBB3_5:
        lea rdx, [video+2204]
        lea rax, [video]
        mov byte[rcx + rax + 2204], 0
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp sdl_sys
SDL_Init:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test edi, -33
        je sdl_LBB4_2
        lea rax, [sdl_L_str_1]
        mov qword[video+2336], rax
        push -1
        pop rbx
        jmp sdl_LBB4_5
sdl_LBB4_2:
        cmp dword[video+2180], 0
        jne sdl_LBB4_4
        push 13
        pop rdi
        mov esi, 164
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        imul eax, edx, 10
        mov dword[video+2184], eax
sdl_LBB4_4:
        mov dword[video+2180], 1
        and qword[video+2336], 0
        xor ebx, ebx
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
sdl_LBB4_5:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
SDL_Quit:
        push rbp
        mov rbp, rsp
        call release_video
        and dword[video+2180], 0
        push 13
        pop rdi
        push 72
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp sdl_sys
release_video:
        push rbp
        mov rbp, rsp
        cmp dword[video+2176], 0
        je sdl_LBB6_2
        push 13
        pop rdi
        push 28
        pop rsi
        push 3
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
sdl_LBB6_2:
        and dword[video+2176], 0
        mov rdx, qword[video+32]
        test rdx, rdx
        je sdl_LBB6_4
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
sdl_LBB6_4:
        and qword[video+32], 0
        and qword[input+16], 0
        xorps xmm0, xmm0
        movaps dqword[input], xmm0
        push 24
        pop rax
        lea rcx, [input]
sdl_LBB6_5:
        cmp rax, 347
        je sdl_LBB6_7
        mov byte[rax + rcx], 0
        inc rax
        jmp sdl_LBB6_5
sdl_LBB6_7:
        pop rbp
        ret
SDL_GetVideoSurface:
        push rbp
        mov rbp, rsp
        lea rax, [video]
        mov rcx, qword[video+32]
        test rcx, rcx
        cmove rax, rcx
        pop rbp
        ret
SDL_MapRGB:
        mov rdi, qword[rdi]
        test rdi, rdi
        je sdl_LBB8_9
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        mov r8d, dword[rdi]
        movzx esi, sil
        movzx edx, dl
        movzx ecx, cl
        xor r9d, r9d
        test r8d, r8d
        cmovle r8d, r9d
        push -1
        pop r10
        xor eax, eax
sdl_LBB8_2:
        cmp r8, r9
        je sdl_LBB8_7
        mov rbx, qword[rdi + 8]
        movzx r11d, byte[rbx + 4*r9]
        mov r14d, esi
        sub r14d, r11d
        movzx r15d, byte[rbx + 4*r9 + 1]
        mov r11d, edx
        sub r11d, r15d
        movzx r15d, byte[rbx + 4*r9 + 2]
        mov ebx, ecx
        sub ebx, r15d
        imul r14d, r14d
        imul r11d, r11d
        add r11d, r14d
        imul ebx, ebx
        lea r15d, [r11 + rbx]
        mov r14d, r9d
        cmp r15d, r10d
        jb sdl_LBB8_5
        mov r14d, eax
sdl_LBB8_5:
        add r11d, ebx
        je sdl_LBB8_6
        cmp r11d, r10d
        cmovb r10d, r11d
        inc r9
        mov eax, r14d
        jmp sdl_LBB8_2
sdl_LBB8_9:
        movzx eax, sil
        shl eax, 16
        movzx edx, dl
        shl edx, 8
        or edx, eax
        movzx eax, cl
        or eax, edx
        ret
sdl_LBB8_6:
        mov eax, r14d
sdl_LBB8_7:
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16
sdl_LCPI9_0:
        dd 16711680
        dd 65280
        dd 255
        dd 0
SDL_SetVideoMode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        test edx, edx
        push 32
        pop r15
        cmovne r15d, edx
        lea r12, [sdl_L_str_2]
        cmp esi, 8192
        jg sdl_LBB9_35
        mov r14d, edi
        cmp edi, 8192
        jg sdl_LBB9_35
        mov ebx, esi
        test esi, esi
        jle sdl_LBB9_35
        test r14d, r14d
        jle sdl_LBB9_35
        cmp dword[video+2180], 0
        je sdl_LBB9_35
        mov r13d, ecx
        cmp r15d, 32
        je sdl_LBB9_7
        cmp r15d, 8
        jne sdl_LBB9_35
sdl_LBB9_7:
        mov ecx, r14d
        mov edx, ebx
        mov rax, rdx
        imul rax, rcx
        cmp rax, 16777216
        ja sdl_LBB9_35
        mov qword[rbp - 56], rdx
        mov qword[rbp - 64], rcx
        call release_video
        and r13d, -2147483648
        jne sdl_LBB9_9
        mov edx, ebx
        shl edx, 16
        or edx, r14d
        push 13
        pop rdi
        push 31
        pop rsi
        mov ecx, 14680256
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        js sdl_LBB9_16
        mov dword[rbp - 48], r13d
        cmp byte[video+2204], 0
        mov rcx, qword[rbp - 56]
        mov r8, rcx
        mov r10, qword[rbp - 64]
        mov r9d, ebx
        mov r12d, r14d
        jne sdl_LBB9_19
        lea rdi, [sdl_L_str_5]
        call SDL_WM_SetCaption
        mov rcx, qword[rbp - 56]
        mov r8, rcx
        mov r10, qword[rbp - 64]
        mov r9d, ebx
        mov r12d, r14d
        jmp sdl_LBB9_19
sdl_LBB9_9:
        push 13
        pop rdi
        push 28
        pop rsi
        push 6
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        js sdl_LBB9_10
        mov r9, rdx
        movzx r12d, r9w
        shr r9d, 16
        jmp sdl_LBB9_14
sdl_LBB9_16:
        lea r12, [sdl_L_str_4]
        jmp sdl_LBB9_34
sdl_LBB9_10:
        push 13
        pop rdi
        push 28
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        js sdl_LBB9_12
        mov r12d, 1024
        mov r9d, 768
sdl_LBB9_14:
        mov dword[rbp - 48], r13d
        mov dword[video+2176], 1
        mov r10d, r12d
        mov r8d, r9d
        mov rcx, qword[rbp - 56]
sdl_LBB9_19:
        mov eax, r15d
        shr eax, 3
        mov dword[rbp - 68], eax
        imul eax, r14d
        add eax, 3
        and eax, -4
        mov qword[rbp - 104], rax
        mov rdi, rax
        imul rdi, rcx
        cmp r15d, 8
        sete al
        mov ecx, r12d
        xor ecx, r14d
        mov edx, r9d
        xor edx, ebx
        or edx, ecx
        setne cl
        or cl, al
        mov qword[rbp - 88], r8
        mov rdx, r8
        mov qword[rbp - 80], r10
        imul rdx, r10
        shl rdx, 2
        xor eax, eax
        mov byte[rbp - 41], cl
        test cl, cl
        cmove rdx, rax
        mov qword[rbp - 96], rdi
        add rdx, rdi
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        mov r13, r9
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        jle sdl_LBB9_20
        mov rcx, rax
        mov dword[video+2168], r12d
        mov dword[video+2172], r13d
        mov dword[video+2196], r12d
        mov dword[video+2200], r13d
        mov rdx, qword[rbp - 80]
        imul rdx, qword[rbp - 56]
        mov rax, qword[rbp - 88]
        imul rax, qword[rbp - 64]
        cmp rdx, rax
        jbe sdl_LBB9_23
        xor edx, edx
        div ebx
        mov dword[video+2196], eax
        mov esi, r13d
        jmp sdl_LBB9_24
sdl_LBB9_20:
        lea r12, [sdl_L_str_6]
        jmp sdl_LBB9_34
sdl_LBB9_23:
        mov eax, edx
        xor edx, edx
        div r14d
        mov esi, eax
        mov dword[video+2200], eax
        mov eax, r12d
sdl_LBB9_24:
        test eax, eax
        jne sdl_LBB9_26
        mov dword[video+2196], 1
        push 1
        pop rax
sdl_LBB9_26:
        test esi, esi
        jne sdl_LBB9_28
        push 1
        pop rsi
        mov dword[video+2200], 1
sdl_LBB9_28:
        sub r12d, eax
        mov eax, r12d
        cdq
        push 2
        pop r8
        idiv r8d
        mov edi, eax
        sub r13d, esi
        mov eax, r13d
        cdq
        idiv r8d
        xor edx, edx
        cmp byte[rbp - 41], 0
        cmovne rdx, qword[rbp - 96]
        and dword[video+4], 0
        and word[video+30], 0
        and dword[video+26], 0
        and dword[video+40], 0
        and word[video+74], 0
        and dword[video+92], 0
        mov dword[video+2188], edi
        mov dword[video+2192], eax
        add rdx, rcx
        mov qword[video+2160], rdx
        mov eax, dword[rbp - 48]
        mov dword[video], eax
        lea rax, [video+56]
        mov qword[video+8], rax
        mov dword[video+16], r14d
        mov dword[video+20], ebx
        mov rax, qword[rbp - 104]
        mov word[video+24], ax
        mov qword[video+32], rcx
        mov word[video+44], r14w
        mov word[video+46], bx
        xorps xmm0, xmm0
        movups dqword[video+48], xmm0
        mov byte[video+64], r15b
        mov eax, dword[rbp - 68]
        mov byte[video+65], al
        mov rax, 8864812498944
        mov qword[video+66], rax
        movaps xmm0, dqword[sdl_LCPI9_0]
        movups dqword[video+76], xmm0
        cmp r15d, 8
        jne sdl_LBB9_32
        mov qword[video+96], 256
        lea rax, [video+96]
        lea rcx, [video+112]
        mov qword[video+104], rcx
        mov qword[video+56], rax
        and dword[video+84], 0
        and qword[video+76], 0
        mov si, 7
        lea rdi, [video]
        mov r8d, 255
        xor r9d, r9d
sdl_LBB9_30:
        cmp r9, 256
        je sdl_LBB9_32
        mov eax, r9d
        shr eax, 5
        imul eax, eax, 255
        xor edx, edx
        div si
        mov ecx, eax
        mov eax, r9d
        shr eax, 2
        and eax, 7
        imul eax, eax, 255
        xor edx, edx
        div si
        mov edx, r9d
        and dl, 3
        movzx edx, dl
        imul edx, edx, 85
        mov byte[rdi + 4*r9 + 112], cl
        mov byte[rdi + 4*r9 + 113], al
        mov byte[rdi + 4*r9 + 114], dl
        mov byte[rdi + 4*r9 + 115], 0
        and ecx, r8d
        shl ecx, 16
        shl eax, 8
        movzx eax, ax
        or eax, ecx
        and edx, r8d
        or edx, eax
        mov dword[rdi + 4*r9 + 1136], edx
        inc r9
        jmp sdl_LBB9_30
sdl_LBB9_32:
        lea rbx, [video]
        mov rdi, rbx
        call SDL_Flip
        test eax, eax
        jns sdl_LBB9_36
        lea r12, [sdl_L_str_7]
        jmp sdl_LBB9_34
sdl_LBB9_12:
        lea r12, [sdl_L_str_3]
sdl_LBB9_34:
        call release_video
sdl_LBB9_35:
        mov qword[video+2336], r12
        xor ebx, ebx
sdl_LBB9_36:
        mov rax, rbx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
SDL_Flip:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea r14, [sdl_L_str_9]
        test rdi, rdi
        je sdl_LBB10_18
        lea rcx, [video]
        mov rax, qword[video+32]
        test rax, rax
        cmovne rax, rcx
        cmp rdi, rax
        jne sdl_LBB10_18
        cmp dword[rdi + 48], 0
        je sdl_LBB10_3
sdl_LBB10_18:
        mov qword[video+2336], r14
        push -1
        pop rbx
sdl_LBB10_19:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
sdl_LBB10_3:
        mov r10, qword[video+2160]
        mov rsi, qword[rdi + 32]
        cmp r10, rsi
        je sdl_LBB10_13
        xor r8d, r8d
sdl_LBB10_5:
        mov r9d, dword[video+2200]
        cmp r8d, r9d
        jge sdl_LBB10_13
        movsxd r11, dword[video+2188]
        mov eax, dword[rdi + 20]
        imul eax, r8d
        cdq
        idiv r9d
        movzx edx, word[rdi + 24]
        movsxd r9, eax
        imul r9, rdx
        add r9, rsi
        mov eax, dword[video+2192]
        add eax, r8d
        imul eax, dword[video+2168]
        cdqe
        shl rax, 2
        lea r11, [rax + 4*r11]
        add r11, r10
        xor ebx, ebx
sdl_LBB10_7:
        movsxd r14, dword[video+2196]
        cmp rbx, r14
        jge sdl_LBB10_8
        mov eax, dword[rdi + 16]
        imul eax, ebx
        cdq
        idiv r14d
        mov rdx, qword[rdi + 8]
        cmp qword[rdx], 0
        cdqe
        je sdl_LBB10_11
        movzx eax, byte[r9 + rax]
        lea rax, [rcx + 4*rax]
        add rax, 1136
        jmp sdl_LBB10_12
sdl_LBB10_11:
        lea rax, [r9 + 4*rax]
sdl_LBB10_12:
        mov eax, dword[rax]
        mov dword[r11 + 4*rbx], eax
        inc rbx
        jmp sdl_LBB10_7
sdl_LBB10_8:
        inc r8d
        jmp sdl_LBB10_5
sdl_LBB10_13:
        cmp dword[video+2176], 0
        je sdl_LBB10_16
        movsxd r9, dword[video+2172]
        xor ebx, ebx
        push 13
        pop rdi
        push 28
        pop rsi
        push 1
        pop rdx
        mov rcx, r10
        xor r8d, r8d
        call sdl_sys
        lea r14, [sdl_L_str_10]
        test rax, rax
        js sdl_LBB10_18
        push 13
        pop rdi
        push 28
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        js sdl_LBB10_18
        jmp sdl_LBB10_19
sdl_LBB10_16:
        movsxd r8, dword[rdi + 16]
        movsxd r9, dword[rdi + 20]
        push 1
        pop rdi
        mov edx, 192
        mov ecx, 224
        mov rsi, r10
        call sdl_sys
        xor ebx, ebx
        test rax, rax
        jns sdl_LBB10_19
        lea r14, [sdl_L_str_11]
        jmp sdl_LBB10_18
SDL_LockSurface:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je sdl_LBB11_2
        cmp qword[rdi + 32], 0
        je sdl_LBB11_2
        inc dword[rdi + 48]
        xor eax, eax
        jmp sdl_LBB11_4
sdl_LBB11_2:
        lea rax, [sdl_L_str_8]
        mov qword[video+2336], rax
        push -1
        pop rax
sdl_LBB11_4:
        pop rbp
        ret
SDL_UnlockSurface:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je sdl_LBB12_3
        mov eax, dword[rdi + 48]
        test eax, eax
        je sdl_LBB12_3
        dec eax
        mov dword[rdi + 48], eax
sdl_LBB12_3:
        pop rbp
        ret
SDL_FillRect:
        test rdi, rdi
        je sdl_LBB13_2
        cmp qword[rdi + 32], 0
        je sdl_LBB13_2
        test rsi, rsi
        je sdl_LBB13_6
        lea r10, [rsi + 2]
        lea r9, [rsi + 4]
        lea rax, [rsi + 6]
        mov rcx, rsi
        jmp sdl_LBB13_7
sdl_LBB13_2:
        lea rax, [sdl_L_str_8]
        mov qword[video+2336], rax
        push -1
        pop rax
        ret
sdl_LBB13_6:
        lea rcx, [rdi + 40]
        lea r10, [rdi + 42]
        lea r9, [rdi + 44]
        lea rax, [rdi + 46]
sdl_LBB13_7:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        movzx eax, word[rax]
        movsx r11d, word[rcx]
        xor ecx, ecx
        test r11d, r11d
        mov r8d, 0
        cmovg r8d, r11d
        movsx r10d, word[r10]
        test r10d, r10d
        cmovg ecx, r10d
        movzx r9d, word[r9]
        add r9d, r11d
        add eax, r10d
        mov r11d, dword[rdi + 16]
        cmp r9d, r11d
        mov r10d, r11d
        cmovl r10d, r9d
        mov ebx, dword[rdi + 20]
        cmp eax, ebx
        cmovge eax, ebx
        cmp ecx, eax
        cmovge ecx, eax
        test rsi, rsi
        je sdl_LBB13_9
        cmp r8d, r10d
        mov ebx, r10d
        cmovl ebx, r8d
        mov r14d, r10d
        sub r14d, ebx
        mov r15d, eax
        sub r15d, ecx
        mov word[rsi], bx
        mov word[rsi + 2], cx
        mov word[rsi + 4], r14w
        mov word[rsi + 6], r15w
sdl_LBB13_9:
        cmp r11d, r9d
        cmovl r9d, r11d
        movsxd r9, r9d
        mov esi, r8d
        cmp r9, rsi
        cmovl rsi, r9
        movsxd r8, r10d
sdl_LBB13_10:
        cmp ecx, eax
        jge sdl_LBB13_11
        movzx r9d, word[rdi + 24]
        imul r9d, ecx
        movsxd r9, r9d
        add r9, qword[rdi + 32]
        mov r10, rsi
sdl_LBB13_13:
        cmp r10, r8
        jge sdl_LBB13_14
        mov r11, qword[rdi + 8]
        cmp byte[r11 + 9], 1
        jne sdl_LBB13_17
        mov byte[r9 + r10], dl
        jmp sdl_LBB13_18
sdl_LBB13_17:
        mov dword[r9 + 4*r10], edx
sdl_LBB13_18:
        inc r10
        jmp sdl_LBB13_13
sdl_LBB13_14:
        inc ecx
        jmp sdl_LBB13_10
sdl_LBB13_11:
        xor eax, eax
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
SDL_UpdateRect:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp SDL_Flip
SDL_SetPalette:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        sete al
        test rdx, rdx
        sete r9b
        xor ebx, ebx
        or r9b, al
        jne sdl_LBB15_16
        test r8d, r8d
        js sdl_LBB15_16
        cmp ecx, 255
        ja sdl_LBB15_16
        mov rax, qword[rdi + 8]
        cmp qword[rax], 0
        je sdl_LBB15_16
        mov eax, 256
        sub eax, ecx
        cmp r8d, eax
        mov r9d, eax
        cmovb r9d, r8d
        mov r10d, ecx
        lea rcx, [4*r10 + 3]
        lea r11, [video]
        lea r10, [r11 + 4*r10]
        add r10, 1136
        xor r11d, r11d
sdl_LBB15_5:
        cmp r9, r11
        je sdl_LBB15_6
        mov bl, byte[rdx + 4*r11]
        mov r14b, byte[rdx + 4*r11 + 1]
        mov r15b, byte[rdx + 4*r11 + 2]
        test sil, 1
        je sdl_LBB15_12
        mov r12b, byte[rdx + 4*r11 + 3]
        mov r13, qword[rdi + 8]
        mov r13, qword[r13]
        mov r13, qword[r13 + 8]
        add r13, rcx
        mov byte[r13 + 4*r11 - 3], bl
        mov byte[r13 + 4*r11 - 2], r14b
        mov byte[r13 + 4*r11 - 1], r15b
        mov byte[r13 + 4*r11], r12b
sdl_LBB15_12:
        test sil, 2
        je sdl_LBB15_14
        movzx ebx, bl
        movzx r14d, r14b
        movzx r15d, r15b
        shl ebx, 16
        shl r14d, 8
        or r14d, ebx
        or r14d, r15d
        mov dword[r10 + 4*r11], r14d
sdl_LBB15_14:
        inc r11
        jmp sdl_LBB15_5
sdl_LBB15_6:
        xor ebx, ebx
        cmp r8d, eax
        setbe r14b
        test sil, 2
        je sdl_LBB15_15
        cmp dword[rdi + 48], 0
        jne sdl_LBB15_15
        call SDL_Flip
        test eax, eax
        js sdl_LBB15_9
sdl_LBB15_15:
        mov bl, r14b
sdl_LBB15_16:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB15_9:
        xor ebx, ebx
        jmp sdl_LBB15_16
SDL_SetColors:
        push rbp
        mov rbp, rsp
        mov r8d, ecx
        mov ecx, edx
        mov rdx, rsi
        push 3
        pop rsi
        pop rbp
        jmp SDL_SetPalette
SDL_GetKeyState:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je sdl_LBB17_2
        mov dword[rdi], 323
sdl_LBB17_2:
        lea rax, [input+24]
        pop rbp
        ret
SDL_GetModState:
        push rbp
        mov rbp, rsp
        mov eax, dword[input+20]
        pop rbp
        ret
SDL_GetMouseState:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je sdl_LBB19_2
        mov eax, dword[input]
        mov dword[rdi], eax
sdl_LBB19_2:
        test rsi, rsi
        je sdl_LBB19_4
        mov eax, dword[input+4]
        mov dword[rsi], eax
sdl_LBB19_4:
        mov al, byte[input+8]
        pop rbp
        ret
SDL_PollEvent:
        push rbp
        mov rbp, rsp
        xor esi, esi
        pop rbp
        jmp next_event
next_event:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        cmp dword[video+2180], 0
        je sdl_LBB21_1
        mov r13d, esi
        mov qword[rbp - 56], rdi
        mov eax, dword[input+16]
        push 15
        pop r15
        lea r12, [input]
        push 1
        pop rbx
        mov dword[rbp - 44], esi
sdl_LBB21_3:
        movsxd rcx, dword[input+12]
        cmp ecx, eax
        jne sdl_LBB21_60
        and qword[input+12], 0
        xor eax, eax
        cmp dword[input+8], 1
        setae al
        test r13d, r13d
        lea rdx, [rax + rax - 1]
        mov eax, 0
        cmove rdx, rax
        mov esi, 67110943
        mov rdi, r15
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        js sdl_LBB21_5
        mov r14, rax
        test r14b, 16
        je sdl_LBB21_8
        movsxd rax, dword[input+16]
        lea ecx, [rax + 1]
        mov dword[input+16], ecx
        imul rax, rax, 20
        mov byte[rax + r12 + 348], 12
sdl_LBB21_8:
        test r14b, 1
        je sdl_LBB21_34
        call sdl_keyboard
        mov rsi, rdx
        shr rsi, 16
        mov ecx, esi
        and ecx, 3
        mov edi, esi
        shr edi, 4
        and edi, 960
        lea r8d, [rdi + rcx]
        mov r9d, esi
        and r9d, 3076
        cmp r9d, 4
        lea edi, [rdi + rcx + 64]
        cmovne edi, r8d
        mov ecx, edi
        mov r8d, 256
        or ecx, r8d
        cmp edi, r8d
        cmovae ecx, edi
        test sil, 8
        cmove ecx, edi
        test dx, 511
        setne sil
        test rax, rax
        setne dil
        or dil, sil
        cmp dil, 1
        jne sdl_LBB21_34
        mov edi, edx
        and edi, 128
        mov esi, edi
        shr esi, 7
        xor esi, 1
        mov r8d, edx
        and r8d, 383
        cmp r8d, 285
        je sdl_LBB21_11
        cmp r8d, 312
        jne sdl_LBB21_14
        mov r8d, 307
        jmp sdl_LBB21_32
sdl_LBB21_11:
        mov r8d, 305
sdl_LBB21_32:
        movsxd r9, r8d
        mov byte[r9 + r12 + 24], sil
sdl_LBB21_33:
        movsxd r9, dword[input+16]
        lea r10d, [r9 + 1]
        imul r9, r9, 20
        cmp rax, 65536
        mov r11d, 0
        cmovl r11d, eax
        test edi, edi
        sete al
        mov dword[input+20], ecx
        mov dword[input+16], r10d
        mov edi, 0
        cmovne r11d, edi
        xor al, 3
        and dl, 127
        mov byte[r9 + r12 + 348], al
        mov byte[r9 + r12 + 349], dil
        mov byte[r9 + r12 + 350], sil
        mov byte[r9 + r12 + 351], dil
        mov byte[r9 + r12 + 352], dl
        and word[r9 + r12 + 353], 0
        mov byte[r9 + r12 + 355], dil
        mov dword[r9 + r12 + 356], r8d
        mov dword[r9 + r12 + 360], ecx
        mov word[r9 + r12 + 364], r11w
        and word[r9 + r12 + 366], 0
sdl_LBB21_34:
        bt r14d, 11
        jae sdl_LBB21_36
        movsxd rax, dword[input+16]
        lea ecx, [rax + 1]
        mov dword[input+16], ecx
        imul rax, rax, 20
        mov byte[rax + r12 + 348], 17
sdl_LBB21_36:
        test r14d, 67108870
        jne sdl_LBB21_38
        cmp dword[input+8], 0
        je sdl_LBB21_57
sdl_LBB21_38:
        cmp dword[video+2176], 0
        mov esi, 0
        mov eax, 1129074260
        cmove rsi, rax
        push 3
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        mov rdi, rax
        mov rbx, rdx
        shr rbx, 8
        or ebx, edx
        mov eax, ebx
        and eax, 1
        mov ecx, ebx
        and ecx, 2
        lea eax, [rax + 2*rcx]
        shr ebx, 1
        and ebx, 2
        or ebx, eax
        cmp rdi, -1
        je sdl_LBB21_51
        movzx eax, di
        shr edi, 16
        sub edi, dword[video+2192]
        xor ecx, ecx
        sub eax, dword[video+2188]
        mov esi, 0
        js sdl_LBB21_43
        mov r8d, dword[video+2196]
        mov esi, dword[video+16]
        cmp eax, r8d
        jge sdl_LBB21_41
        imul esi, eax
        mov eax, esi
        cdq
        idiv r8d
        mov esi, eax
        jmp sdl_LBB21_43
sdl_LBB21_41:
        dec esi
sdl_LBB21_43:
        test edi, edi
        js sdl_LBB21_47
        mov r8d, dword[video+2200]
        mov ecx, dword[video+20]
        cmp edi, r8d
        jge sdl_LBB21_45
        imul ecx, edi
        mov eax, ecx
        cdq
        idiv r8d
        mov ecx, eax
        jmp sdl_LBB21_47
sdl_LBB21_45:
        dec ecx
sdl_LBB21_47:
        mov eax, esi
        mov edx, dword[input+4]
        sub eax, dword[input]
        jne sdl_LBB21_49
        cmp ecx, edx
        je sdl_LBB21_50
sdl_LBB21_49:
        movsxd rdi, dword[input+16]
        lea r8d, [rdi + 1]
        mov dword[input+16], r8d
        imul rdi, rdi, 20
        mov r8d, ecx
        sub r8d, edx
        mov word[rdi + r12 + 348], 4
        mov byte[rdi + r12 + 350], bl
        mov byte[rdi + r12 + 351], 0
        mov word[rdi + r12 + 352], si
        mov word[rdi + r12 + 354], cx
        mov word[rdi + r12 + 356], ax
        mov word[rdi + r12 + 358], r8w
sdl_LBB21_50:
        mov dword[input], esi
        mov dword[input+4], ecx
sdl_LBB21_51:
        xor eax, eax
sdl_LBB21_52:
        cmp eax, 3
        je sdl_LBB21_56
        mov ecx, dword[input+8]
        xor ecx, ebx
        lea r13d, [rax + 1]
        bt ecx, eax
        jae sdl_LBB21_55
        xor esi, esi
        bt ebx, eax
        setb sil
        mov edi, r13d
        call button
sdl_LBB21_55:
        mov eax, r13d
        jmp sdl_LBB21_52
sdl_LBB21_56:
        mov dword[input+8], ebx
        push 1
        pop rbx
        mov r13d, dword[rbp - 44]
sdl_LBB21_57:
        test r14b, 8
        je sdl_LBB21_59
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        xor r14d, r14d
        test rax, rax
        setg r14b
        xor r14d, 5
        mov edi, r14d
        mov esi, ebx
        call button
        mov edi, r14d
        xor esi, esi
        call button
sdl_LBB21_59:
        mov eax, dword[input+16]
        mov ecx, eax
        or ecx, r13d
        je sdl_LBB21_1
        jmp sdl_LBB21_3
sdl_LBB21_14:
        mov r8d, edx
        and r8d, 127
        cmp r8d, 29
        je sdl_LBB21_15
        cmp r8d, 56
        je sdl_LBB21_20
        cmp r8d, 54
        je sdl_LBB21_31
        cmp r8d, 42
        jne sdl_LBB21_21
        mov r8d, 304
        jmp sdl_LBB21_32
sdl_LBB21_20:
        mov r8d, 308
        jmp sdl_LBB21_32
sdl_LBB21_31:
        mov r8d, 303
        jmp sdl_LBB21_32
sdl_LBB21_15:
        mov r8d, 306
        jmp sdl_LBB21_32
sdl_LBB21_21:
        lea r9d, [r8 - 59]
        cmp r9d, 9
        ja sdl_LBB21_23
        add r8d, 223
        jmp sdl_LBB21_32
sdl_LBB21_23:
        lea r9d, [r8 - 71]
        cmp r9d, 12
        ja sdl_LBB21_25
        mov r8d, r9d
        lea r9, [key_symbol.arrows]
        mov r8d, dword[r9 + 4*r8]
sdl_LBB21_30:
        test r8d, r8d
        jne sdl_LBB21_32
        jmp sdl_LBB21_28
sdl_LBB21_25:
        lea r9d, [r8 - 87]
        cmp r9d, 1
        ja sdl_LBB21_27
        add r8d, 205
        jmp sdl_LBB21_32
sdl_LBB21_27:
        cmp r8d, 58
        ja sdl_LBB21_28
        mov r8d, edx
        and r8d, 127
        lea r9, [key_symbol.ascii]
        movsx r8d, byte[r8 + r9]
        jmp sdl_LBB21_30
sdl_LBB21_28:
        xor r8d, r8d
        jmp sdl_LBB21_33
sdl_LBB21_60:
        mov rax, qword[rbp - 56]
        test rax, rax
        je sdl_LBB21_62
        mov rdx, rax
        lea eax, [rcx + 1]
        mov dword[input+12], eax
        imul rax, rcx, 20
        mov ecx, dword[rax + r12 + 364]
        mov dword[rdx + 16], ecx
        movups xmm0, dqword[rax + r12 + 348]
        movups dqword[rdx], xmm0
        jmp sdl_LBB21_62
sdl_LBB21_5:
        lea rax, [sdl_L_str_15]
        mov qword[video+2336], rax
sdl_LBB21_1:
        xor ebx, ebx
sdl_LBB21_62:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
SDL_WaitEvent:
        push rbp
        mov rbp, rsp
        push 1
        pop rsi
        pop rbp
        jmp next_event
test_window:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        push 32
        pop rdi
        call SDL_Init
        push 1
        pop rbx
        test eax, eax
        js sdl_LBB23_10
        push 8
        pop rdx
        mov edi, 320
        mov esi, 200
        xor ecx, ecx
        call SDL_SetVideoMode
        mov qword[screen], rax
        test rax, rax
        je sdl_LBB23_10
        lea r14, [rbp - 44]
        push 10
        pop r15
        xor ebx, ebx
sdl_LBB23_3:
        cmp byte[done], 0
        jne sdl_LBB23_10
        jmp sdl_LBB23_4
sdl_LBB23_5:
        movzx eax, byte[rbp - 44]
        cmp eax, 12
        je sdl_LBB23_7
        cmp eax, 2
        jne sdl_LBB23_4
sdl_LBB23_7:
        mov byte[done], 1
sdl_LBB23_4:
        mov rdi, r14
        call SDL_PollEvent
        test eax, eax
        jne sdl_LBB23_5
        cmp byte[done], 0
        jne sdl_LBB23_10
        mov edi, r15d
        call SDL_Delay
        jmp sdl_LBB23_3
sdl_LBB23_10:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
setpixel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        mov rdi, qword[rdi + 8]
        mov esi, ecx
        mov edx, r8d
        mov ecx, r9d
        call SDL_MapRGB
        movsxd rcx, ebx
        shl rcx, 2
        add rcx, qword[r15 + 32]
        movsxd rdx, r14d
        mov dword[rcx + 4*rdx], eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
DrawScreen:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        push 1
        pop rax
        xor ecx, ecx
        mov dword[rbp - 44], esi
        movzx edx, sil
        mov dword[rbp - 56], edx
        xor edx, edx
sdl_LBB25_1:
        cmp edx, dword[rbx + 20]
        jge sdl_LBB25_6
        mov dword[rbp - 52], eax
        mov dword[rbp - 48], ecx
        mov r14d, ecx
        shr r14d, 8
        mov eax, dword[rbp - 44]
        add r14d, eax
        movzx r12d, word[rbx + 24]
        imul r12d, edx
        shr r12d, 2
        mov qword[rbp - 64], rdx
        lea r15d, [rdx + 2*rdx]
        add r15d, eax
        xor r13d, r13d
sdl_LBB25_3:
        cmp r13d, dword[rbx + 16]
        jge sdl_LBB25_5
        mov ecx, r13d
        imul ecx, r13d
        shr ecx, 8
        add ecx, r15d
        lea r8d, [r14 + r13]
        mov eax, 255
        and r8d, eax
        and ecx, eax
        mov rdi, rbx
        mov esi, r13d
        mov edx, r12d
        mov r9d, dword[rbp - 56]
        call setpixel
        inc r13d
        jmp sdl_LBB25_3
sdl_LBB25_5:
        mov rdx, qword[rbp - 64]
        inc edx
        mov eax, dword[rbp - 52]
        mov ecx, dword[rbp - 48]
        add ecx, eax
        add eax, 2
        jmp sdl_LBB25_1
sdl_LBB25_6:
        mov rdi, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp SDL_Flip
test_gradient:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        push 32
        pop rdi
        call SDL_Init
        push 1
        pop r14
        test eax, eax
        js sdl_LBB26_12
        push 32
        pop rdx
        mov edi, 640
        mov esi, 480
        mov ecx, -2147483647
        call SDL_SetVideoMode
        test rax, rax
        je sdl_LBB26_3
        mov rbx, rax
        xor r13d, r13d
        lea r14, [rbp - 60]
        push 1
        pop r12
        xor r15d, r15d
sdl_LBB26_5:
        test r13d, r13d
        jne sdl_LBB26_11
        mov rdi, rbx
        mov esi, r15d
        call DrawScreen
        xor r13d, r13d
sdl_LBB26_7:
        mov rdi, r14
        call SDL_PollEvent
        test eax, eax
        je sdl_LBB26_4
        movzx eax, byte[rbp - 60]
        cmp eax, 12
        je sdl_LBB26_10
        cmp eax, 2
        jne sdl_LBB26_7
sdl_LBB26_10:
        mov r13d, r12d
        jmp sdl_LBB26_7
sdl_LBB26_4:
        inc r15d
        jmp sdl_LBB26_5
sdl_LBB26_11:
        call SDL_Quit
        xor r14d, r14d
        jmp sdl_LBB26_12
sdl_LBB26_3:
        call SDL_Quit
sdl_LBB26_12:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1048
        mov rbx, rdi
        lea rdi, [sdl_L_str_12]
        call SDL_WM_SetCaption
        lea rsi, [sdl_L_str_13]
        mov rdi, rbx
        call equal
        test eax, eax
        je sdl_LBB27_2
        call test_gradient
sdl_LBB27_23:
        mov r14d, eax
sdl_LBB27_24:
        call SDL_Quit
        mov eax, r14d
        add rsp, 1048
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB27_2:
        lea rsi, [sdl_L_str_14]
        mov rdi, rbx
        call equal
        test eax, eax
        je sdl_LBB27_22
        push 32
        pop rdi
        call SDL_Init
        push 1
        pop r14
        test eax, eax
        js sdl_LBB27_24
        lea rdi, [sdl_L_str_16]
        call SDL_WM_SetCaption
        push 8
        pop rdx
        mov edi, 320
        mov esi, 200
        xor ecx, ecx
        call SDL_SetVideoMode
        test rax, rax
        je sdl_LBB27_24
        mov rbx, rax
        mov al, -1
        xor ecx, ecx
sdl_LBB27_6:
        cmp rcx, 256
        je sdl_LBB27_7
        mov edx, ecx
        and dl, 15
        movzx edx, dl
        imul edx, edx, 17
        mov esi, ecx
        shr esi, 4
        imul esi, esi, 17
        mov byte[rbp + 4*rcx - 1088], dl
        mov byte[rbp + 4*rcx - 1087], sil
        mov byte[rbp + 4*rcx - 1086], al
        mov byte[rbp + 4*rcx - 1085], 0
        inc rcx
        dec al
        jmp sdl_LBB27_6
sdl_LBB27_22:
        call test_window
        jmp sdl_LBB27_23
sdl_LBB27_7:
        lea rsi, [rbp - 1088]
        mov rdi, rbx
        xor edx, edx
        mov ecx, 256
        call SDL_SetColors
        test eax, eax
        je sdl_LBB27_8
        xor r15d, r15d
        lea r14, [rbp - 60]
sdl_LBB27_11:
        cmp r15, 256
        je sdl_LBB27_12
        mov eax, r15d
        and eax, 15
        imul eax, eax, 20
        mov word[rbp - 60], ax
        mov eax, r15d
        shr eax, 4
        imul ecx, eax, 200
        shr ecx, 4
        mov word[rbp - 58], cx
        mov word[rbp - 56], 20
        and eax, 1
        or eax, 12
        mov word[rbp - 54], ax
        movzx esi, byte[rbp + 4*r15 - 1088]
        movzx edx, byte[rbp + 4*r15 - 1087]
        movzx ecx, byte[rbp + 4*r15 - 1086]
        mov rdi, qword[rbx + 8]
        call SDL_MapRGB
        mov rdi, rbx
        mov rsi, r14
        mov edx, eax
        call SDL_FillRect
        inc r15
        jmp sdl_LBB27_11
sdl_LBB27_12:
        mov rdi, rbx
        call SDL_Flip
        xor r14d, r14d
        lea r12, [rbp - 60]
sdl_LBB27_13:
        mov rdi, r12
        call SDL_WaitEvent
        test eax, eax
        je sdl_LBB27_21
        mov r15b, byte[rbp - 60]
        cmp r15b, 12
        je sdl_LBB27_21
        cmp r15b, 2
        jne sdl_LBB27_18
        cmp dword[rbp - 52], 32
        jne sdl_LBB27_21
        inc r14d
        movzx r14d, r14b
        lea rdx, [4*r14 - 1088]
        add rdx, rbp
        mov r13d, 256
        sub r13d, r14d
        mov rdi, rbx
        push 2
        pop rsi
        xor ecx, ecx
        mov r8d, r13d
        call SDL_SetPalette
        mov rdi, rbx
        push 2
        pop rsi
        lea rdx, [rbp - 1088]
        mov ecx, r13d
        mov r8d, r14d
        call SDL_SetPalette
sdl_LBB27_18:
        cmp r15b, 5
        jne sdl_LBB27_13
        cmp byte[rbp - 58], 1
        jne sdl_LBB27_13
        movzx eax, word[rbp - 54]
        movzx ecx, word[rbx + 24]
        imul rcx, rax
        movzx eax, word[rbp - 56]
        add rcx, qword[rbx + 32]
        movzx ecx, byte[rax + rcx]
        mov dword[rbp - 64], 16777215
        mov rdi, rbx
        push 2
        pop rsi
        lea rdx, [rbp - 64]
        push 1
        pop r8
        call SDL_SetPalette
        jmp sdl_LBB27_13
sdl_LBB27_21:
        xor r14d, r14d
        jmp sdl_LBB27_24
sdl_LBB27_8:
        push 1
        pop r14
        jmp sdl_LBB27_24
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
sdl_LBB28_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je sdl_LBB28_4
        cmp cl, dl
        jne sdl_LBB28_4
        inc rax
        jmp sdl_LBB28_1
sdl_LBB28_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[input+16]
        lea ecx, [rax + 1]
        mov dword[input+16], ecx
        imul rax, rax, 20
        xor ecx, ecx
        cmp esi, 1
        adc cl, 5
        lea rdx, [input]
        mov byte[rax + rdx + 348], cl
        mov byte[rax + rdx + 349], 0
        mov byte[rax + rdx + 350], dil
        mov byte[rax + rdx + 351], sil
        movq xmm0, qword[input]
        pshuflw xmm0, xmm0, 232
        movd dword[rax + rdx + 352], xmm0
        pop rbp
        ret
sdl_L_str:
        db 1 dup 0
sdl_L_str_1:
        db 79,110,108,121,32,83,68,76,32,118,105,100,101,111,32,105,115,32,97,118,97,105,108,97,98,108,101,0
sdl_L_str_2:
        db 73,110,118,97,108,105,100,32,118,105,100,101,111,32,109,111,100,101,0
sdl_L_str_3:
        db 70,117,108,108,115,99,114,101,101,110,32,110,111,116,32,97,118,97,105,108,97,98,108,101,0
sdl_L_str_4:
        db 87,105,110,100,111,119,32,115,105,122,101,32,114,101,106,101,99,116,101,100,0
sdl_L_str_5:
        db 83,68,76,0
sdl_L_str_6:
        db 67,111,117,108,100,32,110,111,116,32,97,108,108,111,99,97,116,101,32,118,105,100,101,111,32,109,101,109,111,114,121,0
sdl_L_str_7:
        db 73,110,105,116,105,97,108,32,100,105,115,112,108,97,121,32,102,97,105,108,101,100,0
sdl_L_str_8:
        db 73,110,118,97,108,105,100,32,115,117,114,102,97,99,101,0
sdl_L_str_9:
        db 67,97,110,110,111,116,32,112,114,101,115,101,110,116,32,115,117,114,102,97,99,101,0
sdl_L_str_10:
        db 70,117,108,108,115,99,114,101,101,110,32,117,112,100,97,116,101,32,102,97,105,108,101,100,0
sdl_L_str_11:
        db 87,105,110,100,111,119,32,117,112,100,97,116,101,32,102,97,105,108,101,100,0
sdl_L_str_12:
        db 83,68,76,84,101,115,116,0
sdl_L_str_13:
        db 111,108,100,0
sdl_L_str_14:
        db 112,97,108,101,116,116,101,0
sdl_L_str_15:
        db 73,110,112,117,116,32,119,97,105,116,32,102,97,105,108,101,100,0
        align 16
key_symbol.ascii:
        db 0,27,49,50,51,52,53,54,55,56,57,48,45,61,8,9,113,119,101,114,116,121,117,105,111,112,91,93,13,0,97,115,100,102,103,104,106,107,108,59,39,96,0,92,122,120,99,118,98,110,109,44,46,47,0,42,0,32,0
        align 16
key_symbol.arrows:
        dd 278
        dd 273
        dd 280
        dd 45
        dd 276
        dd 53
        dd 275
        dd 43
        dd 279
        dd 274
        dd 281
        dd 277
        dd 127
sdl_L_str_16:
        db 83,68,76,32,49,46,50,32,45,32,50,53,54,32,99,111,108,111,114,115,0
virtual at 0x100600000
        align 8
video:
        rb 2344
        align 16
input:
        rb 528
        align 8
screen:
        dq 0
        align 4
done:
        rb 1
assert $ <= 0x1007ef000
end virtual
