; Generated native x86-64 assembly.
SDL_GetError:
        push rbp
        mov rbp, rsp
        mov rcx, qword[video+2344]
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
        sub eax, dword[video+2192]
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
        mov byte[rcx + rax + 2212], dl
        inc rcx
        jmp sdl_LBB3_2
sdl_LBB3_5:
        lea rdx, [video+2212]
        lea rax, [video]
        mov byte[rcx + rax + 2212], 0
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
        mov qword[video+2344], rax
        push -1
        pop rbx
        jmp sdl_LBB4_5
sdl_LBB4_2:
        cmp dword[video+2188], 0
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
        mov dword[video+2192], eax
sdl_LBB4_4:
        mov dword[video+2188], 1
        and qword[video+2344], 0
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
        and dword[video+2188], 0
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
        cmp dword[video+2184], 0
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
        and dword[video+2184], 0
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
        mov r8d, ecx
        mov rcx, qword[rdi]
        test rcx, rcx
        je sdl_LBB8_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        mov edi, dword[rcx]
        movzx esi, sil
        movzx edx, dl
        movzx r8d, r8b
        xor r9d, r9d
        test edi, edi
        cmovle edi, r9d
        push -1
        pop r10
        xor eax, eax
sdl_LBB8_2:
        cmp rdi, r9
        je sdl_LBB8_7
        mov rbx, qword[rcx + 8]
        movzx r11d, byte[rbx + 4*r9]
        mov r14d, esi
        sub r14d, r11d
        movzx r15d, byte[rbx + 4*r9 + 1]
        mov r11d, edx
        sub r11d, r15d
        movzx r15d, byte[rbx + 4*r9 + 2]
        mov ebx, r8d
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
sdl_LBB8_8:
        lea rax, [video+56]
        movzx esi, sil
        cmp rdi, rax
        je sdl_LBB8_9
        mov cl, byte[rdi + 10]
        shr esi, cl
        mov cl, byte[rdi + 14]
        shl esi, cl
        mov cl, byte[rdi + 11]
        movzx eax, dl
        shr eax, cl
        mov cl, byte[rdi + 15]
        shl eax, cl
        movzx edx, r8b
        mov cl, byte[rdi + 12]
        shr edx, cl
        mov cl, byte[rdi + 16]
        shl edx, cl
        or eax, esi
        or eax, dword[rdi + 32]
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
sdl_LBB8_9:
        shl esi, 16
        movzx ecx, dl
        shl ecx, 8
        or ecx, esi
        movzx eax, r8b
        or eax, ecx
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
        cmp dword[video+2188], 0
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
        mov r12, rdx
        mov qword[rbp - 56], rcx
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
        cmp byte[video+2212], 0
        mov rcx, r12
        mov r9, r12
        mov r10, qword[rbp - 56]
        mov r8d, ebx
        mov esi, r14d
        jne sdl_LBB9_19
        lea rdi, [sdl_L_str_5]
        call SDL_WM_SetCaption
        mov rcx, r12
        mov r9, r12
        mov r10, qword[rbp - 56]
        mov r8d, ebx
        mov esi, r14d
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
        mov r8, rdx
        movzx esi, r8w
        shr r8d, 16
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
        mov esi, 1024
        mov r8d, 768
sdl_LBB9_14:
        mov dword[rbp - 48], r13d
        mov dword[video+2184], 1
        mov r10d, esi
        mov r9d, r8d
        mov rcx, r12
sdl_LBB9_19:
        mov qword[rbp - 72], rcx
        mov eax, r15d
        shr eax, 3
        mov dword[rbp - 60], eax
        imul eax, r14d
        add eax, 3
        and eax, -4
        mov qword[rbp - 104], rax
        mov rdi, rax
        imul rdi, rcx
        cmp dword[video+2184], 0
        sete al
        cmp r15d, 8
        sete cl
        cmp esi, r14d
        setne dl
        or dl, cl
        cmp r8d, ebx
        setne cl
        or cl, dl
        or cl, al
        mov qword[rbp - 88], r9
        mov rdx, r9
        mov qword[rbp - 80], r10
        imul rdx, r10
        shl rdx, 2
        xor eax, eax
        mov byte[rbp - 41], cl
        test cl, cl
        cmove rdx, rax
        mov qword[rbp - 96], rdi
        add rdx, rdi
        mov r13d, esi
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        mov r12, r8
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        jle sdl_LBB9_20
        mov rcx, rax
        mov dword[video+2176], r13d
        mov dword[video+2180], r12d
        mov dword[video+2204], r13d
        mov dword[video+2208], r12d
        mov rdx, qword[rbp - 80]
        imul rdx, qword[rbp - 72]
        mov rax, qword[rbp - 88]
        imul rax, qword[rbp - 56]
        cmp rdx, rax
        jbe sdl_LBB9_23
        xor edx, edx
        div ebx
        mov dword[video+2204], eax
        mov esi, r12d
        jmp sdl_LBB9_24
sdl_LBB9_20:
        lea r12, [sdl_L_str_6]
        jmp sdl_LBB9_34
sdl_LBB9_23:
        mov eax, edx
        xor edx, edx
        div r14d
        mov esi, eax
        mov dword[video+2208], eax
        mov eax, r13d
sdl_LBB9_24:
        test eax, eax
        jne sdl_LBB9_26
        mov dword[video+2204], 1
        push 1
        pop rax
sdl_LBB9_26:
        test esi, esi
        jne sdl_LBB9_28
        push 1
        pop rsi
        mov dword[video+2208], 1
sdl_LBB9_28:
        sub r13d, eax
        mov eax, r13d
        cdq
        push 2
        pop rdi
        idiv edi
        mov dword[video+2196], eax
        sub r12d, esi
        mov eax, r12d
        cdq
        idiv edi
        mov dword[video+2200], eax
        xor eax, eax
        cmp byte[rbp - 41], 0
        cmovne rax, qword[rbp - 96]
        add rax, rcx
        mov qword[video+2168], rax
        mov eax, dword[rbp - 48]
        mov dword[video], eax
        and dword[video+4], 0
        lea rax, [video+56]
        mov qword[video+8], rax
        mov dword[video+16], r14d
        mov dword[video+20], ebx
        mov rax, qword[rbp - 104]
        mov word[video+24], ax
        and dword[video+26], 0
        and word[video+30], 0
        mov qword[video+32], rcx
        and dword[video+40], 0
        mov word[video+44], r14w
        mov word[video+46], bx
        xorps xmm0, xmm0
        movups dqword[video+48], xmm0
        mov byte[video+64], r15b
        mov eax, dword[rbp - 60]
        mov byte[video+65], al
        mov rax, 8864946716672
        mov qword[video+66], rax
        and word[video+74], 0
        movaps xmm0, dqword[sdl_LCPI9_0]
        movups dqword[video+76], xmm0
        and dword[video+92], 0
        mov byte[video+96], -1
        and dword[video+97], 0
        and dword[video+100], 0
        cmp r15d, 8
        jne sdl_LBB9_32
        mov qword[video+104], 256
        lea rax, [video+104]
        lea rcx, [video+120]
        mov qword[video+112], rcx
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
        mov byte[rdi + 4*r9 + 120], cl
        mov byte[rdi + 4*r9 + 121], al
        mov byte[rdi + 4*r9 + 122], dl
        mov byte[rdi + 4*r9 + 123], 0
        and ecx, r8d
        shl ecx, 16
        shl eax, 8
        movzx eax, ax
        or eax, ecx
        and edx, r8d
        or edx, eax
        mov dword[rdi + 4*r9 + 1144], edx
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
        mov qword[video+2344], r12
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
        lea r14, [sdl_L_str_11]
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
        mov qword[video+2344], r14
        push -1
        pop rbx
