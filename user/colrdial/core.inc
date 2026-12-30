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
        movzx r14d, byte[rdi]
        test r14d, r14d
        je colrdial_LBB0_15
        mov rbx, rdi
        xor r15d, r15d
colrdial_LBB0_2:
        cmp r15, 8
        je colrdial_LBB0_6
        movzx edi, byte[rbx + r15]
        mov eax, edi
        and al, -16
        cmp al, 48
        je colrdial_LBB0_5
        call hex_digit
        test eax, eax
        js colrdial_LBB0_9
colrdial_LBB0_5:
        inc r15
        jmp colrdial_LBB0_2
colrdial_LBB0_6:
        xor eax, eax
        lea rcx, [classic_name.suffix]
colrdial_LBB0_7:
        cmp rax, 14
        je colrdial_LBB0_23
        mov dl, byte[rbx + rax + 8]
        lea rsi, [rax + 1]
        cmp dl, byte[rax + rcx]
        mov rax, rsi
        je colrdial_LBB0_7
colrdial_LBB0_9:
        cmp r14d, 35
        je colrdial_LBB0_107
        cmp r14d, 64
        jne colrdial_LBB0_108
        xor r15d, r15d
        xor r14d, r14d
colrdial_LBB0_12:
        cmp r15, 16
        je colrdial_LBB0_115
        movsx edi, byte[rbx + r15 + 1]
        call hex_digit
        test eax, eax
        js colrdial_LBB0_112
        shl r14, 4
        mov eax, eax
        or r14, rax
        inc r15
        jmp colrdial_LBB0_12
colrdial_LBB0_15:
        mov edi, 442094
colrdial_LBB0_16:
        call choose
colrdial_LBB0_17:
        mov rax, qword[state]
        test rax, rax
        jne colrdial_LBB0_19
        lea rax, [standalone]
        mov qword[state], rax
colrdial_LBB0_19:
        cmp dword[rax + 4], 0
        jne colrdial_LBB0_36
        push 2
        pop rcx
colrdial_LBB0_21:
        cmp rcx, 12
        je colrdial_LBB0_35
        mov dword[rax + 4*rcx], 442094
        inc rcx
        jmp colrdial_LBB0_21
colrdial_LBB0_23:
        xor r15d, r15d
        push 10
        pop rdi
        push 41
        pop rsi
        push 1
        pop rcx
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle colrdial_LBB0_123
        cmp rdx, 68
        jb colrdial_LBB0_123
        mov qword[classic], rax
        cmp word[rax + 2], 0
        jne colrdial_LBB0_123
        movzx ecx, word[rax]
        cmp cx, 2
        je colrdial_LBB0_28
        cmp word[rax], 0
        jne colrdial_LBB0_123
colrdial_LBB0_28:
        xor r15d, r15d
        push 10
        pop rdi
        push 69
        pop rsi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle colrdial_LBB0_123
        mov rbx, rax
        mov rax, qword[classic]
        movzx edx, word[rax + 6]
        movzx ecx, word[rax + 10]
        shl ecx, 16
        or rcx, rdx
        xor r15d, r15d
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 19923454
        xor r8d, r8d
        call native_call
        test rax, rax
        js colrdial_LBB0_123
        xor r15d, r15d
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js colrdial_LBB0_123
        lea rax, [standalone]
        mov qword[state], rax
        mov dword[standalone+4], 10
        mov r14, qword[classic]
        mov ecx, dword[r14 + 24]
        cmp ecx, 1
        je colrdial_LBB0_125
        xor ecx, ecx
colrdial_LBB0_33:
        cmp rcx, 10
        je colrdial_LBB0_124
        mov dword[r14 + 4*rcx + 28], 442094
        inc rcx
        jmp colrdial_LBB0_33
colrdial_LBB0_35:
        mov dword[rax + 4], 10
colrdial_LBB0_36:
        mov eax, 16711680
        xor edx, edx
        lea rsi, [make_palette.channel]
        push 42
        pop rdi
        lea r13, [hue]
        xor r9d, r9d
colrdial_LBB0_37:
        movsxd r8, r9d
        cmp rdx, 6
        je colrdial_LBB0_42
        mov ecx, dword[rsi + 4*rdx]
        mov r10d, 255
        shl r10d, cl
        not r10d
        shl r8, 2
        mov r14d, edi
        xor r11d, r11d
        mov ebx, edi
colrdial_LBB0_39:
        sub ebx, 1
        jb colrdial_LBB0_41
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
        jmp colrdial_LBB0_39
