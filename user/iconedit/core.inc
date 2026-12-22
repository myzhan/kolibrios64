; Generated native x86-64 assembly.
        align 2, 0x90
_ZN12libimg_image8set_varsEv:
        push rbp
        mov rbp, rsp
        mov rsi, qword[rdi + 72]
        test rsi, rsi
        je cmm_LBB0_2
        push 80
        pop rcx
        rep movsb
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
        push 80
        pop rcx
        mov rdi, rbx
        mov rsi, r12
        rep movsb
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
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov ebx, dword[_ZL2sc+20]
        mov r15d, dword[frame_w]
        test r15d, r15d
        je cmm_LBB7_2
        mov r12d, dword[frame_h]
        jmp cmm_LBB7_7
cmm_LBB7_2:
        cmp byte[_ZL12cmm_min_size], 1
        jne cmm_LBB7_54
        mov edi, 361200
        call _ZL18cmm_reserve_canvasl
        test eax, eax
        je cmm_LBB7_54
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 33817276
        mov ecx, 6553700
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB7_54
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
        js cmm_LBB7_54
        push 100
        pop rax
        mov dword[_ZL8cmm_left], eax
        mov dword[_ZL7cmm_top], eax
        mov dword[frame_w], 700
        mov dword[frame_h], 516
        mov r15d, 700
        mov r12d, 516
cmm_LBB7_7:
        lea rdx, [cmm_L_str_17]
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
        js cmm_LBB7_8
        mov rbx, rax
        movsx eax, bx
        mov dword[_ZL8cmm_left], eax
        sar ebx, 16
        call cmm_workarea
        shr rax, 32
        sub ebx, eax
        mov dword[_ZL7cmm_top], ebx
        jmp cmm_LBB7_10
cmm_LBB7_8:
        mov ebx, dword[_ZL7cmm_top]
cmm_LBB7_10:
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
cmm_LBB7_11:
        cmp r15, 48
        je cmm_LBB7_12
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
        jmp cmm_LBB7_11
cmm_LBB7_12:
        cmp dword[Form+12], 691
        jle cmm_LBB7_14
        lea r8, [cmm_L_str_18]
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
        lea r8, [cmm_L_str_19]
        push 23
        pop rdi
        mov esi, 476
        mov edx, ebx
        mov ecx, r14d
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_20]
        push 21
        pop rdi
        push 46
        pop r14
        mov esi, 524
        mov edx, ebx
        mov ecx, r14d
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_21]
        push 24
        pop rdi
        mov esi, 575
        mov edx, ebx
        mov ecx, r14d
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_22]
        push 25
        pop rdi
        push 61
        pop rcx
        mov esi, 626
        mov edx, ebx
        jmp cmm_LBB7_15
cmm_LBB7_14:
        lea r8, [cmm_L_str_23]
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
        lea r8, [cmm_L_str_24]
        push 23
        pop rdi
        mov esi, 438
        mov edx, ebx
        mov ecx, r14d
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_25]
        push 21
        pop rdi
        push 28
        pop r14
        mov esi, 458
        mov edx, ebx
        mov ecx, r14d
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_21]
        push 24
        pop rdi
        push 36
        pop rcx
        mov esi, 488
        mov edx, ebx
        call _Z12label_buttoniiiiPKc
        lea r8, [cmm_L_str_26]
        push 25
        pop rdi
        mov esi, 526
        mov edx, ebx
        mov ecx, r14d
cmm_LBB7_15:
        call _Z12label_buttoniiiiPKc
        xor r15d, r15d
        push 40
        pop rbx
        push 4
        pop r14
cmm_LBB7_16:
        cmp ebx, 264
        je cmm_LBB7_17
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
        jmp cmm_LBB7_16
cmm_LBB7_17:
        mov edx, dword[area_w]
        mov ecx, dword[area_h]
        push 34
        pop rdi
        push 32
        pop rsi
        mov r8d, 12632256
        call _ZL7DrawBariiiij
        mov ecx, dword[preferred_zoom]
        mov edi, dword[area_w]
        lea eax, [rdi - 2]
        mov r8d, dword[w]
        cdq
        idiv r8d
        mov r9d, eax
        mov esi, dword[area_h]
        lea eax, [rsi - 2]
        mov r10d, dword[h]
        cdq
        idiv r10d
        cmp r9d, eax
        cmovge r9d, eax
        cmp ecx, r9d
        cmovl r9d, ecx
        push 2
        pop r11
        cmp r9d, r11d
        push 1
        pop rcx
        cmovge ecx, r9d
        mov dword[zoom], ecx
        imul r8d, ecx
        sub edi, r8d
        mov eax, edi
        cdq
        idiv r11d
        mov edi, eax
        lea eax, [rdi + 34]
        mov dword[canvas_x], eax
        imul ecx, r10d
        sub esi, ecx
        mov eax, esi
        cdq
        idiv r11d
        lea edx, [rax + 32]
        mov dword[canvas_y], edx
        add edi, 33
        lea esi, [rax + 31]
        inc r8d
        inc ecx
        mov edx, r8d
        mov r8d, 8421504
        call _ZL13DrawRectangleiiiij
        mov ebx, dword[zoom]
        xor eax, eax
        cmp ebx, 5
        setge al
        sub ebx, eax
        xor r14d, r14d
cmm_LBB7_18:
        cmp r14d, dword[h]
        jge cmm_LBB7_23
        xor r15d, r15d
cmm_LBB7_20:
        mov eax, dword[w]
        cmp r15d, eax
        jge cmm_LBB7_21
        mov esi, dword[zoom]
        mov edi, esi
        imul edi, r15d
        add edi, dword[canvas_x]
        imul esi, r14d
        add esi, dword[canvas_y]
        mov rcx, qword[pixels]
        imul eax, r14d
        add eax, r15d
        cdqe
        mov r8d, dword[rcx + 4*rax]
        mov edx, ebx
        mov ecx, ebx
        call _ZL7DrawBariiiij
        inc r15d
        jmp cmm_LBB7_20
cmm_LBB7_21:
        inc r14d
        jmp cmm_LBB7_18
cmm_LBB7_23:
        cmp dword[selected], 0
        je cmm_LBB7_25
        mov eax, dword[start_x]
        mov edx, dword[end_x]
        mov r8d, eax
        sub r8d, edx
        mov edi, edx
        cmovl edi, eax
        mov r9d, dword[start_y]
        mov ecx, dword[end_y]
        mov r10d, r9d
        sub r10d, ecx
        mov esi, ecx
        cmovl esi, r9d
        mov r11d, dword[zoom]
        imul edi, r11d
        add edi, dword[canvas_x]
        imul esi, r11d
        add esi, dword[canvas_y]
        sub edx, eax
        cmovl edx, r8d
        inc edx
        imul edx, r11d
        dec edx
        sub ecx, r9d
        cmovl ecx, r10d
        inc ecx
        imul ecx, r11d
        dec ecx
        mov r8d, 16744448
        call _ZL13DrawRectangleiiiij
cmm_LBB7_25:
        mov edi, dword[sidebar]
        mov esi, dword[color1]
        call _Z6swatchij
        mov edi, dword[sidebar]
        add edi, 117
        mov esi, dword[color2]
        call _Z6swatchij
        xor r14d, r14d
        push 72
        pop r15
        push 1
        pop rbx
        push 25
        pop r12
cmm_LBB7_26:
        cmp r14d, 234
        je cmm_LBB7_27
        mov r13d, dword[sidebar]
        add r13d, r14d
        mov edi, r14d
        call _Z8gradienti
        mov edi, r13d
        mov esi, r15d
        mov edx, ebx
        mov ecx, r12d
        mov r8d, eax
        call _ZL7DrawBariiiij
        inc r14d
        jmp cmm_LBB7_26
cmm_LBB7_27:
        lea r12, [last_used_colors]
        xor r13d, r13d
        push 107
        pop r14
        push 17
        pop r15
cmm_LBB7_28:
        cmp r13, 234
        je cmm_LBB7_29
        mov edi, dword[sidebar]
        add edi, r13d
        mov r8d, dword[r12]
        mov esi, r14d
        mov edx, r15d
        mov ecx, r15d
        call _ZL7DrawBariiiij
        add r13, 18
        add r12, 4
        jmp cmm_LBB7_28
cmm_LBB7_29:
        xor r12d, r12d
        lea r13, [default_palette]
        push 17
        pop r14
        xor r15d, r15d
cmm_LBB7_30:
        mov eax, r15d
        xor edx, edx
        push 13
        pop rcx
        div ecx
        mov edx, dword[sidebar]
        cmp r15, 117
        je cmm_LBB7_31
        imul eax, eax, 234
        mov ecx, r12d
        sub ecx, eax
        add edx, ecx
        movzx eax, r15b
        mov cl, 13
        div cl
        movzx eax, al
        imul esi, eax, 18
        add esi, 135
        mov r8d, dword[r13]
        mov edi, edx
        mov edx, r14d
        mov ecx, r14d
        call _ZL7DrawBariiiij
        inc r15
        add r12d, 18
        add r13, 4
        jmp cmm_LBB7_30
cmm_LBB7_31:
        lea r8, [cmm_L_str_27]
        push 29
        pop rdi
        push 88
        pop rcx
        mov esi, edx
        mov edx, 306
        call _Z12label_buttoniiiiPKc
        mov esi, dword[sidebar]
        add esi, 93
        lea r8, [cmm_L_str_28]
        push 40
        pop rdi
        push 78
        pop rcx
        mov edx, 306
        call _Z12label_buttoniiiiPKc
        mov esi, 176
        add esi, dword[sidebar]
        lea r8, [cmm_L_str_29]
        push 28
        pop rdi
        push 58
        pop rcx
        mov edx, 306
        call _Z12label_buttoniiiiPKc
        mov edi, dword[Form+16]
        lea r9d, [rdi - 374]
        mov r8d, dword[w]
        lea eax, [r8 + 219]
        mov ecx, 220
        cdq
        idiv ecx
        mov ecx, eax
        mov esi, dword[h]
        lea eax, [rdi + rsi]
        add eax, -375
        cdq
        idiv r9d
        cmp ecx, eax
        cmovg eax, ecx
        cmp eax, 2
        cmovge ebx, eax
        xor r14d, r14d
cmm_LBB7_32:
        cmp r14d, esi
        jge cmm_LBB7_36
        xor r15d, r15d
cmm_LBB7_34:
        cmp r15d, r8d
        jge cmm_LBB7_35
        mov ecx, dword[sidebar]
        mov eax, r15d
        xor edx, edx
        div ebx
        lea edi, [rcx + rax]
        add edi, 6
        mov eax, r14d
        xor edx, edx
        div ebx
        lea esi, [rax + 340]
        mov rax, qword[pixels]
        imul r8d, r14d
        add r8d, r15d
        movsxd rcx, r8d
        mov edx, dword[rax + 4*rcx]
        call _ZL8PutPixeliij
        add r15d, ebx
        mov r8d, dword[w]
        jmp cmm_LBB7_34
cmm_LBB7_35:
        add r14d, ebx
        mov esi, dword[h]
        jmp cmm_LBB7_32
cmm_LBB7_36:
        mov edx, dword[Form+16]
        add edx, -29
        lea r8, [cmm_L_str_30]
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
        lea r8, [cmm_L_str_31]
        push 27
        pop rdi
        push 62
        pop rsi
        mov ecx, ebx
        call _Z12label_buttoniiiiPKc
        mov edi, dword[zoom]
        call _ZL4itoai
        lea r14, [rbp - 128]
        push 64
        pop r15
        xor r12d, r12d
        mov rdi, r14
        mov rsi, r15
        mov rdx, rax
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_32]
        push 1
        pop rbx
        mov rdi, r14
        mov rsi, r15
        mov ecx, ebx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, dword[w]
        call _ZL4itoai
        mov rdi, r14
        mov rsi, r15
        mov rdx, rax
        mov ecx, ebx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_33]
        mov rdi, r14
        mov rsi, r15
        mov ecx, ebx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, dword[h]
        call _ZL4itoai
        mov rdi, r14
        mov rsi, r15
        mov rdx, rax
        mov ecx, ebx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov esi, dword[Form+16]
        add esi, -23
        mov ecx, dword[_ZL2sc+32]
        push 92
        pop rdi
        mov edx, 128
        mov r8, r14
        call _ZL9WriteTextiiijm
        mov esi, dword[Form+16]
        add esi, -23
        mov ecx, dword[_ZL2sc+32]
        mov eax, dword[editing]
        cmp eax, 1
        je cmm_LBB7_37
        cmp eax, 2
        jne cmm_LBB7_40
        lea r8, [cmm_L_str_35]
        jmp cmm_LBB7_42
cmm_LBB7_37:
        lea r8, [cmm_L_str_34]
        jmp cmm_LBB7_42
cmm_LBB7_40:
        mov rax, qword[message]
        test rax, rax
        lea r8, [cmm_L_str_36]
        cmovne r8, rax
cmm_LBB7_42:
        mov edi, 199
        mov edx, 128
        call _ZL9WriteTextiiijPKc
        lea rax, [info]
        cmp byte[info], 0
        lea rcx, [path]
        cmovne rcx, rax
        cmp dword[editing], 0
        lea r14, [input_text]
        cmove r14, rcx
        mov rdi, r14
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
        sub edi, eax
        cmovg r12d, edi
        movsxd r8, r12d
        add r8, r14
        mov edi, 380
        mov edx, 128
        call _ZL9WriteTextiiijPKc
        cmp dword[testing], 0
        je cmm_LBB7_53
        mov eax, dword[area_w]
        add eax, -20
        cdq
        push 2
        pop r10
        idiv r10d
        mov r15d, eax
        mov r8d, dword[w]
        lea eax, [r8 + r15]
        dec eax
        cdq
        idiv r15d
        mov r9d, eax
        mov edi, dword[h]
        mov esi, dword[area_h]
        lea eax, [rdi + rsi]
        add eax, -21
        lea ecx, [rsi - 20]
        cdq
        idiv ecx
        cmp r9d, eax
        cmovg eax, r9d
        cmp eax, r10d
        cmovge ebx, eax
        mov eax, r8d
        cdq
        idiv ebx
        mov edx, r15d
        sub edx, eax
        mov eax, edx
        cdq
        idiv r10d
        add eax, 44
        mov dword[rbp - 44], eax
        mov eax, edi
        cdq
        idiv ebx
        sub esi, eax
        mov eax, esi
        cdq
        idiv r10d
        mov r12d, eax
        add r12d, 32
        push 44
        pop rdi
        push 42
        pop r14
        mov esi, r14d
        mov edx, r15d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea edi, [r15 + 44]
        mov ecx, dword[area_h]
        add ecx, -20
        mov esi, r14d
        mov qword[rbp - 56], r15
        mov edx, r15d
        mov r8d, 2105376
        call _ZL7DrawBariiiij
        xor eax, eax
cmm_LBB7_44:
        cmp eax, 2
        je cmm_LBB7_53
        mov dword[rbp - 48], eax
        mov r15d, eax
        imul r15d, dword[rbp - 56]
        add r15d, dword[rbp - 44]
        xor r13d, r13d
cmm_LBB7_46:
        cmp r13d, dword[h]
        jge cmm_LBB7_60
        xor r14d, r14d
        mov eax, dword[w]
cmm_LBB7_48:
        cmp r14d, eax
        jge cmm_LBB7_49
        mov rcx, qword[pixels]
        mov edx, r13d
        imul edx, eax
        add edx, r14d
        movsxd rdx, edx
        mov ecx, dword[rcx + 4*rdx]
        cmp ecx, 12569298
        je cmm_LBB7_52
        mov eax, r14d
        xor edx, edx
        div ebx
        lea edi, [rax + r15]
        mov eax, r13d
        xor edx, edx
        div ebx
        lea esi, [rax + r12]
        mov edx, ecx
        call _ZL8PutPixeliij
        mov eax, dword[w]
cmm_LBB7_52:
        add r14d, ebx
        jmp cmm_LBB7_48
cmm_LBB7_49:
        add r13d, ebx
        jmp cmm_LBB7_46
cmm_LBB7_60:
        mov eax, dword[rbp - 48]
        inc eax
        jmp cmm_LBB7_44
cmm_LBB7_53:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB7_54:
        call _ZL11ExitProcessv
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
        mov qword[picture], rdi
        mov eax, dword[rdi + 4]
        mov dword[w], eax
        mov eax, dword[rdi + 8]
        mov dword[h], eax
        mov rax, qword[rdi + 40]
        and dword[dragging], 0
        mov qword[pixels], rax
        and dword[selected], 0
        pop rbp
        ret
_Z4pushPmPim:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r15, rsi
        mov r14, rdi
        mov eax, dword[rsi]
        cmp eax, 24
        jne cmm_LBB13_4
        mov rdi, qword[r14]
        call _ZL11img_destroym
        push 1
        pop rax
cmm_LBB13_2:
        cmp rax, 24
        je cmm_LBB13_3
        mov rcx, qword[r14 + 8*rax]
        mov qword[r14 + 8*rax - 8], rcx
        inc rax
        jmp cmm_LBB13_2
cmm_LBB13_3:
        mov eax, dword[r15]
        dec eax
cmm_LBB13_4:
        lea ecx, [rax + 1]
        mov dword[r15], ecx
        cdqe
        mov qword[r14 + 8*rax], rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z13replace_imagem:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov rdx, qword[picture]
        test rdx, rdx
        je cmm_LBB14_2
        lea rdi, [history]
        lea rsi, [past_count]
        call _Z4pushPmPim
cmm_LBB14_2:
        lea r14, [future]
cmm_LBB14_3:
        movsxd rax, dword[future_count]
        test rax, rax
        je cmm_LBB14_5
        lea rcx, [rax - 1]
        mov dword[future_count], ecx
        mov rdi, qword[r14 + 8*rax - 8]
        call _ZL11img_destroym
        jmp cmm_LBB14_3
cmm_LBB14_5:
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _Z5adoptm
_Z8snapshotv:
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
        je cmm_LBB15_1
        mov rdi, qword[rbx + 40]
        mov rsi, qword[pixels]
        mov edx, dword[w]
        imul edx, dword[h]
        shl edx, 2
        call _ZL6memmovmmj
        mov rdi, rbx
        call _Z13replace_imagem
        jmp cmm_LBB15_3
cmm_LBB15_1:
        lea rax, [cmm_L_str]
        mov qword[message], rax
cmm_LBB15_3:
        test rbx, rbx
        setne al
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
        mov ebx, edx
        mov r15d, edi
        mov eax, -65536
        lea ecx, [r15 + rax]
        mov edx, -65535
        cmp ecx, edx
        setb cl
        add eax, esi
        cmp eax, edx
        setb al
        or al, cl
        jne cmm_LBB16_14
        mov r14d, esi
        cmp ebx, 6
        je cmm_LBB16_8
        mov r13d, r14d
        imul r13d, r15d
        cmp ebx, 3
        je cmm_LBB16_5
        cmp ebx, 2
        jne cmm_LBB16_9
        push 3
        jmp cmm_LBB16_6
cmm_LBB16_5:
        push 4
cmm_LBB16_6:
        pop rax
        imul r13, rax
        xor edx, edx
        jmp cmm_LBB16_10
cmm_LBB16_8:
        lea eax, [r15 + 7]
        shr eax, 3
        imul eax, r14d
        lea r13d, [r14 + 7]
        shr r13d, 3
        imul r13d, r15d
        cmp eax, r13d
        cmova r13d, eax
        add r13d, 8
        mov dl, 1
        jmp cmm_LBB16_10
cmm_LBB16_9:
        cmp ebx, 7
        setne al
        test r13d, r13d
        sete cl
        xor edx, edx
        or cl, al
        jne cmm_LBB16_14
cmm_LBB16_10:
        mov qword[rbp - 48], rdx
        lea r12, [r13 + 80]
        mov rdi, r12
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB16_14
        xor ecx, ecx
        mov rdx, qword[rbp - 48]
cmm_LBB16_12:
        cmp r12, rcx
        je cmm_LBB16_15
        mov byte[rax + rcx], 0
        inc rcx
        jmp cmm_LBB16_12
cmm_LBB16_14:
        xor eax, eax
        jmp cmm_LBB16_18
cmm_LBB16_15:
        mov dword[rax + 4], r15d
        mov dword[rax + 8], r14d
        mov dword[rax + 32], ebx
        lea rcx, [rax + 80]
        mov qword[rax + 40], rcx
        test dl, dl
        je cmm_LBB16_17
        add rcx, r13
        add rcx, -8
        mov qword[rax + 48], rcx
        or dword[rax + r13 + 76], -1
cmm_LBB16_17:
        mov qword[rax + 72], rax
cmm_LBB16_18:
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
        jbe cmm_LBB17_1
        mov rdx, rcx
cmm_LBB17_5:
        sub rdx, 1
        jb cmm_LBB17_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB17_5
cmm_LBB17_1:
        xor edx, edx
cmm_LBB17_2:
        cmp rcx, rdx
        je cmm_LBB17_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB17_2
cmm_LBB17_7:
        pop rbp
        ret
_Z4undob:
        push rbp
        mov rbp, rsp
        test edi, edi
        je cmm_LBB18_3
        cmp dword[future_count], 0
        je cmm_LBB18_3
        mov rdx, qword[picture]
        lea rdi, [history]
        lea rsi, [past_count]
        call _Z4pushPmPim
        lea rax, [future]
        lea rcx, [future_count]
        jmp cmm_LBB18_6
cmm_LBB18_3:
        test dil, dil
        jne cmm_LBB18_7
        cmp dword[past_count], 0
        je cmm_LBB18_7
        mov rdx, qword[picture]
        lea rdi, [future]
        lea rsi, [future_count]
        call _Z4pushPmPim
        lea rax, [history]
        lea rcx, [past_count]
cmm_LBB18_6:
        movsxd rdx, dword[rcx]
        lea rsi, [rdx - 1]
        mov dword[rcx], esi
        mov rdi, qword[rax + 8*rdx - 8]
        pop rbp
        jmp _Z5adoptm
cmm_LBB18_7:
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
        je cmm_LBB19_11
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
cmm_LBB19_2:
        cmp r9, r14
        je cmm_LBB19_12
        mov r10, qword[pixels]
        xor r11d, r11d
cmm_LBB19_4:
        cmp rdx, r11
        je cmm_LBB19_5
        mov r12, r8
        test bl, bl
        je cmm_LBB19_10
        movsxd r15, dword[w]
        mov r12, r8
        cmp r11, r15
        jge cmm_LBB19_10
        movsxd r13, dword[h]
        mov r12, r8
        cmp r9, r13
        jge cmm_LBB19_10
        imul r15, rcx
        add r15, r10
        mov r12, r15
cmm_LBB19_10:
        mov r15d, dword[r12]
        mov dword[rsi + 4*r11], r15d
        inc r11
        add r10, 4
        jmp cmm_LBB19_4
cmm_LBB19_5:
        inc r9
        add rsi, rdi
        add rcx, 4
        jmp cmm_LBB19_2
cmm_LBB19_12:
        mov rdi, rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z13replace_imagem
cmm_LBB19_11:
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
        je cmm_LBB20_7
        movsxd rax, dword[past_count]
        lea rcx, [history]
        mov rax, qword[rcx + 8*rax - 8]
        mov rsi, qword[rax + 40]
        neg r14d
        xor edi, edi
cmm_LBB20_2:
        cmp edi, dword[h]
        jge cmm_LBB20_7
        mov r8d, edi
        sub r8d, ebx
        xor r9d, r9d
        mov r10, qword[pixels]
cmm_LBB20_4:
        mov r11d, dword[w]
        cmp r9d, r11d
        jge cmm_LBB20_5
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
        jmp cmm_LBB20_4
cmm_LBB20_5:
        inc edi
        jmp cmm_LBB20_2
cmm_LBB20_7:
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
        mov eax, edi
        sub eax, edx
        cmovl eax, r8d
        mov r9d, ecx
        sub r9d, esi
        mov r8d, esi
        sub r8d, ecx
        cmovl r8d, r9d
        mov r9d, r8d
        neg r9d
        mov r11d, eax
        sub r11d, r8d
        mov r10, qword[pixels]
        mov ebx, dword[ink]
        xor r14d, r14d
cmm_LBB21_1:
        mov r15d, dword[w]
        imul r15d, esi
        add r15d, edi
        movsxd r15, r15d
        mov dword[r10 + 4*r15], ebx
        cmp esi, ecx
        jne cmm_LBB21_4
        cmp edi, edx
        je cmm_LBB21_3
cmm_LBB21_4:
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
        jmp cmm_LBB21_1
cmm_LBB21_3:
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
        je cmm_LBB22_6
        mov ebx, esi
        mov r14d, edi
        imul eax, dword[h]
        shl eax, 2
        movsxd rdi, eax
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB22_2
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
cmm_LBB22_4:
        movsxd rax, r11d
        cmp r9, rax
        jge cmm_LBB22_5
        mov esi, dword[rcx + 4*r9]
        xor ebx, ebx
cmm_LBB22_8:
        cmp ebx, 4
        je cmm_LBB22_9
        test ebx, ebx
        je cmm_LBB22_11
        mov r14d, dword[w]
        cmp ebx, 1
        jne cmm_LBB22_14
        mov eax, esi
        cdq
        idiv r14d
        lea eax, [r14 - 1]
        mov r12b, 1
        mov r13d, r8d
        cmp edx, eax
        jne cmm_LBB22_16
        jmp cmm_LBB22_20
cmm_LBB22_11:
        mov r14d, dword[w]
        mov eax, esi
        cdq
        idiv r14d
        test edx, edx
        je cmm_LBB22_20
        xor r12d, r12d
        mov r13d, r10d
        jmp cmm_LBB22_16
cmm_LBB22_14:
        xor r12d, r12d
        mov r13d, r8d
cmm_LBB22_16:
        mov eax, r14d
        neg eax
        cmp ebx, 2
        cmovne eax, r14d
        test r12b, r12b
        cmovne eax, r13d
        test ebx, ebx
        cmove eax, r13d
        add eax, esi
        js cmm_LBB22_20
        imul r14d, dword[h]
        cmp eax, r14d
        jge cmm_LBB22_20
        mov edx, eax
        cmp dword[rdi + 4*rdx], r15d
        jne cmm_LBB22_20
        mov r14d, dword[ink]
        mov dword[rdi + 4*rdx], r14d
        movsxd rdx, r11d
        inc r11d
        mov dword[rcx + 4*rdx], eax
cmm_LBB22_20:
        inc ebx
        jmp cmm_LBB22_8
cmm_LBB22_9:
        inc r9
        jmp cmm_LBB22_4
cmm_LBB22_5:
        mov eax, dword[rcx - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rax]
        mov qword[rcx], rsi
        mov qword[rdx + 8*rax], rcx
        jmp cmm_LBB22_6
cmm_LBB22_2:
        lea rax, [cmm_L_str]
        mov qword[message], rax
cmm_LBB22_6:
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
cmm_LBB23_1:
        cmp rcx, rdi
        jae cmm_LBB23_4
        cmp ebx, 22
        je cmm_LBB23_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB23_1
cmm_LBB23_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB23_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB23_11
cmm_LBB23_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB23_7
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
        js cmm_LBB23_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB23_10
cmm_LBB23_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB23_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB23_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB23_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB23_11
_Z5shapeii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
        mov eax, dword[tool]
        test eax, eax
        je cmm_LBB24_1
        cmp eax, 6
        je cmm_LBB24_3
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
        jne cmm_LBB24_7
        lea rax, [start_y]
        lea rcx, [start_x]
        jmp cmm_LBB24_2
cmm_LBB24_1:
        lea rax, [end_y]
        lea rcx, [end_x]
cmm_LBB24_2:
        mov edi, dword[rcx]
        mov esi, dword[rax]
        mov edx, r14d
        mov ecx, ebx
        call _Z6strokeiiii
cmm_LBB24_3:
        mov dword[end_x], r14d
        mov dword[end_y], ebx
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB24_7:
        mov esi, dword[start_y]
        cmp esi, ebx
        mov eax, ebx
        cmovl eax, esi
        movsxd rcx, r14d
        mov edx, ecx
cmm_LBB24_8:
        cmp esi, ebx
        cmovle esi, ebx
        cmp eax, esi
        jg cmm_LBB24_3
        movsxd r9, dword[start_x]
        mov rsi, qword[pixels]
        cmp r9, rcx
        mov rdi, r9
        cmovge rdi, rcx
        movsxd r8, eax
cmm_LBB24_10:
        cmp r9d, r14d
        mov r10d, r14d
        cmovg r10d, r9d
        cmp edi, r10d
        jg cmm_LBB24_11
        cmp edi, r9d
        je cmm_LBB24_17
        cmp edx, edi
        je cmm_LBB24_17
        cmp eax, ebx
        je cmm_LBB24_17
        cmp dword[tool], 5
        je cmm_LBB24_17
        cmp eax, dword[start_y]
        jne cmm_LBB24_18
cmm_LBB24_17:
        mov r9d, dword[ink]
        movsxd r10, dword[w]
        imul r10, r8
        add r10, rdi
        mov dword[rsi + 4*r10], r9d
        mov r9d, dword[start_x]
cmm_LBB24_18:
        inc rdi
        jmp cmm_LBB24_10
cmm_LBB24_11:
        inc eax
        mov esi, dword[start_y]
        jmp cmm_LBB24_8
_Z10pick_colorjb:
        push rbp
        mov rbp, rsp
        lea rax, [color2]
        lea rcx, [color1]
        test esi, esi
        cmovne rcx, rax
        mov dword[rcx], edi
        lea rcx, [last_used_colors]
        xor eax, eax
cmm_LBB25_1:
        cmp rax, 12
        je cmm_LBB25_4
        cmp dword[rcx], edi
        je cmm_LBB25_4
        inc rax
        add rcx, 4
        jmp cmm_LBB25_1
cmm_LBB25_4:
        lea rcx, [last_used_colors]
cmm_LBB25_5:
        test rax, rax
        jle cmm_LBB25_7
        mov edx, dword[rcx + 4*rax - 4]
        mov dword[rcx + 4*rax], edx
        dec rax
        jmp cmm_LBB25_5
cmm_LBB25_7:
        mov dword[last_used_colors], edi
        pop rbp
        ret
_Z14capture_screenv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4152
        call cmm_menu_geometry
        mov rbx, rax
        movsx ecx, bx
        add ecx, dword[_ZL5mouse]
        mov eax, dword[w]
        push -2
        pop r15
        cdq
        idiv r15d
        mov r14d, eax
        add r14d, ecx
        push 13
        pop r12
        push 9
        pop r13
        mov rdi, r12
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        movzx eax, ax
        sub eax, dword[w]
        test r14d, r14d
        mov ecx, 0
        cmovle r14d, ecx
        cmp r14d, eax
        cmovge r14d, eax
        mov qword[rbp - 64], r14
        sar ebx, 16
        add ebx, dword[_ZL5mouse+4]
        mov eax, dword[h]
        cdq
        idiv r15d
        mov r15d, eax
        add r15d, ebx
        mov rdi, r12
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        shr eax, 16
        mov ecx, dword[h]
        sub eax, ecx
        test r15d, r15d
        mov edx, 0
        cmovle r15d, edx
        cmp r15d, eax
        cmovge r15d, eax
        imul ecx, dword[w]
        lea eax, [rcx + 2*rcx]
        movsxd rdi, eax
        call _ZL16cmm_try_allocatem
        mov rbx, rax
        test rax, rax
        je cmm_LBB26_23
        mov eax, dword[w]
        mov qword[rbp - 48], rax
        test eax, eax
        je cmm_LBB26_23
        mov r13d, dword[h]
        test r13d, r13d
        je cmm_LBB26_23
        mov eax, r13d
        or eax, dword[rbp - 48]
        cmp eax, 65535
        ja cmm_LBB26_23
        mov eax, 65535
        mov ecx, 65535
        sub ecx, dword[rbp - 48]
        cmp dword[rbp - 64], ecx
        ja cmm_LBB26_23
        sub eax, r13d
        cmp r15d, eax
        ja cmm_LBB26_23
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
        ja cmm_LBB26_23
        lea ecx, [r15 + r13]
        shr eax, 16
        cmp ecx, eax
        ja cmm_LBB26_23
        push 13
        pop rdi
        push 12
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB26_9
cmm_LBB26_23:
        lea rax, [cmm_L_str_1]
        mov qword[message], rax
cmm_LBB26_28:
        test rbx, rbx
        je cmm_LBB26_30
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
cmm_LBB26_30:
        add rsp, 4152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB26_9:
        mov qword[rbp - 56], 0
        push 1
        pop r14
        mov qword[rbp - 72], rbx
        mov qword[rbp - 88], r15
        mov qword[rbp - 80], r13
cmm_LBB26_10:
        test r14d, r14d
        mov rax, qword[rbp - 56]
        je cmm_LBB26_22
        cmp eax, r13d
        jae cmm_LBB26_22
        lea r13d, [rax + r15]
        shl r13d, 16
        xor r15d, r15d
cmm_LBB26_13:
        mov r14, qword[rbp - 48]
        sub r14d, r15d
        jbe cmm_LBB26_14
        mov eax, 1024
        cmp r14d, eax
        cmovae r14d, eax
        mov rax, qword[rbp - 64]
        lea ecx, [r15 + rax]
        or ecx, r13d
        mov r8d, r14d
        or r8d, 65536
        mov rdi, r12
        mov rsi, r12
        lea rdx, [rbp - 4192]
        call cmm_call
        lea ecx, [4*r14]
        cmp rax, rcx
        jne cmm_LBB26_16
        mov eax, r14d
        xor ecx, ecx
cmm_LBB26_19:
        cmp rax, rcx
        je cmm_LBB26_21
        mov edx, dword[rbp + 4*rcx - 4192]
        mov byte[rbx], dl
        mov byte[rbx + 1], dh
        shr edx, 16
        mov byte[rbx + 2], dl
        add rbx, 3
        inc rcx
        jmp cmm_LBB26_19
cmm_LBB26_21:
        add r14d, r15d
        mov r15d, r14d
        jmp cmm_LBB26_13
cmm_LBB26_14:
        push 1
        pop r14
        jmp cmm_LBB26_17
cmm_LBB26_16:
        xor r14d, r14d
cmm_LBB26_17:
        mov rax, qword[rbp - 56]
        inc eax
        mov qword[rbp - 56], rax
        mov r15, qword[rbp - 88]
        mov r13, qword[rbp - 80]
        jmp cmm_LBB26_10
cmm_LBB26_22:
        push 13
        pop rdi
        push 14
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r14d, r14d
        mov rbx, qword[rbp - 72]
        je cmm_LBB26_23
        call _Z8snapshotv
        test al, al
        je cmm_LBB26_28
        mov rax, qword[pixels]
        lea rcx, [rbx + 2]
        xor edx, edx
cmm_LBB26_26:
        movsxd rsi, dword[w]
        movsxd rdi, dword[h]
        imul rdi, rsi
        cmp rdx, rdi
        jge cmm_LBB26_27
        movzx esi, word[rcx - 2]
        movzx edi, byte[rcx]
        shl edi, 16
        or edi, esi
        mov dword[rax + 4*rdx], edi
        inc rdx
        add rcx, 3
        jmp cmm_LBB26_26
