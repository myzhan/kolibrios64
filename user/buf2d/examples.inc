; Generated native x86-64 assembly.
examples_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call lib_init
        cmp eax, 1
        jne buf2d_examples_LBB0_1
        xor r12d, r12d
        mov r15d, 0
        test rbx, rbx
        je buf2d_examples_LBB0_4
        movsx eax, byte[rbx]
        add eax, -48
        xor r15d, r15d
        cmp eax, 9
        cmovb r15d, eax
buf2d_examples_LBB0_4:
        mov edi, r15d
        call show
        mov dword[rbp - 44], eax
buf2d_examples_LBB0_5:
        push 8
        pop rcx
        mov eax, r15d
        and eax, -2
        xor r14d, r14d
        cmp eax, 4
        sete r14b
        shl r14d, 26
        or r14, 2051
        lea eax, [r15 + 1]
        cmp r15d, 8
        cmove eax, r12d
        mov dword[rbp - 48], eax
        mov r12d, r15d
        sub r12d, 1
        cmovb r12d, ecx
buf2d_examples_LBB0_6:
        push 1
        pop rbx
buf2d_examples_LBB0_7:
        cmp dword[rbp - 44], 0
        je buf2d_examples_LBB0_8
        test ebx, ebx
        je buf2d_examples_LBB0_15
        movsx esi, word[a+8]
        movsx edx, word[a+10]
        lea rbx, [canvas]
        mov rdi, rbx
        lea rcx, [a]
        call buf2d_bit_blt
        cmp r15d, 8
        jne buf2d_examples_LBB0_14
        movsx esi, word[b+8]
        movsx edx, word[b+10]
        mov rdi, rbx
        lea rcx, [b]
        call buf2d_bit_blt
        movsx esi, word[c+8]
        movsx edx, word[c+10]
        mov rdi, rbx
        lea rcx, [c]
        call buf2d_bit_blt
buf2d_examples_LBB0_14:
        mov rdi, rbx
        call buf2d_draw
        test eax, eax
        je buf2d_examples_LBB0_8
buf2d_examples_LBB0_15:
        xor ebx, ebx
        push 15
        pop rdi
        mov rsi, r14
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js buf2d_examples_LBB0_9
        mov r13, rax
        test r13b, 1
        je buf2d_examples_LBB0_24
        xor ebx, ebx
        call read_key
        cmp eax, 11
        je buf2d_examples_LBB0_22
        cmp eax, 1
        je buf2d_examples_LBB0_9
        lea ebx, [rax - 1]
        cmp ebx, 9
        push -1
        pop rcx
        cmovae ebx, ecx
        cmp eax, 77
        je buf2d_examples_LBB0_21
        cmp eax, 57
        jne buf2d_examples_LBB0_22
buf2d_examples_LBB0_21:
        mov ecx, dword[rbp - 48]
        mov ebx, ecx
buf2d_examples_LBB0_22:
        cmp eax, 75
        cmove ebx, r12d
        cmp ebx, 8
        jbe buf2d_examples_LBB0_23
buf2d_examples_LBB0_24:
        mov ebx, r13d
        shr ebx, 11
        and ebx, 1
        test r13d, 67108866
        je buf2d_examples_LBB0_7
        call pointer
        mov rcx, 1103806595072
        test rax, rcx
        je buf2d_examples_LBB0_7
        movsx esi, ax
        movsx ecx, word[a+8]
        sub esi, ecx
        cmp esi, dword[a+12]
        jae buf2d_examples_LBB0_7
        sar eax, 16
        movsx ecx, word[a+10]
        sub eax, ecx
        cmp eax, dword[a+16]
        jae buf2d_examples_LBB0_7
        cmp r15d, 5
        je buf2d_examples_LBB0_31
        push 1
        pop rbx
        cmp r15d, 4
        jne buf2d_examples_LBB0_7
        lea rdi, [a]
        mov edx, eax
        push 10
        pop rcx
        mov r8d, ecx
        mov r9d, 16711680
        call buf2d_filled_rect_by_size
        jmp buf2d_examples_LBB0_6
