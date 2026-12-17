; Generated native x86-64 assembly.
color_dialog_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        movzx eax, byte[rdi]
        test eax, eax
        je colrdial_LBB0_1
        mov rbx, rdi
        cmp eax, 35
        je colrdial_LBB0_15
        cmp eax, 64
        jne colrdial_LBB0_16
        xor r15d, r15d
        xor r14d, r14d
colrdial_LBB0_5:
        cmp r15, 16
        je colrdial_LBB0_11
        movsx edi, byte[rbx + r15 + 1]
        call hex_digit
        test eax, eax
        js colrdial_LBB0_7
        shl r14, 4
        mov eax, eax
        or r14, rax
        inc r15
        jmp colrdial_LBB0_5
colrdial_LBB0_15:
        inc rbx
colrdial_LBB0_16:
        xor r15d, r15d
        xor r14d, r14d
colrdial_LBB0_17:
        cmp r15, 6
        je colrdial_LBB0_20
        movsx edi, byte[rbx + r15]
        call hex_digit
        test eax, eax
        js colrdial_LBB0_7
        shl r14d, 4
        or r14d, eax
        inc r15
        jmp colrdial_LBB0_17
colrdial_LBB0_20:
        cmp byte[rbx + 6], 0
        je colrdial_LBB0_21
colrdial_LBB0_7:
        xor r12d, r12d
colrdial_LBB0_8:
        mov eax, r12d
colrdial_LBB0_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
colrdial_LBB0_1:
        mov r14d, 442094
colrdial_LBB0_21:
        mov rbx, qword[state]
        mov edi, r14d
        call choose
        test rbx, rbx
        jne colrdial_LBB0_23
        lea rbx, [standalone]
        mov qword[state], rbx
        jmp colrdial_LBB0_23
colrdial_LBB0_11:
        xor r12d, r12d
        cmp byte[rbx + 17], 0
        jne colrdial_LBB0_8
        test r14, r14
        je colrdial_LBB0_8
        xor r12d, r12d
        push 10
        pop rdi
        push 14
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle colrdial_LBB0_8
        mov rbx, rax
        mov qword[state], rax
        mov edi, dword[rax]
        call choose
colrdial_LBB0_23:
        cmp dword[rbx + 4], 0
        jne colrdial_LBB0_24
        push 2
        pop rax
colrdial_LBB0_30:
        cmp rax, 12
        je colrdial_LBB0_31
        mov dword[rbx + 4*rax], 442094
        inc rax
        jmp colrdial_LBB0_30
colrdial_LBB0_31:
        mov dword[rbx + 4], 10
colrdial_LBB0_24:
        mov eax, 16711680
        xor edx, edx
        lea rsi, [make_palette.channel]
        push 42
        pop rdi
        lea r13, [hue]
        xor r9d, r9d
colrdial_LBB0_25:
        movsxd r8, r9d
        cmp rdx, 6
        je colrdial_LBB0_26
        mov ecx, dword[rsi + 4*rdx]
        mov r10d, 255
        shl r10d, cl
        not r10d
        shl r8, 2
        mov r14d, edi
        xor r11d, r11d
        mov ebx, edi
colrdial_LBB0_34:
        sub ebx, 1
        jb colrdial_LBB0_35
        test dl, 1
        cmove r14d, r11d
        lea r15, [r8 + 4*r11]
        mov dword[r13 + r15], eax
        imul r14d, r14d, 101861668
        shr r14d, 24
        shl r14d, cl
        and eax, r10d
        or eax, r14d
        inc r11
        mov r14d, ebx
        jmp colrdial_LBB0_34
colrdial_LBB0_35:
        add r9d, r11d
        inc rdx
        jmp colrdial_LBB0_25
colrdial_LBB0_26:
        lea rcx, [4*r8]
        add rcx, r13
colrdial_LBB0_27:
        cmp r8, 255
        jg colrdial_LBB0_37
        inc r8
        mov dword[rcx], eax
        add rcx, 4
        jmp colrdial_LBB0_27
colrdial_LBB0_37:
        mov edi, dword[selected]
        call enter_tone
        or dword[drag], -1
        push 15
        pop rbx
        push 3
        pop r14
colrdial_LBB0_38:
        call paint