cmm_LBB26_27:
        and dword[tool], 0
        jmp cmm_LBB26_28
_Z6regioni:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov eax, dword[selected]
        test eax, eax
        je cmm_LBB27_2
        mov ecx, dword[start_x]
        mov r13d, dword[end_x]
        mov edx, ecx
        sub edx, r13d
        mov r15d, r13d
        cmovl r15d, ecx
        mov esi, dword[start_y]
        mov r14d, dword[end_y]
        mov r8d, esi
        sub r8d, r14d
        mov r12d, r14d
        cmovl r12d, esi
        sub r13d, ecx
        cmovl r13d, edx
        inc r13d
        sub r14d, esi
        cmovl r14d, r8d
        inc r14d
        jmp cmm_LBB27_3
cmm_LBB27_2:
        mov r13d, dword[w]
        xor r15d, r15d
        mov r14d, dword[h]
        xor r12d, r12d
cmm_LBB27_3:
        cmp edi, 33
        je cmm_LBB27_13
        cmp edi, 30
        jne cmm_LBB27_35
        test eax, eax
        je cmm_LBB27_6
        push 3
        pop rdx
        mov edi, r13d
        mov esi, r14d
        call _ZL10img_createjjj
        mov qword[rbp - 48], rax
        test rax, rax
        je cmm_LBB27_8
        movsxd rax, r15d
        mov qword[rbp - 56], rax
        movsxd r12, r12d
        movsxd rbx, r13d
        shl r13d, 2
        xor r15d, r15d
        test r14d, r14d
        cmovle r14d, r15d
        shl rbx, 2
cmm_LBB27_11:
        sub r14, 1
        jb cmm_LBB27_55
        mov rax, qword[rbp - 48]
        mov rdi, qword[rax + 40]
        add rdi, r15
        movsxd rax, dword[w]
        imul rax, r12
        shl rax, 2
        add rax, qword[pixels]
        mov rcx, qword[rbp - 56]
        lea rsi, [rax + 4*rcx]
        mov edx, r13d
        call _ZL6memmovmmj
        add r15, rbx
        inc r12
        jmp cmm_LBB27_11
cmm_LBB27_13:
        lea rdi, [rbp - 64]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB27_16
        mov r13, rax
        dec r13d
        mov rcx, qword[rbp - 64]
        lea r8, [rbp - 72]
        mov edi, r13d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        mov r14, rax
        add rax, -8388609
        cmp rax, -8388578
        jb cmm_LBB27_16
        cmp dword[rbp - 72], 1
        jne cmm_LBB27_16
        mov rdi, r14
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB27_8
        mov rbx, rax
        mov rcx, qword[rbp - 64]
        lea r8, [rbp - 72]
        mov edi, r13d
        mov rsi, rax
        mov rdx, r14
        call cmm_clip_read
        cmp rax, r14
        jne cmm_LBB27_34
        mov eax, dword[rbx]
        cmp r14, rax
        jne cmm_LBB27_34
        cmp dword[rbx + 4], 1
        jne cmm_LBB27_34
        cmp dword[rbx + 16], 24
        jne cmm_LBB27_34
        mov r13d, dword[rbx + 8]
        test r13d, r13d
        je cmm_LBB27_34
        mov eax, dword[rbx + 12]
        mov qword[rbp - 48], rax
        test eax, eax
        je cmm_LBB27_34
        cmp r13d, 65535
        ja cmm_LBB27_34
        cmp dword[rbp - 48], 65535
        ja cmm_LBB27_34
        lea rax, [2*r13]
        add rax, r13
        mov qword[rbp - 56], rax
        imul rax, qword[rbp - 48]
        add rax, 28
        cmp rax, r14
        jne cmm_LBB27_34
        call _Z8snapshotv
        test al, al
        je cmm_LBB27_34
        mov eax, r15d
        xor ecx, ecx
        mov edx, r12d
        xor esi, esi
cmm_LBB27_29:
        mov edi, dword[h]
        sub edi, r12d
        mov r8, qword[rbp - 48]
        cmp edi, r8d
        cmovge edi, r8d
        cmp esi, edi
        jge cmm_LBB27_34
        mov rdi, qword[pixels]
        mov r8d, ecx
        xor r9d, r9d
cmm_LBB27_31:
        mov r10d, dword[w]
        mov r11d, r10d
        sub r11d, r15d
        cmp r11d, r13d
        cmovge r11d, r13d
        movsxd r11, r11d
        cmp r9, r11
        jge cmm_LBB27_32
        mov r11d, r8d
        movzx r14d, word[rbx + r11 + 28]
        movzx r11d, byte[rbx + r11 + 30]
        shl r11d, 16
        or r11d, r14d
        imul r10d, edx
        add r10d, eax
        add r10d, r9d
        movsxd r10, r10d
        mov dword[rdi + 4*r10], r11d
        inc r9
        add r8d, 3
        jmp cmm_LBB27_31
cmm_LBB27_32:
        inc esi
        inc edx
        add ecx, dword[rbp - 56]
        jmp cmm_LBB27_29
cmm_LBB27_35:
        mov dword[rbp - 48], edi
        mov eax, r13d
        imul eax, r14d
        lea ebx, [rax + 2*rax]
        add ebx, 28
        mov rdi, rbx
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB27_8
        mov dword[rax], ebx
        mov dword[rax + 4], 1
        mov dword[rax + 8], r13d
        mov dword[rax + 12], r14d
        mov qword[rax + 16], 24
        and dword[rax + 24], 0
        mov rdx, rax
        add rdx, 28
        xor r10d, r10d
        test r13d, r13d
        cmovle r13d, r10d
        test r14d, r14d
        cmovle r14d, r10d
        mov r11d, r12d
        mov rcx, rbx
cmm_LBB27_37:
        mov esi, r15d
        mov edi, r13d
        cmp r10d, r14d
        jne cmm_LBB27_41
        jmp cmm_LBB27_38
cmm_LBB27_40:
        mov r8, qword[pixels]
        mov r9d, dword[w]
        imul r9d, r11d
        add r9d, esi
        movsxd r9, r9d
        mov ebx, dword[r8 + 4*r9]
        mov byte[rdx], bl
        mov byte[rdx + 1], bh
        shr ebx, 16
        mov byte[rdx + 2], bl
        add rdx, 3
        inc esi
cmm_LBB27_41:
        sub edi, 1
        jae cmm_LBB27_40
        inc r10d
        inc r11d
        jmp cmm_LBB27_37
cmm_LBB27_16:
        lea rax, [cmm_L_str_3]
        jmp cmm_LBB27_7
cmm_LBB27_38:
        push 13
        pop rdi
        push 6
        pop rsi
        push 1
        pop r8
        mov rbx, rax
        mov rdx, rax
        call cmm_call
        test rax, rax
        je cmm_LBB27_43
        lea rax, [cmm_L_str_4]
        jmp cmm_LBB27_44
cmm_LBB27_55:
        mov rdi, qword[rbp - 48]
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z13replace_imagem
cmm_LBB27_6:
        lea rax, [cmm_L_str_2]
cmm_LBB27_7:
        mov qword[message], rax
        jmp cmm_LBB27_8
cmm_LBB27_43:
        lea rax, [cmm_L_str_5]
        cmp dword[rbp - 48], 32
        jne cmm_LBB27_44
        call _Z8snapshotv
        test al, al
        je cmm_LBB27_47
        xor eax, eax
        mov r9, rbx
cmm_LBB27_49:
        cmp eax, r14d
        je cmm_LBB27_50
        mov rcx, qword[pixels]
        mov edx, r15d
        mov esi, r13d
cmm_LBB27_52:
        sub esi, 1
        jb cmm_LBB27_53
        mov edi, dword[color2]
        mov r8d, dword[w]
        imul r8d, r12d
        add r8d, edx
        movsxd r8, r8d
        mov dword[rcx + 4*r8], edi
        inc edx
        jmp cmm_LBB27_52
cmm_LBB27_53:
        inc eax
        inc r12d
        jmp cmm_LBB27_49
cmm_LBB27_44:
        mov r9, rbx
cmm_LBB27_45:
        mov qword[message], rax
        mov eax, dword[r9 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r9], rdx
        mov qword[rcx + 8*rax], r9
        jmp cmm_LBB27_8
cmm_LBB27_34:
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
cmm_LBB27_8:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB27_47:
        mov r9, rbx
cmm_LBB27_50:
        lea rax, [cmm_L_str_5]
        jmp cmm_LBB27_45
_Z13select_cursorv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[tool]
        cmp eax, 7
        setl cl
        mov edx, dword[testing]
        or edx, dword[editing]
        sete dl
        and dl, cl
        mov ecx, dword[_ZL5mouse]
        cmp ecx, 34
        setge sil
        and sil, dl
        push -1
        pop rbx
        cmp sil, 1
        jne cmm_LBB28_3
        mov edx, dword[area_w]
        add edx, 34
        cmp ecx, edx
        setl dl
        mov ecx, dword[_ZL5mouse+4]
        cmp ecx, 32
        setge sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB28_3
        mov edx, dword[area_h]
        add edx, 32
        cmp ecx, edx
        cmovl ebx, eax
cmm_LBB28_3:
        movsxd rax, dword[active_cursor]
        cmp ebx, eax
        je cmm_LBB28_8
        test ebx, ebx
        js cmm_LBB28_6
        mov eax, ebx
        lea rcx, [cursors]
        lea rdi, [rcx + 8*rax]
        call _ZN12CustomCursor3SetEv
        jmp cmm_LBB28_7
cmm_LBB28_6:
        lea rcx, [cursors]
        lea rdi, [rcx + 8*rax]
        call _ZN12CustomCursor7RestoreEv
cmm_LBB28_7:
        mov dword[active_cursor], ebx
cmm_LBB28_8:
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
        je cmm_LBB31_1
        mov r14, rax
        cmp dword[rax + 4], 256
        ja cmm_LBB31_3
        cmp dword[r14 + 8], 256
        ja cmm_LBB31_3
        push 3
        pop rdx
        mov rdi, r14
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call _ZL17img_convert_layermmjmj
        mov r15, rax
        jmp cmm_LBB31_6
cmm_LBB31_3:
        xor r15d, r15d
cmm_LBB31_6:
        mov rdi, r14
        call _ZL11img_destroym
        test r15, r15
        je cmm_LBB31_7
        mov rdi, r15
        call _Z13replace_imagem
        xor eax, eax
        mov rcx, qword[pixels]
cmm_LBB31_9:
        movsxd rdx, dword[w]
        movsxd rsi, dword[h]
        imul rsi, rdx
        cmp rax, rsi
        jge cmm_LBB31_10
        mov byte[rcx + 4*rax + 3], 0
        inc rax
        jmp cmm_LBB31_9
cmm_LBB31_10:
        lea rax, [path]
        cmp rbx, rax
        je cmm_LBB31_12
        lea rdi, [path]
        mov esi, 4096
        mov rdx, rbx
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB31_12:
        mov byte[info], 0
        mov dword[preferred_zoom], 11
        lea rax, [cmm_L_str_8]
        jmp cmm_LBB31_13
cmm_LBB31_1:
        lea rax, [cmm_L_str_6]
        jmp cmm_LBB31_13
cmm_LBB31_7:
        lea rax, [cmm_L_str_7]
cmm_LBB31_13:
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
        jne cmm_LBB32_1
        test byte[rbp - 56], 24
        setne al
        mov rdi, qword[rbp - 24]
        mov ecx, 4294967294
        cmp rdi, rcx
        seta cl
        or cl, al
        jne cmm_LBB32_1
        inc rdi
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB32_1
        mov rbx, rax
        mov rcx, qword[rbp - 24]
        test rcx, rcx
        je cmm_LBB32_5
        push 31
        pop rdi
        mov rsi, r14
        mov rdx, rbx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB32_7
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
cmm_LBB32_1:
        xor ebx, ebx
        xor esi, esi
cmm_LBB32_9:
        mov rdi, rbx
        call _ZL10img_decodemjj
        test rbx, rbx
        je cmm_LBB32_11
        mov ecx, dword[rbx - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rbx], rsi
        mov qword[rdx + 8*rcx], rbx
cmm_LBB32_11:
        add rsp, 48
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB32_5:
        xor eax, eax
        jmp cmm_LBB32_8
cmm_LBB32_7:
        mov rax, qword[rbp - 24]
cmm_LBB32_8:
        mov byte[rbx + rax], 0
        mov esi, dword[rbp - 24]
        jmp cmm_LBB32_9
_ZL17img_convert_layermmjmj:
        test rdi, rdi
        je cmm_LBB33_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rsi
        mov rbx, rdi
        cmp edx, 7
        ja cmm_LBB33_6
        mov eax, 140
        bt eax, edx
        jae cmm_LBB33_6
        xor esi, esi
        jmp cmm_LBB33_7
cmm_LBB33_1:
        xor eax, eax
        ret
cmm_LBB33_6:
        mov sil, 1
cmm_LBB33_7:
        cmp edx, 6
        setne dil
        xor eax, eax
        test r8d, r8d
        jne cmm_LBB33_24
        test rcx, rcx
        jne cmm_LBB33_24
        and dil, sil
        jne cmm_LBB33_24
        mov edi, dword[rbx + 4]
        mov esi, dword[rbx + 8]
        test r14, r14
        je cmm_LBB33_16
        cmp dword[r14 + 4], edi
        jne cmm_LBB33_12
        cmp dword[r14 + 8], esi
        jne cmm_LBB33_12
        cmp dword[r14 + 32], edx
        jne cmm_LBB33_12
        cmp qword[r14 + 40], 0
        jne cmm_LBB33_17
cmm_LBB33_12:
        xor eax, eax
        jmp cmm_LBB33_24
cmm_LBB33_16:
        call _ZL10img_createjjj
        mov r14, rax
        test rax, rax
        je cmm_LBB33_12
cmm_LBB33_17:
        xor r15d, r15d
cmm_LBB33_18:
        cmp r15d, dword[rbx + 8]
        jae cmm_LBB33_23
        xor r12d, r12d
cmm_LBB33_20:
        cmp r12d, dword[rbx + 4]
        jae cmm_LBB33_21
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
        jmp cmm_LBB33_20
cmm_LBB33_21:
        inc r15d
        jmp cmm_LBB33_18
cmm_LBB33_23:
        mov rax, r14
cmm_LBB33_24:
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
        setne r8b
        and r8b, al
        cmp r8b, 1
        jne cmm_LBB34_11
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        test cl, cl
        je cmm_LBB34_2
cmm_LBB34_6:
        cmp rsi, rbx
        je cmm_LBB34_10
        cmp byte[rdi + rbx], 0
        je cmm_LBB34_2
        inc rbx
        jmp cmm_LBB34_6
cmm_LBB34_2:
        sub rsi, rbx
        xor r14d, r14d
cmm_LBB34_3:
        cmp rsi, r14
        je cmm_LBB34_10
        cmp byte[rdx + r14], 0
        je cmm_LBB34_9
        inc r14
        jmp cmm_LBB34_3
cmm_LBB34_9:
        add rbx, rdi
        mov rdi, rbx
        mov rsi, rdx
        mov edx, r14d
        call _ZL6memmovmmj
        mov byte[r14 + rbx], 0
cmm_LBB34_10:
        pop rbx
        pop r14
        pop rbp
cmm_LBB34_11:
        ret
_Z9save_iconPKcb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        mov rdi, qword[picture]
        push 2
        pop rdx
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call _ZL17img_convert_layermmjmj
        test rax, rax
        je cmm_LBB35_1
        mov r15, rax
        movzx eax, bl
        lea esi, [4*rax + 1]
        lea rdx, [rbp - 44]
        mov rdi, r15
        call _ZL10img_encodemjjRj
        mov rbx, rax
        mov rdi, r15
        call _ZL11img_destroym
        test rbx, rbx
        je cmm_LBB35_3
        xor r13d, r13d
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        lea rsi, [cmm_L_str_11]
        test rax, rax
        jne cmm_LBB35_11
        mov r15d, dword[rbp - 44]
        mov r14d, 16384
        mov r12d, r15d
cmm_LBB35_6:
        cmp r13d, r15d
        jae cmm_LBB35_9
        mov edx, r13d
        add rdx, rbx
        cmp r12d, r14d
        mov eax, 16384
        cmovl eax, r12d
        movsxd rcx, eax
        push 11
        pop rdi
        push 7
        pop rsi
        xor r8d, r8d
        call cmm_call
        add r13d, r14d
        add r12d, -16384
        test rax, rax
        je cmm_LBB35_6
        jmp cmm_LBB35_8
cmm_LBB35_1:
        lea rax, [cmm_L_str]
        mov qword[message], rax
        jmp cmm_LBB35_13
cmm_LBB35_3:
        lea rsi, [cmm_L_str_9]
        jmp cmm_LBB35_12
cmm_LBB35_9:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB35_10
cmm_LBB35_8:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        lea rsi, [cmm_L_str_11]
cmm_LBB35_11:
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
cmm_LBB35_12:
        mov qword[message], rsi
cmm_LBB35_13:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB35_10:
        lea rsi, [cmm_L_str_10]
        jmp cmm_LBB35_11
_ZL10img_encodemjjRj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        and dword[rdx], 0
        cmp qword[rdi + 40], 0
        je cmm_LBB36_1
        mov r15d, dword[rdi + 4]
        test r15, r15
        je cmm_LBB36_1
        mov r13d, dword[rdi + 8]
        cmp r15d, 65536
        setae al
        lea ecx, [r13 - 65536]
        cmp ecx, -65535
        setb cl
        or cl, al
        jne cmm_LBB36_1
        mov r12d, esi
        mov ebx, dword[rdi + 32]
        mov eax, ebx
        and eax, -2
        cmp eax, 2
        je cmm_LBB36_8
        cmp eax, 6
        jne cmm_LBB36_1
        mov r15, rdx
        xor r14d, r14d
        push 2
        pop rdx
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call _ZL17img_convert_layermmjmj
        test rax, rax
        je cmm_LBB36_34
        mov rbx, rax
        mov rdi, rax
        mov esi, r12d
        mov rdx, r15
        call _ZL10img_encodemjjRj
        mov r14, rax
        mov rdi, rbx
        call _ZL11img_destroym
        jmp cmm_LBB36_34
cmm_LBB36_8:
        cmp r12d, 1
        mov qword[rbp - 56], rdi
        je cmm_LBB36_22
        cmp r12d, 5
        jne cmm_LBB36_1
        mov qword[rbp - 80], rdx
        xor eax, eax
        cmp ebx, 3
        sete al
        add eax, 3
        mov qword[rbp - 48], rax
        imul r15d, eax
        lea r12d, [r15 + 1]
        imul r12, r13
        lea rax, [r12 + 65534]
        xor r14d, r14d
        mov ecx, 65535
        xor edx, edx
        div rcx
        lea r13, [rax + 4*rax]
        lea rdi, [r12 + r13]
        add rdi, 63
        mov qword[rbp - 72], rdi
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB36_34
        lea rcx, [r12 + r13]
        add rcx, 6
        mov qword[rbp - 96], rcx
        cmp ebx, 3
        sete cl
        mov rdx, 727905341920923785
        mov qword[rax], rdx
        mov r13, qword[rbp - 56]
        mov edx, dword[r13 + 4]
        bswap edx
        mov dword[rax + 16], edx
        mov ebx, dword[r13 + 8]
        mov edx, ebx
        shr edx, 24
        mov byte[rax + 20], dl
        mov edx, ebx
        shr edx, 16
        mov byte[rax + 21], dl
        mov byte[rax + 22], bh
        mov byte[rax + 23], bl
        mov byte[rax + 24], 8
        shl cl, 2
        or cl, 2
        mov byte[rax + 25], cl
        mov byte[rax + 28], 0
        and word[rax + 26], 0
        mov qword[rbp - 104], rax
        lea rdi, [rax + 8]
        push 13
        pop rdx
        mov esi, 1229472850
        call _ZL9img_chunkPhjj
        mov rdi, rax
        mov word[rax + 8], 376
        mov qword[rbp - 88], rax
        add rdi, 10
        mov rsi, qword[r13 + 40]
        mov r8, qword[rbp - 48]
        lea eax, [r8 - 1]
        mov dword[rbp - 64], eax
        push 1
        pop rbx
        mov r10d, -65521
        mov r11d, 65521
        xor ecx, ecx
        xor edx, edx
cmm_LBB36_12:
        mov rax, qword[rbp - 56]
        cmp edx, dword[rax + 8]
        jae cmm_LBB36_33
        mov dword[rbp - 48], edx
        push -1
        pop rax
cmm_LBB36_14:
        cmp r15d, eax
        je cmm_LBB36_15
        test ecx, ecx
        jne cmm_LBB36_18
        mov ecx, 65535
        cmp r12, rcx
        cmovb rcx, r12
        cmp r12, 65536
        setb byte[rdi]
        mov byte[rdi + 1], cl
        mov byte[rdi + 2], ch
        mov edx, ecx
        not edx
        mov byte[rdi + 3], dl
        mov byte[rdi + 4], dh
        add rdi, 5
        sub r12, rcx
cmm_LBB36_18:
        mov r9, r8
        mov r13d, eax
        inc r13d
        jne cmm_LBB36_20
        xor eax, eax
        jmp cmm_LBB36_21
cmm_LBB36_20:
        xor edx, edx
        div r9d
        push 2
        pop rax
        sub eax, edx
        cmp edx, 3
        cmove eax, edx
        mov al, byte[rsi + rax]
        cmp edx, dword[rbp - 64]
        mov edx, 0
        cmove edx, r9d
        add rsi, rdx
cmm_LBB36_21:
        mov byte[rdi], al
        inc rdi
        dec ecx
        movzx eax, al
        add ebx, eax
        lea edx, [rbx + r10]
        cmp ebx, r11d
        cmovb edx, ebx
        add r14d, edx
        lea r9d, [r14 + r10]
        cmp r14d, r11d
        cmovb r9d, r14d
        mov eax, r13d
        mov ebx, edx
        mov r14d, r9d
        jmp cmm_LBB36_14
cmm_LBB36_15:
        mov edx, dword[rbp - 48]
        inc edx
        jmp cmm_LBB36_12
cmm_LBB36_22:
        mov rbx, rdx
        lea r15, [r15 + 2*r15]
        add r15, 3
        and r15d, 524284
        imul r13, r15
        add r13, 54
        mov rdi, r13
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB36_1
        mov r14, rax
        mov rcx, rbx
        mov dword[rbx], r13d
        xor eax, eax
        mov rdx, qword[rbp - 56]
cmm_LBB36_24:
        cmp rax, 54
        je cmm_LBB36_25
        mov byte[r14 + rax], 0
        inc rax
        jmp cmm_LBB36_24
cmm_LBB36_1:
        xor r14d, r14d
cmm_LBB36_34:
        mov rax, r14
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB36_33:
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
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 72]
        mov dword[rax], ecx
        mov r14, qword[rbp - 104]
        jmp cmm_LBB36_34
cmm_LBB36_25:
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
        lea rcx, [r14 + 54]
        xor ebx, ebx
        push -1
        pop rsi
        mov qword[rbp - 80], r15
        mov qword[rbp - 72], rcx
cmm_LBB36_26:
        mov r13d, dword[rdx + 8]
        cmp ebx, r13d
        jae cmm_LBB36_34
        mov dword[rbp - 48], esi
        mov qword[rbp - 64], rbx
        not ebx
        add ebx, r13d
        imul ebx, r15d
        add rbx, rcx
        push 2
        pop rax
        mov r15d, eax
        xor r12d, r12d
cmm_LBB36_28:
        mov eax, dword[rdx + 4]
        cmp r12, rax
        jae cmm_LBB36_29
        mov rdi, qword[rbp - 56]
        mov esi, r12d
        mov rdx, qword[rbp - 64]
        call _ZL9img_pixelPK12libimg_imagejj
        mov rdx, qword[rbp - 56]
        lea ecx, [r15 - 2]
        mov byte[rbx + rcx], al
        lea ecx, [r15 - 1]
        mov byte[rbx + rcx], ah
        shr eax, 16
        mov ecx, r15d
        mov byte[rbx + rcx], al
        inc r12
        add r15d, 3
        jmp cmm_LBB36_28
cmm_LBB36_29:
        lea eax, [rax + 2*rax]
        mov esi, dword[rbp - 48]
        add r13d, esi
        mov r15, qword[rbp - 80]
        imul r13d, r15d
        mov rcx, qword[rbp - 72]
        add r13, rcx
        mov rbx, qword[rbp - 64]
cmm_LBB36_30:
        cmp rax, r15
        jae cmm_LBB36_31
        mov byte[r13 + rax], 0
        inc rax
        jmp cmm_LBB36_30
cmm_LBB36_31:
        inc ebx
        dec esi
        jmp cmm_LBB36_26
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
        lea r12, [cmm_L_str_14]
        lea r14, [rbp - 144]
        push 64
        pop r15
        mov ebx, r13d
cmm_LBB37_1:
        cmp ebx, 10000
        je cmm_LBB37_4
        push 34
        pop rdi
        lea rsi, [cmm_L_str_12]
        lea rdx, [rbp - 80]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        mov ecx, dword[rbp - 80]
        test cl, 16
        mov rdx, r12
        lea rcx, [cmm_L_str_13]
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
        lea rdx, [cmm_L_str_15]
        mov ecx, r13d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov rdi, r14
        call _ZL11file_existsIPcEbT_
        inc ebx
        test al, al
        jne cmm_LBB37_1
        lea rbx, [rbp - 144]
        push 1
        pop rsi
        mov rdi, rbx
        call _Z9save_iconPKcb
        lea rdi, [info]
        push 96
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        jmp cmm_LBB37_5
cmm_LBB37_4:
        lea rax, [cmm_L_str_16]
        mov qword[message], rax
cmm_LBB37_5:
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
cmm_LBB38_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB38_1
        test edi, edi
        js cmm_LBB38_4
        inc rcx
        jmp cmm_LBB38_5
cmm_LBB38_4:
        mov byte[rcx], 45
cmm_LBB38_5:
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
cmm_LBB41_1:
        cmp rax, 6
        je cmm_LBB41_2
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
        jmp cmm_LBB41_1
cmm_LBB41_2:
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
        add ebx, 50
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
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB42_10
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
cmm_LBB42_2:
        cmp rcx, rsi
        jle cmm_LBB42_9
        movsxd rdi, dword[frame_h]
        cmp rsi, rdi
        jge cmm_LBB42_9
        mov rdi, qword[frame]
        mov r9, rax
cmm_LBB42_5:
        cmp rdx, r9
        jle cmm_LBB42_7
        mov r10d, dword[frame_w]
        movsxd r11, r10d
        cmp r9, r11
        jge cmm_LBB42_7
        imul r10d, esi
        add r10d, r9d
        mov dword[rdi + 4*r10], r8d
        inc r9
        jmp cmm_LBB42_5
cmm_LBB42_7:
        inc rsi
        jmp cmm_LBB42_2
cmm_LBB42_9:
        mov byte[_ZL9cmm_dirty], 1
        pop rbp
cmm_LBB42_10:
        ret
_ZL13DrawRectangleiiiij:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, r8d
        mov r14d, ecx
        mov qword[rbp - 56], rdx
        mov r15d, esi
        mov r13d, edi
        inc edx
        push 1
        pop r12
        mov qword[rbp - 48], r15
        mov ecx, r12d
        call _ZL7DrawBariiiij
        inc r15d
        lea ecx, [r14 - 1]
        mov edi, r13d
        mov esi, r15d
        mov edx, r12d
        mov r8d, ebx
        call _ZL7DrawBariiiij
        mov r12, qword[rbp - 56]
        lea edi, [r12 + r13]
        mov esi, r15d
        push 1
        pop rdx
        mov ecx, r14d
        mov r8d, ebx
        call _ZL7DrawBariiiij
        add r14d, dword[rbp - 48]
        mov edi, r13d
        mov esi, r14d
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
_ZL9WriteTextiiijm:
        push rbp
        mov rbp, rsp
        test r8, r8
        je cmm_LBB44_1
        pop rbp
        jmp _ZL9WriteTextiiijPKc
cmm_LBB44_1:
        pop rbp
        ret
_Z8gradienti:
        push rbp
        mov rbp, rsp
        push rbx
        mov r9d, dword[color1]
        lea r10d, [rdi - 117]
        xor ecx, ecx
        push 117
        pop r11
        push 116
        pop rbx
        xor esi, esi
cmm_LBB45_1:
        cmp ecx, 24
        jae cmm_LBB45_6
        mov eax, r9d
        shr eax, cl
        movzx r8d, al
        cmp edi, 116
        jg cmm_LBB45_4
        imul r8d, edi
        mov eax, r8d
        xor edx, edx
        div r11d
        jmp cmm_LBB45_5
cmm_LBB45_4:
        mov eax, r8d
        xor eax, 255
        imul eax, r10d
        xor edx, edx
        div ebx
        add eax, r8d
cmm_LBB45_5:
        shl eax, cl
        or esi, eax
        add ecx, 8
        jmp cmm_LBB45_1
cmm_LBB45_6:
        mov eax, esi
        pop rbx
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
        je cmm_LBB46_2
        lea esi, [r15 + 4]
        lea edx, [r14 + 3]
        imul eax, r13d, 18
        mov dword[rsp], eax
        push 18
        pop rcx
        mov r8d, ecx
        xor r9d, r9d
        call _ZL8img_drawmiiiiii
cmm_LBB46_2:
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
        test r8d, r8d
        js cmm_LBB47_1
        test edx, edx
        jle cmm_LBB47_18
        push rbp
        mov rbp, rsp
        or r8d, 1073741824
        mov eax, dword[_ZL9cmm_count]
        lea r10, [_ZL11cmm_buttons+16]
        xor r9d, r9d
cmm_LBB47_8:
        cmp rax, r9
        je cmm_LBB47_11
        cmp dword[r10], r8d
        je cmm_LBB47_12
        inc r9
        add r10, 20
        jmp cmm_LBB47_8
cmm_LBB47_1:
        mov eax, dword[_ZL9cmm_count]
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB47_2:
        cmp rax, rcx
        je cmm_LBB47_17
        mov edi, dword[rcx + rdx + 16]
        xor edi, r8d
        test edi, 16777215
        je cmm_LBB47_5
        lea rdi, [rdx + rcx]
        mov r9d, esi
        inc esi
        imul r9, r9, 20
        mov r10d, dword[rdi + 16]
        mov dword[r9 + rdx + 16], r10d
        mov r10, qword[rdi]
        mov rdi, qword[rdi + 8]
        mov qword[r9 + rdx + 8], rdi
        mov qword[r9 + rdx], r10
cmm_LBB47_5:
        add rcx, 20
        jmp cmm_LBB47_2
cmm_LBB47_17:
        mov dword[_ZL9cmm_count], esi
cmm_LBB47_18:
        ret
cmm_LBB47_11:
        mov r9d, eax
cmm_LBB47_12:
        cmp r9d, 512
        je cmm_LBB47_16
        cmp r9d, eax
        jne cmm_LBB47_15
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB47_15:
        mov eax, r9d
        imul rax, rax, 20
        lea r9, [_ZL11cmm_buttons]
        mov dword[rax + r9], edi
        mov dword[rax + r9 + 4], esi
        mov dword[rax + r9 + 8], edx
        mov dword[rax + r9 + 12], ecx
        mov dword[rax + r9 + 16], r8d
cmm_LBB47_16:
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
        sub rsp, 72
        mov dword[rbp - 56], ecx
        test r8, r8
        setne cl
        mov dword[rbp - 52], esi
        cmp esi, dword[frame_h]
        setl sil
        mov eax, dword[frame_w]
        mov dword[rbp - 44], edi
        cmp edi, eax
        setl dil
        and dil, sil
        and dil, cl
        cmp dil, 1
        jne cmm_LBB49_12
        mov r13d, edx
        and r13d, 15
        inc r13d
        and edx, 16
        mov esi, edx
        shr esi, 3
        add esi, 6
        test edx, edx
        push 9
        pop rcx
        push 16
        pop rdx
        cmove edx, ecx
        mov qword[rbp - 72], rdx
        lea rcx, [cmm_font6]
        lea rdx, [cmm_font8]
        cmove rdx, rcx
        mov qword[rbp - 80], rdx
        mov dword[rbp - 60], esi
        imul esi, r13d
        mov dword[rbp - 48], esi
cmm_LBB49_2:
        movzx edx, byte[r8]
        test rdx, rdx
        je cmm_LBB49_12
        cmp dword[rbp - 44], eax
        jge cmm_LBB49_12
        mov rcx, rdx
        imul rcx, qword[rbp - 72]
        add rcx, qword[rbp - 80]
        mov qword[rbp - 88], rcx
        xor ecx, ecx
        mov qword[rbp - 96], r8
cmm_LBB49_5:
        cmp rcx, qword[rbp - 72]
        je cmm_LBB49_13
        mov rax, qword[rbp - 88]
        movzx r14d, byte[rax + rcx]
        mov ebx, r13d
        mov qword[rbp - 104], rcx
        imul ebx, ecx
        add ebx, dword[rbp - 52]
        xor r15d, r15d
        mov r12d, dword[rbp - 44]
cmm_LBB49_7:
        cmp dword[rbp - 60], r15d
        je cmm_LBB49_8
        bt r14d, r15d
        jae cmm_LBB49_11
        mov edi, r12d
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 56]
        call _ZL7DrawBariiiij
cmm_LBB49_11:
        inc r15d
        add r12d, r13d
        jmp cmm_LBB49_7
cmm_LBB49_8:
        mov rcx, qword[rbp - 104]
        inc rcx
        mov r8, qword[rbp - 96]
        jmp cmm_LBB49_5
cmm_LBB49_13:
        inc r8
        mov eax, dword[rbp - 48]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB49_2
cmm_LBB49_12:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL8PutPixeliij:
        mov eax, dword[frame_w]
        cmp edi, eax
        jae cmm_LBB50_5
        cmp esi, dword[frame_h]
        jae cmm_LBB50_5
        push rbp
        mov rbp, rsp
        imul eax, esi
        shl rax, 2
        movsxd rcx, edi
        add rax, qword[frame]
        bt edx, 24
        jae cmm_LBB50_4
        mov edx, dword[rax + 4*rcx]
        not edx
cmm_LBB50_4:
        and edx, 16777215
        mov dword[rax + 4*rcx], edx
        mov byte[_ZL9cmm_dirty], 1
        pop rbp
cmm_LBB50_5:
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
        je cmm_LBB51_94
        cmp dword[testing], 0
        je cmm_LBB51_3
        and dword[testing], 0
        jmp cmm_LBB51_6
cmm_LBB51_3:
        cmp dword[editing], 0
        jne cmm_LBB51_6
        mov r12d, edi
        lea eax, [r12 - 50]
        cmp eax, 7
        ja cmm_LBB51_7
        mov dword[tool], eax
        and dword[selected], 0
cmm_LBB51_6:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB51_7:
        cmp r12d, 21
        je cmm_LBB51_15
        cmp r12d, 11
        je cmm_LBB51_12
        cmp r12d, 12
        je cmm_LBB51_14
        cmp r12d, 10
        jne cmm_LBB51_19
        push 32
        pop rdi
        mov esi, edi
        xor edx, edx
        call _Z10new_canvasiib
        mov dword[preferred_zoom], 11
        jmp cmm_LBB51_6