sdl_LBB10_19:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
sdl_LBB10_3:
        mov r10, qword[video+2168]
        mov rsi, qword[rdi + 32]
        cmp r10, rsi
        je sdl_LBB10_13
        xor r8d, r8d
sdl_LBB10_5:
        mov r9d, dword[video+2208]
        cmp r8d, r9d
        jge sdl_LBB10_13
        movsxd r11, dword[video+2196]
        mov eax, dword[rdi + 20]
        imul eax, r8d
        cdq
        idiv r9d
        movzx edx, word[rdi + 24]
        movsxd r9, eax
        imul r9, rdx
        add r9, rsi
        mov eax, dword[video+2200]
        add eax, r8d
        imul eax, dword[video+2176]
        cdqe
        shl rax, 2
        lea r11, [rax + 4*r11]
        add r11, r10
        xor ebx, ebx
sdl_LBB10_7:
        movsxd r14, dword[video+2204]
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
        add rax, 1144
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
        cmp dword[video+2184], 0
        je sdl_LBB10_16
        movsxd r9, dword[video+2180]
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
        lea r14, [sdl_L_str_12]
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
        lea r14, [sdl_L_str_13]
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
        mov qword[video+2344], rax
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
SDL_CreateRGBSurface:
        push rbp
        mov rbp, rsp
        mov eax, r9d
        mov r9d, r8d
        mov r10d, dword[rbp + 16]
        mov r11d, dword[rbp + 24]
        sub rsp, 8
        xor edi, edi
        xor r8d, r8d
        push r11
        push r10
        push rax
        call new_surface
        add rsp, 32
        pop rbp
        ret
new_surface:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r13d, ecx
        mov r14d, esi
        mov eax, -32768
        lea ecx, [r14 + rax]
        mov esi, -32767
        cmp ecx, esi
        setb cl
        add eax, edx
        cmp eax, esi
        setb al
        or al, cl
        je sdl_LBB14_1
sdl_LBB14_3:
        lea rax, [sdl_L_str_14]
        jmp sdl_LBB14_4
sdl_LBB14_1:
        cmp r13d, 32
        ja sdl_LBB14_3
        mov eax, r13d
        mov rcx, 4311843074
        bt rcx, rax
        jae sdl_LBB14_3
        mov r15d, r8d
        lea esi, [r13 + 7]
        mov ebx, esi
        shr ebx, 3
        lea eax, [r14 + 7]
        shr eax, 3
        mov ecx, ebx
        imul ecx, r14d
        cmp r13d, 1
        cmove ecx, eax
        lea eax, [rcx + 3]
        and eax, 2147483644
        test rdi, rdi
        cmove r15d, eax
        cmp r15d, ecx
        setge al
        cmp r15d, 65536
        setl cl
        test al, cl
        jne sdl_LBB14_7
        lea rax, [sdl_L_str_15]
        jmp sdl_LBB14_4
sdl_LBB14_7:
        mov dword[rbp - 60], esi
        xor r8d, r8d
        mov ecx, 0
        mov r10d, 0
        mov r11d, 0
        cmp r13d, 9
        jb sdl_LBB14_11
        mov r8d, dword[rbp + 32]
        mov ecx, dword[rbp + 24]
        mov r10d, dword[rbp + 16]
        mov eax, r10d
        or eax, r9d
        or eax, ecx
        je sdl_LBB14_10
        mov r11d, r9d
        jmp sdl_LBB14_11
sdl_LBB14_10:
        cmp r13d, 16
        mov eax, 63488
        mov ecx, 16711680
        cmove ecx, eax
        mov eax, 2016
        mov esi, 65280
        cmove esi, eax
        cmp r13d, 15
        mov r11d, 31744
        cmovne r11d, ecx
        mov r10d, 992
        cmovne r10d, esi
        cmp r13d, 17
        push 31
        pop rax
        mov ecx, 255
        cmovb ecx, eax
sdl_LBB14_11:
        mov dword[rbp - 64], r11d
        mov dword[rbp - 52], r10d
        mov dword[rbp - 48], ecx
        mov dword[rbp - 44], r8d
        mov eax, r15d
        mov dword[rbp - 56], edx
        mov edx, edx
        imul rdx, rax
        mov eax, 1144
        add rdx, rax
        mov qword[rbp - 72], rdi
        test rdi, rdi
        cmovne rdx, rax
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        jle sdl_LBB14_12
        mov r12, rax
        mov byte[rax + 64], r13b
        mov byte[rax + 65], bl
        mov edi, dword[rbp - 64]
        mov dword[rax + 76], edi
        mov r8d, dword[rbp - 52]
        mov dword[rax + 80], r8d
        mov edx, dword[rbp - 48]
        mov dword[rax + 84], edx
        mov esi, dword[rbp - 44]
        mov dword[rax + 88], esi
        mov byte[rax + 96], -1
        mov ecx, edx
        or ecx, esi
        mov eax, ecx
        or eax, r8d
        test eax, edi
        jne sdl_LBB14_20
        and ecx, r8d
        and edx, esi
        or edx, ecx
        jne sdl_LBB14_20
        or eax, edi
        mov ecx, dword[rbp - 60]
        and cl, 120
        shr rax, cl
        test rax, rax
        je sdl_LBB14_16
sdl_LBB14_20:
        xor ebx, ebx
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        lea rax, [sdl_L_str_17]
        mov qword[video+2344], rax
        jmp sdl_LBB14_25
sdl_LBB14_12:
        lea rax, [sdl_L_str_16]
sdl_LBB14_4:
        mov qword[video+2344], rax
        xor ebx, ebx
sdl_LBB14_25:
        mov rax, rbx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB14_16:
        lea rsi, [r12 + 70]
        lea rdx, [r12 + 66]
        call channel
        mov edi, dword[rbp - 52]
        test eax, eax
        je sdl_LBB14_20
        lea rsi, [r12 + 71]
        lea rdx, [r12 + 67]
        call channel
        mov edi, dword[rbp - 48]
        test eax, eax
        je sdl_LBB14_20
        lea rsi, [r12 + 72]
        lea rdx, [r12 + 68]
        call channel
        mov edi, dword[rbp - 44]
        test eax, eax
        je sdl_LBB14_20
        lea rsi, [r12 + 73]
        lea rdx, [r12 + 69]
        call channel
        mov edi, dword[rbp - 44]
        test eax, eax
        je sdl_LBB14_20
        lea rax, [r12 + 56]
        cmp r13d, 8
        ja sdl_LBB14_24
        lea rdx, [r12 + 104]
        push 1
        pop rsi
        mov ecx, r13d
        shl esi, cl
        lea rcx, [r12 + 120]
        and dword[r12 + 108], 0
        mov qword[r12 + 56], rdx
        mov dword[r12 + 104], esi
        mov qword[r12 + 112], rcx
        cmp r13d, 1
        jne sdl_LBB14_24
        mov dword[rcx], 16777215
