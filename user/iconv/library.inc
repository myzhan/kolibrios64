; Generated native x86-64 assembly.
encoding:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rsi, [codec_L_str]
        call strcmp
        test eax, eax
        je codec_LBB0_9
        lea rsi, [codec_L_str_1]
        mov rdi, rbx
        call strcmp
        test eax, eax
        je codec_LBB0_10
        lea rsi, [codec_L_str_2]
        mov rdi, rbx
        call strcmp
        test eax, eax
        je codec_LBB0_11
        lea rsi, [codec_L_str_3]
        mov rdi, rbx
        call strcmp
        test eax, eax
        je codec_LBB0_12
        lea rsi, [codec_L_str_4]
        mov rdi, rbx
        call strcmp
        test eax, eax
        je codec_LBB0_13
        lea rsi, [codec_L_str_5]
        mov rdi, rbx
        call strcmp
        test eax, eax
        je codec_LBB0_14
        lea rsi, [codec_L_str_6]
        mov rdi, rbx
        call strcmp
        test eax, eax
        je codec_LBB0_15
        lea rsi, [codec_L_str_7]
        mov rdi, rbx
        call strcmp
        test eax, eax
        je codec_LBB0_16
        lea rsi, [codec_L_str_8]
        mov rdi, rbx
        call strcmp
        xor ecx, ecx
        neg eax
        setae cl
        lea eax, [rcx + 8*rcx]
        dec eax
        jmp codec_LBB0_18
codec_LBB0_9:
        xor eax, eax
        jmp codec_LBB0_18
codec_LBB0_10:
        push 1
        jmp codec_LBB0_17
codec_LBB0_11:
        push 2
        jmp codec_LBB0_17
codec_LBB0_12:
        push 3
        jmp codec_LBB0_17
codec_LBB0_13:
        push 4
        jmp codec_LBB0_17
codec_LBB0_14:
        push 5
        jmp codec_LBB0_17
codec_LBB0_15:
        push 6
        jmp codec_LBB0_17
codec_LBB0_16:
        push 7
codec_LBB0_17:
        pop rax
codec_LBB0_18:
        add rsp, 8
        pop rbx
        pop rbp
        ret
strcmp:
        push rbp
        mov rbp, rsp
codec_LBB1_1:
        inc rdi
        movzx eax, byte[rdi - 1]
        cmp eax, 45
        je codec_LBB1_1
        cmp eax, 95
        je codec_LBB1_1
        movsx ecx, al
codec_LBB1_6:
        inc rsi
        movzx eax, byte[rsi - 1]
        cmp eax, 95
        je codec_LBB1_6
        cmp eax, 45
        je codec_LBB1_6
        movsx edx, al
        lea r8d, [rcx - 97]
        lea eax, [rcx - 32]
        cmp r8b, 26
        cmovae eax, ecx
        lea r8d, [rdx - 97]
        lea ecx, [rdx - 32]
        cmp r8b, 26
        cmovae ecx, edx
        test eax, eax
        je codec_LBB1_9
        cmp eax, ecx
        je codec_LBB1_1
codec_LBB1_9:
        sub eax, ecx
        pop rbp
        ret
iconv_open:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rsi
        call encoding
        push -1
        pop rbx
        cmp eax, -1
        je codec_LBB2_3
        mov r14d, eax
        mov rdi, r15
        call encoding
        cmp eax, -1
        je codec_LBB2_3
        shl r14d, 16
        add eax, r14d
        mov ebx, eax
codec_LBB2_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
iconv:
        push rbp
        mov rbp, rsp
        xor r9d, r9d
        pop rbp
        jmp convert
convert:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 60], r9d
        mov r14, r8
        mov qword[rbp - 72], rcx
        mov r13, rdx
        mov r12, rsi
        movzx r15d, di
        test r15w, r15w
        je codec_LBB4_13
        cmp r15d, 1
        je codec_LBB4_17
        cmp r15d, 2
        je codec_LBB4_16
        cmp r15d, 3
        je codec_LBB4_10
        cmp r15d, 4
        je codec_LBB4_12
        cmp r15d, 5
        je codec_LBB4_15
        cmp r15d, 6
        je codec_LBB4_14
        cmp r15d, 7
        je codec_LBB4_11
        cmp r15d, 8
        jne codec_LBB4_28
        lea rax, [iso8859_1_mbtowc]
        jmp codec_LBB4_18
codec_LBB4_10:
        lea rax, [koi8_ru_mbtowc]
        jmp codec_LBB4_18
codec_LBB4_11:
        lea rax, [koi8_r_mbtowc]
        jmp codec_LBB4_18
codec_LBB4_12:
        lea rax, [iso8859_5_mbtowc]
        jmp codec_LBB4_18
codec_LBB4_13:
        lea rax, [cp866_mbtowc]
        jmp codec_LBB4_18
codec_LBB4_14:
        lea rax, [utf16le_mbtowc]
        jmp codec_LBB4_18
codec_LBB4_15:
        lea rax, [utf8_mbtowc]
        jmp codec_LBB4_18
codec_LBB4_16:
        lea rax, [cp1252_mbtowc]
        jmp codec_LBB4_18
codec_LBB4_17:
        lea rax, [cp1251_mbtowc]