buf2d_examples_LBB0_31:
        mov edi, esi
        mov esi, eax
        call smooth
        jmp buf2d_examples_LBB0_6
buf2d_examples_LBB0_23:
        mov edi, ebx
        call show
        mov dword[rbp - 44], eax
        mov r15d, ebx
        xor r12d, r12d
        jmp buf2d_examples_LBB0_5
buf2d_examples_LBB0_1:
        push 1
        pop rbx
        jmp buf2d_examples_LBB0_10
buf2d_examples_LBB0_8:
        push 1
        pop rax
        mov ebx, eax
buf2d_examples_LBB0_9:
        call discard
buf2d_examples_LBB0_10:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
show:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 536
        mov ebx, edi
        mov r15d, 670
        lea r14d, [rbx - 2]
        cmp r14d, 2
        jb buf2d_examples_LBB1_6
        cmp ebx, 4
        je buf2d_examples_LBB1_2
        cmp ebx, 8
        je buf2d_examples_LBB1_6
        xor r15d, r15d
        cmp ebx, 7
        sete r15b
        shl r15d, 6
        add r15d, 330
buf2d_examples_LBB1_6:
        mov r12d, 496
        mov r13d, 1310740
        cmp r14d, 2
        jb buf2d_examples_LBB1_13
        cmp ebx, 4
        je buf2d_examples_LBB1_3
        cmp ebx, 7
        je buf2d_examples_LBB1_11
        cmp ebx, 8
        je buf2d_examples_LBB1_13
        cmp ebx, 6
        mov eax, 275
        mov r12d, 251
        cmove r12d, eax
        jmp buf2d_examples_LBB1_12
buf2d_examples_LBB1_2:
        mov r15d, 500
buf2d_examples_LBB1_3:
        mov r12d, 346
        jmp buf2d_examples_LBB1_12
buf2d_examples_LBB1_11:
        mov r12d, 458
buf2d_examples_LBB1_12:
        mov r13d, 1966130
buf2d_examples_LBB1_13:
        call discard
        mov edx, r12d
        shl edx, 16
        or edx, r15d
        push 13
        pop rdi
        push 31
        pop rsi
        mov rcx, r13
        xor r13d, r13d
        xor r8d, r8d
        call native_call
        test rax, rax
        js buf2d_examples_LBB1_89
        and qword[rsp], 0
        lea rdi, [canvas]
        xor r13d, r13d
        xor esi, esi
        xor edx, edx
        mov ecx, r15d
        mov r8d, r12d
        mov r9d, 13947080
        call create
        test eax, eax
        je buf2d_examples_LBB1_89
        test ebx, ebx
        je buf2d_examples_LBB1_16
        cmp ebx, 1
        jne buf2d_examples_LBB1_18
        lea rax, [buf2d_examples_L_str_1]
        jmp buf2d_examples_LBB1_27
buf2d_examples_LBB1_16:
        lea rax, [buf2d_examples_L_str]
        jmp buf2d_examples_LBB1_27
buf2d_examples_LBB1_18:
        cmp ebx, 2
        lea rcx, [buf2d_examples_L_str_2]
        lea rax, [buf2d_examples_L_str_3]
        cmove rax, rcx
        cmp r14d, 2
        jb buf2d_examples_LBB1_27
        cmp ebx, 4
        je buf2d_examples_LBB1_26
        cmp ebx, 5
        je buf2d_examples_LBB1_24
        cmp ebx, 6
        jne buf2d_examples_LBB1_22
        lea rax, [buf2d_examples_L_str_6]
        jmp buf2d_examples_LBB1_27
buf2d_examples_LBB1_24:
        lea rax, [buf2d_examples_L_str_5]
        jmp buf2d_examples_LBB1_27
buf2d_examples_LBB1_26:
        lea rax, [buf2d_examples_L_str_4]
        jmp buf2d_examples_LBB1_27