sdl_LBB14_24:
        xor ecx, ecx
        test edi, edi
        setne cl
        shl ecx, 16
        mov rdx, r12
        add rdx, 1144
        mov rsi, qword[rbp - 72]
        test rsi, rsi
        cmovne rdx, rsi
        mov dword[r12], ecx
        and dword[r12 + 4], 0
        mov qword[r12 + 8], rax
        mov dword[r12 + 16], r14d
        mov eax, dword[rbp - 56]
        mov dword[r12 + 20], eax
        mov word[r12 + 24], r15w
        and dword[r12 + 26], 0
        and word[r12 + 30], 0
        mov qword[r12 + 32], rdx
        and dword[r12 + 40], 0
        mov word[r12 + 44], r14w
        mov word[r12 + 46], ax
        and qword[r12 + 48], 0
        mov rbx, r12
        jmp sdl_LBB14_25
SDL_CreateRGBSurfaceFrom:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je sdl_LBB15_1
        pop rbp
        jmp new_surface
sdl_LBB15_1:
        lea rax, [sdl_L_str_9]
        mov qword[video+2344], rax
        xor eax, eax
        pop rbp
        ret
SDL_FreeSurface:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        sete al
        lea rcx, [video]
        cmp rdi, rcx
        sete cl
        or cl, al
        jne sdl_LBB16_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp sdl_sys
sdl_LBB16_1:
        pop rbp
        ret
SDL_MapRGBA:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, r8d
        mov r14, rdi
        call SDL_MapRGB
        mov cl, byte[r14 + 13]
        mov dl, byte[r14 + 17]
        mov esi, dword[r14 + 32]
        shr ebx, cl
        mov ecx, edx
        shl ebx, cl
        not esi
        and eax, esi
        or eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
SDL_GetRGB:
        mov r9, rcx
        mov r10, rdx
        mov rax, qword[rsi]
        test rax, rax
        je sdl_LBB18_2
        push rbp
        mov rbp, rsp
        mov rcx, qword[rax + 8]
        mov eax, dword[rax]
        dec eax
        and eax, edi
        mov dl, byte[rcx + 4*rax]
        mov sil, byte[rcx + 4*rax + 1]
        mov al, byte[rcx + 4*rax + 2]
        mov byte[r10], dl
        mov byte[r9], sil
        pop rbp
        jmp sdl_LBB18_11
sdl_LBB18_2:
        mov r11d, dword[rsi + 20]
        test r11d, r11d
        je sdl_LBB18_3
        mov cl, byte[rsi + 14]
        mov eax, r11d
        and eax, edi
        shr eax, cl
        imul eax, eax, 255
        shr r11d, cl
        xor edx, edx
        div r11d
        jmp sdl_LBB18_5
sdl_LBB18_3:
        xor eax, eax
sdl_LBB18_5:
        mov byte[r10], al
        mov r10d, dword[rsi + 24]
        test r10d, r10d
        je sdl_LBB18_6
        mov cl, byte[rsi + 15]
        mov eax, r10d
        and eax, edi
        shr eax, cl
        imul eax, eax, 255
        shr r10d, cl
        xor edx, edx
        div r10d
        jmp sdl_LBB18_8
sdl_LBB18_6:
        xor eax, eax
sdl_LBB18_8:
        mov byte[r9], al
        mov r9d, dword[rsi + 28]
        test r9d, r9d
        je sdl_LBB18_9
        mov cl, byte[rsi + 16]
        and edi, r9d
        shr edi, cl
        imul eax, edi, 255
        shr r9d, cl
        xor edx, edx
        div r9d
        jmp sdl_LBB18_11
sdl_LBB18_9:
        xor eax, eax
sdl_LBB18_11:
        mov byte[r8], al
        ret
SDL_GetRGBA:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, r9
        mov r15, rsi
        mov r14d, edi
        call SDL_GetRGB
        mov esi, dword[r15 + 32]
        test esi, esi
        je sdl_LBB19_1
        mov cl, byte[r15 + 17]
        and r14d, esi
        shr r14d, cl
        imul eax, r14d, 255
        shr esi, cl
        xor edx, edx
        div esi
        jmp sdl_LBB19_3
sdl_LBB19_1:
        mov al, -1
sdl_LBB19_3:
        mov byte[rbx], al
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
SDL_SetClipRect:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        test rdi, rdi
        je sdl_LBB20_6
        mov rcx, rsi
        mov r14, rdi
        movzx esi, word[rdi + 16]
        movzx eax, word[rdi + 20]
        test rcx, rcx
        je sdl_LBB20_3
        mov rdi, qword[rcx]
        shl rax, 48
        shl rsi, 32
        or rsi, rax
        call intersect
        mov qword[r14 + 40], rax
        mov rsi, rax
        shr rsi, 32
        shr rax, 48
        jmp sdl_LBB20_4
sdl_LBB20_3:
        and dword[r14 + 40], 0
        mov word[r14 + 44], si
        mov word[r14 + 46], ax
sdl_LBB20_4:
        test si, si
        je sdl_LBB20_6
        xor ebx, ebx
        test ax, ax
        setne bl
sdl_LBB20_6:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
intersect:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        shr rdx, 32
        mov r9, rsi
        shr r9, 32
        movsx r8d, di
        movsx eax, si
        mov ecx, 65535
        and edx, ecx
        add edx, r8d
        and r9d, ecx
        add r9d, eax
        cmp edx, r9d
        cmovl r9d, edx
        cmp r8d, eax
        cmovg eax, r8d
        mov edx, r9d
        sub edx, eax
        and edx, ecx
        xor r8d, r8d
        cmp r9d, eax
        cmovle edx, r8d
        mov r9, rdi
        shr r9, 48
        mov r10, rsi
        shr r10, 48
        sar edi, 16
        sar esi, 16
        add r9d, edi
        add r10d, esi
        cmp r9d, r10d
        cmovl r10d, r9d
        cmp edi, esi
        cmovg esi, edi
        sub r10d, esi
        cmovle r10d, r8d
        shl r10, 48
        shl rdx, 32
        or rdx, r10
        shl esi, 16
        or rsi, rdx
        and eax, ecx
        or rax, rsi
        pop rbp
        ret
SDL_GetClipRect:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        sete al
        test rsi, rsi
        sete cl
        or cl, al
        jne sdl_LBB22_2
        mov rax, qword[rdi + 40]
        mov qword[rsi], rax
sdl_LBB22_2:
        pop rbp
        ret
SDL_SetColorKey:
        test rdi, rdi
        je sdl_LBB23_1
        push rbp
        mov rbp, rsp
        mov eax, -4097
        and eax, dword[rdi]
        and esi, 4096
        or esi, eax
        mov dword[rdi], esi
        mov rax, qword[rdi + 8]
        mov dword[rax + 36], edx
        xor eax, eax
        pop rbp
        ret
sdl_LBB23_1:
        lea rax, [sdl_L_str_8]
        mov qword[video+2344], rax
        push -1
        pop rax
        ret