codec_LBB4_18:
        mov qword[rbp - 56], rax
        sar edi, 16
        je codec_LBB4_32
        cmp edi, 1
        je codec_LBB4_36
        cmp edi, 2
        je codec_LBB4_35
        cmp edi, 3
        je codec_LBB4_29
        cmp edi, 4
        je codec_LBB4_31
        cmp edi, 5
        je codec_LBB4_34
        cmp edi, 6
        je codec_LBB4_33
        cmp edi, 7
        je codec_LBB4_30
        cmp edi, 8
        jne codec_LBB4_54
        lea rax, [iso8859_1_wctomb]
        jmp codec_LBB4_37
codec_LBB4_28:
        push -2
        jmp codec_LBB4_55
codec_LBB4_29:
        lea rax, [koi8_ru_wctomb]
        jmp codec_LBB4_37
codec_LBB4_30:
        lea rax, [koi8_r_wctomb]
        jmp codec_LBB4_37
codec_LBB4_31:
        lea rax, [iso8859_5_wctomb]
        jmp codec_LBB4_37
codec_LBB4_32:
        lea rax, [cp866_wctomb]
        jmp codec_LBB4_37
codec_LBB4_33:
        lea rax, [utf16le_wctomb]
        jmp codec_LBB4_37
codec_LBB4_34:
        lea rax, [utf8_wctomb]
        jmp codec_LBB4_37
codec_LBB4_35:
        lea rax, [cp1252_wctomb]
        jmp codec_LBB4_37
codec_LBB4_36:
        lea rax, [cp1251_wctomb]
codec_LBB4_37:
        mov qword[rbp - 48], rax
codec_LBB4_38:
        mov rcx, qword[r13]
        test rcx, rcx
        je codec_LBB4_51
        cmp qword[r14], 0
        je codec_LBB4_49
        mov rdx, qword[r12]
        cmp r15d, 5
        jne codec_LBB4_42
        cmp byte[rdx], -12
        ja codec_LBB4_50
codec_LBB4_42:
        cmp rcx, 4
        push 4
        pop rax
        cmovae rcx, rax
        xor edi, edi
        lea rsi, [rbp - 64]
        call qword[rbp - 56]
        cmp eax, -2
        je codec_LBB4_52
        mov ebx, eax
        test eax, eax
        jle codec_LBB4_50
        mov edx, dword[rbp - 64]
        cmp edx, 1114111
        ja codec_LBB4_50
        mov eax, edx
        and eax, 2095104
        cmp eax, 55296
        je codec_LBB4_50
        mov rcx, qword[r14]
        cmp rcx, 4
        push 4
        pop rax
        cmovae rcx, rax
        mov rax, qword[rbp - 72]
        mov rsi, qword[rax]
        xor edi, edi
        call qword[rbp - 48]
        cmp eax, -2
        je codec_LBB4_49
        cmp dword[rbp - 60], 0
        sete cl
        test eax, eax
        setns dl
        or dl, cl
        je codec_LBB4_53
        test eax, eax
        mov ecx, 0
        cmovs eax, ecx
        mov ecx, ebx
        add qword[r12], rcx
        sub qword[r13], rcx
        mov rcx, qword[rbp - 72]
        add qword[rcx], rax
        sub qword[r14], rax
        jmp codec_LBB4_38
codec_LBB4_49:
        push -12
        jmp codec_LBB4_55
codec_LBB4_50:
        push -10
        jmp codec_LBB4_55
codec_LBB4_51:
        xor eax, eax
        jmp codec_LBB4_56
codec_LBB4_52:
        xor eax, eax
        cmp dword[rbp - 60], 0
        sete al
        lea rax, [rax + 2*rax]
        add rax, -13
        jmp codec_LBB4_56
codec_LBB4_53:
        push -11
        jmp codec_LBB4_55
codec_LBB4_54:
        push -3
codec_LBB4_55:
        pop rax
codec_LBB4_56:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
iconv_strict:
        push rbp
        mov rbp, rsp
        push 1
        pop r9
        pop rbp
        jmp convert
koi8_r_mbtowc:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdx]
        test al, al
        jns codec_LBB6_2
        add eax, -128
        lea rcx, [koi8_r_2uni]
        movzx eax, word[rcx + 2*rax]
codec_LBB6_2:
        mov dword[rsi], eax
        push 1
        pop rax
        pop rbp
        ret
iso8859_1_mbtowc:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdx]
        mov dword[rsi], eax
        push 1
        pop rax
        pop rbp
        ret
cp866_mbtowc:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdx]
        test al, al
        jns codec_LBB8_4
        cmp al, -81
        ja codec_LBB8_3
        add eax, 912
        jmp codec_LBB8_4
codec_LBB8_3:
        add eax, -176
        lea rcx, [cp866_2uni]
        movzx eax, word[rcx + 2*rax]
codec_LBB8_4:
        mov dword[rsi], eax
        push 1
        pop rax
        pop rbp
        ret
cp1251_mbtowc:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdx]
        test al, al
        jns codec_LBB9_4
        add eax, -128
        cmp eax, 24
        jne codec_LBB9_3
        push -1
        jmp codec_LBB9_5
codec_LBB9_3:
        mov eax, eax
        lea rcx, [cp1251_2uni]
        movzx eax, word[rcx + 2*rax]
codec_LBB9_4:
        mov dword[rsi], eax
        push 1
codec_LBB9_5:
        pop rax
        pop rbp
        ret