colrdial_LBB0_39:
        xor eax, eax
        cmp dword[drag], 0
        setns al
        lea rdx, [rax + 2*rax]
        dec rdx
        xor r12d, r12d
        mov rdi, rbx
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js colrdial_LBB0_8
        mov r15, rax
        test r15b, 1
        je colrdial_LBB0_63
        call key_event
        test ax, ax
        js colrdial_LBB0_39
        mov ecx, eax
        sar ecx, 8
        cmp ecx, 15
        je colrdial_LBB0_61
        cmp ecx, 28
        je colrdial_LBB0_49
        cmp ecx, 1
        je colrdial_LBB0_8
        cmp byte[editing], 1
        jne colrdial_LBB0_62
        cmp ecx, 339
        je colrdial_LBB0_48
        cmp ecx, 14
        sete dl
        mov bl, byte[replace_hex]
        and dl, bl
        cmp dl, 1
        jne colrdial_LBB0_51
colrdial_LBB0_48:
        and dword[used], 0
        xor eax, eax
        mov byte[replace_hex], al
        mov byte[hex], al
        jmp colrdial_LBB0_62
colrdial_LBB0_49:
        call accept
        test eax, eax
        jne colrdial_LBB0_50
        jmp colrdial_LBB0_62
colrdial_LBB0_61:
        mov al, 1
        mov byte[replace_hex], al
        mov byte[editing], al
colrdial_LBB0_62:
        call paint
        push 15
        pop rbx
        push 3
        pop r14
colrdial_LBB0_63:
        test r15b, 2
        jne colrdial_LBB0_65
        cmp dword[drag], 0
        js colrdial_LBB0_39
colrdial_LBB0_65:
        call pointer_state
        test eax, eax
        sets cl
        bt rax, 32
        setae dl
        or dl, cl
        cmp dl, 1
        jne colrdial_LBB0_67
        or dword[drag], -1
        test eax, eax
        js colrdial_LBB0_39
colrdial_LBB0_67:
        mov r12, rax
        shr r12, 32
        mov r15d, eax
        shr r15d, 16
        bt r12d, 8
        jae colrdial_LBB0_88
        movzx ecx, ax
        mov byte[editing], 0
        lea edx, [r15 - 280]
        cmp edx, 21
        ja colrdial_LBB0_72
        lea edx, [rcx - 296]
        cmp edx, 80
        jae colrdial_LBB0_70
        call accept
        test eax, eax
        jne colrdial_LBB0_91
        jmp colrdial_LBB0_88
colrdial_LBB0_70:
        lea edx, [rcx - 402]
        cmp edx, 80
        jb colrdial_LBB0_71
colrdial_LBB0_72:
        lea edx, [r15 - 9]
        cmp edx, 22
        setb dl
        lea esi, [rcx - 351]
        cmp esi, 53
        setb sil
        and sil, dl
        cmp sil, 1
        jne colrdial_LBB0_74
        mov al, 1
        mov byte[replace_hex], al
        mov byte[editing], al
        jmp colrdial_LBB0_88
colrdial_LBB0_74:
        lea edx, [r15 - 10]
        cmp edx, 256
        setb sil
        lea edi, [rcx - 10]
        cmp edi, 20
        setb dil
        and dil, sil
        cmp dil, 1
        jne colrdial_LBB0_76
        mov eax, edx
        mov edi, dword[r13 + 4*rax]
        call choose
        mov edi, dword[selected]
        call enter_tone
        jmp colrdial_LBB0_88
colrdial_LBB0_76:
        mov edi, 256
        cmp edx, edi
        setb dl
        lea esi, [rcx - 40]
        cmp esi, edi
        setb sil
        and sil, dl
        cmp sil, 1
        jne colrdial_LBB0_78
        mov eax, r15d
        shl eax, 8
        add eax, ecx
        add eax, -2600
        lea rcx, [tone]
        mov edi, dword[rcx + 4*rax]
colrdial_LBB0_87:
        call choose
colrdial_LBB0_88:
        test r12b, 1
        sete cl
        mov eax, dword[drag]
        test eax, eax
        sets dl
        or dl, cl
        je colrdial_LBB0_89
        bt r12d, 8
        jb colrdial_LBB0_38
        test eax, eax
        jns colrdial_LBB0_38
        jmp colrdial_LBB0_39