cmm_LBB51_12:
        and dword[o_dialog], 0
        push 1
        pop rdi
        call _ZL10cmm_dialogP10opendialogb
        cmp dword[o_dialog+72], 0
        je cmm_LBB51_6
        lea rdi, [openfile_path]
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z9read_iconPKc
cmm_LBB51_14:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z11export_iconv
cmm_LBB51_15:
        call _Z8snapshotv
        test al, al
        je cmm_LBB51_6
        mov rax, qword[pixels]
        xor ecx, ecx
cmm_LBB51_17:
        movsxd rdx, dword[w]
        movsxd rsi, dword[h]
        imul rsi, rdx
        cmp rcx, rsi
        jge cmm_LBB51_19
        mov edx, dword[color2]
        mov dword[rax + 4*rcx], edx
        inc rcx
        jmp cmm_LBB51_17
cmm_LBB51_19:
        push 1
        pop r15
        mov eax, r12d
        and eax, -2
        cmp eax, 26
        je cmm_LBB51_22
        cmp eax, 22
        jne cmm_LBB51_23
        xor edi, edi
        cmp r12d, 23
        sete dil
        call _Z4undob
        jmp cmm_LBB51_69
cmm_LBB51_22:
        xor eax, eax
        cmp r12d, 27
        sete al
        mov ecx, dword[zoom]
        lea eax, [rcx + 2*rax]
        dec eax
        cmp eax, 2
        push 1
        pop rcx
        cmovge ecx, eax
        cmp ecx, 40
        push 40
        pop rax
        cmovl eax, ecx
        mov dword[preferred_zoom], eax
cmm_LBB51_23:
        lea eax, [r12 - 13]
        cmp eax, 3
        ja cmm_LBB51_25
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
        jmp cmm_LBB51_69
cmm_LBB51_25:
        lea ebx, [r12 - 17]
        cmp ebx, 3
        ja cmm_LBB51_67
        call _Z8snapshotv
        test al, al
        je cmm_LBB51_69
        cmp ebx, 1
        ja cmm_LBB51_29
        xor esi, esi
        cmp r12d, 17
        sete sil
        mov rdi, qword[picture]
        inc esi
        call _ZL8img_flipmj
        jmp cmm_LBB51_66
cmm_LBB51_29:
        mov rdi, qword[picture]
        call _ZL9img_firstm
        test rax, rax
        je cmm_LBB51_66
        mov r14, rax
        mov eax, dword[rax + 32]
        cmp eax, 7
        je cmm_LBB51_38
        cmp eax, 3
        je cmm_LBB51_35
        cmp eax, 6
        je cmm_LBB51_37
        cmp eax, 2
        jne cmm_LBB51_66
        push 3
        jmp cmm_LBB51_36
cmm_LBB51_35:
        push 4
cmm_LBB51_36:
        pop rcx
        mov dword[rbp - 44], 0
        jmp cmm_LBB51_39
cmm_LBB51_37:
        xor ecx, ecx
        mov dl, 1
        mov dword[rbp - 44], edx
        jmp cmm_LBB51_39
cmm_LBB51_38:
        mov dword[rbp - 44], 0
        mov ecx, r15d
cmm_LBB51_39:
        mov rdx, r14
cmm_LBB51_40:
        test rdx, rdx
        je cmm_LBB51_45
        cmp dword[rdx + 32], eax
        jne cmm_LBB51_66
        mov esi, dword[rdx + 4]
        cmp esi, dword[r14 + 4]
        jne cmm_LBB51_66
        mov esi, dword[rdx + 8]
        cmp esi, dword[r14 + 8]
        jne cmm_LBB51_66
        mov rdx, qword[rdx + 16]
        jmp cmm_LBB51_40
cmm_LBB51_45:
        mov qword[rbp - 64], r12
        cmp byte[rbp - 44], 0
        je cmm_LBB51_47
        mov ecx, dword[r14 + 8]
        add ecx, 7
        shr ecx, 3
        imul ecx, dword[r14 + 4]
        jmp cmm_LBB51_48
cmm_LBB51_47:
        imul ecx, dword[r14 + 4]
        imul ecx, dword[r14 + 8]
cmm_LBB51_48:
        mov r13d, ecx
        mov rdi, r13
        call _ZL16cmm_try_allocatem
        test rax, rax
        push 1
        pop r15
        mov r12, qword[rbp - 64]
        je cmm_LBB51_66
        mov rbx, rax
        mov qword[rbp - 80], rax
        mov qword[rbp - 72], r13
cmm_LBB51_50:
        test r14, r14
        je cmm_LBB51_65
        cmp byte[rbp - 44], 0
        je cmm_LBB51_55
        xor eax, eax
cmm_LBB51_53:
        cmp r13, rax
        je cmm_LBB51_55
        mov byte[rbx + rax], 0
        inc rax
        jmp cmm_LBB51_53
cmm_LBB51_55:
        push 80
        pop rcx
        lea rdi, [rbp - 160]
        mov rsi, r14
        rep movsb
        mov eax, dword[r14 + 8]
        mov dword[rbp - 156], eax
        mov r13d, dword[r14 + 4]
        mov dword[rbp - 152], r13d
        mov qword[rbp - 120], rbx
        xor ebx, ebx
        mov dword[rbp - 48], r13d
        mov dword[rbp - 52], eax
cmm_LBB51_56:
        cmp ebx, eax
        jae cmm_LBB51_64
        mov eax, ebx
        not eax
        mov dword[rbp - 56], eax
        xor r15d, r15d
cmm_LBB51_58:
        cmp r15d, r13d
        jae cmm_LBB51_63
        cmp r12d, 19
        jne cmm_LBB51_61
        mov eax, r15d
        not eax
        add r13d, eax
        mov r12d, ebx
        jmp cmm_LBB51_62
cmm_LBB51_61:
        mov r12d, dword[r14 + 8]
        add r12d, dword[rbp - 56]
        mov r13d, r15d
cmm_LBB51_62:
        mov rdi, r14
        mov esi, r15d
        mov edx, ebx
        call _ZL9img_pixelPK12libimg_imagejj
        lea rdi, [rbp - 160]
        mov esi, r12d
        mov edx, r13d
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        inc r15d
        mov r13d, dword[r14 + 4]
        mov r12, qword[rbp - 64]
        jmp cmm_LBB51_58
cmm_LBB51_63:
        inc ebx
        mov eax, dword[r14 + 8]
        jmp cmm_LBB51_56
cmm_LBB51_64:
        mov rdi, qword[r14 + 40]
        mov rbx, qword[rbp - 80]
        mov rsi, rbx
        mov r13, qword[rbp - 72]
        mov edx, r13d
        call _ZL6memmovmmj
        mov eax, dword[rbp - 52]
        mov dword[r14 + 4], eax
        mov eax, dword[rbp - 48]
        mov dword[r14 + 8], eax
        mov r14, qword[r14 + 16]
        jmp cmm_LBB51_50
cmm_LBB51_65:
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
        push 1
        pop r15
cmm_LBB51_66:
        mov rdi, qword[picture]
        call _Z5adoptm
cmm_LBB51_67:
        lea eax, [r12 - 30]
        cmp eax, 3
        ja cmm_LBB51_69
        mov edi, r12d
        call _Z6regioni
cmm_LBB51_69:
        cmp r12d, 40
        je cmm_LBB51_81
        cmp r12d, 25
        je cmm_LBB51_75
        cmp r12d, 28
        je cmm_LBB51_80
        cmp r12d, 29
        je cmm_LBB51_76
        cmp r12d, 24
        jne cmm_LBB51_6
        mov dword[testing], 1
        jmp cmm_LBB51_6
cmm_LBB51_75:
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
        lea rax, [cmm_L_str_38]
        lea rcx, [cmm_L_str_37]
        cmove rcx, rax
        mov qword[message], rcx
        jmp cmm_LBB51_6
cmm_LBB51_76:
        mov edi, 2097152
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB51_93
        mov rbx, rax
        xor eax, eax
cmm_LBB51_78:
        cmp rax, 2097152
        je cmm_LBB51_87
        mov byte[rbx + rax], 0
        inc rax
        jmp cmm_LBB51_78
cmm_LBB51_80:
        mov dword[editing], 2
        mov byte[input_text], 0
        and dword[length], 0
        jmp cmm_LBB51_6
cmm_LBB51_81:
        call _Z8snapshotv
        test al, al
        je cmm_LBB51_6
        mov rax, qword[pixels]
        mov edx, dword[w]
        mov esi, dword[h]
        xor ecx, ecx
cmm_LBB51_83:
        mov edi, esi
        imul edi, edx
        movsxd rdi, edi
        cmp rcx, rdi
        jge cmm_LBB51_6
        mov edi, dword[rax + 4*rcx]
        cmp edi, dword[color1]
        jne cmm_LBB51_86
        mov edx, dword[color2]
        mov dword[rax + 4*rcx], edx
        mov edx, dword[w]
        mov esi, dword[h]
cmm_LBB51_86:
        inc rcx
        jmp cmm_LBB51_83
cmm_LBB51_87:
        mov edx, dword[w]
        xor eax, eax
        mov esi, dword[h]
        xor edi, edi
cmm_LBB51_88:
        mov ecx, esi
        imul ecx, edx
        movsxd rcx, ecx
        cmp rax, rcx
        jge cmm_LBB51_92
        mov rcx, qword[pixels]
        mov r10d, dword[rcx + 4*rax]
        mov ecx, r10d
        and cl, 7
        mov r8d, r15d
        shl r8d, cl
        mov ecx, r10d
        shr ecx, 3
        movzx r9d, byte[rbx + rcx]
        and r10d, 7
        bt r9d, r10d
        jb cmm_LBB51_91
        or r8b, r9b
        mov byte[rbx + rcx], r8b
        inc edi
        mov edx, dword[w]
        mov esi, dword[h]
cmm_LBB51_91:
        inc rax
        jmp cmm_LBB51_88
cmm_LBB51_92:
        lea rax, [cmm_L_str_39]
        mov qword[message], rax
        call _ZL4itoai
        lea rdi, [info]
        push 96
        pop rsi
        mov rdx, rax
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
        jmp cmm_LBB51_6
cmm_LBB51_93:
        lea rax, [cmm_L_str]
        mov qword[message], rax
        jmp cmm_LBB51_6
cmm_LBB51_94:
        xor ebx, ebx
        lea r14, [cursors]
cmm_LBB51_95:
        cmp rbx, 56
        je cmm_LBB51_97
        lea rdi, [r14 + rbx]
        call _ZN12CustomCursor6DeleteEv
        add rbx, 8
        jmp cmm_LBB51_95
cmm_LBB51_97:
        call _ZL11ExitProcessv
        align 2, 0x90
_ZN12CustomCursor6DeleteEv:
        mov rdx, qword[rdi]
        test rdx, rdx
        je cmm_LBB52_4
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
        jne cmm_LBB52_3
        and qword[rbx], 0
cmm_LBB52_3:
        add rsp, 8
        pop rbx
        pop rbp
cmm_LBB52_4:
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
        je cmm_LBB54_20
        mov esi, ebx
        mov rbx, rax
        mov edi, 204
        mov rcx, rax
cmm_LBB54_2:
        test rcx, rcx
        je cmm_LBB54_3
        mov edx, dword[rcx + 32]
        cmp edx, 7
        ja cmm_LBB54_20
        bt edi, edx
        jae cmm_LBB54_20
        mov rcx, qword[rcx + 16]
        jmp cmm_LBB54_2
cmm_LBB54_3:
        mov dword[rbp - 44], esi
cmm_LBB54_4:
        test rbx, rbx
        je cmm_LBB54_20
        xor ecx, ecx
cmm_LBB54_6:
        cmp ecx, dword[rbx + 8]
        jae cmm_LBB54_19
        mov edx, ecx
        not edx
        mov dword[rbp - 48], edx
        xor r12d, r12d
        push -1
        pop rdx
cmm_LBB54_8:
        mov r13d, dword[rbx + 4]
        cmp r12d, r13d
        jae cmm_LBB54_9
        add r13d, edx
        cmp esi, 2
        cmovb r13d, r12d
        mov r15d, ecx
        test sil, 1
        je cmm_LBB54_15
        mov r15d, dword[rbx + 8]
        add r15d, dword[rbp - 48]
        cmp r15d, ecx
        jb cmm_LBB54_18
cmm_LBB54_15:
        cmp r15d, ecx
        jne cmm_LBB54_17
        cmp r13d, r12d
        jbe cmm_LBB54_18
cmm_LBB54_17:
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
cmm_LBB54_18:
        inc r12d
        dec edx
        jmp cmm_LBB54_8
cmm_LBB54_9:
        inc ecx
        jmp cmm_LBB54_6
cmm_LBB54_19:
        mov rbx, qword[rbx + 16]
        jmp cmm_LBB54_4
cmm_LBB54_20:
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
        jne cmm_LBB55_3
        cmp dword[length], 0
        je cmm_LBB55_3
        lea rdi, [path]
        lea rdx, [input_text]
        mov esi, 4096
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov eax, dword[editing]
cmm_LBB55_3:
        cmp eax, 2
        jne cmm_LBB55_28
        mov eax, dword[length]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        lea rdx, [input_text]
        push 1
        pop r8
        push 48
        pop r9
        xor esi, esi
        xor r10d, r10d
        xor edi, edi
cmm_LBB55_5:
        cmp rax, rcx
        je cmm_LBB55_10
        movsx r11d, byte[rcx + rdx]
        test r10d, r10d
        jne cmm_LBB55_8
        mov ebx, r11d
        and bl, -33
        cmp bl, 88
        je cmm_LBB55_20
cmm_LBB55_8:
        lea ebx, [r11 - 58]
        cmp bl, -10
        jb cmm_LBB55_9
        test r10d, r10d
        je cmm_LBB55_21
        imul esi, esi, 10
        add esi, r11d
        cmp esi, 49
        jge cmm_LBB55_18
        mov esi, r9d
cmm_LBB55_18:
        add esi, -48
        mov r10d, 257
        cmp esi, r10d
        jb cmm_LBB55_20
        mov esi, 257
cmm_LBB55_20:
        mov r10d, r8d
cmm_LBB55_26:
        inc rcx
        jmp cmm_LBB55_5
cmm_LBB55_21:
        imul edi, edi, 10
        add edi, r11d
        cmp edi, 49
        jge cmm_LBB55_23
        mov edi, r9d
cmm_LBB55_23:
        add edi, -48
        mov r10d, 257
        cmp edi, r10d
        jb cmm_LBB55_25
        mov edi, 257
cmm_LBB55_25:
        xor r10d, r10d
        jmp cmm_LBB55_26
cmm_LBB55_9:
        xor edi, edi
cmm_LBB55_10:
        cmp edi, 256
        jg cmm_LBB55_27
        test edi, edi
        je cmm_LBB55_27
        test esi, esi
        je cmm_LBB55_27
        cmp esi, 256
        jg cmm_LBB55_27
        push 1
        pop rdx
        call _Z10new_canvasiib
        jmp cmm_LBB55_28
cmm_LBB55_27:
        lea rax, [cmm_L_str_40]
        mov qword[message], rax
cmm_LBB55_28:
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
        push r12
        push rbx
        call cmm_box_event
        mov r14, rax
        shr r14, 32
        mov r15d, 255
        cmp dword[editing], 0
        movzx ebx, r14b
        je cmm_LBB56_4
        cmp r14b, 28
        je cmm_LBB56_6
        cmp ebx, 1
        jne cmm_LBB56_7
        and dword[editing], 0
        jmp cmm_LBB56_16
cmm_LBB56_4:
        cmp dword[testing], 0
        je cmm_LBB56_9
        and dword[testing], 0
        jmp cmm_LBB56_16
cmm_LBB56_6:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _Z12finish_entryv
cmm_LBB56_7:
        cmp r14b, 14
        sete dl
        mov ecx, dword[length]
        movsxd rcx, ecx
        test ecx, ecx
        setne sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB56_14
        lea rax, [rcx - 1]
        mov dword[length], eax
        lea rax, [input_text]
        mov byte[rcx + rax - 1], 0
        jmp cmm_LBB56_16
cmm_LBB56_9:
        cmp r14b, 44
        je cmm_LBB56_17
        cmp ebx, 21
        je cmm_LBB56_17
        cmp ebx, 1
        jne cmm_LBB56_19
        mov eax, dword[tool]
        or eax, dword[selected]
        je cmm_LBB56_21
        and dword[tool], 0
        and dword[dragging], 0
        and dword[selected], 0
        jmp cmm_LBB56_16
cmm_LBB56_14:
        and r15d, eax
        add r15d, -32
        cmp r15d, 95
        setb dl
        cmp ecx, 255
        setl sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB56_16
        lea rdx, [rcx + 1]
        mov dword[length], edx
        lea rdx, [input_text]
        mov byte[rcx + rdx], al
        mov byte[rcx + rdx + 1], 0
cmm_LBB56_16:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB56_17:
        xor edi, edi
        cmp r14b, 44
        sete dil
        xor edi, 23
        jmp cmm_LBB56_18
cmm_LBB56_19:
        mov ecx, r14d
        and cl, -2
        cmp cl, 12
        jne cmm_LBB56_23
        xor edi, edi
        cmp r14b, 12
        sete dil
        xor edi, 27
        jmp cmm_LBB56_18
cmm_LBB56_21:
        push 1
        jmp cmm_LBB56_22
cmm_LBB56_23:
        cmp r14b, 83
        setne cl
        mov rdx, 3298534883328
        test rax, rdx
        sete dl
        or dl, cl
        je cmm_LBB56_32
        cmp r14b, 62
        je cmm_LBB56_34
        cmp ebx, 61
        je cmm_LBB56_33
        cmp ebx, 60
        jne cmm_LBB56_35
        mov byte[info], 0
        lea rbx, [path]
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        cmp eax, 4
        jl cmm_LBB56_44
        lea ecx, [rax - 4]
        cmp byte[rcx + rbx], 46
        jne cmm_LBB56_44
        lea edx, [rax - 3]
        mov cl, byte[rdx + rbx]
        and cl, -33
        cmp cl, 80
        jne cmm_LBB56_57
        lea ecx, [rax - 2]
        mov cl, byte[rcx + rbx]
        and cl, -33
        cmp cl, 78
        jne cmm_LBB56_57
        lea ecx, [rax - 1]
        mov cl, byte[rcx + rbx]
        and cl, -33
        cmp cl, 71
        sete cl
        jmp cmm_LBB56_58
cmm_LBB56_32:
        push 21
cmm_LBB56_22:
        pop rdi
cmm_LBB56_18:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _Z7commandi
cmm_LBB56_33:
        lea rdi, [path]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _Z9read_iconPKc
cmm_LBB56_34:
        mov dword[editing], 1
        xor eax, eax
        mov byte[info], al
        mov byte[input_text], al
        and dword[length], 0
        jmp cmm_LBB56_16
cmm_LBB56_35:
        bt rax, 42
        jb cmm_LBB56_50
        cmp r14b, 28
        jne cmm_LBB56_39
        cmp dword[tool], 7
        jne cmm_LBB56_39
        call _Z14capture_screenv
cmm_LBB56_39:
        and r14d, r15d
        push 50
        pop rbx
        xor r15d, r15d
        lea r12, [tool_keys]
cmm_LBB56_40:
        cmp r15, 32
        je cmm_LBB56_16
        cmp dword[r15 + r12], r14d
        jne cmm_LBB56_43
        mov edi, ebx
        call _Z7commandi
cmm_LBB56_43:
        inc ebx
        add r15, 4
        jmp cmm_LBB56_40
cmm_LBB56_44:
        xor ecx, ecx
cmm_LBB56_45:
        xor eax, eax
cmm_LBB56_46:
        test cl, cl
        jne cmm_LBB56_49
        test al, al
        jne cmm_LBB56_49
        lea rax, [cmm_L_str_41]
        mov qword[message], rax
        jmp cmm_LBB56_16
cmm_LBB56_49:
        movzx esi, cl
        lea rdi, [path]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _Z9save_iconPKcb
cmm_LBB56_50:
        cmp r14b, 19
        je cmm_LBB56_61
        cmp ebx, 20
        je cmm_LBB56_62
        cmp ebx, 24
        je cmm_LBB56_63
        cmp ebx, 31
        je cmm_LBB56_64
        cmp ebx, 38
        je cmm_LBB56_61
        cmp ebx, 49
        jne cmm_LBB56_65
        push 10
        jmp cmm_LBB56_22
cmm_LBB56_57:
        xor ecx, ecx
cmm_LBB56_58:
        mov dl, byte[rdx + rbx]
        and dl, -33
        cmp dl, 66
        jne cmm_LBB56_45
        lea edx, [rax - 2]
        mov dl, byte[rdx + rbx]
        and dl, -33
        cmp dl, 77
        jne cmm_LBB56_45
        dec eax
        mov al, byte[rax + rbx]
        and al, -33
        cmp al, 80
        sete al
        jmp cmm_LBB56_46
cmm_LBB56_61:
        xor edi, edi
        cmp r14b, 38
        setne dil
        add edi, 19
        call _Z7commandi
        cmp r14b, 20
        jne cmm_LBB56_16
cmm_LBB56_62:
        push 24
        jmp cmm_LBB56_22
cmm_LBB56_63:
        push 11
        jmp cmm_LBB56_22
cmm_LBB56_64:
        push 12
        jmp cmm_LBB56_22
cmm_LBB56_65:
        lea eax, [r14 - 45]
        cmp al, 2
        ja cmm_LBB56_67
        xor eax, eax
        cmp r14b, 45
        sete al
        xor eax, 33
        cmp r14b, 46
        push 31
        pop rdi
        cmovne edi, eax
        call _Z7commandi
cmm_LBB56_67:
        cmp r14b, 72
        je cmm_LBB56_72
        cmp ebx, 75
        je cmm_LBB56_71
        cmp ebx, 80
        je cmm_LBB56_72
        cmp ebx, 77
        jne cmm_LBB56_16
cmm_LBB56_71:
        xor edi, edi
        cmp r14b, 75
        setne dil
        add edi, 13
        jmp cmm_LBB56_18
cmm_LBB56_72:
        xor edi, edi
        cmp r14b, 72
        setne dil
        add edi, 15
        jmp cmm_LBB56_18
_Z7pointerv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        call _ZL13cmm_mouse_getv
        cmp dword[_ZL5mouse+36], 0
        je cmm_LBB57_2
        call _Z13select_cursorv
cmm_LBB57_2:
        cmp dword[editing], 0
        je cmm_LBB57_5
cmm_LBB57_3:
        xor r15d, r15d
        jmp cmm_LBB57_4
cmm_LBB57_5:
        cmp dword[testing], 0
        je cmm_LBB57_9
        cmp dword[_ZL5mouse+28], 0
        je cmm_LBB57_3
        and dword[testing], 0
        jmp cmm_LBB57_8
cmm_LBB57_9:
        mov eax, dword[dragging]
        test eax, eax
        sete dl
        mov ecx, dword[_ZL5mouse+80]
        test ecx, ecx
        setne sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB57_11
        xor edi, edi
        cmp ecx, 1
        sete dil
        xor edi, 27
        call _Z7commandi
cmm_LBB57_8:
        mov r15b, 1
cmm_LBB57_4:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB57_11:
        mov r14d, dword[_ZL5mouse]
        mov ebx, dword[_ZL5mouse+4]
        cmp dword[_ZL5mouse+28], 0
        je cmm_LBB57_15
        cmp dword[_ZL5mouse+24], 0
        jne cmm_LBB57_15
        and qword[message], 0
        and dword[dragging], 0
        mov byte[info], 0
        mov r8d, dword[tool]
        cmp r8d, 7
        jne cmm_LBB57_18
        call _Z14capture_screenv
        jmp cmm_LBB57_8
cmm_LBB57_15:
        test eax, eax
        je cmm_LBB57_3
cmm_LBB57_16:
        sub r14d, dword[canvas_x]
        mov ecx, dword[zoom]
        mov eax, r14d
        cdq
        idiv ecx
        mov edi, dword[w]
        dec edi
        xor esi, esi
        test eax, eax
        cmovle eax, esi
        cmp eax, edi
        cmovl edi, eax
        sub ebx, dword[canvas_y]
        mov eax, ebx
        cdq
        idiv ecx
        mov ecx, dword[h]
        dec ecx
        test eax, eax
        cmovg esi, eax
        cmp esi, ecx
        cmovge esi, ecx
        call _Z5shapeii
        mov r15b, 1
        cmp dword[_ZL5mouse+56], 0
        jne cmm_LBB57_4
        and dword[dragging], 0
        jmp cmm_LBB57_4
cmm_LBB57_18:
        mov eax, dword[sidebar]
        mov edi, r14d
        sub edi, eax
        setge cl
        add eax, 234
        cmp r14d, eax
        setl al
        and al, cl
        cmp al, 1
        jne cmm_LBB57_21
        push 18
        pop rcx
        mov eax, edi
        xor edx, edx
        div ecx
        mov ecx, eax
        lea eax, [rbx - 135]
        cmp eax, 161
        ja cmm_LBB57_28
        movzx eax, al
        mov dl, 18
        div dl
        movzx eax, al
        imul eax, eax, 13
        movzx eax, al
        add ecx, eax
        lea rax, [default_palette]
        mov edi, dword[rax + 4*rcx]
        jmp cmm_LBB57_30
cmm_LBB57_21:
        mov edx, dword[canvas_x]
        mov eax, r14d
        sub eax, edx
        jl cmm_LBB57_3
        mov ecx, dword[canvas_y]
        mov esi, ebx
        sub esi, ecx
        jl cmm_LBB57_3
        mov r9d, dword[zoom]
        mov edi, dword[w]
        mov r10d, edi
        imul r10d, r9d
        add r10d, edx
        cmp r14d, r10d
        jge cmm_LBB57_3
        mov edx, dword[h]
        imul edx, r9d
        add edx, ecx
        cmp ebx, edx
        jge cmm_LBB57_3
        cdq
        idiv r9d
        mov ecx, eax
        mov dword[end_x], eax
        mov dword[start_x], eax
        mov eax, esi
        cdq
        idiv r9d
        mov dword[end_y], eax
        mov edx, dword[_ZL5mouse+20]
        test edx, edx
        lea rsi, [color2]
        lea r9, [color1]
        cmovne r9, rsi
        mov dword[start_y], eax
        mov esi, dword[r9]
        mov dword[ink], esi
        cmp r8d, 6
        je cmm_LBB57_36
        cmp r8d, 1
        jne cmm_LBB57_38
        mov rsi, qword[pixels]
        imul eax, edi
        add eax, ecx
        cdqe
        mov edi, dword[rsi + 4*rax]
        xor esi, esi
        test edx, edx
        setne sil
        call _Z10pick_colorjb
        and dword[tool], 0
        jmp cmm_LBB57_8
cmm_LBB57_28:
        lea eax, [rbx - 107]
        cmp eax, 17
        ja cmm_LBB57_32
        mov eax, ecx
        lea rcx, [last_used_colors]
        mov edi, dword[rcx + 4*rax]
cmm_LBB57_30:
        xor esi, esi
        cmp dword[_ZL5mouse+20], 0
        setne sil
cmm_LBB57_31:
        call _Z10pick_colorjb
        jmp cmm_LBB57_8
cmm_LBB57_32:
        lea eax, [rbx - 72]
        cmp eax, 24
        ja cmm_LBB57_34
        call _Z8gradienti
        xor esi, esi
        cmp dword[_ZL5mouse+20], 0
        setne sil
        mov edi, eax
        jmp cmm_LBB57_31
cmm_LBB57_34:
        add ebx, -42
        mov r15b, 1
        cmp ebx, 21
        ja cmm_LBB57_4
        mov eax, dword[color1]
        mov ecx, dword[color2]
        mov dword[color1], ecx
        mov dword[color2], eax
        jmp cmm_LBB57_4
cmm_LBB57_36:
        mov dword[selected], 1
cmm_LBB57_37:
        mov dword[dragging], 1
        jmp cmm_LBB57_16
cmm_LBB57_38:
        mov r15b, 1
        call _Z8snapshotv
        test al, al
        je cmm_LBB57_4
        cmp dword[tool], 2
        jne cmm_LBB57_37
        mov edi, dword[start_x]
        mov esi, dword[start_y]
        call _Z5floodii
        jmp cmm_LBB57_4
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB58_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB58_2:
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
        je cmm_LBB58_4
        and dword[_ZL5mouse+40], 0
        mov dl, 1
        jmp cmm_LBB58_7
cmm_LBB58_4:
        test esi, esi
        setne sil
        test sil, dl
        je cmm_LBB58_5
        mov dword[_ZL5mouse+40], 1
        xor edx, edx
        jmp cmm_LBB58_7
cmm_LBB58_5:
        cmp dword[_ZL5mouse+40], 0
        sete dl
cmm_LBB58_7:
        and al, dl
        movzx eax, al
        mov dword[_ZL5mouse+44], eax
        and dword[_ZL5mouse+48], 0
        cmp al, 1
        jne cmm_LBB58_14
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
        jne cmm_LBB58_13
        mov edx, dword[rbp - 44]
        cmp edx, dword[_ZL5mouse+64]
        jne cmm_LBB58_13
        cmp r12d, dword[_ZL5mouse+68]
        sete dl
        test rax, rax
        setg sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB58_13
        mov rdx, r15
        sub rdx, qword[_ZL5mouse+72]
        cmp rdx, rax
        ja cmm_LBB58_13
        mov rax, 4294967296
        mov qword[_ZL5mouse+44], rax
cmm_LBB58_13:
        mov qword[_ZL5mouse+72], r15
        mov r15d, dword[rbp - 44]
        mov dword[_ZL5mouse+64], r15d
        mov dword[_ZL5mouse+68], r12d
        cmp dword[_ZL5mouse+48], 0
        cmove r14d, ecx
        mov dword[_ZL5mouse+60], r14d
        mov ecx, dword[_ZL5mouse+32]
cmm_LBB58_14:
        test ecx, ecx
        je cmm_LBB58_16
        and dword[_ZL5mouse+40], 0
cmm_LBB58_16:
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
        je cmm_LBB59_5
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB59_2:
        cmp eax, 4095
        je cmm_LBB59_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB59_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB59_2
cmm_LBB59_3:
        mov eax, 4095
cmm_LBB59_4:
        mov byte[rax + rcx], 0
cmm_LBB59_5:
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB59_18
        lea rdx, [cmm_L_str_43]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB59_7
        mov rbx, rax
        lea rcx, [cmm_L_str_44]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB59_86
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_45]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB59_86
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_46]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB59_86
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_47]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB59_86
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_48]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB59_86
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_49]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB59_86
        lea rsi, [cmm_L_str_50]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB59_86
        mov qword[_ZL7cmm_box], rbx
cmm_LBB59_18:
        call _ZL13cmm_load_proci
        xor edi, edi
        call _ZL10cmm_dialogP10opendialogb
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
        lea rsi, [cmm_L_str_42]
        call _ZN12libimg_image4loadIPKcEEbT_
        test al, al
        je cmm_LBB59_20
        mov edx, dword[_ZL2sc+20]
        mov r8d, dword[_ZL2sc+8]
        lea rdi, [icons18]
        push -1
        pop rsi
        mov ecx, -3486762
        call _ZN12libimg_image15replace_2colorsEjjjj
cmm_LBB59_20:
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
        cmp byte[_ZL5param], 0
        jne cmm_LBB59_21
        lea rbx, [path]
        mov rdi, rbx
        call _ZL11file_existsIPcEbT_
        test al, al
        jne cmm_LBB59_23
        jmp cmm_LBB59_24
cmm_LBB59_21:
        lea rbx, [_ZL5param]
cmm_LBB59_23:
        mov rdi, rbx
        call _Z9read_iconPKc
cmm_LBB59_24:
        cmp qword[picture], 0
        jne cmm_LBB59_26
        push 32
        pop rdi
        mov esi, edi
        xor edx, edx
        call _Z10new_canvasiib
        cmp qword[picture], 0
        je cmm_LBB59_7
cmm_LBB59_26:
        cmp dword[frame_w], 0
        jne cmm_LBB59_28
        mov byte[_ZL12cmm_min_size], 1
        jmp cmm_LBB59_28
cmm_LBB59_54:
        push 1
        pop rdi
        test al, 16
        jne cmm_LBB59_82
        bt eax, 25
        jae cmm_LBB59_57
        and dword[_ZL5mouse+8], 0
        and dword[_ZL5mouse+40], 0
        and qword[_ZL5mouse+56], 0
        jmp cmm_LBB59_57
cmm_LBB59_64:
        push 5
        pop r14
        cmp r15, qword[rbp - 48]
        jle cmm_LBB59_66
        mov rdi, qword[rbp - 48]
        call _ZL18cmm_reserve_canvasl
cmm_LBB59_66:
        call cmm_ticks
        add rax, r14
        mov qword[_ZL12cmm_retry_at], rax
cmm_LBB59_67:
        bt r13d, 11
        jb cmm_LBB59_85
        test r13b, 2
        jne cmm_LBB59_69
        test r13b, 8
        jne cmm_LBB59_79
        test r13b, 1
        je cmm_LBB59_28
        call _Z8keyboardv
        jmp cmm_LBB59_85
cmm_LBB59_69:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse+9], 1
        lea rdi, [_ZL11cmm_buttons]
        je cmm_LBB59_80
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse]
        mov edx, dword[_ZL5mouse+4]
        imul rcx, rcx, 20
cmm_LBB59_71:
        test rcx, rcx
        je cmm_LBB59_80
        mov esi, eax
        sub esi, dword[rcx + rdi - 20]
        cmp esi, dword[rcx + rdi - 12]
        jae cmm_LBB59_74
        mov esi, edx
        sub esi, dword[rcx + rdi - 16]
        cmp esi, dword[rcx + rdi - 8]
        jb cmm_LBB59_81
cmm_LBB59_74:
        add rcx, -20
        jmp cmm_LBB59_71
cmm_LBB59_79:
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
        jmp cmm_LBB59_80
cmm_LBB59_81:
        movzx edi, word[rcx + rdi - 4]
cmm_LBB59_82:
        call _Z7commandi
cmm_LBB59_85:
        call _Z11draw_windowv
cmm_LBB59_28:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB59_29
        mov eax, dword[frame_w]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB59_39
        test eax, eax
        push -4
        pop r10
        je cmm_LBB59_38
        xor eax, eax
        push 9
        pop rcx
        push -2
        pop rdx
cmm_LBB59_33:
        cmp eax, 3
        je cmm_LBB59_38
        mov rsi, qword[frame]
        mov edi, r10d
cmm_LBB59_35:
        lea r8d, [rcx + rdi]
        cmp r8d, -4
        je cmm_LBB59_36
        mov r8d, dword[frame_h]
        add r8d, edx
        imul r8d, dword[frame_w]
        lea r9d, [rdi + r8]
        add r8d, edi
        inc r8d
        mov dword[rsi + 4*r8], 7898768
        mov dword[rsi + 4*r9], 12634319
        add edi, -3
        jmp cmm_LBB59_35
cmm_LBB59_36:
        inc eax
        add edx, -3
        add ecx, -3
        jmp cmm_LBB59_33
cmm_LBB59_29:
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
        jmp cmm_LBB59_85
