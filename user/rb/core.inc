; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rdi
        call rb_pointer
        test rbx, rbx
        lea rcx, [cmm_L_str]
        cmovne rcx, rbx
        mov qword[rbp - 48], rcx
        mov dil, byte[rcx]
        cmp dil, 64
        jne cmm_LBB0_8
        mov rbx, rax
        inc rcx
        lea rdi, [rbp - 48]
        mov qword[rdi], rcx
        call _ZL10coordinatePPKc
        test eax, eax
        js cmm_LBB0_63
        mov r15d, eax
        mov rax, qword[rbp - 48]
        lea rcx, [rax + 1]
        mov qword[rbp - 48], rcx
        cmp byte[rax], 44
        jne cmm_LBB0_63
        lea rdi, [rbp - 48]
        call _ZL10coordinatePPKc
        test eax, eax
        js cmm_LBB0_63
        mov r8, rax
        mov rcx, qword[rbp - 48]
        movzx eax, byte[rcx]
        test al, -33
        jne cmm_LBB0_63
        dec rcx
cmm_LBB0_6:
        mov dil, byte[rcx + 1]
        inc rcx
        cmp dil, 32
        je cmm_LBB0_6
        mov qword[rbp - 48], rcx
        mov rax, rbx
        jmp cmm_LBB0_9
cmm_LBB0_8:
        movzx r15d, ax
        mov r8d, eax
        shr r8d, 16
cmm_LBB0_9:
        test dil, dil
        je cmm_LBB0_13
        mov dl, byte[rcx + 1]
        test dl, dl
        je cmm_LBB0_12
        cmp byte[rcx + 2], 0
        je cmm_LBB0_29
cmm_LBB0_12:
        or dword[_ZL4lang], -1
        jmp cmm_LBB0_63
cmm_LBB0_13:
        mov qword[rbp - 64], r8
        mov qword[rbp - 56], rax
        mov rax, qword[cmm_L__const__ZL8languagePKc_settings+8]
        lea rdi, [rbp - 96]
        mov qword[rdi + 8], rax
        mov rax, qword[cmm_L__const__ZL8languagePKc_settings]
        mov qword[rdi], rax
        lea rsi, [cmm_L_str_3]
        push 1
        pop rbx
        mov edx, ebx
        call _ZNK4_ini6GetIntEPKci
        xor ecx, ecx
        cmp eax, 6
        sete cl
        add ecx, ecx
        cmp eax, 4
        cmove ecx, ebx
cmm_LBB0_14:
        mov dword[_ZL4lang], ecx
cmm_LBB0_15:
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rbx, rax
        mov eax, 65535
        and ebx, eax
        call cmm_workarea
        mov r14, rax
        shr r14d, 16
        call cmm_workarea
        mov qword[rbp - 80], rax
        call cmm_workarea
        mov r12, rax
        shr r12, 32
        cmp r14d, r12d
        cmovle r14d, r12d
        cmp dword[_ZL4lang], 1
        mov eax, 133
        push 105
        pop r13
        cmove r13d, eax
        mov dword[_ZL5width], r13d
        cmp r13d, 129
        mov edx, 128
        cmovae edx, r13d
        mov eax, ebx
        sub eax, edx
        jb cmm_LBB0_63
        cmp r12d, 100
        ja cmm_LBB0_63
        mov ecx, 65535
        and ecx, dword[rbp - 80]
        inc ecx
        mov r9d, ecx
        sub ecx, r14d
        cmp ecx, 111
        jl cmm_LBB0_63
        lea ecx, [r15 + r13]
        mov rdi, r15
        xor r15d, r15d
        cmp ecx, ebx
        mov ecx, 0
        cmova ecx, r13d
        sub edi, ecx
        test edi, edi
        cmovle edi, r15d
        lea esi, [rdi + r13]
        mov ecx, ebx
        sub ecx, r13d
        cmp esi, ebx
        cmovbe ecx, edi
        mov r8, qword[rbp - 64]
        lea esi, [r8 + 111]
        lea edi, [r8 - 111]
        cmp esi, r9d
        cmovbe edi, r8d
        cmp edi, r14d
        cmovle edi, r14d
        lea esi, [rdi + 111]
        mov r8, qword[rbp - 80]
        add r8d, 65426
        cmp esi, r9d
        cmovbe r8d, edi
        lea esi, [rcx + rdx]
        cmp esi, ebx
        cmovbe eax, ecx
        sub ecx, eax
        mov dword[_ZL6offset], ecx
        mov dword[frame_w], edx
        mov dword[frame_h], 111
        or edx, 7274496
        sub r8d, r12d
        shl r8d, 16
        or r8d, eax
        movsxd rcx, r8d
        push 13
        pop rdi
        push 31
        pop rsi
        push 1
        pop r8
        call cmm_call
        test rax, rax
        jne cmm_LBB0_63
        lea eax, [r12 + 111]
        mov edx, r13d
        cmp rdx, 129
        mov ecx, 128
        cmovae rcx, rdx
        lea rdx, [frame]