SDL_SetAlpha:
        test rdi, rdi
        je sdl_LBB24_1
        push rbp
        mov rbp, rsp
        mov eax, -65537
        and eax, dword[rdi]
        and esi, 65536
        or esi, eax
        mov dword[rdi], esi
        mov rax, qword[rdi + 8]
        mov byte[rax + 40], dl
        xor eax, eax
        pop rbp
        ret
sdl_LBB24_1:
        lea rax, [sdl_L_str_8]
        mov qword[video+2344], rax
        push -1
        pop rax
        ret
SDL_FillRect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je sdl_LBB25_2
        mov r14, rdi
        cmp qword[rdi + 32], 0
        je sdl_LBB25_2
        mov ebx, edx
        mov r15, rsi
        test rsi, rsi
        je sdl_LBB25_5
        mov rdi, qword[r15]
        mov rsi, qword[r14 + 40]
        call intersect
        mov edx, eax
        shr edx, 16
        mov rcx, rax
        shr rcx, 32
        mov qword[r15], rax
        mov rsi, rax
        shr rsi, 48
        jmp sdl_LBB25_7
sdl_LBB25_2:
        lea rax, [sdl_L_str_8]
        mov qword[video+2344], rax
        push -1
        pop rax
        jmp sdl_LBB25_3
sdl_LBB25_5:
        movzx eax, word[r14 + 40]
        movzx edx, word[r14 + 42]
        movzx ecx, word[r14 + 44]
        movzx esi, word[r14 + 46]
sdl_LBB25_7:
        movsx r15d, dx
        movzx edx, si
        add edx, r15d
        mov dword[rbp - 48], edx
        cwde
        movzx r13d, cx
        mov dword[rbp - 44], eax
        add r13d, eax
sdl_LBB25_8:
        cmp r15d, dword[rbp - 48]
        jge sdl_LBB25_9
        mov r12d, dword[rbp - 44]
sdl_LBB25_11:
        cmp r12d, r13d
        jge sdl_LBB25_12
        mov rdi, r14
        mov esi, r12d
        mov edx, r15d
        mov ecx, ebx
        call write_pixel
        inc r12d
        jmp sdl_LBB25_11
sdl_LBB25_12:
        inc r15d
        jmp sdl_LBB25_8
sdl_LBB25_9:
        xor eax, eax
sdl_LBB25_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
write_pixel:
        push rbp
        mov rbp, rsp
        mov eax, ecx
        mov ecx, esi
        movzx esi, word[rdi + 24]
        imul esi, edx
        movsxd rdx, esi
        add rdx, qword[rdi + 32]
        mov rsi, qword[rdi + 8]
        cmp byte[rsi + 8], 1
        jne sdl_LBB26_3
        mov esi, ecx
        sar esi, 3
        movsxd rsi, esi
        mov dil, byte[rdx + rsi]
        and cl, 7
        mov r8d, 128
        shr r8d, cl
        mov r9d, -129
        sar r9d, cl
        or r8b, dil
        and r9b, dil
        test al, 1
        movzx eax, r9b
        movzx ecx, r8b
        cmove ecx, eax
        mov byte[rdx + rsi], cl
sdl_LBB26_2:
        pop rbp
        ret
sdl_LBB26_3:
        movzx esi, byte[rsi + 9]
        imul ecx, esi
        movsxd rcx, ecx
        add rdx, rcx
        shl esi, 3
        xor ecx, ecx
sdl_LBB26_4:
        cmp rsi, rcx
        je sdl_LBB26_2
        mov edi, eax
        shr edi, cl
        mov byte[rdx], dil
        inc rdx
        add rcx, 8
        jmp sdl_LBB26_4
SDL_BlitSurface:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov r12, rcx
        test rdi, rdi
        sete al
        mov qword[rbp - 64], rdx
        test rdx, rdx
        sete cl
        or cl, al
        jne sdl_LBB27_5
        cmp qword[rdi + 32], 0
        je sdl_LBB27_5
        mov rax, qword[rbp - 64]
        cmp qword[rax + 32], 0
        je sdl_LBB27_5
        cmp dword[rdi + 48], 0
        jne sdl_LBB27_5
        mov rax, qword[rbp - 64]
        cmp dword[rax + 48], 0
        je sdl_LBB27_7
sdl_LBB27_5:
        lea rax, [sdl_L_str_10]
        mov qword[video+2344], rax
        push -1
        pop rsi
sdl_LBB27_6:
        mov eax, esi
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB27_7:
        test rsi, rsi
        je sdl_LBB27_9
        movzx eax, word[rsi]
        movzx r14d, word[rsi + 2]
        movzx ecx, word[rsi + 4]
        movzx edx, word[rsi + 6]
        jmp sdl_LBB27_10
sdl_LBB27_9:
        movzx ecx, word[rdi + 16]
        movzx edx, word[rdi + 20]
        xor eax, eax
        xor r14d, r14d
sdl_LBB27_10:
        test r12, r12
        je sdl_LBB27_11
        movsx r13d, word[r12]
        movsx esi, word[r12 + 2]
        mov dword[rbp - 68], esi
        jmp sdl_LBB27_13
sdl_LBB27_11:
        xor r13d, r13d
        mov dword[rbp - 68], 0
sdl_LBB27_13:
        movzx esi, word[rdi + 16]
        mov qword[rbp - 112], rdi
        mov r8d, dword[rdi + 20]
        movzx edx, dx
        shl rdx, 48
        movzx ecx, cx
        shl rcx, 32
        or rcx, rdx
        mov edx, r14d
        shl edx, 16
        or rdx, rcx
        movzx r15d, ax
        lea rdi, [r15 + rdx]
        shl r8, 48
        shl rsi, 32
        or rsi, r8
        call intersect
        movsx ebx, ax
        movsx ecx, r15w
        mov r15d, ebx
        sub r15d, ecx
        add r15d, r13d
        mov rcx, qword[rbp - 64]
        cmp r15d, dword[rcx + 16]
        jge sdl_LBB27_17
        mov rcx, rax
        shr rcx, 48
        je sdl_LBB27_17
        mov rcx, 281470681743360
        and rcx, rax
        je sdl_LBB27_17
        mov r13d, eax
        sar r13d, 16
        movsx ecx, r14w
        mov r14d, r13d
        sub r14d, ecx
        add r14d, dword[rbp - 68]
        mov rcx, qword[rbp - 64]
        cmp r14d, dword[rcx + 20]
        jge sdl_LBB27_17
        mov rcx, -4294967296
        and rax, rcx
        mov ecx, r14d
        shl ecx, 16
        or rcx, rax
        movzx edi, r15w
        or rdi, rcx
        mov rax, qword[rbp - 64]
        mov rsi, qword[rax + 40]
        call intersect
        mov edx, eax
        shr edx, 16
        mov rcx, rax
        shr rcx, 32
        mov rsi, rax
        shr rsi, 48
        test r12, r12
        je sdl_LBB27_22
        mov word[r12], ax
        mov word[r12 + 2], dx
        mov word[r12 + 4], cx
        mov word[r12 + 6], si