buf2d_examples_LBB1_22:
        cmp ebx, 7
        lea rcx, [buf2d_examples_L_str_7]
        lea rax, [buf2d_examples_L_str_8]
        cmove rax, rcx
buf2d_examples_LBB1_27:
        movaps xmm0, dqword[buf2d_examples_L__const_show_label]
        movaps dqword[rbp - 160], xmm0
        movaps xmm0, dqword[buf2d_examples_L__const_show_label+48]
        movaps dqword[rbp - 112], xmm0
        movaps xmm0, dqword[buf2d_examples_L__const_show_label+32]
        movaps dqword[rbp - 128], xmm0
        movaps xmm0, dqword[buf2d_examples_L__const_show_label+16]
        movaps dqword[rbp - 144], xmm0
        lea ecx, [rbx + 48]
        mov byte[rbp - 154], cl
        push 9
        pop rdx
        push 23
        pop rsi
buf2d_examples_LBB1_28:
        mov cl, byte[rax + rdx - 9]
        test cl, cl
        je buf2d_examples_LBB1_29
        mov byte[rbp + rdx - 160], cl
        inc rdx
        inc esi
        jmp buf2d_examples_LBB1_28
buf2d_examples_LBB1_29:
        lea ecx, [rdx + 14]
        mov eax, esi
        sub rax, rdx
        xor esi, esi
        lea rdi, [buf2d_examples_L_str_9]
buf2d_examples_LBB1_30:
        cmp rax, rsi
        je buf2d_examples_LBB1_32
        mov r8b, byte[rsi + rdi]
        lea r9, [rsi + rbp]
        add r9, -160
        mov byte[rdx + r9], r8b
        inc rsi
        jmp buf2d_examples_LBB1_30
buf2d_examples_LBB1_32:
        xor r13d, r13d
        push 13
        pop rdi
        push 35
        pop rsi
        lea rdx, [rbp - 160]
        xor r8d, r8d
        call native_call
        cmp ebx, 1
        jg buf2d_examples_LBB1_38
        and qword[rsp], 0
        lea rdi, [a]
        push 20
        pop rsi
        push 10
        pop rdx
        mov ecx, 160
        mov r8d, 128
        mov r9d, 128
        call create
        test eax, eax
        je buf2d_examples_LBB1_89
        lea r15, [a]
        push 110
        pop r12
        push 20
        pop r13
        push 125
        pop r14
        push 90
        pop r8
        mov rdi, r15
        mov esi, r12d
        mov edx, r13d
        mov ecx, r14d
        mov r9d, 16776960
        call buf2d_line
        push 60
        pop rsi
        push 120
        pop rdx
        mov rdi, r15
        mov ecx, r12d
        mov r8d, r13d
        mov r9d, 53248
        call buf2d_line
        mov rdi, r15
        mov esi, 655380
        mov edx, 7208970
        mov ecx, 3276890
        mov r8d, 255
        call buf2d_curve_bezier
        push 30
        pop rcx
        mov rdi, r15
        mov esi, r14d
        push 90
        pop rdx
        mov r8d, 16777215
        call buf2d_circle
        push 25
        pop rsi
        push 70
        pop rdx
        push 15
        pop rcx
        mov rdi, r15
        mov r8d, 16711680
        call buf2d_circle
        push 1
        pop r15
        test ebx, ebx
        je buf2d_examples_LBB1_35
        lea rbx, [a]
        mov rdi, rbx
        call buf2d_img_hdiv2
        mov rdi, rbx
        call buf2d_img_wdiv2
        mov rax, qword[a]
        mov qword[rsp], rax
        lea rdi, [b]
        push 10
        pop rdx
        push 80
        pop rcx
        push 64
        pop r8
        mov esi, edx
        mov r9d, 128
        call create
        test eax, eax
        mov r13d, 0
        je buf2d_examples_LBB1_89
        lea rbx, [a]
        mov rdi, rbx
        mov esi, 16777215
        call buf2d_clear
        lea r14, [b]
        push 15
        pop rsi
        push 10
        pop rdx
        mov rdi, rbx
        mov rcx, r14
        call buf2d_bit_blt
        push 110
        pop rsi
        push 65
        pop rdx
        mov rdi, rbx
        mov rcx, r14
        call buf2d_bit_blt
        mov rdi, r14
        xor esi, esi
        call buf2d_conv_24_to_8
