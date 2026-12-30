; Generated native x86-64 assembly.
_Z10StatusTextv:
        push rbp
        mov rbp, rsp
        mov eax, dword[status]
        cmp eax, 1
        je cmm_LBB0_12
        cmp eax, 2
        je cmm_LBB0_13
        cmp eax, 3
        je cmm_LBB0_14
        cmp eax, 4
        je cmm_LBB0_15
        cmp eax, 5
        je cmm_LBB0_16
        cmp eax, 6
        je cmm_LBB0_17
        cmp eax, 7
        je cmm_LBB0_7
        cmp eax, 9
        je cmm_LBB0_11
        cmp eax, 8
        jne cmm_LBB0_18
        lea rcx, [cmm_L_str]
        lea rax, [cmm_L_str_1]
        jmp cmm_LBB0_19
cmm_LBB0_15:
        lea rcx, [cmm_L_str_10]
        lea rax, [cmm_L_str_11]
        jmp cmm_LBB0_19
cmm_LBB0_11:
        lea rcx, [cmm_L_str_2]
        lea rax, [cmm_L_str_3]
        jmp cmm_LBB0_19
cmm_LBB0_16:
        lea rcx, [cmm_L_str_12]
        lea rax, [cmm_L_str_13]
        jmp cmm_LBB0_19
cmm_LBB0_12:
        lea rcx, [cmm_L_str_4]
        lea rax, [cmm_L_str_5]
        jmp cmm_LBB0_19
cmm_LBB0_7:
        lea rax, [save_file_name]
        jmp cmm_LBB0_20
cmm_LBB0_17:
        lea rcx, [cmm_L_str_14]
        lea rax, [cmm_L_str_15]
        jmp cmm_LBB0_19
cmm_LBB0_14:
        lea rcx, [cmm_L_str_8]
        lea rax, [cmm_L_str_9]
        jmp cmm_LBB0_19
cmm_LBB0_13:
        lea rcx, [cmm_L_str_6]
        lea rax, [cmm_L_str_7]
        jmp cmm_LBB0_19
cmm_LBB0_18:
        lea rcx, [cmm_L_str_16]
        lea rax, [cmm_L_str_17]
cmm_LBB0_19:
        cmp byte[ru], 0
        cmovne rax, rcx
cmm_LBB0_20:
        pop rbp
        ret
_Z12ActionButtoniiijPKc:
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
        mov r8d, edx
        mov edx, esi
        push 18
        pop rsi
        push 28
        pop rcx
        mov qword[rbp - 56], rdi
        mov dword[rbp - 44], edx
        mov r9d, r12d
        call _ZL12DefineButtoniiiijj
        xor r14d, r14d
        lea r13, [rbp - 48]
        mov r15d, -12288
        mov qword[rbp - 64], rbx
cmm_LBB1_1:
        cmp byte[rbx], 0
        je cmm_LBB1_2
        mov rdi, rbx
        mov rsi, r13
        call _ZL9utf8_cellPKcjPj
        mov eax, eax
        add rbx, rax
        mov eax, dword[rbp - 48]
        add eax, r15d
        cmp eax, 28672
        adc r14d, 1
        jmp cmm_LBB1_1
cmm_LBB1_2:
        mov si, 255
        xor r8d, r8d
        xor ecx, ecx
cmm_LBB1_3:
        cmp ecx, 24
        jae cmm_LBB1_6
        mov eax, r12d
        shr eax, cl
        movzx eax, al
        imul eax, eax, 230
        xor edx, edx
        div si
        movzx eax, ax
        shl eax, cl
        or r8d, eax
        add ecx, 8
        jmp cmm_LBB1_3
cmm_LBB1_6:
        shl r14d, 3
        mov eax, dword[rbp - 44]
        sub eax, r14d
        push 2
        pop rcx
        cdq
        idiv ecx
        mov rcx, qword[rbp - 56]
        lea ebx, [rcx + rax]
        inc ebx
        lea edi, [rcx + rax + 2]
        push 27
        pop rsi
        mov edx, 144
        mov ecx, r8d
        mov r14, qword[rbp - 64]
        mov r8, r14
        call _ZL13WriteTextUTF8iiijPKc
        push 26
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov ecx, 16777215
        mov r8, r14
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL13WriteTextUTF8iiijPKc
_ZL12DefineButtoniiiijj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        test r8d, r8d
        js cmm_LBB2_1
        mov r13d, edx
        test edx, edx
        jle cmm_LBB2_19
        mov r14d, ecx
        mov r12d, esi
        mov r15d, edi
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB2_8:
        cmp rax, rcx
        je cmm_LBB2_11
        cmp dword[rdx], ebx
        je cmm_LBB2_12
        inc rcx
        add rdx, 20
        jmp cmm_LBB2_8
cmm_LBB2_1:
        mov eax, dword[_ZL9cmm_count]
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB2_2:
        cmp rax, rcx
        je cmm_LBB2_18
        mov edi, dword[rcx + rdx + 16]
        xor edi, ebx
        test edi, 16777215
        je cmm_LBB2_5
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
cmm_LBB2_5:
        add rcx, 20
        jmp cmm_LBB2_2
cmm_LBB2_18:
        mov dword[_ZL9cmm_count], esi
        jmp cmm_LBB2_19
cmm_LBB2_11:
        mov ecx, eax
cmm_LBB2_12:
        cmp ecx, 512
        je cmm_LBB2_19
        cmp ecx, eax
        jne cmm_LBB2_15
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB2_15:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov dword[rax + rcx], r15d
        mov dword[rax + rcx + 4], r12d
        mov dword[rax + rcx + 8], r13d
        mov dword[rax + rcx + 12], r14d
        mov dword[rax + rcx + 16], ebx
        cmp ebx, 1073741823
        ja cmm_LBB2_19
        mov edi, r15d
        mov esi, r12d
        mov edx, r13d
        mov ecx, r14d
        mov r8d, r9d
        call _ZL7DrawBariiiij
        cmp ebx, 536870911
        ja cmm_LBB2_19
        lea eax, [r13 - 1]
        mov dword[rbp - 48], eax
        lea eax, [r14 - 1]
        mov dword[rbp - 44], eax
        push 1
        pop rcx
        mov edi, r15d
        mov esi, r12d
        mov edx, r13d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea ebx, [r12 + 1]
        lea ecx, [r14 - 2]
        mov edi, r15d
        mov esi, ebx
        push 1
        pop rdx
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea edi, [r15 + r13]
        dec edi
        mov esi, ebx
        push 1
        pop rbx
        mov edx, ebx
        mov ecx, dword[rbp - 44]
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        lea esi, [r14 + r12]
        dec esi
        mov edi, r15d
        mov edx, dword[rbp - 48]
        mov ecx, ebx
        mov r8d, 8421504
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
cmm_LBB2_19:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL9utf8_cellPKcjPj:
        push rbp
        mov rbp, rsp
        mov dword[rsi], 63
        movzx r8d, byte[rdi]
        test r8d, r8d
        je cmm_LBB3_1
        test r8b, r8b
        js cmm_LBB3_4
        push 1
        pop rcx
        mov edx, r8d
cmm_LBB3_14:
        mov dword[rsi], edx
        mov eax, ecx
        jmp cmm_LBB3_15
cmm_LBB3_1:
        xor eax, eax
        jmp cmm_LBB3_15
cmm_LBB3_4:
        lea ecx, [r8 + 11]
        push 1
        pop rax
        cmp cl, -51
        jb cmm_LBB3_15
        cmp r8b, -16
        push 4
        pop rdx
        sbb edx, 0
        cmp r8b, -32
        push 2
        pop rcx
        cmovae ecx, edx
        push 127
        pop rdx
        shr edx, cl
        and edx, r8d
        push 1
        pop r9
cmm_LBB3_6:
        cmp r9, rcx
        jae cmm_LBB3_9
        movzx r10d, byte[rdi + r9]
        mov r11d, r10d
        and r11d, -64
        cmp r11d, 128
        jne cmm_LBB3_15
        shl edx, 6
        and r10d, 63
        or edx, r10d
        inc r9
        jmp cmm_LBB3_6
cmm_LBB3_9:
        and r8b, -16
        cmp r8b, -32
        jne cmm_LBB3_11
        cmp edx, 2048
        jb cmm_LBB3_15
cmm_LBB3_11:
        cmp ecx, 4
        jne cmm_LBB3_13
        cmp edx, 65536
        jb cmm_LBB3_15
cmm_LBB3_13:
        mov edi, edx
        and edi, -2048
        cmp edi, 55296
        sete dil
        cmp edx, 1114112
        setae r8b
        or r8b, dil
        je cmm_LBB3_14
cmm_LBB3_15:
        pop rbp
        ret
_ZL13WriteTextUTF8iiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 64], ecx
        mov dword[rbp - 52], edx
        mov dword[rbp - 60], esi
        test r8, r8
        je cmm_LBB4_42
        mov r14d, edi
        mov r9d, dword[rbp - 52]
        mov eax, r9d
        and eax, 16
        and r9d, 15
        inc r9d
        mov ecx, eax
        shr ecx, 3
        add ecx, 6
        mov dword[rbp - 68], ecx
        xor ecx, ecx
        test eax, eax
        mov rdi, r8
        sete cl
        push 9
        pop rax
        push 16
        pop rdx
        cmove edx, eax
        mov dword[rbp - 84], edx
        inc ecx
        mov dword[rbp - 88], ecx
        mov dword[rbp - 48], r9d
