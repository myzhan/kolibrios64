; Generated native x86-64 assembly.
viewer_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov dword[size], 64
        lea rdi, [title]
        call caption
        lea rdx, [ttview_L_str_1]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[library], rax
        test rax, rax
        js ttview_LBB0_14
        lea rcx, [ttview_L_str_2]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call native_call
        test rax, rax
        jle ttview_LBB0_14
        mov qword[START], rax
        mov rdx, qword[library]
        lea rcx, [ttview_L_str_3]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle ttview_LBB0_14
        mov qword[version], rax
        mov rdx, qword[library]
        lea rcx, [ttview_L_str_4]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle ttview_LBB0_14
        mov qword[version_min], rax
        mov rdx, qword[library]
        lea rcx, [ttview_L_str_5]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle ttview_LBB0_14
        mov qword[truetype], rax
        mov rdx, qword[library]
        lea rcx, [ttview_L_str_6]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle ttview_LBB0_14
        mov qword[get_length], rax
        mov rdx, qword[library]
        lea rcx, [ttview_L_str_7]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle ttview_LBB0_14
        mov qword[get_width], rax
        mov rdx, qword[library]
        lea rcx, [ttview_L_str_8]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle ttview_LBB0_14
        mov qword[text_out], rax
        mov rdx, qword[library]
        lea rcx, [ttview_L_str_9]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle ttview_LBB0_14
        mov qword[text_out_mem], rax
        mov rdx, qword[library]
        lea rcx, [ttview_L_str_10]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle ttview_LBB0_14
        mov qword[init_font], rax
        mov rdx, qword[library]
        lea rcx, [ttview_L_str_11]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle ttview_LBB0_14
        mov qword[free_picture], rax
        call qword[START]
        test eax, eax
        je ttview_LBB0_14
        call qword[version]
        cmp eax, 1
        jne ttview_LBB0_14
        call qword[version_min]
        test eax, eax
        je ttview_LBB0_19
ttview_LBB0_14:
        lea rax, [ttview_L_str]
        mov qword[message], rax
        call draw
        push 15
        pop rdi
        push 17
        pop rsi
        push -1
        pop rdx
ttview_LBB0_15:
        xor ecx, ecx
        xor r8d, r8d
        call native_call
ttview_LBB0_16:
        mov rdx, qword[library]
        test rdx, rdx
        js ttview_LBB0_18
        push 10
        pop rdi
        push 25
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
ttview_LBB0_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ttview_LBB0_19:
        cmp byte[rbx], 0
        lea rdi, [istok]
        cmovne rdi, rbx
        call open_file
        lea r15, [left]
        lea r13, [width]
ttview_LBB0_20:
        call draw
        mov esi, 2067
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov rax, -9223372036854775792
        test r12, rax
        lea rbx, [sample]
        jne ttview_LBB0_55
        test r12b, 1
        je ttview_LBB0_45
        call key_event
        mov edi, eax
        shr edi, 8
        cmp edi, 1
        je ttview_LBB0_55
        lea ecx, [rdi - 59]
        cmp ecx, 1
        ja ttview_LBB0_25
        add edi, -58
        jmp ttview_LBB0_30
ttview_LBB0_25:
        cmp edi, 28
        je ttview_LBB0_32
        cmp edi, 336
        je ttview_LBB0_31
        cmp edi, 328
        je ttview_LBB0_31
        cmp edi, 61
        jne ttview_LBB0_33
        xor edi, edi
        jmp ttview_LBB0_30
ttview_LBB0_31:
        xor eax, eax
        cmp edi, 328
        sete al
        add eax, 3
        mov edi, eax
        jmp ttview_LBB0_30
ttview_LBB0_32:
        push 5
        pop rdi
ttview_LBB0_30:
        call action
ttview_LBB0_45:
        test r12b, 2
        je ttview_LBB0_20
        call click_event
        lea ecx, [rax - 393216]
        cmp ecx, 1572863
        ja ttview_LBB0_20
        movzx ebx, ax
        xor r14d, r14d
        xor r12d, r12d
ttview_LBB0_48:
        cmp r12, 6
        je ttview_LBB0_20
        mov eax, ebx
        sub eax, dword[r14 + r15]
        cmp eax, dword[r14 + r13]
        jae ttview_LBB0_51
        mov edi, r12d
        call action