sdl_LBB27_22:
        mov qword[rbp - 136], rsi
        test cx, cx
        setne sil
        mov rdi, 281474976710655
        cmp rax, rdi
        seta dil
        and dil, sil
        xor esi, esi
        cmp dil, 1
        jne sdl_LBB27_6
        cwde
        sub ebx, r15d
        mov qword[rbp - 96], rax
        add eax, ebx
        mov qword[rbp - 144], rax
        movsx eax, dx
        sub r13d, r14d
        mov qword[rbp - 128], rax
        add eax, r13d
        mov qword[rbp - 120], rax
        mov rdx, qword[rbp - 112]
        cmp rdx, qword[rbp - 64]
        sete al
        test r13d, r13d
        sets sil
        and sil, al
        mov byte[rbp - 44], sil
        movzx ecx, cx
        test ebx, ebx
        mov rbx, rdx
        sets dl
        and dl, al
        mov byte[rbp - 45], dl
        dec ecx
        mov dword[rbp - 76], ecx
        xor esi, esi
        xor ecx, ecx
sdl_LBB27_24:
        mov rax, qword[rbp - 136]
        cmp ecx, eax
        je sdl_LBB27_6
        mov edx, ecx
        not edx
        add edx, eax
        cmp byte[rbp - 44], 0
        mov dword[rbp - 80], ecx
        cmove edx, ecx
        mov rax, qword[rbp - 120]
        lea r12d, [rdx + rax]
        add edx, dword[rbp - 128]
        mov qword[rbp - 104], rdx
        xor eax, eax
        mov r14d, dword[rbp - 76]
        mov dword[rbp - 72], r12d
sdl_LBB27_26:
        cmp r14d, -1
        je sdl_LBB27_27
        cmp byte[rbp - 45], 0
        mov dword[rbp - 68], eax
        mov r15d, eax
        cmovne r15d, r14d
        mov rax, qword[rbp - 144]
        lea esi, [r15 + rax]
        mov rdi, rbx
        mov edx, r12d
        call read_pixel
        mov r13d, dword[rbx]
        bt r13d, 12
        mov rbx, qword[rbx + 8]
        jae sdl_LBB27_30
        cmp eax, dword[rbx + 36]
        je sdl_LBB27_37
sdl_LBB27_30:
        mov rcx, qword[rbp - 64]
        mov rsi, qword[rcx + 8]
        cmp rbx, rsi
        sete cl
        bt r13d, 16
        setae dl
        test dl, cl
        jne sdl_LBB27_36
        mov qword[rbp - 88], rsi
        mov edi, eax
        mov rsi, rbx
        lea rdx, [rbp - 43]
        lea rcx, [rbp - 42]
        lea r8, [rbp - 41]
        lea r12, [rbp - 49]
        mov r9, r12
        call SDL_GetRGBA
        bt r13d, 16
        jb sdl_LBB27_33
        mov cl, byte[rbp - 43]
        mov dil, byte[rbp - 42]
        mov al, byte[rbp - 41]
        mov r13, qword[rbp - 88]
        jmp sdl_LBB27_35
sdl_LBB27_33:
        lea rax, [rbx + 40]
        cmp dword[rbx + 32], 0
        cmovne rax, r12
        movzx ebx, byte[rax]
        test ebx, ebx
        je sdl_LBB27_38
        mov rax, qword[rbp - 96]
        lea esi, [r15 + rax]
        mov rdi, qword[rbp - 64]
        mov rdx, qword[rbp - 104]
        call read_pixel
        mov edi, eax
        mov r13, qword[rbp - 88]
        mov rsi, r13
        lea rdx, [rbp - 48]
        lea rcx, [rbp - 47]
        lea r8, [rbp - 46]
        mov r9, r12
        call SDL_GetRGBA
        movzx eax, byte[rbp - 43]
        movzx ecx, byte[rbp - 48]
        imul eax, ebx
        mov esi, ebx
        mov r8d, 255
        xor esi, r8d
        imul ecx, esi
        add eax, ecx
        add eax, 127
        xor edx, edx
        div r8d
        mov ecx, eax
        movzx eax, byte[rbp - 42]
        movzx edx, byte[rbp - 47]
        imul eax, ebx
        imul edx, esi
        add eax, edx
        add eax, 127
        xor edx, edx
        div r8d
        mov edi, eax
        movzx eax, byte[rbp - 41]
        movzx edx, byte[rbp - 46]
        imul eax, ebx
        imul edx, esi
        add eax, edx
        add eax, 127
        xor edx, edx
        div r8d
sdl_LBB27_35:
        movzx r8d, byte[rbp - 49]
        movzx esi, cl
        movzx edx, dil
        movzx ecx, al
        mov rdi, r13
        call SDL_MapRGBA
        mov r12d, dword[rbp - 72]
sdl_LBB27_36:
        add r15d, dword[rbp - 96]
        mov rdi, qword[rbp - 64]
        mov esi, r15d
        mov rdx, qword[rbp - 104]
        mov ecx, eax
        call write_pixel
sdl_LBB27_37:
        mov eax, dword[rbp - 68]
        inc eax
        dec r14d
        mov rbx, qword[rbp - 112]
        jmp sdl_LBB27_26
sdl_LBB27_38:
        mov r12d, dword[rbp - 72]
        jmp sdl_LBB27_37
sdl_LBB27_27:
        mov ecx, dword[rbp - 80]
        inc ecx
        xor esi, esi
        jmp sdl_LBB27_24
sdl_LBB27_17:
        test r12, r12
        je sdl_LBB27_18
        and dword[r12 + 4], 0
sdl_LBB27_18:
        xor esi, esi
        jmp sdl_LBB27_6
read_pixel:
        movzx eax, word[rdi + 24]
        imul eax, edx
        movsxd rdx, eax
        add rdx, qword[rdi + 32]
        mov rax, qword[rdi + 8]
        cmp byte[rax + 8], 1
        jne sdl_LBB28_2
        mov eax, esi
        sar eax, 3
        cdqe
        movzx ecx, byte[rdx + rax]
        not sil
        movzx edx, sil
        and edx, 7
        xor eax, eax
        bt ecx, edx
        setb al
        ret
sdl_LBB28_2:
        push rbp
        mov rbp, rsp
        movzx edi, byte[rax + 9]
        imul esi, edi
        movsxd rax, esi
        add rdx, rax
        shl edi, 3
        xor ecx, ecx
        xor eax, eax
sdl_LBB28_3:
        cmp rdi, rcx
        je sdl_LBB28_4
        movzx esi, byte[rdx]
        shl esi, cl
        or eax, esi
        inc rdx
        add rcx, 8
        jmp sdl_LBB28_3
sdl_LBB28_4:
        pop rbp
        ret
SDL_UpdateRects:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je sdl_LBB29_10
        lea r15, [video]
        mov rax, qword[video+32]
        test rax, rax
        cmovne rax, r15
        test esi, esi
        jle sdl_LBB29_10
        test rdx, rdx
        je sdl_LBB29_10
        mov rbx, rdi
        cmp rdi, rax
        jne sdl_LBB29_10
        cmp dword[rbx + 48], 0
        je sdl_LBB29_5
sdl_LBB29_10:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB29_5:
        cmp dword[video+2184], 0
        je sdl_LBB29_6
        mov rdi, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp SDL_Flip