cp1252_mbtowc:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdx]
        cmp al, -97
        jg codec_LBB10_4
        add eax, -128
        mov ecx, 536977410
        bt rcx, rax
        jae codec_LBB10_3
        push -1
        jmp codec_LBB10_5
codec_LBB10_3:
        lea rcx, [cp1252_2uni]
        movzx eax, word[rcx + 2*rax]
codec_LBB10_4:
        mov dword[rsi], eax
        push 1
codec_LBB10_5:
        pop rax
        pop rbp
        ret
iso8859_5_mbtowc:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdx]
        cmp eax, 160
        jb codec_LBB11_2
        add eax, -160
        lea rcx, [iso8859_5_2uni]
        movzx eax, word[rcx + 2*rax]
codec_LBB11_2:
        mov dword[rsi], eax
        push 1
        pop rax
        pop rbp
        ret
koi8_ru_mbtowc:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdx]
        test al, al
        jns codec_LBB12_2
        add eax, -128
        lea rcx, [koi8_ru_2uni]
        movzx eax, word[rcx + 2*rax]
codec_LBB12_2:
        mov dword[rsi], eax
        push 1
        pop rax
        pop rbp
        ret
utf8_mbtowc:
        movzx edi, byte[rdx]
        test dil, dil
        js codec_LBB13_4
        push 1
codec_LBB13_2:
        pop rax
codec_LBB13_3:
        mov dword[rsi], edi
        ret
codec_LBB13_4:
        push -1
        pop rax
        cmp dil, -62
        jae codec_LBB13_6
codec_LBB13_5:
        ret
codec_LBB13_6:
        cmp dil, -33
        ja codec_LBB13_10
        cmp ecx, 2
        jl codec_LBB13_35
        movzx ecx, byte[rdx + 1]
        xor ecx, 128
        cmp cl, 63
        ja codec_LBB13_5
        and edi, 31
        shl edi, 6
        or edi, ecx
        push 2
        jmp codec_LBB13_2
codec_LBB13_10:
        cmp dil, -17
        ja codec_LBB13_18
        cmp ecx, 3
        jl codec_LBB13_35
        movzx ecx, byte[rdx + 1]
        cmp cl, -65
        jg codec_LBB13_5
        movzx edx, byte[rdx + 2]
        cmp dl, -65
        jg codec_LBB13_5
        cmp edi, 224
        sete r8b
        cmp cl, -96
        setb r9b
        test r8b, r9b
        jne codec_LBB13_5
        shl edi, 12
        movzx eax, di
        and ecx, 63
        shl ecx, 6
        or ecx, eax
        and edx, 63
        or edx, ecx
        push 3
codec_LBB13_16:
        pop rax
        mov edi, edx
        jmp codec_LBB13_3
codec_LBB13_18:
        cmp dil, -9
        ja codec_LBB13_25
        cmp ecx, 4
        jl codec_LBB13_35
        movzx ecx, byte[rdx + 1]
        cmp cl, -65
        jg codec_LBB13_5
        movzx r8d, byte[rdx + 2]
        cmp r8b, -65
        jg codec_LBB13_5
        movzx edx, byte[rdx + 3]
        cmp dl, -65
        jg codec_LBB13_5
        cmp edi, 240
        sete r9b
        cmp cl, -112
        setb r10b
        test r9b, r10b
        jne codec_LBB13_5
        and edi, 7
        shl edi, 18
        and ecx, 63
        shl ecx, 12
        or ecx, edi
        and r8d, 63
        shl r8d, 6
        or r8d, ecx
        and edx, 63
        or edx, r8d
        push 4
        jmp codec_LBB13_16
codec_LBB13_25:
        cmp dil, -5
        ja codec_LBB13_33
        cmp ecx, 5
        jl codec_LBB13_35
        movzx r8d, byte[rdx + 1]
        cmp r8b, -65
        jg codec_LBB13_5
        movzx ecx, byte[rdx + 2]
        cmp cl, -65
        jg codec_LBB13_5
        movzx r9d, byte[rdx + 3]
        cmp r9b, -65
        jg codec_LBB13_5
        movzx edx, byte[rdx + 4]
        cmp dl, -65
        jg codec_LBB13_5
        cmp edi, 248
        sete r10b
        cmp r8b, -120
        setb r11b
        test r10b, r11b
        jne codec_LBB13_5
        and edi, 3
        shl edi, 24
        and r8d, 63
        shl r8d, 18
        or r8d, edi
        and ecx, 63
        shl ecx, 12
        or ecx, r8d
        and r9d, 63
        shl r9d, 6
        or r9d, ecx
        and edx, 63
        or edx, r9d
        push 5
        jmp codec_LBB13_16
codec_LBB13_33:
        cmp dil, -3
        ja codec_LBB13_5
        cmp ecx, 6
        jge codec_LBB13_36
codec_LBB13_35:
        push -2
        pop rax
        ret