cmm_LBB0_20:
        cmp r15d, eax
        je cmm_LBB0_35
        xor esi, esi
cmm_LBB0_22:
        cmp ecx, esi
        je cmm_LBB0_28
        cmp r15d, r12d
        jl cmm_LBB0_25
        mov edi, dword[_ZL6offset]
        cmp esi, edi
        jge cmm_LBB0_26
cmm_LBB0_25:
        xor edi, edi
        jmp cmm_LBB0_27
cmm_LBB0_26:
        add edi, dword[_ZL5width]
        cmp esi, edi
        setl dil
cmm_LBB0_27:
        mov byte[rdx + rsi], dil
        inc rsi
        jmp cmm_LBB0_22
cmm_LBB0_28:
        inc r15d
        add rdx, rsi
        jmp cmm_LBB0_20
cmm_LBB0_29:
        mov ecx, edi
        xor cl, 114
        mov esi, edx
        xor sil, 117
        or sil, cl
        jne cmm_LBB0_31
        mov qword[rbp - 64], r8
        mov qword[rbp - 56], rax
        push 1
cmm_LBB0_34:
        pop rcx
        jmp cmm_LBB0_14
cmm_LBB0_31:
        cmp dil, 101
        jne cmm_LBB0_12
        mov qword[rbp - 64], r8
        mov qword[rbp - 56], rax
        cmp dl, 116
        jne cmm_LBB0_60
        push 2
        jmp cmm_LBB0_34
cmm_LBB0_35:
        lea rdx, [frame]
        push 13
        pop rdi
        push 100
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB0_63
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        call _ZL11draw_windowv
        lea rsi, [rbp - 96]
        or qword[rsi], -1
        lea rdi, [rbp - 68]
        call _ZL13GetScreenPickPjPmj
        push -1
        pop r14
        mov r15, qword[rbp - 56]
cmm_LBB0_37:
        mov esi, 100665375
        push 15
        pop rdi
        push 3
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r13, rax
        mov rax, -9223372036821221360
        test r13, rax
        jne cmm_LBB0_63
        mov r12d, dword[_ZL8selected]
        test r13b, 1
        je cmm_LBB0_46
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        cmp dl, 72
        je cmm_LBB0_44
        cmp ecx, 80
        je cmm_LBB0_43
        cmp ecx, 1
        je cmm_LBB0_63
        mov rcx, 1095216660480
        and rax, rcx
        mov rcx, 120259084288
        cmp rax, rcx
        sete al
        mov edi, dword[_ZL8selected]
        test edi, edi
        setns cl
        test al, cl
        jne cmm_LBB0_62
        jmp cmm_LBB0_46
cmm_LBB0_43:
        mov eax, dword[_ZL8selected]
        inc eax
        cdq
        push 6
        pop rcx
        idiv ecx
        jmp cmm_LBB0_45
cmm_LBB0_44:
        mov eax, dword[_ZL8selected]
        lea edx, [rax - 1]
        test eax, eax
        push 5
        pop rax
        cmovle edx, eax
cmm_LBB0_45:
        mov dword[_ZL8selected], edx
cmm_LBB0_46:
        test r13d, 67108870
        je cmm_LBB0_50
        push 3
        pop rdi
        call cmm_read_input
        mov rbx, rax
        movsx edi, bx
        mov esi, ebx
        sar esi, 16
        bt rax, 40
        jb cmm_LBB0_61
        cmp r14d, ebx
        je cmm_LBB0_50
        call _ZL3hitii
        mov dword[_ZL8selected], eax
        mov r14d, ebx
cmm_LBB0_50:
        test r13b, 8
        je cmm_LBB0_52
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB0_52:
        mov rbx, qword[rbp - 96]
        lea rdi, [rbp - 68]
        lea rsi, [rbp - 96]
        call _ZL13GetScreenPickPjPmj
        test eax, eax
        je cmm_LBB0_55
        cmp rbx, -1
        je cmm_LBB0_55
        cmp qword[rbp - 96], rbx
        jne cmm_LBB0_63
cmm_LBB0_55:
        call rb_pointer
        mov rbx, rax
        test r13b, 4
        jne cmm_LBB0_57
        not r15
        mov rax, 25769803776
        and r15, rax
        and r15, rbx
        jne cmm_LBB0_63
cmm_LBB0_57:
        bt r13d, 11
        jb cmm_LBB0_59
        mov r15, rbx
        cmp dword[_ZL8selected], r12d
        je cmm_LBB0_37
cmm_LBB0_59:
        call _ZL11draw_windowv
        mov r15, rbx
        jmp cmm_LBB0_37
cmm_LBB0_60:
        xor eax, eax
        cmp dl, 110
        setne al
        neg eax
        mov dword[_ZL4lang], eax
        cmp dl, 110
        je cmm_LBB0_15
        jmp cmm_LBB0_63
cmm_LBB0_61:
        call _ZL3hitii
        mov edi, eax
cmm_LBB0_62:
        call _ZL6launchi
cmm_LBB0_63:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL10coordinatePPKc:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        mov al, byte[rcx]
        add al, -58
        push -1
        pop rdx
        cmp al, -10
        jb cmm_LBB1_1
        xor eax, eax