colrdial_LBB0_78:
        lea edx, [r15 - 40]
        cmp edx, 226
        setb sil
        lea edx, [rcx - 316]
        cmp edx, 75
        setb dil
        and dil, sil
        cmp dil, 1
        jne colrdial_LBB0_81
        movzx eax, dl
        mov cl, 25
        div cl
        movzx ecx, ah
        cmp cl, 14
        ja colrdial_LBB0_88
        movzx eax, al
        mov dword[drag], eax
        mov edi, r15d
        call set_channel
        jmp colrdial_LBB0_88
colrdial_LBB0_51:
        cmp ecx, 14
        sete cl
        mov r12d, dword[used]
        test r12d, r12d
        setne dl
        test cl, dl
        je colrdial_LBB0_52
        xor eax, eax
        mov byte[replace_hex], al
        dec r12d
        mov dword[used], r12d
        lea rcx, [hex]
        mov byte[r12 + rcx], al
        je colrdial_LBB0_62
        jmp colrdial_LBB0_58
colrdial_LBB0_81:
        cmp eax, 1638400
        jb colrdial_LBB0_88
        mov rsi, qword[state]
        test rsi, rsi
        je colrdial_LBB0_88
        add ecx, -403
        cmp ecx, 64
        ja colrdial_LBB0_88
        lea ecx, [r15 - 25]
        mov eax, ecx
        xor edx, edx
        mov di, 24
        div di
        cmp ecx, 239
        ja colrdial_LBB0_88
        movzx eax, ax
        cmp dword[rsi + 4], eax
        jbe colrdial_LBB0_88
        mov edi, dword[rsi + 4*rax + 8]
        jmp colrdial_LBB0_87
colrdial_LBB0_52:
        movzx edi, al
        call hex_digit
        test eax, eax
        js colrdial_LBB0_62
        xor ecx, ecx
        test bl, 1
        jne colrdial_LBB0_55
        mov ecx, r12d
        cmp r12d, 5
        jg colrdial_LBB0_56
colrdial_LBB0_55:
        mov eax, eax
        lea rdx, [digits]
        mov al, byte[rax + rdx]
        lea r12d, [rcx + 1]
        mov dword[used], r12d
        mov ecx, ecx
        lea rdx, [hex]
        mov byte[rcx + rdx], al
colrdial_LBB0_56:
        xor ecx, ecx
        mov byte[replace_hex], cl
        mov eax, r12d
        lea rdx, [hex]
        mov byte[rax + rdx], cl
colrdial_LBB0_58:
        and dword[selected], 0
        xor ebx, ebx
        test r12d, r12d
        cmovle r12d, ebx
        xor r14d, r14d
colrdial_LBB0_59:
        cmp r12, rbx
        je colrdial_LBB0_62
        shl r14d, 4
        lea rax, [hex]
        movsx edi, byte[rbx + rax]
        call hex_digit
        or r14d, eax
        mov dword[selected], r14d
        inc rbx
        jmp colrdial_LBB0_59
colrdial_LBB0_89:
        mov edi, r15d
        call set_channel
        jmp colrdial_LBB0_38
colrdial_LBB0_50:
        mov r12d, eax
        jmp colrdial_LBB0_8
colrdial_LBB0_71:
        push -1
        pop rcx
        jmp colrdial_LBB0_92
colrdial_LBB0_91:
        mov ecx, eax
colrdial_LBB0_92:
        xor eax, eax
        test ecx, ecx
        cmovg eax, ecx
        jmp colrdial_LBB0_9
enter_tone:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 20
        mov eax, edi
        shr eax, 16
        mov ecx, edi
        shr ecx, 8
        mov edx, 255
        and ecx, edx
        and edi, edx
        mov esi, 255
        sub esi, eax
        mov dword[rbp - 48], esi
        mov dword[rbp - 56], ecx
        xor ecx, edx
        mov dword[rbp - 44], ecx
        mov dword[rbp - 60], edi
        xor edx, edi
        mov dword[rbp - 52], edx
        shl eax, 8
        lea r9, [tone]
        xor r10d, r10d
        xor r11d, r11d
        xor ebx, ebx
colrdial_LBB1_1:
        cmp rbx, 256
        je colrdial_LBB1_6
        mov r14d, r11d
        shr r14d, 8
        add r14d, dword[rbp - 60]
        mov r15d, r10d
        shr r15d, 8
        add r15d, dword[rbp - 56]
        mov r12d, eax
        and r12d, -256
        xor r13d, r13d
        xor edx, edx
        xor r8d, r8d
        xor edi, edi