cmm_LBB59_38:
        mov rdi, qword[frame]
        call cmm_present_buffer
        mov byte[_ZL9cmm_dirty], 0
        mov eax, dword[frame_w]
cmm_LBB59_39:
        test eax, eax
        je cmm_LBB59_40
        call cmm_ticks
        mov r15, qword[_ZL12cmm_retry_at]
        xor ecx, ecx
        sub r15, rax
        push -1
        pop rax
        cmovbe r15, rax
        setbe cl
        shl ecx, 12
        or rcx, 100665887
        mov qword[rbp - 56], rcx
        jmp cmm_LBB59_42
cmm_LBB59_40:
        mov eax, 100665887
        mov qword[rbp - 56], rax
        push -1
        pop r15
cmm_LBB59_42:
        mov byte[_ZL17cmm_pending_mouse], 0
        mov ebx, dword[_ZL5mouse+56]
        mov rax, r15
cmm_LBB59_43:
        add rax, -1
        mov qword[rbp - 64], rax
        mov rcx, r15
        push 1
        pop rax
        cmovb rcx, rax
        test ebx, ebx
        cmove rcx, r15
        mov qword[rbp - 48], rcx
cmm_LBB59_44:
        push 15
        pop rdi
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test ebx, ebx
        je cmm_LBB59_53
        test rax, rax
        jne cmm_LBB59_53
        mov r13d, dword[_ZL5mouse]
        mov r12d, dword[_ZL5mouse+4]
        mov r14d, dword[_ZL5mouse+56]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp r13d, dword[_ZL5mouse]
        jne cmm_LBB59_50
        cmp r12d, dword[_ZL5mouse+4]
        jne cmm_LBB59_50
        mov eax, dword[_ZL5mouse+8]
        mov ecx, eax
        and ecx, 7
        cmp r14d, ecx
        jne cmm_LBB59_50
        and eax, 1792
        jne cmm_LBB59_50
        test r15, r15
        js cmm_LBB59_44
        cmp r15, 2
        mov rax, qword[rbp - 64]
        mov r15, rax
        jb cmm_LBB59_28
        jmp cmm_LBB59_43
cmm_LBB59_50:
        mov byte[_ZL17cmm_pending_mouse], 1
        push 2
        pop rax
cmm_LBB59_57:
        mov r13, rax
        or r13, 2
        test eax, 67108868
        cmove r13, rax
        mov eax, r13d
        and eax, 514
        cmp eax, 512
        jne cmm_LBB59_59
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
cmm_LBB59_80:
        mov byte[_ZL17cmm_pending_mouse], 1
        call _Z7pointerv
        test al, al
        je cmm_LBB59_28
        jmp cmm_LBB59_85
cmm_LBB59_59:
        bt r13d, 12
        jae cmm_LBB59_67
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
        jle cmm_LBB59_67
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
        jle cmm_LBB59_63
        mov rdi, r15
        call _ZL18cmm_reserve_canvasl
        push 25
        pop r14
        test eax, eax
        je cmm_LBB59_66
cmm_LBB59_63:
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
        jne cmm_LBB59_64
        movzx eax, r12w
        mov dword[frame_w], eax
        mov dword[frame_h], ebx
        cmp r15, qword[rbp - 48]
        jge cmm_LBB59_77
        mov rdi, r15
        call _ZL18cmm_reserve_canvasl
cmm_LBB59_77:
        and dword[_ZL9cmm_count], 0
        jmp cmm_LBB59_85
cmm_LBB59_53:
        test rax, rax
        jns cmm_LBB59_54
cmm_LBB59_7:
        call _ZL11ExitProcessv
cmm_LBB59_86:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        call _ZL11ExitProcessv
_ZL13cmm_load_proci:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov bl, 1
        cmp qword[_ZL8cmm_proc], 0
        je cmm_LBB60_1
cmm_LBB60_7:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB60_1:
        lea rdx, [cmm_L_str_51]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB60_2
        mov r14, rax
        lea rcx, [cmm_L_str_52]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB60_5
        mov qword[_ZL8cmm_proc+8], rax
        lea rcx, [cmm_L_str_53]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB60_5
        mov qword[_ZL8cmm_proc+16], rax
        mov qword[_ZL8cmm_proc], r14
        jmp cmm_LBB60_7
cmm_LBB60_5:
        xor ebx, ebx
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB60_7
cmm_LBB60_2:
        xor ebx, ebx
        jmp cmm_LBB60_7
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
        je cmm_LBB61_2
        mov rdi, qword[rbx + 72]
        call _ZL11img_destroym
        mov qword[rbx + 72], r14
        push 80
        pop rcx
        mov rdi, rbx
        mov rsi, r14
        rep movsb
cmm_LBB61_2:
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
        je cmm_LBB62_7
        mov r9, rsi
        test rsi, rsi
        je cmm_LBB62_7
        test rax, rax
        jne cmm_LBB62_7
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
        jle cmm_LBB62_4
        mov qword[rbx], rax
        jmp cmm_LBB62_6
cmm_LBB62_4:
        mov rax, qword[rbx]
cmm_LBB62_6:
        add rsp, 8
        pop rbx
        pop rbp
cmm_LBB62_7:
        ret
_ZL9img_firstm:
        push rbp
        mov rbp, rsp
cmm_LBB63_1:
        mov rax, rdi
        test rdi, rdi
        je cmm_LBB63_3
        mov rdi, qword[rax + 24]
        test rdi, rdi
        jne cmm_LBB63_1
cmm_LBB63_3:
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
        jle cmm_LBB64_2
        add eax, r9d
        mov dword[rdi], eax
        add dword[rsi], r9d
        mov eax, ecx
        sub eax, r9d
        mov dword[rdx], eax
cmm_LBB64_2:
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
        je cmm_LBB65_4
        cmp ecx, 3
        jne cmm_LBB65_5
        push 4
        jmp cmm_LBB65_3
cmm_LBB65_4:
        push 3
cmm_LBB65_3:
        pop r8
        jmp cmm_LBB65_6
cmm_LBB65_5:
        xor r8d, r8d
        cmp ecx, 7
        sete r8b
cmm_LBB65_6:
        mov r9d, dword[rdi + 4]
        mov eax, r9d
        imul eax, edx
        add eax, esi
        imul eax, r8d
        add rax, qword[rdi + 40]
        cmp ecx, 6
        jne cmm_LBB65_8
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
        jmp cmm_LBB65_14
cmm_LBB65_8:
        cmp r8d, 4
        je cmm_LBB65_11
        cmp r8d, 1
        jne cmm_LBB65_12
        movzx eax, byte[rax]
        imul eax, eax, 65793
        jmp cmm_LBB65_13
cmm_LBB65_11:
        mov eax, dword[rax]
        jmp cmm_LBB65_14
cmm_LBB65_12:
        movzx ecx, word[rax + 1]
        shl ecx, 8
        movzx eax, byte[rax]
        or eax, ecx
cmm_LBB65_13:
        or eax, -16777216
cmm_LBB65_14:
        pop rbp
        ret
_ZL9img_storeP12libimg_imagejjj:
        mov r9d, dword[rdi + 32]
        cmp r9d, 2
        je cmm_LBB66_4
        cmp r9d, 3
        jne cmm_LBB66_5
        push 4
        jmp cmm_LBB66_3
cmm_LBB66_4:
        push 3
cmm_LBB66_3:
        pop r10
        jmp cmm_LBB66_6
cmm_LBB66_5:
        xor r10d, r10d
        cmp r9d, 7
        sete r10b
cmm_LBB66_6:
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
        setne dil
        cmp r10d, 1
        setne r9b
        test dil, r9b
        jne cmm_LBB66_9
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
        jne cmm_LBB66_11
        mov cx, 3
        xor edx, edx
        div cx
        mov byte[rbx], al
        jmp cmm_LBB66_12
cmm_LBB66_9:
        mov byte[rbx], cl
        mov byte[rbx + 1], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rbx + 2], al
        cmp r10d, 4
        jne cmm_LBB66_12
        shr ecx, 24
        mov byte[rbx + 3], cl
        jmp cmm_LBB66_12
cmm_LBB66_11:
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
cmm_LBB66_12:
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
        mov byte[rbx + 4], 73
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
cmm_LBB68_2:
        sub esi, 1
        jb cmm_LBB68_6
        movzx edx, byte[rdi]
        xor eax, edx
        mov edx, ecx
cmm_LBB68_4:
        sub edx, 1
        jb cmm_LBB68_1
        mov r8d, eax
        shr r8d, 1
        and eax, 1
        neg eax
        and eax, -306674912
        xor eax, r8d
        jmp cmm_LBB68_4
cmm_LBB68_1:
        inc rdi
        jmp cmm_LBB68_2
cmm_LBB68_6:
        not eax
        pop rbp
        ret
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
        jle cmm_LBB69_2
        mov qword[frame], rax
        push 1
        pop rbx
cmm_LBB69_2:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB70_1
        push -1
        pop rax
cmm_LBB70_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB70_3
        jmp cmm_LBB70_4
cmm_LBB70_1:
        xor eax, eax
cmm_LBB70_4:
        pop rbp
        ret
_ZL10cmm_dialogP10opendialogb:
        and dword[o_dialog+72], 0
        cmp qword[o_dialog+80], 0
        je cmm_LBB71_31
        cmp dword[o_dialog], 2
        ja cmm_LBB71_31
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB71_31
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        call _ZL13cmm_load_proci
        test al, al
        je cmm_LBB71_30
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
        je cmm_LBB71_30
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+8]
        cmp dword[_ZL8cmm_proc+36], 2
        je cmm_LBB71_30
        test bl, bl
        je cmm_LBB71_25
        mov rsi, qword[o_dialog+32]
        test rsi, rsi
        je cmm_LBB71_9
        mov rdx, qword[o_dialog+40]
        lea rdi, [_ZL8cmm_proc+4136]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB71_30
cmm_LBB71_9:
        mov rax, qword[o_dialog+96]
        test rax, rax
        je cmm_LBB71_14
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
cmm_LBB71_11:
        lea r8, [rdx + rsi]
        cmp r8, -1
        je cmm_LBB71_30
        mov r8b, byte[rax + rsi + 1]
        mov byte[rsi + rdi + 8233], r8b
        inc rsi
        test r8b, r8b
        jne cmm_LBB71_11
        cmp rsi, rcx
        jae cmm_LBB71_30
cmm_LBB71_14:
        mov rax, qword[o_dialog+112]
        cmp dword[_ZL8cmm_proc+32], 0
        sete cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB71_24
        mov ecx, dword[rax]
        test ecx, ecx
        je cmm_LBB71_24
        lea edx, [rcx - 95]
        cmp edx, -90
        jb cmm_LBB71_30
        lea edx, [rcx - 5]
        cmp byte[rax + rdx + 4], 0
        jne cmm_LBB71_30
        mov rsi, rax
        add rsi, 4
        add ecx, -4
        push 1
        pop rdx
cmm_LBB71_19:
        cmp rcx, 2
        jb cmm_LBB71_23
        cmp byte[rax + rcx + 2], 0
        jne cmm_LBB71_22
        dec rcx
        jmp cmm_LBB71_19
cmm_LBB71_22:
        mov edx, ecx
cmm_LBB71_23:
        mov dword[_ZL8cmm_proc+9280], edx
        lea r14, [_ZL8cmm_proc+9280]
        lea rdi, [_ZL8cmm_proc+9284]
        call _ZL6memmovmmj
        mov qword[_ZL8cmm_proc+9264], r14
cmm_LBB71_24:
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
        jne cmm_LBB71_30
cmm_LBB71_25:
        mov rdi, qword[o_dialog+80]
        mov rsi, qword[o_dialog+88]
        lea rdx, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB71_30
        mov r14, qword[o_dialog+32]
        mov rsi, qword[o_dialog+40]
        lea rdx, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB71_30
        mov rdi, qword[o_dialog+96]
        mov rsi, qword[o_dialog+104]
        lea rdx, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB71_30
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
        je cmm_LBB71_30
        mov dword[o_dialog+72], 1
cmm_LBB71_30:
        pop rbx
        pop r14
        pop rbp
cmm_LBB71_31:
        ret
_ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer:
        mov byte[rdi], 0
        test rsi, rsi
        je cmm_LBB72_1
        push rbp
        mov rbp, rsp
        mov ecx, 4096
        cmp rdx, rcx
        cmovb rcx, rdx
        xor edx, edx
cmm_LBB72_4:
        cmp rcx, rdx
        setne al
        je cmm_LBB72_6
        mov r8b, byte[rsi + rdx]
        mov byte[rdi + rdx], r8b
        inc rdx
        test r8b, r8b
        jne cmm_LBB72_4
cmm_LBB72_6:
        pop rbp
        ret
cmm_LBB72_1:
        mov al, 1
        ret
_ZL17cmm_dialog_redrawv:
        push rbp
        mov rbp, rsp
        call qword[_ZL8cmm_proc+24]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB73_2
        mov rdi, qword[frame]
        call cmm_present_buffer
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB73_2:
        pop rbp
        ret
_ZL15cmm_dialog_fits15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB74_1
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
cmm_LBB74_1:
        mov al, 1
        ret
_ZL15cmm_dialog_copy15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB75_1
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
cmm_LBB75_1:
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
        jle cmm_LBB76_2
        mov qword[rbx], rax
cmm_LBB76_2:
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
        sub rsp, 792
        test rdi, rdi
        sete al
        cmp esi, 2
        setb cl
        or cl, al
        je cmm_LBB77_3
cmm_LBB77_1:
        xor esi, esi
cmm_LBB77_2:
        mov rax, rsi
        add rsp, 792
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB77_3:
        mov r15d, esi
        mov r13, rdi
        movzx r14d, byte[rdi]
        mov ebx, esi
        cmp r14d, 77
        je cmm_LBB77_11
        cmp r14d, 73
        jne cmm_LBB77_12
        cmp byte[r13 + 1], 73
        jne cmm_LBB77_12
cmm_LBB77_6:
        lea rdx, [rbp - 712]
        xor esi, esi
        push 80
        pop rcx
        xor eax, eax
        mov rdi, rdx
        rep stosd
        mov qword[rdx - 16], r13
        mov qword[rdx - 8], rbx
        cmp r15d, 8
        jb cmm_LBB77_2
        movzx eax, byte[r13]
        cmp eax, 77
        je cmm_LBB77_98
        cmp eax, 73
        jne cmm_LBB77_1
        xor r12d, r12d
        cmp byte[r13 + 1], 73
        jne cmm_LBB77_1
        movzx eax, word[r13 + 2]
        xor r14d, r14d
        jmp cmm_LBB77_100
cmm_LBB77_11:
        cmp byte[r13 + 1], 77
        je cmm_LBB77_6
cmm_LBB77_12:
        mov qword[rbp - 88], rbx
        cmp r15d, 8
        jb cmm_LBB77_37
        mov rdi, r13
        call _ZL6img_bePKh
        cmp eax, 1734962544
        jne cmm_LBB77_37
        lea rbx, [r13 + 4]
        mov rdi, rbx
        call _ZL6img_bePKh
        cmp eax, 544760678
        jne cmm_LBB77_37
        and qword[rbp - 672], 0
        and qword[rbp - 680], 0
        and qword[rbp - 688], 0
        and qword[rbp - 696], 0
        and qword[rbp - 712], 0
        and qword[rbp - 720], 0
        mov qword[rbp - 728], r13
        mov rax, qword[rbp - 88]
        mov qword[rbp - 704], rax
        mov qword[rbp - 248], r13
        cmp r15d, 26
        jb cmm_LBB77_1
        mov rdi, r13
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, 1734962544
        jne cmm_LBB77_1
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, 544760678
        jne cmm_LBB77_1
        cmp byte[r13 + 8], 32
        jne cmm_LBB77_1
        cmp byte[r13 + 13], 0
        jne cmm_LBB77_1
        lea rbx, [r13 + 9]
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        xor r12d, r12d
        cmp eax, 1718185061
        jne cmm_LBB77_270
cmm_LBB77_21:
        mov dword[rbp - 688], r12d
        lea rdi, [r13 + 14]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov ebx, eax
        mov dword[rbp - 696], eax
        lea rdi, [r13 + 18]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov r14d, eax
        mov dword[rbp - 692], eax
        lea rdi, [r13 + 22]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 684], eax
        test ebx, ebx
        je cmm_LBB77_1
        mov ecx, eax
        cmp eax, 2
        ja cmm_LBB77_1
        cmp ebx, 65535
        ja cmm_LBB77_1
        lea eax, [r14 - 65536]
        cmp eax, -65535
        jb cmm_LBB77_1
        mov eax, r14d
        imul eax, ebx
        cmp eax, 16777215
        ja cmm_LBB77_1
        mov qword[rbp - 112], r14
        mov dword[rbp - 128], ebx
        mov qword[rbp - 64], r15
        lea rax, [r13 + 26]
        lea rbx, [rbp - 184]
        mov qword[rbx], rax
        mov qword[rbp - 104], r13
        mov rax, qword[rbp - 88]
        add rax, r13
        mov qword[rbp - 192], rax
        mov qword[rbx + 8], rax
        mov dword[rbp - 56], ecx
        cmp ecx, 2
        sete al
        test r12d, r12d
        setne cl
        and cl, al
        mov byte[rbp - 48], cl
        lea r14, [rbp - 328]
        lea r15, [rbp - 280]
        mov rax, r12
        lea r12, [rbp - 248]
        mov dword[rbp - 80], 0
        mov qword[rbp - 96], 0
        mov dword[rbp - 120], 0
        mov qword[rbp - 144], rax
        mov dword[rbp - 72], eax
cmm_LBB77_27:
        mov ecx, dword[rbp - 56]
cmm_LBB77_28:
        cmp ecx, 2
        sete al
        cmp dword[rbp - 72], 0
        setne cl
        and cl, al
        movzx r13d, cl
cmm_LBB77_29:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        mov rcx, r12
        mov r8d, r13d
        call _ZN7kiv_xcfL12xcf_propertyEPNS_6CursorEPjS2_PPKhi
        test eax, eax
        je cmm_LBB77_1
        mov eax, dword[rbp - 328]
        test eax, eax
        je cmm_LBB77_275
        cmp eax, 1
        je cmm_LBB77_33
        cmp eax, 17
        jne cmm_LBB77_29
        jmp cmm_LBB77_35
cmm_LBB77_33:
        mov ecx, dword[rbp - 56]
        cmp ecx, 2
        mov eax, 0
        mov edx, dword[rbp - 72]
        cmove edx, eax
        mov dword[rbp - 72], edx
        cmp byte[rbp - 48], 0
        je cmm_LBB77_28
        mov r13, qword[rbp - 248]
        mov rdi, r13
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov ecx, dword[rbp - 56]
        mov dword[rbp - 120], eax
        add r13, 4
        mov qword[rbp - 96], r13
        mov rax, qword[rbp - 144]
        mov dword[rbp - 72], eax
        jmp cmm_LBB77_28
cmm_LBB77_35:
        cmp dword[rbp - 280], 1
        jne cmm_LBB77_1
        mov rax, qword[rbp - 248]
        movzx eax, byte[rax]
        mov dword[rbp - 80], eax
        cmp eax, 1
        ja cmm_LBB77_1
        jmp cmm_LBB77_27
cmm_LBB77_37:
        cmp r14d, 255
        je cmm_LBB77_42
        cmp r15d, 6
        setae bl
        cmp r14d, 71
        sete al
        test bl, al
        je cmm_LBB77_45
        mov bl, 1
        cmp byte[r13 + 1], 73
        jne cmm_LBB77_54
        cmp byte[r13 + 2], 70
        jne cmm_LBB77_54
        push 1
        pop rdx
        mov rdi, r13
        mov esi, r15d
        jmp cmm_LBB77_44
cmm_LBB77_42:
        cmp byte[r13 + 1], -40
        jne cmm_LBB77_51
        mov rdi, r13
        mov esi, r15d
        xor edx, edx
cmm_LBB77_44:
        add rsp, 792
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL10img_pluginPKhjb
cmm_LBB77_45:
        cmp r14d, 80
        je cmm_LBB77_82
        cmp r14d, 66
        jne cmm_LBB77_52
        cmp byte[r13 + 1], 77
        mov rsi, r15
        jne cmm_LBB77_53
        cmp esi, 54
        jb cmm_LBB77_1
        mov edx, dword[r13 + 10]
        cmp edx, 54
        jb cmm_LBB77_1
        add r13, 14
        add esi, -14
        add edx, -14
        mov rdi, r13
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 792
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7img_dibPKhjjjj
cmm_LBB77_51:
        cmp r15d, 6
        setae bl
cmm_LBB77_52:
        mov rsi, r15
cmm_LBB77_53:
        cmp esi, 4
        mov r15, rsi
        jb cmm_LBB77_56
cmm_LBB77_54:
        mov rdi, r13
        call _ZL6img_bePKh
        cmp eax, -1991225785
        jne cmm_LBB77_56
        mov rdi, r13
        mov esi, r15d
        add rsp, 792
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL12img_read_pngPKhj
cmm_LBB77_56:
        test bl, bl
        je cmm_LBB77_106
        cmp word[r13], 0
        jne cmm_LBB77_106
        movzx eax, word[r13 + 2]
        dec eax
        cmp ax, 1
        ja cmm_LBB77_106
        movzx edx, word[r13 + 4]
        lea eax, [r15 - 6]
        shr eax, 4
        cmp eax, edx
        jb cmm_LBB77_106
        shl edx, 4
        lea edi, [rdx + 6]
        xor ebx, ebx
        mov r8d, 256
        xor esi, esi
        xor r9d, r9d
        mov qword[rbp - 104], r13
        mov qword[rbp - 64], r15
        mov qword[rbp - 48], rdx
        mov dword[rbp - 80], edi
cmm_LBB77_61:
        cmp rdx, rbx
        je cmm_LBB77_105
        movzx r14d, byte[r13 + rbx + 6]
        test r14d, r14d
        cmove r14d, r8d
        movzx r15d, byte[r13 + rbx + 7]
        test r15d, r15d
        cmove r15d, r8d
        cmp byte[r13 + rbx + 9], 0
        jne cmm_LBB77_64
        mov r12d, dword[r13 + rbx + 18]
        cmp r12d, edi
        setb al
        cmp dword[rbp - 64], r12d
        setb cl
        or cl, al
        je cmm_LBB77_66
cmm_LBB77_64:
        mov r14, rsi
        mov r13d, r9d
        mov r15, qword[rbp - 64]
cmm_LBB77_65:
        add rbx, 16
        mov rsi, r14
        mov r9d, r13d
        mov r13, qword[rbp - 104]
        jmp cmm_LBB77_61
cmm_LBB77_66:
        mov ecx, dword[r13 + rbx + 14]
        cmp ecx, 24
        jb cmm_LBB77_64
        mov rax, qword[rbp - 64]
        sub eax, r12d
        cmp ecx, eax
        ja cmm_LBB77_64
        mov dword[rbp - 96], ecx
        mov dword[rbp - 56], r9d
        mov qword[rbp - 72], rsi
        add r12, r13
        mov rdi, r12
        call _ZL6img_bePKh
        cmp eax, -1991225785
        jne cmm_LBB77_73
        lea rdi, [r12 + 16]
        call _ZL6img_bePKh
        cmp eax, r14d
        jne cmm_LBB77_77
        lea rdi, [r12 + 20]
        call _ZL6img_bePKh
        cmp eax, r15d
        jne cmm_LBB77_77
        imul r15d, r14d
        shl r15d, 6
        mov r13d, r15d
        or r13d, 32
        mov eax, dword[rbp - 56]
        cmp r13d, eax
        jbe cmm_LBB77_78
        mov rdi, r12
        mov esi, dword[rbp - 96]
        call _ZL12img_read_pngPKhj
        jmp cmm_LBB77_75
cmm_LBB77_73:
        mov eax, r15d
        imul eax, r14d
        shl eax, 6
        movzx r13d, word[r12 + 14]
        add r13d, eax
        mov eax, dword[rbp - 56]
        cmp r13d, eax
        jbe cmm_LBB77_78
        mov rdi, r12
        mov esi, dword[rbp - 96]
        xor edx, edx
        mov ecx, r14d
        mov r8d, r15d
        call _ZL7img_dibPKhjjjj
cmm_LBB77_75:
        mov r14, rax
        mov r15, qword[rbp - 64]
        test rax, rax
        mov rdi, qword[rbp - 72]
        mov eax, dword[rbp - 56]
        je cmm_LBB77_81
        call _ZL11img_destroym
        jmp cmm_LBB77_80
cmm_LBB77_77:
        mov r14, qword[rbp - 72]
        mov r13d, dword[rbp - 56]
        jmp cmm_LBB77_79
cmm_LBB77_78:
        mov r14, qword[rbp - 72]
        mov r13d, eax
cmm_LBB77_79:
        mov r15, qword[rbp - 64]
cmm_LBB77_80:
        mov rdx, qword[rbp - 48]
        mov edi, dword[rbp - 80]
        mov r8d, 256
        jmp cmm_LBB77_65
cmm_LBB77_81:
        mov r14, rdi
        mov r13d, eax
        jmp cmm_LBB77_80
cmm_LBB77_82:
        mov rsi, r15
        mov r15b, byte[r13 + 1]
        lea eax, [r15 - 53]
        cmp al, 1
        ja cmm_LBB77_53
        lea rax, [r13 + 2]
        mov qword[rbp - 728], rax
        cmp esi, 2
        je cmm_LBB77_1
        movzx eax, byte[rax]
        xor esi, esi
        cmp rax, 32
        ja cmm_LBB77_2
        mov rcx, 4294983168
        bt rcx, rax
        jae cmm_LBB77_2
        add r13, qword[rbp - 88]
        lea rbx, [rbp - 728]
        mov rdi, rbx
        mov rsi, r13
        call _ZL10img_numberRPKhS0_
        mov r14d, eax
        mov rdi, rbx
        mov rsi, r13
        call _ZL10img_numberRPKhS0_
        mov r12d, eax
        mov rdi, rbx
        mov rsi, r13
        call _ZL10img_numberRPKhS0_
        mov esi, r12d
        mov r12d, eax
        test r14d, r14d
        sete al
        test esi, esi
        sete cl
        or cl, al
        lea eax, [r12 - 256]
        cmp eax, -255
        setb al
        or al, cl
        jne cmm_LBB77_1
        mov edi, r14d
        xor eax, eax
        cmp r15b, 53
        setne al
        mov ecx, esi
        imul ecx, r14d
        lea rbx, [2*rax + 1]
        imul rcx, rbx
        mov r14, qword[rbp - 728]
        sub r13, r14
        cmp rcx, r13
        ja cmm_LBB77_1
        push 2
        pop rdx
        mov dword[rbp - 88], edi
        mov dword[rbp - 104], esi
        call _ZL10img_createjjj
        xor ecx, ecx
        test rax, rax
        je cmm_LBB77_1
        mov rsi, rax
        xor eax, eax
        cmp r15b, 53
        setne al
        mov qword[rbp - 64], rax
        mov eax, dword[rbp - 88]
        mov qword[rbp - 72], rsi
cmm_LBB77_90:
        cmp ecx, dword[rbp - 104]
        je cmm_LBB77_2
        mov r13, rcx
        xor r15d, r15d
cmm_LBB77_92:
        cmp eax, r15d
        je cmm_LBB77_97
        movzx eax, byte[r14]
        cmp r12d, eax
        jb cmm_LBB77_254
        mov rcx, qword[rbp - 64]
        movzx edi, byte[r14 + rcx]
        cmp r12d, edi
        jb cmm_LBB77_254
        movzx esi, byte[r14 + rbx - 1]
        cmp r12d, esi
        jb cmm_LBB77_254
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
        mov rdi, qword[rbp - 72]
        mov esi, r15d
        mov edx, r13d
        call _ZL9img_storeP12libimg_imagejjj
        mov eax, dword[rbp - 88]
        inc r15d
        jmp cmm_LBB77_92
cmm_LBB77_97:
        mov rcx, r13
        inc ecx
        mov rsi, qword[rbp - 72]
        jmp cmm_LBB77_90
cmm_LBB77_98:
        cmp byte[r13 + 1], 77
        jne cmm_LBB77_1
        mov dword[rbp - 712], 1
        movzx eax, word[r13 + 2]
        rol ax, 8
        mov r14b, 1
        push 1
        pop r12
cmm_LBB77_100:
        cmp ax, 42
        jne cmm_LBB77_1
        lea rdi, [r13 + 4]
        mov esi, r12d
        call _ZN8kiv_tiffL10tiff_dwordEPKhi
        mov ecx, eax
        cmp r15d, eax
        setb dl
        mov rax, rbx
        sub rax, rcx
        cmp rax, 2
        setb sil
        or sil, dl
        jne cmm_LBB77_1
        cmp ecx, 8
        jb cmm_LBB77_1
        test r14b, r14b
        je cmm_LBB77_202
        movzx edx, word[r13 + rcx]
        rol dx, 8
        jmp cmm_LBB77_203
cmm_LBB77_105:
        test rsi, rsi
        jne cmm_LBB77_2
cmm_LBB77_106:
        cmp r15d, 18
        jb cmm_LBB77_110
        cmp byte[r13 + 1], 0
        jne cmm_LBB77_110
        movzx r14d, byte[r13 + 17]
        cmp r14d, 63
        ja cmm_LBB77_110
        movzx ebx, byte[r13]
        lea eax, [r15 - 18]
        cmp eax, ebx
        jae cmm_LBB77_149
cmm_LBB77_110:
        movzx eax, word[r13]
        test ax, ax
        jne cmm_LBB77_116
        lea rax, [rbp - 184]
        mov qword[rax], r13
        lea rcx, [rbp - 248]
        mov dword[rcx], r15d
        lea rdx, [rbp - 328]
        mov dword[rdx], 2
        lea r14, [rbp - 728]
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
        mov esi, -65535
        cmp edx, esi
        setb dl
        add ecx, eax
        cmp ecx, esi
        setb cl
        or cl, dl
        jne cmm_LBB77_115
        lea ecx, [rbx + 7]
        shr ecx, 3
        imul ecx, eax
        mov edx, dword[rbp - 248]
        sub edx, dword[rbp - 328]
        cmp ecx, edx
        jne cmm_LBB77_115
        push 6
        pop rdx
        mov edi, ebx
        mov esi, eax
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB77_115
        mov rdi, qword[rax + 40]
        mov rbx, rax
        mov esi, dword[rbp - 328]
        mov edx, dword[rbp - 248]
        sub edx, esi
        add rsi, qword[rbp - 184]
        call _ZL6memmovmmj
        mov rsi, rbx
        jmp cmm_LBB77_2
cmm_LBB77_115:
        mov al, byte[r13]
cmm_LBB77_116:
        cmp al, 47
        mov rdx, qword[rbp - 88]
        ja cmm_LBB77_290
        movzx eax, al
        mov rcx, 140776143076864
        bt rcx, rax
        jae cmm_LBB77_290
        mov qword[rbp - 64], r15
        lea rcx, [rbp - 728]
        mov qword[rcx], r13
        mov qword[rbp - 104], r13
        lea rax, [rdx + r13]
        mov qword[rcx + 8], rax
        mov qword[rbp - 48], 0
        xor eax, eax
        xor r12d, r12d
        mov qword[rbp - 72], 0
cmm_LBB77_119:
        mov qword[rbp - 56], rax
        mov ecx, r12d
cmm_LBB77_120:
        mov r12d, ecx
cmm_LBB77_121:
        lea r15, [rbp - 728]
        mov rdi, r15
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r14d, edx
        mov rdi, rax
        mov esi, edx
        lea rdx, [cmm_L_str_58]
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB77_136
        mov rdi, r15
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rdi, rax
        mov esi, edx
        lea rdx, [cmm_L_str_59]
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB77_289
        mov rdi, r15
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov r13, rax
        mov ebx, edx
        mov rdi, r15
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov r15, rax
        mov r14d, edx
        test r12d, r12d
        jne cmm_LBB77_132
        xor r12d, r12d
        cmp ebx, 7
        jb cmm_LBB77_121
        mov r12d, ebx
        lea rdi, [r12 + r13]
        add rdi, -6
        push 6
        pop rsi
        lea rdx, [cmm_L_str_60]
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        jne cmm_LBB77_129
        mov rdi, r13
        add rdi, r12
        cmp ebx, 7
        mov r12d, 0
        je cmm_LBB77_121
        add rdi, -7
        push 7
        pop rsi
        lea rdx, [cmm_L_str_61]
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB77_121
        push -7
        jmp cmm_LBB77_130
cmm_LBB77_129:
        push -6
cmm_LBB77_130:
        pop r12
        xor ecx, ecx
        mov qword[rbp - 72], r13
        add r12d, ebx
        je cmm_LBB77_120
cmm_LBB77_132:
        mov rdi, r13
        mov esi, ebx
        mov rdx, qword[rbp - 72]
        mov qword[rbp - 72], rdx
        mov ecx, r12d
        lea r8, [cmm_L_str_60]
        call _ZN7kiv_xbmL5fieldENS_9xbm_tokenES0_PKc
        test eax, eax
        jne cmm_LBB77_135
        mov rdi, r13
        mov esi, ebx
        mov rdx, qword[rbp - 72]
        mov ecx, r12d
        lea r8, [cmm_L_str_61]
        call _ZN7kiv_xbmL5fieldENS_9xbm_tokenES0_PKc
        mov ecx, r12d
        test eax, eax
        je cmm_LBB77_120
        mov rdi, r15
        mov esi, r14d
        mov edx, 8192
        call _ZN7kiv_xbmL6numberENS_9xbm_tokenEj
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 56]
        jmp cmm_LBB77_119
cmm_LBB77_135:
        mov rdi, r15
        mov esi, r14d
        mov edx, 8192
        call _ZN7kiv_xbmL6numberENS_9xbm_tokenEj
        jmp cmm_LBB77_119
cmm_LBB77_136:
        mov eax, 8192
        mov ecx, 8192
        sub ecx, dword[rbp - 56]
        sub eax, dword[rbp - 48]
        or eax, ecx
        cmp eax, 8191
        ja cmm_LBB77_289
        lea rdx, [cmm_L_str_62]
        mov rdi, rbx
        mov esi, r14d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB77_289
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r15d, edx
        lea rdx, [cmm_L_str_63]
        mov rdi, rax
        mov esi, r15d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB77_140
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r15d, edx
cmm_LBB77_140:
        lea rdx, [cmm_L_str_64]
        mov rdi, rbx
        mov esi, r15d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB77_142
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r15d, edx
cmm_LBB77_142:
        lea rdx, [cmm_L_str_65]
        mov rdi, rbx
        mov esi, r15d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        mov r14d, eax
        test eax, eax
        jne cmm_LBB77_144
        lea rdx, [cmm_L_str_66]
        mov rdi, rbx
        mov esi, r15d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB77_289
cmm_LBB77_144:
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        lea r8, [cmm_L_str_67]
        mov rdi, rax
        mov esi, edx
        mov rdx, qword[rbp - 72]
        mov ecx, r12d
        call _ZN7kiv_xbmL5fieldENS_9xbm_tokenES0_PKc
        test eax, eax
        je cmm_LBB77_289
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        lea rcx, [cmm_L_str_68]
        mov rdi, rax
        mov esi, edx
        mov rdx, rcx
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB77_289
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        test edx, edx
        je cmm_LBB77_183
        mov r15d, edx
        movzx edi, byte[rbx]
        call _ZN7kiv_xbmL7is_nameEj
        test eax, eax
        je cmm_LBB77_184
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r15d, edx
        jmp cmm_LBB77_184