cmm_LBB1_3:
        movzx esi, byte[rcx]
        lea r8d, [rsi - 48]
        cmp r8b, 9
        ja cmm_LBB1_5
        imul eax, eax, 10
        inc rcx
        lea r8d, [rax + rsi]
        add eax, esi
        add eax, -48
        cmp r8d, 65583
        jle cmm_LBB1_3
cmm_LBB1_1:
        mov eax, edx
        jmp cmm_LBB1_6
cmm_LBB1_5:
        mov qword[rdi], rcx
cmm_LBB1_6:
        pop rbp
        ret
_ZL11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rdx, [_ZL2sc]
        xor r15d, r15d
        push 13
        pop rdi
        push 120
        pop rsi
        push 40
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov ebx, dword[_ZL6offset]
        mov r14d, dword[_ZL5width]
        mov r8d, dword[_ZL2sc]
        push 111
        pop rcx
        mov edi, ebx
        xor esi, esi
        mov edx, r14d
        call _ZL7DrawBariiiij
        lea edi, [rbx + 1]
        lea edx, [r14 - 2]
        mov r8d, dword[_ZL2sc+4]
        push 1
        pop rsi
        push 19
        pop rcx
        call _ZL7DrawBariiiij
        mov eax, dword[_ZL2sc+16]
        xor ecx, ecx
        xor r8d, r8d
cmm_LBB2_1:
        cmp ecx, 24
        jae cmm_LBB2_2
        mov edx, eax
        shr edx, cl
        movzx edx, dl
        lea esi, [rdx - 51]
        shl esi, cl
        cmp edx, 52
        cmovb esi, r15d
        or r8d, esi
        add ecx, 8
        jmp cmm_LBB2_1
cmm_LBB2_2:
        add r14d, -72
        push 2
        pop r15
        mov eax, r14d
        cdq
        idiv r15d
        mov r14d, eax
        lea edi, [r14 + rbx]
        lea r12, [cmm_L_str_13]
        mov esi, r15d
        mov edx, 144
        mov ecx, r8d
        mov r8, r12
        call _ZL9WriteTextiiijPKc
        lea edi, [r14 + rbx]
        inc edi
        mov ecx, dword[_ZL2sc+16]
        mov esi, r15d
        mov edx, 144
        mov r8, r12
        call _ZL9WriteTextiiijPKc
        push 20
        pop rbx
        lea r12, [_ZL6labels]
        xor r13d, r13d
cmm_LBB2_3:
        cmp r13, 6
        je cmm_LBB2_9
        mov r15d, dword[_ZL6offset]
        lea edi, [r15 + 1]
        mov edx, dword[_ZL5width]
        add edx, -2
        mov eax, dword[_ZL8selected]
        cmp r13, rax
        lea rax, [_ZL2sc+20]
        lea rcx, [_ZL2sc+24]
        cmove rax, rcx
        mov r8d, dword[rax]
        lea r14, [_ZL2sc+32]
        lea rax, [_ZL2sc+28]
        cmove r14, rax
        mov esi, ebx
        push 15
        pop rcx
        call _ZL7DrawBariiiij
        mov ecx, dword[r14]
        movsxd rax, dword[_ZL4lang]
        cmp rax, 1
        jne cmm_LBB2_6
        add r15d, 7
        lea rax, [_ZL6labels]
        mov r8, qword[rax + 8*r13 + 48]
        lea esi, [rbx + 3]
        mov edi, r15d
        mov edx, 128
        jmp cmm_LBB2_7
cmm_LBB2_6:
        add r15d, 5
        imul rax, rax, 48
        mov r8, qword[r12 + rax]
        mov edi, r15d
        mov esi, ebx
        mov edx, 144
cmm_LBB2_7:
        call _ZL13WriteTextUTF8iiijPKc
        inc r13
        add ebx, 15
        add r12, 8
        jmp cmm_LBB2_3
cmm_LBB2_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp cmm_present
_ZL13GetScreenPickPjPmj:
        push rbp
        mov rbp, rsp
        push 1
        pop rdx
        call cmm_screen_pick
        xor ecx, ecx
        cmp rax, 4
        sete cl
        mov eax, ecx
        pop rbp
        ret
_ZL6launchi:
        cmp edi, 5
        ja cmm_LBB4_10
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 280
        mov eax, edi
        lea rcx, [_ZL7actions]
        mov rbx, qword[rcx + 8*rax]
        lea rcx, [cmm_L_str]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test eax, eax
        jns cmm_LBB4_9
        lea r14, [cmm_L_str_13]
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        mov r15d, eax
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        lea ecx, [r15 - 121]
        cmp ecx, -120
        jb cmm_LBB4_9
        lea ecx, [rax - 121]
        cmp ecx, -120
        jb cmm_LBB4_9
        mov edx, r15d
        lea rcx, [rdx + 1]
        lea esi, [rcx + rax]
        mov dword[rbp - 300], esi
        mov rsi, 17179869186
        mov qword[rbp - 296], rsi
        mov rsi, 429496729600
        mov qword[rbp - 288], rsi
        xor esi, esi