cmm_LBB4_2:
        cmp byte[rdi], 0
        je cmm_LBB4_42
        mov ebx, dword[frame_w]
        cmp r14d, ebx
        jge cmm_LBB4_42
        mov qword[rbp - 104], rdi
        lea rsi, [rbp - 96]
        call _ZL9utf8_cellPKcjPj
        mov r9d, dword[rbp - 48]
        mov dword[rbp - 76], eax
        mov r15d, dword[rbp - 96]
        lea r8d, [r15 - 12288]
        cmp r8d, 28672
        setb cl
        mov r10d, dword[rbp - 68]
        shl r10d, cl
        mov eax, r10d
        imul eax, r9d
        add eax, r14d
        cmp eax, ebx
        jg cmm_LBB4_42
        cmp r8d, 28671
        mov dword[rbp - 56], r8d
        mov dword[rbp - 72], eax
        ja cmm_LBB4_18
        cmp byte[_ZZL14cmm_wide_glyphjE5tried], 1
        jne cmm_LBB4_10
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        jmp cmm_LBB4_8
cmm_LBB4_18:
        cmp r15d, 128
        jb cmm_LBB4_16
        mov edi, r15d
        mov ebx, r10d
        call compact_unicode_glyph
        mov r10d, ebx
        mov r8d, dword[rbp - 56]
        mov r9d, dword[rbp - 48]
        mov r11, rax
        jmp cmm_LBB4_20
cmm_LBB4_10:
        mov byte[_ZZL14cmm_wide_glyphjE5tried], 1
        mov edi, 917504
        mov ebx, r10d
        call _ZL16cmm_try_allocatem
        mov qword[_ZZL14cmm_wide_glyphjE5tiles], rax
        test rax, rax
        je cmm_LBB4_16
        mov edx, 917504
        lea rdi, [cmm_L_str_39]
        mov rsi, rax
        call load_bounded
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        cmp rax, 917504
        jne cmm_LBB4_13
        mov r9d, dword[rbp - 48]
        mov r8d, dword[rbp - 56]
        mov r10d, ebx
cmm_LBB4_8:
        test rcx, rcx
        je cmm_LBB4_16
        mov rax, r15
        shl rax, 5
        lea r11, [rcx + rax]
        add r11, -393216
cmm_LBB4_20:
        test r11, r11
        je cmm_LBB4_16
        xor ebx, ebx
        mov dword[rbp - 80], r14d
        mov qword[rbp - 112], r11
cmm_LBB4_22:
        cmp ebx, dword[rbp - 84]
        je cmm_LBB4_17
        test byte[rbp - 52], 16
        jne cmm_LBB4_43
        cmp r8d, 28672
        jae cmm_LBB4_26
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
        jmp cmm_LBB4_27
cmm_LBB4_43:
        lea eax, [rbx + 1]
        mov ecx, ebx
        jmp cmm_LBB4_27
cmm_LBB4_26:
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
cmm_LBB4_27:
        mov ecx, ecx
        cdqe
        xor r13d, r13d
cmm_LBB4_28:
        cmp rcx, rax
        jae cmm_LBB4_29
        cmp r8d, 28671
        ja cmm_LBB4_34
        movzx edx, word[r11 + 2*rcx]
        rol dx, 8
        movzx edx, dx
        jmp cmm_LBB4_35
cmm_LBB4_34:
        movzx edx, byte[r11 + rcx]
cmm_LBB4_35:
        or r13d, edx
        inc rcx
        jmp cmm_LBB4_28
cmm_LBB4_29:
        mov qword[rbp - 120], rbx
        mov eax, ebx
        imul eax, r9d
        add eax, dword[rbp - 60]
        mov dword[rbp - 92], eax
        xor ebx, ebx
        push 16
        pop rax
        mov r12d, eax
cmm_LBB4_30:
        cmp r10d, ebx
        je cmm_LBB4_31
        cmp r8d, 28671
        ja cmm_LBB4_38
        lea eax, [r12 - 16]
        xor edx, edx
        div r10d
        mov esi, 65535
        mov ecx, eax
        shr esi, cl
        mov eax, r12d
        xor edx, edx
        div r10d
        mov edx, 65535
        mov ecx, eax
        shr edx, cl
        xor edx, esi
        jmp cmm_LBB4_39
cmm_LBB4_38:
        mov edx, dword[rbp - 88]
        mov ecx, ebx
        shl edx, cl
cmm_LBB4_39:
        test edx, r13d
        je cmm_LBB4_41
        mov edi, r14d
        mov esi, dword[rbp - 92]
        mov edx, r9d
        mov ecx, r9d
        mov r8d, dword[rbp - 64]
        mov r15d, r10d
        call _ZL7DrawBariiiij
        mov r10d, r15d
        mov r8d, dword[rbp - 56]
        mov r9d, dword[rbp - 48]
cmm_LBB4_41:
        inc ebx
        add r12d, 16
        add r14d, r9d
        jmp cmm_LBB4_30
cmm_LBB4_31:
        mov rbx, qword[rbp - 120]
        inc ebx
        mov r14d, dword[rbp - 80]
        mov r11, qword[rbp - 112]
        jmp cmm_LBB4_22
cmm_LBB4_13:
        test rcx, rcx
        je cmm_LBB4_15
        mov eax, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdx, qword[rsi + 8*rax]
        mov qword[rcx], rdx
        mov qword[rsi + 8*rax], rcx
cmm_LBB4_15:
        and qword[_ZZL14cmm_wide_glyphjE5tiles], 0
cmm_LBB4_16:
        cmp r15d, 128
        push 63
        pop rax
        cmovae r15d, eax
        mov byte[rbp - 42], r15b
        mov byte[rbp - 41], 0
        mov edi, r14d
        mov esi, dword[rbp - 60]
        mov edx, dword[rbp - 52]
        mov ecx, dword[rbp - 64]
        lea r8, [rbp - 42]
        call _ZL9WriteTextiiijPKc
cmm_LBB4_17:
        mov eax, dword[rbp - 76]
        mov rdi, qword[rbp - 104]
        add rdi, rax
        mov r14d, dword[rbp - 72]
        jmp cmm_LBB4_2
cmm_LBB4_42:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z10DrawWindowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4152
        lea rdx, [_ZL2sc]
        push 13
        pop r14
        push 120
        pop rsi
        push 40
        pop rcx
        mov rdi, r14
        xor r8d, r8d
        call cmm_call
        push 9
        pop r15
        mov rdi, r14
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rbx, rax
        mov rdi, r14
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        shr eax, 16
        mov cx, 3
        xor edx, edx
        div cx
        mov ecx, dword[frame_w]
        test ecx, ecx
        je cmm_LBB5_1
        mov r12d, dword[_ZL8cmm_left]
        mov r13d, dword[_ZL7cmm_top]
        cmp ecx, 345
        sete al
        cmp byte[show_settings], al
        je cmm_LBB5_5
        call cmm_menu_geometry
        test rax, rax
        je cmm_LBB5_5
        mov rbx, rax
        movzx r12d, bx
        shr ebx, 16
        call cmm_workarea
        shr rax, 32
        sub ebx, eax
        mov r13d, ebx
        jmp cmm_LBB5_5
cmm_LBB5_1:
        movzx r12d, bx
        add r12d, -400
        movzx r13d, ax
cmm_LBB5_5:
        cmp byte[show_settings], 0
        mov eax, 345
        mov ebx, 280
        cmovne ebx, eax
        mov eax, 196
        push 86
        pop r14
        cmovne r14d, eax
        mov eax, r14d
        imul eax, ebx
        cmp eax, dword[cmm_frame_pixels]
        ja cmm_LBB5_28
        mov r15d, dword[_ZL2sc+20]
        cmp dword[frame_w], ebx
        jne cmm_LBB5_10
        cmp dword[frame_h], r14d
        jne cmm_LBB5_10
        cmp dword[_ZL8cmm_left], r12d
        jne cmm_LBB5_10
        cmp dword[_ZL7cmm_top], r13d
        je cmm_LBB5_12
cmm_LBB5_10:
        mov edx, r14d
        shl edx, 16
        or rdx, rbx
        movzx eax, r12w
        mov ecx, r13d
        shl ecx, 16
        or ecx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB5_28
        mov dword[_ZL8cmm_left], r12d
        mov dword[_ZL7cmm_top], r13d
        mov dword[frame_w], ebx
        mov dword[frame_h], r14d
cmm_LBB5_12:
        lea rdx, [cmm_L_str_18]
        push 13
        pop rdi
        push 35
        pop rsi
        push 8
        pop rcx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, ebx
        mov ecx, r14d
        mov r8d, r15d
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
        mov eax, dword[_ZL8cmm_left]
        mov dword[Form+4], eax
        mov eax, dword[_ZL7cmm_top]
        mov dword[Form+8], eax
        mov eax, dword[frame_w]
        mov dword[Form+12], eax
        mov eax, dword[frame_h]
        mov dword[Form+16], eax
        mov al, byte[ru]
        cmp byte[recording], 0
        je cmm_LBB5_13
        lea rcx, [cmm_L_str_23]
        lea r8, [cmm_L_str_24]
        test al, al
        cmovne r8, rcx
        push 18
        pop rdi
        push 11
        pop rdx
        mov esi, 180
        mov ecx, 13065300
        jmp cmm_LBB5_15