cmm_LBB77_149:
        movzx r12d, byte[r13 + 2]
        cmp r12d, 11
        ja cmm_LBB77_110
        mov eax, 3084
        bt eax, r12d
        jae cmm_LBB77_110
        mov eax, r12d
        and al, -9
        movzx ecx, word[r13 + 12]
        mov dword[rbp - 56], ecx
        movzx ecx, word[r13 + 14]
        mov dword[rbp - 48], ecx
        movzx ecx, byte[r13 + 16]
        mov byte[rbp - 80], al
        cmp al, 3
        mov dword[rbp - 112], ecx
        jne cmm_LBB77_154
        cmp ecx, 8
        mov eax, ecx
        je cmm_LBB77_156
        cmp eax, 16
        jne cmm_LBB77_110
        jmp cmm_LBB77_156
cmm_LBB77_154:
        cmp ecx, 32
        ja cmm_LBB77_110
        mov eax, dword[rbp - 112]
        mov rcx, 4311810048
        bt rcx, rax
        mov eax, dword[rbp - 112]
        jae cmm_LBB77_110
cmm_LBB77_156:
        mov ecx, r14d
        and ecx, 15
        mov dword[rbp - 120], ecx
        je cmm_LBB77_160
        cmp byte[rbp - 80], 3
        setne cl
        cmp eax, 16
        sete dl
        push 1
        pop rax
        test cl, dl
        jne cmm_LBB77_159
        mov al, byte[rbp - 80]
        xor al, 3
        mov edx, dword[rbp - 112]
        cmp dl, 32
        sete cl
        xor dl, 16
        or dl, al
        sete al
        or al, cl
        movzx eax, al
        shl eax, 3
cmm_LBB77_159:
        cmp dword[rbp - 120], eax
        jne cmm_LBB77_110
cmm_LBB77_160:
        mov eax, dword[rbp - 48]
        imul eax, dword[rbp - 56]
        mov qword[rbp - 144], rax
        add eax, -16777216
        cmp eax, -16777215
        mov eax, dword[rbp - 112]
        jb cmm_LBB77_110
        shr eax, 3
        mov dword[rbp - 96], eax
        cmp r12b, 9
        ja cmm_LBB77_163
        mov rax, qword[rbp - 144]
        imul eax, dword[rbp - 96]
        mov rcx, qword[rbp - 88]
        sub rcx, rbx
        add rcx, -18
        cmp rcx, rax
        jb cmm_LBB77_110
cmm_LBB77_163:
        push 3
        pop rdx
        mov edi, dword[rbp - 56]
        mov esi, dword[rbp - 48]
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB77_110
        mov rsi, rax
        mov qword[rbp - 64], r15
        mov rax, qword[rbp - 88]
        add rax, r13
        mov qword[rbp - 192], rax
        mov qword[rbp - 104], r13
        lea r15, [rbx + r13]
        add r15, 18
        xor r13d, r13d
        mov qword[rbp - 72], rsi
        mov dword[rbp - 168], r12d
cmm_LBB77_165:
        mov rax, qword[rbp - 144]
        sub eax, r13d
        jbe cmm_LBB77_268
        cmp r15, qword[rbp - 192]
        jae cmm_LBB77_268
        xor ecx, ecx
        cmp r12b, 10
        jb cmm_LBB77_169
        movzx ecx, byte[r15]
        inc r15
cmm_LBB77_169:
        mov ebx, ecx
        and ebx, 127
        inc ebx
        cmp r12b, 10
        cmovb ebx, dword[rbp - 144]
        cmp ebx, eax
        ja cmm_LBB77_268
        cmp ecx, 128
        push 1
        pop rax
        mov edx, eax
        cmovb edx, ebx
        imul edx, dword[rbp - 96]
        mov rax, qword[rbp - 192]
        sub rax, r15
        mov qword[rbp - 224], rdx
        cmp rax, rdx
        jb cmm_LBB77_268
        xor r12d, r12d
        mov dword[rbp - 128], ecx
cmm_LBB77_172:
        sub ebx, 1
        jb cmm_LBB77_182
        cmp ecx, 128
        mov ecx, 0
        cmovb ecx, r12d
        cmp byte[rbp - 80], 3
        jne cmm_LBB77_176
        movzx eax, byte[r15 + rcx]
        imul edi, eax, 65793
        cmp dword[rbp - 120], 0
        je cmm_LBB77_180
        movzx ecx, byte[r15 + rcx + 1]
        jmp cmm_LBB77_181
cmm_LBB77_176:
        movzx eax, word[r15 + rcx]
        cmp dword[rbp - 112], 16
        jne cmm_LBB77_178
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
        jmp cmm_LBB77_181
cmm_LBB77_178:
        movzx edi, byte[r15 + rcx + 2]
        shl edi, 16
        or edi, eax
        cmp dword[rbp - 120], 0
        je cmm_LBB77_180
        movzx ecx, byte[r15 + rcx + 3]
        jmp cmm_LBB77_181
cmm_LBB77_180:
        mov ecx, 255
cmm_LBB77_181:
        mov eax, r13d
        xor edx, edx
        mov r8d, dword[rbp - 56]
        div r8d
        mov esi, edx
        not esi
        add esi, r8d
        test r14b, 16
        cmove esi, edx
        mov edx, eax
        not edx
        add edx, dword[rbp - 48]
        cmp r14b, 32
        cmovae edx, eax
        shl ecx, 24
        or ecx, edi
        mov rdi, qword[rbp - 72]
        call _ZL9img_storeP12libimg_imagejjj
        inc r13d
        add r12d, dword[rbp - 96]
        mov ecx, dword[rbp - 128]
        jmp cmm_LBB77_172
cmm_LBB77_182:
        add r15, qword[rbp - 224]
        mov rsi, qword[rbp - 72]
        mov r12d, dword[rbp - 168]
        jmp cmm_LBB77_165
cmm_LBB77_183:
        xor r15d, r15d
cmm_LBB77_184:
        lea rdx, [cmm_L_str_69]
        mov rdi, rbx
        mov esi, r15d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB77_289
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        lea rcx, [cmm_L_str_70]
        mov rdi, rax
        mov esi, edx
        mov rdx, rcx
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB77_289
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        lea rcx, [cmm_L_str_71]
        mov rdi, rax
        mov esi, edx
        mov rdx, rcx
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB77_289
        mov rax, qword[rbp - 728]
        mov rcx, qword[rbp - 720]
        mov qword[rbp - 176], rcx
        mov qword[rbp - 184], rax
        push 3
        pop rdx
        mov r12, qword[rbp - 56]
        mov edi, r12d
        mov r15, qword[rbp - 48]
        mov esi, r15d
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB77_289
        lea r14d, [8*r14 + 8]
        mov r13, qword[rax + 40]
        mov rdx, qword[rbp - 184]
        mov rcx, qword[rbp - 176]
        lea rsi, [rbp - 728]
        mov qword[rsi + 8], rcx
        mov qword[rsi], rdx
        mov ecx, r14d
        push -1
        pop rdx
        shl edx, cl
        not edx
        mov dword[rbp - 80], edx
        mov ebx, r12d
        mov edx, r15d
        lea rcx, [4*rbx]
        mov qword[rbp - 144], rcx
        xor esi, esi
        mov r15d, 16777215
        mov qword[rbp - 192], r13
        mov rcx, r12
        mov qword[rbp - 72], rax
        mov qword[rbp - 96], rdx
cmm_LBB77_189:
        cmp rsi, rdx
        je cmm_LBB77_282
        inc rsi
        mov qword[rbp - 128], rsi
        xor r12d, r12d
cmm_LBB77_191:
        cmp r12d, ecx
        jae cmm_LBB77_201
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rdi, rax
        mov esi, edx
        mov edx, dword[rbp - 80]
        call _ZN7kiv_xbmL6numberENS_9xbm_tokenEj
        cmp eax, dword[rbp - 80]
        ja cmm_LBB77_288
        mov r12d, r12d
        xor ecx, ecx
cmm_LBB77_194:
        cmp ecx, r14d
        jae cmm_LBB77_197
        cmp r12, rbx
        jae cmm_LBB77_197
        bt eax, ecx
        mov edx, 0
        cmovae edx, r15d
        mov dword[r13 + 4*r12], edx
        inc ecx
        inc r12
        jmp cmm_LBB77_194
cmm_LBB77_197:
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rdi, rax
        mov r8d, edx
        mov rax, qword[rbp - 128]
        cmp rax, qword[rbp - 96]
        jb cmm_LBB77_199
        cmp r12, rbx
        jae cmm_LBB77_200
cmm_LBB77_199:
        mov qword[rbp - 120], rdi
        mov rdi, qword[rbp - 120]
        mov esi, r8d
        lea rdx, [cmm_L_str_72]
        mov dword[rbp - 112], r8d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        mov r8d, dword[rbp - 112]
        mov rdi, qword[rbp - 120]
        test eax, eax
        je cmm_LBB77_288
cmm_LBB77_200:
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 96]
        jmp cmm_LBB77_191
cmm_LBB77_201:
        add r13, qword[rbp - 144]
        mov rsi, qword[rbp - 128]
        jmp cmm_LBB77_189
cmm_LBB77_202:
        movzx edx, word[r13 + rcx]
cmm_LBB77_203:
        movzx esi, dx
        imul rdx, rsi, 12
        add rdx, 6
        cmp rdx, rax
        ja cmm_LBB77_1
        lea rdi, [rcx + r13]
        add rdi, 10
        mov qword[rbp - 80], r14
        mov qword[rbp - 104], r13
        mov qword[rbp - 64], r15
        mov qword[rbp - 88], rbx
        mov qword[rbp - 48], r12
cmm_LBB77_205:
        sub esi, 1
        jb cmm_LBB77_255
        test r14b, r14b
        je cmm_LBB77_208
        movzx eax, word[rdi - 8]
        rol ax, 8
        jmp cmm_LBB77_209
cmm_LBB77_208:
        movzx eax, word[rdi - 8]
cmm_LBB77_209:
        cmp ax, 256
        je cmm_LBB77_232
        movzx eax, ax
        cmp eax, 339
        je cmm_LBB77_226
        cmp eax, 258
        je cmm_LBB77_238
        cmp eax, 259
        je cmm_LBB77_229
        cmp eax, 262
        je cmm_LBB77_227
        cmp eax, 266
        je cmm_LBB77_228
        cmp eax, 273
        je cmm_LBB77_240
        cmp eax, 274
        je cmm_LBB77_239
        cmp eax, 277
        je cmm_LBB77_231
        cmp eax, 278
        je cmm_LBB77_237
        cmp eax, 279
        je cmm_LBB77_235
        cmp eax, 284
        je cmm_LBB77_236
        cmp eax, 317
        je cmm_LBB77_234
        cmp eax, 320
        je cmm_LBB77_230
        cmp eax, 338
        je cmm_LBB77_233
        cmp eax, 257
        jne cmm_LBB77_253
        push 1
        jmp cmm_LBB77_241
cmm_LBB77_226:
        push 15
        jmp cmm_LBB77_241
cmm_LBB77_227:
        push 4
        jmp cmm_LBB77_241
cmm_LBB77_228:
        push 5
        jmp cmm_LBB77_241
cmm_LBB77_229:
        push 3
        jmp cmm_LBB77_241
cmm_LBB77_230:
        push 13
        jmp cmm_LBB77_241
cmm_LBB77_231:
        push 8
        jmp cmm_LBB77_241
cmm_LBB77_232:
        xor ebx, ebx
        jmp cmm_LBB77_242
cmm_LBB77_233:
        push 14
        jmp cmm_LBB77_241
cmm_LBB77_234:
        push 12
        jmp cmm_LBB77_241
cmm_LBB77_235:
        push 10
        jmp cmm_LBB77_241
cmm_LBB77_236:
        push 11
        jmp cmm_LBB77_241
cmm_LBB77_237:
        push 9
        jmp cmm_LBB77_241
cmm_LBB77_238:
        push 2
        jmp cmm_LBB77_241
cmm_LBB77_239:
        push 7
        jmp cmm_LBB77_241
cmm_LBB77_240:
        push 6
cmm_LBB77_241:
        pop rbx
cmm_LBB77_242:
        test r14b, r14b
        mov qword[rbp - 56], rsi
        je cmm_LBB77_244
        movzx r15d, word[rdi - 6]
        rol r15w, 8
        jmp cmm_LBB77_245
cmm_LBB77_244:
        movzx r15d, word[rdi - 6]
cmm_LBB77_245:
        mov qword[rbp - 72], rdi
        add rdi, -4
        mov esi, r12d
        call _ZN8kiv_tiffL10tiff_dwordEPKhi
        mov r14d, eax
        lea eax, [r15 - 5]
        cmp ax, -2
        jb cmm_LBB77_1
        test r14d, r14d
        je cmm_LBB77_1
        shl ebx, 4
        lea rax, [rbp - 704]
        cmp qword[rax + rbx], 0
        mov esi, 0
        jne cmm_LBB77_2
        xor r12d, r12d
        cmp r15w, 3
        sete al
        setne r15b
        mov r13d, r14d
        mov cl, 2
        sub cl, al
        shl r13, cl
        mov rdi, qword[rbp - 72]
        mov rax, rdi
        cmp r13, 5
        jb cmm_LBB77_252
        mov rsi, qword[rbp - 48]
        call _ZN8kiv_tiffL10tiff_dwordEPKhi
        cmp dword[rbp - 64], eax
        jb cmm_LBB77_1
        mov eax, eax
        mov rcx, qword[rbp - 88]
        sub rcx, rax
        mov esi, 0
        cmp r13, rcx
        ja cmm_LBB77_2
        add rax, qword[rbp - 104]
        mov rdi, qword[rbp - 72]
cmm_LBB77_252:
        lea rcx, [rbp - 704]
        add rbx, rcx
        mov r12b, r15b
        lea ecx, [2*r12 + 2]
        mov qword[rbx], rax
        mov dword[rbx + 8], r14d
        mov dword[rbx + 12], ecx
        mov r12, qword[rbp - 48]
        mov r14, qword[rbp - 80]
        mov rsi, qword[rbp - 56]
cmm_LBB77_253:
        add rdi, 12
        jmp cmm_LBB77_205
cmm_LBB77_254:
        mov rdi, qword[rbp - 72]
        call _ZL11img_destroym
        jmp cmm_LBB77_1
cmm_LBB77_255:
        lea r15, [rbp - 728]
        mov rdi, r15
        xor esi, esi
        xor edx, edx
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov r12d, eax
        mov dword[r15 + 280], eax
        push 1
        pop r13
        mov rdi, r15
        mov esi, r13d
        xor edx, edx
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov ebx, eax
        mov dword[r15 + 284], eax
        push 8
        pop rsi
        mov rdi, r15
        mov edx, r13d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov qword[rbp - 104], rax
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
        mov edx, r13d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov dword[rbp - 48], eax
        mov dword[r15 + 292], eax
        push 11
        pop rsi
        mov rdi, r15
        mov edx, r13d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov qword[rbp - 64], rax
        mov dword[r15 + 316], eax
        push 5
        pop rsi
        mov rdi, r15
        mov edx, r13d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov dword[rbp - 56], eax
        mov dword[r15 + 300], eax
        push 12
        pop rsi
        mov rdi, r15
        mov edx, r13d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov qword[rbp - 80], rax
        mov dword[r15 + 320], eax
        push 7
        pop rsi
        mov rdi, r15
        mov edx, r13d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov qword[rbp - 72], rax
        mov dword[r15 + 304], eax
        push 9
        pop rsi
        mov rdi, r15
        mov edx, ebx
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov r14d, eax
        mov dword[r15 + 312], eax
        push 14
        pop rsi
        mov rdi, r15
        xor edx, edx
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov dword[r15 + 324], eax
        test r12d, r12d
        je cmm_LBB77_1
        cmp r12d, 65536
        setae sil
        lea ecx, [rbx - 65536]
        cmp ecx, -65535
        setb cl
        mov edx, ebx
        imul edx, r12d
        cmp edx, 16777216
        setae dl
        or cl, sil
        test r14d, r14d
        sete sil
        or sil, cl
        or sil, dl
        jne cmm_LBB77_1
        mov dword[rbp - 96], r14d
        mov qword[rbp - 120], rbx
        mov dword[rbp - 128], r12d
        xor esi, esi
        cmp dword[rbp - 88], 3
        ja cmm_LBB77_2
        cmp dword[rbp - 552], 1
        ja cmm_LBB77_2
        mov dword[rbp - 112], eax
        mov rax, qword[rbp - 64]
        add eax, -3
        xor esi, esi
        cmp eax, -2
        jb cmm_LBB77_2
        mov rax, qword[rbp - 72]
        add eax, -9
        cmp eax, -8
        jb cmm_LBB77_1
        mov rax, qword[rbp - 104]
        add eax, -5
        cmp eax, -4
        jb cmm_LBB77_1
        cmp dword[rbp - 112], 2
        mov esi, 0
        ja cmm_LBB77_2
        cmp dword[rbp - 56], 1
        jne cmm_LBB77_313
        mov rax, qword[rbp - 80]
        dec eax
        cmp eax, 1
        ja cmm_LBB77_1
        cmp dword[rbp - 48], 5
        ja cmm_LBB77_267
        push 38
        pop rax
        mov ecx, dword[rbp - 48]
        bt eax, ecx
        jb cmm_LBB77_314
cmm_LBB77_267:
        cmp dword[rbp - 48], 32773
        jne cmm_LBB77_1
        jmp cmm_LBB77_314
cmm_LBB77_268:
        cmp dword[rbp - 144], r13d
        je cmm_LBB77_2
        mov rdi, rsi
        call _ZL11img_destroym
        mov r13, qword[rbp - 104]
        mov r15, qword[rbp - 64]
        jmp cmm_LBB77_110
cmm_LBB77_270:
        cmp byte[rbx], 118
        jne cmm_LBB77_1
        cmp byte[r13 + 10], 48
        jne cmm_LBB77_1
        cmp byte[r13 + 11], 48
        jne cmm_LBB77_1
        movzx r12d, byte[r13 + 12]
        lea eax, [r12 - 49]
        cmp al, 2
        ja cmm_LBB77_1
        add r12d, -48
        jmp cmm_LBB77_21
cmm_LBB77_275:
        mov ecx, dword[rbp - 120]
        mov dword[rbp - 672], ecx
        mov rax, qword[rbp - 96]
        mov qword[rbp - 712], rax
        mov eax, dword[rbp - 80]
        mov dword[rbp - 680], eax
        test ecx, ecx
        sete al
        test byte[rbp - 48], al
        jne cmm_LBB77_1
        mov rbx, qword[rbp - 184]
        mov r15, qword[rbp - 176]
        mov qword[rbp - 720], rbx
        sub r15, rbx
        xor r14d, r14d
        mov qword[rbp - 224], rbx
cmm_LBB77_277:
        cmp r15, 4
        jb cmm_LBB77_1
        test rbx, rbx
        je cmm_LBB77_1
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test eax, eax
        je cmm_LBB77_320
        cmp dword[rbp - 64], eax
        jbe cmm_LBB77_1
        add rbx, 4
        add r15, -4
        cmp r14d, 254
        lea r14, [r14 + 1]
        ja cmm_LBB77_1
        jmp cmm_LBB77_277
cmm_LBB77_282:
        lea rdx, [cmm_L_str_72]
        mov rbx, rdi
        mov r14d, r8d
        mov esi, r8d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB77_284
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r14d, edx
cmm_LBB77_284:
        lea rdx, [cmm_L_str_73]
        mov rdi, rbx
        mov esi, r14d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB77_288
        mov rcx, qword[rbp - 56]
        imul ecx, dword[rbp - 48]
        xor eax, eax
        mov rdx, qword[rbp - 192]
cmm_LBB77_286:
        cmp rcx, rax
        je cmm_LBB77_506
        mov byte[rdx + 4*rax + 3], -1
        inc rax
        jmp cmm_LBB77_286
cmm_LBB77_288:
        mov rdi, qword[rbp - 72]
        call _ZL11img_destroym
cmm_LBB77_289:
        mov r13, qword[rbp - 104]
        mov r15, qword[rbp - 64]
        mov rdx, qword[rbp - 88]
cmm_LBB77_290:
        cmp r15d, 6929
        je cmm_LBB77_292
        cmp r15d, 6912
        jne cmm_LBB77_1
cmm_LBB77_292:
        push 2
        pop rax
        lea rcx, [rdx + r13]
        lea rbx, [rdx + r13]
        add rbx, -6912
        mov rdx, -768
        push 1
        pop r15
        push 32
        pop rsi
        mov dword[rbp - 64], esi
cmm_LBB77_293:
        xor r14d, r14d
        test rdx, rdx
        je cmm_LBB77_296
        cmp byte[rcx + rdx], 0
        lea rdx, [rdx + 1]
        jns cmm_LBB77_293
        mov r15d, eax
        jmp cmm_LBB77_297
cmm_LBB77_296:
        mov dword[rbp - 64], 0
cmm_LBB77_297:
        lea eax, [r15 - 1]
        mov dword[rbp - 72], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], r15
cmm_LBB77_298:
        cmp r14d, r15d
        je cmm_LBB77_310
        mov edi, 256
        mov esi, 192
        push 3
        pop rdx
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB77_311
        test r14d, r14d
        je cmm_LBB77_302
        mov rcx, qword[rbp - 88]
        mov qword[rcx + 16], rax
        mov qword[rax + 24], rcx
        jmp cmm_LBB77_303
cmm_LBB77_302:
        mov qword[rbp - 88], rax
cmm_LBB77_303:
        mov ecx, dword[rbp - 72]
        mov dword[rax + 64], ecx
        mov ecx, dword[rbp - 64]
        mov dword[rax + 68], ecx
        mov r15, qword[rax + 40]
        mov r13, r15
        xor r12d, r12d
cmm_LBB77_304:
        cmp r12, 192
        je cmm_LBB77_306
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        mov ecx, r14d
        call cmm_spectrum_row
        inc r12
        add r13, 1024
        jmp cmm_LBB77_304
cmm_LBB77_306:
        xor eax, eax
cmm_LBB77_307:
        cmp rax, 49152
        je cmm_LBB77_309
        mov byte[r15 + 4*rax + 3], -1
        inc rax
        jmp cmm_LBB77_307
cmm_LBB77_309:
        inc r14d
        mov r15, qword[rbp - 104]
        jmp cmm_LBB77_298
cmm_LBB77_310:
        mov r14d, r15d
        mov rbx, qword[rbp - 88]
        jmp cmm_LBB77_312
cmm_LBB77_311:
        mov rbx, qword[rbp - 88]
        mov rdi, rbx
        call _ZL11img_destroym
cmm_LBB77_312:
        xor esi, esi
        cmp r14d, r15d
        cmovae rsi, rbx
        jmp cmm_LBB77_2
cmm_LBB77_313:
        mov eax, dword[rbp - 48]
        xor eax, 2
        mov ecx, dword[rbp - 56]
        xor ecx, 2
        or ecx, eax
        sete al
        mov rcx, qword[rbp - 80]
        dec ecx
        cmp ecx, 2
        setb cl
        test al, cl
        je cmm_LBB77_1
cmm_LBB77_314:
        mov ebx, dword[rbp - 664]
        mov r12d, r13d
        test ebx, ebx
        je cmm_LBB77_317
        cmp ebx, dword[rbp - 104]
        jne cmm_LBB77_1
        lea rdi, [rbp - 728]
        push 2
        pop rsi
        xor edx, edx
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        mov r12d, eax
cmm_LBB77_317:
        lea r14, [rbp - 728]
        mov dword[r14 + 288], r12d
        push 2
        pop r15
cmm_LBB77_318:
        cmp r13d, ebx
        jae cmm_LBB77_324
        mov rdi, r14
        mov esi, r15d
        mov edx, r13d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        inc r13d
        cmp eax, r12d
        jne cmm_LBB77_1
        jmp cmm_LBB77_318
cmm_LBB77_320:
        mov dword[rbp - 676], r14d
        add r15, -4
        add rbx, 4
cmm_LBB77_321:
        sub r15, 4
        jb cmm_LBB77_1
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test eax, eax
        je cmm_LBB77_328
        add rbx, 4
        cmp dword[rbp - 64], eax
        jbe cmm_LBB77_1
        jmp cmm_LBB77_321
cmm_LBB77_324:
        mov ebx, dword[rbp - 456]
        test ebx, ebx
        setne al
        cmp ebx, dword[rbp - 104]
        setne cl
        test al, cl
        jne cmm_LBB77_1
        lea r14, [rbp - 728]
        push 15
        pop r15
        xor r13d, r13d
cmm_LBB77_326:
        cmp ebx, r13d
        je cmm_LBB77_333
        mov rdi, r14
        mov esi, r15d
        mov edx, r13d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        inc r13d
        cmp eax, 1
        jne cmm_LBB77_1
        jmp cmm_LBB77_326
cmm_LBB77_328:
        mov edi, 20480
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 264], rax
        test rax, rax
        je cmm_LBB77_1
        push 3
        pop rdx
        mov edi, dword[rbp - 128]
        mov rsi, qword[rbp - 112]
        call _ZL10img_createjjj
        mov qword[rbp - 72], rax
        test rax, rax
        je cmm_LBB77_503
        mov rax, qword[rbp - 72]
        mov rax, qword[rax + 40]
        mov qword[rbp - 144], rax
        mov ecx, dword[rbp - 128]
        mov eax, dword[rbp - 112]
        mov qword[rbp - 808], rax
        mov qword[rbp - 160], rcx
        imul rax, rcx
        xor ecx, ecx
        mov rdx, qword[rbp - 144]
cmm_LBB77_331:
        cmp rax, rcx
        je cmm_LBB77_340
        and dword[rdx + 4*rcx], 0
        inc rcx
        jmp cmm_LBB77_331
cmm_LBB77_333:
        cmp r12d, 16
        ja cmm_LBB77_1
        mov eax, 65814
        bt eax, r12d
        mov esi, 0
        jae cmm_LBB77_2
        cmp dword[rbp - 48], 2
        jne cmm_LBB77_507
        cmp dword[rbp - 80], 1
        jne cmm_LBB77_1
        cmp dword[rbp - 104], 1
        jne cmm_LBB77_1
        cmp dword[rbp - 88], 1
        ja cmm_LBB77_1
        cmp r12d, 1
        mov esi, 0
        mov rdi, qword[rbp - 104]
        jne cmm_LBB77_2
        jmp cmm_LBB77_515
cmm_LBB77_340:
        mov rax, qword[rbp - 264]
        add rax, 16384
        mov qword[rbp - 792], rax
        mov eax, 536870880
        mov qword[rbp - 800], rax
        push 1
        pop rax
        mov dword[rbp - 112], eax
        mov qword[rbp - 384], r14
cmm_LBB77_341:
        sub qword[rbp - 384], 1
        jb cmm_LBB77_504
        lea edi, [4*r14 - 4]
        add rdi, qword[rbp - 224]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, 26
        jb cmm_LBB77_502
        cmp dword[rbp - 64], eax
        jbe cmm_LBB77_502
        mov ebx, eax
        mov rax, qword[rbp - 192]
        mov qword[rbp - 176], rax
        mov rax, qword[rbp - 88]
        sub eax, ebx
        cmp eax, 12
        jb cmm_LBB77_502
        mov r14, qword[rbp - 104]
        lea rdi, [r14 + rbx]
        lea rax, [r14 + rbx]
        add rax, 12
        mov qword[rbp - 184], rax
        mov qword[rbp - 248], rdi
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov r15d, eax
        lea rdi, [r14 + rbx]
        add rdi, 4
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 148], eax
        lea rdi, [r14 + rbx]
        add rdi, 8
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov qword[rbp - 216], rax
        mov dword[rbp - 132], r15d
        test r15d, r15d
        je cmm_LBB77_502
        cmp dword[rbp - 148], 0
        je cmm_LBB77_502
        mov rax, qword[rbp - 216]
        shr eax, 1
        cmp eax, dword[rbp - 56]
        jne cmm_LBB77_502
        lea rdi, [rbp - 184]
        call _ZN7kiv_xcfL10xcf_stringEPNS_6CursorE
        test eax, eax
        je cmm_LBB77_502
        mov eax, dword[rbp - 148]
        mov dword[rbp - 200], eax
        mov dword[rbp - 228], 255
        mov dword[rbp - 128], 0
        mov dword[rbp - 80], 0
        xor ecx, ecx
        push 1
        pop rsi
        mov edx, esi
        xor edi, edi
        xor r8d, r8d
cmm_LBB77_350:
        mov r12d, r8d
        mov eax, edi
        mov qword[rbp - 48], rax
        mov ebx, esi
        mov r13d, edx
        mov r15d, ecx
        lea rdi, [rbp - 184]
        lea rsi, [rbp - 328]
        lea rdx, [rbp - 280]
        lea rcx, [rbp - 248]
        xor r8d, r8d
        call _ZN7kiv_xcfL12xcf_propertyEPNS_6CursorEPjS2_PPKhi
        test eax, eax
        je cmm_LBB77_502
        mov r14d, dword[rbp - 328]
        cmp r14d, 29
        ja cmm_LBB77_364
        mov eax, 10688
        bt eax, r14d
        jae cmm_LBB77_360
        cmp dword[rbp - 280], 4
        jne cmm_LBB77_502
        mov rdi, qword[rbp - 248]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov ecx, eax
        mov edx, r13d
        mov esi, ebx
        mov rdi, qword[rbp - 48]
        mov r8d, r12d
        cmp r14d, 13
        je cmm_LBB77_350
        mov ecx, r15d
        mov edx, r13d
        mov esi, ebx
        mov edi, eax
        mov r8d, eax
        cmp r14d, 7
        je cmm_LBB77_350
        mov ecx, r15d
        mov edx, r13d
        mov esi, eax
        mov rdi, qword[rbp - 48]
        mov r8d, r12d
        cmp r14d, 8
        je cmm_LBB77_350
        mov ecx, r15d
        mov edx, eax
        mov esi, ebx
        mov rdi, qword[rbp - 48]
        mov r8d, r12d
        cmp r14d, 11
        je cmm_LBB77_350
        mov ecx, r15d
        mov edx, r13d
        mov esi, ebx
        mov rdi, qword[rbp - 48]
        mov r8d, r12d
        cmp r14d, 6
        jne cmm_LBB77_350
        mov ecx, r15d
        mov edx, r13d
        mov esi, ebx
        mov rdi, qword[rbp - 48]
        mov dword[rbp - 228], eax
        mov r8d, r12d
        jmp cmm_LBB77_350
cmm_LBB77_360:
        cmp r14d, 15
        jne cmm_LBB77_363
        cmp dword[rbp - 280], 8
        jne cmm_LBB77_502
        mov r14, qword[rbp - 248]
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 80], eax
        add r14, 4
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 128], eax
        mov ecx, r15d
        mov edx, r13d
        mov esi, ebx
        mov rax, qword[rbp - 48]
        mov edi, eax
        mov r8d, r12d
        jmp cmm_LBB77_350
cmm_LBB77_363:
        mov eax, 536870944
        bt eax, r14d
        jb cmm_LBB77_502
cmm_LBB77_364:
        mov ecx, r15d
        mov edx, r13d
        mov esi, ebx
        mov rax, qword[rbp - 48]
        mov edi, eax
        mov r8d, r12d
        test r14d, r14d
        jne cmm_LBB77_350
        mov r14, qword[rbp - 184]
        test r14, r14
        je cmm_LBB77_502
        mov rax, qword[rbp - 176]
        sub rax, r14
        cmp rax, 8
        jb cmm_LBB77_502
        cmp dword[rbp - 228], 255
        ja cmm_LBB77_502
        cmp r12d, 21
        ja cmm_LBB77_502
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 288], eax
        add r14, 4
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test ebx, ebx
        je cmm_LBB77_501
        mov r14d, eax
        mov eax, dword[rbp - 148]
        or eax, dword[rbp - 132]
        cmp eax, 65535
        ja cmm_LBB77_502
        mov ecx, dword[rbp - 132]
        mov eax, dword[rbp - 148]
        imul rax, rcx
        cmp rax, 16777215
        ja cmm_LBB77_502
        sub qword[rbp - 800], rax
        jb cmm_LBB77_502
        cmp dword[rbp - 56], 2
        sete al
        cmp dword[rbp - 112], 0
        setne cl
        or cl, al
        je cmm_LBB77_375
        cmp dword[rbp - 48], 2
        ja cmm_LBB77_377
        jmp cmm_LBB77_378
cmm_LBB77_375:
        cmp dword[rbp - 56], 1
        jne cmm_LBB77_378
        mov rax, qword[rbp - 48]
        add eax, -11
        cmp eax, 4
        jae cmm_LBB77_378
cmm_LBB77_377:
        mov qword[rbp - 48], 0
        jmp cmm_LBB77_379
cmm_LBB77_378:
        cmp dword[rbp - 48], 2
        je cmm_LBB77_502
cmm_LBB77_379:
        xor ebx, ebx
        mov rax, qword[rbp - 216]
        cmp eax, 2
        setb bl
        and eax, 1
        mov qword[rbp - 216], rax
        lea r8d, [rax + 2*rbx]
        inc r8d
        lea rdi, [rbp - 728]
        mov esi, dword[rbp - 288]
        mov edx, dword[rbp - 132]
        mov ecx, dword[rbp - 200]
        mov dword[rbp - 292], r8d
        lea r9, [rbp - 248]
        call _ZN7kiv_xcfL14xcf_read_levelEPKNS_3XcfEjjjjPNS_5LevelE
        test eax, eax
        je cmm_LBB77_502
        test r14d, r14d
        je cmm_LBB77_393
        test r15d, r15d
        setne al
        mov dword[rbp - 204], eax
        or r13d, r15d
        je cmm_LBB77_393
        cmp r14d, 26
        jb cmm_LBB77_502
        cmp dword[rbp - 64], r14d
        jbe cmm_LBB77_502
        mov rax, qword[rbp - 192]
        mov qword[rbp - 176], rax
        mov rax, qword[rbp - 88]
        sub eax, r14d
        cmp eax, 8
        jb cmm_LBB77_502
        mov r14d, r14d
        add r14, qword[rbp - 104]
        lea rax, [r14 + 8]
        mov qword[rbp - 184], rax
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, dword[rbp - 132]
        jne cmm_LBB77_502
        add r14, 4
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, dword[rbp - 148]
        jne cmm_LBB77_502
        lea rdi, [rbp - 184]
        call _ZN7kiv_xcfL10xcf_stringEPNS_6CursorE
        test eax, eax
        je cmm_LBB77_502