buf2d_examples_LBB1_35:
        mov r13d, r15d
        jmp buf2d_examples_LBB1_89
buf2d_examples_LBB1_38:
        cmp ebx, 2
        jne buf2d_examples_LBB1_46
        lea rdi, [a]
        lea rcx, [photo]
        lea r8, [photo_end]
        push 5
        pop rdx
        push 1
        pop r9
        mov esi, edx
        call image
        test eax, eax
        je buf2d_examples_LBB1_40
        lea rdi, [b]
        lea rcx, [mask_png]
        lea r8, [mask_end]
        push 25
        pop rdx
        xor r13d, r13d
        mov esi, edx
        xor r9d, r9d
        call image
        test eax, eax
        je buf2d_examples_LBB1_89
        lea rdi, [c]
        lea rcx, [picture]
        lea r8, [picture_end]
        push 25
        pop rdx
        xor r13d, r13d
        mov esi, 235
        xor r9d, r9d
        call image
        test eax, eax
        je buf2d_examples_LBB1_89
        lea rdi, [b]
        push 1
        pop rbx
        mov esi, ebx
        call buf2d_conv_24_to_8
        test eax, eax
        je buf2d_examples_LBB1_89
        lea rdi, [c]
        lea rsi, [b]
        call buf2d_conv_24_to_32
        test eax, eax
        je buf2d_examples_LBB1_89
        lea r14, [a]
        lea r15, [c]
        push 10
        pop rsi
        mov rdi, r14
        mov edx, 170
        mov rcx, r15
        call buf2d_bit_blt
        mov rdi, r14
        mov esi, 210
        mov edx, 270
        mov rcx, r15
        call buf2d_bit_blt_transp
        lea rcx, [b]
        mov rdi, r14
        mov esi, 410
        mov edx, 170
        mov r8d, 16744576
        call buf2d_bit_blt_alpha
        mov r13d, ebx
        jmp buf2d_examples_LBB1_89
buf2d_examples_LBB1_46:
        cmp ebx, 5
        je buf2d_examples_LBB1_62
        cmp ebx, 4
        je buf2d_examples_LBB1_61
        cmp ebx, 3
        jne buf2d_examples_LBB1_64
        and qword[rsp], 0
        lea rdi, [a]
        push 5
        pop rdx
        mov esi, edx
        mov ecx, 640
        mov r8d, 480
        mov r9d, 16777215
        call create
        test eax, eax
        je buf2d_examples_LBB1_40
        and qword[rsp], 0
        lea rdi, [b]
        push 25
        pop rdx
        xor r13d, r13d
        mov esi, edx
        mov ecx, 128
        mov r8d, 144
        xor r9d, r9d
        call create
        test eax, eax
        je buf2d_examples_LBB1_89
        xor ebx, ebx
        lea r12, [fontbmp]
        lea r14, [b]
buf2d_examples_LBB1_52:
        cmp ebx, 144
        je buf2d_examples_LBB1_56
        mov r13d, ebx
        shl r13d, 4
        xor r15d, r15d
buf2d_examples_LBB1_54:
        cmp r15d, 128
        je buf2d_examples_LBB1_55
        mov eax, r15d
        shr eax, 3
        sub eax, r13d
        add eax, 2350
        cdqe
        movzx eax, byte[r12 + rax]
        mov ecx, r15d
        and cl, 7
        shl eax, cl
        xor ecx, ecx
        test al, al
        jns buf2d_examples_LBB1_60
        mov ecx, 16777215