cmm_LBB5_13:
        lea rcx, [cmm_L_str_19]
        lea r8, [cmm_L_str_20]
        test al, al
        cmovne r8, rcx
        push 18
        pop rdi
        push 101
        pop rsi
        push 10
        pop rdx
        mov ecx, 37048
        call _Z12ActionButtoniiijPKc
        lea rax, [cmm_L_str_21]
        lea r8, [cmm_L_str_22]
        cmp byte[ru], 0
        cmovne r8, rax
        push 123
        pop rdi
        push 75
        pop rsi
        push 11
        pop rdx
        mov ecx, 37048
cmm_LBB5_15:
        call _Z12ActionButtoniiijPKc
        mov r9d, dword[_ZL2sc+24]
        push 18
        pop rsi
        push 35
        pop rdx
        push 28
        pop rcx
        push 12
        pop r8
        mov edi, 218
        call _ZL12DefineButtoniiiijj
        push 27
        pop rbx
        push 15
        pop r14
        push 2
        pop r15
cmm_LBB5_16:
        cmp ebx, 42
        je cmm_LBB5_17
        mov r8d, dword[_ZL2sc+28]
        mov edi, 228
        mov esi, ebx
        mov edx, r14d
        mov ecx, r15d
        call _ZL7DrawBariiiij
        add ebx, 5
        jmp cmm_LBB5_16
cmm_LBB5_17:
        mov ebx, dword[frame_w]
        cmp ebx, 37
        jl cmm_LBB5_25
        mov r14d, dword[_ZL2sc+12]
        call _Z10StatusTextv
        mov ecx, dword[_ZL2sc+32]
        mov rdx, 5066777214058497
        mov qword[rbp - 96], rdx
        mov word[rbp - 88], 8
        add ebx, -36
        mov word[rbp - 86], bx
        mov rdx, 4294967297
        mov qword[rbp - 84], rdx
        mov dword[rbp - 76], ecx
        mov dword[rbp - 72], r14d
        mov qword[rbp - 64], rax
        lea rax, [rbp - 4192]
        mov qword[rbp - 56], rax
        mov rax, 17592186044416
        mov qword[rbp - 48], rax
        call _ZL12cmm_load_boxi
        mov rax, qword[_ZZL16PathShow_preparemE7prepare]
        test rax, rax
        jne cmm_LBB5_21
        mov rdx, qword[_ZL7cmm_box]
        lea rcx, [cmm_L_str_40]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB5_28
        mov qword[_ZZL16PathShow_preparemE7prepare], rax
cmm_LBB5_21:
        lea rdi, [rbp - 96]
        call rax
        call _ZL10cmm_canvasv
        mov rax, qword[_ZZL13PathShow_drawmE4draw]
        test rax, rax
        jne cmm_LBB5_24
        mov rdx, qword[_ZL7cmm_box]
        lea rcx, [cmm_L_str_49]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB5_28
        mov qword[_ZZL13PathShow_drawmE4draw], rax
cmm_LBB5_24:
        lea rdi, [rbp - 96]
        cmp dword[rdi], 1
        lea rcx, [_ZZL13PathShow_drawmE7unicode]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        cmove rsi, rcx
        call rax
cmm_LBB5_25:
        cmp byte[show_settings], 0
        je cmm_LBB5_27
        mov ecx, dword[_ZL2sc+32]
        lea rax, [cmm_L_str_25]
        lea r8, [cmm_L_str_26]
        cmp byte[ru], 0
        cmovne r8, rax
        push 18
        pop rbx
        push 80
        pop rsi
        mov edi, ebx
        mov edx, 144
        call _ZL13WriteTextUTF8iiijPKc
        mov ecx, dword[_ZL2sc+32]
        lea rax, [cmm_L_str_27]
        lea r8, [cmm_L_str_28]
        cmp byte[ru], 0
        cmovne r8, rax
        push 106
        pop r14
        mov edi, ebx
        mov esi, r14d
        mov edx, 144
        call _ZL13WriteTextUTF8iiijPKc
        mov r9d, dword[_ZL2sc+24]
        mov eax, dword[_ZL2sc+28]
        lea r10, [cmm_L_str_29]
        push 100
        pop r15
        push 28
        pop r12
        push 24
        pop r13
        push 14
        pop r8
        mov edi, 192
        mov esi, r15d
        mov edx, r12d
        mov ecx, r13d
        push r10
        push rax
        call _ZL14DrawCaptButtoniiiijjjPKc
        pop rax
        pop rcx
        mov ebx, dword[_ZL2sc+32]
        mov edi, dword[delay]
        call _ZL4itoai
        mov edi, 232
        mov esi, r14d
        mov edx, 144
        mov ecx, ebx
        mov r8, rax
        call _ZL9WriteTextiiijPKc
        mov r9d, dword[_ZL2sc+24]
        mov eax, dword[_ZL2sc+28]
        lea r10, [cmm_L_str_30]
        push 15
        pop r8
        mov edi, 258
        mov esi, r15d
        mov edx, r12d
        mov ecx, r13d
        push r10
        push rax
        call _ZL14DrawCaptButtoniiiijjjPKc
        pop rax
        pop rcx
        mov ecx, dword[_ZL2sc+32]
        lea rax, [cmm_L_str_31]
        lea r8, [cmm_L_str_32]
        cmp byte[ru], 0
        cmovne r8, rax
        push 18
        pop rdi
        mov esi, 136
        mov edx, 144
        call _ZL13WriteTextUTF8iiijPKc
        call _ZL11edit_canvasm
        lea rdi, [edit_save]
        mov rsi, rax
        call qword[_ZL7cmm_box+8]
        mov r9d, dword[_ZL2sc+24]
        mov eax, dword[_ZL2sc+28]
        lea r10, [cmm_L_str_33]
        push 38
        pop rdx
        push 22
        pop rcx
        push 13
        pop r8
        mov edi, 286
        mov esi, 156
        push r10
        push rax
        call _ZL14DrawCaptButtoniiiijjjPKc
        pop rax
        pop rcx
cmm_LBB5_27:
        add rsp, 4152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB5_28:
        call _ZL11ExitProcessv
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB6_4
        push rbp
        mov rbp, rsp
        push rbx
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
        mov edi, dword[frame_w]
        movsxd r9, dword[frame_h]
        cmp rcx, r9
        cmovge rcx, r9
        movsxd r9, edi
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, esi
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB6_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB6_6
        jmp cmm_LBB6_3
cmm_LBB6_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB6_6:
        cmp r11, rdx
        jl cmm_LBB6_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB6_2
cmm_LBB6_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB6_4:
        ret
_ZL14DrawCaptButtoniiiijjjPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, r9d
        mov r15d, ecx
        mov r14d, edx
        mov r13d, edi
        mov r12, qword[rbp + 24]
        mov eax, dword[rbp + 16]
        mov dword[rbp - 44], eax
        mov qword[rbp - 56], rsi
        call _ZL12DefineButtoniiiijj
        mov qword[rbp - 64], r12
        mov rdi, r12
        call _ZL10cmm_lengthPKc
        mov esi, eax
        mov di, 255
        xor r8d, r8d
        xor ecx, ecx
cmm_LBB7_1:
        cmp ecx, 24
        jae cmm_LBB7_3
        mov eax, ebx
        shr eax, cl
        movzx eax, al
        imul eax, eax, 230
        xor edx, edx
        div di
        movzx eax, ax
        shl eax, cl
        or r8d, eax
        add ecx, 8
        jmp cmm_LBB7_1
cmm_LBB7_3:
        shr r15d, 1
        mov r9, qword[rbp - 56]
        lea ebx, [r9 + r15]
        add ebx, -6
        shl esi, 3
        sub r14d, esi
        push 2
        pop rcx
        mov eax, r14d
        cdq
        idiv ecx
        lea r14d, [rax + r13]
        inc r14d
        lea edi, [r13 + rax + 2]
        lea esi, [r9 + r15 - 5]
        mov edx, 144
        mov ecx, r8d
        mov r15, qword[rbp - 64]
        mov r8, r15
        call _ZL9WriteTextiiijPKc
        mov edi, r14d
        mov esi, ebx
        mov edx, 144
        mov ecx, dword[rbp - 44]
        mov r8, r15
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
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
        jne cmm_LBB8_43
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
cmm_LBB8_2:
        movzx esi, byte[rcx]
        test esi, esi
        je cmm_LBB8_43
        cmp dword[rbp - 44], eax
        jge cmm_LBB8_43
        mov rdx, rsi
        imul edx, dword[rbp - 64]
        add rdx, qword[rbp - 168]
        mov qword[rbp - 96], rdx
        xor eax, eax
        mov qword[rbp - 112], rcx
cmm_LBB8_5:
        cmp rax, qword[rbp - 64]
        je cmm_LBB8_44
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
cmm_LBB8_7:
        cmp ebx, dword[rbp - 128]
        je cmm_LBB8_8
        push 1
        pop rax
        mov ecx, ebx
        shl eax, cl
        mov ecx, eax
        mov eax, dword[rbp - 68]
        bt eax, ebx
        jae cmm_LBB8_12
        mov edi, ebx
        mov ecx, dword[rbp - 48]
        imul edi, ecx
        add edi, dword[rbp - 44]
        mov esi, dword[rbp - 84]
        mov edx, ecx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
        mov rcx, qword[rbp - 112]