cmm_LBB77_388:
        lea rdi, [rbp - 184]
        lea rsi, [rbp - 368]
        lea rdx, [rbp - 828]
        lea rcx, [rbp - 280]
        xor r8d, r8d
        call _ZN7kiv_xcfL12xcf_propertyEPNS_6CursorEPjS2_PPKhi
        test eax, eax
        je cmm_LBB77_502
        cmp dword[rbp - 368], 0
        jne cmm_LBB77_388
        mov rdi, qword[rbp - 184]
        test rdi, rdi
        je cmm_LBB77_502
        mov rax, qword[rbp - 176]
        sub rax, rdi
        cmp rax, 3
        jbe cmm_LBB77_502
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        lea rdi, [rbp - 728]
        mov esi, eax
        mov edx, dword[rbp - 132]
        mov ecx, dword[rbp - 200]
        push 1
        pop r8
        lea r9, [rbp - 328]
        call _ZN7kiv_xcfL14xcf_read_levelEPKNS_3XcfEjjjjPNS_5LevelE
        mov cl, 1
        mov dword[rbp - 196], ecx
        test eax, eax
        je cmm_LBB77_502
        jmp cmm_LBB77_394
cmm_LBB77_393:
        mov dword[rbp - 196], 0
        mov dword[rbp - 204], 0
cmm_LBB77_394:
        lea eax, [2*rbx + 1]
        mov ecx, dword[rbp - 240]
        mov qword[rbp - 376], rcx
        mov ecx, dword[rbp - 236]
        mov qword[rbp - 744], rcx
        mov eax, eax
        mov qword[rbp - 816], rax
        mov r13, qword[rbp - 48]
        cmp r13d, 3
        setb al
        or al, byte[rbp - 204]
        mov byte[rbp - 152], al
        mov eax, 0
        cmovne r13d, eax
        lea eax, [r13 - 11]
        mov dword[rbp - 360], eax
        movsxd rax, dword[rbp - 128]
        mov qword[rbp - 736], rax
        movsxd rax, dword[rbp - 80]
        mov qword[rbp - 752], rax
        mov qword[rbp - 336], 0
cmm_LBB77_395:
        mov ecx, dword[rbp - 200]
        cmp ecx, 64
        push 64
        pop rax
        cmovb eax, ecx
        mov qword[rbp - 784], rax
        mov rax, qword[rbp - 336]
        cmp rax, qword[rbp - 744]
        je cmm_LBB77_500
        mov rcx, qword[rbp - 336]
        mov eax, ecx
        shl eax, 6
        imul rcx, qword[rbp - 376]
        mov qword[rbp - 760], rcx
        mov edx, dword[rbp - 148]
        sub edx, eax
        cmp edx, 64
        push 64
        pop rcx
        cmovae edx, ecx
        mov dword[rbp - 356], edx
        mov rcx, qword[rbp - 736]
        add rax, rcx
        mov qword[rbp - 776], rax
        mov eax, dword[rbp - 132]
        mov dword[rbp - 284], eax
        mov qword[rbp - 344], 0
cmm_LBB77_397:
        mov ecx, dword[rbp - 284]
        cmp ecx, 64
        push 64
        pop rax
        cmovb eax, ecx
        mov qword[rbp - 352], rax
        mov rax, qword[rbp - 344]
        cmp rax, qword[rbp - 376]
        je cmm_LBB77_499
        mov rcx, qword[rbp - 344]
        mov r14d, ecx
        shl r14d, 6
        mov ebx, dword[rbp - 132]
        sub ebx, r14d
        cmp ebx, 64
        push 64
        pop rax
        cmovae ebx, eax
        mov rax, qword[rbp - 760]
        lea r15, [rcx + rax]
        mov r12d, ebx
        imul r12d, dword[rbp - 356]
        lea rdi, [rbp - 728]
        lea rsi, [rbp - 248]
        mov rdx, r15
        mov ecx, r12d
        mov r8d, dword[rbp - 292]
        mov r9, qword[rbp - 264]
        call _ZN7kiv_xcfL13xcf_read_tileEPKNS_3XcfEPKNS_5LevelEmjjPh
        mov qword[rbp - 392], rax
        cmp byte[rbp - 196], 0
        je cmm_LBB77_400
        lea rdi, [rbp - 728]
        lea rsi, [rbp - 328]
        mov rdx, r15
        mov ecx, r12d
        push 1
        pop r8
        mov r9, qword[rbp - 792]
        call _ZN7kiv_xcfL13xcf_read_tileEPKNS_3XcfEPKNS_5LevelEmjjPh
        mov qword[rbp - 312], rax
        jmp cmm_LBB77_401
cmm_LBB77_400:
        mov qword[rbp - 312], 0
cmm_LBB77_401:
        cmp qword[rbp - 312], 0
        sete al
        cmp qword[rbp - 392], 0
        je cmm_LBB77_502
        and al, byte[rbp - 196]
        jne cmm_LBB77_502
        mov eax, r14d
        add rax, qword[rbp - 752]
        mov qword[rbp - 272], rax
        mov eax, ebx
        mov qword[rbp - 768], rax
        mov qword[rbp - 304], 0
cmm_LBB77_404:
        mov rax, qword[rbp - 304]
        cmp rax, qword[rbp - 784]
        je cmm_LBB77_498
        mov rax, qword[rbp - 776]
        add rax, qword[rbp - 304]
        setns cl
        cmp rax, qword[rbp - 808]
        setb dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB77_497
        mov rcx, qword[rbp - 304]
        imul rcx, qword[rbp - 768]
        mov qword[rbp - 824], rcx
        imul edx, eax, -2048144789
        imul rax, qword[rbp - 160]
        mov rcx, qword[rbp - 144]
        lea rax, [rcx + 4*rax]
        mov qword[rbp - 256], rax
        xor edx, dword[rbp - 288]
        mov dword[rbp - 364], edx
        mov qword[rbp - 112], 0
cmm_LBB77_407:
        mov rax, qword[rbp - 112]
        cmp rax, qword[rbp - 352]
        je cmm_LBB77_497
        mov rdx, qword[rbp - 272]
        add rdx, qword[rbp - 112]
        setns al
        mov qword[rbp - 168], rdx
        cmp rdx, qword[rbp - 160]
        setb cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB77_496
        mov rax, qword[rbp - 824]
        mov rcx, qword[rbp - 112]
        add rax, rcx
        mov ecx, dword[rbp - 292]
        mov edx, ecx
        imul edx, eax
        add rdx, qword[rbp - 392]
        mov ebx, 255
        mov ecx, 255
        cmp dword[rbp - 216], 0
        je cmm_LBB77_411
        mov rcx, qword[rbp - 816]
        movzx ecx, byte[rdx + rcx]
cmm_LBB77_411:
        add rax, qword[rbp - 312]
        mov r9d, dword[rbp - 204]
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
        jne cmm_LBB77_423
        cmp dword[rbp - 56], 0
        je cmm_LBB77_416
        cmp qword[rbp - 96], 0
        je cmm_LBB77_417
        cmp dword[rbp - 120], esi
        jbe cmm_LBB77_502
        lea rdx, [rsi + 2*rsi]
        add rdx, qword[rbp - 96]
cmm_LBB77_416:
        movzx esi, byte[rdx]
        movzx edi, byte[rdx + 1]
        movzx edx, byte[rdx + 2]
        shl esi, 16
        shl edi, 8
        or edi, esi
        or edi, edx
cmm_LBB77_417:
        cmp qword[rbp - 312], 0
        je cmm_LBB77_419
        movzx eax, byte[rax]
        imul ecx, eax
        add ecx, 127
        mov eax, ecx
        xor edx, edx
        mov cx, 255
        div cx
        movzx ecx, ax
cmm_LBB77_419:
        imul ecx, dword[rbp - 228]
        lea esi, [rcx + 127]
        mov eax, esi
        xor edx, edx
        mov r8d, 255
        div r8d
        mov ebx, eax
        cmp dword[rbp - 48], 1
        jne cmm_LBB77_421
        imul eax, dword[rbp - 168], -1640531527
        xor eax, dword[rbp - 364]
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
        jmp cmm_LBB77_423
cmm_LBB77_421:
        cmp dword[rbp - 56], 2
        jne cmm_LBB77_423
        cmp esi, 32640
        mov ebx, 0
        mov eax, 255
        cmovae ebx, eax
cmm_LBB77_423:
        mov rax, qword[rbp - 256]
        mov rcx, qword[rbp - 168]
        mov eax, dword[rax + 4*rcx]
        mov dword[rbp - 80], eax
        cmp eax, 16777216
        setae al
        test ebx, ebx
        je cmm_LBB77_495
        or al, byte[rbp - 152]
        je cmm_LBB77_495
        cmp ebx, 255
        setne al
        mov cl, byte[rbp - 152]
        xor cl, 1
        or cl, al
        jne cmm_LBB77_427
        or edi, -16777216
        mov dword[rbp - 80], edi
        jmp cmm_LBB77_495
cmm_LBB77_427:
        mov r14d, dword[rbp - 80]
        shr r14d, 24
        cmp dword[rbp - 360], 3
        ja cmm_LBB77_433
        mov ecx, dword[rbp - 80]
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
        cmp r13d, 14
        je cmm_LBB77_434
        cmp r13d, 12
        je cmm_LBB77_437
        cmp r13d, 11
        jne cmm_LBB77_441
        mov eax, dword[rbp - 80]
        cmp r8d, edx
        je cmm_LBB77_446
        jmp cmm_LBB77_440
cmm_LBB77_433:
        mov eax, edi
        cmp byte[rbp - 152], 0
        je cmm_LBB77_446
        jmp cmm_LBB77_447
cmm_LBB77_434:
        mov eax, r8d
        test ecx, ecx
        je cmm_LBB77_436
        imul esi, r8d
        mov eax, ecx
        shr eax, 1
        add eax, esi
        xor edx, edx
        div cx
        movzx eax, ax
cmm_LBB77_436:
        mov edi, dword[rbp - 80]
        mov esi, eax
        mov edx, r8d
        jmp cmm_LBB77_445
cmm_LBB77_437:
        mov esi, ecx
        test r8d, r8d
        je cmm_LBB77_439
        imul edx, ecx
        mov eax, r8d
        shr eax, 1
        add eax, edx
        xor edx, edx
        div r8w
        movzx esi, ax
cmm_LBB77_439:
        mov edi, dword[rbp - 80]
cmm_LBB77_440:
        mov edx, ecx
        jmp cmm_LBB77_445
cmm_LBB77_441:
        add esi, ecx
        lea eax, [rdx + r8]
        mov ecx, 510
        sub ecx, eax
        cmp eax, ecx
        cmovb ecx, eax
        test ecx, ecx
        je cmm_LBB77_443
        sub r8d, edx
        mov eax, 510
        sub eax, esi
        cmp esi, eax
        cmovb eax, esi
        imul eax, r8d
        xor edx, edx
        div ecx
        jmp cmm_LBB77_444
cmm_LBB77_443:
        xor eax, eax
cmm_LBB77_444:
        lea edx, [rsi + rax]
        inc edx
        shr edx, 1
        mov esi, edx
        sub esi, eax
cmm_LBB77_445:
        call _ZN7kiv_xcfL16xcf_adjust_rangeEjjj
cmm_LBB77_446:
        cmp ebx, r14d
        cmovae ebx, r14d
        mov edi, eax
cmm_LBB77_447:
        imul eax, ebx, 255
        mov r10d, 255
        sub r10d, ebx
        imul r10d, r14d
        mov qword[rbp - 128], rax
        lea r11d, [r10 + rax]
        cmp byte[rbp - 152], 0
        je cmm_LBB77_449
        lea eax, [r11 + 127]
        xor edx, edx
        mov ecx, 255
        div ecx
        mov r14d, eax
cmm_LBB77_449:
        shl r14d, 24
        mov r9d, r11d
        shr r9d, 1
        xor ecx, ecx
cmm_LBB77_450:
        cmp ecx, 23
        ja cmm_LBB77_494
        mov eax, dword[rbp - 80]
        mov esi, eax
        shr esi, cl
        mov r8d, edi
        shr r8d, cl
        mov eax, 255
        and esi, eax
        and r8d, eax
        cmp r13d, 21
        je cmm_LBB77_474
        cmp r13d, 4
        je cmm_LBB77_468
        cmp r13d, 5
        je cmm_LBB77_467
        cmp r13d, 6
        je cmm_LBB77_469
        cmp r13d, 7
        je cmm_LBB77_470
        cmp r13d, 8
        je cmm_LBB77_480
        cmp r13d, 9
        je cmm_LBB77_476
        cmp r13d, 10
        je cmm_LBB77_482
        cmp r13d, 15
        je cmm_LBB77_477
        cmp r13d, 16
        je cmm_LBB77_483
        cmp r13d, 17
        je cmm_LBB77_485
        cmp r13d, 18
        je cmm_LBB77_471
        cmp r13d, 19
        je cmm_LBB77_467
        cmp r13d, 20
        je cmm_LBB77_479
        cmp r13d, 3
        jne cmm_LBB77_493
        imul r8d, esi
        add r8d, 127
        mov eax, r8d
        jmp cmm_LBB77_473
cmm_LBB77_467:
        mov eax, esi
        imul eax, esi
        add eax, 127
        xor edx, edx
        mov r12w, 255
        div r12w
        movzx ebx, ax
        mov eax, esi
        mov r15d, 255
        xor eax, r15d
        imul eax, esi
        add eax, 127
        xor edx, edx
        div r12w
        add eax, eax
        movzx eax, ax
        imul r8d, eax
        add r8d, 127
        mov eax, r8d
        xor edx, edx
        div r15d
        mov r8d, eax
        add r8d, ebx
        jmp cmm_LBB77_493
cmm_LBB77_468:
        mov eax, esi
        mov edx, 255
        xor eax, edx
        jmp cmm_LBB77_488
cmm_LBB77_469:
        mov eax, esi
        sub eax, r8d
        sub r8d, esi
        cmovb r8d, eax
        jmp cmm_LBB77_493
cmm_LBB77_470:
        add r8d, esi
        jmp cmm_LBB77_475
cmm_LBB77_471:
        lea eax, [rsi + rsi]
        cmp r8d, 127
        ja cmm_LBB77_487
        imul eax, r8d
        add eax, 127
cmm_LBB77_473:
        xor edx, edx
        mov r8w, 255
        div r8w
        movzx r8d, ax
        jmp cmm_LBB77_493
cmm_LBB77_474:
        add r8d, esi
        sub r8d, 128
        mov eax, 0
        cmovb r8d, eax
        mov eax, 255
cmm_LBB77_475:
        cmp r8d, eax
        cmovae r8d, eax
        jmp cmm_LBB77_493
cmm_LBB77_476:
        cmp esi, r8d
        cmovb r8d, esi
        jmp cmm_LBB77_493
cmm_LBB77_477:
        test r8d, r8d
        je cmm_LBB77_484
        imul eax, esi, 255
        xor edx, edx
        div r8w
        cmp ax, 255
        mov edx, 255
        cmovb edx, eax
        movzx r8d, dx
        jmp cmm_LBB77_493
cmm_LBB77_479:
        mov eax, esi
        sub eax, r8d
        cmp eax, -127
        push -128
        pop rdx
        cmovl eax, edx
        sub eax, -128
        mov edx, 255
        cmp eax, edx
        cmovae eax, edx
        jmp cmm_LBB77_481
cmm_LBB77_480:
        mov eax, esi
        sub eax, r8d
        mov edx, 0
        cmovb eax, edx
cmm_LBB77_481:
        mov r8d, eax
        jmp cmm_LBB77_493
cmm_LBB77_482:
        cmp esi, r8d
        cmova r8d, esi
        jmp cmm_LBB77_493
cmm_LBB77_483:
        cmp r8d, 255
        jne cmm_LBB77_489
cmm_LBB77_484:
        test esi, esi
        mov r8d, 255
        jmp cmm_LBB77_492
cmm_LBB77_485:
        test r8d, r8d
        je cmm_LBB77_491
        mov eax, esi
        mov ebx, 255
        xor eax, ebx
        imul eax, eax, 255
        xor edx, edx
        div r8w
        cmp ax, 255
        cmovae eax, ebx
        xor eax, ebx
        jmp cmm_LBB77_490
cmm_LBB77_487:
        xor eax, 510
        mov edx, 255
cmm_LBB77_488:
        xor r8d, edx
        imul r8d, eax
        add r8d, 127
        mov eax, r8d
        xor edx, edx
        mov r8w, 255
        div r8w
        movzx eax, ax
        mov r8d, 255
        sub r8d, eax
        jmp cmm_LBB77_493
cmm_LBB77_489:
        imul eax, esi, 255
        mov ebx, 255
        xor r8d, ebx
        xor edx, edx
        div r8w
        cmp ax, 255
        cmovae eax, ebx
cmm_LBB77_490:
        movzx r8d, ax
        jmp cmm_LBB77_493
cmm_LBB77_491:
        cmp esi, 255
        mov r8d, 0
cmm_LBB77_492:
        cmove r8d, esi
cmm_LBB77_493:
        imul r8d, dword[rbp - 128]
        imul esi, r10d
        add esi, r9d
        add esi, r8d
        mov eax, esi
        xor edx, edx
        div r11d
        shl eax, cl
        or r14d, eax
        add ecx, 8
        jmp cmm_LBB77_450
cmm_LBB77_494:
        mov dword[rbp - 80], r14d
cmm_LBB77_495:
        mov rax, qword[rbp - 256]
        mov rcx, qword[rbp - 168]
        mov edx, dword[rbp - 80]
        mov dword[rax + 4*rcx], edx
cmm_LBB77_496:
        inc qword[rbp - 112]
        jmp cmm_LBB77_407
cmm_LBB77_497:
        inc qword[rbp - 304]
        jmp cmm_LBB77_404
cmm_LBB77_498:
        inc qword[rbp - 344]
        add dword[rbp - 284], -64
        jmp cmm_LBB77_397
cmm_LBB77_499:
        inc qword[rbp - 336]
        add dword[rbp - 200], -64
        jmp cmm_LBB77_395
cmm_LBB77_500:
        mov dword[rbp - 112], 0
cmm_LBB77_501:
        mov r14, qword[rbp - 384]
        jmp cmm_LBB77_341
cmm_LBB77_502:
        mov rdi, qword[rbp - 72]
        call _ZL11img_destroym
cmm_LBB77_503:
        mov qword[rbp - 72], 0
cmm_LBB77_504:
        mov rsi, qword[rbp - 264]
cmm_LBB77_505:
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
cmm_LBB77_506:
        mov rsi, qword[rbp - 72]
        jmp cmm_LBB77_2
cmm_LBB77_507:
        cmp dword[rbp - 104], 1
        jbe cmm_LBB77_509
        cmp r12d, 8
        jb cmm_LBB77_1
        jmp cmm_LBB77_510
cmm_LBB77_509:
        cmp dword[rbp - 80], 2
        sete al
        cmp r12d, 8
        setb cl
        test al, cl
        jne cmm_LBB77_1
cmm_LBB77_510:
        cmp dword[rbp - 88], 3
        mov rdi, qword[rbp - 104]
        jne cmm_LBB77_515
        cmp edi, 1
        jne cmm_LBB77_1
        cmp r12d, 16
        je cmm_LBB77_1
        cmp dword[rbp - 484], 2
        mov esi, 0
        mov rdi, qword[rbp - 104]
        jne cmm_LBB77_2
        mov ecx, r12d
        push 3
        pop rax
        shl eax, cl
        cmp dword[rbp - 488], eax
        jne cmm_LBB77_1
cmm_LBB77_515:
        xor ecx, ecx
        cmp dword[rbp - 88], 2
        sete cl
        lea eax, [2*rcx + 1]
        cmp edi, eax
        setb dl
        lea ecx, [2*rcx + 2]
        cmp edi, ecx
        seta cl
        or cl, dl
        jne cmm_LBB77_1
        cmp dword[rbp - 112], 0
        setne cl
        cmp dword[rbp - 104], eax
        sete al
        test al, cl
        jne cmm_LBB77_1
        mov eax, dword[rbp - 96]
        cmp eax, dword[rbp - 120]
        jbe cmm_LBB77_519
        mov rax, qword[rbp - 120]
        mov dword[rbp - 416], eax
        mov dword[rbp - 96], eax
cmm_LBB77_519:
        mov rax, qword[rbp - 120]
        dec eax
        xor edx, edx
        div dword[rbp - 96]
        mov r14d, eax
        inc r14d
        mov dword[rbp - 400], r14d
        cmp dword[rbp - 64], 2
        push 1
        pop rcx
        cmove ecx, dword[rbp - 104]
        mov eax, r14d
        mov dword[rbp - 152], ecx
        imul eax, ecx
        cmp dword[rbp - 600], eax
        jne cmm_LBB77_1
        cmp dword[rbp - 536], eax
        mov esi, 0
        mov rax, qword[rbp - 104]
        jne cmm_LBB77_2
        cmp dword[rbp - 64], 2
        push 1
        pop rcx
        cmove eax, ecx
        imul r12d, dword[rbp - 128]
        mov qword[rbp - 104], rax
        imul r12d, eax
        add r12d, 7
        shr r12d, 3
        mov dword[rbp - 396], r12d
        mov ebx, dword[rbp - 96]
        imul rbx, r12
        inc rbx
        and rbx, -2
        xor edi, edi
        cmp dword[rbp - 48], 5
        sete dil
        shl edi, 14
        add rdi, rbx
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 160], rax
        test rax, rax
        je cmm_LBB77_1
        cmp dword[rbp - 72], 5
        mov eax, dword[rbp - 128]
        mov edi, eax
        mov rsi, qword[rbp - 120]
        cmovae edi, esi
        cmovae esi, eax
        push 3
        pop rdx
        call _ZL10img_createjjj
        mov qword[rbp - 72], rax
        test rax, rax
        je cmm_LBB77_641
        mov rax, qword[rbp - 72]
        mov rax, qword[rax + 40]
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 160]
        lea rcx, [rax + rbx]
        mov qword[rbp - 216], rcx
        add rax, rbx
        add rax, 12287
        mov qword[rbp - 264], rax
        mov qword[rbp - 80], 0
cmm_LBB77_524:
        mov rax, qword[rbp - 80]
        cmp eax, dword[rbp - 152]
        je cmm_LBB77_643
        mov rax, qword[rbp - 80]
        lea eax, [8*rax]
        push 16
        pop rcx
        sub ecx, eax
        mov dword[rbp - 144], ecx
        mov dword[rbp - 272], 0
        mov dword[rbp - 256], 0
cmm_LBB77_526:
        cmp dword[rbp - 256], r14d
        jae cmm_LBB77_639
        imul r14d, dword[rbp - 80]
        mov r13d, dword[rbp - 256]
        add r14d, r13d
        lea rbx, [rbp - 728]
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
        mov esi, dword[rbp - 416]
        mov ecx, esi
        imul ecx, r13d
        mov edx, dword[rbp - 444]
        mov qword[rbp - 168], rdx
        mov qword[rbp - 352], rcx
        sub edx, ecx
        cmp edx, esi
        mov dword[rbp - 88], esi
        cmovae edx, esi
        test r15d, r15d
        je cmm_LBB77_640
        mov eax, eax
        mov rcx, qword[rbp - 720]
        cmp rcx, rax
        jb cmm_LBB77_640
        mov r13d, r15d
        sub rcx, rax
        cmp rcx, r13
        jb cmm_LBB77_640
        mov rcx, qword[rbp - 728]
        test rcx, rcx
        je cmm_LBB77_640
        mov r12, rcx
        add r12, rax
        mov ecx, dword[rbp - 396]
        mov rax, rdx
        imul rax, rcx
        mov qword[rbp - 64], rax
        mov eax, dword[rbp - 436]
        cmp eax, 1
        je cmm_LBB77_547
        cmp eax, 2
        je cmm_LBB77_549
        cmp eax, 32773
        jne cmm_LBB77_569
        xor ebx, ebx
        xor r15d, r15d
cmm_LBB77_535:
        cmp r15, r13
        jae cmm_LBB77_600
        movzx eax, byte[r12 + r15]
        inc r15
        cmp eax, 128
        je cmm_LBB77_535
        mov ecx, 257
        sub ecx, eax
        mov r14d, eax
        inc r14d
        test al, al
        cmovs r14d, ecx
        mov rcx, qword[rbp - 64]
        sub rcx, rbx
        cmp rcx, r14
        jb cmm_LBB77_640
        test al, al
        js cmm_LBB77_541
        mov rax, r13
        sub rax, r15
        cmp rax, r14
        jb cmm_LBB77_640
        mov rax, qword[rbp - 160]
        lea rdi, [rax + rbx]
        lea rsi, [r12 + r15]
        mov rdx, r14
        call _ZN8kiv_tiffL9tiff_copyEPhPKhm
        add r15, r14
        jmp cmm_LBB77_546
cmm_LBB77_541:
        cmp r13, r15
        je cmm_LBB77_640
        mov al, byte[r12 + r15]
        mov rcx, qword[rbp - 160]
        add rcx, rbx
        xor edx, edx
cmm_LBB77_543:
        cmp r14, rdx
        je cmm_LBB77_545
        mov byte[rcx + rdx], al
        inc rdx
        jmp cmm_LBB77_543
cmm_LBB77_545:
        inc r15
cmm_LBB77_546:
        add rbx, r14
        jmp cmm_LBB77_535
cmm_LBB77_547:
        cmp qword[rbp - 64], r13
        ja cmm_LBB77_640
        mov rdi, qword[rbp - 160]
        mov rsi, r12
        mov rdx, qword[rbp - 64]
        call _ZN8kiv_tiffL9tiff_copyEPhPKhm
        jmp cmm_LBB77_601
cmm_LBB77_549:
        shl r13, 3
        xor r10d, r10d
        cmp dword[rbp - 428], 1
        mov esi, 0
        push 7
        pop rax
        cmove esi, eax
        mov edi, dword[rbp - 88]
        mov eax, edi
        imul eax, dword[rbp - 272]
        add eax, dword[rbp - 168]
        cmp edi, eax
        cmovb eax, edi
        mov dword[rbp - 56], 0
        mov r9, qword[rbp - 160]
cmm_LBB77_550:
        cmp dword[rbp - 56], edx
        je cmm_LBB77_599
        xor edi, edi
cmm_LBB77_552:
        mov ecx, ecx
        cmp rdi, rcx
        jae cmm_LBB77_554
        mov byte[r9 + rdi], 0
        inc rdi
        mov ecx, dword[rbp - 396]
        jmp cmm_LBB77_552
cmm_LBB77_554:
        mov qword[rbp - 64], 0
        mov dword[rbp - 48], 0
cmm_LBB77_555:
        mov ecx, dword[rbp - 448]
        cmp dword[rbp - 64], ecx
        jae cmm_LBB77_568
        cmp dword[rbp - 48], 0
        lea r14, [_ZN8kiv_tiffL16tiff_ccitt_blackE]
        lea rdi, [_ZN8kiv_tiffL16tiff_ccitt_whiteE]
        cmove r14, rdi
        xor ebx, ebx
cmm_LBB77_557:
        mov rdi, r10
        xor r15d, r15d
cmm_LBB77_558:
        cmp r13, rdi
        je cmm_LBB77_598
        lea r10, [rdi + 1]
        mov r8d, edi
        and r8d, 7
        xor r8d, esi
        mov r15d, r15d
        shr rdi, 3
        movzx edi, byte[r12 + rdi]
        xor r11d, r11d
        bt edi, r8d
        setb r11b
        lea rdi, [r14 + 4*r15]
        movsx r15d, word[rdi + 2*r11]
        mov rdi, r10
        test r15d, r15d
        jg cmm_LBB77_558
        test r15w, r15w
        jns cmm_LBB77_598
        mov edi, r15d
        not edi
        mov r8, qword[rbp - 64]
        add r8d, ebx
        mov r11d, ecx
        sub r11d, r8d
        cmp r11d, edi
        jb cmm_LBB77_598
        add ebx, edi
        cmp r15w, -64
        jb cmm_LBB77_557
        test ebx, ebx
        setne cl
        mov edi, dword[rbp - 48]
        or edi, dword[rbp - 64]
        sete dil
        or dil, cl
        cmp dil, 1
        jne cmm_LBB77_598
        add ebx, dword[rbp - 64]
        cmp dword[rbp - 48], 0
        je cmm_LBB77_567
cmm_LBB77_565:
        cmp dword[rbp - 64], ebx
        jae cmm_LBB77_567
        mov r8, qword[rbp - 64]
        mov ecx, r8d
        and cl, 7
        mov edi, 128
        shr edi, cl
        mov ecx, r8d
        shr ecx, 3
        or byte[r9 + rcx], dil
        inc r8d
        mov qword[rbp - 64], r8
        jmp cmm_LBB77_565
cmm_LBB77_567:
        xor dword[rbp - 48], 1
        mov qword[rbp - 64], rbx
        jmp cmm_LBB77_555
cmm_LBB77_568:
        add r10, 7
        and r10, -8
        inc dword[rbp - 56]
        mov ecx, dword[rbp - 396]
        add r9, rcx
        jmp cmm_LBB77_550
cmm_LBB77_569:
        cmp r13d, 2
        jb cmm_LBB77_640
        xor eax, eax
        cmp al, byte[r12]
        jno cmm_LBB77_640
        cmp byte[r12 + 1], 0
        js cmm_LBB77_640
        mov r14d, 4096
        mov r8d, 258
        xor esi, esi
        mov qword[rbp - 96], 0
        xor r10d, r10d
        xor r9d, r9d
        push 9
        pop rax
        mov dword[rbp - 56], 0
cmm_LBB77_573:
        mov edx, r10d
        mov r15d, eax
        mov ecx, r8d
        mov edi, r14d
cmm_LBB77_574:
        mov dword[rbp - 48], edi
        mov r8d, ecx
        mov eax, r15d
        mov r10d, edx
cmm_LBB77_575:
        sub edx, eax
        jae cmm_LBB77_578
        cmp r13, rsi
        je cmm_LBB77_640
        shl r9d, 8
        movzx ecx, byte[r12 + rsi]
        inc rsi
        or r9d, ecx
        add r10d, 8
        mov edx, r10d
        jmp cmm_LBB77_575
cmm_LBB77_578:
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
        je cmm_LBB77_574
        cmp r14d, 257
        je cmm_LBB77_638
        cmp r8d, 4095
        ja cmm_LBB77_584
        cmp dword[rbp - 48], 4096
        je cmm_LBB77_584
        cmp r14d, r8d
        jne cmm_LBB77_584
        mov rcx, qword[rbp - 216]
        mov edx, dword[rbp - 56]
        mov byte[rcx + 12288], dl
        push 1
        pop rcx
        mov edx, dword[rbp - 48]
        mov dword[rbp - 56], edx
        jmp cmm_LBB77_586
cmm_LBB77_584:
        cmp r14d, r8d
        jae cmm_LBB77_640
        xor ecx, ecx
        mov dword[rbp - 56], r14d
cmm_LBB77_586:
        sub r10d, eax
        mov rdx, qword[rbp - 264]
        add rdx, rcx
cmm_LBB77_587:
        cmp dword[rbp - 56], 258
        jb cmm_LBB77_590
        cmp rcx, 4095
        je cmm_LBB77_640
        mov edi, dword[rbp - 56]
        mov r15, qword[rbp - 216]
        mov r11b, byte[r15 + rdi + 8192]
        mov byte[r15 + rcx + 12288], r11b
        inc rcx
        movzx edi, word[r15 + 2*rdi]
        mov dword[rbp - 56], edi
        inc rdx
        jmp cmm_LBB77_587
cmm_LBB77_590:
        cmp dword[rbp - 56], 255
        ja cmm_LBB77_640
        lea rdi, [rcx + 1]
        mov r15, qword[rbp - 64]
        sub r15, qword[rbp - 96]
        cmp r15, rdi
        jb cmm_LBB77_640
        mov rdi, qword[rbp - 160]
        mov r15, qword[rbp - 96]
        add rdi, r15
        mov qword[rbp - 128], rdi
        xor edi, edi
        mov r11d, dword[rbp - 56]
        mov r15d, r11d
cmm_LBB77_593:
        mov r11, qword[rbp - 128]
        mov byte[r11 + rdi], r15b
        cmp rcx, rdi
        je cmm_LBB77_595
        mov r15b, byte[rdx]
        inc rdi
        dec rdx
        jmp cmm_LBB77_593
cmm_LBB77_595:
        mov rcx, qword[rbp - 96]
        add rcx, rdi
        inc rcx
        mov qword[rbp - 96], rcx
        cmp r8d, 4095
        ja cmm_LBB77_573
        cmp dword[rbp - 48], 4096
        je cmm_LBB77_573
        mov ecx, r8d
        mov rdx, qword[rbp - 216]
        mov edi, dword[rbp - 48]
        mov word[rdx + 2*rcx], di
        inc r8d
        mov edi, dword[rbp - 56]
        mov byte[rdx + rcx + 8192], dil
        cmp eax, 12
        setb cl
        cmp r8d, ebx
        sete dl
        and dl, cl
        movzx ecx, dl
        add eax, ecx
        jmp cmm_LBB77_573
cmm_LBB77_598:
        mov eax, dword[rbp - 56]
cmm_LBB77_599:
        cmp eax, edx
        jb cmm_LBB77_640
        jmp cmm_LBB77_601
cmm_LBB77_600:
        cmp qword[rbp - 64], rbx
        jne cmm_LBB77_640
cmm_LBB77_601:
        mov edx, dword[rbp - 88]
        mov eax, edx
        imul eax, dword[rbp - 272]
        mov rcx, qword[rbp - 168]
        add ecx, eax
        cmp edx, ecx
        cmovb ecx, edx
        mov qword[rbp - 168], rcx
        mov qword[rbp - 224], 0
cmm_LBB77_602:
        mov rax, qword[rbp - 224]
        cmp rax, qword[rbp - 168]
        je cmm_LBB77_637
        mov esi, dword[rbp - 396]
        mov rax, qword[rbp - 224]
        imul rax, rsi
        add rax, qword[rbp - 160]
        mov qword[rbp - 48], rax
        cmp dword[rbp - 408], 2
        jne cmm_LBB77_613
        mov edi, dword[rbp - 440]
        mov eax, edi
        shr eax, 3
        imul eax, dword[rbp - 104]
        mov r10, rax
        neg r10
        mov edx, eax
cmm_LBB77_605:
        cmp edx, esi
        jae cmm_LBB77_613
        mov esi, edx
        cmp edi, 8
        jne cmm_LBB77_608
        mov edi, edx
        sub edi, eax
        mov r8, qword[rbp - 48]
        mov dil, byte[r8 + rdi]
        add byte[r8 + rsi], dil
        jmp cmm_LBB77_612
cmm_LBB77_608:
        mov rdi, qword[rbp - 48]
        lea r9, [rdi + rsi]
        mov edi, dword[rbp - 712]
        test edi, edi
        je cmm_LBB77_610
        movzx r8d, word[r9]
        rol r8w, 8
        movzx r8d, r8w
        movzx r9d, word[r9 + r10]
        rol r9w, 8
        jmp cmm_LBB77_611
cmm_LBB77_610:
        movzx r8d, word[r9]
        movzx r9d, word[r9 + r10]
cmm_LBB77_611:
        movzx ebx, r9w
        add ebx, r8d
        add edi, edx
        mov rcx, qword[rbp - 48]
        mov byte[rcx + rdi], bl
        cmp dword[rbp - 712], 1
        adc rsi, 0
        mov byte[rcx + rsi], bh
cmm_LBB77_612:
        mov edi, dword[rbp - 440]
        mov esi, dword[rbp - 396]
        mov r8d, edi
        shr r8d, 3
        add edx, r8d
        jmp cmm_LBB77_605