sdl_LBB29_6:
        mov eax, esi
        mov qword[rbp - 56], rax
        xor r13d, r13d
        mov qword[rbp - 48], rdx
sdl_LBB29_7:
        cmp r13, qword[rbp - 56]
        je sdl_LBB29_8
        movzx esi, word[rbx + 16]
        mov eax, dword[rbx + 20]
        mov rdi, qword[rdx + 8*r13]
        shl rax, 48
        shl rsi, 32
        or rsi, rax
        call intersect
        mov rcx, rax
        mov edx, eax
        movsx esi, ax
        movsx r12, ax
        mov rdi, rax
        shr rdi, 32
        shr rcx, 48
        sar edx, 16
        add ecx, edx
        mov rax, qword[video+2168]
        movzx edi, di
        add edi, esi
        movsxd rdi, edi
        lea r8, [4*r12]
sdl_LBB29_12:
        cmp edx, ecx
        je sdl_LBB29_13
        movzx esi, word[rbx + 24]
        imul esi, edx
        movsxd r9, esi
        add r9, qword[rbx + 32]
        mov esi, dword[rbx + 16]
        imul esi, edx
        movsxd rsi, esi
        lea r10, [rax + 4*rsi]
        mov r11, r8
        mov rsi, r12
sdl_LBB29_15:
        cmp rsi, rdi
        jge sdl_LBB29_16
        mov r14, qword[rbx + 8]
        cmp qword[r14], 0
        je sdl_LBB29_19
        movzx r14d, byte[r9 + rsi]
        lea r14, [r15 + 4*r14]
        add r14, 1144
        jmp sdl_LBB29_20
sdl_LBB29_19:
        lea r14, [r9 + r11]
sdl_LBB29_20:
        mov r14d, dword[r14]
        mov dword[r10 + 4*rsi], r14d
        inc rsi
        add r11, 4
        jmp sdl_LBB29_15
sdl_LBB29_16:
        inc edx
        jmp sdl_LBB29_12
sdl_LBB29_13:
        inc r13
        mov rdx, qword[rbp - 48]
        jmp sdl_LBB29_7
sdl_LBB29_8:
        mov rsi, qword[video+2168]
        movsxd r8, dword[rbx + 16]
        movsxd r9, dword[rbx + 20]
        push 1
        pop rdi
        mov edx, 192
        mov ecx, 224
        call sdl_sys
        test rax, rax
        jns sdl_LBB29_10
        lea rax, [sdl_L_str_13]
        mov qword[video+2344], rax
        jmp sdl_LBB29_10
SDL_UpdateRect:
        test rdi, rdi
        sete r9b
        mov eax, edx
        or eax, esi
        sets r10b
        or r10b, r9b
        jne sdl_LBB30_5
        mov r9d, dword[rdi + 16]
        sub r9d, esi
        jle sdl_LBB30_5
        mov r10d, dword[rdi + 20]
        sub r10d, edx
        jle sdl_LBB30_5
        or eax, ecx
        or eax, r8d
        je SDL_Flip
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea eax, [rcx - 1]
        lea r11d, [r8 - 1]
        cmp eax, r9d
        cmovb r9d, ecx
        cmp r11d, r10d
        lea rax, [rbp - 8]
        mov word[rax], si
        mov word[rax + 2], dx
        mov word[rax + 4], r9w
        cmovb r10d, r8d
        mov word[rax + 6], r10w
        push 1
        pop rsi
        mov rdx, rax
        call SDL_UpdateRects
        add rsp, 16
        pop rbp
sdl_LBB30_5:
        ret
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
        jne sdl_LBB31_15
        mov rax, qword[rdi + 8]
        mov rax, qword[rax]
        test rax, rax
        sete r9b
        mov r10d, r8d
        or r10d, ecx
        sets r10b
        or r10b, r9b
        jne sdl_LBB31_15
        mov eax, dword[rax]
        sub eax, ecx
        jle sdl_LBB31_15
        cmp r8d, eax
        mov r10d, eax
        cmovl r10d, r8d
        lea r11, [video]
        mov r9d, esi
        and r9d, -3
        cmp rdi, r11
        cmove r9d, esi
        movsxd rbx, ecx
        xor ecx, ecx
        test r10d, r10d
        cmovle r10d, ecx
        lea rsi, [4*rbx + 3]
        lea r11, [r11 + 4*rbx]
        add r11, 1144
sdl_LBB31_4:
        cmp r10, rcx
        je sdl_LBB31_5
        mov bl, byte[rdx + 4*rcx]
        mov r14b, byte[rdx + 4*rcx + 1]
        mov r15b, byte[rdx + 4*rcx + 2]
        test r9b, 1
        je sdl_LBB31_11
        mov r12b, byte[rdx + 4*rcx + 3]
        mov r13, qword[rdi + 8]
        mov r13, qword[r13]
        mov r13, qword[r13 + 8]
        add r13, rsi
        mov byte[r13 + 4*rcx - 3], bl
        mov byte[r13 + 4*rcx - 2], r14b
        mov byte[r13 + 4*rcx - 1], r15b
        mov byte[r13 + 4*rcx], r12b
sdl_LBB31_11:
        test r9b, 2
        je sdl_LBB31_13
        movzx ebx, bl
        movzx r14d, r14b
        movzx r15d, r15b
        shl ebx, 16
        shl r14d, 8
        or r14d, ebx
        or r14d, r15d
        mov dword[r11 + 4*rcx], r14d
sdl_LBB31_13:
        inc rcx
        jmp sdl_LBB31_4
sdl_LBB31_5:
        xor ebx, ebx
        cmp r8d, eax
        setle r14b
        test r9b, 2
        je sdl_LBB31_14
        cmp dword[rdi + 48], 0
        jne sdl_LBB31_14
        call SDL_Flip
        test eax, eax
        js sdl_LBB31_8
sdl_LBB31_14:
        mov bl, r14b
sdl_LBB31_15:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB31_8:
        xor ebx, ebx
        jmp sdl_LBB31_15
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
        je sdl_LBB33_2
        mov dword[rdi], 323
sdl_LBB33_2:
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
        je sdl_LBB35_2
        mov eax, dword[input]
        mov dword[rdi], eax
sdl_LBB35_2:
        test rsi, rsi
        je sdl_LBB35_4
        mov eax, dword[input+4]
        mov dword[rsi], eax
sdl_LBB35_4:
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
        cmp dword[video+2188], 0
        je sdl_LBB37_1
        mov r13d, esi
        mov qword[rbp - 56], rdi
        mov eax, dword[input+16]
        push 15
        pop r15
        lea r12, [input]
        push 1
        pop rbx
        mov dword[rbp - 44], esi
sdl_LBB37_3:
        movsxd rcx, dword[input+12]
        cmp ecx, eax
        jne sdl_LBB37_60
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
        js sdl_LBB37_5
        mov r14, rax
        test r14b, 16
        je sdl_LBB37_8
        movsxd rax, dword[input+16]
        lea ecx, [rax + 1]
        mov dword[input+16], ecx
        imul rax, rax, 20
        mov byte[rax + r12 + 348], 12