cmm_LBB8_11:
        inc ebx
        jmp cmm_LBB8_7
cmm_LBB8_12:
        mov dword[rbp - 76], ecx
        cmp dword[rbp - 120], 0
        mov rcx, qword[rbp - 112]
        je cmm_LBB8_11
        mov eax, ebx
        imul eax, dword[rbp - 48]
        add eax, dword[rbp - 44]
        mov dword[rbp - 136], eax
        push -1
        pop rax
        mov edi, eax
        mov qword[rbp - 184], rbx
cmm_LBB8_14:
        cmp edi, 1
        jg cmm_LBB8_11
        lea eax, [rdi + rbx]
        mov dword[rbp - 72], eax
        cmp eax, 7
        ja cmm_LBB8_42
        push 1
        pop rax
        mov ecx, dword[rbp - 72]
        shl eax, cl
        mov dword[rbp - 52], eax
        mov eax, dword[rbp - 68]
        bt eax, ecx
        jae cmm_LBB8_42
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
cmm_LBB8_18:
        cmp r13d, 1
        jg cmm_LBB8_42
        cmp ebx, 7
        ja cmm_LBB8_27
        mov rax, qword[rbp - 104]
        add eax, r13d
        cmp eax, dword[rbp - 64]
        jae cmm_LBB8_27
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 76], eax
        je cmm_LBB8_27
        mov rcx, qword[rbp - 104]
        mov esi, ecx
        sub esi, r13d
        mov edx, eax
        mov ecx, dword[rbp - 72]
        shr edx, cl
        cmp esi, dword[rbp - 64]
        jae cmm_LBB8_45
        mov ecx, esi
        mov rsi, qword[rbp - 96]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB8_24
        push 1
        pop rbx
        test dword[rbp - 52], ecx
        je cmm_LBB8_34
        and ecx, dword[rbp - 76]
        jne cmm_LBB8_34
        mov rax, qword[rbp - 104]
        sub eax, r13d
        sub eax, r13d
        push 2
        pop rbx
        cmp eax, dword[rbp - 64]
        jae cmm_LBB8_34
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
        jne cmm_LBB8_32
        bt eax, esi
        push 2
        pop rbx
        sbb ebx, 0
        jmp cmm_LBB8_34
cmm_LBB8_45:
        cmp dword[rbp - 56], 8
        setb cl
        push 1
        pop rbx
        test dl, cl
        je cmm_LBB8_34
cmm_LBB8_26:
        test dword[rbp - 132], eax
        jne cmm_LBB8_27
        jmp cmm_LBB8_34
cmm_LBB8_24:
        test dword[rbp - 52], ecx
        je cmm_LBB8_25
cmm_LBB8_27:
        add r13d, 2
        mov rbx, qword[rbp - 184]
        jmp cmm_LBB8_18
cmm_LBB8_25:
        push 1
        pop rbx
        cmp dword[rbp - 56], 7
        jbe cmm_LBB8_26
        jmp cmm_LBB8_34
cmm_LBB8_32:
        mov bl, cl
        inc ebx
cmm_LBB8_34:
        xor r15d, r15d
        mov rax, qword[rbp - 120]
        mov r14d, eax
        xor ecx, ecx
        mov dword[rbp - 140], ebx
cmm_LBB8_35:
        mov rax, qword[rbp - 120]
        mov r12d, eax
        sub r12d, ecx
        je cmm_LBB8_27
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
cmm_LBB8_37:
        sub ebx, 1
        jb cmm_LBB8_38
        test r13d, r13d
        mov esi, r14d
        cmovs esi, r15d
        mov rax, qword[rbp - 200]
        add eax, esi
        cmp eax, dword[rbp - 160]
        jae cmm_LBB8_41
        add esi, dword[rbp - 84]
        mov edi, dword[rbp - 156]
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
cmm_LBB8_41:
        inc r15d
        dec r14d
        jmp cmm_LBB8_37
cmm_LBB8_38:
        mov ecx, dword[rbp - 144]
        inc ecx
        mov ebx, dword[rbp - 140]
        mov r15d, dword[rbp - 152]
        add r15d, ebx
        mov r14d, dword[rbp - 148]
        sub r14d, ebx
        mov rdi, qword[rbp - 192]
        jmp cmm_LBB8_35
cmm_LBB8_42:
        add edi, 2
        mov rcx, qword[rbp - 112]
        jmp cmm_LBB8_14
cmm_LBB8_8:
        mov rax, qword[rbp - 104]
        inc rax
        jmp cmm_LBB8_5
cmm_LBB8_44:
        inc rcx
        mov eax, dword[rbp - 124]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB8_2
cmm_LBB8_43:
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
cmm_LBB9_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB9_1
        test edi, edi
        js cmm_LBB9_4
        inc rcx
        jmp cmm_LBB9_5
cmm_LBB9_4:
        mov byte[rcx], 45
cmm_LBB9_5:
        mov rax, rcx
        pop rbp
        ret
_Z13GetSavingPathv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea rdi, [save_path]
        call _ZL10cmm_lengthPKc
        mov r15d, eax
        test eax, eax
        sete al
        cmp r15d, 4079
        setge cl
        or cl, al
        jne cmm_LBB10_2
        lea rsi, [save_path]
        push 41
        pop rdi
        lea rdx, [rbp - 80]
        xor ecx, ecx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB10_3
cmm_LBB10_2:
        mov dword[status], 2
cmm_LBB10_16:
        xor eax, eax
cmm_LBB10_17:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB10_3:
        lea rbx, [save_file_name]
        lea rdx, [save_path]
        mov esi, 4096
        mov rdi, rbx
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        movsxd rax, r15d
        cmp byte[rax + rbx - 1], 47
        je cmm_LBB10_5
        inc r15d
        mov byte[rax + rbx], 47
cmm_LBB10_5:
        mov r14d, dword[next_number]
        movsxd r13, r15d
        push 10
        pop r15
        push 1
        pop r12
cmm_LBB10_6:
        cmp r14d, 9999
        jg cmm_LBB10_15
        mov byte[r13 + rbx], 0
        mov esi, 4096
        mov rdi, rbx
        cmp r13d, 1
        jne cmm_LBB10_11
        lea rdx, [cmm_L_str_34]
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        push 8
        pop rcx
        mov eax, r14d
cmm_LBB10_9:
        cmp rcx, 5
        jb cmm_LBB10_12
        cdq
        idiv r15d
        add dl, 48
        mov byte[rcx + rbx], dl
        dec rcx
        jmp cmm_LBB10_9
cmm_LBB10_11:
        lea rdx, [cmm_L_str_35]
        mov ecx, r12d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, r14d
        call _ZL4itoai
        mov esi, 4096
        mov rdi, rbx
        mov rdx, rax
        mov ecx, r12d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov esi, 4096
        mov rdi, rbx
        lea rdx, [cmm_L_str_36]
        mov ecx, r12d
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB10_12:
        push 34
        pop rdi
        mov rsi, rbx
        lea rdx, [rbp - 80]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB10_13
        inc r14d
        jmp cmm_LBB10_6
cmm_LBB10_15:
        mov dword[status], 3
        jmp cmm_LBB10_16
cmm_LBB10_13:
        mov dword[next_number], r14d
        mov al, 1
        jmp cmm_LBB10_17
_ZL16cmm_string_write9CmmOutputmbm:
        test rdx, rdx
        setne al
        test rsi, rsi
        setne r8b
        and r8b, al
        cmp r8b, 1
        jne cmm_LBB11_11
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        test cl, cl
        je cmm_LBB11_2
cmm_LBB11_6:
        cmp rsi, rbx
        je cmm_LBB11_10
        cmp byte[rdi + rbx], 0
        je cmm_LBB11_2
        inc rbx
        jmp cmm_LBB11_6
cmm_LBB11_2:
        sub rsi, rbx
        xor r14d, r14d
cmm_LBB11_3:
        cmp rsi, r14
        je cmm_LBB11_10
        cmp byte[rdx + r14], 0
        je cmm_LBB11_9
        inc r14
        jmp cmm_LBB11_3
cmm_LBB11_9:
        add rbx, rdi
        mov rdi, rbx
        mov rsi, rdx
        mov edx, r14d
        call _ZL6memmovmmj
        mov byte[r14 + rbx], 0
cmm_LBB11_10:
        pop rbx
        pop r14
        pop rbp
cmm_LBB11_11:
        ret
_Z14MakeScreenshotv:
        push rbp
        mov rbp, rsp
        call _Z13GetSavingPathv
        test al, al
        je cmm_LBB12_3
        lea rdi, [save_file_name]
        call cmm_screen_png
        test eax, eax
        sete al
        je cmm_LBB12_4
        push 4
        jmp cmm_LBB12_5
cmm_LBB12_3:
        xor eax, eax
        jmp cmm_LBB12_7
cmm_LBB12_4:
        inc dword[next_number]
        push 7
cmm_LBB12_5:
        pop rcx
        mov dword[status], ecx
cmm_LBB12_7:
        pop rbp
        ret
_Z20EventScreenshotClickb:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[recording], 0
        jne cmm_LBB13_3
        mov ebx, edi
        push 13
        pop rdi
        push 15
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB13_4
        mov dword[status], 5
cmm_LBB13_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB13_4:
        movsxd rax, dword[delay]
        imul rdx, rax, 100
        inc rdx
        push 15
        pop rdi
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test bl, bl
        je cmm_LBB13_9
        mov dword[status], 9
        push 13
        pop rdi
        push 12
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB13_10
        push 13
        pop rdi
        mov esi, 223
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB13_8
        mov dword[status], 8