cmm_LBB4_5:
        cmp rdx, rsi
        je cmm_LBB4_6
        mov dil, byte[rsi + r14]
        mov byte[rbp + rsi - 280], dil
        inc rsi
        jmp cmm_LBB4_5
cmm_LBB4_6:
        mov byte[rbp + rdx - 280], 10
        mov eax, eax
        lea rdx, [rbp - 300]
        add rcx, rdx
        add rcx, 20
        xor edx, edx
        push 32
        pop rsi
cmm_LBB4_7:
        cmp rax, rdx
        je cmm_LBB4_8
        movzx edi, byte[rbx + rdx]
        cmp dil, 33
        cmovb edi, esi
        mov byte[rcx + rdx], dil
        inc rdx
        jmp cmm_LBB4_7
cmm_LBB4_8:
        push 13
        pop rdi
        push 76
        pop rsi
        lea rdx, [rbp - 300]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB4_9:
        add rsp, 280
        pop rbx
        pop r14
        pop r15
        pop rbp
cmm_LBB4_10:
        ret
_ZL3hitii:
        push rbp
        mov rbp, rsp
        mov ecx, dword[_ZL6offset]
        push -1
        pop rax
        cmp edi, ecx
        jle cmm_LBB5_4
        lea edx, [rsi - 110]
        cmp edx, -90
        jb cmm_LBB5_4
        mov edx, dword[_ZL5width]
        add ecx, edx
        dec ecx
        cmp edi, ecx
        jge cmm_LBB5_4
        add sil, -20
        movzx eax, sil
        mov cl, 15
        div cl
        movzx eax, al
cmm_LBB5_4:
        pop rbp
        ret
        align 2, 0x90
_ZNK4_ini6GetIntEPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        cmp qword[_ZL7cmm_ini], 0
        jne cmm_LBB6_11
        lea rdx, [cmm_L_str_4]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB6_16
        mov r12, rax
        lea rcx, [cmm_L_str_5]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB6_15
        mov qword[_ZL7cmm_ini+16], rax
        lea rcx, [cmm_L_str_6]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r12
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB6_15
        mov qword[_ZL7cmm_ini+32], rax
        lea rsi, [cmm_L_str_7]
        lea rdx, [_ZL7cmm_ini+24]
        mov rdi, r12
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB6_15
        lea rcx, [cmm_L_str_8]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r12
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB6_15
        mov qword[_ZL7cmm_ini+48], rax
        lea rsi, [cmm_L_str_9]
        lea rdx, [_ZL7cmm_ini+40]
        mov rdi, r12
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB6_15
        lea rsi, [cmm_L_str_10]
        lea rdx, [_ZL7cmm_ini+72]
        mov rdi, r12
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB6_15
        lea rcx, [cmm_L_str_11]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r12
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB6_15
        mov qword[_ZL7cmm_ini+56], rax
        lea rcx, [cmm_L_str_12]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r12
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB6_15
        mov qword[_ZL7cmm_ini+64], rax
        mov qword[_ZL7cmm_ini], r12
cmm_LBB6_11:
        cmp byte[_ZL7cmm_ini+8], 0
        jne cmm_LBB6_14
        call qword[_ZL7cmm_ini+16]
        test eax, eax
        jne cmm_LBB6_16
        mov byte[_ZL7cmm_ini+8], 1
cmm_LBB6_14:
        mov rax, qword[_ZL7cmm_ini+24]
        mov rdi, qword[r15]
        mov rsi, qword[r15 + 8]
        mov rdx, r14
        mov ecx, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp rax
cmm_LBB6_15:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB6_16:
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
_ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_:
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
        jle cmm_LBB8_2
        mov qword[rbx], rax
cmm_LBB8_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL7DrawBariiiij:
        test edx, edx
        jle cmm_LBB9_8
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
cmm_LBB9_2:
        cmp rsi, rcx
        jge cmm_LBB9_7
        mov r11, rax
cmm_LBB9_4:
        cmp r11, rdx
        jge cmm_LBB9_5
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB9_4
cmm_LBB9_5:
        inc rsi
        add rdi, r9
        jmp cmm_LBB9_2
cmm_LBB9_7:
        pop rbx
        pop rbp
cmm_LBB9_8:
        ret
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
        jne cmm_LBB10_43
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
cmm_LBB10_2:
        movzx esi, byte[rcx]
        test esi, esi
        je cmm_LBB10_43
        cmp dword[rbp - 44], eax
        jge cmm_LBB10_43
        mov rdx, rsi
        imul edx, dword[rbp - 64]
        add rdx, qword[rbp - 168]
        mov qword[rbp - 96], rdx
        xor eax, eax
        mov qword[rbp - 112], rcx