buf2d_examples_LBB1_60:
        mov rdi, r14
        mov esi, r15d
        mov edx, ebx
        call buf2d_set_pixel
        inc r15d
        jmp buf2d_examples_LBB1_54
buf2d_examples_LBB1_55:
        inc ebx
        jmp buf2d_examples_LBB1_52
buf2d_examples_LBB1_61:
        and qword[rsp], 0
        lea rdi, [a]
        push 5
        pop rdx
        mov esi, edx
        mov ecx, 480
        mov r8d, 320
        mov r9d, 16777215
        call create
        mov r13d, eax
        jmp buf2d_examples_LBB1_89
buf2d_examples_LBB1_62:
        and qword[rsp], 0
        lea rdi, [a]
        push 20
        pop rsi
        push 10
        pop rdx
        mov ecx, 200
        mov r8d, 150
        mov r9d, 128
        call create
        test eax, eax
        je buf2d_examples_LBB1_40
        push 100
        pop rdi
        push 75
        pop rsi
        call smooth
        push 1
        pop r13
        jmp buf2d_examples_LBB1_89
buf2d_examples_LBB1_64:
        mov eax, ebx
        and eax, 2147483646
        cmp eax, 6
        jne buf2d_examples_LBB1_84
        xor r14d, r14d
        cmp ebx, 6
        setne r14b
        mov eax, 256
        mov r15d, 448
        cmove r15d, eax
        or r14d, 2
        shl r14d, 7
        and qword[rsp], 0
        lea rdi, [a]
        push 5
        pop rdx
        mov esi, edx
        mov ecx, r14d
        mov r8d, r15d
        mov r9d, 16777215
        call create
        test eax, eax
        je buf2d_examples_LBB1_40
        lea rdi, [rbp - 96]
        and qword[rdi], 0
        and dword[rdi + 8], 0
        mov dword[rdi + 12], r14d
        mov dword[rdi + 16], r15d
        and dword[rdi + 20], 0
        mov byte[rdi + 24], 32
        and dword[rdi + 25], 0
        and dword[rdi + 28], 0
        call buf2d_create
        xor r13d, r13d
        test eax, eax
        je buf2d_examples_LBB1_89
        push 10
        pop rdi
        push 48
        pop rsi
        mov edx, 26744
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor r12d, r12d
        test rax, rax
        setg cl
        jle buf2d_examples_LBB1_83
        mov r12b, cl
        xor esi, esi
        lea rcx, [vaz2106]
buf2d_examples_LBB1_69:
        cmp rsi, 26744
        je buf2d_examples_LBB1_70
        mov dl, byte[rcx + rsi]
        mov byte[rax + rsi], dl
        inc rsi
        jmp buf2d_examples_LBB1_69
buf2d_examples_LBB1_84:
        lea rdi, [a]
        lea rcx, [picture]
        lea r8, [picture_end]
        push 5
        pop rdx
        xor r13d, r13d
        mov esi, edx
        xor r9d, r9d
        call image
        test eax, eax
        je buf2d_examples_LBB1_89
        mov rax, qword[a]
        mov qword[rsp], rax
        lea rdi, [b]
        push 5
        pop rsi
        xor r13d, r13d
        mov edx, 200
        mov ecx, 200
        mov r8d, 186
        xor r9d, r9d
        call create
        test eax, eax
        je buf2d_examples_LBB1_89
        mov rax, qword[a]
        mov qword[rsp], rax
        lea rdi, [c]
        xor r13d, r13d
        mov esi, 210
        mov edx, 200
        mov ecx, 200
        mov r8d, 186
        xor r9d, r9d
        call create
        test eax, eax
        je buf2d_examples_LBB1_89
        lea rdi, [b]
        push 2
        pop rsi
        call buf2d_filter_dither
        test eax, eax
        je buf2d_examples_LBB1_89
        lea rdi, [c]
        push 3
        pop rsi
        call buf2d_filter_dither
        xor r13d, r13d
        test eax, eax
        setne r13b
        jmp buf2d_examples_LBB1_89