cmm_LBB13_8:
        push 13
        pop rdi
        push 14
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB13_10
cmm_LBB13_9:
        call _Z14MakeScreenshotv
cmm_LBB13_10:
        push 13
        pop rdi
        push 15
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp cmm_call
_Z9NextFramev:
        push rbp
        mov rbp, rsp
        call cmm_ticks
        mov ecx, dword[delay]
        cmp ecx, 1
        adc ecx, 0
        imul ecx, ecx, 100
        movsxd rcx, ecx
        add rcx, rax
        mov qword[deadline], rcx
        pop rbp
        ret
_Z19EventRecordingClickv:
        push rbp
        mov rbp, rsp
        movzx eax, byte[recording]
        mov ecx, eax
        xor ecx, 1
        mov byte[recording], cl
        mov dword[status], ecx
        test eax, eax
        je cmm_LBB15_2
        pop rbp
        ret
cmm_LBB15_2:
        pop rbp
        jmp _Z9NextFramev
_Z24EventChooseSavePathClickv:
        push rbp
        mov rbp, rsp
        mov byte[selected], 0
        xor edi, edi
        call _ZL10cmm_dialogP10opendialogb
        push 1
        pop rdi
        call _ZL10cmm_dialogP10opendialogb
        cmp dword[open_folder_dialog+72], 0
        je cmm_LBB16_3
        lea rdi, [selected]
        call _ZL10cmm_lengthPKc
        cmp eax, dword[edit_save+32]
        jbe cmm_LBB16_4
        mov dword[status], 6
cmm_LBB16_3:
        pop rbp
        ret
cmm_LBB16_4:
        mov dword[next_number], 1
        call _ZL11edit_canvasm
        mov rcx, qword[_ZL7cmm_box+16]
        lea rdi, [edit_save]
        lea rdx, [selected]
        mov rsi, rax
        pop rbp
        jmp rcx
_Z11ChangeDelayi:
        push rbp
        mov rbp, rsp
        add edi, dword[delay]
        cmp edi, 10
        ja cmm_LBB17_2
        mov dword[delay], edi
cmm_LBB17_2:
        cmp byte[recording], 1
        jne cmm_LBB17_3
        pop rbp
        jmp _Z9NextFramev
cmm_LBB17_3:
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
        sub rsp, 56
        test rdi, rdi
        je cmm_LBB18_7
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB18_2:
        cmp eax, 4095
        je cmm_LBB18_5
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB18_6
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB18_2
cmm_LBB18_5:
        mov eax, 4095
cmm_LBB18_6:
        mov byte[rax + rcx], 0
cmm_LBB18_7:
        xor eax, eax
        lea rcx, [_ZL5param]
        lea rdx, [cmm_L_str_37]
cmm_LBB18_8:
        mov sil, byte[rax + rcx]
        mov dil, byte[rax + rdx]
        test sil, sil
        je cmm_LBB18_11
        cmp sil, dil
        jne cmm_LBB18_11
        inc rax
        jmp cmm_LBB18_8
cmm_LBB18_11:
        cmp sil, dil
        jne cmm_LBB18_13
        push 13
        pop rdi
        push 82
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        push 15
        pop rdi
        push 1
        pop rdx
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        call _Z14MakeScreenshotv
        xor al, 1
        movzx esi, al
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp cmm_call
cmm_LBB18_13:
        push 13
        pop rdi
        push 73
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test al, 1
        je cmm_LBB18_16
        lea rsi, [cmm_L_str_38]
        push 41
        pop rdi
        lea rdx, [rbp - 96]
        xor ecx, ecx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB18_16
        call _ZL11edit_canvasm
        lea rdi, [edit_save]
        lea rdx, [cmm_L_str_38]
        mov rsi, rax
        call qword[_ZL7cmm_box+16]
cmm_LBB18_16:
        push 13
        pop rdi
        push 115
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp al, 3
        sete byte[ru]
cmm_LBB18_17:
        cmp byte[recording], 1
        push -1
        pop rbx
        jne cmm_LBB18_19
        call cmm_ticks
        mov rcx, qword[deadline]
        sub rcx, rax
        mov ebx, 0
        cmovae rbx, rcx
cmm_LBB18_19:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB18_31
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB18_22
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB18_22:
        mov byte[_ZL17cmm_pending_mouse], 0
        mov r14d, dword[_ZL5mouse.2]
        mov rax, rbx
cmm_LBB18_23:
        add rax, -1
        mov qword[rbp - 48], rax
        mov rcx, rbx
        push 1
        pop rax
        cmovb rcx, rax
        test r14b, 7
        cmove rcx, rbx
        mov qword[rbp - 56], rcx
cmm_LBB18_24:
        mov esi, 2067
        push 15
        pop rdi
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r14b, 7
        je cmm_LBB18_46
        test rax, rax
        jne cmm_LBB18_46
        mov r12d, dword[_ZL5mouse.0]
        mov r15d, dword[_ZL5mouse.1]
        mov r13d, dword[_ZL5mouse.2]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp r12d, dword[_ZL5mouse.0]
        jne cmm_LBB18_37
        cmp r15d, dword[_ZL5mouse.1]
        jne cmm_LBB18_37
        mov eax, dword[_ZL5mouse.2]
        xor r13d, eax
        and r13d, 7
        and eax, 1792
        or eax, r13d
        jne cmm_LBB18_37
        test rbx, rbx
        js cmm_LBB18_24
        cmp rbx, 2
        mov rax, qword[rbp - 48]
        mov rbx, rax
        jae cmm_LBB18_23
        jmp cmm_LBB18_33
cmm_LBB18_31:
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
cmm_LBB18_32:
        call _Z10DrawWindowv
cmm_LBB18_33:
        cmp byte[recording], 1
        jne cmm_LBB18_17
        call cmm_ticks
        cmp rax, qword[deadline]
        jb cmm_LBB18_17
        call _Z14MakeScreenshotv
        test al, al
        je cmm_LBB18_59
        call _Z9NextFramev
        jmp cmm_LBB18_60
cmm_LBB18_37:
        mov byte[_ZL17cmm_pending_mouse], 1
cmm_LBB18_38:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        lea rdi, [_ZL11cmm_buttons]
        jne cmm_LBB18_41
cmm_LBB18_39:
        mov byte[_ZL17cmm_pending_mouse], 1
        cmp byte[show_settings], 1
        jne cmm_LBB18_33
        call _ZL11edit_canvasm
        mov edx, dword[_ZL5mouse.0]
        mov ecx, dword[_ZL5mouse.1]
        mov r8d, dword[_ZL5mouse.2]
        lea rdi, [edit_save]
        mov rsi, rax
        call qword[_ZL7cmm_box+40]
        jmp cmm_LBB18_33
cmm_LBB18_41:
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        imul rcx, rcx, 20
cmm_LBB18_42:
        test rcx, rcx
        je cmm_LBB18_39
        mov esi, eax
        sub esi, dword[rcx + rdi - 20]
        cmp esi, dword[rcx + rdi - 12]
        jae cmm_LBB18_45
        mov esi, edx
        sub esi, dword[rcx + rdi - 16]
        cmp esi, dword[rcx + rdi - 8]
        jb cmm_LBB18_61
cmm_LBB18_45:
        add rcx, -20
        jmp cmm_LBB18_42
cmm_LBB18_46:
        test rax, rax
        js cmm_LBB18_125
        test al, 16
        jne cmm_LBB18_125
        bt eax, 11
        jb cmm_LBB18_32
        test al, 2
        jne cmm_LBB18_38
        test al, 1
        je cmm_LBB18_33
        call cmm_box_event
        mov rbx, rax
        mov qword[_ZL7cmm_key], rax
        mov r12, rax
        shr r12, 32
        mov r14d, r12d
        mov eax, 255
        and r14d, eax
        mov edi, ebx
        and edi, eax
        mov esi, r14d
        call _ZL17cmm_key_characterhh
        mov rcx, rbx
        shr rcx, 56
        movzx eax, al
        shl eax, 8
        cmp r14d, 28
        mov edx, eax
        mov esi, 3328
        cmove edx, esi
        test cl, 1
        cmove edx, eax
        cmp r14d, 53
        mov esi, edx
        mov eax, 12032
        cmove esi, eax
        test cl, 1
        cmove esi, edx
        shr rbx, 40
        mov ecx, ebx
        shr ecx, 8
        and ebx, 3076
        mov eax, ecx
        or eax, 4
        cmp ebx, 4
        cmovne eax, ecx
        mov ebx, r14d
        shl ebx, 16
        or ebx, esi
        mov dword[_ZL11key_editbox], ebx
        cmp r12b, 28
        je cmm_LBB18_69
        cmp r14d, 1
        je cmm_LBB18_125
        cmp r14d, 46
        setne dl
        mov cl, byte[show_settings]
        or dl, cl
        test dl, 1
        je cmm_LBB18_74
        mov eax, r12d
        add al, -60
        je cmm_LBB18_71
        rol al, 6
        movzx eax, al
        cmp eax, 5
        je cmm_LBB18_76
        cmp eax, 3
        je cmm_LBB18_76
        cmp eax, 1
        jne cmm_LBB18_77
        xor byte[ru], 1
        jmp cmm_LBB18_32