cmm_LBB10_5:
        cmp rax, qword[rbp - 64]
        je cmm_LBB10_44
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
cmm_LBB10_7:
        cmp ebx, dword[rbp - 128]
        je cmm_LBB10_8
        push 1
        pop rax
        mov ecx, ebx
        shl eax, cl
        mov ecx, eax
        mov eax, dword[rbp - 68]
        bt eax, ebx
        jae cmm_LBB10_12
        mov edi, ebx
        mov ecx, dword[rbp - 48]
        imul edi, ecx
        add edi, dword[rbp - 44]
        mov esi, dword[rbp - 84]
        mov edx, ecx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
        mov rcx, qword[rbp - 112]
cmm_LBB10_11:
        inc ebx
        jmp cmm_LBB10_7
cmm_LBB10_12:
        mov dword[rbp - 76], ecx
        cmp dword[rbp - 120], 0
        mov rcx, qword[rbp - 112]
        je cmm_LBB10_11
        mov eax, ebx
        imul eax, dword[rbp - 48]
        add eax, dword[rbp - 44]
        mov dword[rbp - 136], eax
        push -1
        pop rax
        mov edi, eax
        mov qword[rbp - 184], rbx
cmm_LBB10_14:
        cmp edi, 1
        jg cmm_LBB10_11
        lea eax, [rdi + rbx]
        mov dword[rbp - 72], eax
        cmp eax, 7
        ja cmm_LBB10_42
        push 1
        pop rax
        mov ecx, dword[rbp - 72]
        shl eax, cl
        mov dword[rbp - 52], eax
        mov eax, dword[rbp - 68]
        bt eax, ecx
        jae cmm_LBB10_42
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
cmm_LBB10_18:
        cmp r13d, 1
        jg cmm_LBB10_42
        cmp ebx, 7
        ja cmm_LBB10_27
        mov rax, qword[rbp - 104]
        add eax, r13d
        cmp eax, dword[rbp - 64]
        jae cmm_LBB10_27
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 76], eax
        je cmm_LBB10_27
        mov rcx, qword[rbp - 104]
        mov esi, ecx
        sub esi, r13d
        mov edx, eax
        mov ecx, dword[rbp - 72]
        shr edx, cl
        cmp esi, dword[rbp - 64]
        jae cmm_LBB10_45
        mov ecx, esi
        mov rsi, qword[rbp - 96]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB10_24
        push 1
        pop rbx
        test dword[rbp - 52], ecx
        je cmm_LBB10_34
        and ecx, dword[rbp - 76]
        jne cmm_LBB10_34
        mov rax, qword[rbp - 104]
        sub eax, r13d
        sub eax, r13d
        push 2
        pop rbx
        cmp eax, dword[rbp - 64]
        jae cmm_LBB10_34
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
        jne cmm_LBB10_32
        bt eax, esi
        push 2
        pop rbx
        sbb ebx, 0
        jmp cmm_LBB10_34
cmm_LBB10_45:
        cmp dword[rbp - 56], 8
        setb cl
        push 1
        pop rbx
        test dl, cl
        je cmm_LBB10_34
cmm_LBB10_26:
        test dword[rbp - 132], eax
        jne cmm_LBB10_27
        jmp cmm_LBB10_34
cmm_LBB10_24:
        test dword[rbp - 52], ecx
        je cmm_LBB10_25
cmm_LBB10_27:
        add r13d, 2
        mov rbx, qword[rbp - 184]
        jmp cmm_LBB10_18
cmm_LBB10_25:
        push 1
        pop rbx
        cmp dword[rbp - 56], 7
        jbe cmm_LBB10_26
        jmp cmm_LBB10_34
cmm_LBB10_32:
        mov bl, cl
        inc ebx
cmm_LBB10_34:
        xor r15d, r15d
        mov rax, qword[rbp - 120]
        mov r14d, eax
        xor ecx, ecx
        mov dword[rbp - 140], ebx
cmm_LBB10_35:
        mov rax, qword[rbp - 120]
        mov r12d, eax
        sub r12d, ecx
        je cmm_LBB10_27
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
cmm_LBB10_37:
        sub ebx, 1
        jb cmm_LBB10_38
        test r13d, r13d
        mov esi, r14d
        cmovs esi, r15d
        mov rax, qword[rbp - 200]
        add eax, esi
        cmp eax, dword[rbp - 160]
        jae cmm_LBB10_41
        add esi, dword[rbp - 84]
        mov edi, dword[rbp - 156]
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
cmm_LBB10_41:
        inc r15d
        dec r14d
        jmp cmm_LBB10_37
cmm_LBB10_38:
        mov ecx, dword[rbp - 144]
        inc ecx
        mov ebx, dword[rbp - 140]
        mov r15d, dword[rbp - 152]
        add r15d, ebx
        mov r14d, dword[rbp - 148]
        sub r14d, ebx
        mov rdi, qword[rbp - 192]
        jmp cmm_LBB10_35
cmm_LBB10_42:
        add edi, 2
        mov rcx, qword[rbp - 112]
        jmp cmm_LBB10_14
cmm_LBB10_8:
        mov rax, qword[rbp - 104]
        inc rax
        jmp cmm_LBB10_5
cmm_LBB10_44:
        inc rcx
        mov eax, dword[rbp - 124]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB10_2