ttview_LBB0_51:
        inc r12
        add r14, 4
        jmp ttview_LBB0_48
ttview_LBB0_33:
        cmp edi, 14
        sete dl
        mov ecx, dword[length]
        test ecx, ecx
        setne sil
        and sil, dl
        cmp sil, 1
        jne ttview_LBB0_37
        mov eax, ecx
        mov esi, ecx
        dec esi
        mov edx, esi
        sar edx, 31
        and edx, esi
        dec rax
ttview_LBB0_35:
        dec ecx
        test ecx, ecx
        jle ttview_LBB0_43
        mov esi, eax
        and esi, 2147483647
        dec rax
        cmp byte[rsi + rbx], -64
        jl ttview_LBB0_35
        jmp ttview_LBB0_44
ttview_LBB0_37:
        movzx eax, al
        cmp eax, 32
        setb dl
        cmp eax, 127
        sete sil
        or sil, dl
        jne ttview_LBB0_45
        cmp eax, 128
        jb ttview_LBB0_40
        add eax, -128
        lea rdx, [keyboard_chars]
        movzx eax, word[rdx + 2*rax]
ttview_LBB0_40:
        cmp eax, 2048
        push 3
        pop rdx
        sbb edx, 0
        cmp eax, 127
        push 1
        pop rsi
        cmovbe edx, esi
        lea esi, [rdx + rcx]
        cmp esi, 95
        jg ttview_LBB0_45
        cmp edx, 3
        jne ttview_LBB0_52
        movsxd rdx, ecx
        mov esi, eax
        shr esi, 12
        or sil, -32
        inc ecx
        mov byte[rdx + rbx], sil
        jmp ttview_LBB0_53
ttview_LBB0_43:
        mov ecx, edx
ttview_LBB0_44:
        mov dword[length], ecx
        movsxd rax, ecx
        mov byte[rax + rbx], 0
        jmp ttview_LBB0_45
ttview_LBB0_52:
        cmp eax, 128
        jb ttview_LBB0_54
ttview_LBB0_53:
        lea edx, [rax - 128]
        mov esi, 1920
        cmp edx, esi
        mov edx, 1920
        mov esi, 192
        cmovb edx, esi
        mov esi, eax
        shr esi, 6
        and esi, 63
        or esi, edx
        movsxd rdx, ecx
        inc ecx
        mov byte[rdx + rbx], sil
ttview_LBB0_54:
        mov edx, eax
        and dl, 63
        or dl, -128
        cmp eax, 127
        movzx edx, dl
        cmovbe edx, eax
        lea eax, [rcx + 1]
        mov dword[length], eax
        movsxd rcx, ecx
        mov byte[rcx + rbx], dl
        cdqe
        mov byte[rax + rbx], 0
        mov byte[edited], 1
        jmp ttview_LBB0_45
ttview_LBB0_55:
        mov rdx, qword[source]
        test rdx, rdx
        je ttview_LBB0_16
        push 10
        pop rdi
        push 49
        pop rsi
        jmp ttview_LBB0_15
caption:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        lea rax, [rdi + 1]
ttview_LBB1_1:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je ttview_LBB1_7
        test ecx, ecx
        je ttview_LBB1_3
        jmp ttview_LBB1_8
ttview_LBB1_7:
        mov rdx, rax
ttview_LBB1_8:
        inc rax
        jmp ttview_LBB1_1
ttview_LBB1_3:
        xor eax, eax
ttview_LBB1_4:
        lea rcx, [rax + 1]
        cmp byte[rdx + rax], 0
        je ttview_LBB1_6
        cmp rax, 60
        mov rax, rcx
        jb ttview_LBB1_4