cmm_LBB18_59:
        mov byte[recording], 0
cmm_LBB18_60:
        call _Z10DrawWindowv
        jmp cmm_LBB18_17
cmm_LBB18_61:
        movzx eax, word[rcx + rdi - 4]
        cmp eax, 10
        je cmm_LBB18_69
        cmp eax, 11
        je cmm_LBB18_71
        cmp eax, 12
        je cmm_LBB18_72
        cmp eax, 13
        je cmm_LBB18_73
        cmp eax, 1
        je cmm_LBB18_125
        mov ecx, eax
        and ecx, 65534
        cmp cx, 14
        jne cmm_LBB18_32
        xor ecx, ecx
        cmp ax, 15
        sete cl
        lea edi, [2*rcx - 1]
        jmp cmm_LBB18_68
cmm_LBB18_69:
        xor edi, edi
cmm_LBB18_70:
        call _Z20EventScreenshotClickb
        jmp cmm_LBB18_32
cmm_LBB18_71:
        call _Z19EventRecordingClickv
        jmp cmm_LBB18_32
cmm_LBB18_72:
        xor byte[show_settings], 1
        jmp cmm_LBB18_32
cmm_LBB18_73:
        call _Z24EventChooseSavePathClickv
        jmp cmm_LBB18_32
cmm_LBB18_74:
        test al, 12
        je cmm_LBB18_32
        push 1
        pop rdi
        jmp cmm_LBB18_70
cmm_LBB18_76:
        xor eax, eax
        cmp r14d, 72
        sete al
        lea edi, [2*rax - 1]
cmm_LBB18_68:
        call _Z11ChangeDelayi
        jmp cmm_LBB18_32
cmm_LBB18_77:
        test cl, 1
        je cmm_LBB18_32
        mov r13d, ebx
        shr r13d, 8
        mov r15d, r13d
        and r15d, 255
        je cmm_LBB18_80
        movzx esi, r12b
        xor edi, edi
        call _ZL17cmm_key_characterhh
        cmp al, r13b
        mov eax, 0
        cmove r15d, eax
        jmp cmm_LBB18_81
cmm_LBB18_80:
        xor r15d, r15d
cmm_LBB18_81:
        call _ZL11edit_canvasm
        mov r13, rax
        mov rax, qword[_ZL7cmm_key]
        mov rcx, rax
        shr rcx, 40
        mov esi, dword[edit_save+56]
        mov r8d, esi
        and r8d, 65536
        shr eax, 8
        and eax, 2097151
        cmove eax, r15d
        cmp ebx, dword[_ZL11key_editbox]
        cmovne eax, r15d
        test r8d, r8d
        cmove eax, r15d
        mov edi, ecx
        and edi, 12
        xor edi, 4
        mov rdx, qword[edit_save+40]
        test rdx, rdx
        setne r10b
        mov r9d, esi
        and r9d, 2050
        xor r9d, 2
        or r9d, edi
        sete dil
        and dil, r10b
        cmp dil, 1
        jne cmm_LBB18_102
        lea edi, [r14 - 45]
        cmp edi, 1
        ja cmm_LBB18_91
        test sil, 4
        je cmm_LBB18_103
        mov eax, dword[edit_save+64]
        movzx ecx, word[edit_save+76]
        cmp eax, ecx
        je cmm_LBB18_103
        mov esi, dword[edit_save+60]
        cmp esi, ecx
        jb cmm_LBB18_103
        cmp eax, esi
        ja cmm_LBB18_103
        cmp esi, dword[edit_save+32]
        ja cmm_LBB18_103
        mov esi, eax
        sub esi, ecx
        mov edi, ecx
        cmovb edi, eax
        add rdx, rdi
        sub ecx, eax
        cmovb ecx, esi
        shr r8d, 16
        xor r8, 1
        mov esi, 131
        push 13
        pop rdi
        call cmm_call
        cmp r14d, 45
        jne cmm_LBB18_103
        test rax, rax
        jne cmm_LBB18_103
        lea rdi, [edit_save]
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        call qword[_ZL7cmm_box+24]
        jmp cmm_LBB18_103
cmm_LBB18_91:
        cmp r14d, 47
        jne cmm_LBB18_102
        mov rbx, r8
        lea rdi, [rbp - 96]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB18_103
        mov r12, rax
        sub r12d, 1
        jb cmm_LBB18_103
        mov rcx, qword[rbp - 96]
        mov edi, r12d
        xor esi, esi
        xor edx, edx
        lea r8, [rbp - 64]
        call cmm_clip_read
        test rax, rax
        jle cmm_LBB18_103
        mov r15, rax
        mov eax, dword[rbp - 64]
        cmp eax, 1
        mov ecx, 8388608
        mov edx, 67108864
        cmove rcx, rdx
        cmp r15, rcx
        ja cmm_LBB18_103
        test eax, -5
        setne al
        cmp r15, 196606
        setae cl
        or cl, al
        jne cmm_LBB18_103
        lea rdi, [r15 + 13]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB18_103
        mov r14, rax
        mov rsi, rax
        add rsi, 12
        mov rcx, qword[rbp - 96]
        mov edi, r12d
        mov qword[rbp - 56], rsi
        mov rdx, r15
        lea r8, [rbp - 64]
        call cmm_clip_read
        cmp rax, r15
        jne cmm_LBB18_124
        mov rdx, r15
        lea eax, [r15 + 12]
        mov dword[r14], eax
        mov ecx, dword[rbp - 64]
        test ecx, ecx
        je cmm_LBB18_104
        push 1
        pop rax
        cmp ecx, 4
        je cmm_LBB18_105
        xor eax, eax
        cmp ecx, 1
        sete al
        xor eax, 3
        jmp cmm_LBB18_105
cmm_LBB18_102:
        movzx r8d, cl
        lea rdi, [edit_save]
        mov rsi, r13
        mov edx, eax
        mov ecx, r14d
        call qword[_ZL7cmm_box+32]
cmm_LBB18_103:
        mov dword[next_number], 1
        jmp cmm_LBB18_32
cmm_LBB18_104:
        xor eax, eax
cmm_LBB18_105:
        mov dword[r14 + 4], eax
        mov r12d, dword[rbp - 60]
        mov dword[r14 + 8], r12d
        mov byte[r14 + rdx + 12], 0
        mov eax, dword[r14]
        mov ecx, eax
        add ecx, -12
        mov qword[rbp - 48], rcx
        je cmm_LBB18_107
        add eax, -13
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        mov rcx, qword[rbp - 48]
        cmove ecx, eax
        mov qword[rbp - 48], rcx
        jmp cmm_LBB18_108
cmm_LBB18_107:
        mov qword[rbp - 48], 0
cmm_LBB18_108:
        mov r15d, dword[rbp - 48]
        test ebx, ebx
        je cmm_LBB18_115
        test r12d, r12d
        je cmm_LBB18_119
        mov rax, qword[rbp - 48]
        dec eax
        cmp eax, dword[edit_save+32]
        jae cmm_LBB18_124
        imul rdi, r15, 6
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB18_124
        mov r12, rax
        xor eax, eax
cmm_LBB18_113:
        cmp r15, rax
        je cmm_LBB18_121
        mov rcx, qword[rbp - 56]
        mov cl, byte[rcx + rax]
        mov byte[r12 + rax], cl
        inc rax
        jmp cmm_LBB18_113
cmm_LBB18_115:
        cmp r12d, 1
        je cmm_LBB18_119
        cmp dword[rbp - 48], 0
        je cmm_LBB18_119
        mov rdi, r15
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB18_124
        mov rbx, rax
        mov rdi, qword[rbp - 56]
        mov rsi, rax
        mov rdx, qword[rbp - 48]
        mov ecx, r12d
        call cmm_clip_convert
        mov r15, rax
        mov eax, dword[rbx - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rcx, qword[rdx + 8*rax]
        mov qword[rbx], rcx
        mov qword[rdx + 8*rax], rbx
cmm_LBB18_119:
        test r15, r15
        jle cmm_LBB18_124
        lea rdi, [edit_save]
        mov rsi, r13
        mov rdx, qword[rbp - 56]
        mov ecx, r15d
        call qword[_ZL7cmm_box+24]
        jmp cmm_LBB18_124
cmm_LBB18_121:
        mov rdx, qword[rbp - 48]
        lea eax, [rdx + 2*rdx]
        mov rsi, r12
        add rsi, rax
        mov ecx, dword[r14 + 8]
        mov rdi, r12
        call cmm_clip_expand
        test rax, rax
        jle cmm_LBB18_123
        lea rdi, [edit_save]
        mov rsi, r13
        mov rdx, r12
        mov ecx, eax
        call qword[_ZL7cmm_box+24]
cmm_LBB18_123:
        mov eax, dword[r12 - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rcx, qword[rdx + 8*rax]
        mov qword[r12], rcx
        mov qword[rdx + 8*rax], r12
cmm_LBB18_124:
        mov eax, dword[r14 - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rcx, qword[rdx + 8*rax]
        mov qword[r14], rcx
        mov qword[rdx + 8*rax], r14
        jmp cmm_LBB18_103
cmm_LBB18_125:
        call _ZL11ExitProcessv
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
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
cmm_LBB20_1:
        cmp rcx, rdi
        jae cmm_LBB20_4
        cmp ebx, 22
        je cmm_LBB20_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB20_1
cmm_LBB20_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB20_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB20_11
cmm_LBB20_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB20_7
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
        js cmm_LBB20_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB20_10
cmm_LBB20_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB20_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB20_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB20_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB20_11
_ZL12cmm_load_boxi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB21_10
        lea rdx, [cmm_L_str_41]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB21_12
        mov rbx, rax
        lea rcx, [cmm_L_str_42]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB21_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_43]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB21_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_44]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB21_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_45]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB21_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_46]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB21_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_47]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB21_11
        lea rsi, [cmm_L_str_48]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB21_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB21_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB21_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB21_12:
        call _ZL11ExitProcessv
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
        jle cmm_LBB22_2
        mov qword[rbx], rax