colrdial_LBB0_41:
        add r9d, r11d
        inc rdx
        jmp colrdial_LBB0_37
colrdial_LBB0_42:
        lea rcx, [4*r8]
        add rcx, r13
colrdial_LBB0_43:
        cmp r8, 255
        jg colrdial_LBB0_45
        inc r8
        mov dword[rcx], eax
        add rcx, 4
        jmp colrdial_LBB0_43
colrdial_LBB0_45:
        mov edi, dword[selected]
        call enter_tone
        or dword[drag], -1
        push 15
        pop rbx
        push 19
        pop r14
colrdial_LBB0_46:
        call paint
colrdial_LBB0_47:
        xor eax, eax
        cmp dword[drag], 0
        setns al
        lea rdx, [rax + 2*rax]
        dec rdx
        xor r15d, r15d
        mov rdi, rbx
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov rax, -9223372036854775792
        test r12, rax
        jne colrdial_LBB0_122
        test r12b, 1
        je colrdial_LBB0_61
        call key_event
        test ax, ax
        js colrdial_LBB0_47
        mov ecx, eax
        sar ecx, 8
        cmp ecx, 1
        je colrdial_LBB0_122
        mov edx, eax
        and edx, -98560
        cmp edx, 7168
        jne colrdial_LBB0_53
        call accept
        test eax, eax
        je colrdial_LBB0_60
        jmp colrdial_LBB0_119
colrdial_LBB0_53:
        cmp ecx, 15
        jne colrdial_LBB0_55
        mov al, 1
        mov byte[replace_hex], al
        mov byte[editing], al
        jmp colrdial_LBB0_60
colrdial_LBB0_55:
        cmp byte[editing], 1
        jne colrdial_LBB0_60
        cmp ecx, 339
        je colrdial_LBB0_59
        mov bl, byte[replace_hex]
        cmp ecx, 14
        jne colrdial_LBB0_89
        test bl, 1
        je colrdial_LBB0_89
colrdial_LBB0_59:
        and dword[used], 0
        xor eax, eax
        mov byte[replace_hex], al
        mov byte[hex], al
colrdial_LBB0_60:
        call paint
        push 15
        pop rbx
        push 19
        pop r14
colrdial_LBB0_61:
        test r12b, 2
        jne colrdial_LBB0_63
        cmp dword[drag], 0
        js colrdial_LBB0_47
colrdial_LBB0_63:
        call pointer_state
        mov r12, rax
        shr r12, 32
        test eax, eax
        js colrdial_LBB0_65
        mov ecx, r12d
        and ecx, 1
        jne colrdial_LBB0_66
colrdial_LBB0_65:
        or dword[drag], -1
        test eax, eax
        js colrdial_LBB0_47
colrdial_LBB0_66:
        mov r15d, eax
        shr r15d, 16
        bt r12d, 8
        jae colrdial_LBB0_80
        movzx ecx, ax
        mov byte[editing], 0
        lea edx, [r15 - 280]
        cmp edx, 21
        ja colrdial_LBB0_71
        lea edx, [rcx - 296]
        cmp edx, 80
        jae colrdial_LBB0_70
        call accept
        test eax, eax
        je colrdial_LBB0_80
        jmp colrdial_LBB0_121
colrdial_LBB0_70:
        lea edx, [rcx - 402]
        cmp edx, 80
        jb colrdial_LBB0_120
colrdial_LBB0_71:
        lea edx, [rcx - 351]
        cmp edx, 52
        ja colrdial_LBB0_74
        lea edx, [r15 - 9]
        cmp edx, 21
        ja colrdial_LBB0_74
        mov al, 1
        mov byte[replace_hex], al
        mov byte[editing], al
        jmp colrdial_LBB0_80
colrdial_LBB0_74:
        lea edx, [r15 - 10]
        lea esi, [rcx - 10]
        cmp esi, 19
        ja colrdial_LBB0_77
        cmp edx, 255
        ja colrdial_LBB0_77
        mov eax, edx
        mov edi, dword[r13 + 4*rax]
        call choose
        mov edi, dword[selected]
        call enter_tone
        jmp colrdial_LBB0_80
colrdial_LBB0_77:
        lea esi, [rcx - 40]
        or edx, esi
        cmp edx, 255
        ja colrdial_LBB0_85
        mov eax, r15d
        shl eax, 8
        add eax, ecx
        add eax, -2600
        lea rcx, [tone]
        mov edi, dword[rcx + 4*rax]
colrdial_LBB0_79:
        call choose