ttview_LBB1_6:
        dec rcx
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor edi, edi
        xor esi, esi
        mov edx, 720
        mov ecx, 490
        mov r8d, 16777215
        call box
        push 36
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 720
        mov r8d, 14936558
        call box
        lea rsi, [ttview_L_str_12]
        xor edi, edi
        call button
        lea rsi, [ttview_L_str_13]
        push 1
        pop rdi
        call button
        lea rsi, [ttview_L_str_14]
        push 2
        pop rdi
        call button
        lea rsi, [ttview_L_str_15]
        push 3
        pop rdi
        call button
        lea rsi, [ttview_L_str_16]
        push 4
        pop rdi
        call button
        lea rsi, [ttview_L_str_17]
        push 5
        pop rdi
        call button
        mov edx, dword[size]
        push 14
        pop rbx
        mov edi, 465
        mov esi, ebx
        call number
        lea rdx, [ttview_L_str_18]
        mov r13d, 1847361
        mov edi, 488
        mov esi, ebx
        mov ecx, 1847361
        call small
        push 28
        pop rcx
        xor edi, edi
        mov esi, 462
        mov edx, 720
        mov r8d, 14936558
        call box
        cmp qword[source], 0
        je ttview_LBB2_3
        lea rax, [sample]
        cmp byte[edited], 0
        lea rbx, [example]
        cmovne rbx, rax
        mov esi, dword[size]
        push 39
        pop rdi
        mov rdx, rbx
        mov ecx, 23195
        call line
        push 18
        pop r15
        push 1
        pop r14
        mov edi, r15d
        mov esi, 150
        mov edx, 684
        mov ecx, r14d
        mov r8d, 14936558
        call box
        lea rdx, [ttview_L_str_19]
        push 44
        pop r12
        mov edi, 159
        mov esi, r12d
        mov ecx, 1847361
        call line
        lea rdx, [ttview_L_str_20]
        mov edi, 206
        mov esi, r12d
        mov ecx, 1847361
        call line
        lea rdx, [ttview_L_str_21]
        push 42
        pop rsi
        mov edi, 257
        mov ecx, 1847361
        call line
        lea rdx, [ttview_L_str_22]
        push 38
        pop r12
        mov edi, 311
        mov esi, r12d
        mov ecx, 1847361
        call line
        lea rdx, [ttview_L_str_23]
        mov edi, 357
        mov esi, r12d
        mov ecx, 1847361
        call line
        mov edi, r15d
        mov esi, 407
        mov edx, 684
        mov ecx, r14d
        mov r8d, 14936558
        call box
        mov edx, dword[size]
        lea rsi, [face]
        mov rdi, rbx
        call qword[get_width]
        test eax, eax
        js ttview_LBB2_3
        mov ebx, eax
        lea rdx, [ttview_L_str_24]
        mov edi, 556
        mov esi, 472
        mov ecx, 1847361
        call small
        mov edi, 640
        mov esi, 472
        mov edx, ebx
        call number
        lea rdx, [ttview_L_str_18]
        mov edi, 682
        mov esi, 472
        mov ecx, 1847361
        call small
ttview_LBB2_3:
        mov rax, qword[message]
        test rax, rax
        lea rdx, [ttview_L_str_25]
        cmovne rdx, rax
        mov ecx, 11534336
        cmove ecx, r13d
        push 14
        pop rdi
        mov esi, 472
        call small
        mov edi, 720
        mov esi, 490
        call present
        cmp qword[source], 0
        je ttview_LBB2_5
        mov dword[rsp], 418
        lea rdi, [ttview_L_str_26]
        lea rsi, [face]
        push 32
        pop rdx
        push 18
        pop r9
        mov ecx, 23195
        mov r8d, 16777215
        call qword[text_out]
ttview_LBB2_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
open_file:
        test rdi, rdi
        je ttview_LBB3_9
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 80
        mov rbx, rdi
        lea rsi, [rbp - 24]
        and qword[rsi], 0
        call load_font
        test rax, rax
        je ttview_LBB3_2
        mov r14, rax
        mov rdx, qword[rbp - 24]
        lea rdi, [rbp - 88]
        mov rsi, rax
        call qword[init_font]
        test eax, eax
        je ttview_LBB3_4
        mov rdx, qword[source]
        test rdx, rdx
        je ttview_LBB3_7
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
ttview_LBB3_7:
        mov qword[source], r14
        movups xmm0, dqword[rbp - 88]
        movups xmm1, dqword[rbp - 72]
        movups xmm2, dqword[rbp - 56]
        movups xmm3, dqword[rbp - 40]
        movups dqword[face], xmm0
        movups dqword[face+16], xmm1
        movups dqword[face+32], xmm2
        movups dqword[face+48], xmm3
        mov rdi, rbx
        call caption
        xor eax, eax
        jmp ttview_LBB3_8
ttview_LBB3_2:
        lea rax, [ttview_L_str_28]
        jmp ttview_LBB3_8