cmm_LBB10_43:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        sub rsp, 72
        mov dword[rbp - 72], ecx
        mov dword[rbp - 56], edx
        mov dword[rbp - 68], esi
        mov dword[rbp - 44], edi
        mov qword[rbp - 80], r8
        test r8, r8
        je cmm_LBB11_64
        mov r10d, dword[rbp - 56]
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
        mov dword[rbp - 88], edx
        inc ecx
        mov dword[rbp - 92], ecx
        mov dword[rbp - 52], r10d
cmm_LBB11_2:
        mov rax, qword[rbp - 80]
        movzx esi, byte[rax]
        test esi, esi
        je cmm_LBB11_64
        mov eax, dword[frame_w]
        cmp dword[rbp - 44], eax
        jge cmm_LBB11_64
        test sil, sil
        js cmm_LBB11_6
        mov edx, esi
        push 1
        pop rcx
cmm_LBB11_17:
        mov edi, ecx
        mov r15d, edx
        jmp cmm_LBB11_18
cmm_LBB11_6:
        lea ecx, [rsi + 11]
        push 63
        pop rdx
        mov r15d, edx
        push 1
        pop rdi
        cmp cl, -51
        jb cmm_LBB11_18
        cmp sil, -16
        push 4
        pop rcx
        sbb ecx, 0
        cmp sil, -32
        push 2
        pop rdx
        cmovb ecx, edx
        push 127
        pop rdx
        shr edx, cl
        and edx, esi
cmm_LBB11_8:
        cmp rdi, rcx
        jae cmm_LBB11_12
        mov r8, qword[rbp - 80]
        movzx r8d, byte[r8 + rdi]
        mov r9d, r8d
        and r9d, -64
        cmp r9d, 128
        jne cmm_LBB11_10
        shl edx, 6
        and r8d, 63
        or edx, r8d
        inc rdi
        jmp cmm_LBB11_8
cmm_LBB11_12:
        and sil, -16
        cmp sil, -32
        jne cmm_LBB11_14
        push 63
        pop rsi
        mov r15d, esi
        push 1
        pop rdi
        cmp edx, 2048
        jb cmm_LBB11_18
cmm_LBB11_14:
        cmp ecx, 4
        jne cmm_LBB11_16
        push 63
        pop rsi
        mov r15d, esi
        push 1
        pop rdi
        cmp edx, 65536
        jb cmm_LBB11_18
cmm_LBB11_16:
        mov esi, edx
        and esi, -2048
        cmp esi, 55296
        sete sil
        cmp edx, 1114112
        setae dil
        or dil, sil
        push 63
        pop rsi
        mov r15d, esi
        push 1
        pop rdi
        je cmm_LBB11_17
        jmp cmm_LBB11_18
cmm_LBB11_10:
        push 63
        pop rcx
        mov r15d, ecx
        push 1
        pop rdi
cmm_LBB11_18:
        lea r8d, [r15 - 12288]
        cmp r8d, 28672
        setb cl
        mov r9d, dword[rbp - 84]
        shl r9d, cl
        mov ecx, r9d
        imul ecx, r10d
        add ecx, dword[rbp - 44]
        mov dword[rbp - 64], ecx
        cmp ecx, eax
        jg cmm_LBB11_64
        add qword[rbp - 80], rdi
        cmp r8d, 28671
        mov dword[rbp - 60], r8d
        ja cmm_LBB11_35
        cmp byte[_ZZL14cmm_wide_glyphjE5tried], 1
        jne cmm_LBB11_24
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        jmp cmm_LBB11_22
cmm_LBB11_35:
        cmp r15d, 128
        jb cmm_LBB11_45
        mov edi, r15d
        mov ebx, r9d
        call compact_unicode_glyph
        mov r9d, ebx
        mov r8d, dword[rbp - 60]
        mov r10d, dword[rbp - 52]
        mov r11, rax
        jmp cmm_LBB11_37
cmm_LBB11_24:
        mov byte[_ZZL14cmm_wide_glyphjE5tried], 1
        mov rsi, qword[_ZL8cmm_bins+128]
        test rsi, rsi
        je cmm_LBB11_26
        mov r14d, r9d
        mov rax, qword[rsi]
        mov qword[_ZL8cmm_bins+128], rax
        jmp cmm_LBB11_31
cmm_LBB11_26:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea rbx, [rdx + 1048592]
        cmp rbx, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB11_27
        mov r14d, r9d
        add rdx, 1114127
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
        js cmm_LBB11_43
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        mov r9d, r14d
        jmp cmm_LBB11_30
cmm_LBB11_27:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB11_30:
        mov r14d, r9d
        lea rsi, [rax + rdx]
        add rsi, 16
        mov dword[rsi - 16], 16
        mov qword[_ZZL16cmm_try_allocatemE4used], rbx
cmm_LBB11_31:
        mov qword[_ZZL14cmm_wide_glyphjE5tiles], rsi
        mov edx, 917504
        lea rdi, [cmm_L_str_14]
        call load_bounded
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        cmp rax, 917504
        jne cmm_LBB11_33
        mov r10d, dword[rbp - 52]
        mov r8d, dword[rbp - 60]
        mov r9d, r14d