sdl_LBB37_8:
        test r14b, 1
        je sdl_LBB37_34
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
        jne sdl_LBB37_34
        mov edi, edx
        and edi, 128
        mov esi, edi
        shr esi, 7
        xor esi, 1
        mov r8d, edx
        and r8d, 383
        cmp r8d, 285
        je sdl_LBB37_11
        cmp r8d, 312
        jne sdl_LBB37_14
        mov r8d, 307
        jmp sdl_LBB37_32
sdl_LBB37_11:
        mov r8d, 305
sdl_LBB37_32:
        movsxd r9, r8d
        mov byte[r9 + r12 + 24], sil
sdl_LBB37_33:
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
sdl_LBB37_34:
        bt r14d, 11
        jae sdl_LBB37_36
        movsxd rax, dword[input+16]
        lea ecx, [rax + 1]
        mov dword[input+16], ecx
        imul rax, rax, 20
        mov byte[rax + r12 + 348], 17
sdl_LBB37_36:
        test r14d, 67108870
        jne sdl_LBB37_38
        cmp dword[input+8], 0
        je sdl_LBB37_57
sdl_LBB37_38:
        cmp dword[video+2184], 0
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
        je sdl_LBB37_51
        movzx eax, di
        shr edi, 16
        sub edi, dword[video+2200]
        xor ecx, ecx
        sub eax, dword[video+2196]
        mov esi, 0
        js sdl_LBB37_43
        mov r8d, dword[video+2204]
        mov esi, dword[video+16]
        cmp eax, r8d
        jge sdl_LBB37_41
        imul esi, eax
        mov eax, esi
        cdq
        idiv r8d
        mov esi, eax
        jmp sdl_LBB37_43
sdl_LBB37_41:
        dec esi
sdl_LBB37_43:
        test edi, edi
        js sdl_LBB37_47
        mov r8d, dword[video+2208]
        mov ecx, dword[video+20]
        cmp edi, r8d
        jge sdl_LBB37_45
        imul ecx, edi
        mov eax, ecx
        cdq
        idiv r8d
        mov ecx, eax
        jmp sdl_LBB37_47
sdl_LBB37_45:
        dec ecx
sdl_LBB37_47:
        mov eax, esi
        mov edx, dword[input+4]
        sub eax, dword[input]
        jne sdl_LBB37_49
        cmp ecx, edx
        je sdl_LBB37_50
sdl_LBB37_49:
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
sdl_LBB37_50:
        mov dword[input], esi
        mov dword[input+4], ecx
sdl_LBB37_51:
        xor eax, eax
sdl_LBB37_52:
        cmp eax, 3
        je sdl_LBB37_56
        mov ecx, dword[input+8]
        xor ecx, ebx
        lea r13d, [rax + 1]
        bt ecx, eax
        jae sdl_LBB37_55
        xor esi, esi
        bt ebx, eax
        setb sil
        mov edi, r13d
        call button
sdl_LBB37_55:
        mov eax, r13d
        jmp sdl_LBB37_52
sdl_LBB37_56:
        mov dword[input+8], ebx
        push 1
        pop rbx
        mov r13d, dword[rbp - 44]
sdl_LBB37_57:
        test r14b, 8
        je sdl_LBB37_59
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
sdl_LBB37_59:
        mov eax, dword[input+16]
        mov ecx, eax
        or ecx, r13d
        je sdl_LBB37_1
        jmp sdl_LBB37_3
sdl_LBB37_14:
        mov r8d, edx
        and r8d, 127
        cmp r8d, 29
        je sdl_LBB37_15
        cmp r8d, 56
        je sdl_LBB37_20
        cmp r8d, 54
        je sdl_LBB37_31
        cmp r8d, 42
        jne sdl_LBB37_21
        mov r8d, 304
        jmp sdl_LBB37_32
sdl_LBB37_20:
        mov r8d, 308
        jmp sdl_LBB37_32
sdl_LBB37_31:
        mov r8d, 303
        jmp sdl_LBB37_32
sdl_LBB37_15:
        mov r8d, 306
        jmp sdl_LBB37_32
sdl_LBB37_21:
        lea r9d, [r8 - 59]
        cmp r9d, 9
        ja sdl_LBB37_23
        add r8d, 223
        jmp sdl_LBB37_32
sdl_LBB37_23:
        lea r9d, [r8 - 71]
        cmp r9d, 12
        ja sdl_LBB37_25
        mov r8d, r9d
        lea r9, [key_symbol.arrows]
        mov r8d, dword[r9 + 4*r8]
sdl_LBB37_30:
        test r8d, r8d
        jne sdl_LBB37_32
        jmp sdl_LBB37_28
sdl_LBB37_25:
        lea r9d, [r8 - 87]
        cmp r9d, 1
        ja sdl_LBB37_27
        add r8d, 205
        jmp sdl_LBB37_32
sdl_LBB37_27:
        cmp r8d, 58
        ja sdl_LBB37_28
        mov r8d, edx
        and r8d, 127
        lea r9, [key_symbol.ascii]
        movsx r8d, byte[r8 + r9]
        jmp sdl_LBB37_30
sdl_LBB37_28:
        xor r8d, r8d
        jmp sdl_LBB37_33
sdl_LBB37_60:
        mov rax, qword[rbp - 56]
        test rax, rax
        je sdl_LBB37_62
        mov rdx, rax
        lea eax, [rcx + 1]
        mov dword[input+12], eax
        imul rax, rcx, 20
        mov ecx, dword[rax + r12 + 364]
        mov dword[rdx + 16], ecx
        movups xmm0, dqword[rax + r12 + 348]
        movups dqword[rdx], xmm0
        jmp sdl_LBB37_62
sdl_LBB37_5:
        lea rax, [sdl_L_str_18]
        mov qword[video+2344], rax
sdl_LBB37_1:
        xor ebx, ebx
sdl_LBB37_62:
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
LoadXBM:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, rcx
        mov r14d, edx
        mov r15d, esi
        and dword[rsp + 8], 0
        and dword[rsp], 0
        push 1
        pop rcx
        xor r12d, r12d
        xor r8d, r8d
        xor r9d, r9d
        call SDL_CreateRGBSurface
        mov rsi, rax
        test rax, rax
        je sdl_LBB39_12
        mov rdi, qword[rsi + 32]
        add r15d, 7
        push 8
        pop rcx
        mov eax, r15d
        cdq
        idiv ecx
        cdqe
        test eax, eax
        cmovg r12d, eax
        push 7
        pop rdx
sdl_LBB39_2:
        sub r14d, 1
        jb sdl_LBB39_12
        xor ecx, ecx
sdl_LBB39_4:
        cmp r12, rcx
        je sdl_LBB39_5
        mov r8b, byte[rbx + rcx]
        mov byte[rdi + rcx], r8b
        inc rcx
        jmp sdl_LBB39_4
sdl_LBB39_5:
        xor r8d, r8d
        mov r9, rdi
sdl_LBB39_6:
        cmp r8d, r12d
        je sdl_LBB39_11
        mov r11b, byte[r9]
        xor r10d, r10d
        mov ecx, edx