ttview_LBB3_4:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rax, [ttview_L_str_29]
ttview_LBB3_8:
        mov qword[message], rax
        add rsp, 80
        pop rbx
        pop r14
        pop rbp
ttview_LBB3_9:
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        movsxd rax, edi
        movsxd rdx, edx
        imul edi, esi, 720
        add edi, eax
        lea r9, [frame]
ttview_LBB4_1:
        mov r10d, edi
        mov r11, rax
        cmp esi, ecx
        jae ttview_LBB4_5
        jmp ttview_LBB4_2
ttview_LBB4_4:
        movsxd r10, r10d
        mov dword[r9 + 4*r10], r8d
        inc r11
        inc r10d
ttview_LBB4_2:
        cmp r11, rdx
        jl ttview_LBB4_4
        inc esi
        add edi, 720
        jmp ttview_LBB4_1
ttview_LBB4_5:
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov eax, edi
        lea rcx, [left]
        mov r14d, dword[rcx + 4*rax]
        lea rcx, [width]
        mov r15d, dword[rcx + 4*rax]
        push 6
        pop rsi
        push 24
        pop rcx
        mov edi, r14d
        mov edx, r15d
        mov r8d, 10137277
        call box
        lea edi, [r14 + 1]
        add r15d, -2
        push 7
        pop rsi
        push 22
        pop rcx
        mov edx, r15d
        mov r8d, 16777215
        call box
        add r14d, 8
        push 14
        pop rsi
        mov edi, r14d
        mov rdx, rbx
        mov ecx, 1847361
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp small
number:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov ecx, edx
        mov byte[rbp - 1], 0
        push 10
        pop r8
        mov r9d, r8d
ttview_LBB6_1:
        mov eax, ecx
        cdq
        idiv r8d
        add dl, 48
        movsxd r10, r9d
        mov byte[rbp + r10 - 12], dl
        add ecx, 9
        lea r9d, [r10 - 1]
        cmp ecx, 18
        mov ecx, eax
        ja ttview_LBB6_1
        lea rdx, [r10 + rbp]
        add rdx, -12
        mov ecx, 23195
        call small
        add rsp, 16
        pop rbp
        ret
small:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdx
        mov r12d, esi
        mov r15d, edi
        call glyphs
        imul ecx, r12d, 720
        add ecx, r15d
        lea rdx, [frame]
ttview_LBB7_1:
        movzx esi, byte[r14]
        test rsi, rsi
        je ttview_LBB7_11
        cmp r15d, 714
        jg ttview_LBB7_11
        lea rsi, [rsi + 8*rsi]
        add rsi, rax
        mov rdi, rcx
        xor r8d, r8d
ttview_LBB7_4:
        cmp r8, 9
        je ttview_LBB7_12
        xor r9d, r9d
ttview_LBB7_6:
        cmp r9, 6
        je ttview_LBB7_7
        movzx r10d, byte[rsi + r8]
        bt r10d, r9d
        jae ttview_LBB7_10
        lea r10d, [rdi + r9]
        movsxd r10, r10d
        mov dword[rdx + 4*r10], ebx
ttview_LBB7_10:
        inc r9
        jmp ttview_LBB7_6
ttview_LBB7_7:
        inc r8
        add rdi, 720
        jmp ttview_LBB7_4
ttview_LBB7_12:
        inc r14
        add r15d, 6
        add rcx, 6
        jmp ttview_LBB7_1
ttview_LBB7_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov r15d, ecx
        mov r12, rdx
        mov r13d, esi
        mov dword[rbp - 44], edi
        cmp ecx, 1847361
        setne al
        cmp esi, 13
        setl cl
        or cl, al
        jne ttview_LBB8_1
        lea r14, [face]
ttview_LBB8_3:
        mov rdi, r12
        mov rsi, r14
        mov edx, r13d
        call qword[get_width]
        cmp eax, 687
        jl ttview_LBB8_1
        lea ebx, [r13 - 2]
        cmp r13d, 14
        mov r13d, ebx
        jg ttview_LBB8_3
        jmp ttview_LBB8_5
ttview_LBB8_1:
        mov ebx, r13d
ttview_LBB8_5:
        lea rsi, [face]
        mov rdi, r12
        mov edx, ebx
        mov ecx, 686
        call qword[get_length]
        cmp eax, 191
        ja ttview_LBB8_18
        mov eax, eax
        xor ecx, ecx