buf2d_examples_LBB1_56:
        lea rbx, [b]
        push 1
        pop r13
        mov rdi, rbx
        mov esi, r13d
        call buf2d_conv_24_to_8
        lea rdi, [a]
        push 70
        pop rsi
        push 10
        pop rdx
        mov rcx, rbx
        mov r8d, 2150432
        call buf2d_bit_blt_alpha
        mov rdi, rbx
        call buf2d_convert_text_matrix
        test eax, eax
        je buf2d_examples_LBB1_40
        lea rbx, [a]
        lea r15, [b]
        push 10
        pop rdx
        mov rdi, rbx
        mov esi, edx
        mov rcx, r15
        mov r8d, 16744576
        call buf2d_bit_blt_alpha
        lea rdx, [sample_text]
        push 70
        pop rcx
        mov rdi, rbx
        mov rsi, r15
        mov r8d, 170
        mov r9d, 4210943
        call buf2d_draw_text
        jmp buf2d_examples_LBB1_89
buf2d_examples_LBB1_40:
        xor r13d, r13d
buf2d_examples_LBB1_89:
        mov eax, r13d
        add rsp, 536
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_examples_LBB1_70:
        mov qword[rbp - 64], rax
        mov qword[rbp - 56], 26744
        cmp ebx, 6
        mov qword[rbp - 48], rax
        jne buf2d_examples_LBB1_75
        xor r14d, r14d
        mov r13d, 128
        xor ebx, ebx
        xor r15d, r15d
buf2d_examples_LBB1_72:
        cmp r15d, 3
        ja buf2d_examples_LBB1_82
        test r12d, r12d
        je buf2d_examples_LBB1_82
        mov ecx, r14d
        and ecx, r13d
        mov r8d, ebx
        and r8d, r13d
        lea rdi, [a]
        lea rsi, [rbp - 96]
        lea rdx, [rbp - 64]
        push 7
        pop r9
        call buf2d_vox_obj_draw_1g
        mov r12d, eax
        mov rdi, qword[rbp - 48]
        call vox_rotate
        inc r15d
        add ebx, 64
        add r14d, r13d
        jmp buf2d_examples_LBB1_72
buf2d_examples_LBB1_75:
        xor ebx, ebx
        lea rdx, [rbp - 552]
        mov ecx, 392
        xor eax, eax
        mov rdi, rdx
        rep stosb
        mov dword[rdx], 50595590
        lea rsi, [vox_show.depth]
        mov rdi, rdx
        call buf2d_vox_brush_create
        mov r12d, 0
        test eax, eax
        je buf2d_examples_LBB1_78
        and dword[rsp], 0
        mov dword[rsp + 8], 6
        lea rdi, [a]
        lea rsi, [rbp - 96]
        lea rdx, [rbp - 552]
        lea rcx, [rbp - 64]
        xor r12d, r12d
        xor r8d, r8d
        xor r9d, r9d
        call buf2d_vox_obj_draw_3g
        test eax, eax
        je buf2d_examples_LBB1_78
        mov dword[rsp + 8], 3
        mov dword[rsp], 6
        lea rdi, [a]
        lea rsi, [rbp - 96]
        lea rdx, [rbp - 552]
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call buf2d_vox_obj_draw_3g_shadows
        xor r12d, r12d
        test eax, eax
        setne r12b
buf2d_examples_LBB1_78:
        lea r14, [rbp - 552]
        lea r13, [rbp - 64]
        xor r15d, r15d
buf2d_examples_LBB1_79:
        cmp r15d, 2
        ja buf2d_examples_LBB1_81
        test r12d, r12d
        je buf2d_examples_LBB1_81
        mov rdi, qword[rbp - 48]
        call vox_rotate
        and dword[rsp], 0
        mov dword[rsp + 8], 5
        lea rdi, [a]
        lea rsi, [rbp - 96]
        mov rdx, r14
        mov rcx, r13
        mov r8d, ebx
        xor r9d, r9d
        call buf2d_vox_obj_draw_3g
        mov r12d, eax
        inc r15d
        add ebx, 100
        jmp buf2d_examples_LBB1_79