colrdial_LBB1_3:
        cmp rdi, 256
        je colrdial_LBB1_4
        mov ecx, r13d
        and ecx, -65536
        mov esi, edx
        and esi, 2147483392
        or esi, ecx
        mov ecx, r8d
        shr ecx, 8
        or ecx, esi
        mov dword[r9 + 4*rdi], ecx
        inc rdi
        add r8d, r14d
        add edx, r15d
        add r13d, r12d
        jmp colrdial_LBB1_3
colrdial_LBB1_4:
        inc rbx
        add r9, 1024
        add r11d, dword[rbp - 52]
        add r10d, dword[rbp - 44]
        add eax, dword[rbp - 48]
        jmp colrdial_LBB1_1
colrdial_LBB1_6:
        add rsp, 20
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r12d, r12d
        xor edi, edi
        xor esi, esi
        mov edx, 510
        mov ecx, 304
        mov r8d, 15658734
        call box
        mov r13, 4301279312
        lea rbx, [tone]
        push 20
        pop r14
        push 1
        pop r15
colrdial_LBB2_1:
        cmp r12, 256
        je colrdial_LBB2_2
        lea esi, [r12 + 10]
        lea rax, [hue]
        mov r8d, dword[rax + 4*r12]
        push 10
        pop rdi
        mov edx, r14d
        mov ecx, r15d
        call box
        xor eax, eax
colrdial_LBB2_12:
        cmp rax, 256
        je colrdial_LBB2_13
        mov ecx, dword[rbx + 4*rax]
        mov dword[r13 + 4*rax], ecx
        inc rax
        jmp colrdial_LBB2_12
colrdial_LBB2_13:
        inc r12
        add r13, 2040
        add rbx, 1024
        jmp colrdial_LBB2_1
colrdial_LBB2_2:
        mov r8d, dword[selected]
        push 10
        pop rbx
        push 27
        pop rdx
        push 20
        pop r14
        mov edi, 306
        mov esi, ebx
        mov ecx, r14d
        call box
        cmp byte[editing], 0
        mov eax, 2915230
        mov r8d, 6842472
        cmovne r8d, eax
        push 9
        pop rsi
        push 53
        pop rdx
        push 22
        pop rcx
        mov edi, 351
        call box
        push 51
        pop rdx
        mov edi, 352
        mov esi, ebx
        mov ecx, r14d
        mov r8d, 16777215
        call box
        lea rdx, [hex]
        push 16
        pop r14
        mov edi, 359
        mov esi, r14d
        xor ecx, ecx
        call draw_label
        cmp byte[editing], 0
        je colrdial_LBB2_4
        imul edi, dword[used], 6
        add edi, 359
        push 14
        pop rsi
        push 1
        pop rdx
        push 13
        pop rcx
        mov r8d, 2915230
        call box
colrdial_LBB2_4:
        mov r15d, 316
        xor ebx, ebx
        push 15
        pop r12
colrdial_LBB2_5:
        cmp rbx, 12
        je colrdial_LBB2_6
        mov r13d, dword[selected]
        mov ecx, r14d
        shr r13d, cl
        lea rax, [paint.tracks]
        mov r8d, dword[rbx + rax]
        mov edi, r15d
        push 40
        pop rsi
        mov edx, r12d
        mov ecx, 226
        call box
        not r13d
        movzx eax, r13b
        imul eax, eax, 214
        xor edx, edx
        mov cx, 255
        div cx
        add eax, 40
        movzx esi, ax
        lea rax, [paint.sliders]
        mov r8d, dword[rbx + rax]
        mov edi, r15d
        mov edx, r12d
        push 12
        pop rcx
        call box
        lea rax, [paint.names.rel]
        movsxd rdx, dword[rbx + rax]
        add rdx, rax
        lea edi, [r15 + 5]
        mov esi, 268
        xor ecx, ecx
        call draw_label
        add rbx, 4
        add r15d, 25
        add r14d, -8
        jmp colrdial_LBB2_5
colrdial_LBB2_6:
        lea rdx, [colrdial_L_str_3]
        push 10
        pop rsi
        xor r13d, r13d
        mov edi, 403
        xor ecx, ecx
        call draw_label
        mov rax, qword[state]
        test rax, rax
        je colrdial_LBB2_8
        mov r13d, dword[rax + 4]