ttview_LBB8_7:
        cmp rax, rcx
        je ttview_LBB8_8
        mov dl, byte[r12 + rcx]
        mov byte[rbp + rcx - 240], dl
        inc rcx
        jmp ttview_LBB8_7
ttview_LBB8_8:
        mov byte[rbp + rax - 240], 0
        lea rsi, [face]
        lea rdi, [rbp - 240]
        mov edx, ebx
        mov ecx, r15d
        mov r8d, 16777215
        call qword[text_out_mem]
        test rax, rax
        je ttview_LBB8_17
        xor ecx, ecx
        test ebx, ebx
        cmovle ebx, ecx
        mov edx, dword[rbp - 44]
        imul rdx, rdx, 720
        add rdx, 18
        lea rsi, [frame]
ttview_LBB8_10:
        cmp ecx, ebx
        je ttview_LBB8_15
        xor edi, edi
ttview_LBB8_12:
        movsxd r8, dword[rax]
        cmp rdi, r8
        jge ttview_LBB8_13
        imul r8d, ecx
        add r8d, edi
        lea r8d, [r8 + 2*r8]
        movsxd r8, r8d
        movzx r9d, word[rax + r8 + 8]
        movzx r8d, byte[rax + r8 + 10]
        shl r8d, 16
        or r8d, r9d
        lea r9d, [rdx + rdi]
        movsxd r9, r9d
        mov dword[rsi + 4*r9], r8d
        inc rdi
        jmp ttview_LBB8_12
ttview_LBB8_13:
        inc ecx
        add rdx, 720
        jmp ttview_LBB8_10
ttview_LBB8_15:
        mov rdi, rax
        call qword[free_picture]
        jmp ttview_LBB8_18
ttview_LBB8_17:
        lea rax, [ttview_L_str_27]
        mov qword[message], rax
ttview_LBB8_18:
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
action:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp edi, 2
        je ttview_LBB9_5
        cmp ebx, 1
        je ttview_LBB9_4
        test ebx, ebx
        jne ttview_LBB9_7
        call choose_font
        mov rdi, rax
        jmp ttview_LBB9_6
ttview_LBB9_4:
        lea rdi, [istok]
        jmp ttview_LBB9_6
ttview_LBB9_5:
        lea rdi, [droid]
ttview_LBB9_6:
        call open_file
ttview_LBB9_7:
        cmp ebx, 3
        sete cl
        mov eax, dword[size]
        cmp eax, 13
        setge dl
        and dl, cl
        cmp dl, 1
        jne ttview_LBB9_10
        add eax, -4
        jmp ttview_LBB9_9
ttview_LBB9_10:
        cmp ebx, 4
        sete cl
        cmp eax, 108
        setl dl
        and dl, cl
        cmp dl, 1
        jne ttview_LBB9_12
        add eax, 4
ttview_LBB9_9:
        mov dword[size], eax
ttview_LBB9_14:
        add rsp, 8
        pop rbx
        pop rbp
        ret
ttview_LBB9_12:
        cmp ebx, 5
        jne ttview_LBB9_14
        and dword[length], 0
        mov dword[size], 64
        xor eax, eax
        mov byte[edited], al
        mov byte[sample], al
        and qword[message], 0
        jmp ttview_LBB9_14
        align 16
title:
        db 84,114,117,101,84,121,112,101,32,118,105,101,119,101,114,0
ttview_L_str:
        db 67,97,110,110,111,116,32,108,111,97,100,32,47,76,73,66,47,84,82,85,69,84,89,80,69,46,75,54,52,0
        align 16
istok:
        db 47,70,79,78,84,83,47,73,83,84,79,75,87,69,66,46,84,84,70,0
ttview_L_str_1:
        db 47,76,73,66,47,84,82,85,69,84,89,80,69,46,75,54,52,0
ttview_L_str_2:
        db 83,84,65,82,84,0
ttview_L_str_3:
        db 118,101,114,115,105,111,110,0
ttview_L_str_4:
        db 118,101,114,115,105,111,110,95,109,105,110,0
ttview_L_str_5:
        db 116,114,117,101,116,121,112,101,0
ttview_L_str_6:
        db 103,101,116,95,108,101,110,103,116,104,0