cmm_LBB11_22:
        test rcx, rcx
        je cmm_LBB11_45
        mov eax, r15d
        shl eax, 5
        lea r11, [rcx + rax]
        add r11, -393216
cmm_LBB11_37:
        test r11, r11
        je cmm_LBB11_45
        xor ebx, ebx
        mov qword[rbp - 104], r11
cmm_LBB11_39:
        cmp ebx, dword[rbp - 88]
        je cmm_LBB11_46
        test byte[rbp - 56], 16
        jne cmm_LBB11_47
        cmp r8d, 28672
        jae cmm_LBB11_48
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
        jmp cmm_LBB11_49
cmm_LBB11_47:
        lea eax, [rbx + 1]
        mov ecx, ebx
        jmp cmm_LBB11_49
cmm_LBB11_48:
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
cmm_LBB11_49:
        mov ecx, ecx
        cdqe
        xor r12d, r12d
cmm_LBB11_50:
        cmp rcx, rax
        jae cmm_LBB11_51
        cmp r8d, 28671
        ja cmm_LBB11_56
        movzx edx, word[r11 + 2*rcx]
        rol dx, 8
        movzx edx, dx
        jmp cmm_LBB11_57
cmm_LBB11_56:
        movzx edx, byte[r11 + rcx]
cmm_LBB11_57:
        or r12d, edx
        inc rcx
        jmp cmm_LBB11_50
cmm_LBB11_51:
        mov qword[rbp - 112], rbx
        mov eax, ebx
        imul eax, r10d
        add eax, dword[rbp - 68]
        mov dword[rbp - 96], eax
        xor ebx, ebx
        mov r14d, dword[rbp - 44]
        push 16
        pop rax
        mov r13d, eax
cmm_LBB11_52:
        cmp r9d, ebx
        je cmm_LBB11_53
        cmp r8d, 28671
        ja cmm_LBB11_60
        lea eax, [r13 - 16]
        xor edx, edx
        div r9d
        mov esi, 65535
        mov ecx, eax
        shr esi, cl
        mov eax, r13d
        xor edx, edx
        div r9d
        mov edx, 65535
        mov ecx, eax
        shr edx, cl
        xor edx, esi
        jmp cmm_LBB11_61
cmm_LBB11_60:
        mov edx, dword[rbp - 92]
        mov ecx, ebx
        shl edx, cl
cmm_LBB11_61:
        test edx, r12d
        je cmm_LBB11_63
        mov edi, r14d
        mov esi, dword[rbp - 96]
        mov edx, r10d
        mov ecx, r10d
        mov r8d, dword[rbp - 72]
        mov r15d, r9d
        call _ZL7DrawBariiiij
        mov r9d, r15d
        mov r8d, dword[rbp - 60]
        mov r10d, dword[rbp - 52]
cmm_LBB11_63:
        inc ebx
        add r13d, 16
        add r14d, r10d
        jmp cmm_LBB11_52
cmm_LBB11_53:
        mov rbx, qword[rbp - 112]
        inc ebx
        mov r11, qword[rbp - 104]
        jmp cmm_LBB11_39
cmm_LBB11_33:
        test rcx, rcx
        je cmm_LBB11_44
        mov eax, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdx, qword[rsi + 8*rax]
        mov qword[rcx], rdx
        mov qword[rsi + 8*rax], rcx
cmm_LBB11_44:
        and qword[_ZZL14cmm_wide_glyphjE5tiles], 0
cmm_LBB11_45:
        cmp r15d, 128
        push 63
        pop rax
        cmovae r15d, eax
        mov byte[rbp - 46], r15b
        mov byte[rbp - 45], 0
        mov edi, dword[rbp - 44]
        mov esi, dword[rbp - 68]
        mov edx, dword[rbp - 56]
        mov ecx, dword[rbp - 72]
        lea r8, [rbp - 46]
        call _ZL9WriteTextiiijPKc
        mov r10d, dword[rbp - 52]
cmm_LBB11_46:
        mov eax, dword[rbp - 64]
        mov dword[rbp - 44], eax
        jmp cmm_LBB11_2
cmm_LBB11_43:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        jmp cmm_LBB11_44
cmm_LBB11_64:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB12_1
        push -1
        pop rax
cmm_LBB12_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB12_3
        jmp cmm_LBB12_4
cmm_LBB12_1:
        xor eax, eax
cmm_LBB12_4:
        pop rbp
        ret
cmm_L_str:
        db 1 dup 0
cmm_L_str_1:
        db 47,83,69,84,84,73,78,71,83,47,76,65,78,71,46,73,78,73,0
cmm_L_str_2:
        db 115,116,97,114,116,0
        align 8
cmm_L__const__ZL8languagePKc_settings:
        dq cmm_L_str_1
        dq cmm_L_str_2
cmm_L_str_3:
        db 115,116,97,114,116,108,110,103,0
cmm_L_str_4:
        db 47,76,73,66,47,76,73,66,73,78,73,46,75,54,52,0
cmm_L_str_5:
        db 108,105,98,95,105,110,105,116,0