codec_LBB13_36:
        movzx r10d, byte[rdx + 1]
        cmp r10b, -65
        jg codec_LBB13_5
        movzx r8d, byte[rdx + 2]
        cmp r8b, -65
        jg codec_LBB13_5
        movzx ecx, byte[rdx + 3]
        cmp cl, -65
        jg codec_LBB13_5
        movzx r9d, byte[rdx + 4]
        cmp r9b, -65
        jg codec_LBB13_5
        movzx edx, byte[rdx + 5]
        cmp dl, -65
        jg codec_LBB13_5
        push rbp
        mov rbp, rsp
        push rbx
        cmp edi, 252
        sete r11b
        cmp r10b, -124
        setb bl
        test r11b, bl
        pop rbx
        pop rbp
        jne codec_LBB13_5
        and edi, 1
        shl edi, 30
        and r10d, 63
        shl r10d, 24
        or r10d, edi
        and r8d, 63
        shl r8d, 18
        or r8d, r10d
        and ecx, 63
        shl ecx, 12
        or ecx, r8d
        and r9d, 63
        shl r9d, 6
        or r9d, ecx
        and edx, 63
        or edx, r9d
        push 6
        jmp codec_LBB13_16
utf16le_mbtowc:
        push rbp
        mov rbp, rsp
        push -2
        pop rax
        cmp ecx, 2
        jl codec_LBB14_10
        movzx edi, byte[rdx + 1]
        mov r9d, edi
        and r9d, -4
        push -1
        pop r8
        cmp r9d, 220
        je codec_LBB14_6
        movzx r10d, byte[rdx]
        shl edi, 8
        or edi, r10d
        cmp r9d, 216
        jne codec_LBB14_7
        cmp ecx, 4
        jb codec_LBB14_10
        movzx ecx, byte[rdx + 3]
        mov r9d, ecx
        and r9b, -4
        mov eax, r8d
        cmp r9b, -36
        jne codec_LBB14_10
        shl ecx, 8
        movzx eax, byte[rdx + 2]
        or eax, ecx
        shl edi, 10
        add edi, eax
        add edi, -56613888
        push 4
        jmp codec_LBB14_8
codec_LBB14_6:
        mov eax, r8d
        jmp codec_LBB14_10
codec_LBB14_7:
        push 2
codec_LBB14_8:
        pop rax
        mov dword[rsi], edi
codec_LBB14_10:
        pop rbp
        ret
koi8_r_wctomb:
        push rbp
        mov rbp, rsp
        cmp edx, 127
        jbe codec_LBB15_12
        lea ecx, [rdx - 160]
        push -1
        pop rax
        cmp ecx, 87
        ja codec_LBB15_3
        mov edx, ecx
        lea rcx, [koi8_ru_page00]
        jmp codec_LBB15_11
codec_LBB15_3:
        lea ecx, [rdx - 1024]
        cmp ecx, 87
        ja codec_LBB15_5
        mov edx, ecx
        lea rcx, [koi8_r_page04]
        jmp codec_LBB15_11
codec_LBB15_5:
        lea ecx, [rdx - 8728]
        cmp ecx, 79
        ja codec_LBB15_7
        mov edx, ecx
        lea rcx, [koi8_ru_page22]
        jmp codec_LBB15_11
codec_LBB15_7:
        mov ecx, edx
        and ecx, -8
        cmp ecx, 8992
        jne codec_LBB15_9
        add edx, -8992
        lea rcx, [koi8_ru_page23]
        jmp codec_LBB15_11
codec_LBB15_9:
        add edx, -9472
        cmp edx, 167
        ja codec_LBB15_13
        mov edx, edx
        lea rcx, [koi8_r_page25]
codec_LBB15_11:
        add rcx, rdx
        mov dl, byte[rcx]
        test dl, dl
        je codec_LBB15_13
codec_LBB15_12:
        mov byte[rsi], dl
        push 1
        pop rax
codec_LBB15_13:
        pop rbp
        ret
iso8859_1_wctomb:
        push rbp
        mov rbp, rsp
        cmp edx, 255
        ja codec_LBB16_2
        mov byte[rsi], dl
        push 1
        jmp codec_LBB16_3
codec_LBB16_2:
        push -1
codec_LBB16_3:
        pop rax
        pop rbp
        ret
cp866_wctomb:
        push rbp
        mov rbp, rsp
        cmp edx, 127
        ja codec_LBB17_2
        mov ecx, edx
        jmp codec_LBB17_14
codec_LBB17_2:
        lea ecx, [rdx - 160]
        push -1
        pop rax
        cmp ecx, 23
        ja codec_LBB17_4
        mov edx, ecx
        lea rcx, [cp866_page00]
        jmp codec_LBB17_13
codec_LBB17_4:
        lea ecx, [rdx - 1024]
        cmp ecx, 95
        ja codec_LBB17_6
        mov edx, ecx
        lea rcx, [cp866_page04]
        jmp codec_LBB17_13
codec_LBB17_6:
        lea ecx, [rdx - 8208]
        cmp ecx, 5
        ja codec_LBB17_8
        mov edx, ecx
        lea rcx, [cp866_page20]
codec_LBB17_13:
        add rcx, rdx
        mov cl, byte[rcx]
        test cl, cl
        je codec_LBB17_15
codec_LBB17_14:
        mov byte[rsi], cl
        push 1
        pop rax
codec_LBB17_15:
        pop rbp
        ret
codec_LBB17_8:
        mov cl, -4
        cmp edx, 8470
        je codec_LBB17_14
        mov ecx, edx
        and ecx, -8
        cmp ecx, 8728
        jne codec_LBB17_11
        add edx, -8728
        lea rcx, [cp866_page22]
        jmp codec_LBB17_13
codec_LBB17_11:
        add edx, -9472
        cmp edx, 167
        ja codec_LBB17_15
        mov edx, edx
        lea rcx, [cp866_page25]
        jmp codec_LBB17_13