buf2d_examples_LBB1_81:
        lea rdi, [rbp - 552]
        call buf2d_vox_brush_delete
buf2d_examples_LBB1_82:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, qword[rbp - 48]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13d, r12d
buf2d_examples_LBB1_83:
        lea rdi, [rbp - 96]
        call buf2d_delete
        jmp buf2d_examples_LBB1_89
smooth:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14d, edi
        mov esi, dword[a+20]
        lea r15, [a]
        mov rdi, r15
        call buf2d_clear
        push 45
        pop rdx
        push 100
        pop rcx
        push 50
        pop rsi
        mov rdi, r15
        mov r8d, esi
        mov r9d, 16777215
        call buf2d_filled_rect_by_size
        push 10
        pop rdx
        mov rdi, r15
        mov esi, edx
        mov ecx, r14d
        mov r8d, ebx
        mov r9d, 16711680
        call buf2d_line
        mov rdi, r15
        mov esi, 190
        mov edx, 140
        mov ecx, r14d
        mov r8d, ebx
        mov r9d, 16711680
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp buf2d_line_sm
discard:
        push rbp
        mov rbp, rsp
        lea rdi, [a]
        call buf2d_delete
        lea rdi, [b]
        call buf2d_delete
        lea rdi, [c]
        call buf2d_delete
        lea rdi, [canvas]
        pop rbp
        jmp buf2d_delete
create:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov rsi, qword[rbp + 16]
        and qword[rdi], 0
        mov word[rdi + 8], ax
        mov word[rdi + 10], dx
        mov dword[rdi + 12], ecx
        mov dword[rdi + 16], r8d
        mov dword[rdi + 20], r9d
        mov byte[rdi + 24], 24
        and dword[rdi + 25], 0
        and dword[rdi + 28], 0
        test rsi, rsi
        je buf2d_examples_LBB4_2
        pop rbp
        jmp buf2d_create_f_img
buf2d_examples_LBB4_2:
        pop rbp
        jmp buf2d_create
image:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15d, edx
        mov r12d, esi
        mov rbx, rdi
        mov qword[rbp - 64], rcx
        and qword[rbp - 56], 0
        mov dword[rbp - 48], 1
        sub r8d, ecx
        mov dword[rbp - 44], r8d
        lea rdi, [rbp - 64]
        test r9d, r9d
        je buf2d_examples_LBB5_2
        call jpg_decode
        jmp buf2d_examples_LBB5_3
buf2d_examples_LBB5_2:
        call png_decode
buf2d_examples_LBB5_3:
        cmp dword[rbp - 48], 0
        sete al
        mov r13, qword[rbp - 56]
        test r13, r13
        setne cl
        and cl, al
        xor r14d, r14d
        cmp cl, 1
        jne buf2d_examples_LBB5_8
        mov edx, r15d
        mov eax, dword[r13 + 12]
        mov r15d, dword[r13 + 28]
        add r15, r13
        xor r14d, r14d
        cmp eax, 8
        je buf2d_examples_LBB5_9
        cmp eax, 24
        jne buf2d_examples_LBB5_7
        mov ecx, dword[r13 + 4]
        mov r8d, dword[r13 + 8]
        mov qword[rsp], r15
        mov rdi, rbx
        mov esi, r12d
        xor r9d, r9d
        call create
        mov r14d, eax
        jmp buf2d_examples_LBB5_7
buf2d_examples_LBB5_9:
        cmp dword[r13 + 24], 1024
        jne buf2d_examples_LBB5_7
        mov ecx, dword[r13 + 4]
        mov r8d, dword[r13 + 8]
        and qword[rsp], 0
        xor r14d, r14d
        mov rdi, rbx
        mov esi, r12d
        xor r9d, r9d
        call create
        test eax, eax
        je buf2d_examples_LBB5_7
        xor eax, eax
        push 1
        pop r14
        xor ecx, ecx