colrdial_LBB0_80:
        mov eax, dword[drag]
        test r12b, 1
        je colrdial_LBB0_83
        test eax, eax
        js colrdial_LBB0_83
        mov edi, r15d
        call set_channel
        mov eax, dword[drag]
colrdial_LBB0_83:
        bt r12d, 8
        jb colrdial_LBB0_46
        test eax, eax
        js colrdial_LBB0_47
        jmp colrdial_LBB0_46
colrdial_LBB0_85:
        lea edx, [rcx - 316]
        cmp edx, 74
        ja colrdial_LBB0_92
        lea esi, [r15 - 40]
        cmp esi, 225
        ja colrdial_LBB0_92
        movzx eax, dl
        mov cl, 25
        div cl
        movzx ecx, ah
        cmp cl, 14
        ja colrdial_LBB0_80
        movzx eax, al
        mov dword[drag], eax
        mov edi, r15d
        call set_channel
        jmp colrdial_LBB0_80
colrdial_LBB0_89:
        mov r15d, dword[used]
        cmp ecx, 14
        jne colrdial_LBB0_99
        test r15d, r15d
        je colrdial_LBB0_99
        xor eax, eax
        mov byte[replace_hex], al
        dec r15d
        mov dword[used], r15d
        lea rcx, [hex]
        mov byte[r15 + rcx], al
        jne colrdial_LBB0_104
        jmp colrdial_LBB0_60
colrdial_LBB0_92:
        cmp eax, 1638400
        jb colrdial_LBB0_80
        add ecx, -403
        cmp ecx, 64
        ja colrdial_LBB0_80
        mov rsi, qword[state]
        test rsi, rsi
        je colrdial_LBB0_80
        lea ecx, [r15 - 25]
        mov eax, ecx
        xor edx, edx
        mov di, 24
        div di
        cmp ecx, 239
        ja colrdial_LBB0_80
        cmp dx, 15
        ja colrdial_LBB0_80
        movzx eax, ax
        cmp dword[rsi + 4], eax
        jbe colrdial_LBB0_80
        mov edi, dword[rsi + 4*rax + 8]
        jmp colrdial_LBB0_79
colrdial_LBB0_99:
        movzx edi, al
        call hex_digit
        test eax, eax
        js colrdial_LBB0_60
        xor ecx, ecx
        test bl, 1
        jne colrdial_LBB0_102
        mov ecx, r15d
        cmp r15d, 5
        jg colrdial_LBB0_103
colrdial_LBB0_102:
        mov eax, eax
        lea rdx, [digits]
        mov al, byte[rax + rdx]
        lea r15d, [rcx + 1]
        mov dword[used], r15d
        mov ecx, ecx
        lea rdx, [hex]
        mov byte[rcx + rdx], al
colrdial_LBB0_103:
        xor ecx, ecx
        mov byte[replace_hex], cl
        mov eax, r15d
        lea rdx, [hex]
        mov byte[rax + rdx], cl
colrdial_LBB0_104:
        and dword[selected], 0
        xor ebx, ebx
        test r15d, r15d
        cmovle r15d, ebx
        xor r14d, r14d
colrdial_LBB0_105:
        cmp r15, rbx
        je colrdial_LBB0_60
        shl r14d, 4
        lea rax, [hex]
        movsx edi, byte[rbx + rax]
        call hex_digit
        or r14d, eax
        mov dword[selected], r14d
        inc rbx
        jmp colrdial_LBB0_105
colrdial_LBB0_107:
        inc rbx
colrdial_LBB0_108:
        xor r15d, r15d
        xor r14d, r14d
colrdial_LBB0_109:
        cmp r15, 6
        je colrdial_LBB0_113
        movsx edi, byte[rbx + r15]
        call hex_digit
        test eax, eax
        js colrdial_LBB0_112
        shl r14d, 4
        or r14d, eax
        inc r15
        jmp colrdial_LBB0_109
colrdial_LBB0_112:
        xor r15d, r15d
        jmp colrdial_LBB0_123
colrdial_LBB0_113:
        xor r15d, r15d
        cmp byte[rbx + 6], 0
        jne colrdial_LBB0_123
        mov edi, r14d
        jmp colrdial_LBB0_16
colrdial_LBB0_115:
        xor r15d, r15d
        cmp byte[rbx + 17], 0
        jne colrdial_LBB0_123
        test r14, r14
        je colrdial_LBB0_123
        xor r15d, r15d
        push 10
        pop rdi
        push 14
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle colrdial_LBB0_123
        mov qword[state], rax
        mov edi, dword[rax]
        jmp colrdial_LBB0_16