sdl_LBB39_8:
        test ecx, ecx
        js sdl_LBB39_10
        mov r15d, r11d
        and r15b, 1
        movzx r15d, r15b
        shl r15d, cl
        or r10b, r15b
        shr r11b, 1
        dec ecx
        jmp sdl_LBB39_8
sdl_LBB39_10:
        mov byte[r9], r10b
        inc r8d
        inc r9
        jmp sdl_LBB39_6
sdl_LBB39_11:
        movzx ecx, word[rsi + 24]
        add rdi, rcx
        add rbx, rax
        jmp sdl_LBB39_2
sdl_LBB39_12:
        mov rax, rsi
        add rsp, 16
        pop rbx
        pop r12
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
        sub rsp, 40
        push 32
        pop rdi
        call SDL_Init
        push 1
        pop r14
        test eax, eax
        js sdl_LBB40_20
        lea rdi, [sdl_L_str_19]
        call SDL_WM_SetCaption
        mov edi, 640
        mov esi, 480
        xor edx, edx
        xor ecx, ecx
        call SDL_SetVideoMode
        mov rbx, rax
        push 2
        pop rax
        test rbx, rbx
        je sdl_LBB40_2
        mov rsi, qword[rbx + 32]
        test rsi, rsi
        je sdl_LBB40_4
        inc dword[rbx + 48]
        xor edi, edi
sdl_LBB40_6:
        cmp edi, dword[rbx + 20]
        jge sdl_LBB40_11
        imul ecx, edi, 255
        xor r8d, r8d
sdl_LBB40_8:
        movzx eax, word[rbx + 24]
        cmp r8, rax
        jae sdl_LBB40_9
        mov eax, ecx
        cdq
        idiv dword[rbx + 20]
        mov byte[rsi + r8], al
        inc r8
        jmp sdl_LBB40_8
sdl_LBB40_9:
        add rsi, rax
        inc edi
        jmp sdl_LBB40_6
sdl_LBB40_11:
        mov eax, dword[rbx + 48]
        test eax, eax
        je sdl_LBB40_13
        dec eax
        mov dword[rbx + 48], eax
sdl_LBB40_13:
        mov rdi, rbx
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call SDL_UpdateRect
        lea rcx, [picture_bits]
        push 32
        pop rdx
        mov esi, edx
        call LoadXBM
        test rax, rax
        je sdl_LBB40_20
        mov r15, rax
        lea r14, [rbp - 68]
        push -2
        pop r13
        lea r12, [rbp - 48]
sdl_LBB40_15:
        mov rdi, r14
        call SDL_WaitEvent
        test eax, eax
        je sdl_LBB40_19
        movzx eax, byte[rbp - 68]
        cmp eax, 5
        je sdl_LBB40_21
        cmp eax, 2
        je sdl_LBB40_19
        cmp eax, 12
        jne sdl_LBB40_15
        jmp sdl_LBB40_19
sdl_LBB40_21:
        mov ecx, dword[r15 + 16]
        mov eax, ecx
        cdq
        idiv r13d
        add ax, word[rbp - 64]
        mov word[rbp - 48], ax
        mov esi, dword[r15 + 20]
        mov eax, esi
        cdq
        idiv r13d
        add ax, word[rbp - 62]
        mov word[rbp - 46], ax
        mov word[rbp - 44], cx
        mov word[rbp - 42], si
        mov rdi, r15
        xor esi, esi
        mov rdx, rbx
        mov rcx, r12
        call SDL_BlitSurface
        mov rdi, rbx
        push 1
        pop rsi
        mov rdx, r12
        call SDL_UpdateRects
        jmp sdl_LBB40_15
sdl_LBB40_19:
        mov rdi, r15
        call SDL_FreeSurface
        xor r14d, r14d
        jmp sdl_LBB40_20
sdl_LBB40_4:
        lea rcx, [sdl_L_str_8]
        mov qword[video+2344], rcx
sdl_LBB40_2:
        mov r14d, eax
sdl_LBB40_20:
        call SDL_Quit
        mov eax, r14d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
channel:
        push rbp
        mov rbp, rsp
        mov byte[rsi], 0
        mov byte[rdx], 8
        test edi, edi
        jne sdl_LBB41_2
        push 1
        pop rax
        jmp sdl_LBB41_8
sdl_LBB41_3:
        inc byte[rsi]
        shr edi, 1
sdl_LBB41_2:
        test dil, 1
        jne sdl_LBB41_4
        jmp sdl_LBB41_3
sdl_LBB41_5:
        mov al, byte[rdx]
        test al, al
        je sdl_LBB41_7
        dec al
        mov byte[rdx], al
        shr edi, 1
sdl_LBB41_4:
        test dil, 1
        jne sdl_LBB41_5
sdl_LBB41_7:
        xor eax, eax
        test edi, edi
        sete al
sdl_LBB41_8:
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
        db 78,111,32,112,105,120,101,108,32,100,97,116,97,0
sdl_L_str_10:
        db 73,110,118,97,108,105,100,32,111,114,32,108,111,99,107,101,100,32,115,117,114,102,97,99,101,0
sdl_L_str_11:
        db 67,97,110,110,111,116,32,112,114,101,115,101,110,116,32,115,117,114,102,97,99,101,0
sdl_L_str_12:
        db 70,117,108,108,115,99,114,101,101,110,32,117,112,100,97,116,101,32,102,97,105,108,101,100,0
sdl_L_str_13:
        db 87,105,110,100,111,119,32,117,112,100,97,116,101,32,102,97,105,108,101,100,0
sdl_L_str_14:
        db 73,110,118,97,108,105,100,32,115,111,102,116,119,97,114,101,32,115,117,114,102,97,99,101,0
sdl_L_str_15:
        db 73,110,118,97,108,105,100,32,115,117,114,102,97,99,101,32,112,105,116,99,104,0
sdl_L_str_16:
        db 67,111,117,108,100,32,110,111,116,32,97,108,108,111,99,97,116,101,32,115,111,102,116,119,97,114,101,32,115,117,114,102,97,99,101,0
sdl_L_str_17:
        db 73,110,118,97,108,105,100,32,82,71,66,32,109,97,115,107,115,0
sdl_L_str_18:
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
sdl_L_str_19:
        db 83,68,76,32,45,32,84,101,115,116,32,66,105,116,109,97,112,0
align 16
sdl_initial:
        align 16
        picture_bits = sdl_rw + ($ - sdl_initial)
        db 0,0,0,0,0,0,0,0,24,128,1,24,100,111,246,38,10,0,0,80,242,255,255,79,20,4,0,40,20,14,0,40,16,50,0,8,148,3,0,8,244,4,0,8,176,8,0,8,52,1,0,40,52,1,0,40,18,0,64,72,18,32,166,72,20,80,17,41,20,80,72,42,16,39,172,14,212,113,232,10,116,32,168,10,20,32,0,8,16,80,0,8,20,0,0,40,20,0,0,40,242,255,255,79,10,0,0,80,100,111,246,38,24,128,1,24
        db 12 dup 0
sdl_initial_end:
align 8
sdl_constructors:
sdl_constructors_end:
virtual at 0x100600000
        align 8
video:
        rb 2352
        align 16
input:
        rb 528
align 16
sdl_rw:
        rb sdl_initial_end - sdl_initial
assert $ <= 0x1007ef000
end virtual