cp1251_wctomb:
        push rbp
        mov rbp, rsp
        cmp edx, 127
        jbe codec_LBB18_9
        mov eax, edx
        and eax, -32
        cmp eax, 160
        jne codec_LBB18_3
        add edx, -160
        lea rax, [cp1251_page00]
        add rax, rdx
        jmp codec_LBB18_8
codec_LBB18_3:
        lea eax, [rdx - 1024]
        cmp eax, 151
        ja codec_LBB18_5
        mov ecx, eax
        lea rax, [cp1251_page04]
        jmp codec_LBB18_7
codec_LBB18_5:
        lea eax, [rdx - 8208]
        cmp eax, 47
        ja codec_LBB18_12
        mov ecx, eax
        lea rax, [cp1252_page20]
codec_LBB18_7:
        add rax, rcx
codec_LBB18_8:
        mov dl, byte[rax]
        test dl, dl
        je codec_LBB18_16
codec_LBB18_9:
        mov byte[rsi], dl
        push 1
codec_LBB18_10:
        pop rax
        pop rbp
        ret
codec_LBB18_12:
        cmp edx, 8364
        je codec_LBB18_18
        cmp edx, 8482
        je codec_LBB18_17
        cmp edx, 8470
        jne codec_LBB18_16
        mov dl, -71
        jmp codec_LBB18_9
codec_LBB18_16:
        push -1
        jmp codec_LBB18_10
codec_LBB18_17:
        mov dl, -103
        jmp codec_LBB18_9
codec_LBB18_18:
        mov dl, -120
        jmp codec_LBB18_9
cp1252_wctomb:
        push rbp
        mov rbp, rsp
        cmp edx, 127
        jbe codec_LBB19_2
        lea eax, [rdx - 160]
        cmp eax, 95
        ja codec_LBB19_6
codec_LBB19_2:
        mov eax, edx
codec_LBB19_3:
        mov byte[rsi], al
        push 1
codec_LBB19_4:
        pop rax
        pop rbp
        ret
codec_LBB19_6:
        lea eax, [rdx - 336]
        cmp eax, 71
        ja codec_LBB19_9
        mov eax, eax
        lea rcx, [cp1252_page01]
codec_LBB19_8:
        mov al, byte[rax + rcx]
        jmp codec_LBB19_15
codec_LBB19_9:
        mov eax, edx
        and eax, -32
        cmp eax, 704
        jne codec_LBB19_11
        add edx, -704
        lea rax, [cp1252_page02]
        mov al, byte[rdx + rax]
codec_LBB19_15:
        test al, al
        jne codec_LBB19_3
        push -1
        jmp codec_LBB19_4
codec_LBB19_11:
        lea eax, [rdx - 8208]
        cmp eax, 47
        ja codec_LBB19_13
        mov eax, eax
        lea rcx, [cp1252_page20]
        jmp codec_LBB19_8
codec_LBB19_13:
        xor eax, eax
        cmp edx, 8482
        mov ecx, 153
        cmovne ecx, eax
        mov al, -128
        cmp edx, 8364
        je codec_LBB19_3
        mov eax, ecx
        jmp codec_LBB19_15
iso8859_5_wctomb:
        push rbp
        mov rbp, rsp
        cmp edx, 159
        ja codec_LBB20_2
        mov eax, edx
        jmp codec_LBB20_7
codec_LBB20_2:
        cmp edx, 175
        ja codec_LBB20_4
        add edx, -160
        lea rax, [iso8859_5_page00]
        add rax, rdx
        jmp codec_LBB20_6
codec_LBB20_4:
        lea eax, [rdx - 1024]
        cmp eax, 95
        ja codec_LBB20_8
        mov ecx, eax
        lea rax, [iso8859_5_page04]
        add rax, rcx
codec_LBB20_6:
        mov al, byte[rax]
        test al, al
        je codec_LBB20_9
codec_LBB20_7:
        mov byte[rsi], al
        push 1
        jmp codec_LBB20_10
codec_LBB20_8:
        mov al, -16
        cmp edx, 8470
        je codec_LBB20_7
codec_LBB20_9:
        push -1
codec_LBB20_10:
        pop rax
        pop rbp
        ret
koi8_ru_wctomb:
        push rbp
        mov rbp, rsp
        cmp edx, 127
        jbe codec_LBB21_12
        lea ecx, [rdx - 160]
        push -1
        pop rax
        cmp ecx, 87
        ja codec_LBB21_3
        mov edx, ecx
        lea rcx, [koi8_ru_page00]
        jmp codec_LBB21_11
codec_LBB21_3:
        lea ecx, [rdx - 1024]
        cmp ecx, 151
        ja codec_LBB21_5
        mov edx, ecx
        lea rcx, [koi8_ru_page04]
        jmp codec_LBB21_11
codec_LBB21_5:
        lea ecx, [rdx - 8728]
        cmp ecx, 79
        ja codec_LBB21_7
        mov edx, ecx
        lea rcx, [koi8_ru_page22]
        jmp codec_LBB21_11
codec_LBB21_7:
        mov ecx, edx
        and ecx, -8
        cmp ecx, 8992
        jne codec_LBB21_9
        add edx, -8992
        lea rcx, [koi8_ru_page23]
        jmp codec_LBB21_11