cmm_LBB22_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_canvasv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL12cmm_load_boxi
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB24_1
        push -1
        pop rax
cmm_LBB24_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB24_3
        jmp cmm_LBB24_4
cmm_LBB24_1:
        xor eax, eax
cmm_LBB24_4:
        pop rbp
        ret
_ZL11edit_canvasm:
        push rbp
        mov rbp, rsp
        call _ZL10cmm_canvasv
        test byte[edit_save+58], 1
        lea rcx, [_ZZL10cmm_canvasvE6canvas]
        lea rax, [_ZZL11edit_canvasmE7unicode]
        cmove rax, rcx
        pop rbp
        ret
_ZL6memmovmmj:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        cmp rdi, rsi
        jbe cmm_LBB26_1
        mov rdx, rcx
cmm_LBB26_5:
        sub rdx, 1
        jb cmm_LBB26_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB26_5
cmm_LBB26_1:
        xor edx, edx
cmm_LBB26_2:
        cmp rcx, rdx
        je cmm_LBB26_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB26_2
cmm_LBB26_7:
        pop rbp
        ret
_ZL10cmm_dialogP10opendialogb:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        and dword[open_folder_dialog+72], 0
        mov rsi, qword[open_folder_dialog+80]
        test rsi, rsi
        je cmm_LBB27_34
        mov eax, dword[open_folder_dialog]
        cmp eax, 2
        ja cmm_LBB27_34
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB27_34
        mov ebx, edi
        cmp qword[_ZL8cmm_proc], 0
        je cmm_LBB27_4
cmm_LBB27_8:
        mov dword[_ZL8cmm_proc+32], eax
        mov rax, qword[open_folder_dialog+48]
        mov qword[_ZL8cmm_proc+9256], rax
        and qword[_ZL8cmm_proc+9264], 0
        mov rdx, qword[open_folder_dialog+88]
        lea rdi, [_ZL8cmm_proc+40]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB27_34
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+8]
        cmp dword[_ZL8cmm_proc+36], 2
        je cmm_LBB27_34
        test bl, bl
        je cmm_LBB27_29
        mov rsi, qword[open_folder_dialog+32]
        test rsi, rsi
        je cmm_LBB27_13
        mov rdx, qword[open_folder_dialog+40]
        lea rdi, [_ZL8cmm_proc+4136]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB27_34
cmm_LBB27_13:
        mov rax, qword[open_folder_dialog+96]
        test rax, rax
        je cmm_LBB27_18
        mov rdx, qword[open_folder_dialog+104]
        mov byte[_ZL8cmm_proc+8232], 0
        mov ecx, 1024
        cmp rdx, rcx
        cmovb rcx, rdx
        mov rdx, rcx
        neg rdx
        push -1
        pop rsi
        lea rdi, [_ZL8cmm_proc]
cmm_LBB27_15:
        lea r8, [rdx + rsi]
        cmp r8, -1
        je cmm_LBB27_34
        mov r8b, byte[rax + rsi + 1]
        mov byte[rsi + rdi + 8233], r8b
        inc rsi
        test r8b, r8b
        jne cmm_LBB27_15
        cmp rsi, rcx
        jae cmm_LBB27_34
cmm_LBB27_18:
        mov rax, qword[open_folder_dialog+112]
        cmp dword[_ZL8cmm_proc+32], 0
        sete cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB27_28
        mov ecx, dword[rax]
        test ecx, ecx
        je cmm_LBB27_28
        lea edx, [rcx - 95]
        cmp edx, -90
        jb cmm_LBB27_34
        lea edx, [rcx - 5]
        cmp byte[rax + rdx + 4], 0
        jne cmm_LBB27_34
        mov rsi, rax
        add rsi, 4
        add ecx, -4
        push 1
        pop rdx
cmm_LBB27_23:
        cmp rcx, 2
        jb cmm_LBB27_27
        cmp byte[rax + rcx + 2], 0
        jne cmm_LBB27_26
        dec rcx
        jmp cmm_LBB27_23
cmm_LBB27_4:
        lea rdx, [cmm_L_str_50]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB27_34
        mov r14, rax
        lea rcx, [cmm_L_str_51]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB27_35
        mov qword[_ZL8cmm_proc+8], rax
        lea rcx, [cmm_L_str_52]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB27_35
        mov qword[_ZL8cmm_proc+16], rax
        mov qword[_ZL8cmm_proc], r14
        mov eax, dword[open_folder_dialog]
        mov rsi, qword[open_folder_dialog+80]
        jmp cmm_LBB27_8
cmm_LBB27_35:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        pop rbx
        pop r14
        pop rbp
        jmp cmm_call
cmm_LBB27_26:
        mov edx, ecx
cmm_LBB27_27:
        mov dword[_ZL8cmm_proc+9280], edx
        lea r14, [_ZL8cmm_proc+9280]
        lea rdi, [_ZL8cmm_proc+9284]
        call _ZL6memmovmmj
        mov qword[_ZL8cmm_proc+9264], r14
cmm_LBB27_28:
        mov rax, qword[open_folder_dialog+64]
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
        jne cmm_LBB27_34
cmm_LBB27_29:
        mov rdi, qword[open_folder_dialog+80]
        mov rsi, qword[open_folder_dialog+88]
        lea rdx, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB27_34
        mov r14, qword[open_folder_dialog+32]
        mov rsi, qword[open_folder_dialog+40]
        lea rdx, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB27_34
        mov rdi, qword[open_folder_dialog+96]
        mov rsi, qword[open_folder_dialog+104]
        lea rdx, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB27_34
        lea rsi, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[open_folder_dialog+96]
        lea rsi, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[open_folder_dialog+80]
        lea rsi, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        test bl, bl
        je cmm_LBB27_34
        mov dword[open_folder_dialog+72], 1
cmm_LBB27_34:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer:
        mov byte[rdi], 0
        test rsi, rsi
        je cmm_LBB28_1
        push rbp
        mov rbp, rsp
        mov ecx, 4096
        cmp rdx, rcx
        cmovb rcx, rdx
        xor edx, edx
cmm_LBB28_4:
        cmp rcx, rdx
        setne al
        je cmm_LBB28_6
        mov r8b, byte[rsi + rdx]
        mov byte[rdi + rdx], r8b
        inc rdx
        test r8b, r8b
        jne cmm_LBB28_4
cmm_LBB28_6:
        pop rbp
        ret
cmm_LBB28_1:
        mov al, 1
        ret
_ZL17cmm_dialog_redrawv:
        push rbp
        mov rbp, rsp
        call qword[_ZL8cmm_proc+24]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB29_2
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB29_2:
        pop rbp
        ret
_ZL15cmm_dialog_fits15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB30_1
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
cmm_LBB30_1:
        mov al, 1
        ret
_ZL15cmm_dialog_copy15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB31_1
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
cmm_LBB31_1:
        ret
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB32_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB32_2:
        push rbp
        mov rbp, rsp
        push 3
        pop rdi
        call cmm_read_input
        movsx ecx, ax
        mov dword[_ZL5mouse.0], ecx
        mov ecx, eax
        sar ecx, 16
        mov dword[_ZL5mouse.1], ecx
        shr rax, 32
        mov dword[_ZL5mouse.2], eax
        pop rbp
        ret
_ZL17cmm_key_characterhh:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je cmm_LBB33_1
cmm_LBB33_22:
        pop rbp
        ret
cmm_LBB33_1:
        cmp sil, 71
        je cmm_LBB33_15
        movzx eax, sil
        cmp eax, 72
        je cmm_LBB33_13
        cmp eax, 73
        je cmm_LBB33_17
        cmp eax, 75
        je cmm_LBB33_5
        cmp eax, 83
        je cmm_LBB33_19
        cmp eax, 79
        je cmm_LBB33_16
        cmp eax, 80
        je cmm_LBB33_14
        cmp eax, 81
        je cmm_LBB33_18
        cmp eax, 82
        je cmm_LBB33_20
        cmp eax, 77
        jne cmm_LBB33_21
        mov al, -77
        jmp cmm_LBB33_22
cmm_LBB33_14:
        mov al, -79
        jmp cmm_LBB33_22
cmm_LBB33_13:
        mov al, -78
        jmp cmm_LBB33_22
cmm_LBB33_20:
        mov al, -71
        jmp cmm_LBB33_22
cmm_LBB33_18:
        mov al, -73
        jmp cmm_LBB33_22
cmm_LBB33_5:
        mov al, -80
        jmp cmm_LBB33_22
cmm_LBB33_21:
        xor eax, eax
        jmp cmm_LBB33_22
cmm_LBB33_16:
        mov al, -75
        jmp cmm_LBB33_22
cmm_LBB33_19:
        mov al, -74
        jmp cmm_LBB33_22