ttview_L_str_7:
        db 103,101,116,95,119,105,100,116,104,0
ttview_L_str_8:
        db 116,101,120,116,95,111,117,116,0
ttview_L_str_9:
        db 116,101,120,116,95,111,117,116,95,109,101,109,0
ttview_L_str_10:
        db 105,110,105,116,95,102,111,110,116,0
ttview_L_str_11:
        db 102,114,101,101,95,112,105,99,116,117,114,101,0
ttview_L_str_12:
        db 79,112,101,110,32,40,70,51,41,0
ttview_L_str_13:
        db 73,115,116,111,107,32,87,101,98,32,40,70,49,41,0
ttview_L_str_14:
        db 68,114,111,105,100,32,83,97,110,115,32,77,111,110,111,32,40,70,50,41,0
ttview_L_str_15:
        db 65,45,0
ttview_L_str_16:
        db 65,43,0
ttview_L_str_17:
        db 82,101,115,101,116,32,115,97,109,112,108,101,32,40,69,110,116,101,114,41,0
ttview_L_str_18:
        db 112,120,0
example:
        db 75,111,108,105,98,114,105,79,83,32,54,52,0
ttview_L_str_19:
        db 65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,0
ttview_L_str_20:
        db 97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,0
ttview_L_str_21:
        db 48,49,50,51,52,53,54,55,56,57,32,32,32,33,63,32,64,32,35,32,36,32,37,32,38,32,42,32,40,32,41,0
ttview_L_str_22:
        db 208,144,208,145,208,146,208,147,208,148,208,149,208,129,208,150,208,151,208,152,208,153,208,154,208,155,208,156,208,157,208,158,208,159,208,160,208,161,208,162,208,163,208,164,208,165,208,166,208,167,208,168,208,169,208,170,208,171,208,172,208,173,208,174,208,175,0
ttview_L_str_23:
        db 208,176,208,177,208,178,208,179,208,180,208,181,209,145,208,182,208,183,208,184,208,185,208,186,208,187,208,188,208,189,208,190,208,191,209,128,209,129,209,130,209,131,209,132,209,133,209,134,209,135,209,136,209,137,209,138,209,139,209,140,209,141,209,142,209,143,0
ttview_L_str_24:
        db 83,97,109,112,108,101,32,119,105,100,116,104,0
ttview_L_str_25:
        db 84,121,112,101,32,116,111,32,112,114,101,118,105,101,119,32,32,32,85,112,32,47,32,68,111,119,110,32,116,111,32,114,101,115,105,122,101,32,32,32,69,115,99,32,116,111,32,99,108,111,115,101,0
ttview_L_str_26:
        db 84,104,101,32,113,117,105,99,107,32,98,114,111,119,110,32,102,111,120,32,106,117,109,112,115,32,111,118,101,114,32,116,104,101,32,108,97,122,121,32,100,111,103,46,0
        align 16
left:
        dd 10
        dd 92
        dd 206
        dd 362
        dd 410
        dd 540
        align 16
width:
        dd 74
        dd 106
        dd 144
        dd 40
        dd 40
        dd 164
ttview_L_str_27:
        db 71,108,121,112,104,32,114,101,110,100,101,114,105,110,103,32,102,97,105,108,101,100,0
ttview_L_str_28:
        db 85,110,97,98,108,101,32,116,111,32,111,112,101,110,32,102,111,110,116,0
ttview_L_str_29:
        db 73,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,102,111,110,116,0
        align 16
droid:
        db 47,70,79,78,84,83,47,68,82,79,73,68,83,65,78,83,77,79,78,79,46,84,84,70,0
virtual at viewer_bss
        align 4
size:
        rb 4
        align 8
message:
        rb 8
        align 8
source:
        rb 8
        align 8
library:
        rb 8
        align 8
START:
        rb 8
        align 8
version:
        rb 8
        align 8
version_min:
        rb 8
        align 8
truetype:
        rb 8
        align 8
get_length:
        rb 8
        align 8
get_width:
        rb 8
        align 8
text_out:
        rb 8
        align 8
text_out_mem:
        rb 8
        align 8
init_font:
        rb 8
        align 8
free_picture:
        rb 8
        align 4
edited:
        rb 1
        align 16
sample:
        rb 96
        align 8
face:
        rb 64
        align 4
length:
        rb 4
end virtual