codec_LBB21_9:
        add edx, -9472
        cmp edx, 167
        ja codec_LBB21_13
        mov edx, edx
        lea rcx, [koi8_ru_page25]
codec_LBB21_11:
        add rcx, rdx
        mov dl, byte[rcx]
        test dl, dl
        je codec_LBB21_13
codec_LBB21_12:
        mov byte[rsi], dl
        push 1
        pop rax
codec_LBB21_13:
        pop rbp
        ret
utf8_wctomb:
        push rbp
        mov rbp, rsp
        cmp edx, 128
        jae codec_LBB22_2
        push 1
        jmp codec_LBB22_12
codec_LBB22_2:
        cmp edx, 2048
        jae codec_LBB22_4
        push 2
        jmp codec_LBB22_12
codec_LBB22_4:
        cmp edx, 65536
        jae codec_LBB22_6
        push 3
        jmp codec_LBB22_12
codec_LBB22_6:
        cmp edx, 2097152
        jae codec_LBB22_8
        push 4
        jmp codec_LBB22_12
codec_LBB22_8:
        cmp edx, 67108864
        jae codec_LBB22_10
        push 5
        jmp codec_LBB22_12
codec_LBB22_10:
        test edx, edx
        js codec_LBB22_27
        push 6
codec_LBB22_12:
        pop rax
        cmp ecx, eax
        jge codec_LBB22_15
        push -2
codec_LBB22_28:
        pop rax
        jmp codec_LBB22_26
codec_LBB22_15:
        cmp eax, 1
        je codec_LBB22_25
        cmp eax, 2
        je codec_LBB22_24
        cmp eax, 3
        je codec_LBB22_23
        cmp eax, 4
        je codec_LBB22_22
        cmp eax, 5
        je codec_LBB22_21
        mov ecx, edx
        and cl, 63
        or cl, -128
        mov byte[rsi + 5], cl
        shr edx, 6
        or edx, 67108864
codec_LBB22_21:
        mov ecx, edx
        and cl, 63
        or cl, -128
        mov byte[rsi + 4], cl
        shr edx, 6
        or edx, 2097152
codec_LBB22_22:
        mov ecx, edx
        and cl, 63
        or cl, -128
        mov byte[rsi + 3], cl
        shr edx, 6
        or edx, 65536
codec_LBB22_23:
        mov ecx, edx
        and cl, 63
        or cl, -128
        mov byte[rsi + 2], cl
        shr edx, 6
        or edx, 2048
codec_LBB22_24:
        mov ecx, edx
        and cl, 63
        or cl, -128
        mov byte[rsi + 1], cl
        shr edx, 6
        or edx, 192
codec_LBB22_25:
        mov byte[rsi], dl
codec_LBB22_26:
        pop rbp
        ret
codec_LBB22_27:
        push -1
        jmp codec_LBB22_28
utf16le_wctomb:
        push rbp
        mov rbp, rsp
        mov edi, edx
        and edi, -2048
        push -1
        pop rax
        cmp edi, 55296
        je codec_LBB23_10
        cmp edx, 65535
        ja codec_LBB23_4
        cmp ecx, 2
        jl codec_LBB23_9
        mov byte[rsi], dl
        shr edx, 8
        push 2
        pop rax
        push 1
        jmp codec_LBB23_7
codec_LBB23_4:
        cmp edx, 1114111
        ja codec_LBB23_10
        cmp ecx, 4
        jl codec_LBB23_9
        lea eax, [rdx - 65536]
        shr eax, 10
        lea ecx, [rax + 55296]
        mov byte[rsi], al
        mov byte[rsi + 1], ch
        mov byte[rsi + 2], dl
        shr edx, 8
        and dl, 3
        or dl, -36
        push 4
        pop rax
        push 3
codec_LBB23_7:
        pop rcx
        mov byte[rsi + rcx], dl
        jmp codec_LBB23_10
codec_LBB23_9:
        push -2
        pop rax
codec_LBB23_10:
        pop rbp
        ret
codec_L_str:
        db 67,80,56,54,54,0
codec_L_str_1:
        db 67,80,49,50,53,49,0
codec_L_str_2:
        db 67,80,49,50,53,50,0
codec_L_str_3:
        db 75,79,73,56,45,82,85,0
codec_L_str_4:
        db 73,83,79,56,56,53,57,45,53,0
codec_L_str_5:
        db 85,84,70,45,56,0
codec_L_str_6:
        db 85,84,70,45,49,54,76,69,0
codec_L_str_7:
        db 75,79,73,56,45,82,0
codec_L_str_8:
        db 73,83,79,56,56,53,57,45,49,0
        align 16