cmm_LBB33_15:
        mov al, -76
        jmp cmm_LBB33_22
cmm_LBB33_17:
        mov al, -72
        jmp cmm_LBB33_22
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
cmm_L_str:
        db 208,161,208,189,208,184,208,188,208,190,208,186,32,209,129,208,186,208,190,208,191,208,184,209,128,208,190,208,178,208,176,208,189,0
cmm_L_str_1:
        db 73,109,97,103,101,32,99,111,112,105,101,100,32,116,111,32,99,108,105,112,98,111,97,114,100,46,0
cmm_L_str_2:
        db 208,158,209,136,208,184,208,177,208,186,208,176,32,208,186,208,190,208,191,208,184,209,128,208,190,208,178,208,176,208,189,208,184,209,143,0
cmm_L_str_3:
        db 67,108,105,112,98,111,97,114,100,32,99,111,112,121,32,102,97,105,108,101,100,46,0
cmm_L_str_4:
        db 208,151,208,176,208,191,208,184,209,129,209,140,32,208,186,208,176,208,180,209,128,208,190,208,178,32,209,141,208,186,209,128,208,176,208,189,208,176,0
cmm_L_str_5:
        db 82,101,99,111,114,100,105,110,103,32,100,101,115,107,116,111,112,32,102,114,97,109,101,115,0
cmm_L_str_6:
        db 208,159,208,176,208,191,208,186,208,176,32,208,180,208,187,209,143,32,209,129,208,190,209,133,209,128,208,176,208,189,208,181,208,189,208,184,209,143,32,208,189,208,181,32,209,129,209,131,209,137,208,181,209,129,209,130,208,178,209,131,208,181,209,130,33,0
cmm_L_str_7:
        db 83,97,118,105,110,103,32,100,105,114,101,99,116,111,114,121,32,110,111,116,32,102,111,117,110,100,0
cmm_L_str_8:
        db 208,157,208,181,209,130,32,209,129,208,178,208,190,208,177,208,190,208,180,208,189,208,190,208,179,208,190,32,208,189,208,190,208,188,208,181,209,128,208,176,0
cmm_L_str_9:
        db 78,111,32,102,114,101,101,32,115,99,114,101,101,110,115,104,111,116,32,110,117,109,98,101,114,0
cmm_L_str_10:
        db 208,158,209,136,208,184,208,177,208,186,208,176,32,209,129,208,190,209,133,209,128,208,176,208,189,208,181,208,189,208,184,209,143,32,209,129,208,186,209,128,208,184,208,189,209,136,208,190,209,130,208,176,0
cmm_L_str_11:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,116,104,101,32,115,99,114,101,101,110,115,104,111,116,0
cmm_L_str_12:
        db 208,157,208,181,32,209,131,208,180,208,176,208,187,208,190,209,129,209,140,32,209,129,208,186,209,128,209,139,209,130,209,140,32,208,190,208,186,208,189,208,190,0
cmm_L_str_13:
        db 67,111,117,108,100,32,110,111,116,32,104,105,100,101,32,119,105,110,100,111,119,0
cmm_L_str_14:
        db 208,161,208,187,208,184,209,136,208,186,208,190,208,188,32,208,180,208,187,208,184,208,189,208,189,209,139,208,185,32,208,191,209,131,209,130,209,140,0
cmm_L_str_15:
        db 83,97,118,101,32,112,97,116,104,32,116,111,111,32,108,111,110,103,0
cmm_L_str_16:
        db 208,147,208,190,209,130,208,190,208,178,46,0
cmm_L_str_17:
        db 82,101,97,100,121,46,0
cmm_L_str_18:
        db 69,97,115,121,83,104,111,116,0
cmm_L_str_19:
        db 208,161,208,186,209,128,208,184,208,189,209,136,208,190,209,130,0
cmm_L_str_20:
        db 83,99,114,101,101,110,115,104,111,116,0
cmm_L_str_21:
        db 208,151,208,176,208,191,208,184,209,129,209,140,0
cmm_L_str_22:
        db 82,101,99,111,114,100,0
cmm_L_str_23:
        db 208,158,209,129,209,130,208,176,208,189,208,190,208,178,208,184,209,130,209,140,32,208,183,208,176,208,191,208,184,209,129,209,140,0
cmm_L_str_24:
        db 83,116,111,112,32,114,101,99,111,114,100,105,110,103,0
cmm_L_str_25:
        db 67,116,114,108,43,67,58,32,209,129,208,189,208,184,208,188,208,190,208,186,32,208,177,208,181,208,183,32,208,189,208,176,209,129,209,130,209,128,208,190,208,181,208,186,0
cmm_L_str_26:
        db 67,116,114,108,43,67,32,99,111,112,105,101,115,32,119,104,101,110,32,115,101,116,116,105,110,103,115,32,97,114,101,32,99,108,111,115,101,100,0
cmm_L_str_27:
        db 208,151,208,176,208,180,208,181,209,128,208,182,208,186,208,176,32,208,178,32,209,129,208,181,208,186,209,131,208,189,208,180,208,176,209,133,0
cmm_L_str_28:
        db 68,101,108,97,121,32,105,110,32,115,101,99,111,110,100,115,0
cmm_L_str_29:
        db 45,0
cmm_L_str_30:
        db 43,0
cmm_L_str_31:
        db 208,159,209,131,209,130,209,140,32,209,129,208,190,209,133,209,128,208,176,208,189,208,181,208,189,208,184,209,143,32,209,129,208,186,209,128,208,184,208,189,209,136,208,190,209,130,208,176,0
cmm_L_str_32:
        db 83,97,118,101,32,112,97,116,104,0
cmm_L_str_33:
        db 46,46,46,0
cmm_L_str_34:
        db 47,69,65,83,89,48,48,48,48,46,80,78,71,0
cmm_L_str_35:
        db 115,99,114,95,0
cmm_L_str_36:
        db 46,112,110,103,0
cmm_L_str_37:
        db 68,73,82,69,67,84,0
cmm_L_str_38:
        db 47,116,109,112,48,47,49,0
cmm_L_str_39:
        db 47,70,79,78,84,83,47,67,74,75,49,54,46,82,65,87,0
cmm_L_str_40:
        db 80,97,116,104,83,104,111,119,95,112,114,101,112,97,114,101,0
cmm_L_str_41:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_42:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_43:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_44:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_45:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_46:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_47:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_48:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_49:
        db 80,97,116,104,83,104,111,119,95,100,114,97,119,0
        align 8
_ZZL13PathShow_drawmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
        align 8
_ZZL11edit_canvasmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
cmm_L_str_50:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
cmm_L_str_51:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
cmm_L_str_52:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
align 16
cmm_initial:
        align 4
        delay = cmm_rw + ($ - cmm_initial)
        dd 1
        align 4
        next_number = cmm_rw + ($ - cmm_initial)
        dd 1
        align 16
        save_path = cmm_rw + ($ - cmm_initial)
        db 47,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        align 8
        edit_save = cmm_rw + ($ - cmm_initial)
        dd 260
        dd 18
        dd 156
        dd 16777215
        dd 9744078
        dd 8421504
        dd 8421504
        dd 268435456
        dd 4078
        db 4 dup 0
        dq save_path
        dq 0
        dd 65536
        dd 1
        dd 1
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        align 16
        _ZL23communication_area_name = cmm_rw + ($ - cmm_initial)
        db 70,70,70,70,70,70,70,70,95,111,112,101,110,95,100,105,97,108,111,103,0
        align 16
        _ZL16open_dialog_path = cmm_rw + ($ - cmm_initial)
        db 47,115,121,115,47,70,105,108,101,32,77,97,110,97,103,101,114,115,47,79,80,69,78,68,73,65,76,0
        align 8
        open_folder_dialog = cmm_rw + ($ - cmm_initial)
        dd 2
        db 4 dup 0
        dq Form
        dq _ZL23communication_area_name
        dq 0
        db 16 dup 0
        dq save_path
        dq _ZL16open_dialog_path
        dq _Z10DrawWindowv
        dd 0
        db 4 dup 0
        dq selected
        dq 4096
        db 16 dup 0
        dq 0
        dw 420
        dw 0
        dw 320
        dw 0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
Form:
        rb 20
recording:
        db 0
show_settings:
        db 0
        align 8
deadline:
        dq 0
        align 16
save_file_name:
        rb 4096
        align 16
selected:
        rb 4096
ru:
        db 0
        align 4
status:
        dd 0
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
        align 4
_ZL2sc:
        rb 40
        align 16
_ZL5param:
        rb 4096
        align 4
_ZL9cmm_count:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 8
_ZZL14cmm_wide_glyphjE5tiles:
        rb 8
        align 1
_ZZL14cmm_wide_glyphjE5tried:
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
        align 4
_ZL9cmm_dirty:
        rb 1
        align 8
_ZZL16PathShow_preparemE7prepare:
        rb 8
        align 8
_ZL7cmm_box:
        rb 64
        align 8
_ZZL13PathShow_drawmE4draw:
        rb 8
        align 1
_ZZL4itoaiE3buf:
        rb 12
        align 8
_ZL8cmm_proc:
        rb 9384
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 4
_ZL5mouse.0:
        rb 4
        align 4
_ZL5mouse.1:
        rb 4
        align 4
_ZL5mouse.2:
        rb 4
        align 8
_ZL7cmm_key:
        rb 8
        align 4
_ZL11key_editbox:
        rb 4
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