buf2d_examples_LBB5_12:
        mov edx, dword[r13 + 8]
        imul edx, dword[r13 + 4]
        cmp rcx, rdx
        jae buf2d_examples_LBB5_7
        xor edx, edx
buf2d_examples_LBB5_14:
        cmp rdx, 3
        je buf2d_examples_LBB5_15
        mov rsi, qword[rbp - 56]
        movzx edi, byte[r15 + rcx]
        lea rdi, [4*rdi + 44]
        or rdi, rdx
        mov sil, byte[rsi + rdi]
        mov rdi, qword[rbx]
        lea r8d, [rax + rdx]
        mov byte[rdi + r8], sil
        inc rdx
        jmp buf2d_examples_LBB5_14
buf2d_examples_LBB5_15:
        inc rcx
        add rax, 3
        jmp buf2d_examples_LBB5_12
buf2d_examples_LBB5_7:
        mov rdx, qword[rbp - 56]
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
buf2d_examples_LBB5_8:
        mov eax, r14d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
vox_rotate:
        push rbp
        mov rbp, rsp
        push 4
        pop rax
        pxor xmm0, xmm0
buf2d_examples_LBB6_1:
        cmp rax, 12
        jae buf2d_examples_LBB6_2
        movd xmm1, dword[rdi + rax]
        punpcklbw xmm1, xmm0
        pshuflw xmm1, xmm1, 114
        packuswb xmm1, xmm1
        movd dword[rdi + rax], xmm1
        add rax, 4
        jmp buf2d_examples_LBB6_1
buf2d_examples_LBB6_2:
        pop rbp
        ret
buf2d_examples_L_str:
        db 84,101,115,116,32,98,117,102,50,100,32,108,105,98,114,97,114,121,0
buf2d_examples_L_str_1:
        db 83,99,97,108,105,110,103,0
buf2d_examples_L_str_2:
        db 68,114,97,119,32,105,109,97,103,101,115,0
buf2d_examples_L_str_3:
        db 68,114,97,119,32,116,101,120,116,0
buf2d_examples_L_str_4:
        db 80,114,101,115,115,32,108,101,102,116,32,109,111,117,115,101,32,98,117,116,116,111,110,0
buf2d_examples_L_str_5:
        db 83,109,111,111,116,104,32,108,105,110,101,115,0
buf2d_examples_L_str_6:
        db 86,111,120,101,108,32,49,71,0
buf2d_examples_L_str_7:
        db 86,111,120,101,108,32,51,71,0
buf2d_examples_L_str_8:
        db 70,105,108,116,101,114,115,0
        align 16
buf2d_examples_L__const_show_label:
        db 66,85,70,50,68,32,48,32,32,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
buf2d_examples_L_str_9:
        db 32,32,91,83,112,97,99,101,93,32,78,101,120,116,0
        align 16
vox_show.depth:
        dd 0
        dd 0
        dd 1
        dd 1
        dd 0
        dd 0
        dd 0
        dd 2
        dd 2
        dd 2
        dd 2
        dd 0
        dd 2
        dd 2
        dd 2
        dd 2
        dd 2
        dd 2
        dd 2
        dd 3
        dd 2
        dd 2
        dd 3
        dd 2
        dd 2
        dd 3
        dd 3
        dd 3
        dd 3
        dd 2
        dd 0
        dd 3
        dd 3
        dd 3
        dd 3
        dd 0
        dd 0
        dd 0
        dd 3
        dd 3
        dd 0
        dd 0
virtual at example_bss
        align 8
canvas:
        rb 32
        align 8
a:
        rb 32
        align 8
b:
        rb 32
        align 8
c:
        rb 32
assert $-example_bss<=4096
end virtual