koi8_r_2uni:
        dw 9472
        dw 9474
        dw 9484
        dw 9488
        dw 9492
        dw 9496
        dw 9500
        dw 9508
        dw 9516
        dw 9524
        dw 9532
        dw 9600
        dw 9604
        dw 9608
        dw 9612
        dw 9616
        dw 9617
        dw 9618
        dw 9619
        dw 8992
        dw 9632
        dw 8729
        dw 8730
        dw 8776
        dw 8804
        dw 8805
        dw 160
        dw 8993
        dw 176
        dw 178
        dw 183
        dw 247
        dw 9552
        dw 9553
        dw 9554
        dw 1105
        dw 9555
        dw 9556
        dw 9557
        dw 9558
        dw 9559
        dw 9560
        dw 9561
        dw 9562
        dw 9563
        dw 9564
        dw 9565
        dw 9566
        dw 9567
        dw 9568
        dw 9569
        dw 1025
        dw 9570
        dw 9571
        dw 9572
        dw 9573
        dw 9574
        dw 9575
        dw 9576
        dw 9577
        dw 9578
        dw 9579
        dw 9580
        dw 169
        dw 1102
        dw 1072
        dw 1073
        dw 1094
        dw 1076
        dw 1077
        dw 1092
        dw 1075
        dw 1093
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 1103
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1078
        dw 1074
        dw 1100
        dw 1099
        dw 1079
        dw 1096
        dw 1101
        dw 1097
        dw 1095
        dw 1098
        dw 1070
        dw 1040
        dw 1041
        dw 1062
        dw 1044
        dw 1045
        dw 1060
        dw 1043
        dw 1061
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1071
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1046
        dw 1042
        dw 1068
        dw 1067
        dw 1047
        dw 1064
        dw 1069
        dw 1065
        dw 1063
        dw 1066
        align 16
cp866_2uni:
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
        align 16
cp1251_2uni:
        dw 1026
        dw 1027
        dw 8218
        dw 1107
        dw 8222
        dw 8230
        dw 8224
        dw 8225
        dw 8364
        dw 8240
        dw 1033
        dw 8249
        dw 1034
        dw 1036
        dw 1035
        dw 1039
        dw 1106
        dw 8216
        dw 8217
        dw 8220
        dw 8221
        dw 8226
        dw 8211
        dw 8212
        dw 65533
        dw 8482
        dw 1113
        dw 8250
        dw 1114
        dw 1116
        dw 1115
        dw 1119
        dw 160
        dw 1038
        dw 1118
        dw 1032
        dw 164
        dw 1168
        dw 166
        dw 167
        dw 1025
        dw 169
        dw 1028
        dw 171
        dw 172
        dw 173
        dw 174
        dw 1031
        dw 176
        dw 177
        dw 1030
        dw 1110
        dw 1169
        dw 181
        dw 182
        dw 183
        dw 1105
        dw 8470
        dw 1108
        dw 187
        dw 1112
        dw 1029
        dw 1109
        dw 1111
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
        align 16
cp1252_2uni:
        dw 8364
        dw 65533
        dw 8218
        dw 402
        dw 8222
        dw 8230
        dw 8224
        dw 8225
        dw 710
        dw 8240
        dw 352
        dw 8249
        dw 338
        dw 65533
        dw 381
        dw 65533
        dw 65533
        dw 8216
        dw 8217
        dw 8220
        dw 8221
        dw 8226
        dw 8211
        dw 8212
        dw 732
        dw 8482
        dw 353
        dw 8250
        dw 339
        dw 65533
        dw 382
        dw 376
        align 16
iso8859_5_2uni:
        dw 160
        dw 1025
        dw 1026
        dw 1027
        dw 1028
        dw 1029
        dw 1030
        dw 1031
        dw 1032
        dw 1033
        dw 1034
        dw 1035
        dw 1036
        dw 173
        dw 1038
        dw 1039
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
        dw 8470
        dw 1105
        dw 1106
        dw 1107
        dw 1108
        dw 1109
        dw 1110
        dw 1111
        dw 1112
        dw 1113
        dw 1114
        dw 1115
        dw 1116
        dw 167
        dw 1118
        dw 1119
        align 16
koi8_ru_2uni:
        dw 9472
        dw 9474
        dw 9484
        dw 9488
        dw 9492
        dw 9496
        dw 9500
        dw 9508
        dw 9516
        dw 9524
        dw 9532
        dw 9600
        dw 9604
        dw 9608
        dw 9612
        dw 9616
        dw 9617
        dw 9618
        dw 9619
        dw 8992
        dw 9632
        dw 8729
        dw 8730
        dw 8776
        dw 8804
        dw 8805
        dw 160
        dw 8993
        dw 176
        dw 178
        dw 183
        dw 247
        dw 9552
        dw 9553
        dw 9554
        dw 1105
        dw 1108
        dw 9556
        dw 1110
        dw 1111
        dw 9559
        dw 9560
        dw 9561
        dw 9562
        dw 9563
        dw 1169
        dw 1118
        dw 9566
        dw 9567
        dw 9568
        dw 9569
        dw 1025
        dw 1028
        dw 9571
        dw 1030
        dw 1031
        dw 9574
        dw 9575
        dw 9576
        dw 9577
        dw 9578
        dw 1168
        dw 1038
        dw 169
        dw 1102
        dw 1072
        dw 1073
        dw 1094
        dw 1076
        dw 1077
        dw 1092
        dw 1075
        dw 1093
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 1103
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1078
        dw 1074
        dw 1100
        dw 1099
        dw 1079
        dw 1096
        dw 1101
        dw 1097
        dw 1095
        dw 1098
        dw 1070
        dw 1040
        dw 1041
        dw 1062
        dw 1044
        dw 1045
        dw 1060
        dw 1043
        dw 1061
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1071
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1046
        dw 1042
        dw 1068
        dw 1067
        dw 1047
        dw 1064
        dw 1069
        dw 1065
        dw 1063
        dw 1066
        align 16