cmm_L_str_6:
        db 105,110,105,95,103,101,116,95,115,116,114,0
cmm_L_str_7:
        db 105,110,105,95,103,101,116,95,105,110,116,0
cmm_L_str_8:
        db 105,110,105,95,115,101,116,95,115,116,114,0
cmm_L_str_9:
        db 105,110,105,95,115,101,116,95,105,110,116,0
cmm_L_str_10:
        db 105,110,105,95,103,101,116,95,99,111,108,111,114,0
cmm_L_str_11:
        db 105,110,105,95,101,110,117,109,95,107,101,121,115,0
cmm_L_str_12:
        db 105,110,105,95,101,110,117,109,95,115,101,99,116,105,111,110,115,0
cmm_L_str_13:
        db 75,111,108,105,98,114,105,79,83,0
        align 16
_ZL6labels:
        dq cmm_L_str_15
        dq cmm_L_str_16
        dq cmm_L_str_17
        dq cmm_L_str_18
        dq cmm_L_str_19
        dq cmm_L_str_20
        dq cmm_L_str_21
        dq cmm_L_str_22
        dq cmm_L_str_23
        dq cmm_L_str_24
        dq cmm_L_str_25
        dq cmm_L_str_26
        dq cmm_L_str_27
        dq cmm_L_str_28
        dq cmm_L_str_29
        dq cmm_L_str_30
        dq cmm_L_str_31
        dq cmm_L_str_32
cmm_L_str_14:
        db 47,70,79,78,84,83,47,67,74,75,49,54,46,82,65,87,0
cmm_L_str_15:
        db 66,97,99,107,103,114,111,117,110,100,0
cmm_L_str_16:
        db 68,101,115,107,116,111,112,0
cmm_L_str_17:
        db 73,99,111,110,32,109,97,110,97,103,101,114,0
cmm_L_str_18:
        db 68,101,118,105,99,101,32,115,101,116,117,112,0
cmm_L_str_19:
        db 68,101,98,117,103,32,98,111,97,114,100,0
cmm_L_str_20:
        db 80,114,111,99,101,115,115,101,115,0
cmm_L_str_21:
        db 208,147,208,181,208,189,208,181,209,128,208,176,209,130,208,190,209,128,32,208,190,208,177,208,190,208,181,208,178,0
cmm_L_str_22:
        db 208,157,208,176,209,129,209,130,209,128,208,190,208,185,208,186,208,176,32,208,190,208,186,208,190,208,189,0
cmm_L_str_23:
        db 208,163,208,191,209,128,208,176,208,178,208,187,208,181,208,189,208,184,208,181,32,208,184,208,186,208,190,208,189,208,186,208,176,208,188,208,184,0
cmm_L_str_24:
        db 208,157,208,176,209,129,209,130,209,128,208,190,208,185,208,186,208,176,32,209,131,209,129,209,130,209,128,208,190,208,185,209,129,209,130,208,178,0
cmm_L_str_25:
        db 208,159,208,176,208,189,208,181,208,187,209,140,32,208,190,209,130,208,187,208,176,208,180,208,186,208,184,0
cmm_L_str_26:
        db 208,159,209,128,208,190,209,134,208,181,209,129,209,129,209,139,0
cmm_L_str_27:
        db 84,97,117,115,116,0
cmm_L_str_28:
        db 84,195,182,195,182,108,97,117,100,0
cmm_L_str_29:
        db 73,107,111,111,110,105,32,104,97,108,100,46,0
cmm_L_str_30:
        db 83,101,97,100,109,101,32,104,97,108,100,46,0
cmm_L_str_31:
        db 83,105,108,117,109,105,115,32,97,107,101,110,0
cmm_L_str_32:
        db 80,114,111,116,115,101,115,115,105,100,0
        align 16
_ZL7actions:
        dq cmm_L_str_33
        dq cmm_L_str_34
        dq cmm_L_str_35
        dq cmm_L_str_36
        dq cmm_L_str_37
        dq cmm_L_str_38
cmm_L_str_33:
        db 47,80,82,79,71,82,65,77,83,47,80,73,67,52,46,66,73,78,0
cmm_L_str_34:
        db 47,80,82,79,71,82,65,77,83,47,68,69,83,75,67,70,71,46,66,73,78,0
cmm_L_str_35:
        db 47,83,89,83,47,73,67,79,78,0
cmm_L_str_36:
        db 47,83,89,83,47,83,69,84,85,80,0
cmm_L_str_37:
        db 47,83,89,83,47,68,69,86,69,76,79,80,47,66,79,65,82,68,0
cmm_L_str_38:
        db 47,83,89,83,47,67,80,85,0
align 16
cmm_initial:
        align 4
        _ZL8selected = cmm_rw + ($ - cmm_initial)
        dd 4294967295
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
_ZL4lang:
        rb 4
        align 8
_ZL7cmm_ini:
        rb 80
        align 4
_ZL5width:
        rb 4
        align 4
_ZL6offset:
        rb 4
        align 4
_ZL2sc:
        rb 40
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
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