cmm_LBB77_613:
        cmp dword[rbp - 412], 2
        push 1
        pop rax
        mov dword[rbp - 96], eax
        je cmm_LBB77_615
        mov eax, dword[rbp - 420]
        mov dword[rbp - 96], eax
cmm_LBB77_615:
        mov rax, qword[rbp - 352]
        mov rcx, qword[rbp - 224]
        add eax, ecx
        mov dword[rbp - 128], eax
        not eax
        mov qword[rbp - 112], rax
        xor r14d, r14d
        push 1
        pop rax
        mov qword[rbp - 88], rax
        push -1
        pop rax
        mov qword[rbp - 64], rax
cmm_LBB77_616:
        mov eax, dword[rbp - 448]
        cmp r14d, eax
        jae cmm_LBB77_636
        mov ecx, dword[rbp - 424]
        mov edx, ecx
        cmp ecx, 5
        jb cmm_LBB77_619
        and edx, -2
        mov esi, dword[rbp - 444]
        mov rdi, qword[rbp - 112]
        lea ebx, [rsi + rdi]
        cmp edx, 6
        cmovne ebx, dword[rbp - 128]
        add eax, dword[rbp - 64]
        cmp ecx, 7
        mov ecx, eax
        cmovb ecx, r14d
        mov eax, esi
        jmp cmm_LBB77_622
cmm_LBB77_619:
        and edx, 6
        mov rsi, qword[rbp - 64]
        lea ebx, [rsi + rax]
        cmp edx, 2
        cmovne ebx, r14d
        cmp ecx, 3
        jb cmm_LBB77_621
        mov ecx, dword[rbp - 444]
        add ecx, dword[rbp - 112]
        jmp cmm_LBB77_622
cmm_LBB77_621:
        mov ecx, dword[rbp - 128]
cmm_LBB77_622:
        mov ecx, ecx
        mov r12d, eax
        imul r12, rcx
        mov rax, qword[rbp - 88]
        lea edx, [rax - 1]
        lea rdi, [rbp - 728]
        mov rsi, qword[rbp - 48]
        call _ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj
        mov r15d, eax
        mov eax, ebx
        mov qword[rbp - 56], rax
        mov rax, qword[rbp - 120]
        lea rbx, [rax + 4*r12]
        mov eax, dword[rbp - 432]
        cmp dword[rbp - 80], 0
        je cmm_LBB77_625
        cmp dword[rbp - 412], 2
        jne cmm_LBB77_625
        cmp eax, 2
        push 24
        pop rax
        mov ecx, eax
        cmove ecx, dword[rbp - 144]
        cmp dword[rbp - 80], 3
        cmovae ecx, eax
        shl r15d, cl
        mov rax, qword[rbp - 56]
        or r15d, dword[rbx + 4*rax]
        jmp cmm_LBB77_634
cmm_LBB77_625:
        cmp eax, 3
        je cmm_LBB77_630
        cmp eax, 2
        jne cmm_LBB77_631
        shl r15d, 16
        mov rax, qword[rbp - 56]
        mov dword[rbx + 4*rax], r15d
        cmp dword[rbp - 96], 3
        jb cmm_LBB77_635
        lea rdi, [rbp - 728]
        mov rsi, qword[rbp - 48]
        mov r12, qword[rbp - 88]
        mov edx, r12d
        call _ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj
        mov r13d, eax
        shl r13d, 8
        lea edx, [r12 + 1]
        lea rdi, [rbp - 728]
        mov rsi, qword[rbp - 48]
        call _ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj
        mov r12d, eax
        or r12d, r13d
        or r12d, r15d
        mov rax, qword[rbp - 56]
        mov dword[rbx + 4*rax], r12d
        cmp dword[rbp - 96], 4
        jne cmm_LBB77_635
        mov rax, qword[rbp - 88]
        lea edx, [rax + 2]
        lea rdi, [rbp - 728]
        mov rsi, qword[rbp - 48]
        jmp cmm_LBB77_633
cmm_LBB77_630:
        mov cl, byte[rbp - 440]
        mov byte[rbp - 192], cl
        push 1
        pop r13
        shl r13d, cl
        lea rdi, [rbp - 728]
        push 13
        pop rsi
        mov edx, r15d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        mov r12d, eax
        add r13d, r15d
        lea rdi, [rbp - 728]
        push 13
        pop rsi
        mov edx, r13d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        mov r13d, eax
        and r13d, -256
        push 2
        pop rdx
        mov cl, byte[rbp - 192]
        shl edx, cl
        add edx, r15d
        lea rdi, [rbp - 728]
        push 13
        pop rsi
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        shr eax, 8
        shl r12d, 8
        and r12d, -65536
        or r12d, r13d
        or r12d, eax
        mov r15d, r12d
        jmp cmm_LBB77_634
cmm_LBB77_631:
        mov ecx, dword[rbp - 440]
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
        cmp dword[rbp - 96], 2
        jne cmm_LBB77_635
        lea rdi, [rbp - 728]
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 88]
cmm_LBB77_633:
        call _ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj
        mov r15d, eax
        shl r15d, 24
        or r15d, r12d
cmm_LBB77_634:
        mov rax, qword[rbp - 56]
        mov dword[rbx + 4*rax], r15d
cmm_LBB77_635:
        inc r14d
        mov rax, qword[rbp - 64]
        dec eax
        mov qword[rbp - 64], rax
        mov rax, qword[rbp - 88]
        add eax, dword[rbp - 96]
        mov qword[rbp - 88], rax
        jmp cmm_LBB77_616
cmm_LBB77_636:
        inc qword[rbp - 224]
        jmp cmm_LBB77_602
cmm_LBB77_637:
        inc dword[rbp - 256]
        dec dword[rbp - 272]
        mov r14d, dword[rbp - 400]
        jmp cmm_LBB77_526
cmm_LBB77_638:
        mov rax, qword[rbp - 96]
        cmp qword[rbp - 64], rax
        je cmm_LBB77_601
        jmp cmm_LBB77_640
cmm_LBB77_639:
        mov rax, qword[rbp - 80]
        inc eax
        mov qword[rbp - 80], rax
        jmp cmm_LBB77_524
cmm_LBB77_640:
        mov rdi, qword[rbp - 72]
        call _ZL11img_destroym
cmm_LBB77_641:
        mov qword[rbp - 72], 0
cmm_LBB77_642:
        mov rsi, qword[rbp - 160]
        jmp cmm_LBB77_505
cmm_LBB77_643:
        xor esi, esi
        mov r11d, 255
cmm_LBB77_644:
        mov eax, dword[rbp - 448]
        mov ecx, dword[rbp - 444]
        imul rcx, rax
        cmp rsi, rcx
        jae cmm_LBB77_642
        mov eax, dword[rbp - 404]
        cmp eax, 1
        je cmm_LBB77_648
        test eax, eax
        jne cmm_LBB77_655
        mov rax, qword[rbp - 120]
        mov byte[rax + 4*rsi + 3], -1
        jmp cmm_LBB77_655
cmm_LBB77_648:
        mov rax, qword[rbp - 120]
        mov edi, dword[rax + 4*rsi]
        mov r8d, edi
        shr r8d, 24
        mov r9d, edi
        and r9d, -16777216
        mov r10d, edi
        shr r10d, 25
        xor ecx, ecx
cmm_LBB77_649:
        cmp edi, 16777216
        jb cmm_LBB77_654
        cmp ecx, 24
        jae cmm_LBB77_654
        mov eax, edi
        shr eax, cl
        and eax, r11d
        imul eax, eax, 255
        add eax, r10d
        xor edx, edx
        div r8d
        cmp eax, r11d
        jb cmm_LBB77_653
        mov eax, 255
cmm_LBB77_653:
        shl eax, cl
        or r9d, eax
        add ecx, 8
        jmp cmm_LBB77_649
cmm_LBB77_654:
        mov rax, qword[rbp - 120]
        mov dword[rax + 4*rsi], r9d
cmm_LBB77_655:
        inc rsi
        jmp cmm_LBB77_644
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
        lea rax, [cmm_L_str_54]
        lea rdx, [cmm_L_str_55]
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
        jle cmm_LBB80_74
        mov rbx, rax
        mov qword[rbp - 168], r13
        and qword[rbp - 160], 0
        and dword[rbp - 152], 0
        mov dword[rbp - 148], r15d
        lea rcx, [cmm_L_str_56]
        mov qword[rbp - 48], 0
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB80_70
        cmp dword[rax], 65538
        jne cmm_LBB80_3
        lea rcx, [cmm_L_str_57]
        mov qword[rbp - 48], 0
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB80_70
        lea r14, [rbp - 168]
        mov rdi, r14
        call rax
        or eax, dword[r14 + 16]
        sete al
        mov r8, qword[r14 + 8]
        test r8, r8
        setne cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB80_6
        test r12b, r12b
        je cmm_LBB80_63
        cmp r15d, 13
        jb cmm_LBB80_3
        cmp dword[r8], 827801938
        jne cmm_LBB80_3
        mov ecx, dword[r8 + 4]
        mov qword[rbp - 48], 0
        test ecx, ecx
        je cmm_LBB80_70
        mov r12d, dword[r8 + 8]
        test r12d, r12d
        je cmm_LBB80_70
        mov esi, dword[r8 + 12]
        test esi, esi
        je cmm_LBB80_70
        cmp r12d, 65535
        ja cmm_LBB80_70
        cmp esi, 65535
        ja cmm_LBB80_70
        mov rdi, r12
        imul rdi, rsi
        shl rdi, 2
        mov qword[rbp - 48], 0
        mov eax, 67108864
        xor edx, edx
        div ecx
        cmp rdi, rax
        ja cmm_LBB80_70
        movzx ecx, byte[r13 + 10]
        test cl, cl
        mov qword[rbp - 80], rsi
        jns cmm_LBB80_17
        movzx eax, byte[r13 + 11]
        and cl, 7
        push 2
        pop rdx
        shl edx, cl
        cmp edx, eax
        jbe cmm_LBB80_17
        mov r14, r8
        lea rax, [rax + 2*rax]
        lea ecx, [rax + 16]
        cmp r15d, ecx
        jb cmm_LBB80_21
        movzx ecx, byte[r13 + rax + 13]
        shl ecx, 16
        movzx edx, byte[r13 + rax + 14]
        shl edx, 8
        or edx, ecx
        movzx eax, byte[r13 + rax + 15]
        or eax, edx
        or eax, -16777216
        mov qword[rbp - 48], rax
        jmp cmm_LBB80_21
cmm_LBB80_6:
        mov qword[rbp - 48], 0
        jmp cmm_LBB80_71
cmm_LBB80_63:
        cmp dword[r8], 542589266
        movzx eax, word[r8 + 18]
        sete cl
        mov edx, eax
        and edx, 65533
        cmp dx, 1
        sete dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB80_3
        cmp word[r8 + 16], 8
        jne cmm_LBB80_3
        movzx eax, ax
        lea ecx, [8*rax]
        cmp dword[r8 + 12], ecx
        jne cmm_LBB80_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        shl ecx, 10
        or ecx, 44
        cmp dword[r8 + 28], ecx
        jne cmm_LBB80_3
        mov edi, dword[r8 + 4]
        mov esi, dword[r8 + 8]
        mov ecx, eax
        mov rdx, rdi
        imul rdx, rsi
        imul rdx, rcx
        mov ecx, dword[r8 + 32]
        cmp rdx, rcx
        jne cmm_LBB80_3
        mov r14, r8
        xor ecx, ecx
        cmp eax, 1
        sete cl
        lea edx, [rcx + 4*rcx]
        add edx, 2
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB80_3
        mov qword[rbp - 48], rax
        mov rdi, qword[rax + 40]
        mov esi, dword[r14 + 28]
        mov edx, dword[r14 + 32]
        add rsi, r14
        call _ZL6memmovmmj
        jmp cmm_LBB80_70
cmm_LBB80_17:
        mov r14, r8
cmm_LBB80_21:
        mov qword[rbp - 112], rdi
        call _ZL16cmm_try_allocatem
        xor r9d, r9d
        mov qword[rbp - 64], rax
        test rax, rax
        je cmm_LBB80_3
        mov r8, r14
        lea rax, [r14 + 16]
        mov qword[rbp - 96], rax
        mov rsi, qword[rbp - 80]
        mov ecx, esi
        imul ecx, r12d
        mov rdi, qword[rbp - 48]
        mov rax, qword[rbp - 64]
cmm_LBB80_23:
        cmp rcx, r9
        je cmm_LBB80_24
        test byte[r8 + 30], 1
        mov edx, 0
        cmove edx, edi
        mov dword[rax + 4*r9], edx
        inc r9
        jmp cmm_LBB80_23
cmm_LBB80_3:
        mov qword[rbp - 48], 0
cmm_LBB80_70:
        mov r8, qword[rbp - 160]
cmm_LBB80_71:
        test r8, r8
        je cmm_LBB80_73
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r8
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB80_73:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r14, qword[rbp - 48]
cmm_LBB80_74:
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB80_24:
        mov qword[rbp - 104], rbx
        mov eax, dword[r8 + 4]
        mov rdx, rax
        shl rdx, 4
        add rdx, 16
        xor edi, edi
        xor r14d, r14d
        mov qword[rbp - 72], 0
        mov qword[rbp - 88], r8
cmm_LBB80_25:
        cmp edi, eax
        jae cmm_LBB80_60
        mov r15d, edi
        shl r15, 4
        mov rax, qword[rbp - 96]
        mov eax, dword[rax + r15]
        cmp rdx, rax
        jne cmm_LBB80_60
        cmp dword[r8 + rdx], 542589266
        jne cmm_LBB80_60
        lea r13, [r8 + rdx]
        cmp dword[r13 + 12], 8
        jne cmm_LBB80_60
        cmp word[r13 + 18], 1
        jne cmm_LBB80_60
        cmp dword[r13 + 20], 44
        jne cmm_LBB80_60
        cmp dword[r13 + 24], 1024
        jne cmm_LBB80_60
        cmp dword[r13 + 28], 1068
        jne cmm_LBB80_60
        mov ebx, dword[r8 + rdx + 4]
        test ebx, ebx
        je cmm_LBB80_60
        mov eax, dword[r8 + rdx + 8]
        mov dword[rbp - 52], eax
        test eax, eax
        je cmm_LBB80_60
        cmp r12d, ebx
        jb cmm_LBB80_60
        mov eax, esi
        sub eax, dword[rbp - 52]
        jb cmm_LBB80_60
        add r15, qword[rbp - 96]
        mov ecx, r12d
        sub ecx, ebx
        cmp dword[r15 + 4], ecx
        ja cmm_LBB80_60
        cmp dword[r15 + 8], eax
        ja cmm_LBB80_60
        mov r9d, dword[r13 + 32]
        mov eax, dword[rbp - 52]
        imul eax, ebx
        mov qword[rbp - 144], r9
        cmp r9d, eax
        jne cmm_LBB80_60
        mov qword[rbp - 136], rdi
        mov edi, r12d
        mov qword[rbp - 128], rdx
        push 3
        pop rdx
        call _ZL10img_createjjj
        mov rcx, qword[rbp - 88]
        test rax, rax
        je cmm_LBB80_60
        mov rdx, rax
        test r14, r14
        je cmm_LBB80_42
        mov qword[r14 + 16], rdx
        jmp cmm_LBB80_44
cmm_LBB80_42:
        mov qword[rbp - 72], rdx
cmm_LBB80_44:
        mov qword[rdx + 24], r14
        xor eax, eax
        cmp dword[rcx + 4], 2
        setae al
        mov dword[rdx + 64], eax
        movzx eax, word[r15 + 12]
        mov dword[rdx + 68], eax
        mov rdi, qword[rdx + 40]
        mov rsi, qword[rbp - 64]
        mov r14, rdx
        mov rdx, qword[rbp - 112]
        call _ZL6memmovmmj
        movzx eax, byte[r15 + 14]
        mov ecx, eax
        shr ecx, 2
        and ecx, 7
        mov edx, dword[r13 + 28]
        add rdx, r13
        mov qword[rbp - 120], r14
        mov rsi, qword[r14 + 40]
        xor edi, edi
        test al, 1
        mov r8d, 0
        cmove r8d, dword[rbp - 48]
cmm_LBB80_45:
        cmp edi, dword[rbp - 52]
        je cmm_LBB80_58
        xor r9d, r9d
cmm_LBB80_47:
        cmp ebx, r9d
        je cmm_LBB80_48
        mov r10d, dword[r15 + 8]
        add r10d, edi
        imul r10d, r12d
        add r10d, dword[r15 + 4]
        add r10, r9
        movzx r11d, byte[rdx + r9]
        test al, 1
        je cmm_LBB80_51
        cmp byte[r15 + 15], r11b
        je cmm_LBB80_52
cmm_LBB80_51:
        mov r11d, dword[r13 + 4*r11 + 44]
        mov r14d, -16777216
        or r11d, r14d
        mov r14d, r10d
        mov dword[rsi + 4*r14], r11d
cmm_LBB80_52:
        cmp ecx, 3
        je cmm_LBB80_57
        mov r10d, r10d
        cmp ecx, 2
        jne cmm_LBB80_55
        mov r11d, r8d
        jmp cmm_LBB80_56
cmm_LBB80_55:
        mov r11d, dword[rsi + 4*r10]
cmm_LBB80_56:
        mov r14, qword[rbp - 64]
        mov dword[r14 + 4*r10], r11d
cmm_LBB80_57:
        inc r9
        jmp cmm_LBB80_47
cmm_LBB80_48:
        inc edi
        add rdx, r9
        jmp cmm_LBB80_45
cmm_LBB80_58:
        mov rdi, qword[rbp - 136]
        inc edi
        mov r8, qword[rbp - 88]
        mov eax, dword[r8 + 4]
        cmp edi, eax
        je cmm_LBB80_61
        mov rdx, qword[rbp - 128]
        mov rcx, qword[rbp - 144]
        add rdx, rcx
        add rdx, 1071
        and rdx, -4
        mov r14, qword[rbp - 120]
        mov rsi, qword[rbp - 80]
        jmp cmm_LBB80_25
cmm_LBB80_60:
        mov rdi, qword[rbp - 72]
        call _ZL11img_destroym
        mov qword[rbp - 48], 0
cmm_LBB80_62:
        mov rsi, qword[rbp - 64]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        mov rbx, qword[rbp - 104]
        jmp cmm_LBB80_70
cmm_LBB80_61:
        mov rax, qword[rbp - 72]
        mov qword[rbp - 48], rax
        jmp cmm_LBB80_62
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
        jb cmm_LBB81_1
        mov r14, rdi
        mov r15d, dword[rdi]
        cmp r15, 40
        jb cmm_LBB81_1
        mov ebx, ecx
        mov edi, dword[r14 + 4]
        mov r12d, dword[r14 + 8]
        cmp esi, r15d
        setb al
        mov ecx, -65536
        lea r9d, [rdi + rcx]
        cmp r9d, -65535
        setb r10b
        test r12d, r12d
        sete r9b
        or r9b, al
        or r9b, r10b
        add ecx, r12d
        cmp ecx, -131071
        setb al
        or al, r9b
        jne cmm_LBB81_1
        cmp word[r14 + 12], 1
        jne cmm_LBB81_1
        cmp dword[r14 + 16], 0
        je cmm_LBB81_7
cmm_LBB81_1:
        xor r13d, r13d
cmm_LBB81_2:
        mov rax, r13
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB81_7:
        movzx ecx, word[r14 + 14]
        mov eax, ecx
        and eax, -17
        cmp eax, 8
        je cmm_LBB81_10
        xor r13d, r13d
        cmp ecx, 32
        ja cmm_LBB81_2
        mov eax, ecx
        mov r9, 4294967314
        bt r9, rax
        jae cmm_LBB81_2
cmm_LBB81_10:
        mov r10d, dword[r14 + 32]
        cmp cx, 8
        ja cmm_LBB81_12
        push 1
        pop rax
        shl eax, cl
        test r10d, r10d
        cmove r10d, eax
        cmp r10d, eax
        ja cmm_LBB81_1
cmm_LBB81_12:
        mov eax, esi
        sub eax, r15d
        shr eax, 2
        cmp r10d, eax
        ja cmm_LBB81_1
        lea eax, [r15 + 4*r10]
        test ebx, ebx
        je cmm_LBB81_15
        mov r9d, edi
        xor r9d, ebx
        lea edx, [r8 + r8]
        xor edx, r12d
        or edx, r9d
        mov edx, eax
        jne cmm_LBB81_1
cmm_LBB81_15:
        cmp edx, eax
        setb al
        sub esi, edx
        setb r9b
        or r9b, al
        jne cmm_LBB81_1
        mov r9d, r12d
        neg r9d
        cmovs r9d, r12d
        test ebx, ebx
        cmovne r9d, r8d
        mov r11d, edi
        imul r11d, ecx
        add r11d, 31
        shr r11d, 3
        and r11d, -4
        mov rax, r9
        imul rax, r11
        cmp rax, rsi
        ja cmm_LBB81_1
        lea eax, [rdi + 31]
        shr eax, 3
        and eax, 16380
        mov dword[rbp - 52], eax
        test ebx, ebx
        sete al
        mov r13d, edx
        add r13, r14
        mov edx, r11d
        imul edx, r9d
        mov qword[rbp - 48], rdx
        cmp ecx, 32
        setne dl
        or dl, al
        jne cmm_LBB81_22
        push 3
        pop rax
cmm_LBB81_19:
        cmp rax, qword[rbp - 48]
        jae cmm_LBB81_22
        cmp byte[r13 + rax], 0
        lea rax, [rax + 4]
        je cmm_LBB81_19
        mov al, 1
        mov qword[rbp - 64], rax
        jmp cmm_LBB81_25
cmm_LBB81_22:
        test ebx, ebx
        je cmm_LBB81_23
        imul r8d, dword[rbp - 52]
        sub esi, dword[rbp - 48]
        mov qword[rbp - 64], 0
        cmp r8d, esi
        ja cmm_LBB81_1
        jmp cmm_LBB81_25
cmm_LBB81_23:
        mov qword[rbp - 64], 0
cmm_LBB81_25:
        mov qword[rbp - 88], r13
        mov qword[rbp - 120], r11
        mov qword[rbp - 136], r10
        mov dword[rbp - 56], ecx
        cmp ebx, 1
        push 2
        pop rdx
        sbb edx, -1
        mov qword[rbp - 96], rdi
        mov qword[rbp - 128], r9
        mov esi, r9d
        call _ZL10img_createjjj
        xor esi, esi
        test rax, rax
        je cmm_LBB81_1
        mov r13, rax
        mov rax, qword[rbp - 48]
        add rax, qword[rbp - 88]
        mov qword[rbp - 48], rax
        push -1
        pop rax
        mov ecx, dword[rbp - 56]
        shl eax, cl
        mov edx, ecx
        shr edx, 3
        mov dword[rbp - 76], edx
        not eax
        mov dword[rbp - 72], eax
        add r14, r15
        mov rax, qword[rbp - 96]
cmm_LBB81_27:
        mov rdx, qword[rbp - 128]
        cmp esi, edx
        je cmm_LBB81_2
        mov edi, esi
        not edi
        add edi, edx
        test r12d, r12d
        mov qword[rbp - 104], rsi
        cmovs edi, esi
        mov edx, edi
        imul edx, dword[rbp - 120]
        add rdx, qword[rbp - 88]
        mov qword[rbp - 112], rdx
        imul edi, dword[rbp - 52]
        mov dword[rbp - 68], edi
        xor r8d, r8d
        xor r9d, r9d
        xor r15d, r15d
cmm_LBB81_29:
        cmp rax, r15
        je cmm_LBB81_38
        mov eax, r9d
        mov rdi, qword[rbp - 112]
        cmp cx, 8
        ja cmm_LBB81_33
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
        jae cmm_LBB81_39
        shl eax, 2
        mov rdi, r14
cmm_LBB81_33:
        mov edx, eax
        movzx ecx, word[rdi + rdx]
        movzx eax, byte[rdi + rdx + 2]
        shl eax, 16
        or eax, ecx
        cmp byte[rbp - 64], 0
        mov qword[rbp - 144], r8
        mov dword[rbp - 80], r9d
        je cmm_LBB81_35
        movzx ecx, byte[rdi + rdx + 3]
        shl ecx, 24
        or eax, ecx
        jmp cmm_LBB81_37
cmm_LBB81_35:
        test ebx, ebx
        je cmm_LBB81_37
        mov ecx, r15d
        shr ecx, 3
        add ecx, dword[rbp - 68]
        mov rdx, qword[rbp - 48]
        movzx edx, byte[rdx + rcx]
        mov ecx, r15d
        and cl, 7
        shl edx, cl
        lea ecx, [rax - 16777216]
        test dl, dl
        cmovs ecx, eax
        mov eax, ecx
cmm_LBB81_37:
        mov rdi, r13
        mov esi, r15d
        mov rdx, qword[rbp - 104]
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        inc r15
        mov r9d, dword[rbp - 80]
        add r9d, dword[rbp - 76]
        mov ecx, dword[rbp - 56]
        mov r8, qword[rbp - 144]
        add r8d, ecx
        mov rax, qword[rbp - 96]
        jmp cmm_LBB81_29
cmm_LBB81_38:
        mov rsi, qword[rbp - 104]
        inc esi
        jmp cmm_LBB81_27
cmm_LBB81_39:
        mov rdi, r13
        call _ZL11img_destroym
        jmp cmm_LBB81_1
_ZL12img_read_pngPKhj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 248
        cmp esi, 45
        jb cmm_LBB82_8
        mov r15d, esi
        mov r12, rdi
        call _ZL6img_bePKh
        cmp eax, -1991225785
        jne cmm_LBB82_8
        lea rdi, [r12 + 4]
        call _ZL6img_bePKh
        cmp eax, 218765834
        jne cmm_LBB82_8
        lea rdi, [r12 + 8]
        call _ZL6img_bePKh
        cmp eax, 13
        jne cmm_LBB82_8
        lea rdi, [r12 + 12]
        call _ZL6img_bePKh
        cmp eax, 1229472850
        jne cmm_LBB82_8
        cmp byte[r12 + 26], 0
        jne cmm_LBB82_8
        cmp byte[r12 + 27], 0
        jne cmm_LBB82_8
        cmp byte[r12 + 28], 1
        jbe cmm_LBB82_10
cmm_LBB82_8:
        xor r13d, r13d
cmm_LBB82_9:
        mov rax, r13
        add rsp, 248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB82_10:
        lea rdi, [r12 + 16]
        call _ZL6img_bePKh
        mov ebx, eax
        lea rdi, [r12 + 20]
        call _ZL6img_bePKh
        mov edx, -65536
        lea ecx, [rbx + rdx]
        xor r13d, r13d
        cmp ecx, -65535
        jb cmm_LBB82_9
        add edx, eax
        cmp edx, -65535
        jb cmm_LBB82_9
        mov ecx, eax
        imul ecx, ebx
        cmp ecx, 16777215
        ja cmm_LBB82_9
        movzx ecx, byte[r12 + 24]
        movzx r10d, byte[r12 + 25]
        push 1
        pop r9
        mov r8b, 1
        test r10d, r10d
        je cmm_LBB82_19
        cmp r10d, 6
        je cmm_LBB82_20
        cmp r10d, 3
        je cmm_LBB82_19
        cmp r10d, 4
        je cmm_LBB82_23
        cmp r10d, 2
        jne cmm_LBB82_8
        push 3
        jmp cmm_LBB82_21
cmm_LBB82_19:
        mov sil, 1
        jmp cmm_LBB82_24
cmm_LBB82_20:
        push 4
cmm_LBB82_21:
        pop r9
        xor esi, esi
        xor r8d, r8d
        jmp cmm_LBB82_24
cmm_LBB82_23:
        push 2
        pop r9
        xor esi, esi
cmm_LBB82_24:
        cmp ecx, 8
        je cmm_LBB82_29
        cmp ecx, 16
        mov rdi, rcx
        sete cl
        cmp r10b, 3
        setne dl
        test cl, dl
        mov rcx, rdi
        jne cmm_LBB82_29
        test sil, sil
        je cmm_LBB82_8
        xor r13d, r13d
        cmp ecx, 4
        ja cmm_LBB82_9
        mov rdx, rcx
        push 22
        pop rcx
        bt ecx, edx
        mov rcx, rdx
        jae cmm_LBB82_9
cmm_LBB82_29:
        mov r14d, r10d
        mov dword[rbp - 60], r9d
        mov dword[rbp - 208], r8d
        mov qword[rbp - 160], rcx
        mov qword[rbp - 120], rax
        mov edi, r15d
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 200], rax
        test rax, rax
        je cmm_LBB82_8
        mov qword[rbp - 128], rbx
        mov r9d, r14d
        test r9b, -5
        sete byte[rbp - 96]
        push 1
        pop rax
        mov rcx, qword[rbp - 160]
        shl eax, cl
        mov dword[rbp - 192], eax
        push 8
        pop r10
        mov dword[rbp - 56], 0
        xor r13d, r13d
        mov dword[rbp - 64], 0
        mov dword[rbp - 104], 0
        xor esi, esi
        mov qword[rbp - 136], 0
        mov dword[rbp - 100], r14d
cmm_LBB82_31:
        mov qword[rbp - 80], rsi
        mov ebx, r15d
        sub ebx, r10d
        cmp ebx, 12
        jb cmm_LBB82_129
        mov qword[rbp - 144], r10
        mov r14d, r10d
        lea rdi, [r12 + r14]
        call _ZL6img_bePKh
        mov qword[rbp - 88], rax
        mov qword[rbp - 48], r14
        add r14, r12
        add r14, 4
        mov rdi, r14
        call _ZL6img_bePKh
        mov rcx, qword[rbp - 88]
        mov dword[rbp - 72], eax
        add ebx, -12
        cmp ecx, ebx
        ja cmm_LBB82_129
        mov rax, qword[rbp - 48]
        add rax, r12
        add rax, 8
        mov qword[rbp - 48], rax
        lea esi, [rcx + 4]
        mov qword[rbp - 168], r14
        mov rdi, r14
        mov rbx, rcx
        call _ZL7img_crcPKhj
        mov r14d, eax
        mov edi, ebx
        add rdi, qword[rbp - 48]
        call _ZL6img_bePKh
        cmp r14d, eax
        mov ebx, dword[rbp - 104]
        jne cmm_LBB82_129
        mov edi, r13d
        mov eax, dword[rbp - 72]
        cmp eax, 1229209940
        mov r9d, dword[rbp - 100]
        mov rsi, qword[rbp - 80]
        mov r10, qword[rbp - 144]
        je cmm_LBB82_55
        cmp eax, 1229472850
        mov r8, qword[rbp - 88]
        je cmm_LBB82_41
        cmp eax, 1347179589
        je cmm_LBB82_48
        cmp eax, 1951551059
        je cmm_LBB82_42
        cmp eax, 1229278788
        je cmm_LBB82_64
        mov rax, qword[rbp - 168]
        test byte[rax], 32
        je cmm_LBB82_129
        test r13d, r13d
        setne al
        or al, byte[rbp - 56]
        mov dword[rbp - 56], eax
        jmp cmm_LBB82_63
cmm_LBB82_41:
        cmp r10d, 8
        je cmm_LBB82_63
        jmp cmm_LBB82_129
cmm_LBB82_42:
        test rsi, rsi
        jne cmm_LBB82_129
        test r13d, r13d
        jne cmm_LBB82_129
        mov r13d, 0
        test r8d, r8d
        je cmm_LBB82_130
        xor r13d, r13d
        cmp r9d, 3
        jne cmm_LBB82_57
        cmp r8d, ebx
        ja cmm_LBB82_130
        mov dword[rbp - 64], r8d
        jmp cmm_LBB82_62
cmm_LBB82_48:
        cmp qword[rbp - 136], 0
        jne cmm_LBB82_129
        test r13d, r13d
        jne cmm_LBB82_129
        mov r13d, 0
        test r8d, r8d
        je cmm_LBB82_130
        mov eax, r8d
        xor edx, edx
        push 3
        pop rcx
        div ecx
        test edx, edx
        setne al
        cmp r8d, 769
        setae cl
        or cl, byte[rbp - 96]
        or cl, al
        jne cmm_LBB82_129
        xor r13d, r13d
        mov eax, r8d
        xor edx, edx
        mov cx, 3
        div cx
        movzx ebx, ax
        cmp r9d, 3
        jne cmm_LBB82_54
        cmp dword[rbp - 192], ebx
        jb cmm_LBB82_130
cmm_LBB82_54:
        mov rax, qword[rbp - 48]
        mov qword[rbp - 136], rax
        jmp cmm_LBB82_63
cmm_LBB82_55:
        cmp r9b, 3
        sete al
        cmp qword[rbp - 136], 0
        sete cl
        and cl, al
        mov eax, dword[rbp - 56]
        or al, cl
        test al, 1
        mov rdx, qword[rbp - 88]
        jne cmm_LBB82_129
        add rdi, qword[rbp - 200]
        mov rsi, qword[rbp - 48]
        call _ZL6memmovmmj
        mov r8, qword[rbp - 88]
        add r13d, r8d
        mov dword[rbp - 56], 0
        mov rsi, qword[rbp - 80]
        mov r10, qword[rbp - 144]
        jmp cmm_LBB82_63
cmm_LBB82_57:
        test r9d, r9d
        je cmm_LBB82_60
        cmp r9d, 2
        jne cmm_LBB82_130
        push 6
        pop rax
        mov dword[rbp - 64], eax
        mov rsi, qword[rbp - 48]
        cmp r8d, 6
        jne cmm_LBB82_130
        jmp cmm_LBB82_63
cmm_LBB82_60:
        cmp r8d, 2
        jne cmm_LBB82_130
        push 2
        pop rax
        mov dword[rbp - 64], eax
cmm_LBB82_62:
        mov rsi, qword[rbp - 48]
cmm_LBB82_63:
        mov dword[rbp - 104], ebx
        add r10d, r8d
        add r10d, 12
        jmp cmm_LBB82_31
cmm_LBB82_64:
        mov qword[rbp - 48], rdi
        add r15d, -12
        xor r10d, r15d
        or r10d, r8d
        sete al
        test r13d, r13d
        setne cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB82_129
        movzx r12d, byte[r12 + 28]
        mov rsi, qword[rbp - 120]
        lea r15d, [rsi - 1]
        test r12, r12
        lea rdx, [rbp - 284]
        mov rax, qword[rbp - 128]
        mov dword[rdx], eax
        mov eax, dword[rbp - 60]
        mov dword[rdx + 4], eax
        push 7
        pop rcx
        cmove rcx, r12
        mov rax, qword[rbp - 160]
        mov dword[rdx + 8], eax
        xor ebx, ebx
        lea rdx, [_ZZL12img_read_pngPKhjE6passes]
        mov qword[rbp - 112], r12
        mov qword[rbp - 240], rcx