colrdial_LBB2_8:
        xor r15d, r15d
        push 16
        pop r14
        lea r12, [digits]
colrdial_LBB2_9:
        cmp r15, 10
        je colrdial_LBB2_10
        imul ebx, r15d, 24
        lea esi, [rbx + 25]
        mov edi, 403
        mov edx, r14d
        mov ecx, r14d
        mov r8d, 10526880
        call box
        cmp r15, r13
        jae colrdial_LBB2_20
        mov r14, r13
        mov rax, qword[state]
        mov r13d, dword[rax + 4*r15 + 8]
        mov eax, 16777215
        and r13d, eax
        lea esi, [rbx + 26]
        mov edi, 404
        push 14
        pop rcx
        mov edx, ecx
        mov r8d, r13d
        call box
        push 20
        pop rcx
        xor eax, eax
colrdial_LBB2_18:
        cmp rax, 6
        je colrdial_LBB2_19
        mov edx, r13d
        shr edx, cl
        and edx, 15
        mov dl, byte[rdx + r12]
        mov byte[rbp + rax - 47], dl
        inc rax
        add ecx, -4
        jmp colrdial_LBB2_18
colrdial_LBB2_19:
        mov byte[rbp - 41], 0
        add ebx, 29
        mov edi, 426
        mov esi, ebx
        lea rdx, [rbp - 47]
        xor ecx, ecx
        call draw_label
        mov r13, r14
        push 16
        pop r14
colrdial_LBB2_20:
        inc r15
        jmp colrdial_LBB2_9
colrdial_LBB2_10:
        lea rsi, [colrdial_L_str_4]
        mov edi, 296
        call button
        lea rsi, [colrdial_L_str_5]
        mov edi, 402
        call button
        mov edi, 510
        mov esi, 304
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
accept:
        cmp dword[used], 0
        je colrdial_LBB3_1
        mov rcx, qword[state]
        test rcx, rcx
        je colrdial_LBB3_3
        mov esi, dword[rcx + 4]
        cmp esi, 10
        push 10
        pop rdx
        cmovb edx, esi
        test esi, esi
        je colrdial_LBB3_6
        mov eax, dword[rcx + 8]
        cmp eax, dword[selected]
        je colrdial_LBB3_9
colrdial_LBB3_6:
        push rbp
        mov rbp, rsp
        cmp esi, 10
        adc edx, 0
        lea eax, [rdx - 2]
        lea esi, [rdx - 1]
        lea rsi, [rcx + 4*rsi]
        add rsi, 8
colrdial_LBB3_7:
        cmp eax, -1
        je colrdial_LBB3_8
        mov edi, eax
        mov edi, dword[rcx + 4*rdi + 8]
        mov dword[rsi], edi
        dec eax
        add rsi, -4
        jmp colrdial_LBB3_7
colrdial_LBB3_1:
        xor eax, eax
        ret
colrdial_LBB3_8:
        mov eax, dword[selected]
        mov dword[rcx + 8], eax
        mov dword[rcx + 4], edx
        pop rbp
        jmp colrdial_LBB3_9
colrdial_LBB3_3:
        mov eax, dword[selected]
colrdial_LBB3_9:
        or eax, 16777216
        ret
set_channel:
        push rbp
        mov rbp, rsp
        cmp edi, 41
        push 40
        pop rax
        cmovae eax, edi
        mov ecx, 265
        cmp eax, ecx
        cmovae eax, ecx
        imul eax, eax, 255
        add eax, -10200
        mov cx, 225
        xor edx, edx
        div cx
        movzx eax, ax
        mov edx, 255
        mov edi, 255
        sub edi, eax
        mov al, byte[drag]
        shl al, 3
        mov cl, 16
        sub cl, al
        shl edx, cl
        not edx
        shl edi, cl
        and edx, dword[selected]
        or edi, edx
        pop rbp
        jmp choose
choose:
        push rbp
        mov rbp, rsp
        and edi, 16777215
        mov dword[selected], edi
        push 20
        pop rcx
        xor eax, eax
        lea rdx, [digits]
        lea rsi, [hex]