colrdial_LBB0_119:
        mov r15d, eax
        jmp colrdial_LBB0_122
colrdial_LBB0_120:
        push -1
        pop rax
colrdial_LBB0_121:
        xor r15d, r15d
        test eax, eax
        cmovg r15d, eax
colrdial_LBB0_122:
        mov edi, r15d
        call finish
colrdial_LBB0_123:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
colrdial_LBB0_124:
        mov dword[r14 + 24], 1
colrdial_LBB0_125:
        xor ecx, ecx
        mov edx, 16777215
colrdial_LBB0_126:
        cmp rcx, 10
        je colrdial_LBB0_128
        mov esi, dword[r14 + 4*rcx + 28]
        and esi, edx
        mov dword[rax + 4*rcx + 8], esi
        inc rcx
        jmp colrdial_LBB0_126
colrdial_LBB0_128:
        mov edi, dword[standalone+8]
        call choose
        mov dword[r14 + 12], ebx
        jmp colrdial_LBB0_17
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
        xor r9d, r9d
        lea r10, [tone]
        xor r11d, r11d
        xor ebx, ebx
colrdial_LBB1_1:
        cmp rbx, 256
        je colrdial_LBB1_6
        mov r14d, r11d
        shr r14d, 8
        add r14d, dword[rbp - 60]
        mov r15d, r9d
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
        mov dword[r10 + 4*rdi], ecx
        inc rdi
        add r8d, r14d
        add edx, r15d
        add r13d, r12d
        jmp colrdial_LBB1_3
colrdial_LBB1_4:
        inc rbx
        add r11d, dword[rbp - 52]
        add r9d, dword[rbp - 44]
        add r10, 1024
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
        sub rsp, 24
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
        mov r15d, 321
        xor r13d, r13d
colrdial_LBB2_5:
        cmp r13, 12
        je colrdial_LBB2_6
        mov ebx, dword[selected]
        mov ecx, r14d
        shr ebx, cl
        lea rax, [paint.tracks]
        mov r8d, dword[r13 + rax]
        lea r12d, [r15 - 5]
        mov edi, r12d
        push 40
        pop rsi
        mov dword[rbp - 44], r14d
        push 15
        pop r14
        mov edx, r14d
        mov ecx, 226
        call box
        not ebx
        movzx eax, bl
        imul eax, eax, 214
        xor edx, edx
        mov cx, 255
        div cx
        add eax, 40
        movzx esi, ax
        lea rax, [paint.sliders]
        mov r8d, dword[r13 + rax]
        mov edi, r12d
        mov edx, r14d
        mov r14d, dword[rbp - 44]
        push 12
        pop rcx
        call box
        lea rax, [reltable.paint]
        movsxd rdx, dword[r13 + rax]
        add rdx, rax
        mov edi, r15d
        mov esi, 268
        xor ecx, ecx
        call draw_label
        add r13, 4
        add r14d, -8
        add r15d, 25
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
        imul rbx, r15, 24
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
        mov byte[rbp + rax - 51], dl
        inc rax
        add ecx, -4
        jmp colrdial_LBB2_18
colrdial_LBB2_19:
        mov byte[rbp - 45], 0
        add ebx, 29
        mov edi, 426
        mov esi, ebx
        lea rdx, [rbp - 51]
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
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
finish:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp qword[classic], 0
        je colrdial_LBB3_9
        push 13
        pop rdi
        push 40
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, qword[classic]
        test rax, rax
        js colrdial_LBB3_3
        mov word[rcx + 6], ax
        shr eax, 16
        add eax, -24
        mov word[rcx + 10], ax
        mov word[rcx + 4], dx
        shr edx, 16
        add edx, 24
        mov word[rcx + 8], dx
colrdial_LBB3_3:
        test ebx, ebx
        je colrdial_LBB3_4
        mov dword[rcx + 16], 0
        mov eax, dword[selected]
        mov dword[rcx + 20], eax
        xor eax, eax
        mov rdx, qword[state]
colrdial_LBB3_6:
        cmp rax, 10
        je colrdial_LBB3_7
        mov esi, dword[rdx + 4*rax + 8]
        mov dword[rcx + 4*rax + 28], esi
        inc rax
        jmp colrdial_LBB3_6
colrdial_LBB3_7:
        mov ax, 1
        jmp colrdial_LBB3_8
colrdial_LBB3_4:
        mov ax, 3
colrdial_LBB3_8:
        mov word[rcx], ax