cmm_LBB82_66:
        cmp r12, rcx
        ja cmm_LBB82_71
        movzx eax, byte[rdx + 4*r12]
        cmp dword[rbp - 128], eax
        jbe cmm_LBB82_70
        movzx r13d, byte[rdx + 4*r12 + 1]
        cmp esi, r13d
        jbe cmm_LBB82_70
        movzx ecx, byte[rdx + 4*r12 + 2]
        movzx r14d, byte[rdx + 4*r12 + 3]
        mov edx, r14d
        shl edx, 24
        shl ecx, 16
        or ecx, edx
        mov esi, r13d
        shl esi, 8
        or esi, ecx
        or esi, eax
        lea rdi, [rbp - 284]
        call _ZZL12img_read_pngPKhjENK3$_0clEZL12img_read_pngS0_jE4Pass
        mov rsi, qword[rbp - 120]
        mov ecx, eax
        lea eax, [r15 + r14]
        sub eax, r13d
        xor edx, edx
        div r14d
        lea rdx, [_ZZL12img_read_pngPKhjE6passes]
        imul rax, rcx
        mov rcx, qword[rbp - 240]
        add rbx, rax
cmm_LBB82_70:
        inc r12
        jmp cmm_LBB82_66
cmm_LBB82_71:
        mov rdi, rbx
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 176], rax
        test rax, rax
        je cmm_LBB82_129
        mov rdi, qword[rbp - 200]
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 176]
        mov rcx, rbx
        call cmm_inflate
        test eax, eax
        jne cmm_LBB82_132
        push 3
        pop rdx
        mov rdi, qword[rbp - 128]
        mov rsi, qword[rbp - 120]
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB82_132
        mov r13, rax
        mov esi, dword[rbp - 60]
        mov edi, esi
        mov rcx, qword[rbp - 160]
        imul edi, ecx
        add edi, 7
        shr edi, 3
        mov edx, dword[rbp - 100]
        cmp edx, 3
        sete al
        cmp cl, 8
        setb r8b
        or r8b, al
        mov byte[rbp - 56], r8b
        mov ebx, ecx
        shr ebx, 3
        mov eax, edx
        and al, -3
        mov byte[rbp - 49], al
        mov eax, edi
        sub eax, ebx
        mov qword[rbp - 264], rax
        push -1
        pop rax
        shl eax, cl
        not eax
        mov dword[rbp - 152], eax
        mov dword[rbp - 144], edi
        mov eax, edi
        mov r12d, esi
        push 1
        pop rcx
        mov qword[rbp - 272], rax
        sub rcx, rax
        mov qword[rbp - 248], rcx
        neg r12
        mov rax, qword[rbp - 176]
        mov qword[rbp - 72], rax
cmm_LBB82_75:
        mov rax, qword[rbp - 240]
        cmp qword[rbp - 112], rax
        ja cmm_LBB82_133
        mov rax, qword[rbp - 112]
        lea rcx, [_ZZL12img_read_pngPKhjE6passes]
        movzx eax, byte[rcx + 4*rax]
        mov dword[rbp - 148], eax
        cmp dword[rbp - 128], eax
        jbe cmm_LBB82_128
        mov rax, qword[rbp - 112]
        lea rcx, [_ZZL12img_read_pngPKhjE6passes]
        movzx eax, byte[rcx + 4*rax + 1]
        mov dword[rbp - 92], eax
        cmp dword[rbp - 120], eax
        jbe cmm_LBB82_128
        mov rax, qword[rbp - 112]
        lea rcx, [_ZZL12img_read_pngPKhjE6passes]
        movzx edx, byte[rcx + 4*rax + 2]
        movzx eax, byte[rcx + 4*rax + 3]
        mov dword[rbp - 204], eax
        shl eax, 24
        mov dword[rbp - 96], edx
        mov ecx, edx
        shl ecx, 16
        or ecx, eax
        mov r14d, dword[rbp - 92]
        mov esi, r14d
        shl esi, 8
        or esi, ecx
        add esi, dword[rbp - 148]
        lea rdi, [rbp - 284]
        call _ZZL12img_read_pngPKhjENK3$_0clEZL12img_read_pngS0_jE4Pass
        mov edx, eax
        dec eax
        mov qword[rbp - 192], rax
        mov rcx, qword[rbp - 72]
        mov rax, rcx
        sub rax, rdx
        inc rax
        mov qword[rbp - 184], rax
        mov rax, qword[rbp - 248]
        add rcx, rax
        mov qword[rbp - 232], rcx
        mov qword[rbp - 216], rdx
        sub rcx, rdx
        mov qword[rbp - 224], rcx
        mov dword[rbp - 48], r14d
cmm_LBB82_79:
        mov eax, dword[rbp - 48]
        cmp eax, dword[rbp - 120]
        jae cmm_LBB82_128
        mov rax, qword[rbp - 72]
        mov al, byte[rax]
        cmp al, 4
        ja cmm_LBB82_131
        test al, al
        je cmm_LBB82_99
        xor ecx, ecx
cmm_LBB82_83:
        cmp qword[rbp - 192], rcx
        je cmm_LBB82_99
        cmp rcx, qword[rbp - 272]
        jae cmm_LBB82_87
        xor edx, edx
        mov edi, 0
        mov esi, 0
        mov r8d, dword[rbp - 48]
        cmp r8d, dword[rbp - 92]
        jbe cmm_LBB82_90
        mov rdx, qword[rbp - 184]
        mov dil, byte[rdx + rcx]
        xor edx, edx
        jmp cmm_LBB82_89
cmm_LBB82_87:
        xor edi, edi
        mov rdx, qword[rbp - 232]
        mov dl, byte[rdx + rcx]
        mov esi, dword[rbp - 48]
        cmp esi, dword[rbp - 92]
        jbe cmm_LBB82_89
        mov rsi, qword[rbp - 184]
        mov dil, byte[rsi + rcx]
        mov rsi, qword[rbp - 224]
        movzx esi, byte[rsi + rcx]
        jmp cmm_LBB82_90
cmm_LBB82_89:
        xor esi, esi
cmm_LBB82_90:
        movzx edx, dl
        cmp al, 1
        je cmm_LBB82_98
        movzx edi, dil
        movzx r8d, al
        cmp r8d, 3
        je cmm_LBB82_94
        cmp r8d, 2
        jne cmm_LBB82_95
        mov edx, edi
        jmp cmm_LBB82_98
cmm_LBB82_94:
        add edx, edi
        shr edx, 1
        jmp cmm_LBB82_98
cmm_LBB82_95:
        mov r9d, esi
        sub r9d, edi
        mov r8d, edi
        sub r8d, esi
        cmovb r8d, r9d
        mov r10d, esi
        sub r10d, edx
        mov r9d, edx
        sub r9d, esi
        cmovb r9d, r10d
        lea r10d, [rdx + rdi]
        mov r11d, esi
        add r11d, esi
        mov r14d, r11d
        sub r14d, r10d
        sub r10d, r11d
        cmovb r10d, r14d
        cmp r9d, r10d
        ja cmm_LBB82_97
        mov esi, edi
cmm_LBB82_97:
        cmp r8d, r10d
        cmova edx, esi
        cmp r8d, r9d
        cmova edx, esi
cmm_LBB82_98:
        mov rsi, qword[rbp - 72]
        add byte[rsi + rcx + 1], dl
        inc rcx
        jmp cmm_LBB82_83
cmm_LBB82_99:
        mov rax, qword[rbp - 72]
        lea rcx, [rax + 1]
        mov qword[rbp - 168], rcx
        mov rcx, qword[rbp - 216]
        add rax, rcx
        mov qword[rbp - 256], rax
        mov dword[rbp - 88], 0
        mov r14d, dword[rbp - 148]
        xor r15d, r15d
cmm_LBB82_100:
        cmp r14d, dword[rbp - 128]
        jae cmm_LBB82_127
        cmp byte[rbp - 56], 0
        je cmm_LBB82_106
        mov r8d, r15d
        mov eax, r15d
        mov rdx, qword[rbp - 160]
        imul eax, edx
        mov ecx, eax
        shr ecx, 3
        mov rsi, qword[rbp - 168]
        movzx edi, byte[rsi + rcx]
        and eax, 7
        add eax, edx
        mov cl, 8
        sub cl, al
        shr edi, cl
        and edi, dword[rbp - 152]
        cmp dword[rbp - 100], 3
        jne cmm_LBB82_121
        cmp edi, dword[rbp - 104]
        jae cmm_LBB82_131
        mov eax, edi
        lea rdx, [rax + 2*rax]
        mov rsi, qword[rbp - 136]
        movzx eax, byte[rsi + rdx]
        movzx ecx, byte[rsi + rdx + 1]
        movzx edx, byte[rsi + rdx + 2]
        mov esi, 255
        cmp edi, dword[rbp - 64]
        jae cmm_LBB82_125
        mov rsi, qword[rbp - 80]
        movzx esi, byte[rsi + rdi]
        jmp cmm_LBB82_125
cmm_LBB82_106:
        mov dword[rbp - 60], r15d
        mov eax, r15d
        imul eax, dword[rbp - 144]
        mov rcx, qword[rbp - 168]
        lea rdi, [rcx + rax]
        movzx eax, byte[rcx + rax]
        mov ecx, eax
        mov edx, eax
        cmp byte[rbp - 208], 0
        jne cmm_LBB82_108
        movzx ecx, byte[rdi + rbx]
        movzx edx, byte[rdi + 2*rbx]
cmm_LBB82_108:
        mov esi, 255
        cmp byte[rbp - 49], 4
        jne cmm_LBB82_110
        mov rsi, qword[rbp - 264]
        movzx esi, byte[rdi + rsi]
cmm_LBB82_110:
        cmp qword[rbp - 80], 0
        je cmm_LBB82_120
        mov edi, dword[rbp - 88]
        add rdi, qword[rbp - 72]
        xor r8d, r8d
        xor esi, esi
        mov r15, qword[rbp - 80]
cmm_LBB82_112:
        inc r8
        mov r9, rbx
        imul r9, r8
cmm_LBB82_113:
        lea r10, [r12 + r8]
        cmp r10, 1
        je cmm_LBB82_120
        xor r10d, r10d
        cmp ebx, 2
        jne cmm_LBB82_116
        movzx r10d, byte[rdi + 2*r8 - 1]
cmm_LBB82_116:
        movzx r11d, byte[r15 + 2*r8 - 2]
        cmp r10d, r11d
        jne cmm_LBB82_119
        mov r10b, byte[r15 + 2*r8 - 1]
        inc r8
        cmp r10b, byte[rdi + r9]
        lea r9, [r9 + rbx]
        je cmm_LBB82_113
        dec r8
cmm_LBB82_119:
        mov esi, 255
        jmp cmm_LBB82_112
cmm_LBB82_120:
        mov r15d, dword[rbp - 60]
        jmp cmm_LBB82_126
cmm_LBB82_121:
        imul eax, edi, 255
        xor edx, edx
        div dword[rbp - 152]
        mov esi, 255
        cmp qword[rbp - 80], 0
        je cmm_LBB82_124
        mov rcx, qword[rbp - 80]
        cmp byte[rcx], 0
        jne cmm_LBB82_124
        mov rcx, qword[rbp - 80]
        movzx ecx, byte[rcx + 1]
        cmp edi, ecx
        mov ecx, 0
        cmove esi, ecx
cmm_LBB82_124:
        mov ecx, eax
        mov edx, eax
cmm_LBB82_125:
        mov r15d, r8d
cmm_LBB82_126:
        shl esi, 24
        or esi, edx
        shl eax, 16
        shl ecx, 8
        or ecx, eax
        or ecx, esi
        mov rdi, r13
        mov esi, r14d
        mov edx, dword[rbp - 48]
        call _ZL9img_storeP12libimg_imagejjj
        add r14d, dword[rbp - 96]
        inc r15d
        mov eax, dword[rbp - 88]
        add eax, dword[rbp - 144]
        mov dword[rbp - 88], eax
        jmp cmm_LBB82_100
cmm_LBB82_127:
        mov eax, dword[rbp - 48]
        add eax, dword[rbp - 204]
        mov dword[rbp - 48], eax
        mov rax, qword[rbp - 216]
        add qword[rbp - 184], rax
        add qword[rbp - 224], rax
        add qword[rbp - 232], rax
        mov rax, qword[rbp - 256]
        mov qword[rbp - 72], rax
        jmp cmm_LBB82_79
cmm_LBB82_128:
        inc qword[rbp - 112]
        jmp cmm_LBB82_75
cmm_LBB82_129:
        xor r13d, r13d
cmm_LBB82_130:
        mov rsi, qword[rbp - 200]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        jmp cmm_LBB82_9
cmm_LBB82_131:
        mov rdi, r13
        call _ZL11img_destroym
cmm_LBB82_132:
        xor r13d, r13d
cmm_LBB82_133:
        mov rsi, qword[rbp - 176]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        jmp cmm_LBB82_130
_ZN8kiv_tiffL10tiff_dwordEPKhi:
        push rbp
        mov rbp, rsp
        test esi, esi
        je cmm_LBB83_2
        mov eax, dword[rdi]
        bswap eax
        jmp cmm_LBB83_3
cmm_LBB83_2:
        mov eax, dword[rdi]
cmm_LBB83_3:
        pop rbp
        ret
_ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj:
        push rbp
        mov rbp, rsp
        mov eax, esi
        shl rax, 4
        mov ecx, dword[rdi + rax + 32]
        cmp ecx, 1
        jne cmm_LBB84_1
        xor edx, edx
        pop rbp
        jmp _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
cmm_LBB84_1:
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
        jne cmm_LBB85_5
        test esi, esi
        je cmm_LBB85_3
        movzx eax, word[rdi]
        rol ax, 8
        jmp cmm_LBB85_4
cmm_LBB85_5:
        pop rbp
        jmp _ZN8kiv_tiffL10tiff_dwordEPKhi
cmm_LBB85_3:
        movzx eax, word[rdi]
cmm_LBB85_4:
        movzx eax, ax
        pop rbp
        ret
_ZN8kiv_tiffL9tiff_copyEPhPKhm:
        push rbp
        mov rbp, rsp
        xor eax, eax
cmm_LBB86_1:
        cmp rdx, rax
        je cmm_LBB86_2
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        jmp cmm_LBB86_1
cmm_LBB86_2:
        pop rbp
        ret
_ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj:
        push rbp
        mov rbp, rsp
        mov r8d, dword[rdi + 288]
        cmp r8d, 8
        je cmm_LBB87_6
        cmp r8d, 16
        jne cmm_LBB87_7
        add edx, edx
        cmp dword[rdi + 16], 0
        je cmm_LBB87_4
        movzx eax, byte[rsi + rdx]
        jmp cmm_LBB87_5
cmm_LBB87_6:
        mov eax, edx
        movzx eax, byte[rsi + rax]
        jmp cmm_LBB87_8
cmm_LBB87_7:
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
        jmp cmm_LBB87_8
cmm_LBB87_4:
        movzx eax, byte[rsi + rdx + 1]
cmm_LBB87_5:
        movzx eax, ax
cmm_LBB87_8:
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
        jb cmm_LBB89_14
        lea rdi, [r15 + 8]
        mov qword[r12], rdi
        test r15, r15
        je cmm_LBB89_14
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
        je cmm_LBB89_9
        cmp dword[rbx], 1
        jne cmm_LBB89_9
        cmp r13, 4
        jl cmm_LBB89_5
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        lea ecx, [rax - 257]
        cmp ecx, -256
        jb cmm_LBB89_5
        lea ecx, [rax + 4]
        cmp r15d, ecx
        sete cl
        lea eax, [rax + 2*rax]
        add eax, 4
        cmp r15d, eax
        sete dl
        or dl, cl
        cmp dl, 1
        jne cmm_LBB89_5
        mov rcx, qword[rbp - 56]
        mov dword[rcx], eax
        mov r15d, eax
        mov rdi, qword[rbp - 64]
cmm_LBB89_9:
        mov edx, r15d
        cmp r13, rdx
        jae cmm_LBB89_11
        mov rax, qword[rbp - 48]
        and qword[rax], 0
cmm_LBB89_5:
        xor eax, eax
cmm_LBB89_14:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB89_11:
        lea rcx, [rdi + rdx]
        mov qword[r12], rcx
        mov rcx, qword[rbp - 48]
        mov qword[rcx], rdi
        cmp dword[rbx], 0
        je cmm_LBB89_13
        push 1
        pop rax
        jmp cmm_LBB89_14
cmm_LBB89_13:
        xor eax, eax
        test rdx, rdx
        sete al
        jmp cmm_LBB89_14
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
        jb cmm_LBB90_6
        lea r15, [rdi + 4]
        mov qword[r14], r15
        test rdi, rdi
        je cmm_LBB90_6
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov eax, eax
        sub r12, r15
        cmp r12, rax
        jb cmm_LBB90_6
        lea rcx, [r15 + rax]
        mov qword[r14], rcx
        test rax, rax
        je cmm_LBB90_4
        dec eax
        xor ebx, ebx
        cmp byte[r15 + rax], 0
        sete bl
        jmp cmm_LBB90_6
cmm_LBB90_4:
        push 1
        pop rbx
cmm_LBB90_6:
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
        sub rsp, 24
        xor r14d, r14d
        cmp esi, 26
        jb cmm_LBB91_19
        mov r13d, edx
        mov ebx, esi
        mov rdx, qword[rdi + 24]
        mov rax, rdx
        sub rax, rbx
        jbe cmm_LBB91_19
        cmp rax, 16
        jb cmm_LBB91_19
        mov r15, r9
        mov r12d, r8d
        mov qword[rbp - 64], rdx
        mov qword[rbp - 48], rcx
        mov rax, qword[rdi]
        mov qword[rbp - 56], rax
        add rbx, rax
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, r13d
        jne cmm_LBB91_19
        lea rdi, [rbx + 4]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, dword[rbp - 48]
        jne cmm_LBB91_19
        lea rdi, [rbx + 8]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, r12d
        jne cmm_LBB91_19
        add rbx, 12
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, 26
        jb cmm_LBB91_19
        mov r12d, eax
        mov rbx, qword[rbp - 64]
        sub rbx, r12
        jbe cmm_LBB91_19
        cmp rbx, 8
        jb cmm_LBB91_19
        add r12, qword[rbp - 56]
        mov rdi, r12
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, r13d
        jne cmm_LBB91_19
        lea rdi, [r12 + 4]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov rcx, qword[rbp - 48]
        cmp eax, ecx
        jne cmm_LBB91_19
        add r13d, 63
        shr r13d, 6
        mov dword[r15 + 8], r13d
        add ecx, 63
        shr ecx, 6
        mov dword[r15 + 12], ecx
        imul rcx, r13
        lea r13, [4*rcx + 4]
        add rbx, -8
        cmp r13, rbx
        jbe cmm_LBB91_13
        and qword[r15], 0
        jmp cmm_LBB91_19
cmm_LBB91_13:
        add r12, 8
        mov qword[rbp - 48], rcx
        lea rdi, [4*rcx]
        mov qword[r15], r12
        add rdi, r12
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test eax, eax
        jne cmm_LBB91_19
        add r13, r12
        mov r14, qword[rbp - 56]
        not r14
        add r14, r13
        xor eax, eax
cmm_LBB91_15:
        mov rbx, rax
        cmp qword[rbp - 48], rax
        je cmm_LBB91_18
        mov rdi, r12
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov ecx, eax
        cmp r14, rcx
        jae cmm_LBB91_18
        lea rax, [rbx + 1]
        add r12, 4
        mov r14, rcx
        cmp qword[rbp - 64], rcx
        ja cmm_LBB91_15
cmm_LBB91_18:
        xor r14d, r14d
        cmp rbx, qword[rbp - 48]
        setae r14b
cmm_LBB91_19:
        mov eax, r14d
        add rsp, 24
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
        mov r14d, ecx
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
        je cmm_LBB92_2
        mov edx, eax
        jmp cmm_LBB92_3
cmm_LBB92_2:
        mov rdx, qword[r12 + 24]
cmm_LBB92_3:
        mov rcx, qword[r12]
        mov esi, r13d
        lea r9, [rcx + rsi]
        cmp dword[r12 + 48], 0
        mov eax, dword[rbp - 44]
        je cmm_LBB92_23
        add rcx, rdx
        push 1
        pop rdx
        mov rsi, qword[rbp - 56]
        xor edi, edi
cmm_LBB92_5:
        cmp rdi, rax
        je cmm_LBB92_6
        mov qword[rbp - 64], rdi
        xor r8d, r8d
cmm_LBB92_8:
        mov r12d, r14d
        sub r12d, r8d
        jbe cmm_LBB92_22
        cmp rcx, r9
        je cmm_LBB92_10
        test r9, r9
        je cmm_LBB92_10
        lea r11, [r9 + 1]
        movzx r10d, byte[r9]
        lea edi, [r10 - 127]
        cmp dil, 1
        ja cmm_LBB92_15
        mov rdi, rcx
        sub rdi, r11
        cmp rdi, 2
        jb cmm_LBB92_10
        movzx edi, word[r9 + 1]
        add r9, 3
        rol di, 8
        movzx ebx, di
        mov r11, r9
        jmp cmm_LBB92_16
cmm_LBB92_15:
        mov edi, 256
        sub edi, r10d
        lea ebx, [r10 + 1]
        test r10b, r10b
        cmovs ebx, edi
cmm_LBB92_16:
        lea edi, [rbx - 1]
        cmp edi, r12d
        jae cmm_LBB92_10
        test r10b, r10b
        mov r12d, ebx
        mov r9, rdx
        cmovs r9, r12
        mov rdi, rcx
        sub rdi, r11
        cmp r9, rdi
        ja cmm_LBB92_10
        mov r13d, r8d
        imul r13d, dword[rbp - 44]
        add r13, rsi
        xor edi, edi
cmm_LBB92_19:
        cmp r12, rdi
        je cmm_LBB92_21
        test r10b, r10b
        mov r15d, 0
        cmovs r15, rdi
        mov r15b, byte[r11 + r15]
        mov byte[r13], r15b
        inc rdi
        add r13, rax
        jmp cmm_LBB92_19
cmm_LBB92_21:
        add r11, r9
        add ebx, r8d
        mov r9, r11
        mov r8d, ebx
        jmp cmm_LBB92_8
cmm_LBB92_22:
        mov rdi, qword[rbp - 64]
        inc rdi
        inc rsi
        jmp cmm_LBB92_5
cmm_LBB92_10:
        xor eax, eax
        jmp cmm_LBB92_24
cmm_LBB92_23:
        mov ecx, r14d
        imul rax, rcx
        sub rdx, rsi
        xor ecx, ecx
        cmp rax, rdx
        cmova r9, rcx
        mov rax, r9
cmm_LBB92_24:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB92_6:
        mov rax, qword[rbp - 56]
        jmp cmm_LBB92_24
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
        jne cmm_LBB93_1
        shl r8d, 16
        mov r9d, esi
        shl r9d, 8
        or r9d, r8d
        or r9d, esi
        jmp cmm_LBB93_6
cmm_LBB93_1:
        push rbp
        mov rbp, rsp
        push rbx
        sub r8d, esi
        mov ebx, r10d
        shr ebx, 1
        xor r9d, r9d
        xor ecx, ecx
cmm_LBB93_2:
        cmp ecx, 23
        ja cmm_LBB93_3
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
        jmp cmm_LBB93_2
cmm_LBB93_3:
        pop rbx
        pop rbp
cmm_LBB93_6:
        mov eax, r9d
        ret
_ZL10img_numberRPKhS0_:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
cmm_LBB94_1:
        cmp rcx, rsi
        je cmm_LBB94_2
        movzx eax, byte[rcx]
        lea edx, [rax - 9]
        cmp edx, 5
        jb cmm_LBB94_13
        cmp eax, 32
        je cmm_LBB94_13
        cmp eax, 35
        jne cmm_LBB94_2
cmm_LBB94_9:
        cmp rcx, rsi
        je cmm_LBB94_1
        movzx eax, byte[rcx]
        cmp eax, 10
        je cmm_LBB94_1
        cmp eax, 13
        je cmm_LBB94_1
        inc rcx
        mov qword[rdi], rcx
        jmp cmm_LBB94_9
cmm_LBB94_13:
        inc rcx
        mov qword[rdi], rcx
        jmp cmm_LBB94_1
cmm_LBB94_2:
        xor eax, eax
        xor edx, edx
cmm_LBB94_3:
        cmp rcx, rsi
        je cmm_LBB94_17
        movzx r8d, byte[rcx]
        lea r9d, [r8 - 48]
        cmp r9b, 9
        ja cmm_LBB94_14
        imul edx, edx, 10
        lea r8, [rcx + 1]
        mov qword[rdi], r8
        movzx ecx, byte[rcx]
        add edx, ecx
        add edx, -48
        mov rcx, r8
        cmp edx, 65535
        jbe cmm_LBB94_3
        jmp cmm_LBB94_17
cmm_LBB94_14:
        cmp r8d, 32
        ja cmm_LBB94_17
        mov esi, r8d
        mov r8, 4294983168
        bt r8, rsi
        jae cmm_LBB94_17
        inc rcx
        mov qword[rdi], rcx
        mov eax, edx
cmm_LBB94_17:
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
cmm_LBB96_1:
        dec edi
        je cmm_LBB96_2
        mov r8d, dword[rcx]
        cmp r8d, dword[rdx]
        jae cmm_LBB96_2
        mov r9, qword[rsi]
        lea r10d, [r8 + 1]
        mov dword[rcx], r10d
        movzx r8d, byte[r9 + r8]
        shl eax, 7
        mov r9d, r8d
        and r9d, 127
        or eax, r9d
        test r8b, r8b
        js cmm_LBB96_1
        jmp cmm_LBB96_5
cmm_LBB96_2:
        xor eax, eax
cmm_LBB96_5:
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
cmm_LBB97_1:
        cmp r14, r12
        jae cmm_LBB97_24
        movzx edi, byte[r14]
        cmp rdi, 32
        ja cmm_LBB97_5
        bt rcx, rdi
        jae cmm_LBB97_5
        inc r14
        jmp cmm_LBB97_1
cmm_LBB97_5:
        mov rdx, r12
        sub rdx, r14
        cmp rdx, 2
        jl cmm_LBB97_20
        cmp dil, 47
        jne cmm_LBB97_20
        movzx edx, byte[r14 + 1]
        cmp edx, 47
        je cmm_LBB97_15
        cmp edx, 42
        jne cmm_LBB97_20
        mov rdx, rax
        sub rdx, r14
        add r14, 4
cmm_LBB97_10:
        cmp rdx, 2
        jl cmm_LBB97_14
        cmp byte[r14 - 2], 42
        jne cmm_LBB97_13
        cmp byte[r14 - 1], 47
        je cmm_LBB97_14
cmm_LBB97_13:
        inc r14
        dec rdx
        jmp cmm_LBB97_10
cmm_LBB97_15:
        inc r14
cmm_LBB97_16:
        cmp r14, r12
        jae cmm_LBB97_17
        lea rdx, [r14 + 1]
        cmp byte[r14], 10
        mov r14, rdx
        jne cmm_LBB97_16
        dec rdx
        mov r14, rdx
        jmp cmm_LBB97_1
cmm_LBB97_14:
        cmp rdx, 2
        cmovl r14, r12
        jmp cmm_LBB97_1
cmm_LBB97_17:
        mov r14, r12
        jmp cmm_LBB97_1
cmm_LBB97_20:
        call _ZN7kiv_xbmL7is_nameEj
        test eax, eax
        je cmm_LBB97_24
        lea rcx, [r14 + 1]
cmm_LBB97_22:
        mov r15, rcx
        cmp rcx, r12
        jae cmm_LBB97_25
        movzx edi, byte[r15]
        call _ZN7kiv_xbmL7is_nameEj
        lea rcx, [r15 + 1]
        test eax, eax
        jne cmm_LBB97_22
        jmp cmm_LBB97_25
cmm_LBB97_24:
        cmp r14, r12
        mov r15, r14
        adc r15, 0
cmm_LBB97_25:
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
cmm_LBB98_1:
        cmp rcx, rsi
        je cmm_LBB98_6
        mov al, byte[rdx + rsi]
        test al, al
        je cmm_LBB98_5
        cmp byte[rdi + rsi], al
        jne cmm_LBB98_5
        inc rsi
        jmp cmm_LBB98_1
cmm_LBB98_5:
        xor eax, eax
        cmp ecx, esi
        jne cmm_LBB98_7
cmm_LBB98_6:
        xor eax, eax
        cmp byte[rdx + rcx], 0
        sete al
cmm_LBB98_7:
        pop rbp
        ret
_ZN7kiv_xbmL5fieldENS_9xbm_tokenES0_PKc:
        push rbp
        mov rbp, rsp
        sub esi, ecx
        jbe cmm_LBB99_4
        mov eax, ecx
        xor ecx, ecx
cmm_LBB99_2:
        cmp rax, rcx
        je cmm_LBB99_5
        mov r9b, byte[rdi + rcx]
        cmp r9b, byte[rdx + rcx]
        lea rcx, [rcx + 1]
        je cmm_LBB99_2
cmm_LBB99_4:
        xor eax, eax
        pop rbp
        ret
cmm_LBB99_5:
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
        jb cmm_LBB100_3
        cmp byte[rdi], 48
        jne cmm_LBB100_3
        mov al, byte[rdi + 1]
        and al, -33
        xor edx, edx
        cmp al, 88
        sete dl
        lea r9d, [8*rdx + 8]
        lea rdi, [rdi + 2*rdx]
cmm_LBB100_3:
        cmp rdi, r8
        je cmm_LBB100_11
        push rbp
        mov rbp, rsp
        xor esi, esi
cmm_LBB100_5:
        cmp rdi, r8
        jae cmm_LBB100_9
        movzx r10d, byte[rdi]
        lea eax, [r10 - 48]
        lea edx, [r10 - 48]
        or r10d, 32
        add r10d, -87
        cmp al, 10
        cmovb r10d, edx
        cmp r10d, r9d
        jae cmm_LBB100_8
        mov eax, ecx
        xor edx, edx
        div r9d
        cmp esi, eax
        ja cmm_LBB100_8
        inc rdi
        imul esi, r9d
        add r10d, esi
        mov esi, r10d
        jmp cmm_LBB100_5
cmm_LBB100_8:
        inc ecx
        mov esi, ecx
cmm_LBB100_9:
        pop rbp
        jmp cmm_LBB100_12
cmm_LBB100_11:
        inc ecx
        mov esi, ecx
cmm_LBB100_12:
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
        db 83,101,108,101,99,116,32,97,32,114,101,103,105,111,110,32,102,105,114,115,116,0
cmm_L_str_3:
        db 78,111,32,99,108,105,112,98,111,97,114,100,32,105,109,97,103,101,0
cmm_L_str_4:
        db 67,111,112,121,32,102,97,105,108,101,100,0
cmm_L_str_5:
        db 67,111,112,105,101,100,0
cmm_L_str_6:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,109,97,103,101,0
cmm_L_str_7:
        db 67,97,110,110,111,116,32,111,112,101,110,32,40,109,97,120,32,50,53,54,32,120,32,50,53,54,41,0
cmm_L_str_8:
        db 76,111,97,100,101,100,0
cmm_L_str_9:
        db 69,110,99,111,100,105,110,103,32,102,97,105,108,101,100,0
cmm_L_str_10:
        db 83,97,118,101,100,0
cmm_L_str_11:
        db 83,97,118,101,32,102,97,105,108,101,100,0
cmm_L_str_12:
        db 47,116,109,112,48,47,49,0
cmm_L_str_13:
        db 47,116,109,112,48,47,49,47,105,99,111,110,95,0
cmm_L_str_14:
        db 47,105,99,111,110,95,0
cmm_L_str_15:
        db 46,112,110,103,0
cmm_L_str_16:
        db 78,111,32,102,114,101,101,32,105,99,111,110,32,102,105,108,101,110,97,109,101,0
cmm_L_str_17:
        db 73,99,111,110,32,69,100,105,116,111,114,32,48,46,55,48,32,66,101,116,97,0
cmm_L_str_18:
        db 85,110,100,111,0
cmm_L_str_19:
        db 82,101,100,111,0
cmm_L_str_20:
        db 67,108,101,97,114,0
cmm_L_str_21:
        db 84,101,115,116,0
cmm_L_str_22:
        db 83,101,116,32,66,71,82,0
cmm_L_str_23:
        db 90,0
cmm_L_str_24:
        db 89,0
cmm_L_str_25:
        db 67,108,114,0
cmm_L_str_26:
        db 66,71,0
cmm_L_str_27:
        db 67,111,117,110,116,32,99,111,108,111,114,115,0
cmm_L_str_28:
        db 82,101,112,108,97,99,101,32,49,62,50,0
cmm_L_str_29:
        db 82,101,115,105,122,101,0
cmm_L_str_30:
        db 45,0
cmm_L_str_31:
        db 43,0
cmm_L_str_32:
        db 120,32,32,32,0
cmm_L_str_33:
        db 32,120,32,0
cmm_L_str_34:
        db 80,97,116,104,0
cmm_L_str_35:
        db 87,32,120,32,72,0
cmm_L_str_36:
        db 70,52,32,80,97,116,104,0
cmm_L_str_37:
        db 66,97,99,107,103,114,111,117,110,100,32,102,97,105,108,101,100,0
cmm_L_str_38:
        db 66,97,99,107,103,114,111,117,110,100,32,115,101,116,0
cmm_L_str_39:
        db 85,110,105,113,117,101,32,99,111,108,111,114,115,0
cmm_L_str_40:
        db 85,115,101,32,49,120,49,32,116,111,32,50,53,54,120,50,53,54,0
cmm_L_str_41:
        db 85,115,101,32,70,52,32,102,111,114,32,66,77,80,32,111,114,32,80,78,71,0
cmm_L_str_42:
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
cmm_L_str_43:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_44:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_45:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_46:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_47:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_48:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_49:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_50:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_51:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
cmm_L_str_52:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
cmm_L_str_53:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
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
cmm_L_str_54:
        db 47,76,73,66,47,67,78,86,95,71,73,70,46,75,54,52,0
cmm_L_str_55:
        db 47,76,73,66,47,67,78,86,95,74,80,69,71,46,75,54,52,0
cmm_L_str_56:
        db 118,101,114,115,105,111,110,0
cmm_L_str_57:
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
cmm_L_str_58:
        db 35,0
cmm_L_str_59:
        db 100,101,102,105,110,101,0
cmm_L_str_60:
        db 95,119,105,100,116,104,0
cmm_L_str_61:
        db 95,104,101,105,103,104,116,0
cmm_L_str_62:
        db 115,116,97,116,105,99,0
cmm_L_str_63:
        db 99,111,110,115,116,0
cmm_L_str_64:
        db 117,110,115,105,103,110,101,100,0
cmm_L_str_65:
        db 115,104,111,114,116,0
cmm_L_str_66:
        db 99,104,97,114,0
cmm_L_str_67:
        db 95,98,105,116,115,0
cmm_L_str_68:
        db 91,0
cmm_L_str_69:
        db 93,0
cmm_L_str_70:
        db 61,0
cmm_L_str_71:
        db 123,0
cmm_L_str_72:
        db 44,0
cmm_L_str_73:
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
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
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
_ZL5mouse:
        rb 88
        align 16
cursors:
        rb 56
        align 4
editing:
        dd 0
        align 4
length:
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
        rb 256
        align 16
info:
        rb 96
        align 4
_ZL2sc:
        rb 40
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
_ZL8cmm_proc:
        rb 9384
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 8
_ZL7cmm_box:
        rb 64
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