koi8_r_page04:
        db 0,179,0,0,0,0,0,0,0,0,0,0,0,0,0,0,225,226,247,231,228,229,246,250,233,234,235,236,237,238,239,240,242,243,244,245,230,232,227,254,251,253,255,249,248,252,224,241,193,194,215,199,196,197,214,218,201,202,203,204,205,206,207,208,210,211,212,213,198,200,195,222,219,221,223,217,216,220,192,209,0,163,0,0,0,0,0,0
        align 16
koi8_r_page25:
        db 128,0,129,0,0,0,0,0,0,0,0,0,130,0,0,0,131,0,0,0,132,0,0,0,133,0,0,0,134,0,0,0,0,0,0,0,135,0,0,0,0,0,0,0,136,0,0,0,0,0,0,0,137,0,0,0,0,0,0,0,138,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,160,161,162,164,165,166,167,168,169,170,171,172,173,174,175,176,177,178,180,181,182,183,184,185,186,187,188,189,190,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,139,0,0,0,140,0,0,0,141,0,0,0,142,0,0,0,143,144,145,146,0,0,0,0,0,0,0,0,0,0,0,0,148,0,0,0,0,0,0,0
        align 16
cp866_page00:
        db 255,0,0,0,253,0,0,0,0,0,0,0,0,0,0,0,248,0,0,0,0,0,0,250
        align 16
cp866_page04:
        db 0,240,0,0,242,0,73,244,0,0,0,0,0,0,246,0,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239,0,241,0,0,243,0,105,245,0,0,0,0,0,0,247,0
cp866_page20:
        db 45,45,18,18,18,18
cp866_page22:
        db 0,249,251,0,0,0,0,0
        align 16
cp866_page25:
        db 196,0,179,0,0,0,0,0,0,0,0,0,218,0,0,0,191,0,0,0,192,0,0,0,217,0,0,0,195,0,0,0,0,0,0,0,180,0,0,0,0,0,0,0,194,0,0,0,0,0,0,0,193,0,0,0,0,0,0,0,197,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,205,186,213,214,201,184,183,187,212,211,200,190,189,188,198,199,204,181,182,185,209,210,203,207,208,202,216,215,206,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,223,0,0,0,220,0,0,0,219,0,0,0,221,0,0,0,222,176,177,178,0,0,0,0,0,0,0,0,0,0,0,0,254,0,0,0,0,0,0,0
        align 16
cp1251_page00:
        db 160,0,0,0,164,0,166,167,0,169,0,171,172,173,174,0,176,177,0,0,0,181,182,183,0,0,0,187,0,0,0,0
        align 16
cp1251_page04:
        db 0,168,128,129,170,189,178,175,163,138,140,142,141,0,161,143,192,193,194,195,196,197,198,199,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239,240,241,242,243,244,245,246,247,248,249,250,251,252,253,254,255,0,184,144,131,186,190,179,191,188,154,156,158,157,0,162,159,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,165,180,0,0,0,0,0,0
        align 16
cp1252_page01:
        db 0,0,140,156,0,0,0,0,0,0,0,0,0,0,0,0,138,154,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,159,0,0,0,0,142,158,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,131,0,0,0,0,0
        align 16
cp1252_page02:
        db 0,0,0,0,0,0,136,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,152,0,0,0
        align 16
cp1252_page20:
        db 0,0,0,150,151,0,0,0,145,146,130,0,147,148,132,0,134,135,149,0,0,0,133,0,0,0,0,0,0,0,0,0,137,0,0,0,0,0,0,0,0,139,155,0,0,0,0,0
        align 16
iso8859_5_page00:
        db 160,0,0,0,0,0,0,253,0,0,0,0,0,173,0,0
        align 16
iso8859_5_page04:
        db 0,161,162,163,164,165,166,167,168,169,170,171,172,0,174,175,176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,192,193,194,195,196,197,198,199,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239,0,241,242,243,244,245,246,247,248,249,250,251,252,0,254,255
        align 16
koi8_ru_page00:
        db 154,0,0,0,0,0,0,0,0,191,0,0,0,0,0,0,156,0,157,0,0,0,0,158,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,159
        align 16
koi8_ru_page04:
        db 0,179,0,0,180,0,182,183,0,0,0,0,0,0,190,0,225,226,247,231,228,229,246,250,233,234,235,236,237,238,239,240,242,243,244,245,230,232,227,254,251,253,255,249,248,252,224,241,193,194,215,199,196,197,214,218,201,202,203,204,205,206,207,208,210,211,212,213,198,200,195,222,219,221,223,217,216,220,192,209,0,163,0,0,164,0,166,167,0,0,0,0,0,0,174,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,189,173,0,0,0,0,0,0
        align 16
koi8_ru_page22:
        db 0,149,150,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,151,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,152,153,0,0
koi8_ru_page23:
        db 147,155,0,0,0,0,0,0
        align 16
koi8_ru_page25:
        db 128,0,129,0,0,0,0,0,0,0,0,0,130,0,0,0,131,0,0,0,132,0,0,0,133,0,0,0,134,0,0,0,0,0,0,0,135,0,0,0,0,0,0,0,136,0,0,0,0,0,0,0,137,0,0,0,0,0,0,0,138,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,160,161,162,0,165,0,0,168,169,170,171,172,0,0,175,176,177,178,0,181,0,0,184,185,186,187,188,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,139,0,0,0,140,0,0,0,141,0,0,0,142,0,0,0,143,144,145,146,0,0,0,0,0,0,0,0,0,0,0,0,148,0,0,0,0,0,0,0