colrdial_LBB3_9:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
accept:
        cmp dword[used], 0
        je colrdial_LBB4_1
        mov rcx, qword[state]
        test rcx, rcx
        je colrdial_LBB4_3
        mov esi, dword[rcx + 4]
        cmp esi, 10
        push 10
        pop rdx
        cmovb edx, esi
        test esi, esi
        je colrdial_LBB4_6
        mov eax, dword[rcx + 8]
        cmp eax, dword[selected]
        je colrdial_LBB4_9
colrdial_LBB4_6:
        push rbp
        mov rbp, rsp
        cmp esi, 10
        adc edx, 0
        lea eax, [rdx - 2]
        lea esi, [rdx - 1]
        lea rsi, [rcx + 4*rsi]
        add rsi, 8
colrdial_LBB4_7:
        cmp eax, -1
        je colrdial_LBB4_8
        mov edi, eax
        mov edi, dword[rcx + 4*rdi + 8]
        mov dword[rsi], edi
        dec eax
        add rsi, -4
        jmp colrdial_LBB4_7
colrdial_LBB4_1:
        xor eax, eax
        ret
colrdial_LBB4_8:
        mov eax, dword[selected]
        mov dword[rcx + 8], eax
        mov dword[rcx + 4], edx
        pop rbp
        jmp colrdial_LBB4_9
colrdial_LBB4_3:
        mov eax, dword[selected]
colrdial_LBB4_9:
        or eax, 16777216
        ret
set_channel:
        push rbp
        mov rbp, rsp
        cmp edi, 41
        push 40
        pop rax
        cmovge eax, edi
        mov ecx, 265
        cmp eax, ecx
        cmovge eax, ecx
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
colrdial_LBB6_1:
        cmp rax, 6
        je colrdial_LBB6_2
        mov r8d, edi
        shr r8d, cl
        and r8d, 15
        mov r8b, byte[r8 + rdx]
        mov byte[rax + rsi], r8b
        inc rax
        add ecx, -4
        jmp colrdial_LBB6_1
colrdial_LBB6_2:
        mov byte[hex+6], 0
        mov dword[used], 6
        pop rbp
        ret
hex_digit:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 48]
        cmp eax, 10
        jb colrdial_LBB7_2
        or edi, 32
        lea eax, [rdi - 97]
        add edi, -87
        cmp eax, 6
        push -1
        pop rax
        cmovb eax, edi
colrdial_LBB7_2:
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
colrdial_LBB8_1:
        mov r9, rax
        cmp rsi, rcx
        jl colrdial_LBB8_2
        jmp colrdial_LBB8_5
colrdial_LBB8_4:
        mov dword[rdi + 4*r9], r8d
        inc r9
colrdial_LBB8_2:
        cmp r9, rdx
        jl colrdial_LBB8_4
        inc rsi
        add rdi, 2040
        jmp colrdial_LBB8_1
colrdial_LBB8_5:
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
        movsxd rcx, r15d
        movsxd rdx, r12d
        imul rcx, rcx, 2040
        lea rdx, [rcx + 4*rdx]
        mov rcx, 4301258752
        add rcx, rdx
colrdial_LBB9_1:
        movzx edx, byte[r14]
        test rdx, rdx
        je colrdial_LBB9_10
        lea rdx, [rdx + 8*rdx]
        add rdx, rax
        mov rsi, rcx
        xor edi, edi
colrdial_LBB9_3:
        cmp rdi, 9
        je colrdial_LBB9_11
        xor r8d, r8d
colrdial_LBB9_5:
        cmp r8, 6
        je colrdial_LBB9_6
        movzx r9d, byte[rdx + rdi]
        bt r9d, r8d
        jae colrdial_LBB9_9
        mov dword[rsi + 4*r8], ebx
colrdial_LBB9_9:
        inc r8
        jmp colrdial_LBB9_5
colrdial_LBB9_6:
        inc rdi
        add rsi, 2040
        jmp colrdial_LBB9_3
colrdial_LBB9_11:
        inc r14
        add rcx, 24
        jmp colrdial_LBB9_1
colrdial_LBB9_10:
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
classic_name.suffix:
        db 95,99,111,108,111,114,95,100,105,97,108,111,103,0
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
reltable.paint:
        dd colrdial_L_str-reltable.paint
        dd colrdial_L_str_1-reltable.paint
        dd colrdial_L_str_2-reltable.paint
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
        align 8
classic:
        rb 8
        align 16
hue:
        rb 1024
        align 16
tone:
        rb 262144
end virtual