colrdial_LBB5_1:
        cmp rax, 6
        je colrdial_LBB5_2
        mov r8d, edi
        shr r8d, cl
        and r8d, 15
        mov r8b, byte[r8 + rdx]
        mov byte[rax + rsi], r8b
        inc rax
        add ecx, -4
        jmp colrdial_LBB5_1
colrdial_LBB5_2:
        mov byte[hex+6], 0
        mov dword[used], 6
        pop rbp
        ret
hex_digit:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 48]
        cmp eax, 10
        jb colrdial_LBB6_2
        or edi, 32
        lea eax, [rdi - 97]
        add edi, -87
        cmp eax, 6
        push -1
        pop rax
        cmovb eax, edi
colrdial_LBB6_2:
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        movsxd rax, edi
        movsxd rdx, edx
        movsxd rsi, esi
        movsxd rcx, ecx
        imul r9, rsi, 2040
        mov rdi, 4301258752
        add rdi, r9
colrdial_LBB7_1:
        mov r9, rax
        cmp rsi, rcx
        jge colrdial_LBB7_5
        jmp colrdial_LBB7_2
colrdial_LBB7_4:
        mov dword[rdi + 4*r9], r8d
        inc r9
colrdial_LBB7_2:
        cmp r9, rdx
        jl colrdial_LBB7_4
        inc rsi
        add rdi, 2040
        jmp colrdial_LBB7_1
colrdial_LBB7_5:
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
        mov ecx, r15d
        movsxd rdx, r12d
        imul rcx, rcx, 2040
        lea rdx, [rcx + 4*rdx]
        mov rcx, 4301258752
        add rcx, rdx
colrdial_LBB8_1:
        movzx edx, byte[r14]
        test rdx, rdx
        je colrdial_LBB8_10
        lea rdx, [rdx + 8*rdx]
        add rdx, rax
        mov rsi, rcx
        xor edi, edi
colrdial_LBB8_3:
        cmp rdi, 9
        je colrdial_LBB8_11
        xor r8d, r8d
colrdial_LBB8_5:
        cmp r8, 6
        je colrdial_LBB8_6
        movzx r9d, byte[rdx + rdi]
        bt r9d, r8d
        jae colrdial_LBB8_9
        mov dword[rsi + 4*r8], ebx
colrdial_LBB8_9:
        inc r8
        jmp colrdial_LBB8_5
colrdial_LBB8_6:
        inc rdi
        add rsi, 2040
        jmp colrdial_LBB8_3
colrdial_LBB8_11:
        inc r14
        add rcx, 24
        jmp colrdial_LBB8_1
colrdial_LBB8_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14d, edi
        push 80
        pop rdx
        push 22
        pop rcx
        mov esi, 280
        mov r8d, 2915230
        call box
        lea edi, [r14 + 1]
        push 78
        pop rdx
        push 20
        pop rcx
        mov esi, 281
        mov r8d, 3646676
        call box
        add r14d, 22
        mov edi, r14d
        mov esi, 287
        mov rdx, rbx
        mov ecx, 16777215
        pop rbx
        pop r14
        pop rbp
        jmp draw_label
        align 16
digits:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
        align 16
make_palette.channel:
        dd 0
        dd 16
        dd 8
        dd 0
        dd 16
        dd 8
        align 4
paint.tracks:
        dd 16767963
        dd 14417883
        dd 14408703
        align 4
paint.sliders:
        dd 16742263
        dd 7864183
        dd 7829503
        align 4
paint.names.rel:
        dd colrdial_L_str-paint.names.rel
        dd colrdial_L_str_1-paint.names.rel
        dd colrdial_L_str_2-paint.names.rel
colrdial_L_str:
        db 82,0
colrdial_L_str_1:
        db 71,0
colrdial_L_str_2:
        db 66,0
colrdial_L_str_3:
        db 72,105,115,116,111,114,121,0
colrdial_L_str_4:
        db 79,75,0
colrdial_L_str_5:
        db 67,97,110,99,101,108,0
virtual at color_dialog_bss
        align 8
state:
        rb 8
        align 4
standalone:
        rb 48
        align 4
selected:
        rb 4
        align 4
drag:
        rb 4
        align 4
replace_hex:
        rb 1
        align 4
editing:
        rb 1
        align 1
hex:
        rb 7
        align 4
used:
        rb 4
        align 16
hue:
        rb 1024
        align 16
tone:
        rb 262144
end virtual
