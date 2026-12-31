; Generated native x86-64 assembly.
        align 2, 0x90
_ZN12libimg_image8set_varsEv:
        push rbp
        mov rbp, rsp
        mov rsi, qword[rdi + 72]
        test rsi, rsi
        je cmm_LBB0_2
        push 10
        pop rcx
        rep movsq
cmm_LBB0_2:
        pop rbp
        ret
        align 2, 0x90
_ZN12libimg_image12convert_intoEj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, esi
        mov rbx, rdi
        mov r15, qword[rdi + 72]
        mov rdi, r15
        call _ZL9img_firstm
        test rax, rax
        je cmm_LBB1_1
        mov r13, rax
        mov qword[rbp - 48], rbx
        xor ebx, ebx
        xor r12d, r12d
cmm_LBB1_3:
        test r13, r13
        je cmm_LBB1_9
        mov rdi, r13
        xor esi, esi
        mov edx, r14d
        xor ecx, ecx
        xor r8d, r8d
        call _ZL17img_convert_layermmjmj
        test rax, rax
        je cmm_LBB1_5
        test rbx, rbx
        je cmm_LBB1_8
        mov qword[rbx + 16], rax
        mov qword[rax + 24], rbx
cmm_LBB1_8:
        mov ecx, dword[r13 + 64]
        mov dword[rax + 64], ecx
        mov ecx, dword[r13 + 68]
        mov dword[rax + 68], ecx
        cmp r15, r13
        cmove r12, rax
        mov r13, qword[r13 + 16]
        mov rbx, rax
        jmp cmm_LBB1_3
cmm_LBB1_9:
        test r12, r12
        je cmm_LBB1_1
        mov rbx, qword[rbp - 48]
        mov rdi, qword[rbx + 72]
        call _ZL11img_destroym
        mov qword[rbx + 72], r12
        push 10
        pop rcx
        mov rdi, rbx
        mov rsi, r12
        rep movsq
        mov al, 1
        jmp cmm_LBB1_11
cmm_LBB1_5:
        mov rdi, rbx
        call _ZL11img_destroym
cmm_LBB1_1:
        xor eax, eax
cmm_LBB1_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL11img_destroym:
        push rbp
        mov rbp, rsp
        call _ZL9img_firstm
        lea rcx, [_ZL8cmm_bins]
cmm_LBB2_1:
        test rax, rax
        je cmm_LBB2_3
        mov rdx, qword[rax + 16]
        mov esi, dword[rax - 16]
        mov rdi, qword[rcx + 8*rsi]
        mov qword[rax], rdi
        mov qword[rcx + 8*rsi], rax
        mov rax, rdx
        jmp cmm_LBB2_1
cmm_LBB2_3:
        pop rbp
        ret
        align 2, 0x90
_ZN12libimg_image15replace_2colorsEjjjj:
        cmp dword[rdi + 32], 3
        jne cmm_LBB3_9
        mov rax, qword[rdi + 40]
        test rax, rax
        je cmm_LBB3_9
        push rbp
        mov rbp, rsp
        xor r9d, r9d
cmm_LBB3_3:
        mov r10d, dword[rdi + 8]
        imul r10d, dword[rdi + 4]
        cmp r9, r10
        jae cmm_LBB3_8
        mov r11d, dword[rax + 4*r9]
        mov r10d, edx
        cmp r11d, esi
        je cmm_LBB3_6
        mov r10d, r8d
        cmp r11d, ecx
        jne cmm_LBB3_7
cmm_LBB3_6:
        mov dword[rax + 4*r9], r10d
cmm_LBB3_7:
        inc r9
        jmp cmm_LBB3_3
cmm_LBB3_8:
        pop rbp
cmm_LBB3_9:
        ret
        align 2, 0x90
_ZN12libimg_image13replace_colorEjj:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        mov r8d, edx
        pop rbp
        jmp _ZN12libimg_image15replace_2colorsEjjjj
        align 2, 0x90
_ZN12libimg_image4drawEiiiiii:
        push rbp
        mov rbp, rsp
        mov rdi, qword[rdi + 72]
        pop rbp
        jmp _ZL8img_drawmiiiiii
_ZL8img_drawmiiiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 64], esi
        mov dword[rbp - 60], edx
        mov dword[rbp - 56], ecx
        mov dword[rbp - 52], r8d
        mov dword[rbp - 48], r9d
        test rdi, rdi
        je cmm_LBB6_10
        mov ecx, dword[frame_w]
        mov r8d, dword[rdi + 4]
        mov qword[rbp - 88], rdi
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 48]
        lea rdx, [rbp - 56]
        call _ZL8img_clipRiS_S_jj
        mov rdx, qword[rbp - 88]
        test al, al
        je cmm_LBB6_10
        mov ecx, dword[frame_h]
        mov r8d, dword[rdx + 8]
        lea rdi, [rbp - 60]
        lea rsi, [rbp + 16]
        lea rdx, [rbp - 52]
        call _ZL8img_clipRiS_S_jj
        test al, al
        je cmm_LBB6_10
        mov eax, dword[rbp - 52]
        mov ecx, dword[rbp - 56]
        mov edx, dword[rbp - 48]
        mov dword[rbp - 72], edx
        mov edx, dword[rbp + 16]
        mov qword[rbp - 96], rdx
        mov edx, dword[rbp - 60]
        mov dword[rbp - 44], edx
        xor edx, edx
        test ecx, ecx
        cmovle ecx, edx
        mov dword[rbp - 76], ecx
        mov ecx, dword[rbp - 64]
        mov dword[rbp - 68], ecx
        test eax, eax
        cmovle eax, edx
        mov dword[rbp - 80], eax
cmm_LBB6_4:
        cmp edx, dword[rbp - 80]
        je cmm_LBB6_9
        mov rax, qword[rbp - 96]
        mov qword[rbp - 104], rdx
        lea r14d, [rax + rdx]
        mov r12, qword[frame]
        mov r15d, dword[rbp - 72]
        mov ebx, dword[rbp - 68]
        mov r13d, dword[rbp - 76]
cmm_LBB6_6:
        sub r13d, 1
        jb cmm_LBB6_7
        mov rdi, qword[rbp - 88]
        mov esi, r15d
        mov edx, r14d
        call _ZL9img_pixelPK12libimg_imagejj
        and eax, 16777215
        mov ecx, dword[frame_w]
        imul ecx, dword[rbp - 44]
        add ecx, ebx
        mov dword[r12 + 4*rcx], eax
        inc ebx
        inc r15d
        jmp cmm_LBB6_6
cmm_LBB6_7:
        mov rdx, qword[rbp - 104]
        inc edx
        inc dword[rbp - 44]
        jmp cmm_LBB6_4
cmm_LBB6_9:
        mov byte[_ZL9cmm_dirty], 1
cmm_LBB6_10:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN4_rgb10DwordToRgbEj:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov byte[rdi], al
        mov byte[rdi + 1], ah
        shr eax, 16
        mov byte[rdi + 2], al
        pop rbp
        ret
        align 2, 0x90
_ZN4_rgb6SetRgbEjjj:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 2], sil
        mov byte[rdi + 1], dl
        mov byte[rdi], cl
        pop rbp
        ret
        align 2, 0x90
_ZN4_rgb10RgbToDwordEv:
        push rbp
        mov rbp, rsp
        movzx ecx, word[rdi + 1]
        shl ecx, 8
        movzx eax, byte[rdi]
        or eax, ecx
        pop rbp
        ret
_Z9MixColorsjjj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r8d, edx
        mov eax, edi
        mov r10d, edi
        shr r10d, 8
        shr edi, 16
        mov r9d, esi
        shr r9d, 8
        mov ecx, esi
        shr ecx, 16
        mov ebx, 255
        mov r14d, 255
        sub r14d, edx
        and eax, ebx
        imul eax, edx
        xor edx, edx
        div ebx
        mov r11d, eax
        and esi, ebx
        imul esi, r14d
        mov eax, esi
        xor edx, edx
        div ebx
        mov esi, eax
        add esi, r11d
        and r10d, ebx
        imul r10d, r8d
        mov eax, r10d
        xor edx, edx
        div ebx
        mov r10d, eax
        and r9d, ebx
        imul r9d, r14d
        mov eax, r9d
        xor edx, edx
        div ebx
        mov r9d, eax
        add r9d, r10d
        and r9d, ebx
        and edi, ebx
        imul edi, r8d
        mov eax, edi
        xor edx, edx
        div ebx
        mov edi, eax
        and ecx, ebx
        imul ecx, r14d
        mov eax, ecx
        xor edx, edx
        div ebx
        add eax, edi
        shl eax, 8
        movzx eax, ax
        or eax, r9d
        shl eax, 8
        and esi, ebx
        or esi, eax
        mov eax, esi
        pop rbx
        pop r14
        pop rbp
        ret
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4248
        mov ebx, dword[_ZL2sc+20]
        mov r15d, dword[frame_w]
        test r15d, r15d
        je cmm_LBB11_2
        mov r12d, dword[frame_h]
        jmp cmm_LBB11_7
cmm_LBB11_2:
        cmp byte[_ZL12cmm_min_size], 1
        jne cmm_LBB11_62
        mov edi, 361200
        call _ZL18cmm_reserve_canvasl
        test eax, eax
        je cmm_LBB11_62
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 33817276
        mov ecx, 6553700
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB11_62
        xor eax, eax
        cmp byte[_ZL12cmm_min_size], 0
        mov r8d, 26608176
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
        js cmm_LBB11_62
        push 100
        pop rax
        mov dword[_ZL8cmm_left], eax
        mov dword[_ZL7cmm_top], eax
        mov dword[frame_w], 700
        mov dword[frame_h], 516
        mov r15d, 700
        mov r12d, 516
cmm_LBB11_7:
        lea rdx, [cmm_L_str_25]
        push 13
        pop r14
        push 35
        pop rsi
        push 21
        pop rcx
        mov rdi, r14
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, r15d
        mov ecx, r12d
        mov r8d, ebx
        call _ZL7DrawBariiiij
        push 10
        pop rdi
        push 1
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[Form], eax
        push 40
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB11_8
        mov rbx, rax
        movsx eax, bx
        mov dword[_ZL8cmm_left], eax
        sar ebx, 16
        call cmm_workarea
        shr rax, 32
        sub ebx, eax
        mov dword[_ZL7cmm_top], ebx
        jmp cmm_LBB11_10
cmm_LBB11_8:
        mov ebx, dword[_ZL7cmm_top]
cmm_LBB11_10:
        mov eax, dword[_ZL8cmm_left]
        mov dword[Form+4], eax
        mov dword[Form+8], ebx
        mov eax, dword[frame_w]
        mov dword[Form+12], eax
        mov ecx, dword[frame_h]
        mov dword[Form+16], ecx
        lea edx, [rax - 244]
        mov dword[sidebar], edx
        add eax, -288
        mov dword[area_w], eax
        add ecx, -67
        mov dword[area_h], ecx
        call _Z13select_cursorv
        push 10
        pop r14
        xor r15d, r15d
        lea r13, [top_x]
        lea r12, [top_icons]
        push 3
        pop rbx
cmm_LBB11_11:
        cmp r15, 48
        je cmm_LBB11_12
        cmp r15, 44
        mov edi, r14d
        push 30
        pop rax
        cmove edi, eax
        mov esi, dword[r15 + r13]
        mov ecx, dword[r15 + r12]
        mov edx, ebx
        xor r8d, r8d
        call _Z11icon_buttoniiiib
        inc r14d
        add r15, 4
        jmp cmm_LBB11_11
cmm_LBB11_12:
        cmp dword[Form+12], 691
        jle cmm_LBB11_14
        lea r8, [cmm_L_str_26]
        push 22
        pop rdi
        push 4
        pop rbx
        push 43
        pop r14
        mov esi, 428
        mov edx, ebx
        mov ecx, r14d
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_27]
        push 23
        pop rdi
        mov esi, 476
        mov edx, ebx
        mov ecx, r14d
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_28]
        push 21
        pop rdi
        push 46
        pop r14
        mov esi, 524
        mov edx, ebx
        mov ecx, r14d
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_29]
        push 24
        pop rdi
        mov esi, 575
        mov edx, ebx
        mov ecx, r14d
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_30]
        push 25
        pop rdi
        push 61
        pop rcx
        mov esi, 626
        mov edx, ebx
        jmp cmm_LBB11_15
cmm_LBB11_14:
        lea r8, [cmm_L_str_31]
        push 22
        pop rdi
        push 4
        pop rbx
        push 18
        pop r14
        mov esi, 418
        mov edx, ebx
        mov ecx, r14d
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_32]
        push 23
        pop rdi
        mov esi, 438
        mov edx, ebx
        mov ecx, r14d
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_33]
        push 21
        pop rdi
        push 28
        pop r14
        mov esi, 458
        mov edx, ebx
        mov ecx, r14d
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_29]
        push 24
        pop rdi
        push 36
        pop rcx
        mov esi, 488
        mov edx, ebx
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_34]
        push 25
        pop rdi
        mov esi, 526
        mov edx, ebx
        mov ecx, r14d
cmm_LBB11_15:
        call _Z12label_buttoniiiiPKc
        xor r15d, r15d
        push 40
        pop rbx
        push 4
        pop r14
cmm_LBB11_16:
        cmp ebx, 264
        je cmm_LBB11_17
        lea edi, [r15 + 50]
        lea ecx, [r15 + 38]
        xor r8d, r8d
        cmp dword[tool], r15d
        sete r8b
        mov esi, r14d
        mov edx, ebx
        call _Z11icon_buttoniiiib
        inc r15d
        add ebx, 28
        jmp cmm_LBB11_16
cmm_LBB11_17:
        mov edx, dword[area_w]
        mov ecx, dword[area_h]
        push 34
        pop rdi
        push 32
        pop rsi
        mov r8d, 12632256
        call _ZL7DrawBariiiij
        mov r10d, dword[preferred_zoom]
        mov edi, dword[area_w]
        lea r8d, [rdi - 2]
        mov ebx, dword[w]
        mov eax, r8d
        cdq
        idiv ebx
        mov esi, eax
        mov ecx, dword[area_h]
        lea r9d, [rcx - 2]
        mov r11d, dword[h]
        mov eax, r9d
        cdq
        idiv r11d
        cmp esi, eax
        cmovge esi, eax
        cmp r10d, esi
        cmovl esi, r10d
        push 2
        pop r10
        cmp esi, r10d
        push 1
        pop rax
        cmovl esi, eax
        mov dword[zoom], esi
        mov eax, r8d
        cdq
        idiv esi
        mov r8d, eax
        cmp ebx, eax
        cmovl r8d, ebx
        mov dword[visible_w], r8d
        mov eax, r9d
        cdq
        idiv esi
        mov r9d, eax
        cmp r11d, eax
        cmovl r9d, r11d
        mov dword[visible_h], r9d
        mov eax, dword[view_x]
        sub ebx, r8d
        xor edx, edx
        test eax, eax
        cmovle eax, edx
        cmp eax, ebx
        cmovge eax, ebx
        mov dword[view_x], eax
        mov eax, dword[view_y]
        sub r11d, r9d
        test eax, eax
        cmovg edx, eax
        cmp edx, r11d
        cmovge edx, r11d
        mov dword[view_y], edx
        imul r8d, esi
        sub edi, r8d
        mov eax, edi
        cdq
        idiv r10d
        mov edi, eax
        lea eax, [rdi + 34]
        mov dword[canvas_x], eax
        imul r9d, esi
        sub ecx, r9d
        mov eax, ecx
        cdq
        idiv r10d
        lea ecx, [rax + 32]
        mov dword[canvas_y], ecx
        add edi, 33
        lea esi, [rax + 31]
        inc r8d
        inc r9d
        mov edx, r8d
        mov ecx, r9d
        mov r8d, 8421504
        call _ZL13DrawRectangleiiiij
        cmp dword[tool], 7
        jne cmm_LBB11_20
        cmp byte[capture_valid], 0
        je cmm_LBB11_20
        mov rax, qword[screen_copy]
        mov rax, qword[rax + 40]
        jmp cmm_LBB11_21
cmm_LBB11_20:
        mov rax, qword[pixels]
cmm_LBB11_21:
        mov qword[rbp - 48], rax
        mov ebx, dword[zoom]
        xor eax, eax
        cmp ebx, 5
        setge al
        sub ebx, eax
        mov eax, dword[start_x]
        mov ecx, dword[end_x]
        cmp eax, ecx
        mov edx, ecx
        cmovl edx, eax
        mov dword[rbp - 52], edx
        cmovg ecx, eax
        mov dword[rbp - 56], ecx
        mov eax, dword[start_y]
        mov ecx, dword[end_y]
        cmp eax, ecx
        mov edx, ecx
        cmovl edx, eax
        mov dword[rbp - 60], edx
        cmovg ecx, eax
        mov dword[rbp - 64], ecx
        mov eax, dword[view_y]
        mov r13d, eax
cmm_LBB11_22:
        add eax, dword[visible_h]
        cmp r13d, eax
        jge cmm_LBB11_23
        mov r14d, dword[view_x]
        movsxd r12, r14d
        movsxd r15, r13d
cmm_LBB11_29:
        mov eax, dword[visible_w]
        add eax, r14d
        cmp r12d, eax
        jge cmm_LBB11_30
        movsxd rax, dword[w]
        imul rax, r15
        add rax, r12
        mov rcx, qword[rbp - 48]
        mov r8d, dword[rcx + 4*rax]
        cmp r13d, dword[rbp - 64]
        jg cmm_LBB11_37
        cmp r13d, dword[rbp - 60]
        jl cmm_LBB11_37
        cmp r12d, dword[rbp - 56]
        jg cmm_LBB11_37
        cmp r12d, dword[rbp - 52]
        jl cmm_LBB11_37
        cmp dword[selected], 0
        je cmm_LBB11_37
        mov edi, r8d
        mov esi, 11199983
        push 64
        pop rdx
        call _Z9MixColorsjjj
        mov r8d, eax
cmm_LBB11_37:
        mov edi, r12d
        sub edi, r14d
        mov eax, dword[zoom]
        imul edi, eax
        add edi, dword[canvas_x]
        mov esi, r13d
        sub esi, dword[view_y]
        imul esi, eax
        add esi, dword[canvas_y]
        mov edx, ebx
        mov ecx, ebx
        call _ZL7DrawBariiiij
        mov r14d, dword[view_x]
        inc r12
        jmp cmm_LBB11_29
cmm_LBB11_30:
        inc r13d
        mov eax, dword[view_y]
        jmp cmm_LBB11_22
cmm_LBB11_23:
        mov edi, dword[sidebar]
        mov esi, dword[color1]
        call _Z6swatchij
        mov edi, dword[sidebar]
        add edi, 117
        mov esi, dword[color2]
        call _Z6swatchij
        mov edi, dword[sidebar]
        call _Z12draw_palettei
        mov esi, dword[sidebar]
        lea r8, [cmm_L_str_35]
        push 29
        pop rdi
        push 88
        pop rcx
        mov edx, 306
        call _Z12label_buttoniiiiPKc
        mov esi, dword[sidebar]
        add esi, 93
        lea r8, [cmm_L_str_36]
        push 40
        pop rdi
        push 78
        pop rcx
        mov edx, 306
        call _Z12label_buttoniiiiPKc
        mov esi, 176
        add esi, dword[sidebar]
        lea r8, [cmm_L_str_37]
        push 28
        pop rdi
        push 58
        pop rcx
        mov edx, 306
        call _Z12label_buttoniiiiPKc
        mov edi, dword[Form+16]
        lea r8d, [rdi - 374]
        mov r9d, dword[w]
        lea eax, [r9 + 219]
        mov ecx, 220
        cdq
        idiv ecx
        mov ecx, eax
        mov esi, dword[h]
        lea eax, [rdi + rsi]
        add eax, -375
        cdq
        idiv r8d
        cmp ecx, eax
        cmovg eax, ecx
        cmp eax, 2
        push 1
        pop r15
        cmovge r15d, eax
        xor ebx, ebx
cmm_LBB11_24:
        cmp ebx, esi
        jge cmm_LBB11_38
        xor r14d, r14d
cmm_LBB11_26:
        cmp r14d, r9d
        jge cmm_LBB11_27
        mov ecx, dword[sidebar]
        mov eax, r14d
        xor edx, edx
        div r15d
        lea edi, [rcx + rax]
        add edi, 6
        mov eax, ebx
        xor edx, edx
        div r15d
        lea esi, [rax + 340]
        imul r9d, ebx
        add r9d, r14d
        movsxd rax, r9d
        mov rcx, qword[rbp - 48]
        mov edx, dword[rcx + 4*rax]
        call _ZL8PutPixeliij
        add r14d, r15d
        mov r9d, dword[w]
        jmp cmm_LBB11_26
cmm_LBB11_27:
        add ebx, r15d
        mov esi, dword[h]
        jmp cmm_LBB11_24
cmm_LBB11_38:
        mov dword[preview_scale], r15d
        mov r8d, dword[visible_w]
        mov ecx, dword[visible_h]
        cmp r8d, r9d
        jl cmm_LBB11_40
        cmp ecx, esi
        jge cmm_LBB11_42
cmm_LBB11_40:
        mov esi, dword[sidebar]
        mov eax, dword[view_x]
        cdq
        idiv r15d
        lea edi, [rsi + rax]
        add edi, 6
        mov eax, dword[view_y]
        cdq
        idiv r15d
        lea esi, [rax + 340]
        dec r8d
        mov eax, r8d
        cdq
        idiv r15d
        mov r8d, eax
        dec ecx
        mov eax, ecx
        cdq
        idiv r15d
        mov edx, r8d
        mov ecx, eax
        mov r8d, 16738304
        call _ZL13DrawRectangleiiiij
        cmp qword[message], 0
        jne cmm_LBB11_42
        lea rax, [cmm_L_str_38]
        mov qword[message], rax
cmm_LBB11_42:
        mov edx, dword[Form+16]
        add edx, -29
        lea r8, [cmm_L_str_39]
        push 26
        pop rdi
        push 35
        pop rsi
        push 22
        pop rbx
        mov ecx, ebx
        call _Z12label_buttoniiiiPKc
        mov edx, dword[Form+16]
        add edx, -29
        lea r8, [cmm_L_str_40]
        push 27
        pop rdi
        push 62
        pop rsi
        mov ecx, ebx
        call _Z12label_buttoniiiiPKc
        mov edi, dword[zoom]
        call _ZL4itoai
        lea rbx, [rbp - 192]
        push 64
        pop r14
        mov rdi, rbx
        mov rsi, r14
        mov rdx, rax
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_41]
        push 1
        pop r15
        mov rdi, rbx
        mov rsi, r14
        mov ecx, r15d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, dword[w]
        call _ZL4itoai
        mov rdi, rbx
        mov rsi, r14
        mov rdx, rax
        mov ecx, r15d
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_42]
        mov rdi, rbx
        mov rsi, r14
        mov ecx, r15d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, dword[h]
        call _ZL4itoai
        mov rdi, rbx
        mov rsi, r14
        mov rdx, rax
        mov ecx, r15d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov esi, dword[Form+16]
        add esi, -23
        mov ecx, dword[_ZL2sc+32]
        push 92
        pop rdi
        mov edx, 128
        mov r8, rbx
        call _ZL9WriteTextiiijm
        mov esi, dword[Form+16]
        add esi, -23
        mov ecx, dword[_ZL2sc+32]
        mov eax, dword[editing]
        cmp eax, 1
        je cmm_LBB11_43
        cmp eax, 2
        jne cmm_LBB11_45
        lea r8, [cmm_L_str_44]
        jmp cmm_LBB11_47
cmm_LBB11_43:
        lea r8, [cmm_L_str_43]
        jmp cmm_LBB11_47
cmm_LBB11_45:
        mov rax, qword[message]
        test rax, rax
        lea r8, [cmm_L_str_45]
        cmovne r8, rax
cmm_LBB11_47:
        mov edi, 199
        mov edx, 128
        call _ZL9WriteTextiiijPKc
        cmp dword[editing], 0
        je cmm_LBB11_49
        mov eax, -400
        add eax, dword[Form+12]
        mov dword[entry], eax
        lea rbx, [entry]
        mov eax, dword[Form+16]
        add eax, -25
        mov dword[entry+8], eax
        call _ZL11edit_canvasm
        mov rdi, rbx
        mov rsi, rax
        call qword[_ZL7cmm_box+8]
        jmp cmm_LBB11_59
cmm_LBB11_49:
        cmp byte[info], 0
        je cmm_LBB11_51
        lea rbx, [info]
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov edi, eax
        mov eax, -400
        add eax, dword[Form+12]
        push 6
        pop rcx
        cdq
        idiv ecx
        mov esi, dword[Form+16]
        add esi, -23
        mov ecx, dword[_ZL2sc+32]
        xor edx, edx
        sub edi, eax
        cmovle edi, edx
        movsxd r8, edi
        add r8, rbx
        mov edi, 380
        mov edx, 128
        call _ZL9WriteTextiiijPKc
        jmp cmm_LBB11_59
cmm_LBB11_51:
        mov eax, dword[Form+12]
        cmp eax, 401
        jl cmm_LBB11_59
        mov ecx, dword[_ZL2sc+32]
        mov edx, dword[Form+16]
        mov dword[rbp - 120], 1
        add edx, -23
        mov word[rbp - 116], dx
        mov dword[rbp - 114], 393596
        add eax, -400
        mov word[rbp - 110], ax
        and qword[rbp - 108], 0
        mov dword[rbp - 100], ecx
        and dword[rbp - 96], 0
        lea rax, [path]
        mov qword[rbp - 88], rax
        lea rax, [rbp - 4288]
        mov qword[rbp - 80], rax
        mov rax, 17592186044416
        mov qword[rbp - 72], rax
        call _ZL12cmm_load_boxi
        mov rax, qword[_ZZL16PathShow_preparemE7prepare]
        test rax, rax
        jne cmm_LBB11_55
        mov rdx, qword[_ZL7cmm_box]
        lea rcx, [cmm_L_str_54]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB11_62
        mov qword[_ZZL16PathShow_preparemE7prepare], rax
cmm_LBB11_55:
        lea rdi, [rbp - 120]
        call rax
        call _ZL10cmm_canvasv
        mov rax, qword[_ZZL13PathShow_drawmE4draw]
        test rax, rax
        jne cmm_LBB11_58
        mov rdx, qword[_ZL7cmm_box]
        lea rcx, [cmm_L_str_55]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB11_62
        mov qword[_ZZL13PathShow_drawmE4draw], rax
cmm_LBB11_58:
        lea rdi, [rbp - 120]
        cmp dword[rdi], 1
        lea rcx, [_ZZL13PathShow_drawmE7unicode]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        cmove rsi, rcx
        call rax
cmm_LBB11_59:
        cmp dword[testing], 0
        je cmm_LBB11_61
        call _Z14draw_test_iconv
cmm_LBB11_61:
        add rsp, 4248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB11_62:
        call _ZL11ExitProcessv
_Z12valid_canvasjj:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 1]
        lea ecx, [rsi - 1]
        or ecx, eax
        cmp ecx, 4096
        setb cl
        imul esi, edi
        cmp esi, 2097153
        setb al
        and al, cl
        pop rbp
        ret
_Z16finish_selectionv:
        mov rdi, qword[selection_base]
        test rdi, rdi
        je cmm_LBB13_2
        push rbp
        mov rbp, rsp
        call _ZL11img_destroym
        pop rbp
cmm_LBB13_2:
        and qword[selection_base], 0
        and dword[dragging], 0
        and dword[selected], 0
        ret
_Z7smallerii:
        push rbp
        mov rbp, rsp
        mov eax, esi
        cmp edi, esi
        cmovl eax, edi
        pop rbp
        ret
_Z6largerii:
        push rbp
        mov rbp, rsp
        mov eax, esi
        cmp edi, esi
        cmovg eax, edi
        pop rbp
        ret
_Z5clampii:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edi, edi
        cmovg eax, edi
        cmp eax, esi
        cmovge eax, esi
        pop rbp
        ret
_Z7data_ofm:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 40]
        pop rbp
        ret
_Z5adoptm:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 4]
        cmp dword[w], eax
        jne cmm_LBB18_1
        mov edx, dword[h]
        mov ecx, dword[rdi + 8]
        cmp edx, ecx
        jne cmm_LBB18_3
        jmp cmm_LBB18_4
cmm_LBB18_1:
        mov ecx, dword[rdi + 8]
cmm_LBB18_3:
        and dword[view_y], 0
        and dword[view_x], 0
        mov edx, ecx
cmm_LBB18_4:
        mov qword[picture], rdi
        mov dword[w], eax
        mov dword[h], edx
        mov rax, qword[rdi + 40]
        mov qword[pixels], rax
        pop rbp
        jmp _Z16finish_selectionv
_Z4pushPmPim:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, rsi
        mov r14, rdi
        mov eax, dword[rdx + 4]
        mov qword[rbp - 48], rdx
        mov r12d, dword[rdx + 8]
        imul r12, rax
        mov eax, dword[rsi]
        xor ecx, ecx
        test eax, eax
        mov edx, 0
        cmovg edx, eax
cmm_LBB19_1:
        cmp rdx, rcx
        je cmm_LBB19_2
        mov rsi, qword[r14 + 8*rcx]
        mov edi, dword[rsi + 4]
        mov esi, dword[rsi + 8]
        imul rsi, rdi
        add r12, rsi
        inc rcx
        jmp cmm_LBB19_1
cmm_LBB19_2:
        push 1
        pop r13
cmm_LBB19_3:
        test eax, eax
        je cmm_LBB19_10
        cmp eax, 24
        je cmm_LBB19_6
        cmp r12, 12582913
        jb cmm_LBB19_10
cmm_LBB19_6:
        mov rdi, qword[r14]
        mov eax, dword[rdi + 4]
        mov ebx, dword[rdi + 8]
        imul rbx, rax
        call _ZL11img_destroym
        mov rax, r13
cmm_LBB19_7:
        cmp rax, 24
        je cmm_LBB19_8
        mov rcx, qword[r14 + 8*rax]
        mov qword[r14 + 8*rax - 8], rcx
        inc rax
        jmp cmm_LBB19_7
cmm_LBB19_8:
        sub r12, rbx
        mov eax, dword[r15]
        dec eax
        mov dword[r15], eax
        jmp cmm_LBB19_3
cmm_LBB19_10:
        lea ecx, [rax + 1]
        mov dword[r15], ecx
        cdqe
        mov rcx, qword[rbp - 48]
        mov qword[r14 + 8*rax], rcx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z16remember_picturev:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, qword[picture]
        test rdx, rdx
        je cmm_LBB20_2
        lea rdi, [history]
        lea rsi, [past_count]
        call _Z4pushPmPim
cmm_LBB20_2:
        lea rbx, [future]
cmm_LBB20_3:
        movsxd rax, dword[future_count]
        test rax, rax
        je cmm_LBB20_5
        lea rcx, [rax - 1]
        mov dword[future_count], ecx
        mov rdi, qword[rbx + 8*rax - 8]
        call _ZL11img_destroym
        jmp cmm_LBB20_3
cmm_LBB20_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z13replace_imagem:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _Z16remember_picturev
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z5adoptm
_Z11copy_canvasv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edi, dword[w]
        mov esi, dword[h]
        push 3
        pop rdx
        call _ZL10img_createjjj
        mov rbx, rax
        test rax, rax
        je cmm_LBB22_1
        mov rdi, qword[rbx + 40]
        mov rsi, qword[pixels]
        mov edx, dword[w]
        imul edx, dword[h]
        shl edx, 2
        call _ZL6memmovmmj
        jmp cmm_LBB22_3
cmm_LBB22_1:
        lea rax, [cmm_L_str]
        mov qword[message], rax
cmm_LBB22_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10img_createjjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, edi
        mov eax, -65536
        lea ecx, [r15 + rax]
        xor r12d, r12d
        cmp ecx, -65535
        jb cmm_LBB23_20
        mov r14d, esi
        add eax, esi
        cmp eax, -65535
        jb cmm_LBB23_20
        cmp edx, 6
        je cmm_LBB23_9
        mov eax, r15d
        mov ebx, r14d
        imul rbx, rax
        cmp edx, 3
        je cmm_LBB23_6
        cmp edx, 2
        jne cmm_LBB23_10
        push 3
        jmp cmm_LBB23_7
cmm_LBB23_6:
        push 4
cmm_LBB23_7:
        pop rax
        imul rbx, rax
        xor r12d, r12d
        jmp cmm_LBB23_12
cmm_LBB23_9:
        lea eax, [r15 + 7]
        shr eax, 3
        imul eax, r14d
        lea ebx, [r14 + 7]
        shr ebx, 3
        imul ebx, r15d
        cmp eax, ebx
        cmova ebx, eax
        add rbx, 8
        mov r12b, 1
        jmp cmm_LBB23_12
cmm_LBB23_10:
        xor r12d, r12d
        cmp edx, 7
        jne cmm_LBB23_20
        test rbx, rbx
        je cmm_LBB23_20
cmm_LBB23_12:
        mov dword[rbp - 44], edx
        lea r13, [rbx + 80]
        mov rdi, r13
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB23_19
        mov rcx, rax
        xor edx, edx
cmm_LBB23_14:
        cmp r13, rdx
        je cmm_LBB23_16
        mov byte[rcx + rdx], 0
        inc rdx
        jmp cmm_LBB23_14
cmm_LBB23_16:
        mov dword[rcx + 4], r15d
        mov dword[rcx + 8], r14d
        mov edx, dword[rbp - 44]
        mov dword[rcx + 32], edx
        add rax, 80
        mov qword[rcx + 40], rax
        test r12b, r12b
        je cmm_LBB23_18
        add rax, rbx
        add rax, -8
        mov qword[rcx + 48], rax
        or dword[rcx + rbx + 76], -1
cmm_LBB23_18:
        mov qword[rcx + 72], rcx
        mov r12, rcx
        jmp cmm_LBB23_20
cmm_LBB23_19:
        xor r12d, r12d
cmm_LBB23_20:
        mov rax, r12
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL6memmovmmj:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        cmp rdi, rsi
        jbe cmm_LBB24_1
        mov rdx, rcx
cmm_LBB24_5:
        sub rdx, 1
        jb cmm_LBB24_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB24_5
cmm_LBB24_1:
        xor edx, edx
cmm_LBB24_2:
        cmp rcx, rdx
        je cmm_LBB24_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB24_2
cmm_LBB24_7:
        pop rbp
        ret
_Z8snapshotv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call _Z11copy_canvasv
        mov rbx, rax
        test rax, rax
        je cmm_LBB25_2
        mov rdi, rbx
        call _Z13replace_imagem
cmm_LBB25_2:
        test rbx, rbx
        setne al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z4undob:
        push rbp
        mov rbp, rsp
        test edi, edi
        je cmm_LBB26_3
        cmp dword[future_count], 0
        je cmm_LBB26_3
        mov rdx, qword[picture]
        lea rdi, [history]
        lea rsi, [past_count]
        call _Z4pushPmPim
        mov eax, dword[future_count]
        dec eax
        mov dword[future_count], eax
        lea rcx, [future]
        jmp cmm_LBB26_6
cmm_LBB26_3:
        test dil, dil
        jne cmm_LBB26_7
        cmp dword[past_count], 0
        je cmm_LBB26_7
        mov rdx, qword[picture]
        lea rdi, [future]
        lea rsi, [future_count]
        call _Z4pushPmPim
        mov eax, dword[past_count]
        dec eax
        mov dword[past_count], eax
        lea rcx, [history]
cmm_LBB26_6:
        cdqe
        mov rdi, qword[rcx + 8*rax]
        pop rbp
        jmp _Z5adoptm
cmm_LBB26_7:
        pop rbp
        ret
_Z10new_canvasiib:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        push 3
        pop rdx
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB27_11
        xor ecx, ecx
        test r15d, r15d
        mov edx, 0
        cmovg edx, r15d
        mov rsi, qword[rax + 40]
        test r14d, r14d
        cmovle r14d, ecx
        movsxd rdi, r15d
        shl rdi, 2
        lea r8, [color2]
        xor r9d, r9d
cmm_LBB27_2:
        cmp r9, r14
        je cmm_LBB27_12
        mov r10, qword[pixels]
        xor r11d, r11d
cmm_LBB27_4:
        cmp rdx, r11
        je cmm_LBB27_5
        mov r12, r8
        test bl, bl
        je cmm_LBB27_10
        movsxd r15, dword[w]
        mov r12, r8
        cmp r11, r15
        jge cmm_LBB27_10
        movsxd r13, dword[h]
        mov r12, r8
        cmp r9, r13
        jge cmm_LBB27_10
        imul r15, rcx
        add r15, r10
        mov r12, r15
cmm_LBB27_10:
        mov r15d, dword[r12]
        mov dword[rsi + 4*r11], r15d
        inc r11
        add r10, 4
        jmp cmm_LBB27_4
cmm_LBB27_5:
        inc r9
        add rsi, rdi
        add rcx, 4
        jmp cmm_LBB27_2
cmm_LBB27_12:
        mov rdi, rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z13replace_imagem
cmm_LBB27_11:
        lea rax, [cmm_L_str]
        mov qword[message], rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z5shiftii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
        call _Z8snapshotv
        test al, al
        je cmm_LBB28_7
        movsxd rax, dword[past_count]
        lea rcx, [history]
        mov rax, qword[rcx + 8*rax - 8]
        mov rsi, qword[rax + 40]
        neg r14d
        xor edi, edi
cmm_LBB28_2:
        cmp edi, dword[h]
        jge cmm_LBB28_7
        mov r8d, edi
        sub r8d, ebx
        xor r9d, r9d
        mov r10, qword[pixels]
cmm_LBB28_4:
        mov r11d, dword[w]
        cmp r9d, r11d
        jge cmm_LBB28_5
        mov ecx, dword[h]
        lea eax, [r8 + rcx]
        cdq
        idiv ecx
        mov ecx, edx
        imul ecx, r11d
        lea eax, [r14 + r9]
        add eax, r11d
        cdq
        idiv r11d
        add edx, ecx
        movsxd rax, edx
        mov eax, dword[rsi + 4*rax]
        imul r11d, edi
        add r11d, r9d
        movsxd rcx, r11d
        mov dword[r10 + 4*rcx], eax
        inc r9d
        jmp cmm_LBB28_4
cmm_LBB28_5:
        inc edi
        jmp cmm_LBB28_2
cmm_LBB28_7:
        pop rbx
        pop r14
        pop rbp
        ret
_Z6strokeiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov r8d, edx
        sub r8d, edi
        mov eax, r8d
        neg eax
        cmovs eax, r8d
        mov r9d, ecx
        sub r9d, esi
        mov r8d, r9d
        neg r8d
        cmovs r8d, r9d
        mov r9d, r8d
        neg r9d
        mov r11d, eax
        sub r11d, r8d
        mov r10, qword[pixels]
        mov ebx, dword[ink]
        xor r14d, r14d
cmm_LBB29_1:
        mov r15d, dword[w]
        imul r15d, esi
        add r15d, edi
        movsxd r15, r15d
        mov dword[r10 + 4*r15], ebx
        cmp esi, ecx
        jne cmm_LBB29_4
        cmp edi, edx
        je cmm_LBB29_3
cmm_LBB29_4:
        lea r15d, [r11 + r11]
        xor r12d, r12d
        cmp edi, edx
        setl r12b
        cmp r15d, r9d
        mov r13d, r8d
        cmovl r13d, r14d
        lea r12d, [r12 + r12 - 1]
        cmovl r12d, r14d
        sub r11d, r13d
        add edi, r12d
        xor r12d, r12d
        cmp esi, ecx
        setl r12b
        cmp r15d, eax
        lea r15d, [r12 + r12 - 1]
        cmovg r15d, r14d
        mov r12d, eax
        cmovg r12d, r14d
        add esi, r15d
        add r12d, r11d
        mov r11d, r12d
        jmp cmm_LBB29_1
cmm_LBB29_3:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z5floodii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rcx, qword[pixels]
        mov eax, dword[w]
        mov edx, eax
        imul edx, esi
        add edx, edi
        movsxd rdx, edx
        mov r15d, dword[rcx + 4*rdx]
        cmp dword[ink], r15d
        je cmm_LBB30_6
        mov ebx, esi
        mov r14d, edi
        imul eax, dword[h]
        shl eax, 2
        movsxd rdi, eax
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB30_2
        mov rcx, rax
        mov eax, dword[w]
        imul eax, ebx
        add eax, r14d
        mov dword[rcx], eax
        mov eax, dword[ink]
        imul ebx, dword[w]
        mov rdi, qword[pixels]
        add ebx, r14d
        movsxd rdx, ebx
        mov dword[rdi + 4*rdx], eax
        push 1
        pop r8
        xor r9d, r9d
        push -1
        pop r10
        mov r11d, r8d
cmm_LBB30_4:
        movsxd rax, r11d
        cmp r9, rax
        jge cmm_LBB30_5
        mov esi, dword[rcx + 4*r9]
        xor ebx, ebx
cmm_LBB30_8:
        cmp ebx, 4
        je cmm_LBB30_9
        test ebx, ebx
        je cmm_LBB30_11
        mov r14d, dword[w]
        cmp ebx, 1
        jne cmm_LBB30_14
        mov eax, esi
        cdq
        idiv r14d
        lea eax, [r14 - 1]
        mov r12b, 1
        mov r13d, r8d
        cmp edx, eax
        jne cmm_LBB30_16
        jmp cmm_LBB30_20
cmm_LBB30_11:
        mov r14d, dword[w]
        mov eax, esi
        cdq
        idiv r14d
        test edx, edx
        je cmm_LBB30_20
        xor r12d, r12d
        mov r13d, r10d
        jmp cmm_LBB30_16
cmm_LBB30_14:
        xor r12d, r12d
        mov r13d, r8d
cmm_LBB30_16:
        mov eax, r14d
        neg eax
        cmp ebx, 2
        cmovne eax, r14d
        test r12b, r12b
        cmovne eax, r13d
        test ebx, ebx
        cmove eax, r13d
        add eax, esi
        js cmm_LBB30_20
        imul r14d, dword[h]
        cmp eax, r14d
        jge cmm_LBB30_20
        mov edx, eax
        cmp dword[rdi + 4*rdx], r15d
        jne cmm_LBB30_20
        mov r14d, dword[ink]
        mov dword[rdi + 4*rdx], r14d
        movsxd rdx, r11d
        inc r11d
        mov dword[rcx + 4*rdx], eax
cmm_LBB30_20:
        inc ebx
        jmp cmm_LBB30_8
cmm_LBB30_9:
        inc r9
        jmp cmm_LBB30_4
cmm_LBB30_5:
        mov eax, dword[rcx - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rax]
        mov qword[rcx], rsi
        mov qword[rdx + 8*rax], rcx
        jmp cmm_LBB30_6
cmm_LBB30_2:
        lea rax, [cmm_L_str]
        mov qword[message], rax
cmm_LBB30_6:
        add rsp, 8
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
cmm_LBB31_1:
        cmp rcx, rdi
        jae cmm_LBB31_4
        cmp ebx, 22
        je cmm_LBB31_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB31_1
cmm_LBB31_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB31_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB31_11
cmm_LBB31_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB31_7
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
        js cmm_LBB31_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB31_10
cmm_LBB31_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB31_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB31_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB31_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB31_11
_Z5shapeii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
        mov eax, dword[tool]
        test eax, eax
        je cmm_LBB32_1
        cmp eax, 6
        je cmm_LBB32_3
        mov rdi, qword[pixels]
        movsxd rax, dword[past_count]
        lea rcx, [history]
        mov rax, qword[rcx + 8*rax - 8]
        mov rsi, qword[rax + 40]
        mov edx, dword[w]
        imul edx, dword[h]
        shl edx, 2
        call _ZL6memmovmmj
        cmp dword[tool], 3
        jne cmm_LBB32_7
        lea rax, [start_y]
        lea rcx, [start_x]
        jmp cmm_LBB32_2
cmm_LBB32_1:
        lea rax, [end_y]
        lea rcx, [end_x]
cmm_LBB32_2:
        mov edi, dword[rcx]
        mov esi, dword[rax]
        mov edx, r14d
        mov ecx, ebx
        call _Z6strokeiiii
cmm_LBB32_3:
        mov dword[end_x], r14d
        mov dword[end_y], ebx
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB32_7:
        mov esi, dword[start_y]
        cmp esi, ebx
        mov eax, ebx
        cmovl eax, esi
        movsxd rcx, r14d
        mov edx, ecx
cmm_LBB32_8:
        cmp esi, ebx
        cmovle esi, ebx
        cmp eax, esi
        jg cmm_LBB32_3
        movsxd r9, dword[start_x]
        mov rsi, qword[pixels]
        cmp r9, rcx
        mov rdi, r9
        cmovge rdi, rcx
        movsxd r8, eax
cmm_LBB32_10:
        cmp r9d, r14d
        mov r10d, r14d
        cmovg r10d, r9d
        cmp edi, r10d
        jg cmm_LBB32_11
        cmp edx, edi
        je cmm_LBB32_17
        cmp eax, ebx
        je cmm_LBB32_17
        cmp dword[tool], 5
        je cmm_LBB32_17
        cmp eax, dword[start_y]
        je cmm_LBB32_17
        cmp edi, r9d
        jne cmm_LBB32_18
cmm_LBB32_17:
        mov r9d, dword[ink]
        movsxd r10, dword[w]
        imul r10, r8
        add r10, rdi
        mov dword[rsi + 4*r10], r9d
        mov r9d, dword[start_x]
cmm_LBB32_18:
        inc rdi
        jmp cmm_LBB32_10
cmm_LBB32_11:
        inc eax
        mov esi, dword[start_y]
        jmp cmm_LBB32_8
_Z14finish_captureb:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov rdi, qword[screen_copy]
        test eax, eax
        je cmm_LBB33_3
        cmp byte[capture_valid], 0
        je cmm_LBB33_3
        call _Z13replace_imagem
        jmp cmm_LBB33_4
cmm_LBB33_3:
        call _ZL11img_destroym
cmm_LBB33_4:
        mov rax, qword[capture_rgb]
        test rax, rax
        je cmm_LBB33_6
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB33_6:
        and qword[screen_copy], 0
        and qword[capture_rgb], 0
        mov eax, dword[previous_tool]
        mov dword[tool], eax
        and qword[message], 0
        pop rbp
        ret
_Z13sample_screenv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4136
        call cmm_menu_geometry
        mov r15, rax
        movsx ecx, r15w
        add ecx, dword[_ZL5mouse]
        mov eax, dword[w]
        push -2
        pop rbx
        cdq
        idiv ebx
        mov r12d, eax
        add r12d, ecx
        call _ZL14GetScreenWidthv
        sub eax, dword[w]
        inc eax
        xor r14d, r14d
        test r12d, r12d
        cmovle r12d, r14d
        cmp r12d, eax
        cmovge r12d, eax
        mov qword[rbp - 64], r12
        mov ecx, r15d
        sar ecx, 16
        add ecx, dword[_ZL5mouse+4]
        mov eax, dword[h]
        cdq
        idiv ebx
        mov r12d, eax
        add r12d, ecx
        call _ZL15GetScreenHeightv
        mov r13d, dword[h]
        sub eax, r13d
        inc eax
        test r12d, r12d
        cmovle r12d, r14d
        cmp r12d, eax
        cmovge r12d, eax
        test r15, r15
        je cmm_LBB34_29
        mov eax, dword[w]
        mov qword[rbp - 48], rax
        mov ecx, eax
        or ecx, r13d
        mov eax, 65535
        cmp ecx, eax
        ja cmm_LBB34_29
        test r13d, r13d
        je cmm_LBB34_29
        mov rbx, qword[capture_rgb]
        test rbx, rbx
        je cmm_LBB34_29
        cmp dword[rbp - 48], 0
        je cmm_LBB34_29
        mov ecx, 65535
        sub ecx, dword[rbp - 48]
        cmp ecx, dword[rbp - 64]
        jb cmm_LBB34_29
        sub eax, r13d
        cmp eax, r12d
        jb cmm_LBB34_29
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 48]
        add ecx, edx
        movzx edx, ax
        cmp ecx, edx
        ja cmm_LBB34_29
        lea ecx, [r12 + r13]
        shr eax, 16
        cmp ecx, eax
        ja cmm_LBB34_29
        push 13
        pop rdi
        push 12
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB34_10
cmm_LBB34_29:
        mov byte[capture_valid], 0
        lea rax, [cmm_L_str_1]
        xor ebx, ebx
cmm_LBB34_30:
        mov qword[message], rax
        mov eax, ebx
        add rsp, 4136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB34_10:
        xor eax, eax
        mov qword[rbp - 56], rax
        push 1
        pop r14
        push 13
        pop r15
        mov qword[rbp - 80], r12
        mov qword[rbp - 72], r13
cmm_LBB34_11:
        test r14d, r14d
        mov rax, qword[rbp - 56]
        je cmm_LBB34_23
        cmp eax, r13d
        jae cmm_LBB34_23
        lea r13d, [rax + r12]
        shl r13d, 16
        xor r12d, r12d
cmm_LBB34_14:
        mov r14, qword[rbp - 48]
        sub r14d, r12d
        jbe cmm_LBB34_15
        mov eax, 1024
        cmp r14d, eax
        cmovae r14d, eax
        mov rax, qword[rbp - 64]
        lea ecx, [r12 + rax]
        or ecx, r13d
        mov r8d, r14d
        or r8d, 65536
        mov rdi, r15
        mov rsi, r15
        lea rdx, [rbp - 4176]
        call cmm_call
        lea ecx, [4*r14]
        cmp rax, rcx
        jne cmm_LBB34_17
        mov eax, r14d
        xor ecx, ecx
cmm_LBB34_20:
        cmp rax, rcx
        je cmm_LBB34_22
        mov edx, dword[rbp + 4*rcx - 4176]
        mov byte[rbx], dl
        mov byte[rbx + 1], dh
        shr edx, 16
        mov byte[rbx + 2], dl
        add rbx, 3
        inc rcx
        jmp cmm_LBB34_20
cmm_LBB34_22:
        add r14d, r12d
        mov r12d, r14d
        jmp cmm_LBB34_14
cmm_LBB34_15:
        push 1
        pop r14
        jmp cmm_LBB34_18
cmm_LBB34_17:
        xor r14d, r14d
cmm_LBB34_18:
        mov rax, qword[rbp - 56]
        inc eax
        mov qword[rbp - 56], rax
        mov r12, qword[rbp - 80]
        mov r13, qword[rbp - 72]
        jmp cmm_LBB34_11
cmm_LBB34_23:
        xor ebx, ebx
        push 13
        pop rdi
        push 14
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r14d, r14d
        setne byte[capture_valid]
        je cmm_LBB34_24
        mov rax, qword[screen_copy]
        mov rcx, qword[rax + 40]
        mov rdx, qword[capture_rgb]
        add rdx, 2
        xor esi, esi
        lea rax, [cmm_L_str_2]
cmm_LBB34_26:
        movsxd rdi, dword[w]
        movsxd r8, dword[h]
        imul r8, rdi
        cmp rsi, r8
        jge cmm_LBB34_27
        movzx edi, word[rdx - 2]
        movzx r8d, byte[rdx]
        shl r8d, 16
        or r8d, edi
        mov dword[rcx + 4*rsi], r8d
        inc rsi
        add rdx, 3
        jmp cmm_LBB34_26
cmm_LBB34_27:
        mov bl, 1
        jmp cmm_LBB34_30
cmm_LBB34_24:
        lea rax, [cmm_L_str_1]
        jmp cmm_LBB34_30
_ZL14GetScreenWidthv:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        movzx eax, ax
        dec eax
        pop rbp
        ret
_ZL15GetScreenHeightv:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        shr eax, 16
        dec eax
        pop rbp
        ret
_Z13start_capturev:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[w]
        call _ZL14GetScreenWidthv
        inc eax
        cmp ebx, eax
        jg cmm_LBB37_2
        mov ebx, dword[h]
        call _ZL15GetScreenHeightv
        inc eax
        cmp ebx, eax
        jle cmm_LBB37_3
cmm_LBB37_2:
        lea rax, [cmm_L_str_3]
cmm_LBB37_10:
        mov qword[message], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB37_3:
        mov edi, dword[w]
        mov esi, dword[h]
        push 3
        pop rdx
        call _ZL10img_createjjj
        mov qword[screen_copy], rax
        test rax, rax
        je cmm_LBB37_5
        mov eax, dword[w]
        imul eax, dword[h]
        lea eax, [rax + 2*rax]
        movsxd rdi, eax
        call _ZL16cmm_try_allocatem
        mov qword[capture_rgb], rax
        jmp cmm_LBB37_6
cmm_LBB37_5:
        mov rax, qword[capture_rgb]
cmm_LBB37_6:
        test rax, rax
        je cmm_LBB37_7
        call _Z16finish_selectionv
        mov eax, dword[tool]
        mov dword[previous_tool], eax
        mov dword[tool], 7
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z13sample_screenv
cmm_LBB37_7:
        mov rdi, qword[screen_copy]
        test rdi, rdi
        je cmm_LBB37_9
        call _ZL11img_destroym
cmm_LBB37_9:
        and qword[screen_copy], 0
        lea rax, [cmm_L_str]
        jmp cmm_LBB37_10
_Z6regioni:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        cmp dword[selected], 0
        je cmm_LBB38_6
        movsxd rax, dword[start_x]
        movsxd rcx, dword[end_x]
        cmp eax, ecx
        mov r14d, ecx
        cmovl r14d, eax
        movsxd rdx, dword[start_y]
        movsxd rsi, dword[end_y]
        cmp edx, esi
        mov r8d, esi
        cmovl r8d, edx
        sub rax, rcx
        mov r13, rax
        neg r13
        cmovs r13, rax
        inc r13d
        sub rdx, rsi
        mov rbx, rdx
        neg rbx
        cmovs rbx, rdx
        lea esi, [rbx + 1]
        cmp edi, 30
        jne cmm_LBB38_10
        mov r15, r8
        push 3
        pop rdx
        mov edi, r13d
        call _ZL10img_createjjj
        mov qword[rbp - 48], rax
        test rax, rax
        je cmm_LBB38_75
        movsxd rax, r14d
        mov qword[rbp - 64], rax
        movsxd rax, r15d
        mov qword[rbp - 56], rax
        movsxd r12, r13d
        shl r13d, 2
        mov r15, r13
        movsxd r13, ebx
        shl r12, 2
        xor ebx, ebx
        xor r14d, r14d
cmm_LBB38_4:
        cmp r14, r13
        jg cmm_LBB38_8
        mov rax, qword[rbp - 48]
        mov rdi, qword[rax + 40]
        add rdi, rbx
        mov rax, qword[rbp - 56]
        add rax, r14
        movsxd rcx, dword[w]
        imul rcx, rax
        shl rcx, 2
        add rcx, qword[pixels]
        mov rax, qword[rbp - 64]
        lea rsi, [rcx + 4*rax]
        mov edx, r15d
        call _ZL6memmovmmj
        inc r14
        add rbx, r12
        jmp cmm_LBB38_4
cmm_LBB38_6:
        cmp edi, 30
        jne cmm_LBB38_9
        lea rax, [cmm_L_str_4]
        jmp cmm_LBB38_74
cmm_LBB38_8:
        mov rdi, qword[rbp - 48]
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z13replace_imagem
cmm_LBB38_9:
        mov r13d, dword[w]
        mov esi, dword[h]
        xor r8d, r8d
        xor r14d, r14d
cmm_LBB38_10:
        mov qword[rbp - 56], r8
        mov r15, r14
        mov qword[rbp - 88], rdi
        lea eax, [rdi - 33]
        cmp eax, 1
        ja cmm_LBB38_53
        lea rdi, [rbp - 96]
        mov ebx, esi
        call cmm_clip_count
        mov r8d, ebx
        mov r12, rax
        push 5
        pop rbx
        mov r10, r15
cmm_LBB38_12:
        test r12, r12
        jle cmm_LBB38_73
        mov r15d, r8d
        mov qword[rbp - 48], r10
        dec r12
        mov rcx, qword[rbp - 96]
        mov edi, r12d
        xor esi, esi
        xor edx, edx
        lea r8, [rbp - 104]
        call cmm_clip_read
        test rax, rax
        js cmm_LBB38_71
        mov r14, rax
        add rax, -67108865
        cmp rax, -67108834
        jb cmm_LBB38_31
        cmp dword[rbp - 104], 1
        jne cmm_LBB38_31
        mov qword[rbp - 64], r13
        mov rdi, r14
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB38_70
        mov r13, rax
        mov rcx, qword[rbp - 96]
        mov edi, r12d
        mov rsi, rax
        mov rdx, r14
        lea r8, [rbp - 104]
        call cmm_clip_read
        cmp rax, r14
        jne cmm_LBB38_32
        mov eax, dword[r13]
        cmp r14, rax
        mov r10, qword[rbp - 48]
        mov r8d, r15d
        jne cmm_LBB38_33
        cmp dword[r13 + 4], 1
        jne cmm_LBB38_33
        mov ebx, dword[r13 + 16]
        lea eax, [rbx - 24]
        test eax, -9
        jne cmm_LBB38_36
        mov edi, dword[r13 + 8]
        test edi, edi
        je cmm_LBB38_36
        mov esi, dword[r13 + 12]
        test esi, esi
        je cmm_LBB38_36
        cmp edi, 65535
        ja cmm_LBB38_36
        cmp esi, 65535
        ja cmm_LBB38_36
        shr ebx, 3
        mov rax, rsi
        imul rax, rdi
        imul rax, rbx
        add rax, 28
        cmp rax, r14
        jne cmm_LBB38_36
        cmp dword[rbp - 88], 34
        jne cmm_LBB38_39
        lea eax, [rdi - 1]
        lea ecx, [rsi - 1]
        or ecx, eax
        cmp ecx, 4095
        ja cmm_LBB38_48
        mov eax, esi
        imul eax, edi
        cmp eax, 2097153
        jae cmm_LBB38_48
        mov r14, rdi
        push 3
        pop rdx
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB38_51
        mov rdi, rax
        call _Z13replace_imagem
        and dword[view_y], 0
        and dword[view_x], 0
        mov ecx, dword[w]
        xor esi, esi
        mov r8d, dword[h]
        xor r10d, r10d
        mov r9, r14
        jmp cmm_LBB38_42
cmm_LBB38_31:
        push 7
        pop rax
        mov r10, qword[rbp - 48]
        mov r8d, r15d
        jmp cmm_LBB38_35
cmm_LBB38_32:
        mov eax, ebx
        mov r10, qword[rbp - 48]
        mov r8d, r15d
        jmp cmm_LBB38_34
cmm_LBB38_33:
        push 7
        pop rax
        jmp cmm_LBB38_34
cmm_LBB38_36:
        push 7
cmm_LBB38_37:
        pop rax
cmm_LBB38_38:
        push 5
        pop rbx
cmm_LBB38_34:
        mov ecx, dword[r13 - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdx, qword[rsi + 8*rcx]
        mov qword[r13], rdx
        mov qword[rsi + 8*rcx], r13
        mov r13, qword[rbp - 64]
cmm_LBB38_35:
        cmp eax, 7
        je cmm_LBB38_12
        jmp cmm_LBB38_72
cmm_LBB38_39:
        mov qword[rbp - 72], rsi
        mov qword[rbp - 80], rdi
        call _Z11copy_canvasv
        test rax, rax
        je cmm_LBB38_52
        mov r14, rax
        call _Z8snapshotv
        test al, al
        je cmm_LBB38_50
        mov qword[selection_base], r14
        mov rcx, qword[rbp - 64]
        mov r9, qword[rbp - 80]
        cmp ecx, r9d
        cmovge ecx, r9d
        mov dword[tool], 6
        mov rdx, qword[rbp - 72]
        cmp r15d, edx
        cmovl edx, r15d
        mov dword[selected], 1
        mov r10, qword[rbp - 48]
        mov dword[start_x], r10d
        mov rsi, qword[rbp - 56]
        mov dword[start_y], esi
        lea eax, [r10 + rcx - 1]
        mov dword[end_x], eax
        lea eax, [rsi + rdx]
        dec eax
        mov dword[end_y], eax
        mov r8d, edx
cmm_LBB38_42:
        xor eax, eax
        test ecx, ecx
        mov edx, 0
        mov qword[rbp - 64], rcx
        cmovg edx, ecx
        mov qword[rbp - 72], rdx
        test r8d, r8d
        mov ecx, 0
        cmovg ecx, r8d
        mov dword[rbp - 80], ecx
        imul r9d, ebx
        mov qword[rbp - 56], rsi
        xor edi, edi
        mov dword[rbp - 48], r8d
cmm_LBB38_43:
        cmp edi, dword[rbp - 80]
        je cmm_LBB38_49
        mov rdx, r9
        mov r8, qword[pixels]
        mov r9d, eax
        mov r15, r10
        mov r11, qword[rbp - 72]
cmm_LBB38_45:
        sub r11, 1
        jb cmm_LBB38_47
        mov r14d, r9d
        movzx ecx, word[r13 + r14 + 28]
        movzx r14d, byte[r13 + r14 + 30]
        shl r14d, 16
        or r14d, ecx
        mov ecx, dword[w]
        imul ecx, esi
        add ecx, r10d
        movsxd rcx, ecx
        mov dword[r8 + 4*rcx], r14d
        inc r10d
        add r9d, ebx
        jmp cmm_LBB38_45
cmm_LBB38_47:
        inc edi
        inc esi
        mov r9, rdx
        add eax, r9d
        mov r10, r15
        mov r8d, dword[rbp - 48]
        jmp cmm_LBB38_43
cmm_LBB38_48:
        lea rax, [cmm_L_str_5]
        mov qword[message], rax
cmm_LBB38_49:
        push 1
        jmp cmm_LBB38_37
cmm_LBB38_50:
        mov rdi, r14
        call _ZL11img_destroym
        jmp cmm_LBB38_52
cmm_LBB38_51:
        lea rax, [cmm_L_str]
        mov qword[message], rax
cmm_LBB38_52:
        push 1
        pop rax
        mov r10, qword[rbp - 48]
        mov r8d, r15d
        jmp cmm_LBB38_38
cmm_LBB38_53:
        mov eax, esi
        imul eax, r13d
        lea r14d, [rax + 2*rax]
        add r14d, 28
        mov rdi, r14
        mov ebx, esi
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB38_75
        mov r12, rax
        mov dword[rax], r14d
        mov dword[rax + 4], 1
        mov dword[rax + 8], r13d
        mov dword[rax + 12], ebx
        mov qword[rax + 16], 24
        and dword[rax + 24], 0
        add rax, 28
        xor ecx, ecx
        test r13d, r13d
        cmovle r13d, ecx
        test ebx, ebx
        cmovle ebx, ecx
        mov rdx, qword[rbp - 56]
        mov r10, r15
        mov r11d, ebx
cmm_LBB38_55:
        mov esi, r10d
        mov edi, r13d
        cmp ecx, r11d
        jne cmm_LBB38_57
        jmp cmm_LBB38_59
cmm_LBB38_56:
        mov r8, qword[pixels]
        mov r9d, dword[w]
        imul r9d, edx
        add r9d, esi
        movsxd r9, r9d
        mov ebx, dword[r8 + 4*r9]
        mov byte[rax], bl
        mov byte[rax + 1], bh
        shr ebx, 16
        mov byte[rax + 2], bl
        add rax, 3
        inc esi
cmm_LBB38_57:
        sub edi, 1
        jae cmm_LBB38_56
        inc ecx
        inc edx
        jmp cmm_LBB38_55
cmm_LBB38_59:
        mov dword[rbp - 48], r11d
        push 13
        pop rdi
        push 6
        pop rsi
        push 1
        pop r8
        mov rdx, r12
        mov rcx, r14
        call cmm_call
        test rax, rax
        je cmm_LBB38_61
        lea rbx, [cmm_L_str_7]
        jmp cmm_LBB38_69
cmm_LBB38_61:
        lea rbx, [cmm_L_str_8]
        cmp dword[rbp - 88], 32
        jne cmm_LBB38_69
        call _Z8snapshotv
        test al, al
        je cmm_LBB38_69
        xor eax, eax
        mov r9, qword[rbp - 56]
        mov r10d, dword[rbp - 48]
cmm_LBB38_64:
        cmp eax, r10d
        je cmm_LBB38_69
        mov rcx, qword[pixels]
        mov edx, r15d
        mov esi, r13d
cmm_LBB38_66:
        sub esi, 1
        jb cmm_LBB38_68
        mov edi, dword[color2]
        mov r8d, dword[w]
        imul r8d, r9d
        add r8d, edx
        movsxd r8, r8d
        mov dword[rcx + 4*r8], edi
        inc edx
        jmp cmm_LBB38_66
cmm_LBB38_68:
        inc eax
        inc r9d
        jmp cmm_LBB38_64
cmm_LBB38_69:
        mov qword[message], rbx
        mov eax, dword[r12 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r12], rdx
        mov qword[rcx + 8*rax], r12
        jmp cmm_LBB38_75
cmm_LBB38_70:
        lea rax, [cmm_L_str]
        mov qword[message], rax
        push 1
        pop rbx
cmm_LBB38_71:
        mov eax, ebx
cmm_LBB38_72:
        cmp eax, 5
        jne cmm_LBB38_75
cmm_LBB38_73:
        lea rax, [cmm_L_str_6]
cmm_LBB38_74:
        mov qword[message], rax
cmm_LBB38_75:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z28GenerateCurrentColorGradientv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, dword[color1]
        test ebx, ebx
        je cmm_LBB39_1
        mov ecx, ebx
        shr ecx, 16
        mov edx, ebx
        shr edx, 8
        mov esi, 255
        and ecx, esi
        and edx, esi
        mov eax, ebx
        and eax, esi
        add eax, edx
        add eax, ecx
        mov cx, 3
        xor edx, edx
        div cx
        sub esi, eax
        imul eax, esi, 234
        mov cx, 255
        xor edx, edx
        div cx
        or eax, 1
        movzx ecx, ax
        mov eax, 232
        cmp ecx, eax
        cmovl eax, ecx
        jmp cmm_LBB39_3
cmm_LBB39_1:
        mov eax, 233
cmm_LBB39_3:
        mov dword[gradient_marker], eax
        mov r15d, eax
        imul r12, r15, 255
        lea r13, [linear_gradient]
        xor r14d, r14d
cmm_LBB39_4:
        cmp r12, r14
        je cmm_LBB39_5
        mov eax, r14d
        xor edx, edx
        div r15d
        mov edi, ebx
        mov esi, 16777215
        mov edx, eax
        call _Z9MixColorsjjj
        mov dword[r13], eax
        add r14, 255
        add r13, 4
        jmp cmm_LBB39_4
cmm_LBB39_5:
        lea r12, [linear_gradient]
        mov dword[r12 + 4*r15], ebx
        mov r13d, 233
        sub r13d, r15d
        imul eax, r15d, 255
        mov r14d, 59160
        sub r14d, eax
cmm_LBB39_6:
        inc r15
        cmp r15, 234
        je cmm_LBB39_9
        mov eax, r14d
        cdq
        idiv r13d
        mov edi, ebx
        xor esi, esi
        mov edx, eax
        call _Z9MixColorsjjj
        mov dword[r12 + 4*r15], eax
        add r14d, -255
        jmp cmm_LBB39_6
cmm_LBB39_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z14remember_colorj:
        push rbp
        mov rbp, rsp
        cmp dword[last_used_colors], edi
        je cmm_LBB40_4
        push 48
        pop rax
        lea rcx, [last_used_colors]
cmm_LBB40_2:
        test rax, rax
        je cmm_LBB40_3
        mov edx, dword[rax + rcx - 4]
        mov dword[rax + rcx], edx
        add rax, -4
        jmp cmm_LBB40_2
cmm_LBB40_3:
        mov dword[last_used_colors], edi
cmm_LBB40_4:
        pop rbp
        ret
_Z10pick_colorjb:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        test esi, esi
        je cmm_LBB41_2
        mov dword[color2], ebx
        jmp cmm_LBB41_3
cmm_LBB41_2:
        mov dword[color1], ebx
        call _Z28GenerateCurrentColorGradientv
cmm_LBB41_3:
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z14remember_colorj
_Z10edit_colorb:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rax, [color2]
        lea rcx, [color1]
        test edi, edi
        cmovne rcx, rax
        mov eax, dword[rcx]
        mov dword[picker+12], eax
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB42_11
        mov ebx, edi
        call _ZL13cmm_load_proci
        test al, al
        je cmm_LBB42_10
        mov rax, qword[_ZZL17ColorDialog_startmE5start]
        test rax, rax
        jne cmm_LBB42_5
        mov rdx, qword[_ZL8cmm_proc]
        lea rcx, [cmm_L_str_52]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB42_10
        mov qword[_ZZL17ColorDialog_startmE5start], rax
cmm_LBB42_5:
        mov r14, qword[picker+64]
        mov qword[_ZL8cmm_proc+24], r14
        test r14, r14
        je cmm_LBB42_7
        lea rcx, [_ZL17cmm_dialog_redrawv]
        mov qword[picker+64], rcx
cmm_LBB42_7:
        mov byte[_ZL8cmm_proc+9376], 1
        lea rdi, [picker]
        call rax
        mov byte[_ZL8cmm_proc+9376], 0
        mov qword[picker+64], r14
        cmp eax, 2
        je cmm_LBB42_11
        cmp eax, 1
        jne cmm_LBB42_12
        mov edi, dword[picker+12]
        movzx esi, bl
        pop rbx
        pop r14
        pop rbp
        jmp _Z10pick_colorjb
cmm_LBB42_10:
        mov dword[picker+4], 2
cmm_LBB42_11:
        lea rax, [cmm_L_str_9]
        mov qword[message], rax
cmm_LBB42_12:
        pop rbx
        pop r14
        pop rbp
        ret
_Z12draw_palettei:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edi
        xor r14d, r14d
        push 1
        pop r15
        push 25
        pop r12
        mov r13d, edi
cmm_LBB43_1:
        cmp r14, 936
        je cmm_LBB43_2
        lea rax, [linear_gradient]
        mov r8d, dword[r14 + rax]
        mov edi, r13d
        push 72
        pop rsi
        mov edx, r15d
        mov ecx, r12d
        call _ZL7DrawBariiiij
        inc r13d
        add r14, 4
        jmp cmm_LBB43_1
cmm_LBB43_2:
        mov r14d, dword[_ZL2sc+32]
        mov eax, dword[gradient_marker]
        lea edi, [rbx + rax]
        add edi, -2
        push 69
        pop rsi
        push 5
        pop rdx
        push 1
        pop r15
        mov ecx, r15d
        mov r8d, r14d
        call _ZL7DrawBariiiij
        mov eax, dword[gradient_marker]
        lea edi, [rbx + rax]
        dec edi
        push 70
        pop rsi
        push 3
        pop rdx
        mov ecx, r15d
        mov r8d, r14d
        call _ZL7DrawBariiiij
        mov edi, dword[gradient_marker]
        add edi, ebx
        push 71
        pop rsi
        mov edx, r14d
        call _ZL8PutPixeliij
        xor r13d, r13d
        push 107
        pop r14
        push 18
        pop r15
        mov r12d, ebx
cmm_LBB43_3:
        cmp r13, 52
        je cmm_LBB43_4
        lea rax, [last_used_colors]
        mov r8d, dword[r13 + rax]
        mov edi, r12d
        mov esi, r14d
        mov edx, r15d
        mov ecx, r15d
        call _ZL7DrawBariiiij
        add r12d, 18
        add r13, 4
        jmp cmm_LBB43_3
cmm_LBB43_4:
        lea r12, [default_palette+464]
        xor r14d, r14d
        push 13
        pop r13
        push 18
        pop r15
cmm_LBB43_5:
        mov eax, r14d
        xor edx, edx
        div r13d
        cmp r14, 117
        je cmm_LBB43_9
        imul eax, eax, 234
        mov edi, ebx
        sub edi, eax
        movzx eax, r14b
        mov cl, 13
        div cl
        movzx eax, al
        imul esi, eax, 18
        add esi, 135
        mov r8d, dword[r12]
        mov edx, r15d
        mov ecx, r15d
        call _ZL7DrawBariiiij
        inc r14
        add ebx, 18
        add r12, -4
        jmp cmm_LBB43_5
cmm_LBB43_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL7DrawBariiiij:
        test edx, edx
        jle cmm_LBB44_11
        test ecx, ecx
        jle cmm_LBB44_11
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
cmm_LBB44_3:
        cmp rcx, rsi
        jle cmm_LBB44_10
        movsxd rdi, dword[frame_h]
        cmp rsi, rdi
        jge cmm_LBB44_10
        mov rdi, qword[frame]
        mov r9, rax
cmm_LBB44_6:
        cmp rdx, r9
        jle cmm_LBB44_8
        mov r10d, dword[frame_w]
        movsxd r11, r10d
        cmp r9, r11
        jge cmm_LBB44_8
        imul r10d, esi
        add r10d, r9d
        mov dword[rdi + 4*r10], r8d
        inc r9
        jmp cmm_LBB44_6
cmm_LBB44_8:
        inc rsi
        jmp cmm_LBB44_3
cmm_LBB44_10:
        mov byte[_ZL9cmm_dirty], 1
        pop rbp
cmm_LBB44_11:
        ret
_ZL8PutPixeliij:
        mov eax, dword[frame_w]
        cmp eax, edi
        jbe cmm_LBB45_5
        cmp dword[frame_h], esi
        jbe cmm_LBB45_5
        push rbp
        mov rbp, rsp
        imul eax, esi
        shl rax, 2
        movsxd rcx, edi
        add rax, qword[frame]
        bt edx, 24
        jae cmm_LBB45_4
        mov edx, dword[rax + 4*rcx]
        not edx
cmm_LBB45_4:
        and edx, 16777215
        mov dword[rax + 4*rcx], edx
        mov byte[_ZL9cmm_dirty], 1
        pop rbp
cmm_LBB45_5:
        ret
_Z13palette_clickiib:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, edx
        mov ebx, edi
        push 18
        pop rdi
        mov eax, ebx
        cdq
        idiv edi
        mov edx, eax
        lea eax, [rsi - 135]
        cmp eax, 161
        ja cmm_LBB46_2
        movzx eax, al
        mov sil, 18
        div sil
        movzx eax, al
        imul eax, eax, -13
        sub eax, edx
        cdqe
        lea rdx, [default_palette]
        mov edi, dword[rdx + 4*rax + 464]
        jmp cmm_LBB46_4
cmm_LBB46_2:
        lea eax, [rsi - 107]
        cmp eax, 17
        ja cmm_LBB46_5
        movsxd rax, edx
        lea rdx, [last_used_colors]
        mov edi, dword[rdx + 4*rax]
cmm_LBB46_4:
        movzx esi, cl
        pop rbx
        pop r14
        pop rbp
        jmp _Z10pick_colorjb
cmm_LBB46_5:
        lea eax, [rsi - 72]
        cmp eax, 24
        ja cmm_LBB46_8
        movsxd rax, ebx
        lea rdx, [linear_gradient]
        mov r14d, dword[rdx + 4*rax]
        test cl, cl
        je cmm_LBB46_7
        mov dword[color2], r14d
        mov edi, r14d
        pop rbx
        pop r14
        pop rbp
        jmp _Z14remember_colorj
cmm_LBB46_8:
        add esi, -42
        cmp esi, 21
        ja cmm_LBB46_11
        push 117
        pop rcx
        mov eax, ebx
        cdq
        idiv ecx
        cmp edx, 41
        jg cmm_LBB46_10
        mov eax, dword[color1]
        mov ecx, dword[color2]
        mov dword[color1], ecx
        mov dword[color2], eax
        pop rbx
        pop r14
        pop rbp
        jmp _Z28GenerateCurrentColorGradientv
cmm_LBB46_7:
        mov edi, r14d
        call _Z14remember_colorj
        mov dword[color1], r14d
        mov dword[gradient_marker], ebx
cmm_LBB46_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB46_10:
        add edx, -46
        cmp edx, 61
        ja cmm_LBB46_11
        xor edi, edi
        cmp ebx, 117
        setge dil
        pop rbx
        pop r14
        pop rbp
        jmp _Z10edit_colorb
_Z13select_cursorv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[tool]
        push -1
        pop rbx
        cmp eax, 6
        jg cmm_LBB47_7
        cmp dword[editing], 0
        jne cmm_LBB47_7
        cmp dword[testing], 0
        jne cmm_LBB47_7
        mov ecx, dword[_ZL5mouse]
        cmp ecx, 34
        jl cmm_LBB47_7
        mov edx, dword[area_w]
        add edx, 34
        cmp ecx, edx
        jge cmm_LBB47_7
        mov ecx, dword[_ZL5mouse+4]
        cmp ecx, 32
        jl cmm_LBB47_7
        mov edx, dword[area_h]
        add edx, 32
        cmp ecx, edx
        cmovl ebx, eax
cmm_LBB47_7:
        movsxd rax, dword[active_cursor]
        cmp ebx, eax
        je cmm_LBB47_12
        test ebx, ebx
        js cmm_LBB47_10
        mov eax, ebx
        lea rcx, [cursors]
        lea rdi, [rcx + 8*rax]
        call _ZN12CustomCursor3SetEv
        jmp cmm_LBB47_11
cmm_LBB47_10:
        lea rcx, [cursors]
        lea rdi, [rcx + 8*rax]
        call _ZN12CustomCursor7RestoreEv
cmm_LBB47_11:
        mov dword[active_cursor], ebx
cmm_LBB47_12:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN12CustomCursor3SetEv:
        push rbp
        mov rbp, rsp
        mov rdx, qword[rdi]
        push 13
        pop rdi
        mov esi, 178
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp cmm_call
        align 2, 0x90
_ZN12CustomCursor7RestoreEv:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        mov esi, 178
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp cmm_call
_Z19normalize_selectionv:
        push rbp
        mov rbp, rsp
        mov eax, dword[end_x]
        mov ecx, dword[start_x]
        cmp eax, ecx
        jge cmm_LBB50_2
        mov dword[start_x], eax
        mov dword[end_x], ecx
cmm_LBB50_2:
        mov eax, dword[end_y]
        mov ecx, dword[start_y]
        cmp eax, ecx
        jge cmm_LBB50_4
        mov dword[start_y], eax
        mov dword[end_y], ecx
cmm_LBB50_4:
        pop rbp
        ret
_Z16inside_selectionii:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp dword[selected], 0
        je cmm_LBB51_5
        cmp dword[start_x], edi
        jg cmm_LBB51_5
        cmp dword[end_x], edi
        jl cmm_LBB51_5
        cmp dword[start_y], esi
        jg cmm_LBB51_5
        cmp dword[end_y], esi
        setge al
cmm_LBB51_5:
        pop rbp
        ret
_Z20begin_selection_editv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call _Z19normalize_selectionv
        mov eax, dword[start_x]
        mov dword[source_x], eax
        mov eax, dword[start_y]
        mov dword[source_y], eax
        cmp qword[selection_base], 0
        jne cmm_LBB52_3
        call _Z11copy_canvasv
        mov qword[selection_base], rax
        test rax, rax
        je cmm_LBB52_2
cmm_LBB52_3:
        call _Z11copy_canvasv
        test rax, rax
        je cmm_LBB52_2
        mov rbx, rax
        call _Z16remember_picturev
        mov qword[picture], rbx
        mov rax, qword[rbx + 40]
        mov qword[pixels], rax
        mov al, 1
        jmp cmm_LBB52_5
cmm_LBB52_2:
        xor eax, eax
cmm_LBB52_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z14move_selectionii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, edi
        mov r15d, dword[end_x]
        mov eax, dword[start_x]
        sub r15d, eax
        lea r8d, [r15 + 1]
        mov edx, dword[end_y]
        mov ecx, dword[start_y]
        sub edx, ecx
        mov dword[rbp - 44], edx
        not edx
        mov edi, dword[w]
        mov dword[rbp - 48], r8d
        sub edi, r8d
        xor r13d, r13d
        test r14d, r14d
        cmovle r14d, r13d
        cmp r14d, edi
        cmovge r14d, edi
        add edx, dword[h]
        test esi, esi
        cmovg r13d, esi
        cmp r13d, edx
        cmovge r13d, edx
        cmp r14d, eax
        jne cmm_LBB53_2
        cmp r13d, ecx
        je cmm_LBB53_9
cmm_LBB53_2:
        cmp dword[dragging], 3
        jne cmm_LBB53_7
        mov rax, qword[selection_base]
cmm_LBB53_4:
        mov rdi, qword[pixels]
        mov rsi, qword[rax + 40]
        mov edx, dword[w]
        imul edx, dword[h]
        shl edx, 2
        call _ZL6memmovmmj
        movsxd rax, dword[past_count]
        lea rcx, [history]
        mov rax, qword[rcx + 8*rax - 8]
        mov rbx, qword[rax + 40]
        mov dword[rbp - 52], r14d
        movsxd r14, r14d
        shl dword[rbp - 48], 2
        xor r12d, r12d
cmm_LBB53_5:
        cmp r12d, dword[rbp - 44]
        jg cmm_LBB53_6
        lea eax, [r12 + r13]
        mov ecx, dword[w]
        imul eax, ecx
        cdqe
        shl rax, 2
        add rax, qword[pixels]
        lea rdi, [rax + 4*r14]
        mov eax, dword[source_y]
        add eax, r12d
        imul eax, ecx
        cdqe
        lea rax, [rbx + 4*rax]
        movsxd rcx, dword[source_x]
        lea rsi, [rax + 4*rcx]
        mov edx, dword[rbp - 48]
        call _ZL6memmovmmj
        inc r12d
        jmp cmm_LBB53_5
cmm_LBB53_6:
        mov eax, dword[rbp - 52]
        mov dword[start_x], eax
        mov dword[start_y], r13d
        add r15d, eax
        mov dword[end_x], r15d
        mov eax, dword[rbp - 44]
        add eax, r13d
        mov dword[end_y], eax
        jmp cmm_LBB53_9
cmm_LBB53_7:
        call _Z20begin_selection_editv
        test al, al
        je cmm_LBB53_8
        mov dword[dragging], 3
        cmp byte[cut_source], 0
        mov rax, qword[selection_base]
        je cmm_LBB53_4
        mov rcx, qword[rax + 40]
        xor edx, edx
cmm_LBB53_12:
        cmp edx, dword[rbp - 44]
        jg cmm_LBB53_4
        xor esi, esi
cmm_LBB53_14:
        cmp esi, r15d
        jg cmm_LBB53_15
        mov edi, dword[color2]
        mov r8d, dword[source_y]
        add r8d, edx
        imul r8d, dword[w]
        add r8d, dword[source_x]
        add r8d, esi
        movsxd r8, r8d
        mov dword[rcx + 4*r8], edi
        inc esi
        jmp cmm_LBB53_14
cmm_LBB53_15:
        inc edx
        jmp cmm_LBB53_12
cmm_LBB53_8:
        and dword[dragging], 0
cmm_LBB53_9:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z19transform_selectioni:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, edi
        call _Z19normalize_selectionv
        mov r14d, dword[end_x]
        sub r14d, dword[start_x]
        mov eax, dword[end_y]
        sub eax, dword[start_y]
        lea r15d, [rbx - 19]
        cmp r15d, 1
        ja cmm_LBB54_5
        cmp r14d, dword[h]
        jge cmm_LBB54_3
        cmp eax, dword[w]
        jge cmm_LBB54_3
cmm_LBB54_5:
        mov qword[rbp - 56], rax
        call _Z20begin_selection_editv
        mov r9, qword[rbp - 56]
        test al, al
        je cmm_LBB54_4
        lea r12d, [r14 + 1]
        lea r13d, [r9 + 1]
        movsxd rax, dword[past_count]
        lea rcx, [history]
        mov rax, qword[rcx + 8*rax - 8]
        mov ecx, r15d
        mov r15, qword[rax + 40]
        cmp ecx, 1
        ja cmm_LBB54_8
        mov eax, dword[start_x]
        mov edx, dword[w]
        mov ecx, edx
        sub ecx, r13d
        cmp eax, ecx
        cmovl ecx, eax
        mov dword[start_x], ecx
        mov eax, dword[start_y]
        mov r8d, dword[h]
        mov esi, r8d
        sub esi, r12d
        cmp eax, esi
        cmovl esi, eax
        mov dword[start_y], esi
        add ecx, r9d
        mov dword[end_x], ecx
        add esi, r14d
        mov dword[end_y], esi
        mov rdi, qword[pixels]
        mov rax, qword[selection_base]
        mov rsi, qword[rax + 40]
        imul edx, r8d
        shl edx, 2
        call _ZL6memmovmmj
        mov r9, qword[rbp - 56]
cmm_LBB54_8:
        xor edi, edi
cmm_LBB54_9:
        mov r8d, r9d
        sub r8d, edi
        jl cmm_LBB54_4
        lea eax, [rdi + 1]
        mov dword[rbp - 44], eax
        lea eax, [rdi + r9]
        mov dword[rbp - 60], eax
        xor r9d, r9d
        mov r10, qword[pixels]
        xor r11d, r11d
cmm_LBB54_11:
        cmp r11d, r14d
        jg cmm_LBB54_12
        cmp ebx, 13
        je cmm_LBB54_18
        cmp ebx, 14
        je cmm_LBB54_20
        cmp ebx, 15
        je cmm_LBB54_21
        mov edx, r11d
        mov eax, edi
        cmp ebx, 16
        jne cmm_LBB54_23
        mov eax, dword[rbp - 44]
        jmp cmm_LBB54_22
cmm_LBB54_20:
        lea eax, [r11 + 1]
        jmp cmm_LBB54_19
cmm_LBB54_21:
        mov eax, dword[rbp - 60]
cmm_LBB54_22:
        cdq
        idiv r13d
        mov eax, edx
        mov edx, r11d
        jmp cmm_LBB54_23
cmm_LBB54_18:
        lea eax, [r14 + r11]
cmm_LBB54_19:
        cdq
        idiv r12d
        mov eax, edi
cmm_LBB54_23:
        lea esi, [r14 + r9]
        cmp ebx, 17
        cmove edx, esi
        cmp ebx, 18
        cmove eax, r8d
        cmp ebx, 19
        cmove edx, edi
        cmove eax, esi
        cmp ebx, 20
        cmove edx, r8d
        cmove eax, r11d
        mov esi, dword[w]
        mov ecx, dword[source_y]
        add ecx, edi
        imul ecx, esi
        add ecx, dword[source_x]
        add ecx, r11d
        movsxd rcx, ecx
        mov ecx, dword[r15 + 4*rcx]
        add eax, dword[start_y]
        imul eax, esi
        add edx, dword[start_x]
        add edx, eax
        movsxd rax, edx
        mov dword[r10 + 4*rax], ecx
        inc r11d
        dec r9d
        jmp cmm_LBB54_11
cmm_LBB54_12:
        mov eax, dword[rbp - 44]
        mov edi, eax
        mov r9, qword[rbp - 56]
        jmp cmm_LBB54_9
cmm_LBB54_3:
        lea rax, [cmm_L_str_10]
        mov qword[message], rax
cmm_LBB54_4:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z16delete_selectionv:
        push rbp
        mov rbp, rsp
        call _Z19normalize_selectionv
        call _Z8snapshotv
        test al, al
        je cmm_LBB55_7
        mov eax, dword[start_y]
cmm_LBB55_2:
        cmp eax, dword[end_y]
        jg cmm_LBB55_7
        movsxd rcx, dword[start_x]
        mov rdx, qword[pixels]
        movsxd rsi, eax
cmm_LBB55_4:
        cmp ecx, dword[end_x]
        jg cmm_LBB55_5
        mov edi, dword[color2]
        movsxd r8, dword[w]
        imul r8, rsi
        add r8, rcx
        mov dword[rdx + 4*r8], edi
        inc rcx
        jmp cmm_LBB55_4
cmm_LBB55_5:
        inc eax
        jmp cmm_LBB55_2
cmm_LBB55_7:
        pop rbp
        ret
_Z14grab_selectionii:
        push rbp
        mov rbp, rsp
        sub edi, dword[start_x]
        mov dword[grab_x], edi
        sub esi, dword[start_y]
        mov dword[grab_y], esi
        call cmm_key_modifiers
        test al, 3
        setne byte[cut_source]
        mov dword[dragging], 2
        pop rbp
        ret
_Z9read_iconPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        call _ZL13img_from_fileIPKcEmT_
        test rax, rax
        je cmm_LBB57_1
        mov r14, rax
        mov eax, dword[rax + 4]
        mov ecx, dword[r14 + 8]
        lea edx, [rax - 1]
        lea esi, [rcx - 1]
        or esi, edx
        xor r15d, r15d
        cmp esi, 4095
        ja cmm_LBB57_5
        imul ecx, eax
        cmp ecx, 2097152
        ja cmm_LBB57_5
        push 3
        pop rdx
        mov rdi, r14
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call _ZL17img_convert_layermmjmj
        mov r15, rax
cmm_LBB57_5:
        mov rdi, r14
        call _ZL11img_destroym
        test r15, r15
        je cmm_LBB57_6
        mov rdi, r15
        call _Z13replace_imagem
        xor eax, eax
        mov rcx, qword[pixels]
cmm_LBB57_8:
        movsxd rdx, dword[w]
        movsxd rsi, dword[h]
        imul rsi, rdx
        cmp rax, rsi
        jge cmm_LBB57_9
        mov byte[rcx + 4*rax + 3], 0
        inc rax
        jmp cmm_LBB57_8
cmm_LBB57_9:
        lea rax, [path]
        cmp rbx, rax
        je cmm_LBB57_11
        lea rdi, [path]
        mov esi, 4096
        mov rdx, rbx
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB57_11:
        mov byte[info], 0
        mov dword[preferred_zoom], 11
        and dword[view_y], 0
        and dword[view_x], 0
        lea rax, [cmm_L_str_13]
        jmp cmm_LBB57_12
cmm_LBB57_1:
        lea rax, [cmm_L_str_11]
        jmp cmm_LBB57_12
cmm_LBB57_6:
        lea rax, [cmm_L_str_12]
cmm_LBB57_12:
        mov qword[message], rax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_ZL13img_from_fileIPKcEmT_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 48
        mov r14, rdi
        push 34
        pop rdi
        lea rdx, [rbp - 56]
        push 40
        pop rcx
        mov rsi, r14
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB58_2
cmm_LBB58_1:
        xor ebx, ebx
cmm_LBB58_3:
        xor esi, esi
cmm_LBB58_11:
        mov rdi, rbx
        call _ZL10img_decodemjj
        test rbx, rbx
        je cmm_LBB58_13
        mov ecx, dword[rbx - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rbx], rsi
        mov qword[rdx + 8*rcx], rbx
cmm_LBB58_13:
        add rsp, 48
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB58_2:
        xor ebx, ebx
        test byte[rbp - 56], 24
        jne cmm_LBB58_3
        mov rdi, qword[rbp - 24]
        mov eax, 4294967294
        mov esi, 0
        cmp rdi, rax
        ja cmm_LBB58_11
        inc rdi
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB58_1
        mov rbx, rax
        mov rcx, qword[rbp - 24]
        test rcx, rcx
        je cmm_LBB58_7
        push 31
        pop rdi
        mov rsi, r14
        mov rdx, rbx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB58_9
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
        jmp cmm_LBB58_1
cmm_LBB58_7:
        xor eax, eax
        jmp cmm_LBB58_10
cmm_LBB58_9:
        mov rax, qword[rbp - 24]
cmm_LBB58_10:
        mov byte[rbx + rax], 0
        mov esi, dword[rbp - 24]
        jmp cmm_LBB58_11
_ZL17img_convert_layermmjmj:
        test rdi, rdi
        je cmm_LBB59_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rsi
        mov rbx, rdi
        cmp edx, 7
        ja cmm_LBB59_6
        mov eax, 140
        bt eax, edx
        jae cmm_LBB59_6
        xor esi, esi
        jmp cmm_LBB59_7
cmm_LBB59_1:
        xor eax, eax
        ret
cmm_LBB59_6:
        mov sil, 1
cmm_LBB59_7:
        cmp edx, 6
        setne dil
        xor eax, eax
        test r8d, r8d
        jne cmm_LBB59_24
        test rcx, rcx
        jne cmm_LBB59_24
        and dil, sil
        jne cmm_LBB59_24
        mov edi, dword[rbx + 4]
        mov esi, dword[rbx + 8]
        test r14, r14
        je cmm_LBB59_16
        cmp dword[r14 + 4], edi
        jne cmm_LBB59_12
        cmp dword[r14 + 8], esi
        jne cmm_LBB59_12
        cmp dword[r14 + 32], edx
        jne cmm_LBB59_12
        cmp qword[r14 + 40], 0
        jne cmm_LBB59_17
cmm_LBB59_12:
        xor eax, eax
        jmp cmm_LBB59_24
cmm_LBB59_16:
        call _ZL10img_createjjj
        mov r14, rax
        test rax, rax
        je cmm_LBB59_12
cmm_LBB59_17:
        xor r15d, r15d
cmm_LBB59_18:
        cmp r15d, dword[rbx + 8]
        jae cmm_LBB59_23
        xor r12d, r12d
cmm_LBB59_20:
        cmp r12d, dword[rbx + 4]
        jae cmm_LBB59_21
        mov rdi, rbx
        mov esi, r12d
        mov edx, r15d
        call _ZL9img_pixelPK12libimg_imagejj
        mov rdi, r14
        mov esi, r12d
        mov edx, r15d
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        inc r12d
        jmp cmm_LBB59_20
cmm_LBB59_21:
        inc r15d
        jmp cmm_LBB59_18
cmm_LBB59_23:
        mov rax, r14
cmm_LBB59_24:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL16cmm_string_write9CmmOutputmbm:
        test rdx, rdx
        je cmm_LBB60_13
        test rsi, rsi
        je cmm_LBB60_13
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        test cl, cl
        je cmm_LBB60_3
cmm_LBB60_7:
        cmp rsi, rbx
        je cmm_LBB60_12
        cmp byte[rdi + rbx], 0
        je cmm_LBB60_3
        inc rbx
        jmp cmm_LBB60_7
cmm_LBB60_3:
        sub rsi, rbx
        xor r14d, r14d
cmm_LBB60_4:
        cmp rsi, r14
        je cmm_LBB60_12
        cmp byte[rdx + r14], 0
        je cmm_LBB60_10
        inc r14
        jmp cmm_LBB60_4
cmm_LBB60_10:
        cmp rsi, r14
        je cmm_LBB60_12
        add rbx, rdi
        mov rdi, rbx
        mov rsi, rdx
        mov edx, r14d
        call _ZL6memmovmmj
        mov byte[r14 + rbx], 0
cmm_LBB60_12:
        pop rbx
        pop r14
        pop rbp
cmm_LBB60_13:
        ret
_Z9save_iconPKcbb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edx
        mov ebx, esi
        mov r15, rdi
        mov rdi, qword[picture]
        push 2
        pop rdx
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call _ZL17img_convert_layermmjmj
        test rax, rax
        je cmm_LBB61_1
        mov r12, rax
        movzx eax, bl
        lea esi, [4*rax + 1]
        lea rdx, [rbp - 44]
        mov rdi, r12
        call _ZL10img_encodemjjRj
        mov rbx, rax
        mov rdi, r12
        call _ZL11img_destroym
        test rbx, rbx
        je cmm_LBB61_3
        movzx ecx, r14b
        xor r14d, r14d
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB61_11
        mov r12d, dword[rbp - 44]
        mov r15d, 16384
        mov r13d, r12d
cmm_LBB61_6:
        cmp r14d, r12d
        jae cmm_LBB61_9
        mov edx, r14d
        add rdx, rbx
        cmp r13d, r15d
        mov eax, 16384
        cmovl eax, r13d
        movsxd rcx, eax
        push 11
        pop rdi
        push 7
        pop rsi
        xor r8d, r8d
        call cmm_call
        add r14d, r15d
        add r13d, -16384
        test rax, rax
        je cmm_LBB61_6
        jmp cmm_LBB61_8
cmm_LBB61_1:
        lea rax, [cmm_L_str]
        mov qword[message], rax
        xor r14d, r14d
        jmp cmm_LBB61_13
cmm_LBB61_3:
        lea rax, [cmm_L_str_14]
        xor r14d, r14d
        jmp cmm_LBB61_12
cmm_LBB61_9:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB61_10
cmm_LBB61_8:
        xor r14d, r14d
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB61_11:
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
        lea rcx, [cmm_L_str_15]
        lea rax, [cmm_L_str_16]
        test r14b, r14b
        cmovne rax, rcx
cmm_LBB61_12:
        mov qword[message], rax
cmm_LBB61_13:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB61_10:
        mov r14b, 1
        jmp cmm_LBB61_11
_ZL10img_encodemjjRj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        and dword[rdx], 0
        test rdi, rdi
        je cmm_LBB62_27
        cmp qword[rdi + 40], 0
        je cmm_LBB62_27
        mov r12d, dword[rdi + 4]
        test r12, r12
        je cmm_LBB62_27
        xor r14d, r14d
        cmp r12d, 65535
        ja cmm_LBB62_28
        mov qword[rbp - 56], rdx
        mov edx, dword[rdi + 8]
        lea eax, [rdx - 65536]
        cmp eax, -65535
        jb cmm_LBB62_28
        mov r13d, esi
        mov eax, dword[rdi + 32]
        mov ecx, eax
        and ecx, -2
        cmp ecx, 2
        je cmm_LBB62_9
        cmp ecx, 6
        jne cmm_LBB62_27
        xor r14d, r14d
        push 2
        pop rdx
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call _ZL17img_convert_layermmjmj
        test rax, rax
        je cmm_LBB62_28
        mov rbx, rax
        mov rdi, rax
        mov esi, r13d
        mov rdx, qword[rbp - 56]
        call _ZL10img_encodemjjRj
        mov r14, rax
        mov rdi, rbx
        call _ZL11img_destroym
        jmp cmm_LBB62_28
cmm_LBB62_9:
        cmp r13d, 1
        mov qword[rbp - 48], rdi
        je cmm_LBB62_23
        cmp r13d, 11
        je cmm_LBB62_16
        cmp r13d, 5
        jne cmm_LBB62_27
        cmp eax, 2
        je cmm_LBB62_39
        cmp eax, 3
        jne cmm_LBB62_40
        push 4
        jmp cmm_LBB62_15
cmm_LBB62_16:
        imul r12, rdx
        lea rdi, [r12 + 2*r12]
        add rdi, 19
        call _ZL16cmm_try_allocatem
        xor r14d, r14d
        test rax, rax
        je cmm_LBB62_28
        mov r12, rax
        mov word[rax], 13904
        mov rdi, rax
        add rdi, 3
        mov r15b, 10
        mov byte[rax + 2], r15b
        mov rbx, qword[rbp - 48]
        mov esi, dword[rbx + 4]
        call _ZL11img_decimalPhj
        mov byte[rax], 32
        lea rdi, [rax + 1]
        mov esi, dword[rbx + 8]
        call _ZL11img_decimalPhj
        mov rdx, rbx
        mov rbx, rax
        mov dword[rax], 892678666
        mov byte[rax + 4], r15b
        add rbx, 5
        mov r15, qword[rbp - 56]
cmm_LBB62_18:
        cmp r14d, dword[rdx + 8]
        jae cmm_LBB62_29
        xor r13d, r13d
cmm_LBB62_20:
        cmp r13d, dword[rdx + 4]
        jae cmm_LBB62_22
        mov rdi, qword[rbp - 48]
        mov esi, r13d
        mov edx, r14d
        call _ZL9img_pixelPK12libimg_imagejj
        mov rdx, qword[rbp - 48]
        mov ecx, eax
        shr ecx, 16
        mov byte[rbx], cl
        mov byte[rbx + 1], ah
        mov byte[rbx + 2], al
        add rbx, 3
        inc r13d
        jmp cmm_LBB62_20
cmm_LBB62_22:
        inc r14d
        jmp cmm_LBB62_18
cmm_LBB62_23:
        lea rbx, [r12 + 2*r12]
        add rbx, 3
        and ebx, -4
        imul rdx, rbx
        add rdx, 54
        mov rdi, rdx
        mov r15, rdx
        call _ZL16cmm_try_allocatem
        test rax, rax
        mov rcx, qword[rbp - 56]
        je cmm_LBB62_27
        mov r14, rax
        mov dword[rcx], r15d
        xor eax, eax
        mov rdx, qword[rbp - 48]
cmm_LBB62_25:
        cmp rax, 54
        je cmm_LBB62_30
        mov byte[r14 + rax], 0
        inc rax
        jmp cmm_LBB62_25
cmm_LBB62_27:
        xor r14d, r14d
cmm_LBB62_28:
        mov rax, r14
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB62_29:
        sub ebx, r12d
        mov dword[r15], ebx
        mov r14, r12
        jmp cmm_LBB62_28
cmm_LBB62_30:
        mov word[r14], 19778
        mov eax, dword[rcx]
        mov dword[r14 + 2], eax
        mov byte[r14 + 10], 54
        mov byte[r14 + 14], 40
        mov eax, dword[rdx + 4]
        mov dword[r14 + 18], eax
        mov eax, dword[rdx + 8]
        mov dword[r14 + 22], eax
        mov byte[r14 + 26], 1
        mov byte[r14 + 28], 24
        mov eax, dword[rcx]
        add eax, -54
        mov dword[r14 + 34], eax
        mov rcx, r14
        add rcx, 54
        xor eax, eax
        push -1
        pop rsi
        mov qword[rbp - 80], rbx
        mov qword[rbp - 72], rcx
cmm_LBB62_31:
        mov r13d, dword[rdx + 8]
        cmp eax, r13d
        jae cmm_LBB62_28
        mov dword[rbp - 56], esi
        mov qword[rbp - 64], rax
        mov r15d, eax
        not r15d
        add r15d, r13d
        imul r15d, ebx
        add r15, rcx
        push 2
        pop rax
        mov r12d, eax
        xor ebx, ebx
cmm_LBB62_33:
        mov eax, dword[rdx + 4]
        cmp rbx, rax
        jae cmm_LBB62_35
        mov rdi, qword[rbp - 48]
        mov esi, ebx
        mov rdx, qword[rbp - 64]
        call _ZL9img_pixelPK12libimg_imagejj
        mov rdx, qword[rbp - 48]
        lea ecx, [r12 - 2]
        mov rsi, r15
        mov byte[r15 + rcx], al
        lea ecx, [r12 - 1]
        mov byte[rsi + rcx], ah
        shr eax, 16
        mov ecx, r12d
        mov byte[r15 + rcx], al
        inc rbx
        add r12d, 3
        jmp cmm_LBB62_33
cmm_LBB62_35:
        lea eax, [rax + 2*rax]
        mov esi, dword[rbp - 56]
        add r13d, esi
        mov rbx, qword[rbp - 80]
        imul r13d, ebx
        mov rcx, qword[rbp - 72]
        add r13, rcx
cmm_LBB62_36:
        cmp rax, rbx
        jae cmm_LBB62_38
        mov byte[r13 + rax], 0
        inc rax
        jmp cmm_LBB62_36
cmm_LBB62_38:
        mov rax, qword[rbp - 64]
        inc eax
        dec esi
        jmp cmm_LBB62_31
cmm_LBB62_39:
        push 3
cmm_LBB62_15:
        pop r13
        jmp cmm_LBB62_41
cmm_LBB62_40:
        xor r13d, r13d
        cmp eax, 7
        sete r13b
cmm_LBB62_41:
        imul r12d, r13d
        lea r15d, [r12 + 1]
        imul r15, rdx
        lea rax, [r15 + 65534]
        xor r14d, r14d
        mov ecx, 65535
        xor edx, edx
        div rcx
        lea rbx, [rax + 4*rax]
        lea rdi, [r15 + rbx]
        add rdi, 63
        mov qword[rbp - 80], rdi
        call _ZL16cmm_try_allocatem
        test rax, rax
        mov rdx, qword[rbp - 48]
        je cmm_LBB62_28
        mov rcx, 727905341920923785
        mov qword[rax], rcx
        mov ecx, dword[rdx + 4]
        bswap ecx
        mov dword[rax + 16], ecx
        mov rsi, rbx
        mov ebx, dword[rdx + 8]
        mov ecx, ebx
        shr ecx, 24
        mov byte[rax + 20], cl
        mov ecx, ebx
        shr ecx, 16
        mov byte[rax + 21], cl
        mov byte[rax + 22], bh
        mov byte[rax + 23], bl
        mov byte[rax + 24], 8
        cmp r13d, 4
        sete cl
        shl cl, 2
        or cl, 2
        mov byte[rax + 25], cl
        mov byte[rax + 28], 0
        and word[rax + 26], 0
        lea rcx, [r15 + rsi]
        add rcx, 6
        mov qword[rbp - 96], rcx
        mov rbx, rdx
        mov qword[rbp - 72], rax
        mov rdi, rax
        add rdi, 8
        push 13
        pop rdx
        mov esi, 1229472850
        call _ZL9img_chunkPhjj
        mov rdi, rax
        mov word[rax + 8], 376
        mov qword[rbp - 88], rax
        add rdi, 10
        mov rsi, qword[rbx + 40]
        push 1
        pop rbx
        mov r9d, -65521
        mov r10d, 65521
        xor ecx, ecx
        xor edx, edx
        mov r11, r12
cmm_LBB62_43:
        mov rax, qword[rbp - 48]
        cmp edx, dword[rax + 8]
        jae cmm_LBB62_53
        mov dword[rbp - 64], edx
        push -1
        pop rax
cmm_LBB62_45:
        cmp r12d, eax
        je cmm_LBB62_52
        test ecx, ecx
        jne cmm_LBB62_48
        mov ecx, 65535
        cmp r15, rcx
        cmovb rcx, r15
        cmp r15, 65536
        setb byte[rdi]
        mov byte[rdi + 1], cl
        mov byte[rdi + 2], ch
        mov edx, ecx
        not edx
        mov byte[rdi + 3], dl
        mov byte[rdi + 4], dh
        add rdi, 5
        sub r15, rcx
cmm_LBB62_48:
        mov r8d, eax
        inc r8d
        jne cmm_LBB62_50
        xor eax, eax
        jmp cmm_LBB62_51
cmm_LBB62_50:
        xor edx, edx
        div r13d
        push 2
        pop rax
        sub eax, edx
        cmp edx, 3
        cmove eax, edx
        mov al, byte[rsi + rax]
        inc edx
        cmp edx, r13d
        mov edx, 0
        cmove edx, r13d
        add rsi, rdx
cmm_LBB62_51:
        mov byte[rdi], al
        inc rdi
        dec ecx
        movzx eax, al
        add ebx, eax
        lea edx, [rbx + r9]
        cmp ebx, r10d
        cmovb edx, ebx
        add r14d, edx
        lea r12d, [r14 + r9]
        cmp r14d, r10d
        cmovb r12d, r14d
        mov eax, r8d
        mov ebx, edx
        mov r14d, r12d
        mov r12, r11
        jmp cmm_LBB62_45
cmm_LBB62_52:
        mov edx, dword[rbp - 64]
        inc edx
        jmp cmm_LBB62_43
cmm_LBB62_53:
        shl r14d, 16
        or r14d, ebx
        mov eax, r14d
        shr eax, 24
        mov byte[rdi], al
        shr r14d, 16
        mov byte[rdi + 1], r14b
        mov byte[rdi + 2], bh
        mov byte[rdi + 3], bl
        mov rdi, qword[rbp - 88]
        mov esi, 1229209940
        mov rdx, qword[rbp - 96]
        call _ZL9img_chunkPhjj
        mov rdi, rax
        mov esi, 1229278788
        xor edx, edx
        call _ZL9img_chunkPhjj
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 80]
        mov dword[rax], ecx
        mov r14, qword[rbp - 72]
        jmp cmm_LBB62_28
_Z10save_namedb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edi
        mov byte[info], 0
        test edi, edi
        je cmm_LBB63_4
        lea r14, [save_path]
        lea rdx, [path]
        mov esi, 4096
        mov rdi, r14
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdi, [save_dialog]
        call _ZL16OpenDialog_startm
        cmp eax, 1
        je cmm_LBB63_5
        cmp eax, 2
        jne cmm_LBB63_12
        lea rax, [cmm_L_str_17]
        jmp cmm_LBB63_11
cmm_LBB63_4:
        lea r14, [path]
cmm_LBB63_5:
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        cmp eax, 4
        jl cmm_LBB63_7
        mov eax, eax
        lea r15, [r14 + rax]
        add r15, -4
        lea rsi, [cmm_L_str_18]
        mov rdi, r15
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        sete r12b
        lea rsi, [cmm_L_str_19]
        mov rdi, r15
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        sete al
        jmp cmm_LBB63_8
cmm_LBB63_7:
        xor r12d, r12d
        xor eax, eax
cmm_LBB63_8:
        test r12b, r12b
        jne cmm_LBB63_13
        test al, al
        jne cmm_LBB63_13
        lea rax, [cmm_L_str_20]
cmm_LBB63_11:
        mov qword[message], rax
cmm_LBB63_12:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB63_13:
        movzx esi, r12b
        mov rdi, r14
        xor edx, edx
        call _Z9save_iconPKcbb
        test al, al
        je cmm_LBB63_12
        test bl, bl
        je cmm_LBB63_12
        lea rdi, [path]
        lea rdx, [save_path]
        mov esi, 4096
        xor ecx, ecx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZL16cmm_string_write9CmmOutputmbm
_ZL16OpenDialog_startm:
        push rbp
        mov rbp, rsp
        push 1
        pop rsi
        pop rbp
        jmp _ZL10cmm_dialogP10opendialogb
_ZL15cmm_str_comparePKhS0_ji:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
cmm_LBB65_1:
        cmp ecx, -1
        je cmm_LBB65_5
        movzx r8d, byte[rdi + rcx]
        lea edx, [r8 - 65]
        lea r9d, [r8 + 32]
        cmp dl, 26
        movzx edx, r9b
        cmovae edx, r8d
        movzx r9d, byte[rsi + rcx]
        lea r8d, [r9 - 65]
        lea r10d, [r9 + 32]
        cmp r8b, 26
        movzx r8d, r10b
        cmovae r8d, r9d
        cmp dl, r8b
        jne cmm_LBB65_4
        inc rcx
        test dl, dl
        jne cmm_LBB65_1
cmm_LBB65_4:
        movzx ecx, r8b
        movzx eax, dl
        sub eax, ecx
cmm_LBB65_5:
        pop rbp
        ret
_Z11export_iconv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        push 1
        pop r13
        lea r12, [cmm_L_str_23]
        lea r14, [rbp - 144]
        push 64
        pop r15
        mov ebx, r13d
cmm_LBB66_1:
        cmp ebx, 10000
        je cmm_LBB66_5
        push 34
        pop rdi
        lea rsi, [cmm_L_str_21]
        lea rdx, [rbp - 80]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test byte[rbp - 80], 16
        mov rdx, r12
        lea rcx, [cmm_L_str_22]
        cmovne rdx, rcx
        test eax, eax
        cmovne rdx, r12
        mov rdi, r14
        mov rsi, r15
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, ebx
        call _ZL4itoai
        mov rdi, r14
        mov rsi, r15
        mov rdx, rax
        mov ecx, r13d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov rdi, r14
        mov rsi, r15
        lea rdx, [cmm_L_str_18]
        mov ecx, r13d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov rdi, r14
        call _ZL11file_existsIPcEbT_
        inc ebx
        test al, al
        jne cmm_LBB66_1
        lea rdi, [rbp - 144]
        push 1
        pop rdx
        mov esi, edx
        call _Z9save_iconPKcbb
        test al, al
        je cmm_LBB66_6
        lea rdi, [info]
        push 96
        pop rsi
        lea rdx, [rbp - 144]
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        jmp cmm_LBB66_6
cmm_LBB66_5:
        lea rax, [cmm_L_str_24]
        mov qword[message], rax
cmm_LBB66_6:
        add rsp, 104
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
cmm_LBB67_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB67_1
        test edi, edi
        js cmm_LBB67_4
        inc rcx
        jmp cmm_LBB67_5
cmm_LBB67_4:
        mov byte[rcx], 45
cmm_LBB67_5:
        mov rax, rcx
        pop rbp
        ret
_ZL11file_existsIPcEbT_:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        mov rsi, rdi
        push 34
        pop rdi
        lea rdx, [rbp - 40]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        sete al
        add rsp, 48
        pop rbp
        ret
_Z9hex_digiti:
        push rbp
        mov rbp, rsp
        lea ecx, [rdi + 55]
        lea eax, [rdi + 48]
        cmp edi, 10
        cmovge eax, ecx
        pop rbp
        ret
_Z6swatchij:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r8d, esi
        mov ebx, edi
        push 20
        pop rcx
        xor eax, eax
cmm_LBB70_1:
        cmp rax, 6
        je cmm_LBB70_2
        mov edx, r8d
        shr edx, cl
        and edx, 15
        lea esi, [rdx + 55]
        lea edi, [rdx + 48]
        cmp edx, 10
        cmovae edi, esi
        mov byte[rbp + rax - 39], dil
        inc rax
        add ecx, -4
        jmp cmm_LBB70_1
cmm_LBB70_2:
        lea r14, [rbp - 39]
        mov byte[r14 + 6], 0
        push 42
        pop r15
        push 22
        pop r12
        mov edi, ebx
        mov esi, r15d
        mov edx, r15d
        mov ecx, r12d
        call _ZL7DrawBariiiij
        mov r8d, dword[_ZL2sc+36]
        mov edi, ebx
        mov esi, r15d
        mov edx, r15d
        mov ecx, r12d
        call _ZL13DrawRectangleiiiij
        lea edi, [rbx + 46]
        mov r8d, dword[_ZL2sc+36]
        push 62
        pop rdx
        mov esi, r15d
        mov ecx, r12d
        call _ZL13DrawRectangleiiiij
        add ebx, 53
        mov ecx, dword[_ZL2sc+32]
        push 46
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov r8, r14
        call _ZL9WriteTextiiijm
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL13DrawRectangleiiiij:
        push rbp
        mov rbp, rsp
        mov r9d, r8d
        pop rbp
        jmp _ZL15DrawRectangle3Diiiijj
_ZL9WriteTextiiijm:
        push rbp
        mov rbp, rsp
        test r8, r8
        je cmm_LBB72_1
        pop rbp
        jmp _ZL9WriteTextiiijPKc
cmm_LBB72_1:
        pop rbp
        ret
_Z11icon_buttoniiiib:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, r8d
        mov r13d, ecx
        mov r14d, edx
        mov r15d, esi
        mov ebx, edi
        lea rax, [_ZL2sc+8]
        lea rcx, [_ZL2sc+20]
        test r8d, r8d
        cmovne rcx, rax
        mov r8d, dword[rcx]
        push 26
        pop rdx
        push 25
        pop rcx
        mov edi, esi
        mov esi, r14d
        call _ZL7DrawBariiiij
        mov rdi, qword[icons18+72]
        test rdi, rdi
        je cmm_LBB73_2
        lea esi, [r15 + 4]
        lea edx, [r14 + 3]
        imul eax, r13d, 18
        mov dword[rsp], eax
        push 18
        pop rcx
        mov r8d, ecx
        xor r9d, r9d
        call _ZL8img_drawmiiiiii
cmm_LBB73_2:
        lea rax, [_ZL2sc]
        xor r12b, 1
        movzx ecx, r12b
        mov r8d, dword[rax + 4*rcx + 32]
        push 26
        pop r12
        push 25
        pop r13
        mov edi, r15d
        mov esi, r14d
        mov edx, r12d
        mov ecx, r13d
        call _ZL13DrawRectangleiiiij
        mov edi, r15d
        mov esi, r14d
        mov edx, r12d
        mov ecx, r13d
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL18DefineHiddenButtoniiiij
_ZL18DefineHiddenButtoniiiij:
        mov eax, r8d
        or eax, 1073741824
        js cmm_LBB74_1
        test edx, edx
        jle cmm_LBB74_18
        push rbp
        mov rbp, rsp
        mov r8d, dword[_ZL9cmm_count]
        lea r10, [_ZL11cmm_buttons+16]
        xor r9d, r9d
cmm_LBB74_8:
        cmp r8, r9
        je cmm_LBB74_11
        cmp dword[r10], eax
        je cmm_LBB74_12
        inc r9
        add r10, 20
        jmp cmm_LBB74_8
cmm_LBB74_1:
        mov eax, dword[_ZL9cmm_count]
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB74_2:
        cmp rax, rcx
        je cmm_LBB74_17
        mov edi, dword[rcx + rdx + 16]
        xor edi, r8d
        test edi, 16777215
        je cmm_LBB74_5
        mov edi, esi
        inc esi
        imul rdi, rdi, 20
        mov r9d, dword[rcx + rdx + 16]
        mov dword[rdi + rdx + 16], r9d
        mov r9, qword[rcx + rdx]
        mov r10, qword[rcx + rdx + 8]
        mov qword[rdi + rdx + 8], r10
        mov qword[rdi + rdx], r9
cmm_LBB74_5:
        add rcx, 20
        jmp cmm_LBB74_2
cmm_LBB74_17:
        mov dword[_ZL9cmm_count], esi
cmm_LBB74_18:
        ret
cmm_LBB74_11:
        mov r9d, r8d
cmm_LBB74_12:
        cmp r9d, 512
        je cmm_LBB74_16
        cmp r9d, r8d
        jne cmm_LBB74_15
        inc r8d
        mov dword[_ZL9cmm_count], r8d
cmm_LBB74_15:
        mov r8d, r9d
        imul r8, r8, 20
        lea r9, [_ZL11cmm_buttons]
        mov dword[r8 + r9], edi
        mov dword[r8 + r9 + 4], esi
        mov dword[r8 + r9 + 8], edx
        mov dword[r8 + r9 + 12], ecx
        mov dword[r8 + r9 + 16], eax
cmm_LBB74_16:
        pop rbp
        ret
_Z12label_buttoniiiiPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, r8
        mov ebx, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        mov r8d, dword[_ZL2sc+36]
        push 22
        pop rcx
        mov edi, esi
        mov esi, edx
        mov edx, ebx
        call _ZL13DrawRectangleiiiij
        lea edi, [r12 + 5]
        lea esi, [r15 + 6]
        mov ecx, dword[_ZL2sc+32]
        mov edx, 128
        mov r8, r14
        call _ZL9WriteTextiiijPKc
        mov edi, r12d
        mov esi, r15d
        mov edx, ebx
        push 22
        pop rcx
        mov r8d, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL18DefineHiddenButtoniiiij
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov dword[rbp - 92], ecx
        mov qword[rbp - 152], rsi
        mov dword[rbp - 52], edi
        test r8, r8
        je cmm_LBB76_49
        mov rax, qword[rbp - 152]
        cmp dword[frame_h], eax
        jle cmm_LBB76_49
        mov eax, dword[frame_w]
        cmp eax, dword[rbp - 52]
        jle cmm_LBB76_49
        mov rbx, r8
        mov r14d, edx
        and r14d, 15
        lea esi, [r14 + 1]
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
        lea r8, [cmm_font8]
        cmove r8, rcx
        mov qword[rbp - 160], r8
        mov qword[rbp - 72], rdx
        mov ecx, edx
        imul ecx, esi
        mov dword[rbp - 144], ecx
        mov dword[rbp - 128], edi
        mov dword[rbp - 56], esi
        imul edi, esi
        mov dword[rbp - 124], edi
        mov qword[rbp - 184], r14
cmm_LBB76_4:
        movzx edx, byte[rbx]
        test edx, edx
        je cmm_LBB76_49
        cmp dword[rbp - 52], eax
        jge cmm_LBB76_49
        mov rcx, rdx
        imul ecx, dword[rbp - 72]
        add rcx, qword[rbp - 160]
        mov qword[rbp - 104], rcx
        xor eax, eax
        mov qword[rbp - 168], rbx
cmm_LBB76_7:
        cmp rax, qword[rbp - 72]
        je cmm_LBB76_50
        mov rcx, rax
        mov rax, qword[rbp - 104]
        movzx eax, byte[rax + rcx]
        mov dword[rbp - 76], eax
        mov eax, dword[rbp - 56]
        mov edx, eax
        mov qword[rbp - 112], rcx
        imul edx, ecx
        mov rax, qword[rbp - 152]
        mov rcx, rdx
        mov qword[rbp - 192], rdx
        add eax, edx
        mov dword[rbp - 96], eax
        xor r15d, r15d
cmm_LBB76_9:
        cmp r15d, dword[rbp - 128]
        je cmm_LBB76_10
        push 1
        pop rdx
        mov ecx, r15d
        shl edx, cl
        mov eax, dword[rbp - 76]
        bt eax, r15d
        jae cmm_LBB76_14
        mov edi, r15d
        mov ecx, dword[rbp - 56]
        imul edi, ecx
        add edi, dword[rbp - 52]
        mov esi, dword[rbp - 96]
        mov edx, ecx
        mov r8d, dword[rbp - 92]
        call _ZL7DrawBariiiij
cmm_LBB76_13:
        inc r15d
        jmp cmm_LBB76_9
cmm_LBB76_14:
        mov dword[rbp - 88], edx
        test r14d, r14d
        je cmm_LBB76_13
        mov eax, r15d
        imul eax, dword[rbp - 56]
        add eax, dword[rbp - 52]
        mov dword[rbp - 132], eax
        push -1
        pop rax
        mov qword[rbp - 176], r15
cmm_LBB76_16:
        cmp eax, 1
        jg cmm_LBB76_13
        mov qword[rbp - 120], rax
        add eax, r15d
        mov dword[rbp - 84], eax
        cmp eax, 7
        ja cmm_LBB76_48
        push 1
        pop rax
        mov ecx, dword[rbp - 84]
        shl eax, cl
        mov dword[rbp - 64], eax
        mov eax, dword[rbp - 76]
        bt eax, ecx
        jae cmm_LBB76_48
        mov ecx, r15d
        sub ecx, dword[rbp - 120]
        push 1
        pop rax
        mov dword[rbp - 60], ecx
        shl eax, cl
        mov dword[rbp - 80], eax
        push -1
        pop rax
        mov r12d, eax
cmm_LBB76_20:
        cmp r12d, 1
        jg cmm_LBB76_48
        cmp r15d, 7
        ja cmm_LBB76_33
        mov rax, qword[rbp - 112]
        add eax, r12d
        cmp eax, dword[rbp - 72]
        jae cmm_LBB76_33
        mov eax, eax
        mov rcx, qword[rbp - 104]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 88], eax
        je cmm_LBB76_33
        mov rcx, qword[rbp - 112]
        mov esi, ecx
        sub esi, r12d
        mov edx, eax
        mov ecx, dword[rbp - 84]
        shr edx, cl
        cmp esi, dword[rbp - 72]
        jae cmm_LBB76_29
        mov ecx, esi
        mov rsi, qword[rbp - 104]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB76_26
        mov dword[rbp - 48], 0
        test dword[rbp - 64], ecx
        mov edx, dword[rbp - 88]
        je cmm_LBB76_30
        push 1
        pop rax
        mov dword[rbp - 44], eax
        and ecx, edx
        jne cmm_LBB76_40
        mov rax, qword[rbp - 112]
        sub eax, r12d
        sub eax, r12d
        mov cl, 1
        mov dword[rbp - 48], ecx
        push 2
        pop rcx
        mov dword[rbp - 44], ecx
        cmp eax, dword[rbp - 72]
        jae cmm_LBB76_40
        mov eax, eax
        mov rcx, qword[rbp - 104]
        movzx eax, byte[rcx + rax]
        xor edx, edx
        mov ecx, dword[rbp - 64]
        test ecx, eax
        sete dl
        mov dword[rbp - 48], edx
        inc edx
        mov dword[rbp - 44], edx
        test ecx, eax
        jne cmm_LBB76_40
        cmp dword[rbp - 60], 7
        ja cmm_LBB76_40
        xor ecx, ecx
        and eax, dword[rbp - 80]
        sete cl
        mov dword[rbp - 48], ecx
        inc ecx
        mov dword[rbp - 44], ecx
        jmp cmm_LBB76_40
cmm_LBB76_29:
        mov dword[rbp - 48], 0
        test dl, 1
        je cmm_LBB76_30
        push 1
        pop rcx
        mov dword[rbp - 44], ecx
        cmp dword[rbp - 60], 8
        jae cmm_LBB76_40
cmm_LBB76_32:
        test dword[rbp - 80], eax
        jne cmm_LBB76_33
        jmp cmm_LBB76_28
cmm_LBB76_26:
        test dword[rbp - 64], ecx
        je cmm_LBB76_27
cmm_LBB76_33:
        add r12d, 2
        mov rbx, qword[rbp - 168]
        mov r15, qword[rbp - 176]
        jmp cmm_LBB76_20
cmm_LBB76_27:
        cmp dword[rbp - 60], 7
        jbe cmm_LBB76_32
cmm_LBB76_28:
        mov dword[rbp - 48], 0
cmm_LBB76_30:
        push 1
        pop rax
        mov dword[rbp - 44], eax
cmm_LBB76_40:
        xor ebx, ebx
cmm_LBB76_41:
        mov r13d, r14d
        sub r13d, ebx
        je cmm_LBB76_33
        mov dword[rbp - 136], ebx
        mov ecx, dword[rbp - 48]
        shl ebx, cl
        mov ecx, dword[rbp - 56]
        sub ecx, r13d
        cmp dword[rbp - 120], 0
        mov eax, 0
        cmovs ecx, eax
        add ecx, dword[rbp - 132]
        mov dword[rbp - 140], ecx
        sub r14d, ebx
        mov r15d, dword[rbp - 44]
cmm_LBB76_43:
        sub r15d, 1
        jb cmm_LBB76_44
        test r12d, r12d
        mov esi, r14d
        cmovs esi, ebx
        mov rax, qword[rbp - 192]
        add eax, esi
        cmp eax, dword[rbp - 144]
        jae cmm_LBB76_47
        add esi, dword[rbp - 96]
        mov edi, dword[rbp - 140]
        mov edx, r13d
        push 1
        pop rcx
        mov r8d, dword[rbp - 92]
        call _ZL7DrawBariiiij
cmm_LBB76_47:
        inc ebx
        dec r14d
        jmp cmm_LBB76_43
cmm_LBB76_44:
        mov ebx, dword[rbp - 136]
        inc ebx
        mov r14, qword[rbp - 184]
        jmp cmm_LBB76_41
cmm_LBB76_48:
        mov rax, qword[rbp - 120]
        add eax, 2
        jmp cmm_LBB76_16
cmm_LBB76_10:
        mov rax, qword[rbp - 112]
        inc rax
        jmp cmm_LBB76_7
cmm_LBB76_50:
        inc rbx
        mov eax, dword[rbp - 124]
        add dword[rbp - 52], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB76_4
cmm_LBB76_49:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z14draw_test_iconv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov eax, dword[area_w]
        push 2
        pop rcx
        cdq
        idiv ecx
        mov dword[rbp - 48], eax
        mov eax, dword[area_h]
        cdq
        idiv ecx
        mov dword[rbp - 44], eax
        mov ecx, dword[w]
        mov eax, dword[h]
        cmp ecx, eax
        cmovg eax, ecx
        add eax, 127
        mov ecx, 128
        cdq
        idiv ecx
        cmp eax, 2
        push 1
        pop r14
        cmovge r14d, eax
        mov rax, 72057589742960640
        mov qword[rbp - 64], rax
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rcx, rax
        push -1
        pop rax
        test cx, cx
        je cmm_LBB77_3
        and ecx, -65536
        je cmm_LBB77_3
        push 13
        pop rdi
        mov esi, 167
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB77_3:
        add dword[rbp - 48], -94
        add dword[rbp - 44], -96
        mov dword[rbp - 56], eax
        mov eax, dword[_ZL2sc+20]
        mov dword[rbp - 52], eax
        lea eax, [r14 - 1]
        mov qword[rbp - 72], rax
        xor ecx, ecx
cmm_LBB77_4:
        cmp rcx, 4
        je cmm_LBB77_13
        mov eax, ecx
        shl eax, 7
        movzx r12d, al
        add r12d, dword[rbp - 48]
        mov ebx, ecx
        push 2
        pop r13
        and ebx, r13d
        shl ebx, 6
        add ebx, dword[rbp - 44]
        mov qword[rbp - 80], rcx
        mov r8d, dword[rbp + 4*rcx - 64]
        mov edi, r12d
        mov esi, ebx
        mov edx, 128
        mov ecx, 128
        call _ZL7DrawBariiiij
        mov esi, dword[w]
        mov r8, qword[rbp - 72]
        lea eax, [r8 + rsi]
        cdq
        idiv r14d
        mov ecx, 128
        sub ecx, eax
        mov eax, ecx
        cdq
        idiv r13d
        mov r15d, eax
        add r15d, r12d
        mov edi, dword[h]
        lea eax, [r8 + rdi]
        cdq
        idiv r14d
        mov ecx, 128
        sub ecx, eax
        mov eax, ecx
        cdq
        idiv r13d
        mov r12d, eax
        add r12d, ebx
        xor r13d, r13d
cmm_LBB77_6:
        cmp r13d, edi
        jge cmm_LBB77_14
        xor ebx, ebx
cmm_LBB77_8:
        cmp ebx, esi
        jge cmm_LBB77_9
        mov rax, qword[pixels]
        mov ecx, r13d
        imul ecx, esi
        add ecx, ebx
        movsxd rcx, ecx
        mov ecx, dword[rax + 4*rcx]
        cmp ecx, dword[color2]
        je cmm_LBB77_12
        mov eax, ebx
        xor edx, edx
        div r14d
        lea edi, [rax + r15]
        mov eax, r13d
        xor edx, edx
        div r14d
        lea esi, [rax + r12]
        mov edx, ecx
        call _ZL8PutPixeliij
        mov esi, dword[w]
cmm_LBB77_12:
        add ebx, r14d
        jmp cmm_LBB77_8
cmm_LBB77_9:
        add r13d, r14d
        mov edi, dword[h]
        jmp cmm_LBB77_6
cmm_LBB77_14:
        mov rcx, qword[rbp - 80]
        inc rcx
        jmp cmm_LBB77_4
cmm_LBB77_13:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z7commandi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        and qword[message], 0
        mov byte[info], 0
        and dword[dragging], 0
        cmp edi, 1
        je cmm_LBB78_101
        cmp dword[testing], 0
        je cmm_LBB78_3
        and dword[testing], 0
        jmp cmm_LBB78_4
cmm_LBB78_3:
        cmp dword[editing], 0
        je cmm_LBB78_5
cmm_LBB78_4:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB78_5:
        mov r12d, edi
        cmp dword[tool], 7
        jne cmm_LBB78_7
        xor edi, edi
        call _Z14finish_captureb
cmm_LBB78_7:
        cmp r12d, 57
        jne cmm_LBB78_9
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z13start_capturev
cmm_LBB78_9:
        lea eax, [r12 - 50]
        cmp eax, 7
        ja cmm_LBB78_11
        mov dword[tool], eax
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z16finish_selectionv
cmm_LBB78_11:
        cmp r12d, 21
        je cmm_LBB78_19
        cmp r12d, 11
        je cmm_LBB78_16
        cmp r12d, 12
        je cmm_LBB78_18
        cmp r12d, 10
        jne cmm_LBB78_23
        push 32
        pop rdi
        mov esi, edi
        xor edx, edx
        call _Z10new_canvasiib
        mov dword[preferred_zoom], 11
        jmp cmm_LBB78_27
cmm_LBB78_16:
        and dword[o_dialog], 0
        lea rdi, [o_dialog]
        call _ZL16OpenDialog_startm
        cmp dword[o_dialog+72], 0
        je cmm_LBB78_27
        lea rdi, [openfile_path]
        call _Z9read_iconPKc
        jmp cmm_LBB78_27
cmm_LBB78_18:
        call _Z11export_iconv
        jmp cmm_LBB78_27
cmm_LBB78_19:
        call _Z8snapshotv
        test al, al
        je cmm_LBB78_27
        mov rax, qword[pixels]
        xor ecx, ecx
cmm_LBB78_21:
        movsxd rdx, dword[w]
        movsxd rsi, dword[h]
        imul rsi, rdx
        cmp rcx, rsi
        jge cmm_LBB78_23
        mov edx, dword[color2]
        mov dword[rax + 4*rcx], edx
        inc rcx
        jmp cmm_LBB78_21
cmm_LBB78_23:
        mov eax, r12d
        and eax, -2
        cmp eax, 26
        je cmm_LBB78_26
        cmp eax, 22
        jne cmm_LBB78_27
        xor edi, edi
        cmp r12d, 23
        sete dil
        call _Z4undob
        jmp cmm_LBB78_27
cmm_LBB78_26:
        xor eax, eax
        cmp r12d, 27
        sete al
        mov ecx, dword[zoom]
        lea eax, [rcx + 2*rax]
        dec eax
        cmp eax, 40
        push 40
        pop rcx
        cmovl ecx, eax
        cmp ecx, 2
        push 1
        pop rax
        cmovge eax, ecx
        mov dword[preferred_zoom], eax
cmm_LBB78_27:
        lea eax, [r12 - 13]
        cmp eax, 7
        ja cmm_LBB78_30
        cmp dword[selected], 0
        je cmm_LBB78_30
        mov edi, r12d
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z19transform_selectioni
cmm_LBB78_30:
        cmp eax, 3
        ja cmm_LBB78_32
        xor edi, edi
        cmp r12d, 14
        sete dil
        xor eax, eax
        cmp r12d, 13
        sete al
        sub edi, eax
        xor esi, esi
        cmp r12d, 16
        sete sil
        xor eax, eax
        cmp r12d, 15
        sete al
        sub esi, eax
        call _Z5shiftii
        jmp cmm_LBB78_76
cmm_LBB78_32:
        lea ebx, [r12 - 17]
        cmp ebx, 3
        ja cmm_LBB78_74
        call _Z8snapshotv
        test al, al
        je cmm_LBB78_76
        cmp ebx, 1
        ja cmm_LBB78_36
        xor esi, esi
        cmp r12d, 17
        sete sil
        mov rdi, qword[picture]
        inc esi
        call _ZL8img_flipmj
        jmp cmm_LBB78_73
cmm_LBB78_36:
        mov rdi, qword[picture]
        call _ZL9img_firstm
        test rax, rax
        je cmm_LBB78_73
        mov ecx, dword[rax + 32]
        cmp ecx, 7
        je cmm_LBB78_44
        cmp ecx, 3
        je cmm_LBB78_42
        cmp ecx, 6
        je cmm_LBB78_43
        cmp ecx, 2
        jne cmm_LBB78_73
        push 3
        jmp cmm_LBB78_45
cmm_LBB78_42:
        push 4
        jmp cmm_LBB78_45
cmm_LBB78_43:
        xor edi, edi
        mov dl, 1
        mov dword[rbp - 44], edx
        jmp cmm_LBB78_46
cmm_LBB78_44:
        push 1
cmm_LBB78_45:
        pop rdi
        mov dword[rbp - 44], 0
cmm_LBB78_46:
        mov rdx, rax
cmm_LBB78_47:
        test rdx, rdx
        je cmm_LBB78_52
        cmp dword[rdx + 32], ecx
        jne cmm_LBB78_73
        mov esi, dword[rdx + 4]
        cmp esi, dword[rax + 4]
        jne cmm_LBB78_73
        mov esi, dword[rdx + 8]
        cmp esi, dword[rax + 8]
        jne cmm_LBB78_73
        mov rdx, qword[rdx + 16]
        jmp cmm_LBB78_47
cmm_LBB78_52:
        cmp byte[rbp - 44], 0
        je cmm_LBB78_54
        mov edi, dword[rax + 8]
        add edi, 7
        shr edi, 3
        mov rbx, rax
        imul edi, dword[rax + 4]
        jmp cmm_LBB78_55
cmm_LBB78_54:
        imul edi, dword[rax + 4]
        mov rbx, rax
        imul edi, dword[rax + 8]
cmm_LBB78_55:
        mov r15d, edi
        mov rdi, r15
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB78_73
        mov r14, rax
        mov rdx, rbx
        mov qword[rbp - 80], rax
        mov qword[rbp - 72], r15
cmm_LBB78_57:
        test rdx, rdx
        je cmm_LBB78_72
        cmp byte[rbp - 44], 0
        je cmm_LBB78_62
        xor eax, eax
cmm_LBB78_60:
        cmp r15, rax
        je cmm_LBB78_62
        mov byte[r14 + rax], 0
        inc rax
        jmp cmm_LBB78_60
cmm_LBB78_62:
        push 10
        pop rcx
        lea rdi, [rbp - 160]
        mov rsi, rdx
        rep movsq
        mov eax, dword[rdx + 8]
        mov dword[rbp - 156], eax
        mov ebx, dword[rdx + 4]
        mov dword[rbp - 152], ebx
        mov qword[rbp - 120], r14
        xor r13d, r13d
        mov dword[rbp - 48], ebx
        mov dword[rbp - 52], eax
        mov qword[rbp - 64], rdx
cmm_LBB78_63:
        cmp r13d, eax
        jae cmm_LBB78_71
        mov eax, r13d
        not eax
        mov dword[rbp - 56], eax
        xor r15d, r15d
cmm_LBB78_65:
        cmp r15d, ebx
        jae cmm_LBB78_70
        mov r14, r12
        cmp r12d, 19
        jne cmm_LBB78_68
        mov eax, r15d
        not eax
        add ebx, eax
        mov r12d, r13d
        jmp cmm_LBB78_69
cmm_LBB78_68:
        mov r12d, dword[rdx + 8]
        add r12d, dword[rbp - 56]
        mov ebx, r15d
cmm_LBB78_69:
        mov rdi, rdx
        mov esi, r15d
        mov edx, r13d
        call _ZL9img_pixelPK12libimg_imagejj
        lea rdi, [rbp - 160]
        mov esi, r12d
        mov edx, ebx
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        mov rdx, qword[rbp - 64]
        inc r15d
        mov ebx, dword[rdx + 4]
        mov r12, r14
        jmp cmm_LBB78_65
cmm_LBB78_70:
        inc r13d
        mov eax, dword[rdx + 8]
        jmp cmm_LBB78_63
cmm_LBB78_71:
        mov rdi, qword[rdx + 40]
        mov r14, qword[rbp - 80]
        mov rsi, r14
        mov r15, qword[rbp - 72]
        mov edx, r15d
        call _ZL6memmovmmj
        mov rdx, qword[rbp - 64]
        mov eax, dword[rbp - 52]
        mov dword[rdx + 4], eax
        mov eax, dword[rbp - 48]
        mov dword[rdx + 8], eax
        mov rdx, qword[rdx + 16]
        jmp cmm_LBB78_57
cmm_LBB78_72:
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
cmm_LBB78_73:
        mov rdi, qword[picture]
        call _Z5adoptm
cmm_LBB78_74:
        lea eax, [r12 - 30]
        cmp eax, 4
        ja cmm_LBB78_76
        mov edi, r12d
        call _Z6regioni
cmm_LBB78_76:
        cmp r12d, 40
        je cmm_LBB78_87
        cmp r12d, 25
        je cmm_LBB78_82
        cmp r12d, 28
        je cmm_LBB78_99
        cmp r12d, 29
        je cmm_LBB78_83
        cmp r12d, 24
        jne cmm_LBB78_4
        mov dword[testing], 1
        jmp cmm_LBB78_4
cmm_LBB78_82:
        mov rdx, qword[pixels]
        mov eax, dword[h]
        shl eax, 16
        or eax, dword[w]
        movsxd rcx, eax
        push 13
        pop rdi
        push 34
        pop rsi
        push 1
        pop r8
        call cmm_call
        test rax, rax
        lea rax, [cmm_L_str_47]
        lea rcx, [cmm_L_str_46]
        cmove rcx, rax
        mov qword[message], rcx
        jmp cmm_LBB78_4
cmm_LBB78_83:
        mov edi, 2097152
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB78_100
        mov r14, rax
        xor eax, eax
cmm_LBB78_85:
        cmp rax, 2097152
        je cmm_LBB78_93
        mov byte[r14 + rax], 0
        inc rax
        jmp cmm_LBB78_85
cmm_LBB78_87:
        call _Z8snapshotv
        test al, al
        je cmm_LBB78_4
        mov rax, qword[pixels]
        mov edx, dword[w]
        mov esi, dword[h]
        xor ecx, ecx
cmm_LBB78_89:
        mov edi, esi
        imul edi, edx
        movsxd rdi, edi
        cmp rcx, rdi
        jge cmm_LBB78_4
        mov edi, dword[rax + 4*rcx]
        cmp edi, dword[color1]
        jne cmm_LBB78_92
        mov edx, dword[color2]
        mov dword[rax + 4*rcx], edx
        mov edx, dword[w]
        mov esi, dword[h]
cmm_LBB78_92:
        inc rcx
        jmp cmm_LBB78_89
cmm_LBB78_93:
        mov esi, dword[w]
        xor eax, eax
        mov r8d, dword[h]
        push 1
        pop rdx
        xor edi, edi
cmm_LBB78_94:
        mov ecx, r8d
        imul ecx, esi
        movsxd rcx, ecx
        cmp rax, rcx
        jge cmm_LBB78_98
        mov rcx, qword[pixels]
        mov r11d, dword[rcx + 4*rax]
        mov ecx, r11d
        and cl, 7
        mov r9d, edx
        shl r9d, cl
        mov ecx, r11d
        shr ecx, 3
        movzx r10d, byte[r14 + rcx]
        and r11d, 7
        bt r10d, r11d
        jb cmm_LBB78_97
        or r9b, r10b
        mov byte[r14 + rcx], r9b
        inc edi
        mov esi, dword[w]
        mov r8d, dword[h]
cmm_LBB78_97:
        inc rax
        jmp cmm_LBB78_94
cmm_LBB78_98:
        lea rax, [cmm_L_str_48]
        mov qword[message], rax
        call _ZL4itoai
        lea rdi, [info]
        push 96
        pop rsi
        mov rdx, rax
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
        cmp r12d, 28
        jne cmm_LBB78_4
cmm_LBB78_99:
        mov dword[editing], 2
        mov dword[entry+32], 15
        lea rbx, [entry]
        call _ZL11edit_canvasm
        mov rcx, qword[_ZL7cmm_box+16]
        lea rdx, [cmm_L_str_49]
        mov rdi, rbx
        mov rsi, rax
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rcx
cmm_LBB78_100:
        lea rax, [cmm_L_str]
        mov qword[message], rax
        jmp cmm_LBB78_4
cmm_LBB78_101:
        xor ebx, ebx
        lea r14, [cursors]
cmm_LBB78_102:
        cmp rbx, 56
        je cmm_LBB78_104
        lea rdi, [r14 + rbx]
        call _ZN12CustomCursor6DeleteEv
        add rbx, 8
        jmp cmm_LBB78_102
cmm_LBB78_104:
        call _ZL11ExitProcessv
        align 2, 0x90
_ZN12CustomCursor6DeleteEv:
        mov rdx, qword[rdi]
        test rdx, rdx
        je cmm_LBB79_4
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        push 13
        pop rdi
        mov esi, 179
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB79_3
        and qword[rbx], 0
cmm_LBB79_3:
        add rsp, 8
        pop rbx
        pop rbp
cmm_LBB79_4:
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
_ZL8img_flipmj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, esi
        call _ZL9img_firstm
        test rax, rax
        je cmm_LBB81_20
        mov esi, ebx
        mov rbx, rax
        mov edi, 204
        mov rcx, rax
cmm_LBB81_2:
        test rcx, rcx
        je cmm_LBB81_3
        mov edx, dword[rcx + 32]
        cmp edx, 7
        ja cmm_LBB81_20
        bt edi, edx
        jae cmm_LBB81_20
        mov rcx, qword[rcx + 16]
        jmp cmm_LBB81_2
cmm_LBB81_3:
        mov dword[rbp - 44], esi
cmm_LBB81_4:
        test rbx, rbx
        je cmm_LBB81_20
        xor ecx, ecx
cmm_LBB81_6:
        cmp ecx, dword[rbx + 8]
        jae cmm_LBB81_19
        mov edx, ecx
        not edx
        mov dword[rbp - 48], edx
        xor r12d, r12d
        push -1
        pop rdx
cmm_LBB81_8:
        mov r13d, dword[rbx + 4]
        cmp r12d, r13d
        jae cmm_LBB81_9
        add r13d, edx
        test sil, 2
        cmove r13d, r12d
        mov r15d, ecx
        test sil, 1
        je cmm_LBB81_15
        mov r15d, dword[rbx + 8]
        add r15d, dword[rbp - 48]
        cmp r15d, ecx
        jb cmm_LBB81_18
cmm_LBB81_15:
        cmp r13d, r12d
        ja cmm_LBB81_17
        cmp r15d, ecx
        je cmm_LBB81_18
cmm_LBB81_17:
        mov rdi, rbx
        mov esi, r12d
        mov r14d, ecx
        mov dword[rbp - 56], edx
        mov edx, ecx
        call _ZL9img_pixelPK12libimg_imagejj
        mov dword[rbp - 52], eax
        mov rdi, rbx
        mov esi, r13d
        mov edx, r15d
        call _ZL9img_pixelPK12libimg_imagejj
        mov rdi, rbx
        mov esi, r12d
        mov edx, r14d
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        mov rdi, rbx
        mov esi, r13d
        mov edx, r15d
        mov ecx, dword[rbp - 52]
        call _ZL9img_storeP12libimg_imagejjj
        mov edx, dword[rbp - 56]
        mov ecx, r14d
        mov esi, dword[rbp - 44]
cmm_LBB81_18:
        inc r12d
        dec edx
        jmp cmm_LBB81_8
cmm_LBB81_9:
        inc ecx
        jmp cmm_LBB81_6
cmm_LBB81_19:
        mov rbx, qword[rbx + 16]
        jmp cmm_LBB81_4
cmm_LBB81_20:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z12finish_entryv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[editing]
        cmp eax, 1
        jne cmm_LBB82_3
        cmp dword[entry+60], 0
        je cmm_LBB82_3
        lea rdi, [path]
        lea rdx, [input_text]
        mov esi, 4096
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov eax, dword[editing]
cmm_LBB82_3:
        cmp eax, 2
        jne cmm_LBB82_27
        mov eax, dword[entry+60]
        xor ecx, ecx
        lea rdx, [input_text]
        push 1
        pop r8
        push 48
        pop r9
        xor esi, esi
        xor r10d, r10d
        xor edi, edi
cmm_LBB82_5:
        cmp rax, rcx
        je cmm_LBB82_11
        movsx r11d, byte[rcx + rdx]
        test r10d, r10d
        jne cmm_LBB82_9
        mov ebx, r11d
        and bl, -33
        cmp bl, 88
        je cmm_LBB82_8
cmm_LBB82_9:
        lea ebx, [r11 - 58]
        cmp bl, -10
        jb cmm_LBB82_10
        test r10d, r10d
        je cmm_LBB82_20
        imul esi, esi, 10
        add esi, r11d
        cmp esi, 49
        jge cmm_LBB82_17
        mov esi, r9d
cmm_LBB82_17:
        mov r10d, 4145
        cmp esi, r10d
        jl cmm_LBB82_19
        mov esi, 4145
cmm_LBB82_19:
        add esi, -48
cmm_LBB82_8:
        mov r10d, r8d
cmm_LBB82_25:
        inc rcx
        jmp cmm_LBB82_5
cmm_LBB82_20:
        imul edi, edi, 10
        add edi, r11d
        cmp edi, 49
        jge cmm_LBB82_22
        mov edi, r9d
cmm_LBB82_22:
        mov r10d, 4145
        cmp edi, r10d
        jl cmm_LBB82_24
        mov edi, 4145
cmm_LBB82_24:
        add edi, -48
        xor r10d, r10d
        jmp cmm_LBB82_25
cmm_LBB82_10:
        xor edi, edi
cmm_LBB82_11:
        lea eax, [rdi - 1]
        lea ecx, [rsi - 1]
        or ecx, eax
        cmp ecx, 4095
        ja cmm_LBB82_26
        mov eax, edi
        imul eax, esi
        cmp eax, 2097152
        ja cmm_LBB82_26
        push 1
        pop rdx
        call _Z10new_canvasiib
        jmp cmm_LBB82_27
cmm_LBB82_26:
        lea rax, [cmm_L_str_50]
        mov qword[message], rax
cmm_LBB82_27:
        and dword[editing], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z8keyboardv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        call cmm_box_event
        mov r14, rax
        mov qword[_ZL7cmm_key], rax
        mov r12, rax
        shr r12, 32
        mov edi, 255
        mov ebx, r12d
        and ebx, edi
        and edi, r14d
        mov esi, ebx
        call _ZL17cmm_key_characterhh
        mov rdx, r14
        shr rdx, 56
        movzx eax, al
        shl eax, 8
        cmp ebx, 28
        mov esi, 3328
        cmovne esi, eax
        test dl, 1
        cmove esi, eax
        cmp ebx, 53
        mov ecx, 12032
        cmovne ecx, esi
        test dl, 1
        cmove ecx, esi
        shr r14, 40
        mov eax, r14d
        shr eax, 8
        and eax, 63
        mov edx, r14d
        and edx, 112
        mov esi, r14d
        shr esi, 5
        and esi, 1536
        mov edi, r14d
        and edi, 3
        or edi, esi
        lea edx, [rdi + 4*rdx]
        or edx, eax
        mov eax, r14d
        and eax, 3076
        mov esi, edx
        or esi, 4
        cmp eax, 4
        cmovne esi, edx
        mov eax, esi
        or eax, 16
        test sil, 48
        cmovne eax, esi
        test r14b, 8
        cmove eax, esi
        mov r15d, r12d
        mov r13d, ebx
        shl r13d, 16
        or r13d, ecx
        mov dword[_ZL11key_editbox], r13d
        cmp dword[editing], 0
        movzx r14d, r12b
        je cmm_LBB83_4
        cmp r15b, 28
        je cmm_LBB83_8
        cmp r14d, 1
        jne cmm_LBB83_9
        and dword[editing], 0
        jmp cmm_LBB83_7
cmm_LBB83_4:
        cmp dword[testing], 0
        je cmm_LBB83_11
        cmp ebx, 1
        jne cmm_LBB83_7
        and dword[testing], 0
cmm_LBB83_7:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB83_8:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z12finish_entryv
cmm_LBB83_9:
        mov r15d, r13d
        shr r15d, 8
        mov r12d, r15d
        and r12d, 255
        je cmm_LBB83_16
        xor edi, edi
        mov esi, r14d
        call _ZL17cmm_key_characterhh
        cmp al, r15b
        mov eax, 0
        cmove r12d, eax
        jmp cmm_LBB83_17
cmm_LBB83_11:
        mov ecx, dword[tool]
        cmp ecx, 7
        jne cmm_LBB83_29
        cmp r15b, 1
        je cmm_LBB83_15
        cmp r14d, 28
        jne cmm_LBB83_7
        cmp byte[capture_valid], 0
        je cmm_LBB83_7
cmm_LBB83_15:
        xor edi, edi
        cmp ebx, 28
        sete dil
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z14finish_captureb
cmm_LBB83_16:
        xor r12d, r12d
cmm_LBB83_17:
        call _ZL11edit_canvasm
        mov rcx, qword[_ZL7cmm_key]
        mov rsi, rcx
        shr rsi, 40
        mov edi, dword[entry+56]
        mov r15d, edi
        and r15d, 65536
        shr ecx, 8
        and ecx, 2097151
        cmove ecx, r12d
        cmp dword[_ZL11key_editbox], r13d
        cmovne ecx, r12d
        test r15d, r15d
        cmove ecx, r12d
        mov r14, rax
        mov eax, esi
        and eax, 12
        cmp eax, 4
        jne cmm_LBB83_44
        mov rdx, qword[entry+40]
        test rdx, rdx
        je cmm_LBB83_44
        mov eax, edi
        and eax, 2050
        cmp eax, 2
        jne cmm_LBB83_44
        lea eax, [rbx - 45]
        cmp eax, 1
        ja cmm_LBB83_32
        test dil, 4
        je cmm_LBB83_7
        mov eax, dword[entry+64]
        movzx ecx, word[entry+76]
        cmp eax, ecx
        je cmm_LBB83_7
        mov esi, dword[entry+60]
        cmp esi, ecx
        jb cmm_LBB83_7
        cmp eax, esi
        ja cmm_LBB83_7
        cmp esi, dword[entry+32]
        ja cmm_LBB83_7
        cmp eax, ecx
        mov esi, ecx
        cmovb ecx, eax
        add rdx, rcx
        mov eax, eax
        sub rax, rsi
        mov rcx, rax
        neg rcx
        cmovs rcx, rax
        mov ecx, ecx
        shr r15d, 16
        xor r15, 1
        push 13
        pop rdi
        mov esi, 131
        mov r8, r15
        call cmm_call
        cmp ebx, 45
        jne cmm_LBB83_7
        test rax, rax
        jne cmm_LBB83_7
        mov rax, qword[_ZL7cmm_box+24]
        lea rdi, [entry]
        mov rsi, r14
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
cmm_LBB83_29:
        cmp ebx, 1
        jne cmm_LBB83_45
        cmp dword[selected], 0
        je cmm_LBB83_49
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z16finish_selectionv
cmm_LBB83_32:
        cmp ebx, 47
        jne cmm_LBB83_44
        lea rdi, [rbp - 64]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB83_7
        mov r12, rax
        sub r12d, 1
        jb cmm_LBB83_7
        mov rcx, qword[rbp - 64]
        lea r8, [rbp - 56]
        mov edi, r12d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        test rax, rax
        jle cmm_LBB83_7
        mov r13, rax
        mov eax, dword[rbp - 56]
        cmp eax, 1
        mov ecx, 67108864
        mov edx, 8388608
        cmove rdx, rcx
        cmp r13, rdx
        ja cmm_LBB83_7
        cmp r13, 196605
        ja cmm_LBB83_7
        and eax, -5
        jne cmm_LBB83_7
        lea rdi, [r13 + 13]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB83_7
        mov rbx, rax
        mov rsi, rax
        add rsi, 12
        mov rcx, qword[rbp - 64]
        lea r8, [rbp - 56]
        mov edi, r12d
        mov qword[rbp - 48], rsi
        mov rdx, r13
        call cmm_clip_read
        cmp rax, r13
        jne cmm_LBB83_117
        lea eax, [r13 + 12]
        mov dword[rbx], eax
        mov ecx, dword[rbp - 56]
        test ecx, ecx
        je cmm_LBB83_87
        cmp ecx, 4
        mov rdx, qword[rbp - 48]
        jne cmm_LBB83_88
        push 1
        pop rax
        jmp cmm_LBB83_89
cmm_LBB83_44:
        movzx r8d, sil
        mov rax, qword[_ZL7cmm_box+32]
        lea rdi, [entry]
        mov rsi, r14
        mov edx, ecx
        mov ecx, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
cmm_LBB83_45:
        cmp dword[dragging], 0
        jne cmm_LBB83_7
        cmp r15b, 44
        je cmm_LBB83_48
        cmp r14d, 21
        jne cmm_LBB83_52
cmm_LBB83_48:
        xor edi, edi
        cmp ebx, 44
        sete dil
        xor edi, 23
        jmp cmm_LBB83_58
cmm_LBB83_49:
        test ecx, ecx
        je cmm_LBB83_51
        and dword[tool], 0
        and dword[dragging], 0
        jmp cmm_LBB83_7
cmm_LBB83_51:
        push 1
cmm_LBB83_57:
        pop rdi
        jmp cmm_LBB83_58
cmm_LBB83_52:
        and r12d, 254
        cmp r12d, 12
        jne cmm_LBB83_54
        xor edi, edi
        cmp ebx, 12
        sete dil
        xor edi, 27
cmm_LBB83_58:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z7commandi
cmm_LBB83_54:
        cmp ebx, 83
        jne cmm_LBB83_59
        test al, 3
        je cmm_LBB83_64
        push 21
        jmp cmm_LBB83_57
cmm_LBB83_59:
        cmp r15b, 62
        je cmm_LBB83_67
        cmp r14d, 61
        je cmm_LBB83_66
        cmp r14d, 60
        jne cmm_LBB83_68
        xor edi, edi
cmm_LBB83_63:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z10save_namedb
cmm_LBB83_64:
        cmp dword[selected], 0
        je cmm_LBB83_69
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z16delete_selectionv
cmm_LBB83_66:
        lea rdi, [path]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z9read_iconPKc
cmm_LBB83_67:
        mov dword[editing], 1
        mov byte[info], 0
        mov dword[entry+32], 4095
        lea rbx, [entry]
        call _ZL11edit_canvasm
        lea rdx, [path]
        mov rdi, rbx
        mov rsi, rax
        call qword[_ZL7cmm_box+16]
        or byte[entry+56], 4
        and word[entry+76], 0
        jmp cmm_LBB83_7
cmm_LBB83_68:
        mov ecx, dword[selected]
        jmp cmm_LBB83_70
cmm_LBB83_69:
        xor ecx, ecx
cmm_LBB83_70:
        test al, 12
        je cmm_LBB83_80
        cmp r15b, 19
        je cmm_LBB83_107
        cmp r14d, 20
        je cmm_LBB83_113
        cmp r14d, 24
        je cmm_LBB83_127
        cmp r14d, 49
        je cmm_LBB83_126
        cmp r14d, 31
        je cmm_LBB83_122
        cmp r14d, 37
        je cmm_LBB83_121
        cmp r14d, 38
        je cmm_LBB83_107
        cmp r14d, 30
        jne cmm_LBB83_124
        call _Z16finish_selectionv
        and dword[start_y], 0
        and dword[start_x], 0
        mov dword[tool], 6
        mov eax, dword[w]
        dec eax
        mov dword[end_x], eax
        mov eax, dword[h]
        dec eax
        mov dword[end_y], eax
        mov dword[selected], 1
        jmp cmm_LBB83_7
cmm_LBB83_80:
        cmp r15b, 80
        je cmm_LBB83_120
        cmp r14d, 72
        je cmm_LBB83_120
        cmp r14d, 75
        je cmm_LBB83_118
        cmp r14d, 77
        je cmm_LBB83_118
        cmp r14d, 79
        je cmm_LBB83_128
        cmp r14d, 71
        jne cmm_LBB83_129
        and dword[view_y], 0
        and dword[view_x], 0
        jmp cmm_LBB83_129
cmm_LBB83_87:
        xor eax, eax
        mov rdx, qword[rbp - 48]
        jmp cmm_LBB83_89
cmm_LBB83_88:
        xor eax, eax
        cmp ecx, 1
        sete al
        xor eax, 3
cmm_LBB83_89:
        mov dword[rbx + 4], eax
        mov eax, dword[rbp - 52]
        mov dword[rbx + 8], eax
        mov byte[rbx + r13 + 12], 0
        mov eax, dword[rbx]
        mov r13d, eax
        add r13d, -12
        je cmm_LBB83_91
        add eax, -13
        cmp byte[rdx + rax], 0
        cmove r13d, eax
        jmp cmm_LBB83_92
cmm_LBB83_91:
        xor r13d, r13d
cmm_LBB83_92:
        mov r12d, dword[rbx + 8]
        test r15d, r15d
        je cmm_LBB83_99
        test r12d, r12d
        je cmm_LBB83_104
        lea eax, [r13 - 1]
        cmp eax, dword[entry+32]
        jae cmm_LBB83_117
        mov r12d, r13d
        imul rdi, r12, 6
        call _ZL16cmm_try_allocatem
        mov rdx, qword[rbp - 48]
        test rax, rax
        je cmm_LBB83_117
        mov r15, rax
        xor eax, eax
cmm_LBB83_97:
        cmp r12, rax
        je cmm_LBB83_114
        mov cl, byte[rdx + rax]
        mov byte[r15 + rax], cl
        inc rax
        jmp cmm_LBB83_97
cmm_LBB83_99:
        mov ecx, r13d
        test r13d, r13d
        je cmm_LBB83_105
        cmp r12d, 1
        je cmm_LBB83_103
        mov rdi, rcx
        call _ZL16cmm_try_allocatem
        test rax, rax
        mov rdi, qword[rbp - 48]
        je cmm_LBB83_117
        mov r15, rax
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
cmm_LBB83_103:
        mov rdx, qword[rbp - 48]
        jmp cmm_LBB83_105
cmm_LBB83_104:
        mov ecx, r13d
cmm_LBB83_105:
        test rcx, rcx
        jle cmm_LBB83_117
        lea rdi, [entry]
        mov rsi, r14
        call qword[_ZL7cmm_box+24]
        jmp cmm_LBB83_117
cmm_LBB83_107:
        xor edi, edi
        cmp ebx, 38
        setne dil
        add edi, 19
        call _Z7commandi
        cmp r15b, 80
        je cmm_LBB83_145
        cmp r14d, 37
        je cmm_LBB83_121
        cmp r14d, 72
        je cmm_LBB83_145
        cmp r14d, 75
        je cmm_LBB83_143
        cmp r14d, 77
        je cmm_LBB83_143
        cmp r14d, 20
        jne cmm_LBB83_7
cmm_LBB83_113:
        push 24
        jmp cmm_LBB83_57
cmm_LBB83_114:
        lea eax, [r13 + 2*r13]
        mov rsi, r15
        add rsi, rax
        mov ecx, dword[rbx + 8]
        mov rdi, r15
        mov edx, r13d
        call cmm_clip_expand
        test rax, rax
        jle cmm_LBB83_116
        lea rdi, [entry]
        mov rsi, r14
        mov rdx, r15
        mov ecx, eax
        call qword[_ZL7cmm_box+24]
cmm_LBB83_116:
        mov eax, dword[r15 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r15], rdx
        mov qword[rcx + 8*rax], r15
cmm_LBB83_117:
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
        jmp cmm_LBB83_7
cmm_LBB83_118:
        xor eax, eax
        cmp ebx, 75
        setne al
        mov edx, dword[view_x]
        shl eax, 6
        add eax, edx
        add eax, -32
        mov edx, dword[w]
        sub edx, dword[visible_w]
        xor esi, esi
        test eax, eax
        cmovg esi, eax
        cmp esi, edx
        cmovge esi, edx
        mov dword[view_x], esi
        cmp r15b, 80
        je cmm_LBB83_120
        cmp r14d, 72
        jne cmm_LBB83_129
cmm_LBB83_120:
        xor eax, eax
        cmp ebx, 72
        setne al
        mov edx, dword[view_y]
        shl eax, 6
        add eax, edx
        add eax, -32
        mov edx, dword[h]
        sub edx, dword[visible_h]
        xor esi, esi
        test eax, eax
        cmovg esi, eax
        cmp esi, edx
        cmovge esi, edx
        mov dword[view_y], esi
        jmp cmm_LBB83_129
cmm_LBB83_121:
        push 30
        jmp cmm_LBB83_57
cmm_LBB83_122:
        test al, 3
        je cmm_LBB83_146
        push 1
        pop rdi
        jmp cmm_LBB83_63
cmm_LBB83_124:
        lea ecx, [rbx - 45]
        cmp ecx, 1
        ja cmm_LBB83_137
        xor edi, edi
        cmp ebx, 46
        setne dil
        add edi, 31
        call _Z7commandi
        jmp cmm_LBB83_139
cmm_LBB83_126:
        push 10
        jmp cmm_LBB83_57
cmm_LBB83_127:
        push 11
        jmp cmm_LBB83_57
cmm_LBB83_128:
        mov eax, dword[w]
        sub eax, dword[visible_w]
        mov dword[view_x], eax
        mov eax, dword[h]
        sub eax, dword[visible_h]
        mov dword[view_y], eax
cmm_LBB83_129:
        cmp ebx, 47
        jne cmm_LBB83_132
        test ecx, ecx
        je cmm_LBB83_132
        mov byte[cut_source], 0
        xor edi, edi
        xor esi, esi
        call _Z14move_selectionii
        and dword[dragging], 0
cmm_LBB83_132:
        push 50
        pop r14
        xor r15d, r15d
        lea r12, [tool_keys]
cmm_LBB83_133:
        cmp r15, 32
        je cmm_LBB83_7
        cmp ebx, dword[r15 + r12]
        jne cmm_LBB83_136
        mov edi, r14d
        call _Z7commandi
cmm_LBB83_136:
        inc r14d
        add r15, 4
        jmp cmm_LBB83_133
cmm_LBB83_137:
        cmp ebx, 47
        jne cmm_LBB83_139
        and eax, 3
        cmp eax, 1
        push 34
        pop rdi
        sbb edi, 0
        jmp cmm_LBB83_58
cmm_LBB83_139:
        cmp r15b, 72
        je cmm_LBB83_145
        cmp r14d, 75
        je cmm_LBB83_143
        cmp r14d, 80
        je cmm_LBB83_145
        cmp r14d, 77
        jne cmm_LBB83_7
cmm_LBB83_143:
        xor edi, edi
        cmp ebx, 75
        setne dil
        add edi, 13
        call _Z7commandi
        cmp r15b, 80
        je cmm_LBB83_145
        cmp r14d, 72
        jne cmm_LBB83_7
cmm_LBB83_145:
        xor edi, edi
        cmp ebx, 72
        setne dil
        add edi, 15
        jmp cmm_LBB83_58
cmm_LBB83_146:
        push 12
        jmp cmm_LBB83_57
_Z7pointerv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        call _ZL13cmm_mouse_getv
        cmp dword[_ZL5mouse+36], 0
        je cmm_LBB84_2
        call _Z13select_cursorv
cmm_LBB84_2:
        cmp dword[editing], 0
        je cmm_LBB84_6
        call _ZL11edit_canvasm
        mov edx, dword[_ZL5mouse]
        mov ecx, dword[_ZL5mouse+4]
        mov r8d, dword[_ZL5mouse+8]
        lea rdi, [entry]
        mov rsi, rax
        call qword[_ZL7cmm_box+40]
cmm_LBB84_4:
        xor r15d, r15d
        jmp cmm_LBB84_5
cmm_LBB84_6:
        cmp dword[testing], 0
        je cmm_LBB84_10
        cmp dword[_ZL5mouse+28], 0
        je cmm_LBB84_4
        and dword[testing], 0
cmm_LBB84_9:
        mov r15b, 1
        jmp cmm_LBB84_5
cmm_LBB84_10:
        mov esi, dword[tool]
        cmp esi, 7
        jne cmm_LBB84_17
        cmp dword[_ZL5mouse+36], 0
        je cmm_LBB84_13
        call _Z13sample_screenv
cmm_LBB84_13:
        mov eax, dword[_ZL5mouse+28]
        test eax, eax
        je cmm_LBB84_16
        cmp byte[capture_valid], 0
        je cmm_LBB84_16
        push 1
        pop rdi
        call _Z14finish_captureb
        mov eax, dword[_ZL5mouse+28]
cmm_LBB84_16:
        or eax, dword[_ZL5mouse+36]
        setne r15b
cmm_LBB84_5:
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB84_17:
        mov ecx, dword[dragging]
        test ecx, ecx
        jne cmm_LBB84_20
        mov eax, dword[_ZL5mouse+80]
        test eax, eax
        je cmm_LBB84_20
        xor edi, edi
        cmp eax, 1
        sete dil
        xor edi, 27
        call _Z7commandi
        jmp cmm_LBB84_9
cmm_LBB84_20:
        mov r14d, dword[_ZL5mouse]
        mov ebx, dword[_ZL5mouse+4]
        cmp dword[_ZL5mouse+28], 0
        je cmm_LBB84_29
        cmp dword[_ZL5mouse+24], 0
        jne cmm_LBB84_29
        and qword[message], 0
        and dword[dragging], 0
        mov byte[info], 0
        mov eax, dword[sidebar]
        mov edi, r14d
        sub edi, eax
        jl cmm_LBB84_32
        add eax, 234
        cmp r14d, eax
        jge cmm_LBB84_32
        lea esi, [rdi - 6]
        mov ecx, dword[preview_scale]
        imul esi, ecx
        test esi, esi
        js cmm_LBB84_43
        lea eax, [rbx - 340]
        imul ecx, eax
        test ecx, ecx
        js cmm_LBB84_43
        cmp esi, dword[w]
        jge cmm_LBB84_43
        cmp ecx, dword[h]
        jge cmm_LBB84_43
        mov eax, dword[visible_w]
        push -2
        pop rdi
        cdq
        idiv edi
        add eax, esi
        mov dword[view_x], eax
        mov eax, dword[visible_h]
        cdq
        idiv edi
        add eax, ecx
        mov dword[view_y], eax
        jmp cmm_LBB84_9
cmm_LBB84_29:
        test ecx, ecx
        je cmm_LBB84_4
cmm_LBB84_30:
        sub r14d, dword[canvas_x]
        mov r8d, dword[zoom]
        mov eax, r14d
        cdq
        idiv r8d
        mov edi, eax
        mov eax, dword[visible_w]
        dec eax
        xor esi, esi
        test edi, edi
        cmovle edi, esi
        cmp edi, eax
        cmovge edi, eax
        add edi, dword[view_x]
        sub ebx, dword[canvas_y]
        mov eax, ebx
        cdq
        idiv r8d
        mov edx, dword[visible_h]
        dec edx
        test eax, eax
        cmovg esi, eax
        cmp esi, edx
        cmovge esi, edx
        add esi, dword[view_y]
        cmp ecx, 1
        jne cmm_LBB84_39
        call _Z5shapeii
        jmp cmm_LBB84_40
cmm_LBB84_32:
        mov r8d, dword[canvas_x]
        mov eax, r14d
        sub eax, r8d
        jl cmm_LBB84_4
        mov edx, dword[canvas_y]
        mov ecx, ebx
        sub ecx, edx
        jl cmm_LBB84_4
        mov edi, dword[zoom]
        mov r9d, dword[visible_w]
        imul r9d, edi
        add r9d, r8d
        cmp r14d, r9d
        jge cmm_LBB84_4
        mov r8d, dword[visible_h]
        imul r8d, edi
        add r8d, edx
        cmp ebx, r8d
        jge cmm_LBB84_4
        cdq
        idiv edi
        mov r15d, eax
        add r15d, dword[view_x]
        mov eax, ecx
        cdq
        idiv edi
        mov r12d, eax
        add r12d, dword[view_y]
        cmp esi, 6
        jne cmm_LBB84_44
        mov edi, r15d
        mov esi, r12d
        call _Z16inside_selectionii
        test al, al
        je cmm_LBB84_44
        mov edi, r15d
        mov esi, r12d
        call _Z14grab_selectionii
        jmp cmm_LBB84_9
cmm_LBB84_39:
        sub edi, dword[grab_x]
        sub esi, dword[grab_y]
        call _Z14move_selectionii
cmm_LBB84_40:
        mov r15b, 1
        cmp dword[_ZL5mouse+56], 0
        jne cmm_LBB84_5
        and dword[dragging], 0
        cmp dword[selected], 0
        je cmm_LBB84_5
        call _Z19normalize_selectionv
        jmp cmm_LBB84_5
cmm_LBB84_43:
        xor edx, edx
        cmp dword[_ZL5mouse+20], 0
        setne dl
        mov esi, ebx
        call _Z13palette_clickiib
        jmp cmm_LBB84_9
cmm_LBB84_44:
        call _Z16finish_selectionv
        mov dword[end_x], r15d
        mov dword[start_x], r15d
        mov dword[end_y], r12d
        mov dword[start_y], r12d
        mov eax, dword[_ZL5mouse+20]
        test eax, eax
        lea rcx, [color2]
        lea rdx, [color1]
        cmovne rdx, rcx
        mov ecx, dword[rdx]
        mov dword[ink], ecx
        mov ecx, dword[tool]
        cmp ecx, 6
        je cmm_LBB84_47
        cmp ecx, 1
        jne cmm_LBB84_49
        mov rcx, qword[pixels]
        imul r12d, dword[w]
        add r12d, r15d
        movsxd rdx, r12d
        mov edi, dword[rcx + 4*rdx]
        xor esi, esi
        test eax, eax
        setne sil
        call _Z10pick_colorjb
        and dword[tool], 0
        jmp cmm_LBB84_9
cmm_LBB84_47:
        mov dword[selected], 1
cmm_LBB84_48:
        mov dword[dragging], 1
        push 1
        pop rcx
        jmp cmm_LBB84_30
cmm_LBB84_49:
        mov r15b, 1
        call _Z8snapshotv
        test al, al
        je cmm_LBB84_5
        cmp dword[tool], 2
        jne cmm_LBB84_48
        mov edi, dword[start_x]
        mov esi, dword[start_y]
        call _Z5floodii
        jmp cmm_LBB84_5
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB85_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB85_2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[_ZL5mouse+80], 0
        push 3
        pop rdi
        call cmm_read_input
        mov rbx, rax
        movsx r15d, bx
        mov r12d, ebx
        sar r12d, 16
        mov rcx, rax
        shr rcx, 40
        shr rbx, 32
        mov r13d, ebx
        or r13d, ecx
        and dword[_ZL5mouse+52], 0
        and r13d, 7
        mov eax, dword[_ZL5mouse]
        xor eax, r15d
        mov esi, dword[_ZL5mouse+4]
        xor esi, r12d
        xor edx, edx
        or esi, eax
        setne dl
        mov dword[_ZL5mouse+36], edx
        mov esi, dword[_ZL5mouse+56]
        test esi, esi
        setne dil
        test r13d, r13d
        sete al
        and al, dil
        mov edi, r13d
        cmovne edi, esi
        mov r8d, edi
        and r8d, 1
        mov r9d, edi
        shr r9d, 1
        and r9d, 1
        mov r10d, edi
        shr r10d, 2
        and r10d, 1
        xor r11d, r11d
        test cl, 7
        setne r11b
        mov dword[_ZL5mouse+28], r11d
        movzx ecx, al
        mov dword[_ZL5mouse+32], ecx
        mov dword[_ZL5mouse+12], edi
        mov dword[_ZL5mouse+16], r8d
        mov dword[_ZL5mouse+20], r9d
        mov dword[_ZL5mouse+24], r10d
        je cmm_LBB85_4
        and dword[_ZL5mouse+40], 0
        mov dl, 1
        jmp cmm_LBB85_7
cmm_LBB85_4:
        test esi, esi
        setne sil
        test sil, dl
        je cmm_LBB85_5
        mov dword[_ZL5mouse+40], 1
        xor edx, edx
        jmp cmm_LBB85_7
cmm_LBB85_5:
        cmp dword[_ZL5mouse+40], 0
        sete dl
cmm_LBB85_7:
        and al, dl
        movzx eax, al
        mov dword[_ZL5mouse+44], eax
        and dword[_ZL5mouse+48], 0
        cmp al, 1
        jne cmm_LBB85_15
        mov dword[rbp - 44], r15d
        call cmm_ticks
        mov r15, rax
        xor r14d, r14d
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
        mov ecx, dword[_ZL5mouse+12]
        cmp dword[_ZL5mouse+60], ecx
        jne cmm_LBB85_14
        mov edx, dword[rbp - 44]
        cmp edx, dword[_ZL5mouse+64]
        jne cmm_LBB85_14
        cmp r12d, dword[_ZL5mouse+68]
        jne cmm_LBB85_14
        test rax, rax
        jle cmm_LBB85_14
        mov rdx, r15
        sub rdx, qword[_ZL5mouse+72]
        cmp rdx, rax
        ja cmm_LBB85_14
        mov rax, 4294967296
        mov qword[_ZL5mouse+44], rax
cmm_LBB85_14:
        mov qword[_ZL5mouse+72], r15
        mov r15d, dword[rbp - 44]
        mov dword[_ZL5mouse+64], r15d
        mov dword[_ZL5mouse+68], r12d
        cmp dword[_ZL5mouse+48], 0
        cmove r14d, ecx
        mov dword[_ZL5mouse+60], r14d
        mov ecx, dword[_ZL5mouse+32]
cmm_LBB85_15:
        test ecx, ecx
        je cmm_LBB85_17
        and dword[_ZL5mouse+40], 0
cmm_LBB85_17:
        mov dword[_ZL5mouse+56], r13d
        mov dword[_ZL5mouse], r15d
        mov dword[_ZL5mouse+4], r12d
        mov dword[_ZL5mouse+8], ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je cmm_LBB86_5
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB86_2:
        cmp eax, 4095
        je cmm_LBB86_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB86_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB86_2
cmm_LBB86_3:
        mov eax, 4095
cmm_LBB86_4:
        mov byte[rax + rcx], 0
cmm_LBB86_5:
        call _ZL12cmm_load_boxi
        call _ZL13cmm_load_proci
        lea rdi, [o_dialog]
        xor esi, esi
        call _ZL10cmm_dialogP10opendialogb
        lea rax, [_Z11draw_windowv]
        mov qword[picker+64], rax
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB86_14
        call _ZL13cmm_load_proci
        test al, al
        je cmm_LBB86_13
        mov rax, qword[_ZZL16ColorDialog_initmE4init]
        test rax, rax
        jne cmm_LBB86_10
        mov rdx, qword[_ZL8cmm_proc]
        lea rcx, [cmm_L_str_67]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB86_13
        mov qword[_ZZL16ColorDialog_initmE4init], rax
cmm_LBB86_10:
        lea rdi, [picker]
        call rax
        jmp cmm_LBB86_14
cmm_LBB86_13:
        mov dword[picker+4], 2
cmm_LBB86_14:
        mov edi, dword[color1]
        xor esi, esi
        call _Z10pick_colorjb
        lea rdx, [_ZL2sc]
        push 13
        pop rdi
        push 120
        pop rsi
        push 40
        pop rcx
        xor r8d, r8d
        call cmm_call
        lea rdi, [icons18]
        lea rsi, [cmm_L_str_51]
        call _ZN12libimg_image4loadIPKcEEbT_
        test al, al
        je cmm_LBB86_16
        mov edx, dword[_ZL2sc+20]
        mov r8d, dword[_ZL2sc+8]
        lea rdi, [icons18]
        push -1
        pop rsi
        mov ecx, -3486762
        call _ZN12libimg_image15replace_2colorsEjjjj
cmm_LBB86_16:
        lea rdi, [cursors]
        lea rsi, [_ZL12CursorPencil]
        mov edx, 326
        call _ZN12CustomCursor4LoadEmj
        lea rdi, [cursors+8]
        lea rsi, [_ZL13CursorPipette]
        mov edx, 326
        call _ZN12CustomCursor4LoadEmj
        lea rdi, [cursors+16]
        lea rsi, [_ZL10CursorFill]
        mov edx, 326
        call _ZN12CustomCursor4LoadEmj
        lea rdi, [cursors+24]
        lea rsi, [_ZL10CursorLine]
        mov edx, 326
        call _ZN12CustomCursor4LoadEmj
        lea rdi, [cursors+32]
        lea rsi, [_ZL15CursorRectangle]
        mov edx, 326
        call _ZN12CustomCursor4LoadEmj
        lea rdi, [cursors+40]
        lea rsi, [_ZL9CursorBar]
        mov edx, 326
        call _ZN12CustomCursor4LoadEmj
        lea rdi, [cursors+48]
        lea rsi, [_ZL12CursorSelect]
        mov edx, 326
        call _ZN12CustomCursor4LoadEmj
        movzx eax, byte[_ZL5param]
        test eax, eax
        je cmm_LBB86_21
        lea rbx, [_ZL5param]
        cmp eax, 34
        jne cmm_LBB86_22
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        cmp eax, 3
        jl cmm_LBB86_23
        dec eax
        cmp byte[rax + rbx], 34
        jne cmm_LBB86_23
        mov byte[rax + rbx], 0
        lea rbx, [_ZL5param+1]
        jmp cmm_LBB86_22
cmm_LBB86_21:
        lea rbx, [path]
        mov rdi, rbx
        call _ZL11file_existsIPcEbT_
        test al, al
        je cmm_LBB86_23
cmm_LBB86_22:
        mov rdi, rbx
        call _Z9read_iconPKc
cmm_LBB86_23:
        cmp qword[picture], 0
        jne cmm_LBB86_25
        push 32
        pop rdi
        mov esi, edi
        xor edx, edx
        call _Z10new_canvasiib
        cmp qword[picture], 0
        je cmm_LBB86_85
cmm_LBB86_25:
        cmp dword[frame_w], 0
        jne cmm_LBB86_27
        mov byte[_ZL12cmm_min_size], 1
        jmp cmm_LBB86_27
cmm_LBB86_53:
        push 1
        pop rcx
        test al, 16
        jne cmm_LBB86_81
        bt eax, 25
        jae cmm_LBB86_56
        and dword[_ZL5mouse+8], 0
        and dword[_ZL5mouse+40], 0
        and qword[_ZL5mouse+56], 0
        jmp cmm_LBB86_56
cmm_LBB86_63:
        push 5
        pop r14
        cmp r15, qword[rbp - 48]
        jle cmm_LBB86_65
        mov rdi, qword[rbp - 48]
        call _ZL18cmm_reserve_canvasl
cmm_LBB86_65:
        call cmm_ticks
        add rax, r14
        mov qword[_ZL12cmm_retry_at], rax
cmm_LBB86_66:
        bt r13d, 11
        jb cmm_LBB86_84
        test r13b, 2
        jne cmm_LBB86_68
        test r13b, 8
        jne cmm_LBB86_78
        test r13b, 1
        je cmm_LBB86_27
        call _Z8keyboardv
        jmp cmm_LBB86_84
cmm_LBB86_68:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse+9], 1
        lea rdi, [_ZL11cmm_buttons]
        je cmm_LBB86_79
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse]
        mov edx, dword[_ZL5mouse+4]
        imul rcx, rcx, 20
cmm_LBB86_70:
        test rcx, rcx
        je cmm_LBB86_79
        mov esi, eax
        sub esi, dword[rcx + rdi - 20]
        cmp esi, dword[rcx + rdi - 12]
        jae cmm_LBB86_73
        mov esi, edx
        sub esi, dword[rcx + rdi - 16]
        cmp esi, dword[rcx + rdi - 8]
        jb cmm_LBB86_80
cmm_LBB86_73:
        add rcx, -20
        jmp cmm_LBB86_70
cmm_LBB86_78:
        call _ZL13cmm_mouse_getv
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[_ZL5mouse+80], eax
        jmp cmm_LBB86_79
cmm_LBB86_80:
        mov ecx, dword[rcx + rdi - 4]
        mov eax, 16777215
        and ecx, eax
cmm_LBB86_81:
        movzx edi, cx
        call _Z7commandi
cmm_LBB86_84:
        call _Z11draw_windowv
cmm_LBB86_27:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB86_28
        mov eax, dword[frame_w]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB86_30
        test eax, eax
        push -4
        pop r10
        push -1
        pop rbx
        je cmm_LBB86_38
        xor eax, eax
        push -2
        pop rcx
cmm_LBB86_33:
        cmp eax, 3
        je cmm_LBB86_38
        xor edx, edx
        mov rsi, qword[frame]
        mov edi, r10d
cmm_LBB86_35:
        mov r8d, edx
        xor r8d, eax
        cmp r8d, 3
        je cmm_LBB86_36
        mov r8d, dword[frame_h]
        add r8d, ecx
        imul r8d, dword[frame_w]
        lea r9d, [rdi + r8]
        add r8d, edi
        inc r8d
        mov dword[rsi + 4*r8], 7898768
        mov dword[rsi + 4*r9], 12634319
        inc edx
        add edi, -3
        jmp cmm_LBB86_35
cmm_LBB86_36:
        inc eax
        add ecx, -3
        jmp cmm_LBB86_33
cmm_LBB86_28:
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
        jmp cmm_LBB86_84
cmm_LBB86_30:
        push -1
        pop rbx
        jmp cmm_LBB86_39
cmm_LBB86_38:
        mov rdi, qword[frame]
        call cmm_present_buffer
        mov byte[_ZL9cmm_dirty], 0
        mov eax, dword[frame_w]
cmm_LBB86_39:
        push 16
        pop r15
        mov r12, rbx
        test eax, eax
        je cmm_LBB86_41
        call cmm_ticks
        mov r12, qword[_ZL12cmm_retry_at]
        xor r15d, r15d
        sub r12, rax
        cmovbe r12, rbx
        setbe r15b
        shl r15d, 12
        or r15, 16
cmm_LBB86_41:
        or r15, 100665871
        mov byte[_ZL17cmm_pending_mouse], 0
        mov r13d, dword[_ZL5mouse+56]
        mov rax, r12
cmm_LBB86_42:
        add rax, -1
        mov qword[rbp - 56], rax
        mov rcx, r12
        push 1
        pop rax
        cmovb rcx, rax
        test r13d, r13d
        cmove rcx, r12
        mov qword[rbp - 64], rcx
cmm_LBB86_43:
        push 15
        pop rdi
        mov rsi, r15
        mov rdx, qword[rbp - 64]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r13d, r13d
        je cmm_LBB86_52
        test rax, rax
        jne cmm_LBB86_52
        mov eax, dword[_ZL5mouse]
        mov dword[rbp - 48], eax
        mov ebx, dword[_ZL5mouse+4]
        mov r14d, dword[_ZL5mouse+56]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        mov eax, dword[rbp - 48]
        cmp eax, dword[_ZL5mouse]
        jne cmm_LBB86_49
        cmp ebx, dword[_ZL5mouse+4]
        jne cmm_LBB86_49
        mov eax, dword[_ZL5mouse+8]
        mov ecx, eax
        and ecx, 7
        cmp r14d, ecx
        jne cmm_LBB86_49
        and eax, 1792
        jne cmm_LBB86_49
        test r12, r12
        js cmm_LBB86_43
        cmp r12, 2
        mov rax, qword[rbp - 56]
        mov r12, rax
        jae cmm_LBB86_42
        jmp cmm_LBB86_27
cmm_LBB86_49:
        mov byte[_ZL17cmm_pending_mouse], 1
        push 2
        pop rax
cmm_LBB86_56:
        mov r13, rax
        or r13, 2
        test eax, 67108868
        cmove r13, rax
        mov eax, r13d
        and eax, 514
        cmp eax, 512
        jne cmm_LBB86_58
        call _ZL13cmm_mouse_getv
        push 13
        pop rdi
        push 102
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[_ZL5mouse+52], eax
cmm_LBB86_79:
        mov byte[_ZL17cmm_pending_mouse], 1
        call _Z7pointerv
        test al, al
        je cmm_LBB86_27
        jmp cmm_LBB86_84
cmm_LBB86_58:
        bt r13d, 12
        jae cmm_LBB86_66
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
        jle cmm_LBB86_66
        mov r12, rax
        mov ebx, r12d
        shr ebx, 16
        mov eax, dword[frame_w]
        movsxd rcx, dword[frame_h]
        imul rcx, rax
        movzx eax, r12w
        mov r15, rbx
        imul r15, rax
        mov qword[rbp - 48], rcx
        cmp r15, rcx
        jle cmm_LBB86_62
        mov rdi, r15
        call _ZL18cmm_reserve_canvasl
        push 25
        pop r14
        test eax, eax
        je cmm_LBB86_65
cmm_LBB86_62:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r12
        call cmm_call
        cmp rax, r12
        jne cmm_LBB86_63
        movzx eax, r12w
        mov dword[frame_w], eax
        mov dword[frame_h], ebx
        cmp r15, qword[rbp - 48]
        jge cmm_LBB86_76
        mov rdi, r15
        call _ZL18cmm_reserve_canvasl
cmm_LBB86_76:
        and dword[_ZL9cmm_count], 0
        jmp cmm_LBB86_84
cmm_LBB86_52:
        test rax, rax
        jns cmm_LBB86_53
cmm_LBB86_85:
        call _ZL11ExitProcessv
_ZL12cmm_load_boxi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB87_10
        lea rdx, [cmm_L_str_56]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB87_12
        mov rbx, rax
        lea rcx, [cmm_L_str_57]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB87_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_58]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB87_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_59]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB87_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_60]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB87_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_61]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB87_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_62]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB87_11
        lea rsi, [cmm_L_str_63]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB87_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB87_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB87_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB87_12:
        call _ZL11ExitProcessv
_ZL13cmm_load_proci:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov bl, 1
        cmp qword[_ZL8cmm_proc], 0
        je cmm_LBB88_1
cmm_LBB88_7:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB88_1:
        lea rdx, [cmm_L_str_64]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB88_2
        mov r14, rax
        lea rcx, [cmm_L_str_65]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB88_5
        mov qword[_ZL8cmm_proc+8], rax
        lea rcx, [cmm_L_str_66]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB88_5
        mov qword[_ZL8cmm_proc+16], rax
        mov qword[_ZL8cmm_proc], r14
        jmp cmm_LBB88_7
cmm_LBB88_5:
        xor ebx, ebx
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB88_7
cmm_LBB88_2:
        xor ebx, ebx
        jmp cmm_LBB88_7
        align 2, 0x90
_ZN12libimg_image4loadIPKcEEbT_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov rdi, rsi
        call _ZL13img_from_fileIPKcEmT_
        mov r14, rax
        test rax, rax
        je cmm_LBB89_2
        mov rdi, qword[rbx + 72]
        call _ZL11img_destroym
        mov qword[rbx + 72], r14
        push 10
        pop rcx
        mov rdi, rbx
        mov rsi, r14
        rep movsq
cmm_LBB89_2:
        test r14, r14
        setne al
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN12CustomCursor4LoadEmj:
        mov rax, qword[rdi]
        test edx, edx
        je cmm_LBB90_7
        mov r9, rsi
        test rsi, rsi
        je cmm_LBB90_7
        test rax, rax
        jne cmm_LBB90_7
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov r8d, edx
        push 13
        pop rdi
        push 1
        pop rcx
        mov esi, 177
        mov rdx, r9
        call cmm_call
        test rax, rax
        jle cmm_LBB90_4
        mov qword[rbx], rax
        jmp cmm_LBB90_6
cmm_LBB90_4:
        mov rax, qword[rbx]
cmm_LBB90_6:
        add rsp, 8
        pop rbx
        pop rbp
cmm_LBB90_7:
        ret
_ZL9img_firstm:
        push rbp
        mov rbp, rsp
cmm_LBB91_1:
        mov rax, rdi
        test rdi, rdi
        je cmm_LBB91_3
        mov rdi, qword[rax + 24]
        test rdi, rdi
        jne cmm_LBB91_1
cmm_LBB91_3:
        pop rbp
        ret
_ZL8img_clipRiS_S_jj:
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rax, dword[rdi]
        movsxd r10, dword[rsi]
        cmp eax, r10d
        mov r9d, r10d
        cmovl r9d, eax
        movsxd r11, r9d
        neg r11
        xor r9d, r9d
        test r11, r11
        cmovg r9, r11
        movsxd r11, dword[rdx]
        mov ebx, ecx
        sub rbx, rax
        cmp rbx, r11
        cmovge rbx, r11
        mov ecx, r8d
        sub rcx, r10
        cmp rbx, rcx
        cmovl rcx, rbx
        cmp rcx, r9
        jle cmm_LBB92_2
        add eax, r9d
        mov dword[rdi], eax
        add dword[rsi], r9d
        mov eax, ecx
        sub eax, r9d
        mov dword[rdx], eax
cmm_LBB92_2:
        cmp rcx, r9
        setg al
        pop rbx
        pop rbp
        ret
_ZL9img_pixelPK12libimg_imagejj:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 32]
        cmp ecx, 2
        je cmm_LBB93_4
        cmp ecx, 3
        jne cmm_LBB93_5
        push 4
        jmp cmm_LBB93_3
cmm_LBB93_4:
        push 3
cmm_LBB93_3:
        pop r8
        jmp cmm_LBB93_6
cmm_LBB93_5:
        xor r8d, r8d
        cmp ecx, 7
        sete r8b
cmm_LBB93_6:
        mov r9d, dword[rdi + 4]
        mov eax, r9d
        imul eax, edx
        add eax, esi
        imul eax, r8d
        add rax, qword[rdi + 40]
        cmp ecx, 6
        jne cmm_LBB93_8
        add r9d, 7
        shr r9d, 3
        imul r9d, edx
        mov ecx, esi
        shr ecx, 3
        add ecx, r9d
        movzx eax, byte[rax + rcx]
        mov rcx, qword[rdi + 48]
        not sil
        movzx edx, sil
        and edx, 7
        xor esi, esi
        bt eax, edx
        setb sil
        mov eax, -16777216
        or eax, dword[rcx + 4*rsi]
        jmp cmm_LBB93_14
cmm_LBB93_8:
        cmp r8d, 4
        je cmm_LBB93_11
        cmp r8d, 1
        jne cmm_LBB93_12
        movzx eax, byte[rax]
        imul eax, eax, 65793
        jmp cmm_LBB93_13
cmm_LBB93_11:
        mov eax, dword[rax]
        jmp cmm_LBB93_14
cmm_LBB93_12:
        movzx ecx, word[rax + 1]
        shl ecx, 8
        movzx eax, byte[rax]
        or eax, ecx
cmm_LBB93_13:
        or eax, -16777216
cmm_LBB93_14:
        pop rbp
        ret
_ZL17cmm_dialog_redrawv:
        push rbp
        mov rbp, rsp
        call qword[_ZL8cmm_proc+24]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB94_2
        mov rdi, qword[frame]
        call cmm_present_buffer
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB94_2:
        pop rbp
        ret
_ZL9img_storeP12libimg_imagejjj:
        mov r9d, dword[rdi + 32]
        cmp r9d, 2
        je cmm_LBB95_4
        cmp r9d, 3
        jne cmm_LBB95_5
        push 4
        jmp cmm_LBB95_3
cmm_LBB95_4:
        push 3
cmm_LBB95_3:
        pop r10
        jmp cmm_LBB95_6
cmm_LBB95_5:
        xor r10d, r10d
        cmp r9d, 7
        sete r10b
cmm_LBB95_6:
        push rbp
        mov rbp, rsp
        push rbx
        mov r8d, dword[rdi + 4]
        mov ebx, r8d
        imul ebx, edx
        add ebx, esi
        imul ebx, r10d
        add rbx, qword[rdi + 40]
        cmp r9d, 6
        je cmm_LBB95_10
        cmp r10d, 1
        je cmm_LBB95_10
        mov byte[rbx], cl
        mov byte[rbx + 1], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rbx + 2], al
        cmp r10d, 4
        jne cmm_LBB95_13
        shr ecx, 24
        mov byte[rbx + 3], cl
        jmp cmm_LBB95_13
cmm_LBB95_10:
        mov edi, 255
        mov eax, ecx
        and eax, edi
        mov r9d, ecx
        shr r9d, 8
        and r9d, edi
        add r9d, eax
        mov eax, ecx
        shr eax, 16
        and eax, edi
        add eax, r9d
        cmp r10d, 1
        jne cmm_LBB95_12
        mov cx, 3
        xor edx, edx
        div cx
        mov byte[rbx], al
        jmp cmm_LBB95_13
cmm_LBB95_12:
        add r8d, 7
        shr r8d, 3
        imul r8d, edx
        mov r9d, eax
        mov eax, esi
        shr eax, 3
        add eax, r8d
        and sil, 7
        mov edx, 128
        mov ecx, esi
        shr edx, cl
        mov edi, -129
        sar edi, cl
        movzx ecx, byte[rbx + rax]
        and edi, ecx
        xor ecx, ecx
        cmp r9d, 381
        cmovae ecx, edx
        or ecx, edi
        mov byte[rbx + rax], cl
cmm_LBB95_13:
        pop rbx
        pop rbp
        ret
_ZL9img_chunkPhjj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, esi
        mov rbx, rdi
        mov ecx, edx
        shr ecx, 24
        mov byte[rdi], cl
        mov ecx, edx
        shr ecx, 16
        mov byte[rdi + 1], cl
        mov byte[rdi + 2], dh
        mov byte[rdi + 3], dl
        add rdi, 4
        mov ecx, esi
        shr ecx, 24
        mov byte[rbx + 4], cl
        mov ecx, esi
        shr ecx, 16
        mov byte[rbx + 5], cl
        mov byte[rbx + 6], ah
        mov byte[rbx + 7], al
        mov r14d, edx
        lea esi, [rdx + 4]
        call _ZL7img_crcPKhj
        bswap eax
        lea rcx, [rbx + r14]
        add rcx, 12
        mov dword[rcx - 4], eax
        mov rax, rcx
        pop rbx
        pop r14
        pop rbp
        ret
_ZL7img_crcPKhj:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
        push 8
        pop rcx
cmm_LBB97_2:
        sub esi, 1
        jb cmm_LBB97_6
        movzx edx, byte[rdi]
        xor eax, edx
        mov edx, ecx
cmm_LBB97_4:
        sub edx, 1
        jb cmm_LBB97_1
        mov r8d, eax
        shr r8d, 1
        and eax, 1
        neg eax
        and eax, -306674912
        xor eax, r8d
        jmp cmm_LBB97_4
cmm_LBB97_1:
        inc rdi
        jmp cmm_LBB97_2
cmm_LBB97_6:
        not eax
        pop rbp
        ret
_ZL11img_decimalPhj:
        push 10
        pop r8
        mov eax, esi
        xor edx, edx
        div r8d
        push 1
        pop rcx
cmm_LBB98_1:
        cmp ecx, eax
        ja cmm_LBB98_2
        imul ecx, ecx, 10
        jmp cmm_LBB98_1
cmm_LBB98_2:
        push rbp
        mov rbp, rsp
cmm_LBB98_3:
        test ecx, ecx
        je cmm_LBB98_5
        mov eax, esi
        xor edx, edx
        div ecx
        add al, 48
        mov byte[rdi], al
        inc rdi
        mov esi, edx
        mov eax, ecx
        xor edx, edx
        div r8d
        mov ecx, eax
        jmp cmm_LBB98_3
cmm_LBB98_5:
        mov rax, rdi
        pop rbp
        ret
_ZL10cmm_dialogP10opendialogb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        and dword[rdi + 72], 0
        push 2
        pop r12
        cmp qword[rdi + 80], 0
        je cmm_LBB99_1
        mov rbx, rdi
        cmp dword[rdi], 2
        ja cmm_LBB99_1
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB99_1
        mov r14d, esi
        call _ZL13cmm_load_proci
        test al, al
        je cmm_LBB99_1
        mov eax, dword[rbx]
        mov dword[_ZL8cmm_proc+32], eax
        mov rax, qword[rbx + 48]
        mov qword[_ZL8cmm_proc+9256], rax
        and qword[_ZL8cmm_proc+9264], 0
        mov rsi, qword[rbx + 80]
        mov rdx, qword[rbx + 88]
        lea rdi, [_ZL8cmm_proc+40]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB99_1
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+8]
        cmp dword[_ZL8cmm_proc+36], 2
        je cmm_LBB99_1
        test r14b, r14b
        je cmm_LBB99_27
        mov rsi, qword[rbx + 32]
        test rsi, rsi
        je cmm_LBB99_10
        mov rdx, qword[rbx + 40]
        lea rdi, [_ZL8cmm_proc+4136]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB99_1
cmm_LBB99_10:
        mov rax, qword[rbx + 96]
        test rax, rax
        je cmm_LBB99_15
        mov rdx, qword[rbx + 104]
        mov byte[_ZL8cmm_proc+8232], 0
        mov ecx, 1024
        cmp rdx, rcx
        cmovb rcx, rdx
        mov rdx, rcx
        neg rdx
        push -1
        pop rsi
        lea rdi, [_ZL8cmm_proc]
cmm_LBB99_12:
        lea r8, [rdx + rsi]
        cmp r8, -1
        je cmm_LBB99_1
        mov r8b, byte[rax + rsi + 1]
        mov byte[rsi + rdi + 8233], r8b
        inc rsi
        test r8b, r8b
        jne cmm_LBB99_12
        cmp rsi, rcx
        jae cmm_LBB99_1
cmm_LBB99_15:
        cmp dword[_ZL8cmm_proc+32], 0
        jne cmm_LBB99_26
        mov rax, qword[rbx + 112]
        test rax, rax
        je cmm_LBB99_26
        mov ecx, dword[rax]
        test ecx, ecx
        je cmm_LBB99_26
        lea edx, [rcx - 95]
        cmp edx, -90
        jb cmm_LBB99_1
        lea edx, [rcx - 5]
        cmp byte[rax + rdx + 4], 0
        jne cmm_LBB99_1
        lea rsi, [rax + 4]
        add ecx, -4
        push 1
        pop rdx
cmm_LBB99_21:
        cmp rcx, 2
        jb cmm_LBB99_25
        cmp byte[rax + rcx + 2], 0
        jne cmm_LBB99_24
        dec rcx
        jmp cmm_LBB99_21
cmm_LBB99_24:
        mov edx, ecx
cmm_LBB99_25:
        mov dword[_ZL8cmm_proc+9280], edx
        lea r15, [_ZL8cmm_proc+9280]
        lea rdi, [_ZL8cmm_proc+9284]
        call _ZL6memmovmmj
        mov qword[_ZL8cmm_proc+9264], r15
cmm_LBB99_26:
        mov rax, qword[rbx + 64]
        test rax, rax
        lea rcx, [_ZL17cmm_dialog_redrawv]
        cmove rcx, rax
        mov qword[_ZL8cmm_proc+24], rax
        mov qword[_ZL8cmm_proc+9272], rcx
        lea rdi, [_ZL8cmm_proc+32]
        mov byte[_ZL8cmm_proc+9376], 1
        call qword[_ZL8cmm_proc+16]
        mov byte[_ZL8cmm_proc+9376], 0
        cmp eax, 1
        jne cmm_LBB99_33
cmm_LBB99_27:
        mov rdi, qword[rbx + 80]
        mov rsi, qword[rbx + 88]
        lea rdx, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB99_1
        mov r15, qword[rbx + 32]
        mov rsi, qword[rbx + 40]
        lea rdx, [_ZL8cmm_proc+4136]
        mov rdi, r15
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB99_1
        mov rdi, qword[rbx + 96]
        mov rsi, qword[rbx + 104]
        lea rdx, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        mov ecx, eax
        mov eax, r12d
        test cl, cl
        je cmm_LBB99_33
        lea rsi, [_ZL8cmm_proc+4136]
        mov rdi, r15
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[rbx + 96]
        lea rsi, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[rbx + 80]
        lea rsi, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        test r14b, r14b
        je cmm_LBB99_31
        push 1
        pop rax
        mov dword[rbx + 72], 1
        jmp cmm_LBB99_33
cmm_LBB99_1:
        mov eax, r12d
cmm_LBB99_33:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB99_31:
        mov eax, dword[rbx + 72]
        jmp cmm_LBB99_33
_ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer:
        mov byte[rdi], 0
        test rsi, rsi
        je cmm_LBB100_1
        push rbp
        mov rbp, rsp
        mov eax, 4096
        cmp rdx, rax
        cmovb rax, rdx
        xor edx, edx
cmm_LBB100_4:
        mov rcx, rdx
        cmp rax, rdx
        je cmm_LBB100_6
        mov r8b, byte[rsi + rcx]
        mov byte[rdi + rcx], r8b
        lea rdx, [rcx + 1]
        test r8b, r8b
        jne cmm_LBB100_4
cmm_LBB100_6:
        cmp rcx, rax
        setb al
        pop rbp
        ret
cmm_LBB100_1:
        mov al, 1
        ret
_ZL15cmm_dialog_fits15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB101_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        mov rdi, rdx
        call _ZL10cmm_lengthPKc
        mov eax, eax
        cmp rax, rbx
        setb al
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB101_1:
        mov al, 1
        ret
_ZL15cmm_dialog_copy15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB102_1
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
cmm_LBB102_1:
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB103_1
        push -1
        pop rax
cmm_LBB103_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB103_3
        jmp cmm_LBB103_4
cmm_LBB103_1:
        xor eax, eax
cmm_LBB103_4:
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
        jle cmm_LBB105_2
        mov qword[frame], rax
        push 1
        pop rbx
cmm_LBB105_2:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL11edit_canvasm:
        push rbp
        mov rbp, rsp
        call _ZL10cmm_canvasv
        test byte[entry+58], 1
        lea rcx, [_ZZL10cmm_canvasvE6canvas]
        lea rax, [_ZZL11edit_canvasmE7unicode]
        cmove rax, rcx
        pop rbp
        ret
_ZL10cmm_canvasv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL12cmm_load_boxi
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
        je cmm_LBB108_56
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
cmm_LBB108_2:
        mov r14d, dword[rbp - 60]
        mov rax, qword[rbp - 80]
        movzx edx, byte[rax]
        test edx, edx
        je cmm_LBB108_56
        mov eax, dword[frame_w]
        cmp r14d, eax
        jge cmm_LBB108_56
        test dl, dl
        js cmm_LBB108_6
        mov r12d, edx
cmm_LBB108_17:
        push 1
        pop rdi
        jmp cmm_LBB108_18
cmm_LBB108_6:
        lea ecx, [rdx + 11]
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp cl, -51
        jb cmm_LBB108_18
        cmp dl, -16
        push 4
        pop rcx
        sbb ecx, 0
        cmp dl, -32
        push 2
        pop rsi
        cmovb ecx, esi
        push 127
        pop rsi
        shr esi, cl
        and esi, edx
        push 1
        pop rdi
cmm_LBB108_8:
        cmp rdi, rcx
        jae cmm_LBB108_11
        mov r8, qword[rbp - 80]
        movzx r8d, byte[r8 + rdi]
        mov r9d, r8d
        and r9d, -64
        cmp r9d, 128
        jne cmm_LBB108_16
        shl esi, 6
        and r8d, 63
        or esi, r8d
        inc rdi
        jmp cmm_LBB108_8
cmm_LBB108_11:
        and dl, -16
        cmp dl, -32
        jne cmm_LBB108_13
        push 63
        pop rdx
        mov r12d, edx
        push 1
        pop rdi
        cmp esi, 2048
        jb cmm_LBB108_18
cmm_LBB108_13:
        cmp ecx, 4
        jne cmm_LBB108_15
        push 63
        pop rdx
        mov r12d, edx
        push 1
        pop rdi
        cmp esi, 65536
        jb cmm_LBB108_18
cmm_LBB108_15:
        mov edx, esi
        and edx, -2048
        cmp edx, 55296
        sete dl
        cmp esi, 1114112
        setae dil
        or dil, dl
        push 63
        pop rdx
        cmovne esi, edx
        push 1
        pop rdx
        cmovne ecx, edx
        mov r12d, esi
        mov edi, ecx
cmm_LBB108_18:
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
        jg cmm_LBB108_56
        mov eax, edi
        add qword[rbp - 80], rax
        cmp r8d, 28671
        mov dword[rbp - 56], r8d
        ja cmm_LBB108_22
        cmp byte[_ZZL14cmm_wide_glyphjE5tried], 1
        jne cmm_LBB108_24
        mov r11, qword[_ZZL14cmm_wide_glyphjE5tiles]
        jmp cmm_LBB108_27
cmm_LBB108_22:
        cmp r12d, 128
        jb cmm_LBB108_55
        mov edi, r12d
        mov ebx, r9d
        call compact_unicode_glyph
        mov r9d, ebx
        mov r8d, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
        mov r11, rax
        jmp cmm_LBB108_29
cmm_LBB108_24:
        mov byte[_ZZL14cmm_wide_glyphjE5tried], 1
        mov edi, 917504
        mov ebx, r9d
        call _ZL16cmm_try_allocatem
        mov qword[_ZZL14cmm_wide_glyphjE5tiles], rax
        test rax, rax
        je cmm_LBB108_55
        mov edx, 917504
        lea rdi, [cmm_L_str_53]
        mov rsi, rax
        call load_bounded
        mov r11, qword[_ZZL14cmm_wide_glyphjE5tiles]
        cmp rax, 917504
        jne cmm_LBB108_52
        mov r10d, dword[rbp - 48]
        mov r8d, dword[rbp - 56]
        mov r9d, ebx
cmm_LBB108_27:
        test r11, r11
        je cmm_LBB108_55
        mov eax, r12d
        shl eax, 5
        add eax, -393216
        add r11, rax
cmm_LBB108_29:
        test r11, r11
        je cmm_LBB108_55
        xor ebx, ebx
        mov dword[rbp - 88], r14d
        mov qword[rbp - 112], r11
cmm_LBB108_31:
        cmp ebx, dword[rbp - 92]
        je cmm_LBB108_2
        test byte[rbp - 52], 16
        jne cmm_LBB108_35
        cmp r8d, 28672
        jae cmm_LBB108_36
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
        jmp cmm_LBB108_37
cmm_LBB108_35:
        lea eax, [rbx + 1]
        mov ecx, ebx
        jmp cmm_LBB108_37
cmm_LBB108_36:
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
cmm_LBB108_37:
        mov ecx, ecx
        mov eax, eax
        xor r13d, r13d
cmm_LBB108_38:
        cmp rcx, rax
        jae cmm_LBB108_43
        cmp r8d, 28671
        ja cmm_LBB108_41
        movzx edx, word[r11 + 2*rcx]
        rol dx, 8
        movzx edx, dx
        jmp cmm_LBB108_42
cmm_LBB108_41:
        movzx edx, byte[r11 + rcx]
cmm_LBB108_42:
        or r13d, edx
        inc rcx
        jmp cmm_LBB108_38
cmm_LBB108_43:
        mov qword[rbp - 120], rbx
        mov eax, ebx
        imul eax, r10d
        add eax, dword[rbp - 64]
        mov dword[rbp - 100], eax
        xor ebx, ebx
        push 16
        pop rax
        mov r15d, eax
cmm_LBB108_44:
        cmp r9d, ebx
        je cmm_LBB108_51
        cmp r8d, 28671
        ja cmm_LBB108_47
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
        jmp cmm_LBB108_48
cmm_LBB108_47:
        mov edx, dword[rbp - 96]
        mov ecx, ebx
        shl edx, cl
cmm_LBB108_48:
        test edx, r13d
        je cmm_LBB108_50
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
cmm_LBB108_50:
        inc ebx
        add r15d, 16
        add r14d, r10d
        jmp cmm_LBB108_44
cmm_LBB108_51:
        mov rbx, qword[rbp - 120]
        inc ebx
        mov r14d, dword[rbp - 88]
        mov r11, qword[rbp - 112]
        jmp cmm_LBB108_31
cmm_LBB108_16:
        push 63
        pop rcx
        mov r12d, ecx
        jmp cmm_LBB108_17
cmm_LBB108_52:
        test r11, r11
        je cmm_LBB108_54
        mov eax, dword[r11 - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rcx, qword[rdx + 8*rax]
        mov qword[r11], rcx
        mov qword[rdx + 8*rax], r11
cmm_LBB108_54:
        and qword[_ZZL14cmm_wide_glyphjE5tiles], 0
cmm_LBB108_55:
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
        jmp cmm_LBB108_2
cmm_LBB108_56:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL17cmm_key_characterhh:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je cmm_LBB109_1
cmm_LBB109_22:
        pop rbp
        ret
cmm_LBB109_1:
        cmp sil, 71
        je cmm_LBB109_15
        movzx eax, sil
        cmp eax, 72
        je cmm_LBB109_13
        cmp eax, 73
        je cmm_LBB109_17
        cmp eax, 75
        je cmm_LBB109_5
        cmp eax, 83
        je cmm_LBB109_19
        cmp eax, 79
        je cmm_LBB109_16
        cmp eax, 80
        je cmm_LBB109_14
        cmp eax, 81
        je cmm_LBB109_18
        cmp eax, 82
        je cmm_LBB109_20
        cmp eax, 77
        jne cmm_LBB109_21
        mov al, -77
        jmp cmm_LBB109_22
cmm_LBB109_14:
        mov al, -79
        jmp cmm_LBB109_22
cmm_LBB109_13:
        mov al, -78
        jmp cmm_LBB109_22
cmm_LBB109_20:
        mov al, -71
        jmp cmm_LBB109_22
cmm_LBB109_18:
        mov al, -73
        jmp cmm_LBB109_22
cmm_LBB109_5:
        mov al, -80
        jmp cmm_LBB109_22
cmm_LBB109_21:
        xor eax, eax
        jmp cmm_LBB109_22
cmm_LBB109_16:
        mov al, -75
        jmp cmm_LBB109_22
cmm_LBB109_19:
        mov al, -74
        jmp cmm_LBB109_22
cmm_LBB109_15:
        mov al, -76
        jmp cmm_LBB109_22
cmm_LBB109_17:
        mov al, -72
        jmp cmm_LBB109_22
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
        jle cmm_LBB110_2
        mov qword[rbx], rax
cmm_LBB110_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10img_decodemjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 776
        xor r8d, r8d
        test rdi, rdi
        je cmm_LBB111_651
        mov r12d, esi
        cmp esi, 2
        jb cmm_LBB111_651
        mov r13, rdi
        movzx r14d, byte[rdi]
        mov r15d, r12d
        cmp r14d, 77
        je cmm_LBB111_10
        cmp r14d, 73
        jne cmm_LBB111_11
        cmp byte[r13 + 1], 73
        jne cmm_LBB111_11
cmm_LBB111_5:
        lea r14, [rbp - 704]
        mov edx, 320
        mov rdi, r14
        xor esi, esi
        call memset
        mov qword[r14 - 16], r13
        mov qword[r14 - 8], r15
        cmp r12d, 8
        jb cmm_LBB111_650
        movzx eax, byte[r13]
        cmp eax, 77
        je cmm_LBB111_101
        cmp eax, 73
        jne cmm_LBB111_650
        xor ebx, ebx
        cmp byte[r13 + 1], 73
        jne cmm_LBB111_650
        movzx eax, word[r13 + 2]
        xor r14d, r14d
        jmp cmm_LBB111_103
cmm_LBB111_10:
        cmp byte[r13 + 1], 77
        je cmm_LBB111_5
cmm_LBB111_11:
        cmp r12d, 8
        jb cmm_LBB111_36
        mov rdi, r13
        call _ZL6img_bePKh
        cmp eax, 1734962544
        jne cmm_LBB111_36
        lea rbx, [r13 + 4]
        mov rdi, rbx
        call _ZL6img_bePKh
        cmp eax, 544760678
        jne cmm_LBB111_36
        and qword[rbp - 664], 0
        and qword[rbp - 672], 0
        and qword[rbp - 680], 0
        and qword[rbp - 688], 0
        and qword[rbp - 704], 0
        and qword[rbp - 712], 0
        mov qword[rbp - 720], r13
        mov qword[rbp - 696], r15
        mov qword[rbp - 248], r13
        cmp r12d, 26
        jb cmm_LBB111_650
        mov rdi, r13
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, 1734962544
        jne cmm_LBB111_650
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, 544760678
        jne cmm_LBB111_650
        cmp byte[r13 + 8], 32
        jne cmm_LBB111_650
        cmp byte[r13 + 13], 0
        jne cmm_LBB111_650
        lea rbx, [r13 + 9]
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        xor ecx, ecx
        cmp eax, 1718185061
        jne cmm_LBB111_274
cmm_LBB111_20:
        mov qword[rbp - 64], rcx
        mov dword[rbp - 680], ecx
        lea rdi, [r13 + 14]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov ebx, eax
        mov dword[rbp - 688], eax
        lea rdi, [r13 + 18]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov r14d, eax
        mov dword[rbp - 684], eax
        lea rdi, [r13 + 22]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 676], eax
        test ebx, ebx
        je cmm_LBB111_650
        cmp eax, 2
        ja cmm_LBB111_650
        cmp ebx, 65535
        ja cmm_LBB111_650
        lea ecx, [r14 - 65536]
        cmp ecx, -65535
        jb cmm_LBB111_650
        mov ecx, r14d
        imul ecx, ebx
        cmp ecx, 16777215
        ja cmm_LBB111_650
        mov qword[rbp - 128], r14
        mov dword[rbp - 136], ebx
        mov qword[rbp - 56], r12
        lea rcx, [r13 + 26]
        lea rbx, [rbp - 192]
        mov qword[rbx], rcx
        mov qword[rbp - 104], r13
        add r15, r13
        mov qword[rbp - 88], r15
        mov qword[rbx + 8], r15
        mov dword[rbp - 72], eax
        cmp eax, 2
        sete al
        mov rcx, qword[rbp - 64]
        test ecx, ecx
        setne dl
        and dl, al
        mov byte[rbp - 80], dl
        lea r14, [rbp - 320]
        lea r15, [rbp - 272]
        lea r12, [rbp - 248]
        mov dword[rbp - 96], 0
        xor eax, eax
        mov qword[rbp - 120], rax
        mov dword[rbp - 112], 0
        mov eax, ecx
        mov dword[rbp - 48], ecx
cmm_LBB111_26:
        mov ecx, dword[rbp - 72]
cmm_LBB111_27:
        cmp ecx, 2
        sete al
        cmp dword[rbp - 48], 0
        setne cl
        and cl, al
        movzx r13d, cl
cmm_LBB111_28:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        mov rcx, r12
        mov r8d, r13d
        call _ZN7kiv_xcfL12xcf_propertyEPNS_6CursorEPjS2_PPKhi
        test eax, eax
        je cmm_LBB111_650
        mov eax, dword[rbp - 320]
        test eax, eax
        je cmm_LBB111_279
        cmp eax, 1
        je cmm_LBB111_32
        cmp eax, 17
        jne cmm_LBB111_28
        jmp cmm_LBB111_34
cmm_LBB111_32:
        mov ecx, dword[rbp - 72]
        cmp ecx, 2
        mov eax, 0
        mov edx, dword[rbp - 48]
        cmove edx, eax
        mov dword[rbp - 48], edx
        cmp byte[rbp - 80], 0
        je cmm_LBB111_27
        mov r13, qword[rbp - 248]
        mov rdi, r13
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov ecx, dword[rbp - 72]
        mov dword[rbp - 112], eax
        add r13, 4
        mov qword[rbp - 120], r13
        mov rax, qword[rbp - 64]
        mov dword[rbp - 48], eax
        jmp cmm_LBB111_27
cmm_LBB111_34:
        cmp dword[rbp - 272], 1
        jne cmm_LBB111_650
        mov rax, qword[rbp - 248]
        movzx eax, byte[rax]
        mov dword[rbp - 96], eax
        cmp eax, 1
        jbe cmm_LBB111_26
        jmp cmm_LBB111_650
cmm_LBB111_36:
        cmp r14d, 255
        je cmm_LBB111_42
        cmp r12d, 6
        setae bl
        mov qword[rbp - 88], r15
        jb cmm_LBB111_45
        cmp r14b, 71
        jne cmm_LBB111_45
        mov bl, 1
        cmp byte[r13 + 1], 73
        jne cmm_LBB111_71
        cmp byte[r13 + 2], 70
        jne cmm_LBB111_71
        push 1
        pop rdx
        mov rdi, r13
        mov esi, r12d
        jmp cmm_LBB111_44
cmm_LBB111_42:
        cmp byte[r13 + 1], -40
        jne cmm_LBB111_51
        mov rdi, r13
        mov esi, r12d
        xor edx, edx
cmm_LBB111_44:
        add rsp, 776
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL10img_pluginPKhjb
cmm_LBB111_45:
        cmp r14d, 80
        je cmm_LBB111_52
        cmp r14d, 66
        jne cmm_LBB111_70
        cmp byte[r13 + 1], 77
        jne cmm_LBB111_70
        cmp r12d, 54
        jb cmm_LBB111_650
        mov edx, dword[r13 + 10]
        cmp edx, 54
        jb cmm_LBB111_650
        add r13, 14
        add r12d, -14
        add edx, -14
        mov rdi, r13
        mov esi, r12d
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 776
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7img_dibPKhjjjj
cmm_LBB111_51:
        mov qword[rbp - 88], r15
        cmp r12d, 6
        setae bl
        jmp cmm_LBB111_70
cmm_LBB111_52:
        mov r15b, byte[r13 + 1]
        lea eax, [r15 - 53]
        cmp al, 1
        ja cmm_LBB111_70
        lea rax, [r13 + 2]
        mov qword[rbp - 720], rax
        cmp r12d, 2
        je cmm_LBB111_650
        movzx eax, byte[rax]
        xor r8d, r8d
        cmp rax, 32
        ja cmm_LBB111_651
        mov rcx, 4294983168
        bt rcx, rax
        jae cmm_LBB111_651
        add r13, qword[rbp - 88]
        lea r12, [rbp - 720]
        mov rdi, r12
        mov rsi, r13
        call _ZL10img_numberRPKhS0_
        mov r14d, eax
        mov rdi, r12
        mov rsi, r13
        call _ZL10img_numberRPKhS0_
        mov ebx, eax
        mov rdi, r12
        mov rsi, r13
        call _ZL10img_numberRPKhS0_
        xor r8d, r8d
        test r14d, r14d
        je cmm_LBB111_651
        test ebx, ebx
        je cmm_LBB111_651
        mov r12d, eax
        lea eax, [r12 - 1]
        cmp eax, 254
        ja cmm_LBB111_651
        mov edi, r14d
        xor eax, eax
        cmp r15b, 53
        setne al
        mov ecx, r14d
        mov edx, ebx
        imul rdx, rcx
        mov esi, ebx
        lea rbx, [2*rax + 1]
        imul rdx, rbx
        mov r14, qword[rbp - 720]
        sub r13, r14
        cmp rdx, r13
        ja cmm_LBB111_650
        push 2
        pop rdx
        mov dword[rbp - 88], edi
        mov dword[rbp - 56], esi
        call _ZL10img_createjjj
        xor ecx, ecx
        test rax, rax
        je cmm_LBB111_650
        mov r8, rax
        xor eax, eax
        cmp r15b, 53
        setne al
        mov qword[rbp - 104], rax
        mov eax, dword[rbp - 88]
        mov qword[rbp - 64], r8
cmm_LBB111_62:
        cmp ecx, dword[rbp - 56]
        je cmm_LBB111_651
        mov r13, rcx
        xor r15d, r15d
cmm_LBB111_64:
        cmp eax, r15d
        je cmm_LBB111_69
        movzx eax, byte[r14]
        cmp r12d, eax
        jb cmm_LBB111_255
        mov rcx, qword[rbp - 104]
        movzx edi, byte[r14 + rcx]
        cmp r12d, edi
        jb cmm_LBB111_255
        movzx esi, byte[r14 + rbx - 1]
        cmp r12d, esi
        jb cmm_LBB111_255
        add r14, rbx
        imul eax, eax, 255
        xor edx, edx
        div r12d
        mov ecx, eax
        shl ecx, 16
        imul eax, edi, 255
        xor edx, edx
        div r12d
        shl eax, 8
        or ecx, eax
        imul eax, esi, 255
        xor edx, edx
        div r12d
        or ecx, eax
        mov rdi, qword[rbp - 64]
        mov esi, r15d
        mov edx, r13d
        call _ZL9img_storeP12libimg_imagejjj
        mov eax, dword[rbp - 88]
        inc r15d
        jmp cmm_LBB111_64
cmm_LBB111_69:
        mov rcx, r13
        inc ecx
        mov r8, qword[rbp - 64]
        jmp cmm_LBB111_62
cmm_LBB111_70:
        cmp r12d, 4
        jb cmm_LBB111_73
cmm_LBB111_71:
        mov rdi, r13
        call _ZL6img_bePKh
        cmp eax, -1991225785
        jne cmm_LBB111_73
        mov rdi, r13
        mov esi, r12d
        add rsp, 776
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL12img_read_pngPKhj
cmm_LBB111_73:
        test bl, bl
        je cmm_LBB111_110
        cmp word[r13], 0
        jne cmm_LBB111_110
        movzx eax, word[r13 + 2]
        dec eax
        cmp eax, 1
        ja cmm_LBB111_110
        movzx ecx, word[r13 + 4]
        lea eax, [r12 - 6]
        shr eax, 4
        cmp eax, ecx
        jb cmm_LBB111_110
        shl ecx, 4
        lea edx, [rcx + 6]
        xor ebx, ebx
        mov esi, 256
        xor r8d, r8d
        xor edi, edi
        mov qword[rbp - 104], r13
        mov qword[rbp - 56], r12
        mov qword[rbp - 72], rcx
        mov dword[rbp - 80], edx
cmm_LBB111_78:
        cmp rcx, rbx
        je cmm_LBB111_109
        movzx r14d, byte[r13 + rbx + 6]
        test r14d, r14d
        cmove r14d, esi
        movzx r15d, byte[r13 + rbx + 7]
        test r15d, r15d
        cmove r15d, esi
        cmp byte[r13 + rbx + 9], 0
        je cmm_LBB111_81
        mov r14, r8
        mov r13d, edi
        jmp cmm_LBB111_99
cmm_LBB111_81:
        mov r12d, dword[r13 + rbx + 18]
        cmp r12d, edx
        jb cmm_LBB111_90
        cmp dword[rbp - 56], r12d
        jb cmm_LBB111_90
        mov r9d, dword[r13 + rbx + 14]
        cmp r9d, 24
        jb cmm_LBB111_90
        mov rax, qword[rbp - 56]
        sub eax, r12d
        cmp r9d, eax
        ja cmm_LBB111_90
        mov dword[rbp - 96], r9d
        mov dword[rbp - 48], edi
        mov qword[rbp - 64], r8
        add r12, r13
        mov rdi, r12
        call _ZL6img_bePKh
        cmp eax, -1991225785
        jne cmm_LBB111_91
        lea rdi, [r12 + 16]
        call _ZL6img_bePKh
        cmp eax, r14d
        jne cmm_LBB111_95
        lea rdi, [r12 + 20]
        call _ZL6img_bePKh
        cmp eax, r15d
        jne cmm_LBB111_95
        imul r15d, r14d
        shl r15d, 6
        mov r13d, r15d
        or r13d, 32
        mov eax, dword[rbp - 48]
        cmp r13d, eax
        jbe cmm_LBB111_96
        mov rdi, r12
        mov esi, dword[rbp - 96]
        call _ZL12img_read_pngPKhj
        jmp cmm_LBB111_93
cmm_LBB111_90:
        mov r14, r8
        mov r13d, edi
        mov r12, qword[rbp - 56]
        jmp cmm_LBB111_99
cmm_LBB111_91:
        mov eax, r15d
        imul eax, r14d
        shl eax, 6
        movzx r13d, word[r12 + 14]
        add r13d, eax
        mov eax, dword[rbp - 48]
        cmp r13d, eax
        jbe cmm_LBB111_96
        mov rdi, r12
        mov esi, dword[rbp - 96]
        xor edx, edx
        mov ecx, r14d
        mov r8d, r15d
        call _ZL7img_dibPKhjjjj
cmm_LBB111_93:
        mov r14, rax
        test rax, rax
        mov rdi, qword[rbp - 64]
        mov r12, qword[rbp - 56]
        je cmm_LBB111_100
        call _ZL11img_destroym
        jmp cmm_LBB111_98
cmm_LBB111_95:
        mov r14, qword[rbp - 64]
        mov r13d, dword[rbp - 48]
        jmp cmm_LBB111_97
cmm_LBB111_96:
        mov r14, qword[rbp - 64]
        mov r13d, eax
cmm_LBB111_97:
        mov r12, qword[rbp - 56]
cmm_LBB111_98:
        mov rcx, qword[rbp - 72]
        mov edx, dword[rbp - 80]
        mov esi, 256
cmm_LBB111_99:
        add rbx, 16
        mov r8, r14
        mov edi, r13d
        mov r13, qword[rbp - 104]
        jmp cmm_LBB111_78
cmm_LBB111_100:
        mov r14, rdi
        mov r13d, dword[rbp - 48]
        jmp cmm_LBB111_98
cmm_LBB111_101:
        cmp byte[r13 + 1], 77
        jne cmm_LBB111_650
        mov dword[rbp - 704], 1
        movzx eax, word[r13 + 2]
        rol ax, 8
        mov r14b, 1
        push 1
        pop rbx
cmm_LBB111_103:
        cmp ax, 42
        jne cmm_LBB111_650
        lea rdi, [r13 + 4]
        mov esi, ebx
        call _ZN8kiv_tiffL10tiff_dwordEPKhi
        xor r8d, r8d
        cmp eax, r12d
        ja cmm_LBB111_651
        mov qword[rbp - 80], r14
        mov qword[rbp - 48], rbx
        mov qword[rbp - 56], r12
        mov qword[rbp - 104], r13
        mov eax, eax
        mov qword[rbp - 88], r15
        mov rcx, r15
        sub rcx, rax
        cmp rcx, 2
        jb cmm_LBB111_651
        cmp eax, 8
        jb cmm_LBB111_650
        mov r8, qword[rbp - 80]
        test r8b, r8b
        je cmm_LBB111_203
        mov rsi, qword[rbp - 104]
        movzx edx, word[rsi + rax]
        rol dx, 8
        jmp cmm_LBB111_204
cmm_LBB111_109:
        test r8, r8
        jne cmm_LBB111_651
cmm_LBB111_110:
        cmp r12d, 18
        jb cmm_LBB111_114
        cmp byte[r13 + 1], 0
        jne cmm_LBB111_114
        movzx r14d, byte[r13 + 17]
        cmp r14d, 63
        ja cmm_LBB111_114
        movzx eax, byte[r13]
        lea ecx, [r12 - 18]
        cmp ecx, eax
        jae cmm_LBB111_154
cmm_LBB111_114:
        movzx eax, word[r13]
        test ax, ax
        mov r15, qword[rbp - 88]
        jne cmm_LBB111_121
        lea rax, [rbp - 192]
        mov qword[rax], r13
        lea rcx, [rbp - 248]
        mov dword[rcx], r12d
        lea rdx, [rbp - 320]
        mov dword[rdx], 2
        lea r14, [rbp - 720]
        mov qword[r14], rdx
        mov qword[r14 + 8], rcx
        mov qword[r14 + 16], rax
        mov rdi, r14
        call _ZZL8img_wbmpPKhjENK3$_0clEv
        mov ebx, eax
        mov rdi, r14
        call _ZZL8img_wbmpPKhjENK3$_0clEv
        mov ecx, -65536
        lea edx, [rbx + rcx]
        cmp edx, -65535
        jb cmm_LBB111_120
        add ecx, eax
        cmp ecx, -65535
        jb cmm_LBB111_120
        lea ecx, [rbx + 7]
        shr ecx, 3
        imul ecx, eax
        mov edx, dword[rbp - 248]
        sub edx, dword[rbp - 320]
        cmp ecx, edx
        jne cmm_LBB111_120
        push 6
        pop rdx
        mov edi, ebx
        mov esi, eax
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB111_120
        mov rbx, rax
        mov rdi, qword[rax + 40]
        mov esi, dword[rbp - 320]
        mov edx, dword[rbp - 248]
        sub edx, esi
        add rsi, qword[rbp - 192]
        call _ZL6memmovmmj
        mov r8, rbx
        jmp cmm_LBB111_651
cmm_LBB111_120:
        mov al, byte[r13]
cmm_LBB111_121:
        cmp al, 47
        ja cmm_LBB111_294
        movzx eax, al
        mov rcx, 140776143076864
        bt rcx, rax
        jae cmm_LBB111_294
        mov qword[rbp - 56], r12
        lea rcx, [rbp - 720]
        mov qword[rcx], r13
        mov qword[rbp - 104], r13
        lea rax, [r15 + r13]
        mov qword[rcx + 8], rax
        xor eax, eax
        mov qword[rbp - 80], rax
        xor eax, eax
        mov qword[rbp - 72], rax
        xor ecx, ecx
        xor eax, eax
        mov qword[rbp - 48], rax
cmm_LBB111_124:
        mov dword[rbp - 64], ecx
cmm_LBB111_125:
        lea r15, [rbp - 720]
        mov rdi, r15
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r14d, edx
        mov rdi, rax
        mov esi, edx
        lea rdx, [cmm_L_str_72]
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB111_140
        mov rdi, r15
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rdi, rax
        mov esi, edx
        lea rdx, [cmm_L_str_73]
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB111_293
        mov rdi, r15
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov r13, rax
        mov ebx, edx
        mov rdi, r15
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov r15, rax
        mov r14d, edx
        mov r12d, dword[rbp - 64]
        test r12d, r12d
        jne cmm_LBB111_136
        mov dword[rbp - 64], 0
        cmp ebx, 7
        jb cmm_LBB111_125
        mov r12d, ebx
        lea rdi, [r12 + r13]
        add rdi, -6
        push 6
        pop rsi
        lea rdx, [cmm_L_str_74]
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        jne cmm_LBB111_133
        cmp ebx, 7
        je cmm_LBB111_125
        mov rdi, r13
        add rdi, r12
        add rdi, -7
        push 7
        pop rsi
        lea rdx, [cmm_L_str_75]
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB111_125
        push -7
        jmp cmm_LBB111_134
cmm_LBB111_133:
        push -6
cmm_LBB111_134:
        pop r12
        xor ecx, ecx
        mov rax, r13
        mov qword[rbp - 48], r13
        add r12d, ebx
        je cmm_LBB111_124
cmm_LBB111_136:
        mov rdi, r13
        mov esi, ebx
        mov rdx, qword[rbp - 48]
        mov qword[rbp - 48], rdx
        mov ecx, r12d
        lea r8, [cmm_L_str_74]
        call _ZN7kiv_xbmL5fieldENS_9xbm_tokenES0_PKc
        test eax, eax
        jne cmm_LBB111_139
        mov rdi, r13
        mov esi, ebx
        mov rdx, qword[rbp - 48]
        mov ecx, r12d
        lea r8, [cmm_L_str_75]
        call _ZN7kiv_xbmL5fieldENS_9xbm_tokenES0_PKc
        mov ecx, r12d
        test eax, eax
        je cmm_LBB111_124
        mov rdi, r15
        mov esi, r14d
        mov edx, 8192
        call _ZN7kiv_xbmL6numberENS_9xbm_tokenEj
        mov ecx, r12d
        mov qword[rbp - 80], rax
        jmp cmm_LBB111_124
cmm_LBB111_139:
        mov rdi, r15
        mov esi, r14d
        mov edx, 8192
        call _ZN7kiv_xbmL6numberENS_9xbm_tokenEj
        mov qword[rbp - 72], rax
        mov ecx, r12d
        jmp cmm_LBB111_124
cmm_LBB111_140:
        mov eax, -8193
        mov rcx, qword[rbp - 72]
        add ecx, eax
        cmp ecx, -8192
        jb cmm_LBB111_293
        add eax, dword[rbp - 80]
        cmp eax, -8192
        jb cmm_LBB111_293
        lea rdx, [cmm_L_str_76]
        mov rdi, rbx
        mov esi, r14d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB111_293
        lea rdi, [rbp - 720]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r14d, edx
        lea rdx, [cmm_L_str_77]
        mov rdi, rax
        mov esi, r14d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB111_145
        lea rdi, [rbp - 720]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r14d, edx
cmm_LBB111_145:
        lea rdx, [cmm_L_str_78]
        mov rdi, rbx
        mov esi, r14d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB111_147
        lea rdi, [rbp - 720]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r14d, edx
cmm_LBB111_147:
        lea rdx, [cmm_L_str_79]
        mov rdi, rbx
        mov esi, r14d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        xor r15d, r15d
        test eax, eax
        setne r12b
        jne cmm_LBB111_149
        lea rdx, [cmm_L_str_80]
        mov rdi, rbx
        mov esi, r14d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB111_293
cmm_LBB111_149:
        lea rdi, [rbp - 720]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        lea r8, [cmm_L_str_81]
        mov rdi, rax
        mov esi, edx
        mov rdx, qword[rbp - 48]
        mov ecx, dword[rbp - 64]
        call _ZN7kiv_xbmL5fieldENS_9xbm_tokenES0_PKc
        test eax, eax
        je cmm_LBB111_293
        lea rdi, [rbp - 720]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        lea rcx, [cmm_L_str_82]
        mov rdi, rax
        mov esi, edx
        mov rdx, rcx
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB111_293
        lea rdi, [rbp - 720]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        test edx, edx
        je cmm_LBB111_185
        mov r14d, edx
        movzx edi, byte[rbx]
        call _ZN7kiv_xbmL7is_nameEj
        test eax, eax
        je cmm_LBB111_186
        lea rdi, [rbp - 720]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r14d, edx
        jmp cmm_LBB111_186
cmm_LBB111_154:
        mov bl, byte[r13 + 2]
        movzx ecx, word[r13 + 12]
        mov dword[rbp - 48], ecx
        movzx ecx, word[r13 + 14]
        mov dword[rbp - 72], ecx
        movzx ecx, byte[r13 + 16]
        mov edx, ebx
        and dl, -9
        mov byte[rbp - 80], dl
        cmp dl, 3
        mov dword[rbp - 136], ecx
        jne cmm_LBB111_157
        cmp ecx, 8
        je cmm_LBB111_160
        cmp dword[rbp - 136], 16
        je cmm_LBB111_160
        jmp cmm_LBB111_114
cmm_LBB111_157:
        movzx ecx, bl
        or ecx, 8
        cmp ecx, 10
        jne cmm_LBB111_114
        cmp dword[rbp - 136], 32
        ja cmm_LBB111_114
        mov ecx, dword[rbp - 136]
        mov rdx, 4311810048
        bt rdx, rcx
        jae cmm_LBB111_114
cmm_LBB111_160:
        mov ecx, r14d
        and ecx, 15
        mov dword[rbp - 120], ecx
        je cmm_LBB111_162
        mov r8b, byte[rbp - 80]
        cmp r8b, 3
        sete cl
        mov edi, dword[rbp - 136]
        cmp edi, 16
        sete dl
        cmp edi, 32
        sete sil
        and dl, cl
        or dl, sil
        movzx ecx, dl
        shl ecx, 3
        cmp edi, 16
        mov edx, ecx
        push 1
        pop rsi
        cmove edx, esi
        cmp r8b, 3
        cmove edx, ecx
        cmp dword[rbp - 120], edx
        jne cmm_LBB111_114
cmm_LBB111_162:
        mov ecx, dword[rbp - 72]
        imul ecx, dword[rbp - 48]
        mov qword[rbp - 128], rcx
        add ecx, -16777216
        cmp ecx, -16777215
        jb cmm_LBB111_114
        mov ecx, dword[rbp - 136]
        shr ecx, 3
        mov dword[rbp - 96], ecx
        mov rcx, qword[rbp - 88]
        add rcx, r13
        mov qword[rbp - 152], rcx
        lea r15, [rax + r13]
        add r15, 18
        cmp bl, 9
        ja cmm_LBB111_165
        mov rax, qword[rbp - 128]
        imul eax, dword[rbp - 96]
        mov rcx, qword[rbp - 152]
        sub rcx, r15
        cmp rcx, rax
        jb cmm_LBB111_114
cmm_LBB111_165:
        push 3
        pop rdx
        mov edi, dword[rbp - 48]
        mov esi, dword[rbp - 72]
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB111_114
        mov r8, rax
        mov byte[rbp - 208], bl
        mov qword[rbp - 104], r13
        xor r13d, r13d
        mov qword[rbp - 64], rax
        mov qword[rbp - 56], r12
cmm_LBB111_167:
        mov rax, qword[rbp - 128]
        sub eax, r13d
        jbe cmm_LBB111_272
        cmp r15, qword[rbp - 152]
        jae cmm_LBB111_272
        xor ecx, ecx
        cmp byte[rbp - 208], 10
        jb cmm_LBB111_171
        movzx ecx, byte[r15]
        inc r15
cmm_LBB111_171:
        mov ebx, ecx
        and ebx, 127
        inc ebx
        cmp byte[rbp - 208], 10
        cmovb ebx, dword[rbp - 128]
        cmp ebx, eax
        ja cmm_LBB111_272
        cmp ecx, 128
        push 1
        pop rax
        mov edx, eax
        cmovb edx, ebx
        imul edx, dword[rbp - 96]
        mov rax, qword[rbp - 152]
        sub rax, r15
        mov qword[rbp - 200], rdx
        cmp rax, rdx
        jb cmm_LBB111_272
        xor r12d, r12d
        mov dword[rbp - 112], ecx
cmm_LBB111_174:
        sub ebx, 1
        jb cmm_LBB111_184
        cmp ecx, 128
        mov ecx, 0
        cmovb ecx, r12d
        cmp byte[rbp - 80], 3
        jne cmm_LBB111_178
        movzx eax, byte[r15 + rcx]
        imul edi, eax, 65793
        cmp dword[rbp - 120], 0
        je cmm_LBB111_182
        movzx ecx, byte[r15 + rcx + 1]
        jmp cmm_LBB111_183
cmm_LBB111_178:
        movzx eax, word[r15 + rcx]
        cmp dword[rbp - 136], 16
        jne cmm_LBB111_180
        mov ecx, eax
        shl ecx, 9
        and ecx, 16252928
        mov edx, eax
        shl edx, 4
        and edx, 458752
        mov esi, eax
        shl esi, 6
        and esi, 63488
        mov edi, eax
        and edi, 896
        mov r8d, eax
        and r8d, 31
        mov r9d, r8d
        shr r9d, 2
        lea r8d, [r9 + 8*r8]
        lea edi, [r8 + 2*rdi]
        or edi, esi
        or edi, edx
        or edi, ecx
        test ax, ax
        mov ecx, 255
        mov eax, 0
        cmovns ecx, eax
        cmp dword[rbp - 120], 0
        mov eax, 255
        cmove ecx, eax
        jmp cmm_LBB111_183
cmm_LBB111_180:
        movzx edi, byte[r15 + rcx + 2]
        shl edi, 16
        or edi, eax
        cmp dword[rbp - 120], 0
        je cmm_LBB111_182
        movzx ecx, byte[r15 + rcx + 3]
        jmp cmm_LBB111_183
cmm_LBB111_182:
        mov ecx, 255
cmm_LBB111_183:
        mov eax, r13d
        xor edx, edx
        mov r8d, dword[rbp - 48]
        div r8d
        mov esi, edx
        not esi
        add esi, r8d
        test r14b, 16
        cmove esi, edx
        mov edx, eax
        not edx
        add edx, dword[rbp - 72]
        cmp r14b, 32
        cmovae edx, eax
        shl ecx, 24
        or ecx, edi
        mov rdi, qword[rbp - 64]
        call _ZL9img_storeP12libimg_imagejjj
        inc r13d
        add r12d, dword[rbp - 96]
        mov ecx, dword[rbp - 112]
        jmp cmm_LBB111_174
cmm_LBB111_184:
        add r15, qword[rbp - 200]
        mov r8, qword[rbp - 64]
        mov r12, qword[rbp - 56]
        jmp cmm_LBB111_167
cmm_LBB111_185:
        xor r14d, r14d
cmm_LBB111_186:
        lea rdx, [cmm_L_str_83]
        mov rdi, rbx
        mov esi, r14d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB111_293
        lea rdi, [rbp - 720]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        lea rcx, [cmm_L_str_84]
        mov rdi, rax
        mov esi, edx
        mov rdx, rcx
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB111_293
        lea rdi, [rbp - 720]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        lea rcx, [cmm_L_str_85]
        mov rdi, rax
        mov esi, edx
        mov rdx, rcx
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB111_293
        mov rax, qword[rbp - 720]
        mov rcx, qword[rbp - 712]
        mov qword[rbp - 184], rcx
        mov qword[rbp - 192], rax
        push 3
        pop rdx
        mov rbx, qword[rbp - 72]
        mov edi, ebx
        mov r13, qword[rbp - 80]
        mov esi, r13d
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB111_293
        mov r15b, r12b
        lea r14d, [8*r15 + 8]
        mov rsi, qword[rax + 40]
        mov rdx, qword[rbp - 192]
        mov rcx, qword[rbp - 184]
        lea rdi, [rbp - 720]
        mov qword[rdi + 8], rcx
        mov qword[rdi], rdx
        mov ecx, r14d
        push -1
        pop rdx
        shl edx, cl
        not edx
        mov dword[rbp - 48], edx
        mov ebx, ebx
        mov ecx, r13d
        lea rdx, [4*rbx]
        mov qword[rbp - 128], rdx
        xor edx, edx
        mov r15d, 16777215
        mov qword[rbp - 152], rsi
        mov r13, rsi
        mov qword[rbp - 64], rax
        mov qword[rbp - 112], rcx
cmm_LBB111_191:
        cmp rdx, rcx
        je cmm_LBB111_286
        inc rdx
        mov qword[rbp - 120], rdx
        xor r12d, r12d
cmm_LBB111_193:
        cmp r12d, dword[rbp - 72]
        jae cmm_LBB111_202
        lea rdi, [rbp - 720]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rdi, rax
        mov esi, edx
        mov edx, dword[rbp - 48]
        call _ZN7kiv_xbmL6numberENS_9xbm_tokenEj
        cmp eax, dword[rbp - 48]
        ja cmm_LBB111_292
        mov r12d, r12d
        xor ecx, ecx
cmm_LBB111_196:
        cmp ecx, r14d
        jae cmm_LBB111_199
        cmp r12, rbx
        jae cmm_LBB111_199
        bt eax, ecx
        mov edx, 0
        cmovae edx, r15d
        mov dword[r13 + 4*r12], edx
        inc ecx
        inc r12
        jmp cmm_LBB111_196
cmm_LBB111_199:
        lea rdi, [rbp - 720]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rsi, rax
        mov r8d, edx
        mov rax, qword[rbp - 120]
        cmp rax, qword[rbp - 112]
        jb cmm_LBB111_201
        cmp r12, rbx
        jae cmm_LBB111_193
cmm_LBB111_201:
        mov qword[rbp - 96], rsi
        mov rdi, qword[rbp - 96]
        mov esi, r8d
        lea rdx, [cmm_L_str_86]
        mov dword[rbp - 136], r8d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        mov r8d, dword[rbp - 136]
        mov rsi, qword[rbp - 96]
        test eax, eax
        jne cmm_LBB111_193
        jmp cmm_LBB111_292
cmm_LBB111_202:
        add r13, qword[rbp - 128]
        mov rcx, qword[rbp - 112]
        mov rdx, qword[rbp - 120]
        jmp cmm_LBB111_191
cmm_LBB111_203:
        mov rsi, qword[rbp - 104]
        movzx edx, word[rsi + rax]
cmm_LBB111_204:
        movzx r15d, dx
        imul rdx, r15, 12
        add rdx, 6
        cmp rcx, rdx
        jb cmm_LBB111_650
        lea rdi, [rax + rsi]
        add rdi, 10
cmm_LBB111_206:
        sub r15d, 1
        jb cmm_LBB111_256
        test r8b, r8b
        je cmm_LBB111_209
        movzx eax, word[rdi - 8]
        rol ax, 8
        jmp cmm_LBB111_210
cmm_LBB111_209:
        movzx eax, word[rdi - 8]
cmm_LBB111_210:
        cmp ax, 256
        je cmm_LBB111_233
        movzx eax, ax
        cmp eax, 339
        je cmm_LBB111_227
        cmp eax, 258
        je cmm_LBB111_239
        cmp eax, 259
        je cmm_LBB111_230
        cmp eax, 262
        je cmm_LBB111_228
        cmp eax, 266
        je cmm_LBB111_229
        cmp eax, 273
        je cmm_LBB111_241
        cmp eax, 274
        je cmm_LBB111_240
        cmp eax, 277
        je cmm_LBB111_232
        cmp eax, 278
        je cmm_LBB111_238
        cmp eax, 279
        je cmm_LBB111_236
        cmp eax, 284
        je cmm_LBB111_237
        cmp eax, 317
        je cmm_LBB111_235
        cmp eax, 320
        je cmm_LBB111_231
        cmp eax, 338
        je cmm_LBB111_234
        cmp eax, 257
        jne cmm_LBB111_254
        push 1
        jmp cmm_LBB111_242
cmm_LBB111_227:
        push 15
        jmp cmm_LBB111_242
cmm_LBB111_228:
        push 4
        jmp cmm_LBB111_242
cmm_LBB111_229:
        push 5
        jmp cmm_LBB111_242
cmm_LBB111_230:
        push 3
        jmp cmm_LBB111_242
cmm_LBB111_231:
        push 13
        jmp cmm_LBB111_242
cmm_LBB111_232:
        push 8
        jmp cmm_LBB111_242
cmm_LBB111_233:
        xor ebx, ebx
        jmp cmm_LBB111_243
cmm_LBB111_234:
        push 14
        jmp cmm_LBB111_242
cmm_LBB111_235:
        push 12
        jmp cmm_LBB111_242
cmm_LBB111_236:
        push 10
        jmp cmm_LBB111_242
cmm_LBB111_237:
        push 11
        jmp cmm_LBB111_242
cmm_LBB111_238:
        push 9
        jmp cmm_LBB111_242
cmm_LBB111_239:
        push 2
        jmp cmm_LBB111_242
cmm_LBB111_240:
        push 7
        jmp cmm_LBB111_242
cmm_LBB111_241:
        push 6
cmm_LBB111_242:
        pop rbx
cmm_LBB111_243:
        test r8b, r8b
        je cmm_LBB111_245
        movzx r13d, word[rdi - 6]
        rol r13w, 8
        jmp cmm_LBB111_246
cmm_LBB111_245:
        movzx r13d, word[rdi - 6]
cmm_LBB111_246:
        mov qword[rbp - 64], rdi
        add rdi, -4
        mov rsi, qword[rbp - 48]
        call _ZN8kiv_tiffL10tiff_dwordEPKhi
        mov r14d, eax
        lea eax, [r13 - 5]
        cmp ax, -2
        jb cmm_LBB111_650
        test r14d, r14d
        je cmm_LBB111_650
        mov qword[rbp - 72], r15
        shl ebx, 4
        cmp qword[rbp + rbx - 696], 0
        mov r8d, 0
        jne cmm_LBB111_651
        xor r12d, r12d
        cmp r13w, 3
        sete al
        setne r13b
        mov r15d, r14d
        mov cl, 2
        sub cl, al
        shl r15, cl
        mov rdi, qword[rbp - 64]
        mov rax, rdi
        cmp r15, 5
        jb cmm_LBB111_253
        mov rsi, qword[rbp - 48]
        call _ZN8kiv_tiffL10tiff_dwordEPKhi
        cmp eax, dword[rbp - 56]
        ja cmm_LBB111_650
        mov eax, eax
        mov rcx, qword[rbp - 88]
        sub rcx, rax
        mov r8d, 0
        cmp rcx, r15
        jb cmm_LBB111_651
        add rax, qword[rbp - 104]
        mov rdi, qword[rbp - 64]
cmm_LBB111_253:
        lea rcx, [rbx + rbp]
        add rcx, -696
        mov r12b, r13b
        lea edx, [r12 + r12 + 2]
        mov qword[rcx], rax
        mov dword[rcx + 8], r14d
        mov dword[rcx + 12], edx
        mov r8, qword[rbp - 80]
        mov r15, qword[rbp - 72]
cmm_LBB111_254:
        add rdi, 12
        jmp cmm_LBB111_206
cmm_LBB111_255:
        mov rdi, qword[rbp - 64]
        call _ZL11img_destroym
        jmp cmm_LBB111_650
cmm_LBB111_256:
        lea r15, [rbp - 720]
        mov rdi, r15
        xor esi, esi
        xor edx, edx
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov r12d, eax
        mov dword[r15 + 280], eax
        push 1
        pop r14
        mov rdi, r15
        mov esi, r14d
        xor edx, edx
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov r13d, eax
        mov dword[r15 + 284], eax
        push 8
        pop rsi
        mov rdi, r15
        mov edx, r14d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov ebx, eax
        mov dword[r15 + 308], eax
        push 4
        pop rsi
        push -1
        pop rdx
        mov rdi, r15
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov dword[rbp - 88], eax
        mov dword[r15 + 296], eax
        push 3
        pop rsi
        mov rdi, r15
        mov edx, r14d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov dword[rbp - 72], eax
        mov dword[r15 + 292], eax
        push 11
        pop rsi
        mov rdi, r15
        mov edx, r14d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov qword[rbp - 104], rax
        mov dword[r15 + 316], eax
        push 5
        pop rsi
        mov rdi, r15
        mov edx, r14d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov dword[rbp - 48], eax
        mov dword[r15 + 300], eax
        push 12
        pop rsi
        mov rdi, r15
        mov edx, r14d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov qword[rbp - 80], rax
        mov dword[r15 + 320], eax
        push 7
        pop rsi
        mov rdi, r15
        mov edx, r14d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov qword[rbp - 56], rax
        mov dword[r15 + 304], eax
        push 9
        pop rsi
        mov rdi, r15
        mov qword[rbp - 64], r13
        mov edx, r13d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov r13d, eax
        mov dword[r15 + 312], eax
        push 14
        pop rsi
        mov rdi, r15
        xor edx, edx
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov dword[r15 + 324], eax
        test r12d, r12d
        je cmm_LBB111_650
        mov ecx, r12d
        xor r8d, r8d
        cmp r12d, 65535
        ja cmm_LBB111_651
        mov r12d, eax
        mov rdx, qword[rbp - 64]
        lea eax, [rdx - 65536]
        cmp eax, -65535
        jb cmm_LBB111_651
        mov qword[rbp - 96], rbx
        mov eax, edx
        mov dword[rbp - 120], ecx
        imul eax, ecx
        cmp eax, 16777215
        ja cmm_LBB111_651
        mov dword[rbp - 112], r13d
        test r13d, r13d
        je cmm_LBB111_651
        xor r8d, r8d
        cmp dword[rbp - 88], 3
        ja cmm_LBB111_651
        cmp dword[rbp - 544], 1
        ja cmm_LBB111_651
        mov rax, qword[rbp - 104]
        add eax, -3
        xor r8d, r8d
        cmp eax, -2
        jb cmm_LBB111_651
        mov rax, qword[rbp - 56]
        add eax, -9
        cmp eax, -8
        jb cmm_LBB111_650
        mov rax, qword[rbp - 96]
        add eax, -5
        cmp eax, -4
        jb cmm_LBB111_650
        cmp r12d, 2
        mov r8d, 0
        ja cmm_LBB111_651
        cmp dword[rbp - 48], 1
        jne cmm_LBB111_317
        mov rax, qword[rbp - 80]
        dec eax
        cmp eax, 1
        ja cmm_LBB111_650
        cmp dword[rbp - 72], 5
        ja cmm_LBB111_271
        push 38
        pop rax
        mov ecx, dword[rbp - 72]
        bt eax, ecx
        jb cmm_LBB111_320
cmm_LBB111_271:
        cmp dword[rbp - 72], 32773
        je cmm_LBB111_320
        jmp cmm_LBB111_650
cmm_LBB111_272:
        cmp dword[rbp - 128], r13d
        je cmm_LBB111_651
        mov rdi, r8
        call _ZL11img_destroym
        mov r13, qword[rbp - 104]
        jmp cmm_LBB111_114
cmm_LBB111_274:
        cmp byte[rbx], 118
        jne cmm_LBB111_650
        cmp byte[r13 + 10], 48
        jne cmm_LBB111_650
        cmp byte[r13 + 11], 48
        jne cmm_LBB111_650
        movzx eax, byte[r13 + 12]
        mov rcx, rax
        add eax, -49
        cmp al, 2
        ja cmm_LBB111_650
        add ecx, -48
        jmp cmm_LBB111_20
cmm_LBB111_279:
        mov ecx, dword[rbp - 112]
        mov dword[rbp - 664], ecx
        mov rax, qword[rbp - 120]
        mov qword[rbp - 704], rax
        mov eax, dword[rbp - 96]
        mov dword[rbp - 672], eax
        test ecx, ecx
        sete al
        test byte[rbp - 80], al
        jne cmm_LBB111_650
        mov rbx, qword[rbp - 192]
        mov r15, qword[rbp - 184]
        mov qword[rbp - 712], rbx
        sub r15, rbx
        xor r14d, r14d
        mov qword[rbp - 96], rbx
cmm_LBB111_281:
        cmp r15, 4
        jb cmm_LBB111_650
        test rbx, rbx
        je cmm_LBB111_650
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test eax, eax
        je cmm_LBB111_326
        cmp eax, dword[rbp - 56]
        jae cmm_LBB111_650
        add rbx, 4
        add r15, -4
        lea rax, [r14 + 1]
        cmp r14d, 254
        mov r14, rax
        jbe cmm_LBB111_281
        jmp cmm_LBB111_650
cmm_LBB111_286:
        lea rdx, [cmm_L_str_86]
        mov rbx, rsi
        mov rdi, rsi
        mov r14d, r8d
        mov esi, r8d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB111_288
        lea rdi, [rbp - 720]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r14d, edx
cmm_LBB111_288:
        lea rdx, [cmm_L_str_87]
        mov rdi, rbx
        mov esi, r14d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB111_292
        mov rcx, qword[rbp - 72]
        imul ecx, dword[rbp - 80]
        xor eax, eax
        mov rdx, qword[rbp - 152]
cmm_LBB111_290:
        cmp rcx, rax
        je cmm_LBB111_515
        mov byte[rdx + 4*rax + 3], -1
        inc rax
        jmp cmm_LBB111_290
cmm_LBB111_292:
        mov rdi, qword[rbp - 64]
        call _ZL11img_destroym
cmm_LBB111_293:
        mov r13, qword[rbp - 104]
        mov r12, qword[rbp - 56]
        mov r15, qword[rbp - 88]
cmm_LBB111_294:
        cmp r12d, 6929
        je cmm_LBB111_296
        cmp r12d, 6912
        jne cmm_LBB111_650
cmm_LBB111_296:
        push 2
        pop rax
        lea rcx, [r15 + r13]
        lea rbx, [r15 + r13]
        add rbx, -6912
        mov rdx, -768
        push 32
        pop rsi
        mov dword[rbp - 88], esi
        push 1
        pop r15
cmm_LBB111_297:
        xor r14d, r14d
        test rdx, rdx
        je cmm_LBB111_300
        cmp byte[rcx + rdx], 0
        lea rdx, [rdx + 1]
        jns cmm_LBB111_297
        mov r15d, eax
        jmp cmm_LBB111_301
cmm_LBB111_300:
        mov dword[rbp - 88], 0
cmm_LBB111_301:
        lea eax, [r15 - 1]
        mov dword[rbp - 56], eax
        xor eax, eax
        mov qword[rbp - 64], rax
        mov qword[rbp - 104], r15
cmm_LBB111_302:
        cmp r14d, r15d
        je cmm_LBB111_314
        mov edi, 256
        mov esi, 192
        push 3
        pop rdx
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB111_315
        test r14d, r14d
        je cmm_LBB111_306
        mov rcx, qword[rbp - 64]
        mov qword[rcx + 16], rax
        mov qword[rax + 24], rcx
        jmp cmm_LBB111_307
cmm_LBB111_306:
        mov rcx, rax
        mov qword[rbp - 64], rax
cmm_LBB111_307:
        mov ecx, dword[rbp - 56]
        mov dword[rax + 64], ecx
        mov ecx, dword[rbp - 88]
        mov dword[rax + 68], ecx
        mov r15, qword[rax + 40]
        mov r13, r15
        xor r12d, r12d
cmm_LBB111_308:
        cmp r12, 192
        je cmm_LBB111_310
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        mov ecx, r14d
        call cmm_spectrum_row
        inc r12
        add r13, 1024
        jmp cmm_LBB111_308
cmm_LBB111_310:
        xor eax, eax
cmm_LBB111_311:
        cmp rax, 49152
        je cmm_LBB111_313
        mov byte[r15 + 4*rax + 3], -1
        inc rax
        jmp cmm_LBB111_311
cmm_LBB111_313:
        inc r14d
        mov r15, qword[rbp - 104]
        jmp cmm_LBB111_302
cmm_LBB111_314:
        mov r14d, r15d
        mov rbx, qword[rbp - 64]
        jmp cmm_LBB111_316
cmm_LBB111_315:
        mov rbx, qword[rbp - 64]
        mov rdi, rbx
        call _ZL11img_destroym
cmm_LBB111_316:
        xor r8d, r8d
        cmp r14d, r15d
        cmovae r8, rbx
        jmp cmm_LBB111_651
cmm_LBB111_317:
        cmp dword[rbp - 72], 2
        jne cmm_LBB111_650
        cmp dword[rbp - 48], 2
        jne cmm_LBB111_650
        mov rax, qword[rbp - 80]
        dec eax
        cmp eax, 2
        mov r8d, 0
        jae cmm_LBB111_651
cmm_LBB111_320:
        mov ebx, dword[rbp - 656]
        mov eax, r14d
        mov qword[rbp - 48], rax
        test ebx, ebx
        je cmm_LBB111_323
        cmp ebx, dword[rbp - 96]
        jne cmm_LBB111_650
        lea rdi, [rbp - 720]
        push 2
        pop rsi
        xor edx, edx
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        mov qword[rbp - 48], rax
cmm_LBB111_323:
        mov rax, qword[rbp - 48]
        mov dword[r15 + 288], eax
cmm_LBB111_324:
        cmp r14d, ebx
        jae cmm_LBB111_330
        mov rdi, r15
        push 2
        pop rsi
        mov edx, r14d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        inc r14d
        cmp eax, dword[rbp - 48]
        mov r8d, 0
        je cmm_LBB111_324
        jmp cmm_LBB111_651
cmm_LBB111_326:
        mov dword[rbp - 668], r14d
        add r15, -4
        add rbx, 4
cmm_LBB111_327:
        sub r15, 4
        jb cmm_LBB111_650
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test eax, eax
        je cmm_LBB111_335
        add rbx, 4
        cmp eax, dword[rbp - 56]
        jb cmm_LBB111_327
        jmp cmm_LBB111_650
cmm_LBB111_330:
        mov ebx, dword[rbp - 448]
        test ebx, ebx
        je cmm_LBB111_332
        cmp ebx, dword[rbp - 96]
        jne cmm_LBB111_650
cmm_LBB111_332:
        lea r14, [rbp - 720]
        push 15
        pop r15
        xor r13d, r13d
cmm_LBB111_333:
        cmp ebx, r13d
        je cmm_LBB111_340
        mov rdi, r14
        mov esi, r15d
        mov edx, r13d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        inc r13d
        cmp eax, 1
        mov r8d, 0
        je cmm_LBB111_333
        jmp cmm_LBB111_651
cmm_LBB111_335:
        mov edi, 20480
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 264], rax
        test rax, rax
        je cmm_LBB111_650
        push 3
        pop rdx
        mov edi, dword[rbp - 136]
        mov rsi, qword[rbp - 128]
        call _ZL10img_createjjj
        mov rcx, rax
        mov qword[rbp - 64], rax
        test rax, rax
        je cmm_LBB111_512
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + 40]
        mov qword[rbp - 80], rax
        mov ecx, dword[rbp - 136]
        mov eax, dword[rbp - 128]
        mov qword[rbp - 800], rax
        mov qword[rbp - 304], rcx
        imul rax, rcx
        xor ecx, ecx
        mov rdx, qword[rbp - 80]
cmm_LBB111_338:
        cmp rax, rcx
        je cmm_LBB111_347
        and dword[rdx + 4*rcx], 0
        inc rcx
        jmp cmm_LBB111_338
cmm_LBB111_340:
        cmp dword[rbp - 48], 16
        ja cmm_LBB111_650
        mov eax, 65814
        mov rcx, qword[rbp - 48]
        bt eax, ecx
        mov r8d, 0
        jae cmm_LBB111_651
        cmp dword[rbp - 72], 2
        jne cmm_LBB111_516
        cmp dword[rbp - 80], 1
        jne cmm_LBB111_650
        cmp dword[rbp - 96], 1
        jne cmm_LBB111_650
        cmp dword[rbp - 88], 1
        ja cmm_LBB111_650
        cmp dword[rbp - 48], 1
        mov r8d, 0
        je cmm_LBB111_524
        jmp cmm_LBB111_651
cmm_LBB111_347:
        mov rax, qword[rbp - 264]
        add rax, 16384
        mov qword[rbp - 784], rax
        mov eax, 536870880
        mov qword[rbp - 792], rax
        push 1
        pop rax
        mov dword[rbp - 152], eax
        mov qword[rbp - 376], r14
cmm_LBB111_348:
        sub qword[rbp - 376], 1
        jb cmm_LBB111_513
        lea edi, [4*r14 - 4]
        add rdi, qword[rbp - 96]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, 26
        jb cmm_LBB111_511
        cmp eax, dword[rbp - 56]
        jae cmm_LBB111_511
        mov r14d, eax
        add r14, qword[rbp - 104]
        mov rax, qword[rbp - 88]
        mov qword[rbp - 184], rax
        sub rax, r14
        cmp rax, 12
        jb cmm_LBB111_511
        lea rax, [r14 + 12]
        mov qword[rbp - 192], rax
        mov qword[rbp - 248], r14
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov ebx, eax
        lea rdi, [r14 + 4]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 164], eax
        add r14, 8
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov qword[rbp - 224], rax
        mov dword[rbp - 156], ebx
        test ebx, ebx
        je cmm_LBB111_511
        cmp dword[rbp - 164], 0
        je cmm_LBB111_511
        mov rax, qword[rbp - 224]
        shr eax, 1
        cmp eax, dword[rbp - 72]
        jne cmm_LBB111_511
        lea rdi, [rbp - 192]
        call _ZN7kiv_xcfL10xcf_stringEPNS_6CursorE
        test eax, eax
        je cmm_LBB111_511
        mov eax, dword[rbp - 164]
        mov dword[rbp - 216], eax
        mov dword[rbp - 232], 255
        mov dword[rbp - 128], 0
        mov dword[rbp - 136], 0
        xor ecx, ecx
        push 1
        pop rsi
        mov edx, esi
        xor edi, edi
        xor r8d, r8d
cmm_LBB111_357:
        mov r15d, r8d
        mov r12d, edi
        mov ebx, esi
        mov r13d, edx
        mov dword[rbp - 48], ecx
        lea rdi, [rbp - 192]
        lea rsi, [rbp - 320]
        lea rdx, [rbp - 272]
        lea rcx, [rbp - 248]
        xor r8d, r8d
        call _ZN7kiv_xcfL12xcf_propertyEPNS_6CursorEPjS2_PPKhi
        test eax, eax
        je cmm_LBB111_511
        mov r14d, dword[rbp - 320]
        cmp r14d, 29
        ja cmm_LBB111_371
        mov eax, 10688
        bt eax, r14d
        jae cmm_LBB111_367
        cmp dword[rbp - 272], 4
        jne cmm_LBB111_511
        mov rdi, qword[rbp - 248]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov ecx, eax
        mov edx, r13d
        mov esi, ebx
        mov edi, r12d
        mov r8d, r15d
        cmp r14d, 13
        je cmm_LBB111_357
        mov ecx, dword[rbp - 48]
        mov edx, r13d
        mov esi, ebx
        mov edi, eax
        mov r8d, eax
        cmp r14d, 7
        je cmm_LBB111_357
        mov ecx, dword[rbp - 48]
        mov edx, r13d
        mov esi, eax
        mov edi, r12d
        mov r8d, r15d
        cmp r14d, 8
        je cmm_LBB111_357
        mov ecx, dword[rbp - 48]
        mov edx, eax
        mov esi, ebx
        mov edi, r12d
        mov r8d, r15d
        cmp r14d, 11
        je cmm_LBB111_357
        mov ecx, dword[rbp - 48]
        mov edx, r13d
        mov esi, ebx
        mov edi, r12d
        mov r8d, r15d
        cmp r14d, 6
        jne cmm_LBB111_357
        mov ecx, dword[rbp - 48]
        mov edx, r13d
        mov esi, ebx
        mov edi, r12d
        mov dword[rbp - 232], eax
        mov r8d, r15d
        jmp cmm_LBB111_357
cmm_LBB111_367:
        cmp r14d, 15
        jne cmm_LBB111_370
        cmp dword[rbp - 272], 8
        jne cmm_LBB111_511
        mov r14, qword[rbp - 248]
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 136], eax
        add r14, 4
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 128], eax
        mov ecx, dword[rbp - 48]
        mov edx, r13d
        mov esi, ebx
        mov edi, r12d
        mov r8d, r15d
        jmp cmm_LBB111_357
cmm_LBB111_370:
        mov eax, 536870944
        bt eax, r14d
        jb cmm_LBB111_511
cmm_LBB111_371:
        mov ecx, dword[rbp - 48]
        mov edx, r13d
        mov esi, ebx
        mov edi, r12d
        mov r8d, r15d
        test r14d, r14d
        jne cmm_LBB111_357
        mov r14, qword[rbp - 192]
        test r14, r14
        je cmm_LBB111_511
        mov rax, qword[rbp - 184]
        sub rax, r14
        cmp rax, 8
        jb cmm_LBB111_511
        cmp dword[rbp - 232], 255
        ja cmm_LBB111_511
        cmp r15d, 21
        ja cmm_LBB111_511
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 280], eax
        add r14, 4
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test ebx, ebx
        je cmm_LBB111_510
        mov r15d, eax
        mov eax, dword[rbp - 164]
        or eax, dword[rbp - 156]
        cmp eax, 65535
        ja cmm_LBB111_511
        mov ecx, dword[rbp - 156]
        mov eax, dword[rbp - 164]
        imul rax, rcx
        cmp rax, 16777215
        ja cmm_LBB111_511
        sub qword[rbp - 792], rax
        jb cmm_LBB111_511
        cmp dword[rbp - 72], 2
        je cmm_LBB111_385
        cmp dword[rbp - 152], 0
        jne cmm_LBB111_385
        cmp dword[rbp - 72], 1
        jne cmm_LBB111_386
        cmp r12d, 11
        jb cmm_LBB111_386
        cmp r12d, 14
        ja cmm_LBB111_386
cmm_LBB111_385:
        xor r14d, r14d
        cmp r12d, 2
        ja cmm_LBB111_387
cmm_LBB111_386:
        mov r14d, r12d
        cmp r12d, 2
        je cmm_LBB111_511
cmm_LBB111_387:
        xor ebx, ebx
        mov rax, qword[rbp - 224]
        cmp eax, 2
        setb bl
        and eax, 1
        mov qword[rbp - 224], rax
        lea r8d, [rax + 2*rbx]
        inc r8d
        lea rdi, [rbp - 720]
        mov esi, dword[rbp - 280]
        mov edx, dword[rbp - 156]
        mov ecx, dword[rbp - 216]
        mov dword[rbp - 284], r8d
        lea r9, [rbp - 248]
        call _ZN7kiv_xcfL14xcf_read_levelEPKNS_3XcfEjjjjPNS_5LevelE
        test eax, eax
        je cmm_LBB111_511
        test r15d, r15d
        je cmm_LBB111_401
        mov ecx, dword[rbp - 48]
        test ecx, ecx
        setne al
        mov dword[rbp - 168], eax
        or r13d, ecx
        je cmm_LBB111_401
        cmp r15d, 26
        jb cmm_LBB111_511
        cmp r15d, dword[rbp - 56]
        jae cmm_LBB111_511
        mov r15d, r15d
        add r15, qword[rbp - 104]
        mov rax, qword[rbp - 88]
        mov qword[rbp - 184], rax
        sub rax, r15
        cmp rax, 8
        jb cmm_LBB111_511
        lea rax, [r15 + 8]
        mov qword[rbp - 192], rax
        mov rdi, r15
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, dword[rbp - 156]
        jne cmm_LBB111_511
        add r15, 4
        mov rdi, r15
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, dword[rbp - 164]
        jne cmm_LBB111_511
        lea rdi, [rbp - 192]
        call _ZN7kiv_xcfL10xcf_stringEPNS_6CursorE
        test eax, eax
        je cmm_LBB111_511
cmm_LBB111_396:
        lea rdi, [rbp - 192]
        lea rsi, [rbp - 360]
        lea rdx, [rbp - 812]
        lea rcx, [rbp - 272]
        xor r8d, r8d
        call _ZN7kiv_xcfL12xcf_propertyEPNS_6CursorEPjS2_PPKhi
        test eax, eax
        je cmm_LBB111_511
        cmp dword[rbp - 360], 0
        jne cmm_LBB111_396
        mov rdi, qword[rbp - 192]
        test rdi, rdi
        je cmm_LBB111_511
        mov rax, qword[rbp - 184]
        sub rax, rdi
        cmp rax, 4
        jb cmm_LBB111_511
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        lea rdi, [rbp - 720]
        mov esi, eax
        mov edx, dword[rbp - 156]
        mov ecx, dword[rbp - 216]
        push 1
        pop r8
        lea r9, [rbp - 320]
        call _ZN7kiv_xcfL14xcf_read_levelEPKNS_3XcfEjjjjPNS_5LevelE
        mov cl, 1
        mov dword[rbp - 212], ecx
        test eax, eax
        jne cmm_LBB111_402
        jmp cmm_LBB111_511
cmm_LBB111_401:
        mov dword[rbp - 212], 0
        mov dword[rbp - 168], 0
cmm_LBB111_402:
        lea eax, [2*rbx + 1]
        mov ecx, dword[rbp - 240]
        mov qword[rbp - 368], rcx
        mov ecx, dword[rbp - 236]
        mov qword[rbp - 736], rcx
        mov eax, eax
        mov qword[rbp - 808], rax
        cmp r14d, 1
        setne cl
        mov eax, dword[rbp - 168]
        or cl, al
        mov byte[rbp - 157], cl
        cmp r14d, 3
        setb cl
        or cl, al
        mov byte[rbp - 140], cl
        mov eax, 0
        cmovne r14d, eax
        lea eax, [r14 - 11]
        mov dword[rbp - 352], eax
        movsxd rax, dword[rbp - 128]
        mov qword[rbp - 728], rax
        movsxd rax, dword[rbp - 136]
        mov qword[rbp - 744], rax
        xor eax, eax
        mov qword[rbp - 328], rax
cmm_LBB111_403:
        mov ecx, dword[rbp - 216]
        cmp ecx, 64
        push 64
        pop rax
        cmovb eax, ecx
        mov qword[rbp - 776], rax
        mov rax, qword[rbp - 328]
        cmp rax, qword[rbp - 736]
        je cmm_LBB111_509
        mov rcx, qword[rbp - 328]
        mov eax, ecx
        shl eax, 6
        imul rcx, qword[rbp - 368]
        mov qword[rbp - 752], rcx
        mov edx, dword[rbp - 164]
        sub edx, eax
        cmp edx, 64
        push 64
        pop rcx
        cmovae edx, ecx
        mov dword[rbp - 348], edx
        mov rcx, qword[rbp - 728]
        add rax, rcx
        mov qword[rbp - 768], rax
        mov eax, dword[rbp - 156]
        mov dword[rbp - 276], eax
        xor eax, eax
        mov qword[rbp - 336], rax
cmm_LBB111_405:
        mov ecx, dword[rbp - 276]
        cmp ecx, 64
        push 64
        pop rax
        cmovb eax, ecx
        mov qword[rbp - 208], rax
        mov rax, qword[rbp - 336]
        cmp rax, qword[rbp - 368]
        je cmm_LBB111_508
        mov rcx, qword[rbp - 336]
        mov r15d, ecx
        shl r15d, 6
        mov ebx, dword[rbp - 156]
        sub ebx, r15d
        cmp ebx, 64
        push 64
        pop rax
        cmovae ebx, eax
        mov rax, qword[rbp - 752]
        lea r12, [rcx + rax]
        mov r13d, ebx
        imul r13d, dword[rbp - 348]
        lea rdi, [rbp - 720]
        lea rsi, [rbp - 248]
        mov rdx, r12
        mov ecx, r13d
        mov r8d, dword[rbp - 284]
        mov r9, qword[rbp - 264]
        call _ZN7kiv_xcfL13xcf_read_tileEPKNS_3XcfEPKNS_5LevelEmjjPh
        mov qword[rbp - 384], rax
        cmp byte[rbp - 212], 0
        je cmm_LBB111_408
        lea rdi, [rbp - 720]
        lea rsi, [rbp - 320]
        mov rdx, r12
        mov ecx, r13d
        push 1
        pop r8
        mov r9, qword[rbp - 784]
        call _ZN7kiv_xcfL13xcf_read_tileEPKNS_3XcfEPKNS_5LevelEmjjPh
        jmp cmm_LBB111_409
cmm_LBB111_408:
        xor eax, eax
cmm_LBB111_409:
        mov qword[rbp - 256], rax
        cmp qword[rbp - 256], 0
        sete al
        cmp qword[rbp - 384], 0
        je cmm_LBB111_511
        and al, byte[rbp - 212]
        jne cmm_LBB111_511
        cmp qword[rbp - 256], 0
        sete al
        mov ecx, r15d
        add rcx, qword[rbp - 744]
        mov qword[rbp - 176], rcx
        or al, byte[rbp - 168]
        mov byte[rbp - 158], al
        mov eax, ebx
        mov qword[rbp - 760], rax
        xor eax, eax
        mov qword[rbp - 296], rax
cmm_LBB111_412:
        mov rax, qword[rbp - 296]
        cmp rax, qword[rbp - 776]
        je cmm_LBB111_507
        mov rax, qword[rbp - 768]
        add rax, qword[rbp - 296]
        js cmm_LBB111_506
        cmp rax, qword[rbp - 800]
        jae cmm_LBB111_506
        mov rcx, qword[rbp - 296]
        imul rcx, qword[rbp - 760]
        mov qword[rbp - 344], rcx
        imul edx, eax, -2048144789
        imul rax, qword[rbp - 304]
        mov rcx, qword[rbp - 80]
        lea rax, [rcx + 4*rax]
        mov qword[rbp - 200], rax
        xor edx, dword[rbp - 280]
        mov dword[rbp - 356], edx
        xor eax, eax
        mov qword[rbp - 128], rax
cmm_LBB111_416:
        mov rax, qword[rbp - 128]
        cmp rax, qword[rbp - 208]
        je cmm_LBB111_506
        mov rax, qword[rbp - 176]
        add rax, qword[rbp - 128]
        mov qword[rbp - 152], rax
        js cmm_LBB111_505
        mov rax, qword[rbp - 152]
        cmp rax, qword[rbp - 304]
        jae cmm_LBB111_505
        mov rax, qword[rbp - 344]
        mov rcx, qword[rbp - 128]
        add rax, rcx
        mov ecx, dword[rbp - 284]
        mov edx, ecx
        imul edx, eax
        add rdx, qword[rbp - 384]
        mov ebx, 255
        mov ecx, 255
        cmp dword[rbp - 224], 0
        je cmm_LBB111_421
        mov rcx, qword[rbp - 808]
        movzx ecx, byte[rdx + rcx]
cmm_LBB111_421:
        add rax, qword[rbp - 256]
        mov r9d, dword[rbp - 168]
        test r9b, r9b
        mov rsi, rdx
        cmovne rsi, rax
        movzx esi, byte[rsi]
        mov r8d, esi
        shl r8d, 16
        mov edi, esi
        shl edi, 8
        or edi, r8d
        or edi, esi
        test r9b, r9b
        jne cmm_LBB111_433
        cmp dword[rbp - 72], 0
        je cmm_LBB111_426
        cmp qword[rbp - 120], 0
        je cmm_LBB111_427
        cmp dword[rbp - 112], esi
        jbe cmm_LBB111_511
        lea rdx, [rsi + 2*rsi]
        add rdx, qword[rbp - 120]
cmm_LBB111_426:
        movzx esi, byte[rdx]
        movzx edi, byte[rdx + 1]
        movzx edx, byte[rdx + 2]
        shl esi, 16
        shl edi, 8
        or edi, esi
        or edi, edx
cmm_LBB111_427:
        cmp byte[rbp - 158], 0
        jne cmm_LBB111_429
        movzx eax, byte[rax]
        imul ecx, eax
        add ecx, 127
        mov eax, ecx
        xor edx, edx
        mov cx, 255
        div cx
        movzx ecx, ax
cmm_LBB111_429:
        imul ecx, dword[rbp - 232]
        lea esi, [rcx + 127]
        mov eax, esi
        xor edx, edx
        mov r8d, 255
        div r8d
        mov ebx, eax
        cmp byte[rbp - 157], 0
        je cmm_LBB111_432
        cmp dword[rbp - 72], 2
        jne cmm_LBB111_433
        cmp esi, 32640
        mov ebx, 0
        mov eax, 255
        cmovae ebx, eax
        jmp cmm_LBB111_433
cmm_LBB111_432:
        imul eax, dword[rbp - 152], -1640531527
        xor eax, dword[rbp - 356]
        mov edx, eax
        shr edx, 16
        xor edx, eax
        imul eax, edx, 2146121005
        add ecx, -64898
        shr eax, 24
        cmp eax, ebx
        mov ebx, 0
        mov eax, 255
        cmovb ebx, eax
        cmp ecx, eax
        cmovb ebx, eax
cmm_LBB111_433:
        mov rax, qword[rbp - 200]
        mov rcx, qword[rbp - 152]
        mov eax, dword[rax + 4*rcx]
        mov dword[rbp - 48], eax
        cmp eax, 16777216
        setae al
        test ebx, ebx
        je cmm_LBB111_504
        or al, byte[rbp - 140]
        je cmm_LBB111_504
        cmp ebx, 255
        setne al
        mov cl, byte[rbp - 140]
        xor cl, 1
        or cl, al
        jne cmm_LBB111_437
        or edi, -16777216
        mov dword[rbp - 48], edi
        jmp cmm_LBB111_504
cmm_LBB111_437:
        mov r13d, dword[rbp - 48]
        shr r13d, 24
        cmp dword[rbp - 352], 3
        ja cmm_LBB111_443
        mov ecx, dword[rbp - 48]
        mov eax, ecx
        shr eax, 16
        mov r10d, 255
        and eax, r10d
        mov edx, ecx
        shr edx, 8
        and edx, r10d
        and ecx, r10d
        cmp edx, ecx
        mov esi, ecx
        cmovb esi, edx
        cmova ecx, edx
        cmp eax, esi
        cmovb esi, eax
        cmp eax, ecx
        cmova ecx, eax
        mov eax, edi
        shr eax, 16
        mov r9d, edi
        shr r9d, 8
        and r9d, r10d
        mov r8d, edi
        and r8d, r10d
        cmp r9d, r8d
        mov edx, r8d
        cmovb edx, r9d
        cmova r8d, r9d
        cmp eax, edx
        cmovb edx, eax
        cmp eax, r8d
        cmova r8d, eax
        cmp r14d, 14
        je cmm_LBB111_444
        cmp r14d, 12
        je cmm_LBB111_447
        cmp r14d, 11
        jne cmm_LBB111_451
        mov eax, dword[rbp - 48]
        cmp r8d, edx
        je cmm_LBB111_456
        jmp cmm_LBB111_450
cmm_LBB111_443:
        mov eax, edi
        cmp byte[rbp - 140], 0
        je cmm_LBB111_456
        jmp cmm_LBB111_457
cmm_LBB111_444:
        mov eax, r8d
        test ecx, ecx
        je cmm_LBB111_446
        imul esi, r8d
        mov eax, ecx
        shr eax, 1
        add eax, esi
        xor edx, edx
        div cx
        movzx eax, ax
cmm_LBB111_446:
        mov edi, dword[rbp - 48]
        mov esi, eax
        mov edx, r8d
        jmp cmm_LBB111_455
cmm_LBB111_447:
        mov esi, ecx
        test r8d, r8d
        je cmm_LBB111_449
        imul edx, ecx
        mov eax, r8d
        shr eax, 1
        add eax, edx
        xor edx, edx
        div r8w
        movzx esi, ax
cmm_LBB111_449:
        mov edi, dword[rbp - 48]
cmm_LBB111_450:
        mov edx, ecx
        jmp cmm_LBB111_455
cmm_LBB111_451:
        add esi, ecx
        lea eax, [rdx + r8]
        mov ecx, 510
        sub ecx, eax
        cmp eax, ecx
        cmovb ecx, eax
        test ecx, ecx
        je cmm_LBB111_453
        sub r8d, edx
        mov eax, 510
        sub eax, esi
        cmp esi, eax
        cmovb eax, esi
        imul eax, r8d
        xor edx, edx
        div ecx
        jmp cmm_LBB111_454
cmm_LBB111_453:
        xor eax, eax
cmm_LBB111_454:
        lea edx, [rsi + rax]
        inc edx
        shr edx, 1
        mov esi, edx
        sub esi, eax
cmm_LBB111_455:
        call _ZN7kiv_xcfL16xcf_adjust_rangeEjjj
cmm_LBB111_456:
        mov ecx, r13d
        cmp ebx, r13d
        cmovae ebx, r13d
        mov edi, eax
cmm_LBB111_457:
        imul eax, ebx, 255
        mov r10d, 255
        sub r10d, ebx
        imul r10d, r13d
        mov qword[rbp - 136], rax
        lea r11d, [r10 + rax]
        cmp byte[rbp - 140], 0
        je cmm_LBB111_459
        lea eax, [r11 + 127]
        xor edx, edx
        mov ecx, 255
        div ecx
        mov r13d, eax
cmm_LBB111_459:
        shl r13d, 24
        mov r9d, r11d
        shr r9d, 1
        xor ecx, ecx
cmm_LBB111_460:
        cmp ecx, 23
        ja cmm_LBB111_503
        mov eax, dword[rbp - 48]
        mov esi, eax
        shr esi, cl
        mov r8d, edi
        shr r8d, cl
        mov eax, 255
        and esi, eax
        and r8d, eax
        cmp r14d, 21
        je cmm_LBB111_483
        cmp r14d, 4
        je cmm_LBB111_478
        cmp r14d, 5
        je cmm_LBB111_477
        cmp r14d, 6
        je cmm_LBB111_484
        cmp r14d, 7
        je cmm_LBB111_479
        cmp r14d, 8
        je cmm_LBB111_489
        cmp r14d, 9
        je cmm_LBB111_485
        cmp r14d, 10
        je cmm_LBB111_491
        cmp r14d, 15
        je cmm_LBB111_487
        cmp r14d, 16
        je cmm_LBB111_492
        cmp r14d, 17
        je cmm_LBB111_494
        cmp r14d, 18
        je cmm_LBB111_480
        cmp r14d, 19
        je cmm_LBB111_477
        cmp r14d, 20
        je cmm_LBB111_486
        cmp r14d, 3
        jne cmm_LBB111_502
        imul r8d, esi
        add r8d, 127
        mov eax, r8d
        jmp cmm_LBB111_482
cmm_LBB111_477:
        mov eax, esi
        imul eax, esi
        add eax, 127
        xor edx, edx
        mov r15w, 255
        div r15w
        movzx ebx, ax
        mov eax, esi
        mov r12d, 255
        xor eax, r12d
        imul eax, esi
        add eax, 127
        xor edx, edx
        div r15w
        movzx eax, ax
        imul r8d, eax
        lea eax, [2*r8 + 127]
        xor edx, edx
        div r12d
        mov r8d, eax
        add r8d, ebx
        jmp cmm_LBB111_502
cmm_LBB111_478:
        mov eax, esi
        mov edx, 255
        xor eax, edx
        xor r8d, edx
        imul r8d, eax
        jmp cmm_LBB111_497
cmm_LBB111_479:
        add r8d, esi
        cmp r8d, eax
        cmovae r8d, eax
        jmp cmm_LBB111_502
cmm_LBB111_480:
        lea eax, [rsi + rsi]
        cmp r8d, 127
        ja cmm_LBB111_496
        imul eax, r8d
        add eax, 127
cmm_LBB111_482:
        xor edx, edx
        mov r8w, 255
        div r8w
        movzx r8d, ax
        jmp cmm_LBB111_502
cmm_LBB111_483:
        add r8d, esi
        mov eax, 383
        cmp r8d, eax
        cmovge r8d, eax
        cmp r8d, 129
        mov eax, 128
        cmovl r8d, eax
        add r8d, -128
        jmp cmm_LBB111_502
cmm_LBB111_484:
        mov eax, r8d
        mov edx, esi
        sub rdx, rax
        mov r8, rdx
        neg r8
        cmovs r8, rdx
        jmp cmm_LBB111_502
cmm_LBB111_485:
        cmp esi, r8d
        cmovb r8d, esi
        jmp cmm_LBB111_502
cmm_LBB111_486:
        mov eax, esi
        sub eax, r8d
        cmp eax, 127
        push 127
        pop rdx
        cmovge eax, edx
        cmp eax, -127
        push -128
        pop rdx
        cmovl eax, edx
        sub eax, -128
        jmp cmm_LBB111_490
cmm_LBB111_487:
        test r8d, r8d
        je cmm_LBB111_493
        imul eax, esi, 255
        xor edx, edx
        div r8w
        cmp ax, 255
        mov edx, 255
        cmovb edx, eax
        movzx r8d, dx
        jmp cmm_LBB111_502
cmm_LBB111_489:
        mov eax, esi
        sub eax, r8d
        mov edx, 0
        cmovb eax, edx
cmm_LBB111_490:
        mov r8d, eax
        jmp cmm_LBB111_502
cmm_LBB111_491:
        cmp esi, r8d
        cmova r8d, esi
        jmp cmm_LBB111_502
cmm_LBB111_492:
        cmp r8d, 255
        jne cmm_LBB111_498
cmm_LBB111_493:
        test esi, esi
        mov r8d, 255
        jmp cmm_LBB111_501
cmm_LBB111_494:
        test r8d, r8d
        je cmm_LBB111_500
        mov eax, esi
        mov ebx, 255
        xor eax, ebx
        imul eax, eax, 255
        xor edx, edx
        div r8w
        cmp ax, 255
        cmovae eax, ebx
        xor eax, ebx
        jmp cmm_LBB111_499
cmm_LBB111_496:
        mov edx, 510
        sub edx, eax
        mov eax, 255
        xor r8d, eax
        imul r8d, edx
cmm_LBB111_497:
        add r8d, 127
        mov eax, r8d
        xor edx, edx
        mov r8w, 255
        div r8w
        movzx eax, ax
        mov r8d, 255
        sub r8d, eax
        jmp cmm_LBB111_502
cmm_LBB111_498:
        imul eax, esi, 255
        mov ebx, 255
        xor r8d, ebx
        xor edx, edx
        div r8w
        cmp ax, 255
        cmovae eax, ebx
cmm_LBB111_499:
        movzx r8d, ax
        jmp cmm_LBB111_502
cmm_LBB111_500:
        cmp esi, 255
        mov r8d, 0
cmm_LBB111_501:
        cmove r8d, esi
cmm_LBB111_502:
        imul r8d, dword[rbp - 136]
        imul esi, r10d
        add esi, r9d
        add esi, r8d
        mov eax, esi
        xor edx, edx
        div r11d
        shl eax, cl
        or r13d, eax
        add ecx, 8
        jmp cmm_LBB111_460
cmm_LBB111_503:
        mov dword[rbp - 48], r13d
cmm_LBB111_504:
        mov rax, qword[rbp - 200]
        mov rcx, qword[rbp - 152]
        mov edx, dword[rbp - 48]
        mov dword[rax + 4*rcx], edx
cmm_LBB111_505:
        inc qword[rbp - 128]
        jmp cmm_LBB111_416
cmm_LBB111_506:
        inc qword[rbp - 296]
        jmp cmm_LBB111_412
cmm_LBB111_507:
        inc qword[rbp - 336]
        add dword[rbp - 276], -64
        jmp cmm_LBB111_405
cmm_LBB111_508:
        inc qword[rbp - 328]
        add dword[rbp - 216], -64
        jmp cmm_LBB111_403
cmm_LBB111_509:
        mov dword[rbp - 152], 0
cmm_LBB111_510:
        mov r14, qword[rbp - 376]
        jmp cmm_LBB111_348
cmm_LBB111_511:
        mov rdi, qword[rbp - 64]
        call _ZL11img_destroym
cmm_LBB111_512:
        xor eax, eax
        mov qword[rbp - 64], rax
cmm_LBB111_513:
        mov rsi, qword[rbp - 264]
cmm_LBB111_514:
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
cmm_LBB111_515:
        mov r8, qword[rbp - 64]
        jmp cmm_LBB111_651
cmm_LBB111_516:
        cmp dword[rbp - 96], 1
        ja cmm_LBB111_518
        cmp dword[rbp - 80], 2
        jne cmm_LBB111_519
cmm_LBB111_518:
        cmp dword[rbp - 48], 8
        jb cmm_LBB111_650
cmm_LBB111_519:
        cmp dword[rbp - 88], 3
        jne cmm_LBB111_524
        cmp dword[rbp - 96], 1
        jne cmm_LBB111_650
        cmp dword[rbp - 48], 16
        je cmm_LBB111_650
        cmp dword[rbp - 476], 2
        mov r8d, 0
        jne cmm_LBB111_651
        mov rcx, qword[rbp - 48]
        push 3
        pop rax
        shl eax, cl
        cmp dword[rbp - 480], eax
        jne cmm_LBB111_650
cmm_LBB111_524:
        xor ecx, ecx
        cmp dword[rbp - 88], 2
        sete cl
        lea eax, [2*rcx + 1]
        cmp dword[rbp - 96], eax
        jb cmm_LBB111_650
        lea ecx, [2*rcx + 2]
        cmp dword[rbp - 96], ecx
        mov r8d, 0
        ja cmm_LBB111_651
        cmp dword[rbp - 96], eax
        jne cmm_LBB111_528
        test r12d, r12d
        jne cmm_LBB111_650
cmm_LBB111_528:
        mov eax, dword[rbp - 112]
        cmp eax, dword[rbp - 64]
        jbe cmm_LBB111_530
        mov rax, qword[rbp - 64]
        mov dword[rbp - 408], eax
        mov dword[rbp - 112], eax
cmm_LBB111_530:
        mov rax, qword[rbp - 64]
        dec eax
        xor edx, edx
        div dword[rbp - 112]
        mov r14d, eax
        inc r14d
        mov dword[rbp - 392], r14d
        cmp dword[rbp - 104], 2
        push 1
        pop rcx
        cmove ecx, dword[rbp - 96]
        mov eax, r14d
        mov dword[rbp - 264], ecx
        imul eax, ecx
        cmp dword[rbp - 592], eax
        jne cmm_LBB111_650
        cmp dword[rbp - 528], eax
        mov r8d, 0
        jne cmm_LBB111_651
        cmp dword[rbp - 104], 2
        mov rax, qword[rbp - 96]
        push 1
        pop rcx
        cmove eax, ecx
        mov rcx, qword[rbp - 48]
        imul ecx, dword[rbp - 120]
        mov qword[rbp - 96], rax
        imul ecx, eax
        add ecx, 7
        shr ecx, 3
        mov dword[rbp - 388], ecx
        mov ebx, dword[rbp - 112]
        imul rbx, rcx
        inc rbx
        and rbx, -2
        xor edi, edi
        cmp dword[rbp - 72], 5
        sete dil
        shl edi, 14
        add rdi, rbx
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 176], rax
        test rax, rax
        je cmm_LBB111_650
        cmp dword[rbp - 56], 5
        mov eax, dword[rbp - 120]
        mov edi, eax
        mov rsi, qword[rbp - 64]
        cmovae edi, esi
        cmovae esi, eax
        push 3
        pop rdx
        call _ZL10img_createjjj
        mov rcx, rax
        mov qword[rbp - 64], rax
        test rax, rax
        je cmm_LBB111_653
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + 40]
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 176]
        lea rcx, [rax + rbx]
        mov qword[rbp - 232], rcx
        lea rcx, [rax + rbx + 12288]
        mov qword[rbp - 344], rcx
        add rax, rbx
        add rax, 12287
        mov qword[rbp - 256], rax
        xor eax, eax
cmm_LBB111_535:
        mov qword[rbp - 72], rax
        mov rax, qword[rbp - 72]
        cmp eax, dword[rbp - 264]
        je cmm_LBB111_655
        mov rax, qword[rbp - 72]
        lea eax, [8*rax]
        push 16
        pop rcx
        sub ecx, eax
        mov dword[rbp - 128], ecx
        mov dword[rbp - 224], 0
        mov dword[rbp - 140], 0
cmm_LBB111_537:
        cmp dword[rbp - 140], r14d
        jae cmm_LBB111_649
        imul r14d, dword[rbp - 72]
        mov r12d, dword[rbp - 140]
        add r14d, r12d
        lea rbx, [rbp - 720]
        mov rdi, rbx
        push 10
        pop rsi
        mov edx, r14d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        mov r15d, eax
        mov rdi, rbx
        push 6
        pop rsi
        mov edx, r14d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        mov eax, eax
        mov r13d, r15d
        mov rcx, qword[rbp - 712]
        mov rdx, rcx
        sub rdx, rax
        mov rsi, qword[rbp - 720]
        add rsi, rax
        cmp rdx, r13
        mov edx, 0
        cmovb rsi, rdx
        cmp rcx, rax
        cmovb rsi, rdx
        mov qword[rbp - 88], rsi
        mov edx, dword[rbp - 408]
        mov ecx, edx
        imul ecx, r12d
        mov eax, dword[rbp - 436]
        mov qword[rbp - 200], rax
        mov qword[rbp - 304], rcx
        sub eax, ecx
        cmp eax, edx
        mov dword[rbp - 104], edx
        cmovae eax, edx
        test r15d, r15d
        je cmm_LBB111_652
        cmp qword[rbp - 88], 0
        je cmm_LBB111_652
        mov ecx, dword[rbp - 388]
        mov rdx, rax
        imul rdx, rcx
        mov qword[rbp - 56], rdx
        mov edx, dword[rbp - 428]
        cmp edx, 1
        je cmm_LBB111_556
        cmp edx, 2
        je cmm_LBB111_558
        cmp edx, 32773
        jne cmm_LBB111_579
        xor ebx, ebx
        xor r15d, r15d
cmm_LBB111_544:
        cmp r15, r13
        jae cmm_LBB111_610
        mov rax, qword[rbp - 88]
        movzx eax, byte[rax + r15]
        inc r15
        cmp eax, 128
        je cmm_LBB111_544
        mov ecx, 257
        sub ecx, eax
        mov r14d, eax
        inc r14d
        test al, al
        cmovs r14d, ecx
        mov rcx, qword[rbp - 56]
        sub rcx, rbx
        cmp rcx, r14
        jb cmm_LBB111_652
        test al, al
        js cmm_LBB111_550
        mov rax, r13
        sub rax, r15
        cmp rax, r14
        jb cmm_LBB111_652
        mov rax, qword[rbp - 176]
        lea rdi, [rax + rbx]
        mov rax, qword[rbp - 88]
        lea rsi, [rax + r15]
        mov rdx, r14
        call _ZN8kiv_tiffL9tiff_copyEPhPKhm
        add r15, r14
        jmp cmm_LBB111_555
cmm_LBB111_550:
        cmp r13, r15
        je cmm_LBB111_652
        mov rax, qword[rbp - 88]
        mov al, byte[rax + r15]
        mov rcx, qword[rbp - 176]
        add rcx, rbx
        xor edx, edx
cmm_LBB111_552:
        cmp r14, rdx
        je cmm_LBB111_554
        mov byte[rcx + rdx], al
        inc rdx
        jmp cmm_LBB111_552
cmm_LBB111_554:
        inc r15
cmm_LBB111_555:
        add rbx, r14
        jmp cmm_LBB111_544
cmm_LBB111_556:
        cmp qword[rbp - 56], r13
        ja cmm_LBB111_652
        mov rdi, qword[rbp - 176]
        mov rsi, qword[rbp - 88]
        mov rdx, qword[rbp - 56]
        call _ZN8kiv_tiffL9tiff_copyEPhPKhm
        jmp cmm_LBB111_611
cmm_LBB111_558:
        shl r13, 3
        xor r10d, r10d
        cmp dword[rbp - 420], 1
        mov esi, 0
        push 7
        pop rdx
        cmove esi, edx
        mov edi, dword[rbp - 104]
        mov edx, edi
        imul edx, dword[rbp - 224]
        add edx, dword[rbp - 200]
        cmp edi, edx
        cmovb edx, edi
        mov dword[rbp - 56], 0
        mov r9, qword[rbp - 176]
cmm_LBB111_559:
        cmp dword[rbp - 56], eax
        je cmm_LBB111_609
        xor edi, edi
cmm_LBB111_561:
        mov ecx, ecx
        cmp rdi, rcx
        jae cmm_LBB111_563
        mov byte[r9 + rdi], 0
        inc rdi
        mov ecx, dword[rbp - 388]
        jmp cmm_LBB111_561
cmm_LBB111_563:
        xor r12d, r12d
        mov dword[rbp - 48], 0
cmm_LBB111_564:
        mov ecx, dword[rbp - 440]
        cmp r12d, ecx
        jae cmm_LBB111_578
        cmp dword[rbp - 48], 0
        lea r14, [_ZN8kiv_tiffL16tiff_ccitt_blackE]
        lea rdi, [_ZN8kiv_tiffL16tiff_ccitt_whiteE]
        cmove r14, rdi
        xor ebx, ebx
cmm_LBB111_566:
        mov rdi, r10
        xor r15d, r15d
cmm_LBB111_567:
        cmp r13, rdi
        je cmm_LBB111_608
        lea r10, [rdi + 1]
        mov r8d, edi
        and r8d, 7
        xor r8d, esi
        mov r15d, r15d
        shr rdi, 3
        mov r11, qword[rbp - 88]
        movzx edi, byte[r11 + rdi]
        xor r11d, r11d
        bt edi, r8d
        setb r11b
        lea rdi, [r14 + 4*r15]
        movsx r15d, word[rdi + 2*r11]
        mov rdi, r10
        test r15d, r15d
        jg cmm_LBB111_567
        test r15w, r15w
        jns cmm_LBB111_608
        mov edi, r15d
        not edi
        mov r11d, ecx
        sub r11d, r12d
        sub r11d, ebx
        cmp r11d, edi
        jb cmm_LBB111_608
        add ebx, edi
        cmp r15w, -64
        jb cmm_LBB111_566
        test ebx, ebx
        jne cmm_LBB111_574
        mov ecx, dword[rbp - 48]
        or ecx, r12d
        jne cmm_LBB111_608
cmm_LBB111_574:
        add ebx, r12d
        cmp dword[rbp - 48], 0
        je cmm_LBB111_577
cmm_LBB111_575:
        cmp r12d, ebx
        jae cmm_LBB111_577
        mov ecx, r12d
        and cl, 7
        mov edi, 128
        shr edi, cl
        mov ecx, r12d
        shr ecx, 3
        or byte[r9 + rcx], dil
        inc r12d
        jmp cmm_LBB111_575
cmm_LBB111_577:
        xor dword[rbp - 48], 1
        mov r12d, ebx
        jmp cmm_LBB111_564
cmm_LBB111_578:
        add r10, 7
        and r10, -8
        inc dword[rbp - 56]
        mov ecx, dword[rbp - 388]
        add r9, rcx
        jmp cmm_LBB111_559
cmm_LBB111_579:
        cmp r13d, 2
        jb cmm_LBB111_652
        mov rax, qword[rbp - 88]
        cmp byte[rax], -128
        jne cmm_LBB111_652
        mov rax, qword[rbp - 88]
        cmp byte[rax + 1], 0
        js cmm_LBB111_652
        mov r14d, 4096
        mov dword[rbp - 48], 258
        xor esi, esi
        xor eax, eax
        mov qword[rbp - 112], rax
        xor r10d, r10d
        xor r9d, r9d
        push 9
        pop rax
        xor r11d, r11d
cmm_LBB111_583:
        mov edx, r10d
        mov r15d, eax
        mov ecx, dword[rbp - 48]
        mov edi, r14d
cmm_LBB111_584:
        mov dword[rbp - 80], edi
        mov dword[rbp - 48], ecx
        mov eax, r15d
        mov r10d, edx
cmm_LBB111_585:
        sub edx, eax
        jae cmm_LBB111_588
        cmp r13, rsi
        je cmm_LBB111_652
        shl r9d, 8
        mov rcx, qword[rbp - 88]
        movzx ecx, byte[rcx + rsi]
        inc rsi
        or r9d, ecx
        add r10d, 8
        mov edx, r10d
        jmp cmm_LBB111_585
cmm_LBB111_588:
        mov r14d, r9d
        mov ecx, edx
        shr r14d, cl
        push -1
        pop rbx
        mov ecx, eax
        shl ebx, cl
        not ebx
        and r14d, ebx
        mov edi, 4096
        mov ecx, 258
        push 9
        pop r15
        cmp r14d, 256
        je cmm_LBB111_584
        cmp r14d, 257
        je cmm_LBB111_648
        cmp dword[rbp - 48], 4095
        ja cmm_LBB111_594
        cmp dword[rbp - 80], 4096
        je cmm_LBB111_594
        cmp r14d, dword[rbp - 48]
        jne cmm_LBB111_594
        mov rcx, qword[rbp - 232]
        mov byte[rcx + 12288], r11b
        push 1
        pop rcx
        mov r11d, dword[rbp - 80]
        jmp cmm_LBB111_596
cmm_LBB111_594:
        cmp r14d, dword[rbp - 48]
        jae cmm_LBB111_652
        xor ecx, ecx
        mov r11d, r14d
cmm_LBB111_596:
        sub r10d, eax
        mov rdx, qword[rbp - 256]
        add rdx, rcx
cmm_LBB111_597:
        cmp r11d, 258
        jb cmm_LBB111_600
        cmp rcx, 4095
        je cmm_LBB111_652
        mov edi, r11d
        mov r15, qword[rbp - 232]
        mov r11b, byte[r15 + rdi + 8192]
        mov r8, qword[rbp - 344]
        mov byte[r8 + rcx], r11b
        inc rcx
        movzx r11d, word[r15 + 2*rdi]
        inc rdx
        jmp cmm_LBB111_597
cmm_LBB111_600:
        cmp r11d, 255
        ja cmm_LBB111_652
        lea rdi, [rcx + 1]
        mov r15, qword[rbp - 56]
        sub r15, qword[rbp - 112]
        cmp r15, rdi
        jb cmm_LBB111_652
        mov rdi, qword[rbp - 176]
        mov r8, qword[rbp - 112]
        add r8, rdi
        xor edi, edi
        mov r15d, r11d
cmm_LBB111_603:
        mov byte[r8 + rdi], r15b
        cmp rcx, rdi
        je cmm_LBB111_605
        mov r15b, byte[rdx]
        inc rdi
        dec rdx
        jmp cmm_LBB111_603
cmm_LBB111_605:
        mov rcx, qword[rbp - 112]
        add rcx, rdi
        inc rcx
        mov qword[rbp - 112], rcx
        cmp dword[rbp - 48], 4095
        ja cmm_LBB111_583
        cmp dword[rbp - 80], 4096
        je cmm_LBB111_583
        mov edi, dword[rbp - 48]
        mov ecx, edi
        mov rdx, qword[rbp - 232]
        mov r8d, dword[rbp - 80]
        mov word[rdx + 2*rcx], r8w
        inc edi
        mov byte[rdx + rcx + 8192], r11b
        cmp eax, 12
        setb cl
        mov dword[rbp - 48], edi
        cmp edi, ebx
        sete dl
        and dl, cl
        movzx ecx, dl
        add eax, ecx
        jmp cmm_LBB111_583
cmm_LBB111_608:
        mov edx, dword[rbp - 56]
cmm_LBB111_609:
        cmp edx, eax
        jae cmm_LBB111_611
        jmp cmm_LBB111_652
cmm_LBB111_610:
        cmp qword[rbp - 56], rbx
        jne cmm_LBB111_652
cmm_LBB111_611:
        mov ecx, dword[rbp - 104]
        mov eax, ecx
        imul eax, dword[rbp - 224]
        mov r12, qword[rbp - 200]
        add r12d, eax
        cmp ecx, r12d
        cmovb r12d, ecx
        mov qword[rbp - 200], r12
        xor eax, eax
        mov qword[rbp - 208], rax
cmm_LBB111_612:
        mov rax, qword[rbp - 208]
        cmp rax, qword[rbp - 200]
        je cmm_LBB111_647
        mov esi, dword[rbp - 388]
        mov rax, qword[rbp - 208]
        imul rax, rsi
        add rax, qword[rbp - 176]
        mov qword[rbp - 48], rax
        cmp dword[rbp - 400], 2
        jne cmm_LBB111_623
        mov edi, dword[rbp - 432]
        mov eax, edi
        shr eax, 3
        imul eax, dword[rbp - 96]
        mov r10, rax
        neg r10
        mov edx, eax
cmm_LBB111_615:
        cmp edx, esi
        jae cmm_LBB111_623
        mov esi, edx
        cmp edi, 8
        jne cmm_LBB111_618
        mov edi, edx
        sub edi, eax
        mov r8, qword[rbp - 48]
        mov dil, byte[r8 + rdi]
        add byte[r8 + rsi], dil
        jmp cmm_LBB111_622
cmm_LBB111_618:
        mov rdi, qword[rbp - 48]
        lea r9, [rdi + rsi]
        mov edi, dword[rbp - 704]
        test edi, edi
        je cmm_LBB111_620
        movzx r8d, word[r9]
        rol r8w, 8
        movzx r8d, r8w
        movzx r9d, word[r9 + r10]
        rol r9w, 8
        jmp cmm_LBB111_621
cmm_LBB111_620:
        movzx r8d, word[r9]
        movzx r9d, word[r9 + r10]
cmm_LBB111_621:
        movzx ebx, r9w
        add ebx, r8d
        add edi, edx
        mov rcx, qword[rbp - 48]
        mov byte[rcx + rdi], bl
        cmp dword[rbp - 704], 1
        adc rsi, 0
        mov byte[rcx + rsi], bh
cmm_LBB111_622:
        mov edi, dword[rbp - 432]
        mov esi, dword[rbp - 388]
        mov r8d, edi
        shr r8d, 3
        add edx, r8d
        jmp cmm_LBB111_615
cmm_LBB111_623:
        cmp dword[rbp - 404], 2
        push 1
        pop rax
        mov dword[rbp - 80], eax
        je cmm_LBB111_625
        mov eax, dword[rbp - 412]
        mov dword[rbp - 80], eax
cmm_LBB111_625:
        mov rax, qword[rbp - 304]
        mov rcx, qword[rbp - 208]
        add eax, ecx
        mov dword[rbp - 112], eax
        not eax
        mov qword[rbp - 136], rax
        xor r14d, r14d
        push 1
        pop rax
        mov qword[rbp - 88], rax
        push -1
        pop rax
        mov qword[rbp - 104], rax
cmm_LBB111_626:
        mov eax, dword[rbp - 440]
        cmp r14d, eax
        jae cmm_LBB111_646
        mov ecx, dword[rbp - 416]
        mov edx, ecx
        cmp ecx, 5
        jb cmm_LBB111_629
        and edx, -2
        mov esi, dword[rbp - 436]
        mov rdi, qword[rbp - 136]
        lea ebx, [rsi + rdi]
        cmp edx, 6
        cmovne ebx, dword[rbp - 112]
        add eax, dword[rbp - 104]
        cmp ecx, 7
        mov ecx, eax
        cmovb ecx, r14d
        mov eax, esi
        jmp cmm_LBB111_632
cmm_LBB111_629:
        and edx, 6
        mov rsi, qword[rbp - 104]
        lea ebx, [rsi + rax]
        cmp edx, 2
        cmovne ebx, r14d
        cmp ecx, 3
        jb cmm_LBB111_631
        mov ecx, dword[rbp - 436]
        add ecx, dword[rbp - 136]
        jmp cmm_LBB111_632
cmm_LBB111_631:
        mov ecx, dword[rbp - 112]
cmm_LBB111_632:
        mov ecx, ecx
        mov r12d, eax
        imul r12, rcx
        mov rax, qword[rbp - 88]
        lea edx, [rax - 1]
        lea rdi, [rbp - 720]
        mov rsi, qword[rbp - 48]
        call _ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj
        mov r15d, eax
        mov eax, ebx
        mov qword[rbp - 56], rax
        mov rax, qword[rbp - 120]
        lea rbx, [rax + 4*r12]
        mov eax, dword[rbp - 424]
        cmp dword[rbp - 72], 0
        je cmm_LBB111_635
        cmp dword[rbp - 404], 2
        jne cmm_LBB111_635
        cmp eax, 2
        push 24
        pop rax
        mov ecx, eax
        cmove ecx, dword[rbp - 128]
        cmp dword[rbp - 72], 3
        cmovae ecx, eax
        shl r15d, cl
        mov rax, qword[rbp - 56]
        or r15d, dword[rbx + 4*rax]
        jmp cmm_LBB111_644
cmm_LBB111_635:
        cmp eax, 3
        je cmm_LBB111_640
        cmp eax, 2
        jne cmm_LBB111_641
        shl r15d, 16
        mov rax, qword[rbp - 56]
        mov dword[rbx + 4*rax], r15d
        cmp dword[rbp - 80], 3
        jb cmm_LBB111_645
        lea rdi, [rbp - 720]
        mov rsi, qword[rbp - 48]
        mov r12, qword[rbp - 88]
        mov edx, r12d
        call _ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj
        mov r13d, eax
        shl r13d, 8
        lea edx, [r12 + 1]
        lea rdi, [rbp - 720]
        mov rsi, qword[rbp - 48]
        call _ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj
        mov r12d, eax
        or r12d, r13d
        or r12d, r15d
        mov rax, qword[rbp - 56]
        mov dword[rbx + 4*rax], r12d
        cmp dword[rbp - 80], 4
        jne cmm_LBB111_645
        mov rax, qword[rbp - 88]
        lea edx, [rax + 2]
        lea rdi, [rbp - 720]
        mov rsi, qword[rbp - 48]
        jmp cmm_LBB111_643
cmm_LBB111_640:
        mov cl, byte[rbp - 432]
        mov byte[rbp - 152], cl
        push 1
        pop r13
        shl r13d, cl
        lea rdi, [rbp - 720]
        push 13
        pop rsi
        mov edx, r15d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        mov r12d, eax
        add r13d, r15d
        lea rdi, [rbp - 720]
        push 13
        pop rsi
        mov edx, r13d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        mov r13d, eax
        and r13d, -256
        push 2
        pop rdx
        mov cl, byte[rbp - 152]
        shl edx, cl
        add edx, r15d
        lea rdi, [rbp - 720]
        push 13
        pop rsi
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        shr eax, 8
        shl r12d, 8
        and r12d, -65536
        or r12d, r13d
        or r12d, eax
        mov r15d, r12d
        jmp cmm_LBB111_644
cmm_LBB111_641:
        mov ecx, dword[rbp - 432]
        push -1
        pop rsi
        shl esi, cl
        cmp ecx, 9
        not esi
        mov ecx, 255
        cmovae esi, ecx
        mov ecx, esi
        sub ecx, r15d
        test eax, eax
        cmovne ecx, r15d
        imul eax, ecx, 255
        xor edx, edx
        div esi
        imul r12d, eax, 65793
        mov rax, qword[rbp - 56]
        mov dword[rbx + 4*rax], r12d
        cmp dword[rbp - 80], 2
        jne cmm_LBB111_645
        lea rdi, [rbp - 720]
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 88]
cmm_LBB111_643:
        call _ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj
        mov r15d, eax
        shl r15d, 24
        or r15d, r12d
cmm_LBB111_644:
        mov rax, qword[rbp - 56]
        mov dword[rbx + 4*rax], r15d
cmm_LBB111_645:
        inc r14d
        mov rax, qword[rbp - 104]
        dec eax
        mov qword[rbp - 104], rax
        mov rax, qword[rbp - 88]
        add eax, dword[rbp - 80]
        mov qword[rbp - 88], rax
        jmp cmm_LBB111_626
cmm_LBB111_646:
        inc qword[rbp - 208]
        jmp cmm_LBB111_612
cmm_LBB111_647:
        inc dword[rbp - 140]
        dec dword[rbp - 224]
        mov r14d, dword[rbp - 392]
        jmp cmm_LBB111_537
cmm_LBB111_648:
        mov rax, qword[rbp - 112]
        cmp qword[rbp - 56], rax
        je cmm_LBB111_611
        jmp cmm_LBB111_652
cmm_LBB111_649:
        mov rax, qword[rbp - 72]
        inc eax
        jmp cmm_LBB111_535
cmm_LBB111_650:
        xor r8d, r8d
cmm_LBB111_651:
        mov rax, r8
        add rsp, 776
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB111_652:
        mov rdi, qword[rbp - 64]
        call _ZL11img_destroym
cmm_LBB111_653:
        xor eax, eax
        mov qword[rbp - 64], rax
cmm_LBB111_654:
        mov rsi, qword[rbp - 176]
        jmp cmm_LBB111_514
cmm_LBB111_655:
        xor esi, esi
        mov r11d, 255
cmm_LBB111_656:
        mov eax, dword[rbp - 440]
        mov ecx, dword[rbp - 436]
        imul rcx, rax
        cmp rsi, rcx
        jae cmm_LBB111_654
        mov eax, dword[rbp - 396]
        cmp eax, 1
        je cmm_LBB111_660
        test eax, eax
        jne cmm_LBB111_667
        mov rax, qword[rbp - 120]
        mov byte[rax + 4*rsi + 3], -1
        jmp cmm_LBB111_667
cmm_LBB111_660:
        mov rax, qword[rbp - 120]
        mov edi, dword[rax + 4*rsi]
        mov r8d, edi
        shr r8d, 24
        mov r9d, edi
        and r9d, -16777216
        mov r10d, edi
        shr r10d, 25
        xor ecx, ecx
cmm_LBB111_661:
        cmp edi, 16777216
        jb cmm_LBB111_666
        cmp ecx, 24
        jae cmm_LBB111_666
        mov eax, edi
        shr eax, cl
        and eax, r11d
        imul eax, eax, 255
        add eax, r10d
        xor edx, edx
        div r8d
        cmp eax, r11d
        jb cmm_LBB111_665
        mov eax, 255
cmm_LBB111_665:
        shl eax, cl
        or r9d, eax
        add ecx, 8
        jmp cmm_LBB111_661
cmm_LBB111_666:
        mov rax, qword[rbp - 120]
        mov dword[rax + 4*rsi], r9d
cmm_LBB111_667:
        inc rsi
        jmp cmm_LBB111_656
_ZL11cmm_file_oplmmjm:
        push rbp
        mov rbp, rsp
        mov rax, rdx
        mov rdx, rsi
        mov rsi, rdi
        mov r8d, ecx
        push 11
        pop rdi
        mov rcx, rax
        xor r9d, r9d
        pop rbp
        jmp cmm_call_at
_ZL6img_bePKh:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
_ZL10img_pluginPKhjb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov r12d, edx
        mov r15d, esi
        mov r13, rdi
        lea rax, [cmm_L_str_68]
        lea rdx, [cmm_L_str_69]
        test r12d, r12d
        cmovne rdx, rax
        xor r14d, r14d
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB114_78
        mov rbx, rax
        mov qword[rbp - 136], r13
        and qword[rbp - 128], 0
        and dword[rbp - 120], 0
        mov dword[rbp - 116], r15d
        lea rcx, [cmm_L_str_70]
        xor r14d, r14d
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB114_74
        cmp dword[rax], 65538
        jne cmm_LBB114_3
        lea rcx, [cmm_L_str_71]
        xor r14d, r14d
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB114_74
        mov qword[rbp - 72], rbx
        lea rbx, [rbp - 136]
        mov rdi, rbx
        call rax
        mov r8, qword[rbx + 8]
        test eax, eax
        jne cmm_LBB114_6
        cmp dword[rbp - 120], 0
        mov rbx, qword[rbp - 72]
        jne cmm_LBB114_8
        test r8, r8
        je cmm_LBB114_8
        test r12b, r12b
        je cmm_LBB114_66
        cmp r15d, 13
        jb cmm_LBB114_3
        cmp dword[r8], 827801938
        jne cmm_LBB114_3
        mov ecx, dword[r8 + 4]
        test ecx, ecx
        je cmm_LBB114_3
        mov r12d, dword[r8 + 8]
        test r12d, r12d
        je cmm_LBB114_3
        mov r9d, dword[r8 + 12]
        test r9d, r9d
        je cmm_LBB114_3
        xor r14d, r14d
        cmp r12d, 65535
        ja cmm_LBB114_74
        cmp r9d, 65535
        ja cmm_LBB114_74
        mov rdi, r12
        imul rdi, r9
        shl rdi, 2
        xor esi, esi
        mov eax, 67108864
        xor edx, edx
        div ecx
        cmp rdi, rax
        ja cmm_LBB114_3
        movzx ecx, byte[r13 + 10]
        test cl, cl
        mov qword[rbp - 88], r9
        jns cmm_LBB114_20
        movzx eax, byte[r13 + 11]
        and cl, 7
        push 2
        pop rdx
        shl edx, cl
        cmp edx, eax
        jbe cmm_LBB114_20
        mov r14, r8
        lea rax, [rax + 2*rax]
        lea ecx, [rax + 16]
        cmp ecx, r15d
        ja cmm_LBB114_24
        movzx ecx, byte[r13 + rax + 13]
        shl ecx, 16
        movzx edx, byte[r13 + rax + 14]
        shl edx, 8
        or edx, ecx
        movzx esi, byte[r13 + rax + 15]
        or esi, edx
        or esi, -16777216
        jmp cmm_LBB114_24
cmm_LBB114_8:
        xor r14d, r14d
        jmp cmm_LBB114_75
cmm_LBB114_66:
        xor r14d, r14d
        cmp dword[r8], 542589266
        jne cmm_LBB114_74
        movzx eax, word[r8 + 18]
        mov ecx, eax
        and ecx, -3
        cmp cx, 1
        jne cmm_LBB114_74
        cmp word[r8 + 16], 8
        jne cmm_LBB114_3
        lea ecx, [8*rax]
        cmp dword[r8 + 12], ecx
        jne cmm_LBB114_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        shl ecx, 10
        or ecx, 44
        cmp dword[r8 + 28], ecx
        jne cmm_LBB114_3
        mov edi, dword[r8 + 4]
        mov esi, dword[r8 + 8]
        mov ecx, eax
        mov rdx, rdi
        imul rdx, rsi
        imul rdx, rcx
        mov ecx, dword[r8 + 32]
        cmp rdx, rcx
        jne cmm_LBB114_3
        mov r15, r8
        xor ecx, ecx
        cmp eax, 1
        sete cl
        lea edx, [rcx + 4*rcx]
        add edx, 2
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB114_3
        mov r14, rax
        mov rdi, qword[rax + 40]
        mov esi, dword[r15 + 28]
        mov edx, dword[r15 + 32]
        add rsi, r15
        call _ZL6memmovmmj
        jmp cmm_LBB114_74
cmm_LBB114_6:
        xor r14d, r14d
        mov rbx, qword[rbp - 72]
        jmp cmm_LBB114_75
cmm_LBB114_20:
        mov r14, r8
cmm_LBB114_24:
        mov qword[rbp - 96], rsi
        mov qword[rbp - 80], rdi
        call _ZL16cmm_try_allocatem
        xor r9d, r9d
        mov qword[rbp - 56], rax
        test rax, rax
        je cmm_LBB114_3
        mov r8, r14
        lea r10, [r14 + 16]
        mov rsi, qword[rbp - 88]
        mov ecx, esi
        imul ecx, r12d
        mov rdi, qword[rbp - 96]
        mov rax, qword[rbp - 56]
cmm_LBB114_26:
        cmp rcx, r9
        je cmm_LBB114_27
        test byte[r8 + 30], 1
        mov edx, 0
        cmove edx, edi
        mov dword[rax + 4*r9], edx
        inc r9
        jmp cmm_LBB114_26
cmm_LBB114_3:
        xor r14d, r14d
cmm_LBB114_74:
        mov r8, qword[rbp - 128]
cmm_LBB114_75:
        test r8, r8
        je cmm_LBB114_77
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r8
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB114_77:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB114_78:
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB114_27:
        mov eax, dword[r8 + 4]
        mov rdx, rax
        shl rdx, 4
        add rdx, 16
        xor edi, edi
        xor r14d, r14d
        xor ecx, ecx
        mov qword[rbp - 64], rcx
        mov qword[rbp - 112], r8
        mov qword[rbp - 104], r10
cmm_LBB114_28:
        cmp edi, eax
        jae cmm_LBB114_63
        mov r13d, edi
        shl r13, 4
        mov eax, dword[r10 + r13]
        cmp rdx, rax
        jne cmm_LBB114_63
        cmp dword[r8 + rdx], 542589266
        jne cmm_LBB114_63
        lea r15, [r8 + rdx]
        cmp dword[r15 + 12], 8
        jne cmm_LBB114_63
        cmp word[r15 + 18], 1
        jne cmm_LBB114_63
        cmp dword[r15 + 20], 44
        jne cmm_LBB114_63
        cmp dword[r15 + 24], 1024
        jne cmm_LBB114_63
        cmp dword[r15 + 28], 1068
        jne cmm_LBB114_63
        mov ebx, dword[r8 + rdx + 4]
        test ebx, ebx
        je cmm_LBB114_63
        mov eax, dword[r8 + rdx + 8]
        mov dword[rbp - 44], eax
        test eax, eax
        je cmm_LBB114_63
        cmp r12d, ebx
        jb cmm_LBB114_63
        mov eax, esi
        sub eax, dword[rbp - 44]
        jb cmm_LBB114_63
        mov ecx, r12d
        sub ecx, ebx
        cmp dword[r10 + r13 + 4], ecx
        ja cmm_LBB114_63
        cmp dword[r10 + r13 + 8], eax
        ja cmm_LBB114_63
        mov r9d, dword[r15 + 32]
        mov eax, dword[rbp - 44]
        imul eax, ebx
        mov rcx, r9
        mov qword[rbp - 168], r9
        cmp r9d, eax
        jne cmm_LBB114_63
        mov qword[rbp - 160], rdi
        mov edi, r12d
        mov qword[rbp - 152], rdx
        push 3
        pop rdx
        call _ZL10img_createjjj
        mov rsi, qword[rbp - 104]
        mov rcx, qword[rbp - 112]
        test rax, rax
        je cmm_LBB114_63
        mov rdi, rax
        test r14, r14
        je cmm_LBB114_45
        mov qword[r14 + 16], rdi
        jmp cmm_LBB114_47
cmm_LBB114_45:
        mov rax, rdi
        mov qword[rbp - 64], rdi
cmm_LBB114_47:
        mov rdx, qword[rbp - 80]
        add r13, rsi
        add r13, 4
        mov qword[rdi + 24], r14
        xor eax, eax
        cmp dword[rcx + 4], 2
        setae al
        mov dword[rdi + 64], eax
        movzx eax, word[r13 + 8]
        mov dword[rdi + 68], eax
        mov r14, rdi
        mov rdi, qword[rdi + 40]
        mov rsi, qword[rbp - 56]
        call _ZL6memmovmmj
        movzx eax, byte[r13 + 10]
        mov ecx, eax
        shr ecx, 2
        and ecx, 7
        mov edx, dword[r15 + 28]
        add rdx, r15
        mov qword[rbp - 144], r14
        mov rsi, qword[r14 + 40]
        xor edi, edi
        test al, 1
        mov r8d, 0
        cmove r8d, dword[rbp - 96]
cmm_LBB114_48:
        cmp edi, dword[rbp - 44]
        je cmm_LBB114_61
        xor r9d, r9d
cmm_LBB114_50:
        cmp ebx, r9d
        je cmm_LBB114_51
        mov r10d, dword[r13 + 4]
        add r10d, edi
        imul r10d, r12d
        add r10d, dword[r13]
        add r10, r9
        movzx r11d, byte[rdx + r9]
        test al, 1
        je cmm_LBB114_54
        cmp byte[r13 + 11], r11b
        je cmm_LBB114_55
cmm_LBB114_54:
        mov r11d, dword[r15 + 4*r11 + 44]
        mov r14d, -16777216
        or r11d, r14d
        mov r14d, r10d
        mov dword[rsi + 4*r14], r11d
cmm_LBB114_55:
        cmp ecx, 3
        je cmm_LBB114_60
        mov r10d, r10d
        cmp ecx, 2
        jne cmm_LBB114_58
        mov r11d, r8d
        jmp cmm_LBB114_59
cmm_LBB114_58:
        mov r11d, dword[rsi + 4*r10]
cmm_LBB114_59:
        mov r14, qword[rbp - 56]
        mov dword[r14 + 4*r10], r11d
cmm_LBB114_60:
        inc r9
        jmp cmm_LBB114_50
cmm_LBB114_51:
        inc edi
        add rdx, r9
        jmp cmm_LBB114_48
cmm_LBB114_61:
        mov rdi, qword[rbp - 160]
        inc edi
        mov r8, qword[rbp - 112]
        mov eax, dword[r8 + 4]
        cmp edi, eax
        mov r10, qword[rbp - 104]
        je cmm_LBB114_64
        mov rdx, qword[rbp - 152]
        mov rcx, qword[rbp - 168]
        add rdx, rcx
        add rdx, 1071
        and rdx, -4
        mov r14, qword[rbp - 144]
        mov rsi, qword[rbp - 88]
        jmp cmm_LBB114_28
cmm_LBB114_63:
        mov rdi, qword[rbp - 64]
        call _ZL11img_destroym
        xor r14d, r14d
cmm_LBB114_65:
        mov rsi, qword[rbp - 56]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        mov rbx, qword[rbp - 72]
        jmp cmm_LBB114_74
cmm_LBB114_64:
        mov r14, qword[rbp - 64]
        jmp cmm_LBB114_65
_ZL7img_dibPKhjjjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        cmp esi, 40
        jb cmm_LBB115_2
        mov r14, rdi
        mov r12d, dword[rdi]
        cmp r12, 40
        jae cmm_LBB115_4
cmm_LBB115_2:
        xor r13d, r13d
cmm_LBB115_3:
        mov rax, r13
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB115_4:
        mov r15d, dword[r14 + 8]
        lea eax, [r15 + 65535]
        xor r13d, r13d
        cmp eax, 131070
        ja cmm_LBB115_3
        cmp esi, r12d
        jb cmm_LBB115_3
        mov edi, dword[r14 + 4]
        lea eax, [rdi - 1]
        cmp eax, 65534
        ja cmm_LBB115_3
        test r15d, r15d
        je cmm_LBB115_3
        cmp word[r14 + 12], 1
        jne cmm_LBB115_2
        cmp dword[r14 + 16], 0
        jne cmm_LBB115_2
        mov ebx, ecx
        movzx ecx, word[r14 + 14]
        mov eax, ecx
        and eax, -17
        cmp eax, 8
        je cmm_LBB115_13
        xor r13d, r13d
        cmp ecx, 32
        ja cmm_LBB115_3
        mov eax, ecx
        mov r9, 4294967314
        bt r9, rax
        jae cmm_LBB115_3
cmm_LBB115_13:
        mov r9d, dword[r14 + 32]
        cmp cx, 8
        ja cmm_LBB115_15
        push 1
        pop rax
        shl eax, cl
        test r9d, r9d
        cmove r9d, eax
        cmp r9d, eax
        ja cmm_LBB115_2
cmm_LBB115_15:
        mov eax, esi
        sub eax, r12d
        shr eax, 2
        cmp r9d, eax
        ja cmm_LBB115_2
        mov qword[rbp - 136], r9
        lea eax, [r12 + 4*r9]
        test ebx, ebx
        je cmm_LBB115_19
        xor r13d, r13d
        cmp edi, ebx
        jne cmm_LBB115_3
        lea r9d, [r8 + r8]
        mov edx, eax
        cmp r15d, r9d
        jne cmm_LBB115_3
cmm_LBB115_19:
        xor r13d, r13d
        cmp edx, eax
        jb cmm_LBB115_3
        sub esi, edx
        jb cmm_LBB115_3
        mov r9d, r15d
        neg r9d
        cmovs r9d, r15d
        test ebx, ebx
        cmovne r9d, r8d
        mov r10d, edi
        imul r10d, ecx
        add r10d, 31
        shr r10d, 3
        and r10d, -4
        mov rax, r9
        imul rax, r10
        cmp rax, rsi
        ja cmm_LBB115_2
        lea eax, [rdi + 31]
        shr eax, 3
        and eax, -4
        mov dword[rbp - 44], eax
        mov r11d, edx
        add r11, r14
        mov r13d, r10d
        imul r13d, r9d
        push 3
        pop rdx
        test ebx, ebx
        je cmm_LBB115_28
        cmp cx, 32
        jne cmm_LBB115_28
        push 3
        pop rax
cmm_LBB115_25:
        cmp rax, r13
        jae cmm_LBB115_28
        cmp byte[r11 + rax], 0
        lea rax, [rax + 4]
        je cmm_LBB115_25
        mov al, 1
        jmp cmm_LBB115_31
cmm_LBB115_28:
        test ebx, ebx
        je cmm_LBB115_30
        imul r8d, dword[rbp - 44]
        sub esi, r13d
        xor eax, eax
        mov qword[rbp - 64], rax
        cmp r8d, esi
        ja cmm_LBB115_2
        jmp cmm_LBB115_32
cmm_LBB115_30:
        push 2
        pop rdx
        xor eax, eax
cmm_LBB115_31:
        mov qword[rbp - 64], rax
cmm_LBB115_32:
        mov qword[rbp - 56], r13
        mov qword[rbp - 88], r11
        mov qword[rbp - 120], r10
        mov dword[rbp - 48], ecx
        mov qword[rbp - 96], rdi
        mov qword[rbp - 128], r9
        mov esi, r9d
        call _ZL10img_createjjj
        xor esi, esi
        test rax, rax
        je cmm_LBB115_2
        mov r13, rax
        mov rax, qword[rbp - 56]
        add rax, qword[rbp - 88]
        mov qword[rbp - 56], rax
        push -1
        pop rax
        mov ecx, dword[rbp - 48]
        shl eax, cl
        mov edx, ecx
        shr edx, 3
        mov dword[rbp - 76], edx
        not eax
        mov dword[rbp - 72], eax
        add r14, r12
        mov rax, qword[rbp - 96]
cmm_LBB115_34:
        mov rdx, qword[rbp - 128]
        cmp esi, edx
        je cmm_LBB115_3
        mov edi, esi
        not edi
        add edi, edx
        test r15d, r15d
        mov qword[rbp - 104], rsi
        cmovs edi, esi
        mov edx, edi
        imul edx, dword[rbp - 120]
        add rdx, qword[rbp - 88]
        mov qword[rbp - 112], rdx
        imul edi, dword[rbp - 44]
        mov dword[rbp - 68], edi
        xor r8d, r8d
        xor r9d, r9d
        xor r12d, r12d
cmm_LBB115_36:
        cmp rax, r12
        je cmm_LBB115_45
        mov eax, r9d
        mov rdi, qword[rbp - 112]
        cmp cx, 8
        ja cmm_LBB115_40
        mov eax, r8d
        shr eax, 3
        mov rdx, qword[rbp - 112]
        movzx eax, byte[rdx + rax]
        mov edx, r8d
        and edx, 7
        add edx, ecx
        mov cl, 8
        sub cl, dl
        shr eax, cl
        and eax, dword[rbp - 72]
        cmp eax, dword[rbp - 136]
        jae cmm_LBB115_46
        shl eax, 2
        mov rdi, r14
cmm_LBB115_40:
        mov edx, eax
        movzx esi, word[rdi + rdx]
        movzx eax, byte[rdi + rdx + 2]
        shl eax, 16
        or eax, esi
        cmp byte[rbp - 64], 0
        mov qword[rbp - 144], r8
        mov dword[rbp - 80], r9d
        je cmm_LBB115_42
        movzx ecx, byte[rdi + rdx + 3]
        shl ecx, 24
        or eax, ecx
        jmp cmm_LBB115_44
cmm_LBB115_42:
        test ebx, ebx
        je cmm_LBB115_44
        mov ecx, r12d
        shr ecx, 3
        add ecx, dword[rbp - 68]
        mov rdx, qword[rbp - 56]
        movzx edx, byte[rdx + rcx]
        mov ecx, r12d
        and cl, 7
        shl edx, cl
        lea ecx, [rax - 16777216]
        test dl, dl
        cmovs ecx, eax
        mov eax, ecx
cmm_LBB115_44:
        mov rdi, r13
        mov esi, r12d
        mov rdx, qword[rbp - 104]
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        inc r12
        mov r9d, dword[rbp - 80]
        add r9d, dword[rbp - 76]
        mov ecx, dword[rbp - 48]
        mov r8, qword[rbp - 144]
        add r8d, ecx
        mov rax, qword[rbp - 96]
        jmp cmm_LBB115_36
cmm_LBB115_45:
        mov rsi, qword[rbp - 104]
        inc esi
        jmp cmm_LBB115_34
cmm_LBB115_46:
        mov rdi, r13
        call _ZL11img_destroym
        jmp cmm_LBB115_2
_ZL12img_read_pngPKhj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        cmp esi, 45
        jb cmm_LBB116_8
        mov r15d, esi
        mov r12, rdi
        call _ZL6img_bePKh
        cmp eax, -1991225785
        jne cmm_LBB116_8
        lea rdi, [r12 + 4]
        call _ZL6img_bePKh
        cmp eax, 218765834
        jne cmm_LBB116_8
        lea rdi, [r12 + 8]
        call _ZL6img_bePKh
        cmp eax, 13
        jne cmm_LBB116_8
        lea rdi, [r12 + 12]
        call _ZL6img_bePKh
        cmp eax, 1229472850
        jne cmm_LBB116_8
        cmp byte[r12 + 26], 0
        jne cmm_LBB116_8
        cmp byte[r12 + 27], 0
        jne cmm_LBB116_8
        cmp byte[r12 + 28], 1
        jbe cmm_LBB116_10
cmm_LBB116_8:
        xor r13d, r13d
cmm_LBB116_9:
        mov rax, r13
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB116_10:
        lea rdi, [r12 + 16]
        call _ZL6img_bePKh
        mov ebx, eax
        lea rdi, [r12 + 20]
        call _ZL6img_bePKh
        mov r14d, eax
        mov eax, -65536
        lea ecx, [rbx + rax]
        xor r13d, r13d
        cmp ecx, -65535
        jb cmm_LBB116_9
        add eax, r14d
        cmp eax, -65535
        jb cmm_LBB116_9
        mov eax, ebx
        mov ecx, r14d
        imul rcx, rax
        cmp rcx, 16777215
        ja cmm_LBB116_9
        movzx ecx, byte[r12 + 24]
        movzx edx, byte[r12 + 25]
        push 1
        pop rdi
        mov sil, 1
        test edx, edx
        je cmm_LBB116_19
        cmp edx, 6
        je cmm_LBB116_20
        cmp edx, 3
        je cmm_LBB116_19
        cmp edx, 4
        je cmm_LBB116_23
        cmp edx, 2
        jne cmm_LBB116_8
        push 3
        jmp cmm_LBB116_21
cmm_LBB116_19:
        mov al, 1
        jmp cmm_LBB116_24
cmm_LBB116_20:
        push 4
cmm_LBB116_21:
        pop rdi
        xor eax, eax
        xor esi, esi
        jmp cmm_LBB116_24
cmm_LBB116_23:
        push 2
        pop rdi
        xor eax, eax
cmm_LBB116_24:
        cmp ecx, 8
        je cmm_LBB116_30
        cmp ecx, 16
        jne cmm_LBB116_27
        cmp dl, 3
        jne cmm_LBB116_30
cmm_LBB116_27:
        test al, al
        je cmm_LBB116_8
        xor r13d, r13d
        cmp ecx, 4
        ja cmm_LBB116_9
        push 22
        pop rax
        bt eax, ecx
        jae cmm_LBB116_9
cmm_LBB116_30:
        mov dword[rbp - 80], edi
        mov dword[rbp - 208], esi
        mov dword[rbp - 112], edx
        mov qword[rbp - 176], rcx
        mov edi, r15d
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 200], rax
        test rax, rax
        je cmm_LBB116_8
        mov qword[rbp - 136], r14
        mov qword[rbp - 144], rbx
        push 1
        pop rax
        mov rcx, qword[rbp - 176]
        shl eax, cl
        mov dword[rbp - 192], eax
        push 8
        pop rbx
        mov dword[rbp - 48], 0
        xor r8d, r8d
        mov dword[rbp - 68], 0
        mov dword[rbp - 108], 0
        xor esi, esi
        xor eax, eax
        mov qword[rbp - 152], rax
cmm_LBB116_32:
        mov qword[rbp - 64], r8
        mov qword[rbp - 96], rsi
        mov r14d, r15d
        sub r14d, ebx
        cmp r14d, 12
        jb cmm_LBB116_134
        mov qword[rbp - 88], rbx
        mov r13d, ebx
        lea rdi, [r12 + r13]
        call _ZL6img_bePKh
        mov ebx, eax
        mov qword[rbp - 56], r13
        add r13, r12
        add r13, 4
        mov rdi, r13
        call _ZL6img_bePKh
        mov dword[rbp - 116], eax
        add r14d, -12
        cmp ebx, r14d
        ja cmm_LBB116_134
        mov rax, qword[rbp - 56]
        lea r14, [r12 + rax]
        add r14, 8
        lea esi, [rbx + 4]
        mov qword[rbp - 56], r13
        mov rdi, r13
        call _ZL7img_crcPKhj
        mov rcx, rbx
        mov r13d, eax
        mov edi, ecx
        add rdi, r14
        call _ZL6img_bePKh
        cmp r13d, eax
        jne cmm_LBB116_134
        mov r8, qword[rbp - 64]
        mov edi, r8d
        mov eax, dword[rbp - 116]
        cmp eax, 1229209940
        mov ecx, dword[rbp - 112]
        mov rsi, qword[rbp - 96]
        je cmm_LBB116_59
        cmp eax, 1229472850
        mov r10, rbx
        je cmm_LBB116_42
        cmp eax, 1347179589
        je cmm_LBB116_49
        cmp eax, 1951551059
        je cmm_LBB116_43
        cmp eax, 1229278788
        je cmm_LBB116_69
        mov rax, qword[rbp - 56]
        test byte[rax], 32
        mov rbx, qword[rbp - 88]
        je cmm_LBB116_134
        test r8d, r8d
        mov ecx, dword[rbp - 48]
        movzx ecx, cl
        push 1
        pop rax
        cmovne ecx, eax
        mov dword[rbp - 48], ecx
        jmp cmm_LBB116_68
cmm_LBB116_42:
        mov rbx, qword[rbp - 88]
        cmp ebx, 8
        je cmm_LBB116_68
        jmp cmm_LBB116_134
cmm_LBB116_43:
        test rsi, rsi
        mov rbx, qword[rbp - 88]
        jne cmm_LBB116_134
        test r8d, r8d
        jne cmm_LBB116_134
        mov r13d, 0
        test r10d, r10d
        je cmm_LBB116_135
        xor r8d, r8d
        cmp ecx, 3
        jne cmm_LBB116_62
        cmp r10d, dword[rbp - 108]
        ja cmm_LBB116_134
        mov eax, r10d
        mov dword[rbp - 68], r10d
        jmp cmm_LBB116_67
cmm_LBB116_49:
        cmp qword[rbp - 152], 0
        jne cmm_LBB116_134
        test r8d, r8d
        mov rbx, qword[rbp - 88]
        jne cmm_LBB116_134
        mov r13d, 0
        test r10d, r10d
        je cmm_LBB116_135
        mov eax, r10d
        xor edx, edx
        push 3
        pop rdi
        div edi
        test ecx, ecx
        je cmm_LBB116_134
        cmp cl, 4
        je cmm_LBB116_134
        cmp r10d, 768
        ja cmm_LBB116_134
        mov r13d, 0
        test edx, edx
        jne cmm_LBB116_135
        xor r8d, r8d
        mov eax, r10d
        xor edx, edx
        mov di, 3
        div di
        movzx eax, ax
        cmp ecx, 3
        mov dword[rbp - 108], eax
        jne cmm_LBB116_58
        cmp dword[rbp - 192], eax
        jb cmm_LBB116_134
cmm_LBB116_58:
        mov qword[rbp - 152], r14
        jmp cmm_LBB116_68
cmm_LBB116_59:
        cmp ecx, 3
        setne al
        cmp qword[rbp - 152], 0
        setne cl
        test byte[rbp - 48], 1
        jne cmm_LBB116_134
        mov rdx, rbx
        or al, cl
        mov r13d, 0
        mov rbx, qword[rbp - 88]
        je cmm_LBB116_135
        add rdi, qword[rbp - 200]
        mov rsi, r14
        mov r14, rdx
        call _ZL6memmovmmj
        mov r10, r14
        mov r8, qword[rbp - 64]
        mov rsi, qword[rbp - 96]
        add r8d, r10d
        jmp cmm_LBB116_68
cmm_LBB116_62:
        test ecx, ecx
        je cmm_LBB116_65
        cmp ecx, 2
        jne cmm_LBB116_134
        push 6
        pop rax
        mov dword[rbp - 68], eax
        mov rsi, r14
        mov r13d, 0
        cmp r10d, 6
        je cmm_LBB116_68
        jmp cmm_LBB116_135
cmm_LBB116_65:
        cmp r10d, 2
        jne cmm_LBB116_134
        push 2
        pop rax
        mov dword[rbp - 68], eax
cmm_LBB116_67:
        mov rsi, r14
cmm_LBB116_68:
        add ebx, r10d
        add ebx, 12
        jmp cmm_LBB116_32
cmm_LBB116_69:
        mov qword[rbp - 56], rdi
        add r15d, -12
        xor r13d, r13d
        cmp dword[rbp - 88], r15d
        jne cmm_LBB116_135
        test ebx, ebx
        jne cmm_LBB116_135
        cmp dword[rbp - 64], 0
        je cmm_LBB116_135
        movzx r12d, byte[r12 + 28]
        mov edi, dword[rbp - 80]
        mov ecx, edi
        mov rax, qword[rbp - 176]
        imul ecx, eax
        add ecx, 7
        mov dword[rbp - 100], ecx
        mov rsi, qword[rbp - 136]
        lea r15d, [rsi - 1]
        test r12, r12
        lea r8, [rbp - 268]
        mov rdx, qword[rbp - 144]
        mov dword[r8], edx
        mov dword[r8 + 4], edi
        push 7
        pop rcx
        cmove rcx, r12
        mov dword[r8 + 8], eax
        xor ebx, ebx
        lea rdi, [_ZZL12img_read_pngPKhjE6passes]
        mov rax, r12
        mov qword[rbp - 128], r12
        mov qword[rbp - 232], rcx
cmm_LBB116_73:
        cmp r12, rcx
        ja cmm_LBB116_78
        movzx eax, byte[rdi + 4*r12]
        cmp edx, eax
        jbe cmm_LBB116_77
        movzx r13d, byte[rdi + 4*r12 + 1]
        cmp esi, r13d
        jbe cmm_LBB116_77
        movzx ecx, byte[rdi + 4*r12 + 2]
        movzx r14d, byte[rdi + 4*r12 + 3]
        mov edx, r14d
        shl edx, 24
        shl ecx, 16
        or ecx, edx
        mov esi, r13d
        shl esi, 8
        or esi, ecx
        or esi, eax
        lea rdi, [rbp - 268]
        call _ZZL12img_read_pngPKhjENK3$_0clEZL12img_read_pngS0_jE4Pass
        lea rdi, [_ZZL12img_read_pngPKhjE6passes]
        mov ecx, eax
        lea eax, [r15 + r14]
        sub eax, r13d
        xor edx, edx
        div r14d
        mov rsi, qword[rbp - 136]
        mov rdx, qword[rbp - 144]
        imul rax, rcx
        mov rcx, qword[rbp - 232]
        add rbx, rax
cmm_LBB116_77:
        inc r12
        jmp cmm_LBB116_73
cmm_LBB116_78:
        mov rdi, rbx
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 184], rax
        test rax, rax
        je cmm_LBB116_134
        mov rdi, qword[rbp - 200]
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rbp - 184]
        mov rcx, rbx
        call cmm_inflate
        test eax, eax
        jne cmm_LBB116_137
        push 3
        pop rdx
        mov rdi, qword[rbp - 144]
        mov rsi, qword[rbp - 136]
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB116_137
        mov r13, rax
        mov esi, dword[rbp - 100]
        shr esi, 3
        mov edx, dword[rbp - 112]
        cmp edx, 3
        sete al
        mov rcx, qword[rbp - 176]
        cmp cl, 8
        setb dil
        or dil, al
        mov byte[rbp - 116], dil
        mov ebx, ecx
        shr ebx, 3
        mov eax, edx
        and al, -3
        mov byte[rbp - 41], al
        mov eax, esi
        sub eax, ebx
        mov qword[rbp - 248], rax
        push -1
        pop rax
        shl eax, cl
        not eax
        mov dword[rbp - 160], eax
        mov eax, esi
        mov qword[rbp - 256], rax
        mov r12d, dword[rbp - 80]
        mov dword[rbp - 100], esi
        mov eax, esi
        neg eax
        mov qword[rbp - 224], rax
        mov rax, qword[rbp - 184]
        mov qword[rbp - 80], rax
cmm_LBB116_82:
        mov rax, qword[rbp - 232]
        cmp qword[rbp - 128], rax
        ja cmm_LBB116_138
        mov rax, qword[rbp - 128]
        lea rcx, [_ZZL12img_read_pngPKhjE6passes]
        movzx eax, byte[rcx + 4*rax]
        mov dword[rbp - 156], eax
        cmp dword[rbp - 144], eax
        jbe cmm_LBB116_133
        mov rax, qword[rbp - 128]
        lea rcx, [_ZZL12img_read_pngPKhjE6passes]
        movzx eax, byte[rcx + 4*rax + 1]
        mov dword[rbp - 104], eax
        cmp dword[rbp - 136], eax
        jbe cmm_LBB116_133
        mov rax, qword[rbp - 128]
        lea rcx, [_ZZL12img_read_pngPKhjE6passes]
        movzx edx, byte[rcx + 4*rax + 2]
        movzx eax, byte[rcx + 4*rax + 3]
        mov dword[rbp - 204], eax
        shl eax, 24
        mov dword[rbp - 88], edx
        mov ecx, edx
        shl ecx, 16
        or ecx, eax
        mov r14d, dword[rbp - 104]
        mov esi, r14d
        shl esi, 8
        or esi, ecx
        add esi, dword[rbp - 156]
        lea rdi, [rbp - 268]
        call _ZZL12img_read_pngPKhjENK3$_0clEZL12img_read_pngS0_jE4Pass
        mov ecx, eax
        dec eax
        mov qword[rbp - 192], rax
        mov rax, rcx
        neg rax
        mov qword[rbp - 240], rax
        mov rax, qword[rbp - 80]
        mov qword[rbp - 216], rcx
        sub rax, rcx
        inc rax
        mov qword[rbp - 168], rax
        mov dword[rbp - 64], r14d
cmm_LBB116_86:
        mov eax, dword[rbp - 64]
        cmp eax, dword[rbp - 136]
        jae cmm_LBB116_133
        mov rax, qword[rbp - 80]
        mov al, byte[rax]
        cmp al, 4
        ja cmm_LBB116_136
        mov rcx, qword[rbp - 80]
        inc rcx
        mov qword[rbp - 56], rcx
        test al, al
        je cmm_LBB116_106
        mov rcx, qword[rbp - 240]
        mov rdx, qword[rbp - 56]
        add rcx, rdx
        xor edx, edx
cmm_LBB116_90:
        cmp qword[rbp - 192], rdx
        je cmm_LBB116_106
        cmp rdx, qword[rbp - 256]
        jae cmm_LBB116_94
        xor esi, esi
        mov r8d, 0
        mov edi, 0
        mov r9d, dword[rbp - 64]
        cmp r9d, dword[rbp - 104]
        jbe cmm_LBB116_97
        mov rsi, qword[rbp - 168]
        mov r8b, byte[rsi + rdx]
        xor esi, esi
        jmp cmm_LBB116_96
cmm_LBB116_94:
        mov rsi, qword[rbp - 224]
        add esi, edx
        xor r8d, r8d
        mov rdi, qword[rbp - 56]
        mov sil, byte[rdi + rsi]
        mov edi, dword[rbp - 64]
        cmp edi, dword[rbp - 104]
        jbe cmm_LBB116_96
        mov rdi, qword[rbp - 168]
        mov r8b, byte[rdi + rdx]
        mov rdi, qword[rbp - 224]
        add edi, edx
        movzx edi, byte[rcx + rdi]
        jmp cmm_LBB116_97
cmm_LBB116_96:
        xor edi, edi
cmm_LBB116_97:
        movzx esi, sil
        cmp al, 1
        je cmm_LBB116_105
        movzx r8d, r8b
        movzx r9d, al
        cmp r9d, 3
        je cmm_LBB116_101
        cmp r9d, 2
        jne cmm_LBB116_102
        mov esi, r8d
        jmp cmm_LBB116_105
cmm_LBB116_101:
        add esi, r8d
        shr esi, 1
        jmp cmm_LBB116_105
cmm_LBB116_102:
        mov r10d, r8d
        sub r10d, edi
        mov r9d, r10d
        neg r9d
        cmovs r9d, r10d
        mov r11d, esi
        sub r11d, edi
        mov r10d, r11d
        neg r10d
        cmovs r10d, r11d
        lea r14d, [rsi + r8]
        sub r14d, edi
        sub r14d, edi
        mov r11d, r14d
        neg r11d
        cmovs r11d, r14d
        cmp r10d, r11d
        ja cmm_LBB116_104
        mov edi, r8d
cmm_LBB116_104:
        cmp r9d, r11d
        cmova esi, edi
        cmp r9d, r10d
        cmova esi, edi
cmm_LBB116_105:
        mov rdi, qword[rbp - 80]
        add byte[rdi + rdx + 1], sil
        inc rdx
        jmp cmm_LBB116_90
cmm_LBB116_106:
        mov rax, qword[rbp - 216]
        add qword[rbp - 80], rax
        xor r15d, r15d
        mov r14d, dword[rbp - 156]
cmm_LBB116_107:
        cmp r14d, dword[rbp - 144]
        jae cmm_LBB116_132
        cmp byte[rbp - 116], 0
        je cmm_LBB116_113
        mov r8d, r15d
        mov eax, r15d
        mov rdx, qword[rbp - 176]
        imul eax, edx
        mov ecx, eax
        shr ecx, 3
        mov rsi, qword[rbp - 56]
        movzx edi, byte[rsi + rcx]
        and eax, 7
        add eax, edx
        mov cl, 8
        sub cl, al
        shr edi, cl
        and edi, dword[rbp - 160]
        cmp dword[rbp - 112], 3
        jne cmm_LBB116_126
        cmp edi, dword[rbp - 108]
        jae cmm_LBB116_136
        mov eax, edi
        lea rdx, [rax + 2*rax]
        mov rsi, qword[rbp - 152]
        movzx eax, byte[rsi + rdx]
        movzx ecx, byte[rsi + rdx + 1]
        movzx esi, byte[rsi + rdx + 2]
        mov edx, 255
        cmp edi, dword[rbp - 68]
        jae cmm_LBB116_130
        mov rdx, qword[rbp - 96]
        movzx edx, byte[rdx + rdi]
        jmp cmm_LBB116_130
cmm_LBB116_113:
        mov dword[rbp - 48], r15d
        mov eax, r15d
        imul eax, dword[rbp - 100]
        mov rcx, qword[rbp - 56]
        lea rdi, [rcx + rax]
        movzx eax, byte[rcx + rax]
        mov ecx, eax
        mov esi, eax
        cmp byte[rbp - 208], 0
        jne cmm_LBB116_115
        movzx ecx, byte[rdi + rbx]
        movzx esi, byte[rdi + 2*rbx]
cmm_LBB116_115:
        mov edx, 255
        cmp byte[rbp - 41], 4
        jne cmm_LBB116_117
        mov rdx, qword[rbp - 248]
        movzx edx, byte[rdi + rdx]
cmm_LBB116_117:
        cmp qword[rbp - 96], 0
        je cmm_LBB116_125
        xor r8d, r8d
        xor edx, edx
        mov r15, qword[rbp - 96]
cmm_LBB116_119:
        cmp r8, r12
        je cmm_LBB116_125
        lea r9, [r8 + r8]
        xor r10d, r10d
        cmp ebx, 2
        jne cmm_LBB116_122
        movzx r10d, byte[rdi + r9]
cmm_LBB116_122:
        movzx r11d, byte[r15 + 2*r8]
        cmp r10d, r11d
        jne cmm_LBB116_124
        mov r9b, byte[r15 + r9 + 1]
        inc r8
        mov r10, r8
        imul r10, rbx
        cmp r9b, byte[rdi + r10 - 1]
        mov r9d, 255
        cmovne edx, r9d
        jmp cmm_LBB116_119
cmm_LBB116_124:
        inc r8
        mov edx, 255
        jmp cmm_LBB116_119
cmm_LBB116_125:
        mov r15d, dword[rbp - 48]
        jmp cmm_LBB116_131
cmm_LBB116_126:
        imul eax, edi, 255
        xor edx, edx
        div dword[rbp - 160]
        mov edx, 255
        cmp qword[rbp - 96], 0
        je cmm_LBB116_129
        mov rcx, qword[rbp - 96]
        cmp byte[rcx], 0
        jne cmm_LBB116_129
        mov rcx, qword[rbp - 96]
        movzx ecx, byte[rcx + 1]
        cmp edi, ecx
        mov ecx, 0
        cmove edx, ecx
cmm_LBB116_129:
        mov ecx, eax
        mov esi, eax
cmm_LBB116_130:
        mov r15d, r8d
cmm_LBB116_131:
        shl edx, 24
        or edx, esi
        shl eax, 16
        shl ecx, 8
        or ecx, eax
        or ecx, edx
        mov rdi, r13
        mov esi, r14d
        mov edx, dword[rbp - 64]
        call _ZL9img_storeP12libimg_imagejjj
        add r14d, dword[rbp - 88]
        inc r15d
        jmp cmm_LBB116_107
cmm_LBB116_132:
        mov eax, dword[rbp - 64]
        add eax, dword[rbp - 204]
        mov dword[rbp - 64], eax
        mov rax, qword[rbp - 168]
        add rax, qword[rbp - 216]
        mov qword[rbp - 168], rax
        jmp cmm_LBB116_86
cmm_LBB116_133:
        inc qword[rbp - 128]
        jmp cmm_LBB116_82
cmm_LBB116_134:
        xor r13d, r13d
cmm_LBB116_135:
        mov rsi, qword[rbp - 200]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        jmp cmm_LBB116_9
cmm_LBB116_136:
        mov rdi, r13
        call _ZL11img_destroym
cmm_LBB116_137:
        xor r13d, r13d
cmm_LBB116_138:
        mov rsi, qword[rbp - 184]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        jmp cmm_LBB116_135
_ZN8kiv_tiffL10tiff_dwordEPKhi:
        push rbp
        mov rbp, rsp
        test esi, esi
        je cmm_LBB117_2
        mov eax, dword[rdi]
        bswap eax
        jmp cmm_LBB117_3
cmm_LBB117_2:
        mov eax, dword[rdi]
cmm_LBB117_3:
        pop rbp
        ret
_ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj:
        push rbp
        mov rbp, rsp
        mov eax, esi
        shl rax, 4
        mov ecx, dword[rdi + rax + 32]
        cmp ecx, 1
        jne cmm_LBB118_1
        xor edx, edx
        pop rbp
        jmp _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
cmm_LBB118_1:
        xor eax, eax
        neg ecx
        sbb eax, eax
        or eax, edx
        pop rbp
        ret
_ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj:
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
        jne cmm_LBB119_5
        test esi, esi
        je cmm_LBB119_3
        movzx eax, word[rdi]
        rol ax, 8
        jmp cmm_LBB119_4
cmm_LBB119_5:
        pop rbp
        jmp _ZN8kiv_tiffL10tiff_dwordEPKhi
cmm_LBB119_3:
        movzx eax, word[rdi]
cmm_LBB119_4:
        movzx eax, ax
        pop rbp
        ret
_ZN8kiv_tiffL9tiff_copyEPhPKhm:
        push rbp
        mov rbp, rsp
        xor eax, eax
cmm_LBB120_1:
        cmp rdx, rax
        je cmm_LBB120_2
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        jmp cmm_LBB120_1
cmm_LBB120_2:
        pop rbp
        ret
_ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj:
        push rbp
        mov rbp, rsp
        mov r8d, dword[rdi + 288]
        cmp r8d, 8
        je cmm_LBB121_6
        cmp r8d, 16
        jne cmm_LBB121_7
        add edx, edx
        cmp dword[rdi + 16], 0
        je cmm_LBB121_4
        movzx eax, byte[rsi + rdx]
        jmp cmm_LBB121_5
cmm_LBB121_6:
        mov eax, edx
        movzx eax, byte[rsi + rax]
        jmp cmm_LBB121_8
cmm_LBB121_7:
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
        jmp cmm_LBB121_8
cmm_LBB121_4:
        movzx eax, byte[rsi + rdx + 1]
cmm_LBB121_5:
        movzx eax, ax
cmm_LBB121_8:
        pop rbp
        ret
_ZN7kiv_xcfL9xcf_dwordEPKh:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
_ZN7kiv_xcfL12xcf_propertyEPNS_6CursorEPjS2_PPKhi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12, rdi
        mov r15, qword[rdi]
        mov r13, qword[rdi + 8]
        mov rdi, r13
        sub rdi, r15
        xor eax, eax
        cmp rdi, 8
        jb cmm_LBB123_15
        lea rdi, [r15 + 8]
        mov qword[r12], rdi
        test r15, r15
        je cmm_LBB123_15
        mov r14d, r8d
        mov qword[rbp - 48], rcx
        mov qword[rbp - 64], rdi
        mov rdi, r15
        mov rbx, rsi
        mov qword[rbp - 56], rdx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbx], eax
        add r15, 4
        mov rdi, r15
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov rdi, qword[rbp - 64]
        mov r15d, eax
        mov rax, qword[rbp - 56]
        mov dword[rax], r15d
        sub r13, rdi
        test r14d, r14d
        je cmm_LBB123_10
        cmp dword[rbx], 1
        jne cmm_LBB123_10
        cmp r13, 4
        jl cmm_LBB123_5
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        lea ecx, [rax - 257]
        cmp ecx, -256
        jb cmm_LBB123_5
        lea ecx, [rax + 4]
        lea eax, [rax + 2*rax]
        add eax, 4
        cmp r15d, ecx
        je cmm_LBB123_9
        cmp r15d, eax
        jne cmm_LBB123_5
cmm_LBB123_9:
        mov rcx, qword[rbp - 56]
        mov dword[rcx], eax
        mov r15d, eax
        mov rdi, qword[rbp - 64]
cmm_LBB123_10:
        mov esi, r15d
        cmp r13, rsi
        jae cmm_LBB123_12
        mov rax, qword[rbp - 48]
        and qword[rax], 0
cmm_LBB123_5:
        xor eax, eax
cmm_LBB123_15:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB123_12:
        lea rcx, [rdi + rsi]
        mov qword[r12], rcx
        mov rcx, qword[rbp - 48]
        mov qword[rcx], rdi
        cmp dword[rbx], 0
        je cmm_LBB123_14
        push 1
        pop rax
        jmp cmm_LBB123_15
cmm_LBB123_14:
        xor eax, eax
        test rsi, rsi
        sete al
        jmp cmm_LBB123_15
_ZN7kiv_xcfL10xcf_stringEPNS_6CursorE:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdi
        mov rdi, qword[rdi]
        mov r12, qword[r14 + 8]
        mov rax, r12
        sub rax, rdi
        xor ebx, ebx
        cmp rax, 4
        jb cmm_LBB124_6
        lea r15, [rdi + 4]
        mov qword[r14], r15
        test rdi, rdi
        je cmm_LBB124_6
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov eax, eax
        sub r12, r15
        cmp r12, rax
        jb cmm_LBB124_6
        lea rcx, [r15 + rax]
        mov qword[r14], rcx
        test rax, rax
        je cmm_LBB124_4
        dec eax
        xor ebx, ebx
        cmp byte[r15 + rax], 0
        sete bl
        jmp cmm_LBB124_6
cmm_LBB124_4:
        push 1
        pop rbx
cmm_LBB124_6:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZN7kiv_xcfL14xcf_read_levelEPKNS_3XcfEjjjjPNS_5LevelE:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        xor r14d, r14d
        cmp esi, 26
        jb cmm_LBB125_19
        mov r13d, edx
        mov ebx, esi
        mov rdx, qword[rdi + 24]
        cmp rdx, rbx
        jbe cmm_LBB125_19
        mov rsi, qword[rdi]
        add rbx, rsi
        lea rdi, [rsi + rdx]
        mov rax, rdi
        sub rax, rbx
        cmp rax, 16
        jb cmm_LBB125_19
        mov r15, r9
        mov r12d, r8d
        mov qword[rbp - 56], rdi
        mov qword[rbp - 48], rsi
        mov qword[rbp - 64], rdx
        mov qword[rbp - 72], rcx
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, r13d
        jne cmm_LBB125_19
        lea rdi, [rbx + 4]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, dword[rbp - 72]
        jne cmm_LBB125_19
        lea rdi, [rbx + 8]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, r12d
        jne cmm_LBB125_19
        add rbx, 12
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, 26
        jb cmm_LBB125_19
        mov r12d, eax
        cmp qword[rbp - 64], r12
        jbe cmm_LBB125_19
        add r12, qword[rbp - 48]
        mov rax, qword[rbp - 56]
        sub rax, r12
        cmp rax, 8
        jb cmm_LBB125_19
        mov rdi, r12
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, r13d
        jne cmm_LBB125_19
        lea rdi, [r12 + 4]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov rcx, qword[rbp - 72]
        cmp eax, ecx
        jne cmm_LBB125_19
        add r12, 8
        add r13d, 63
        shr r13d, 6
        mov dword[r15 + 8], r13d
        add ecx, 63
        shr ecx, 6
        mov dword[r15 + 12], ecx
        imul rcx, r13
        lea rbx, [4*rcx + 4]
        mov rax, qword[rbp - 56]
        sub rax, r12
        cmp rax, rbx
        jae cmm_LBB125_13
        and qword[r15], 0
        jmp cmm_LBB125_19
cmm_LBB125_13:
        mov r13, rcx
        lea rdi, [4*rcx]
        mov qword[r15], r12
        add rdi, r12
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test eax, eax
        jne cmm_LBB125_19
        add rbx, r12
        mov r14, qword[rbp - 48]
        not r14
        add r14, rbx
        xor eax, eax
cmm_LBB125_15:
        mov rbx, rax
        cmp r13, rax
        je cmm_LBB125_18
        mov rdi, r12
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov ecx, eax
        cmp r14, rcx
        jae cmm_LBB125_18
        lea rax, [rbx + 1]
        add r12, 4
        mov r14, rcx
        cmp qword[rbp - 64], rcx
        ja cmm_LBB125_15
cmm_LBB125_18:
        xor r14d, r14d
        cmp rbx, r13
        setae r14b
cmm_LBB125_19:
        mov eax, r14d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZN7kiv_xcfL13xcf_read_tileEPKNS_3XcfEPKNS_5LevelEmjjPh:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], r9
        mov dword[rbp - 44], r8d
        mov dword[rbp - 48], ecx
        mov rbx, rdx
        mov r12, rdi
        mov r15, qword[rsi]
        lea rdi, [r15 + 4*rdx]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov r13d, eax
        lea rdi, [r15 + 4*rbx]
        add rdi, 4
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test eax, eax
        je cmm_LBB126_2
        mov r14d, eax
        jmp cmm_LBB126_3
cmm_LBB126_2:
        mov r14, qword[r12 + 24]
cmm_LBB126_3:
        mov rcx, qword[r12]
        mov r9d, r13d
        add r9, rcx
        add r14, rcx
        cmp dword[r12 + 48], 0
        mov ecx, dword[rbp - 44]
        mov eax, dword[rbp - 48]
        je cmm_LBB126_23
        push 1
        pop rdx
        mov rsi, qword[rbp - 56]
        xor edi, edi
cmm_LBB126_5:
        cmp rdi, rcx
        je cmm_LBB126_6
        mov qword[rbp - 64], rdi
        xor r8d, r8d
cmm_LBB126_8:
        mov r12d, eax
        sub r12d, r8d
        jbe cmm_LBB126_22
        cmp r14, r9
        je cmm_LBB126_10
        test r9, r9
        je cmm_LBB126_10
        lea r11, [r9 + 1]
        movzx r10d, byte[r9]
        lea edi, [r10 - 127]
        cmp dil, 1
        ja cmm_LBB126_15
        mov rdi, r14
        sub rdi, r11
        cmp rdi, 2
        jb cmm_LBB126_10
        movzx edi, word[r9 + 1]
        add r9, 3
        rol di, 8
        movzx ebx, di
        mov r11, r9
        jmp cmm_LBB126_16
cmm_LBB126_15:
        mov edi, 256
        sub edi, r10d
        lea ebx, [r10 + 1]
        test r10b, r10b
        cmovs ebx, edi
cmm_LBB126_16:
        lea edi, [rbx - 1]
        cmp edi, r12d
        jae cmm_LBB126_10
        test r10b, r10b
        mov r12d, ebx
        mov r9, rdx
        cmovs r9, r12
        mov rdi, r14
        sub rdi, r11
        cmp rdi, r9
        jb cmm_LBB126_10
        mov r13d, r8d
        imul r13d, dword[rbp - 44]
        add r13, rsi
        xor edi, edi
cmm_LBB126_19:
        cmp r12, rdi
        je cmm_LBB126_21
        test r10b, r10b
        mov r15d, 0
        cmovs r15, rdi
        mov r15b, byte[r11 + r15]
        mov byte[r13], r15b
        inc rdi
        add r13, rcx
        jmp cmm_LBB126_19
cmm_LBB126_21:
        add r11, r9
        add ebx, r8d
        mov r9, r11
        mov r8d, ebx
        jmp cmm_LBB126_8
cmm_LBB126_22:
        mov rdi, qword[rbp - 64]
        inc rdi
        inc rsi
        jmp cmm_LBB126_5
cmm_LBB126_10:
        xor eax, eax
        jmp cmm_LBB126_24
cmm_LBB126_23:
        mov edx, eax
        imul rcx, rdx
        sub r14, r9
        xor eax, eax
        cmp r14, rcx
        cmovae rax, r9
cmm_LBB126_24:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB126_6:
        mov rax, qword[rbp - 56]
        jmp cmm_LBB126_24
_ZN7kiv_xcfL16xcf_adjust_rangeEjjj:
        mov r8d, edx
        mov eax, edi
        shr eax, 16
        mov r10d, 255
        and eax, r10d
        mov ecx, edi
        shr ecx, 8
        and ecx, r10d
        and r10d, edi
        cmp ecx, r10d
        mov r11d, r10d
        cmovb r11d, ecx
        cmova r10d, ecx
        cmp eax, r11d
        cmovb r11d, eax
        cmp eax, r10d
        cmova r10d, eax
        sub r10d, r11d
        jne cmm_LBB127_1
        shl r8d, 16
        mov r9d, esi
        shl r9d, 8
        or r9d, r8d
        or r9d, esi
        jmp cmm_LBB127_6
cmm_LBB127_1:
        push rbp
        mov rbp, rsp
        push rbx
        sub r8d, esi
        mov ebx, r10d
        shr ebx, 1
        xor r9d, r9d
        xor ecx, ecx
cmm_LBB127_2:
        cmp ecx, 23
        ja cmm_LBB127_3
        mov eax, edi
        shr eax, cl
        movzx eax, al
        sub eax, r11d
        imul eax, r8d
        add eax, ebx
        xor edx, edx
        div r10d
        add eax, esi
        shl eax, cl
        or r9d, eax
        add ecx, 8
        jmp cmm_LBB127_2
cmm_LBB127_3:
        pop rbx
        pop rbp
cmm_LBB127_6:
        mov eax, r9d
        ret
_ZL10img_numberRPKhS0_:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        mov rax, rcx
cmm_LBB128_1:
        cmp rax, rsi
        je cmm_LBB128_2
        movzx edx, byte[rax]
        lea r8d, [rdx - 9]
        cmp r8d, 5
        jae cmm_LBB128_7
cmm_LBB128_14:
        inc rax
        mov qword[rdi], rax
        mov rcx, rax
        jmp cmm_LBB128_1
cmm_LBB128_7:
        cmp edx, 32
        je cmm_LBB128_14
        cmp edx, 35
        jne cmm_LBB128_2
cmm_LBB128_9:
        cmp rax, rsi
        je cmm_LBB128_10
        movzx edx, byte[rax]
        cmp edx, 10
        je cmm_LBB128_1
        cmp edx, 13
        je cmm_LBB128_1
        inc rax
        mov qword[rdi], rax
        mov rcx, rax
        jmp cmm_LBB128_9
cmm_LBB128_10:
        mov rax, rsi
        jmp cmm_LBB128_1
cmm_LBB128_2:
        xor eax, eax
        xor edx, edx
cmm_LBB128_3:
        cmp rcx, rsi
        je cmm_LBB128_18
        movzx r8d, byte[rcx]
        lea r9d, [r8 - 48]
        cmp r9b, 9
        ja cmm_LBB128_15
        imul edx, edx, 10
        lea r8, [rcx + 1]
        mov qword[rdi], r8
        movzx ecx, byte[rcx]
        add edx, ecx
        add edx, -48
        mov rcx, r8
        cmp edx, 65535
        jbe cmm_LBB128_3
        jmp cmm_LBB128_18
cmm_LBB128_15:
        cmp r8d, 32
        ja cmm_LBB128_18
        mov esi, r8d
        mov r8, 4294983168
        bt r8, rsi
        jae cmm_LBB128_18
        inc rcx
        mov qword[rdi], rcx
        mov eax, edx
cmm_LBB128_18:
        pop rbp
        ret
        align 2, 0x90
_ZZL12img_read_pngPKhjENK3$_0clEZL12img_read_pngS0_jE4Pass:
        push rbp
        mov rbp, rsp
        mov eax, esi
        not eax
        shr esi, 16
        movzx ecx, sil
        or eax, -256
        add eax, ecx
        add eax, dword[rdi]
        xor edx, edx
        div ecx
        imul eax, dword[rdi + 4]
        imul eax, dword[rdi + 8]
        add eax, 7
        shr eax, 3
        inc eax
        pop rbp
        ret
        align 2, 0x90
_ZZL8img_wbmpPKhjENK3$_0clEv:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        mov rdx, qword[rdi + 8]
        mov rsi, qword[rdi + 16]
        xor eax, eax
        push 4
        pop rdi
cmm_LBB130_1:
        dec edi
        je cmm_LBB130_2
        mov r8d, dword[rcx]
        cmp r8d, dword[rdx]
        jae cmm_LBB130_2
        mov r9, qword[rsi]
        lea r10d, [r8 + 1]
        mov dword[rcx], r10d
        movzx r8d, byte[r9 + r8]
        shl eax, 7
        mov r9d, r8d
        and r9d, 127
        or eax, r9d
        test r8b, r8b
        js cmm_LBB130_1
        jmp cmm_LBB130_5
cmm_LBB130_2:
        xor eax, eax
cmm_LBB130_5:
        pop rbp
        ret
_ZN7kiv_xbmL4nextEPNS_9xbm_inputE:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov r14, qword[rdi]
        mov r12, qword[rdi + 8]
        lea rax, [r12 - 2]
        mov rcx, 4294983168
cmm_LBB131_1:
        cmp r14, r12
        jae cmm_LBB131_24
        movzx edi, byte[r14]
        cmp rdi, 32
        ja cmm_LBB131_5
        bt rcx, rdi
        jae cmm_LBB131_5
        inc r14
        jmp cmm_LBB131_1
cmm_LBB131_5:
        mov rdx, r12
        sub rdx, r14
        cmp rdx, 2
        jl cmm_LBB131_20
        cmp dil, 47
        jne cmm_LBB131_20
        movzx edx, byte[r14 + 1]
        cmp edx, 47
        je cmm_LBB131_15
        cmp edx, 42
        jne cmm_LBB131_20
        mov rdx, rax
        sub rdx, r14
        add r14, 4
cmm_LBB131_10:
        cmp rdx, 2
        jl cmm_LBB131_14
        cmp byte[r14 - 2], 42
        jne cmm_LBB131_13
        cmp byte[r14 - 1], 47
        je cmm_LBB131_14
cmm_LBB131_13:
        inc r14
        dec rdx
        jmp cmm_LBB131_10
cmm_LBB131_15:
        inc r14
cmm_LBB131_16:
        cmp r14, r12
        jae cmm_LBB131_17
        lea rdx, [r14 + 1]
        cmp byte[r14], 10
        mov r14, rdx
        jne cmm_LBB131_16
        dec rdx
        mov r14, rdx
        jmp cmm_LBB131_1
cmm_LBB131_14:
        cmp rdx, 2
        cmovl r14, r12
        jmp cmm_LBB131_1
cmm_LBB131_17:
        mov r14, r12
        jmp cmm_LBB131_1
cmm_LBB131_20:
        call _ZN7kiv_xbmL7is_nameEj
        test eax, eax
        je cmm_LBB131_24
        lea rcx, [r14 + 1]
cmm_LBB131_22:
        mov r15, rcx
        cmp rcx, r12
        jae cmm_LBB131_25
        movzx edi, byte[r15]
        call _ZN7kiv_xbmL7is_nameEj
        lea rcx, [r15 + 1]
        test eax, eax
        jne cmm_LBB131_22
        jmp cmm_LBB131_25
cmm_LBB131_24:
        cmp r14, r12
        mov r15, r14
        adc r15, 0
cmm_LBB131_25:
        mov qword[rbx], r15
        sub r15d, r14d
        mov rax, r14
        mov edx, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor esi, esi
cmm_LBB132_1:
        cmp rcx, rsi
        je cmm_LBB132_6
        mov al, byte[rdx + rsi]
        test al, al
        je cmm_LBB132_5
        cmp byte[rdi + rsi], al
        jne cmm_LBB132_5
        inc rsi
        jmp cmm_LBB132_1
cmm_LBB132_5:
        xor eax, eax
        cmp ecx, esi
        jne cmm_LBB132_7
cmm_LBB132_6:
        xor eax, eax
        cmp byte[rdx + rcx], 0
        sete al
cmm_LBB132_7:
        pop rbp
        ret
_ZN7kiv_xbmL5fieldENS_9xbm_tokenES0_PKc:
        push rbp
        mov rbp, rsp
        sub esi, ecx
        jbe cmm_LBB133_4
        mov eax, ecx
        xor ecx, ecx
cmm_LBB133_2:
        cmp rax, rcx
        je cmm_LBB133_5
        mov r9b, byte[rdi + rcx]
        lea r10, [rcx + 1]
        cmp r9b, byte[rdx + rcx]
        mov rcx, r10
        je cmm_LBB133_2
cmm_LBB133_4:
        xor eax, eax
        pop rbp
        ret
cmm_LBB133_5:
        add rdi, rax
        mov rdx, r8
        pop rbp
        jmp _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
_ZN7kiv_xbmL6numberENS_9xbm_tokenEj:
        mov ecx, edx
        mov r8d, esi
        add r8, rdi
        push 10
        pop r9
        cmp esi, 2
        jb cmm_LBB134_3
        cmp byte[rdi], 48
        jne cmm_LBB134_3
        mov al, byte[rdi + 1]
        and al, -33
        xor edx, edx
        cmp al, 88
        sete dl
        lea r9d, [8*rdx + 8]
        lea rdi, [rdi + 2*rdx]
cmm_LBB134_3:
        cmp rdi, r8
        je cmm_LBB134_11
        push rbp
        mov rbp, rsp
        xor esi, esi
cmm_LBB134_5:
        cmp rdi, r8
        jae cmm_LBB134_9
        movzx r10d, byte[rdi]
        lea eax, [r10 - 48]
        lea edx, [r10 - 48]
        or r10d, 32
        add r10d, -87
        cmp al, 10
        cmovb r10d, edx
        cmp r10d, r9d
        jae cmm_LBB134_8
        mov eax, ecx
        xor edx, edx
        div r9d
        cmp esi, eax
        ja cmm_LBB134_8
        inc rdi
        imul esi, r9d
        add r10d, esi
        mov esi, r10d
        jmp cmm_LBB134_5
cmm_LBB134_8:
        inc ecx
        mov esi, ecx
cmm_LBB134_9:
        pop rbp
        jmp cmm_LBB134_12
cmm_LBB134_11:
        inc ecx
        mov esi, ecx
cmm_LBB134_12:
        mov eax, esi
        ret
_ZN7kiv_xbmL7is_nameEj:
        push rbp
        mov rbp, rsp
        cmp edi, 95
        sete al
        lea ecx, [rdi - 48]
        cmp ecx, 10
        setb cl
        or edi, 32
        add edi, -97
        cmp edi, 26
        setb dl
        or cl, al
        or cl, dl
        movzx eax, cl
        pop rbp
        ret
cmm_L_str:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
cmm_L_str_1:
        db 67,97,112,116,117,114,101,32,102,97,105,108,101,100,0
cmm_L_str_2:
        db 69,110,116,101,114,32,103,114,97,98,32,47,32,69,115,99,32,99,97,110,99,101,108,0
cmm_L_str_3:
        db 67,97,110,118,97,115,32,101,120,99,101,101,100,115,32,115,99,114,101,101,110,0
cmm_L_str_4:
        db 83,101,108,101,99,116,32,97,32,114,101,103,105,111,110,32,102,105,114,115,116,0
cmm_L_str_5:
        db 67,108,105,112,98,111,97,114,100,32,105,109,97,103,101,32,116,111,111,32,108,97,114,103,101,0
cmm_L_str_6:
        db 78,111,32,99,108,105,112,98,111,97,114,100,32,105,109,97,103,101,0
cmm_L_str_7:
        db 67,111,112,121,32,102,97,105,108,101,100,0
cmm_L_str_8:
        db 67,111,112,105,101,100,0
cmm_L_str_9:
        db 67,111,108,111,114,32,100,105,97,108,111,103,32,117,110,97,118,97,105,108,97,98,108,101,0
cmm_L_str_10:
        db 82,111,116,97,116,105,111,110,32,100,111,101,115,32,110,111,116,32,102,105,116,0
cmm_L_str_11:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,109,97,103,101,0
cmm_L_str_12:
        db 67,97,110,110,111,116,32,111,112,101,110,32,40,50,32,77,80,32,108,105,109,105,116,41,0
cmm_L_str_13:
        db 76,111,97,100,101,100,0
cmm_L_str_14:
        db 69,110,99,111,100,105,110,103,32,102,97,105,108,101,100,0
cmm_L_str_15:
        db 83,97,118,101,100,0
cmm_L_str_16:
        db 83,97,118,101,32,102,97,105,108,101,100,0
cmm_L_str_17:
        db 83,97,118,101,32,100,105,97,108,111,103,32,117,110,97,118,97,105,108,97,98,108,101,0
cmm_L_str_18:
        db 46,112,110,103,0
cmm_L_str_19:
        db 46,98,109,112,0
cmm_L_str_20:
        db 85,115,101,32,46,98,109,112,32,111,114,32,46,112,110,103,0
cmm_L_str_21:
        db 47,116,109,112,48,47,49,0
cmm_L_str_22:
        db 47,116,109,112,48,47,49,47,105,99,111,110,95,0
cmm_L_str_23:
        db 47,105,99,111,110,95,0
cmm_L_str_24:
        db 78,111,32,102,114,101,101,32,105,99,111,110,32,102,105,108,101,110,97,109,101,0
cmm_L_str_25:
        db 73,99,111,110,32,69,100,105,116,111,114,32,48,46,55,48,32,66,101,116,97,0
cmm_L_str_26:
        db 85,110,100,111,0
cmm_L_str_27:
        db 82,101,100,111,0
cmm_L_str_28:
        db 67,108,101,97,114,0
cmm_L_str_29:
        db 84,101,115,116,0
cmm_L_str_30:
        db 83,101,116,32,66,71,82,0
cmm_L_str_31:
        db 90,0
cmm_L_str_32:
        db 89,0
cmm_L_str_33:
        db 67,108,114,0
cmm_L_str_34:
        db 66,71,0
cmm_L_str_35:
        db 67,111,117,110,116,32,99,111,108,111,114,115,0
cmm_L_str_36:
        db 82,101,112,108,97,99,101,32,49,62,50,0
cmm_L_str_37:
        db 82,101,115,105,122,101,0
cmm_L_str_38:
        db 65,114,114,111,119,115,32,47,32,99,108,105,99,107,32,112,114,101,118,105,101,119,0
cmm_L_str_39:
        db 45,0
cmm_L_str_40:
        db 43,0
cmm_L_str_41:
        db 120,32,32,32,0
cmm_L_str_42:
        db 32,120,32,0
cmm_L_str_43:
        db 80,97,116,104,0
cmm_L_str_44:
        db 87,32,120,32,72,0
cmm_L_str_45:
        db 70,52,32,80,97,116,104,0
cmm_L_str_46:
        db 66,97,99,107,103,114,111,117,110,100,32,102,97,105,108,101,100,0
cmm_L_str_47:
        db 66,97,99,107,103,114,111,117,110,100,32,115,101,116,0
cmm_L_str_48:
        db 85,110,105,113,117,101,32,99,111,108,111,114,115,0
cmm_L_str_49:
        db 1 dup 0
cmm_L_str_50:
        db 77,97,120,32,115,105,100,101,32,52,48,57,54,44,32,50,32,77,80,0
cmm_L_str_51:
        db 47,115,121,115,47,105,99,111,110,115,49,56,46,112,110,103,0
        align 16
_ZL12CursorPencil:
        db 0,0,2,0,1,0,32,32,0,0,7,0,7,0,48,1,0,0,22,0,0,0,40,0,0,0,32,0,0,0,64,0,0,0,1,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,255,255,255,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,224,0,0,1,16,0,0,2,8,0,0,4,200,0,0,8,72,0,0,19,16,0,0,39,32,0,0,78,64,0,0,156,128,0,1,57,0,0,2,114,0,0,4,228,0,0,9,200,0,0,19,144,0,0,17,32,0,0,32,64,0,0,80,128,0,0,91,0,0,0,164,0,0,0,152,0,0,0,96,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,31,255,255,254,15,255,255,252,7,255,255,248,7,255,255,240,7,255,255,224,15,255,255,192,31,255,255,128,63,255,255,0,127,255,254,0,255,255,252,1,255,255,248,3,255,255,240,7,255,255,224,15,255,255,224,31,255,255,192,63,255,255,128,127,255,255,128,255,255,255,3,255,255,255,7,255,255,255,159,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255
        align 16
_ZL13CursorPipette:
        db 0,0,2,0,1,0,32,32,2,0,1,0,16,0,48,1,0,0,22,0,0,0,40,0,0,0,32,0,0,0,64,0,0,0,1,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,255,255,255,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,56,0,0,0,68,0,0,0,90,0,0,0,93,0,0,0,46,128,0,0,23,64,0,0,11,168,0,0,5,212,0,0,2,228,0,0,1,66,0,0,0,129,0,0,1,0,128,0,0,192,128,0,0,40,128,0,0,17,0,0,0,14,0,0,0,0,0,0,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,199,255,255,255,131,255,255,255,129,255,255,255,128,255,255,255,192,127,255,255,224,63,255,255,240,23,255,255,248,3,255,255,252,3,255,255,254,1,255,255,255,0,255,255,254,0,127,255,255,0,127,255,255,192,127,255,255,224,255,255,255,241,255,255,255,255,255,255
        align 16
_ZL10CursorFill:
        db 0,0,2,0,1,0,32,32,2,0,3,0,16,0,48,1,0,0,22,0,0,0,40,0,0,0,32,0,0,0,64,0,0,0,1,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,255,255,255,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,48,0,0,0,72,0,0,0,180,0,0,1,26,0,0,2,13,0,0,5,6,128,0,13,131,64,0,18,193,64,0,23,224,128,0,11,241,0,0,5,218,0,0,2,228,0,0,1,88,0,0,0,144,0,0,0,96,0,0,0,0,0,0,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,239,207,255,255,207,135,255,255,207,3,255,255,142,1,255,255,140,0,255,255,136,0,127,255,128,0,63,255,128,0,63,255,128,0,127,255,128,0,255,255,192,1,255,255,224,3,255,255,254,7,255,255,255,15,255,255,255,159,255,255,255,255,255,255
        align 16
_ZL10CursorLine:
        db 0,0,2,0,1,0,32,32,2,0,7,0,7,0,48,1,0,0,22,0,0,0,40,0,0,0,32,0,0,0,64,0,0,0,1,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,255,255,255,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,28,0,0,0,36,0,0,0,72,0,0,0,144,0,0,1,32,0,0,2,64,0,0,4,128,0,0,9,0,0,2,146,0,0,2,164,0,0,2,168,0,0,2,176,0,0,2,128,0,0,126,252,0,0,1,0,0,0,126,252,0,0,2,128,0,0,2,128,0,0,2,128,0,0,2,128,0,0,2,128,0,0,0,0,0,0,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,227,255,255,255,195,255,255,255,135,255,255,255,15,255,255,254,31,255,255,252,63,255,255,248,127,255,255,240,255,255,252,97,255,255,252,67,255,255,252,71,255,255,252,79,255,255,252,127,255,255,128,3,255,255,128,3,255,255,128,3,255,255,252,127,255,255,252,127,255,255,252,127,255,255,252,127,255,255,252,127,255,255,255,255,255,255
        align 16
_ZL15CursorRectangle:
        db 0,0,2,0,1,0,32,32,2,0,7,0,7,0,48,1,0,0,22,0,0,0,40,0,0,0,32,0,0,0,64,0,0,0,1,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,255,255,255,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,63,255,192,0,32,0,64,0,47,255,64,0,40,1,64,0,40,1,64,0,40,1,64,0,40,1,64,0,40,1,64,0,40,1,64,2,168,1,64,2,175,255,64,2,160,0,64,2,191,255,192,2,128,0,0,126,252,0,0,1,0,0,0,126,252,0,0,2,128,0,0,2,128,0,0,2,128,0,0,2,128,0,0,2,128,0,0,0,0,0,0,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,192,0,63,255,192,0,63,255,192,0,63,255,199,254,63,255,199,254,63,255,199,254,63,255,199,254,63,255,199,254,63,255,199,254,63,252,71,254,63,252,64,0,63,252,64,0,63,252,64,0,63,252,127,255,255,128,3,255,255,128,3,255,255,128,3,255,255,252,127,255,255,252,127,255,255,252,127,255,255,252,127,255,255,252,127,255,255,255,255,255,255
        align 16
_ZL9CursorBar:
        db 0,0,2,0,1,0,32,32,2,0,7,0,7,0,48,1,0,0,22,0,0,0,40,0,0,0,32,0,0,0,64,0,0,0,1,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,255,255,255,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,63,255,192,0,32,0,64,0,33,17,64,0,40,136,64,0,36,68,64,0,34,34,64,0,33,17,64,0,40,136,64,0,36,68,64,2,162,34,64,2,169,17,64,2,160,0,64,2,191,255,192,2,128,0,0,126,252,0,0,1,0,0,0,126,252,0,0,2,128,0,0,2,128,0,0,2,128,0,0,2,128,0,0,2,128,0,0,0,0,0,0,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,192,0,63,255,192,0,63,255,204,204,63,255,198,102,63,255,195,51,63,255,201,153,63,255,204,204,63,255,198,102,63,255,195,51,63,252,73,153,63,252,68,204,63,252,64,0,63,252,64,0,63,252,127,255,255,128,3,255,255,128,3,255,255,128,3,255,255,252,127,255,255,252,127,255,255,252,127,255,255,252,127,255,255,252,127,255,255,255,255,255,255
        align 16
_ZL12CursorSelect:
        db 0,0,2,0,1,0,32,32,2,0,7,0,7,0,48,1,0,0,22,0,0,0,40,0,0,0,32,0,0,0,64,0,0,0,1,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,255,255,255,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,63,255,192,0,36,146,64,0,47,255,64,0,56,1,192,0,40,1,64,0,40,1,64,0,56,1,192,0,40,1,64,0,40,1,64,2,184,1,192,2,175,255,64,2,164,146,64,2,191,255,192,2,128,0,0,126,252,0,0,1,0,0,0,126,252,0,0,2,128,0,0,2,128,0,0,2,128,0,0,2,128,0,0,2,128,0,0,0,0,0,0,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,192,0,63,255,192,0,63,255,192,0,63,255,199,254,63,255,199,254,63,255,199,254,63,255,199,254,63,255,199,254,63,255,199,254,63,252,71,254,63,252,64,0,63,252,64,0,63,252,64,0,63,252,127,255,255,128,3,255,255,128,3,255,255,128,3,255,255,252,127,255,255,252,127,255,255,252,127,255,255,252,127,255,255,252,127,255,255,255,255,255,255
cmm_L_str_52:
        db 67,111,108,111,114,68,105,97,108,111,103,95,115,116,97,114,116,0
        align 8
_ZZL11edit_canvasmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_53:
        db 47,70,79,78,84,83,47,67,74,75,49,54,46,82,65,87,0
cmm_L_str_54:
        db 80,97,116,104,83,104,111,119,95,112,114,101,112,97,114,101,0
cmm_L_str_55:
        db 80,97,116,104,83,104,111,119,95,100,114,97,119,0
        align 8
_ZZL13PathShow_drawmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
cmm_L_str_56:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_57:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_58:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_59:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_60:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_61:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_62:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_63:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_64:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
cmm_L_str_65:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
cmm_L_str_66:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
cmm_L_str_67:
        db 67,111,108,111,114,68,105,97,108,111,103,95,105,110,105,116,0
        align 16
_ZN8kiv_tiffL16tiff_ccitt_blackE:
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
_ZN8kiv_tiffL16tiff_ccitt_whiteE:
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
cmm_L_str_68:
        db 47,76,73,66,47,67,78,86,95,71,73,70,46,75,54,52,0
cmm_L_str_69:
        db 47,76,73,66,47,67,78,86,95,74,80,69,71,46,75,54,52,0
cmm_L_str_70:
        db 118,101,114,115,105,111,110,0
cmm_L_str_71:
        db 83,84,65,82,84,0
        align 16
_ZZL12img_read_pngPKhjE6passes:
        db 0
        db 0
        db 1
        db 1
        db 0
        db 0
        db 8
        db 8
        db 4
        db 0
        db 8
        db 8
        db 0
        db 4
        db 4
        db 8
        db 2
        db 0
        db 4
        db 4
        db 0
        db 2
        db 2
        db 4
        db 1
        db 0
        db 2
        db 2
        db 0
        db 1
        db 1
        db 2
cmm_L_str_72:
        db 35,0
cmm_L_str_73:
        db 100,101,102,105,110,101,0
cmm_L_str_74:
        db 95,119,105,100,116,104,0
cmm_L_str_75:
        db 95,104,101,105,103,104,116,0
cmm_L_str_76:
        db 115,116,97,116,105,99,0
cmm_L_str_77:
        db 99,111,110,115,116,0
cmm_L_str_78:
        db 117,110,115,105,103,110,101,100,0
cmm_L_str_79:
        db 115,104,111,114,116,0
cmm_L_str_80:
        db 99,104,97,114,0
cmm_L_str_81:
        db 95,98,105,116,115,0
cmm_L_str_82:
        db 91,0
cmm_L_str_83:
        db 93,0
cmm_L_str_84:
        db 61,0
cmm_L_str_85:
        db 123,0
cmm_L_str_86:
        db 44,0
cmm_L_str_87:
        db 125,0
align 16
cmm_initial:
        align 16
        default_dir = cmm_rw + ($ - cmm_initial)
        db 47,115,121,115,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        align 4
        filter2 = cmm_rw + ($ - cmm_initial)
        dd 80
        db 66,77,80,0,80,78,71,0,80,78,77,0,80,80,77,0,80,71,77,0,71,73,70,0,74,80,71,0,74,80,69,71,0,74,80,69,0,73,67,79,0,67,85,82,0,84,71,65,0,87,66,77,80,0,84,73,70,0,84,73,70,70,0,88,66,77,0,88,67,70,0,90,56,48,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 2 dup 0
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
        align 16
        default_palette = cmm_rw + ($ - cmm_initial)
        dd 3342336
        dd 3348736
        dd 3355392
        dd 1651456
        dd 13056
        dd 13081
        dd 13107
        dd 6451
        dd 51
        dd 1638451
        dd 3342387
        dd 3342361
        dd 0
        dd 6684672
        dd 6697728
        dd 6710784
        dd 3368448
        dd 26112
        dd 26163
        dd 26214
        dd 13158
        dd 102
        dd 3342438
        dd 6684774
        dd 6684723
        dd 2105376
        dd 10027008
        dd 10046464
        dd 10066176
        dd 5019904
        dd 39168
        dd 39244
        dd 39321
        dd 19609
        dd 153
        dd 4980889
        dd 10027161
        dd 10027084
        dd 4210752
        dd 13369344
        dd 13395456
        dd 13421568
        dd 6736896
        dd 52224
        dd 52326
        dd 52428
        dd 26316
        dd 204
        dd 6684876
        dd 13369548
        dd 13369446
        dd 6316128
        dd 16711680
        dd 16744448
        dd 16776960
        dd 8453888
        dd 65280
        dd 65408
        dd 65535
        dd 33023
        dd 255
        dd 8323327
        dd 16711935
        dd 16711807
        dd 8421504
        dd 16724787
        dd 16750899
        dd 16777011
        dd 10092339
        dd 3407667
        dd 3407769
        dd 3407871
        dd 3381759
        dd 3355647
        dd 10040319
        dd 16724991
        dd 16724889
        dd 10526880
        dd 16737894
        dd 16757350
        dd 16777062
        dd 11730790
        dd 6750054
        dd 6750130
        dd 6750207
        dd 6730495
        dd 6711039
        dd 11691775
        dd 16738047
        dd 16737970
        dd 12632256
        dd 16751001
        dd 16764057
        dd 16777113
        dd 13434777
        dd 10092441
        dd 10092492
        dd 10092543
        dd 10079487
        dd 10066431
        dd 13408767
        dd 16751103
        dd 16751052
        dd 14737632
        dd 16764108
        dd 16770508
        dd 16777164
        dd 15073228
        dd 13434828
        dd 13434853
        dd 13434879
        dd 13428223
        dd 13421823
        dd 15060223
        dd 16764159
        dd 16764133
        dd 16777215
        align 16
        last_used_colors = cmm_rw + ($ - cmm_initial)
        dd 16777215
        dd 16777215
        dd 16777215
        dd 16777215
        dd 16777215
        dd 16777215
        dd 16777215
        dd 16777215
        dd 16777215
        dd 16777215
        dd 16777215
        dd 16777215
        dd 16777215
        align 4
        zoom = cmm_rw + ($ - cmm_initial)
        dd 11
        align 4
        color2 = cmm_rw + ($ - cmm_initial)
        dd 12569298
        align 4
        active_cursor = cmm_rw + ($ - cmm_initial)
        dd 4294967295
        align 4
        preferred_zoom = cmm_rw + ($ - cmm_initial)
        dd 11
        align 16
        path = cmm_rw + ($ - cmm_initial)
        db 47,87,82,73,84,69,46,66,77,80,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        align 8
        entry = cmm_rw + ($ - cmm_initial)
        dd 0
        dd 380
        dd 0
        dd 16777215
        dd 9744078
        dd 8421504
        dd 8421504
        dd 0
        dd 4095
        db 4 dup 0
        dq input_text
        dq 0
        dd 81922
        dd 0
        dd 0
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        align 16
        top_x = cmm_rw + ($ - cmm_initial)
        dd 7
        dd 38
        dd 69
        dd 113
        dd 144
        dd 175
        dd 206
        dd 250
        dd 281
        dd 312
        dd 343
        dd 387
        align 16
        top_icons = cmm_rw + ($ - cmm_initial)
        dd 2
        dd 0
        dd 5
        dd 30
        dd 31
        dd 32
        dd 33
        dd 34
        dd 35
        dd 37
        dd 36
        dd 46
        align 16
        tool_keys = cmm_rw + ($ - cmm_initial)
        dd 25
        dd 23
        dd 33
        dd 38
        dd 19
        dd 48
        dd 31
        dd 16
        align 8
        save_dialog = cmm_rw + ($ - cmm_initial)
        dd 1
        db 4 dup 0
        dq pr_inf
        dq _ZL23communication_area_name
        dq 0
        db 16 dup 0
        dq default_dir
        dq _ZL16open_dialog_path
        dq _Z11draw_windowv
        dd 0
        db 4 dup 0
        dq save_path
        dq 4096
        db 16 dup 0
        dq 0
        dw 420
        dw 200
        dw 320
        dw 120
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
rgb:
        rb 3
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
view_x:
        dd 0
        align 4
view_y:
        dd 0
        align 4
visible_w:
        dd 0
        align 4
visible_h:
        dd 0
        align 4
preview_scale:
        dd 0
        align 4
w:
        dd 0
        align 4
h:
        dd 0
        align 4
canvas_x:
        dd 0
        align 4
canvas_y:
        dd 0
        align 4
tool:
        dd 0
        align 4
start_x:
        dd 0
        align 4
start_y:
        dd 0
        align 4
end_x:
        dd 0
        align 4
end_y:
        dd 0
        align 4
dragging:
        dd 0
        align 4
selected:
        dd 0
        align 8
selection_base:
        dq 0
        align 4
color1:
        dd 0
        align 4
ink:
        dd 0
        align 8
message:
        dq 0
        align 8
picture:
        dq 0
        align 16
history:
        rb 192
        align 16
future:
        rb 192
        align 4
past_count:
        dd 0
        align 4
future_count:
        dd 0
        align 8
pixels:
        dq 0
        align 8
screen_copy:
        dq 0
        align 8
capture_rgb:
        dq 0
        align 4
previous_tool:
        dd 0
capture_valid:
        db 0
        align 8
_ZL5mouse:
        rb 88
        align 16
linear_gradient:
        rb 936
        align 4
gradient_marker:
        dd 0
        align 8
picker:
        rb 72
        align 4
_ZL2sc:
        rb 40
        align 16
cursors:
        rb 56
        align 4
editing:
        dd 0
        align 4
testing:
        dd 0
        align 4
sidebar:
        dd 0
        align 4
area_w:
        dd 0
        align 4
area_h:
        dd 0
        align 4
Form:
        rb 20
        align 8
icons18:
        rb 80
        align 16
input_text:
        rb 4096
        align 16
info:
        rb 96
        align 4
grab_x:
        dd 0
        align 4
grab_y:
        dd 0
        align 4
source_x:
        dd 0
        align 4
source_y:
        dd 0
cut_source:
        db 0
        align 16
save_path:
        rb 4096
        align 4
_ZL11key_editbox:
        rb 4
        align 16
_ZL5param:
        rb 4096
        align 4
_ZL9cmm_dirty:
        rb 1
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
_ZZL17ColorDialog_startmE5start:
        rb 8
        align 8
_ZL8cmm_proc:
        rb 9384
        align 1
_ZZL4itoaiE3buf:
        rb 12
        align 4
_ZL9cmm_count:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 4
_ZL12cmm_min_size:
        rb 1
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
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
_ZZL16PathShow_preparemE7prepare:
        rb 8
        align 8
_ZZL13PathShow_drawmE4draw:
        rb 8
        align 8
_ZL7cmm_key:
        rb 8
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 8
_ZZL16ColorDialog_initmE4init:
        rb 8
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
