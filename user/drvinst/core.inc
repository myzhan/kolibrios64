; Generated native x86-64 assembly.
driver_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea r12, [names]
        lea rbx, [snapshot]
        push 14
        pop r14
drvinst_LBB0_1:
        call read_button_style
        xor edi, edi
        xor esi, esi
        mov edx, 600
        mov ecx, 400
        mov r8d, 15790320
        call box
        cmp byte[accepted], 0
        je drvinst_LBB0_12
        xor r8d, r8d
        cmp dword[live], 0
        sete r8b
        push 12
        pop rdi
        push 10
        pop r13
        mov esi, r13d
        mov r15, rbx
        mov ebx, r14d
        mov r14, r12
        push 124
        pop r12
        mov edx, r12d
        lea rcx, [drvinst_L_str_3]
        call button
        mov r8d, dword[live]
        mov edi, 140
        mov esi, r13d
        mov edx, r12d
        mov r12, r14
        mov r14d, ebx
        mov rbx, r15
        lea rcx, [drvinst_L_str_4]
        call button
        push 12
        pop rdi
        push 48
        pop rsi
        mov edx, 252
        mov ecx, 338
        mov r8d, 16777215
        call box
        mov eax, dword[first]
        movsxd r13, eax
drvinst_LBB0_3:
        movsxd rcx, dword[count]
        cmp r13, rcx
        jge drvinst_LBB0_13
        lea edx, [rax + 15]
        movsxd rdx, edx
        cmp r13, rdx
        jge drvinst_LBB0_13
        mov ecx, r13d
        sub ecx, eax
        imul esi, ecx, 22
        lea r15d, [rsi + 52]
        imul rax, r13, 40
        mov rcx, r13
        shl rcx, 6
        add rcx, r12
        cmp dword[live], 0
        lea rax, [rax + rbx + 8]
        cmove rax, rcx
        xor ecx, ecx
drvinst_LBB0_6:
        cmp rcx, 29
        je drvinst_LBB0_9
        mov dl, byte[rax + rcx]
        test dl, dl
        je drvinst_LBB0_9
        mov byte[rbp + rcx - 80], dl
        inc rcx
        jmp drvinst_LBB0_6
drvinst_LBB0_9:
        mov byte[rbp + rcx - 80], 0
        mov edx, 1184274
        cmp dword[selected], r13d
        jne drvinst_LBB0_11
        add esi, 50
        mov edi, r14d
        mov edx, 248
        push 21
        pop rcx
        mov r8d, 3303044
        call box
        mov edx, 16777215
drvinst_LBB0_11:
        push 20
        pop rdi
        mov esi, r15d
        lea rcx, [rbp - 80]
        call draw_text
        inc r13
        mov eax, dword[first]
        jmp drvinst_LBB0_3
drvinst_LBB0_12:
        push 30
        pop r15
        mov edi, r15d
        push 120
        pop rsi
        mov edx, 12132916
        lea rcx, [drvinst_L_str]
        call draw_text
        mov edi, r15d
        mov esi, 150
        push 66
        pop rdx
        mov ecx, 226
        lea r8, [drvinst_L_str_1]
        call wrap
        mov edi, r15d
        mov esi, 226
        mov edx, 160
        lea rcx, [drvinst_L_str_2]
        push 1
        pop r8
        call button
        jmp drvinst_LBB0_31
drvinst_LBB0_13:
        test ecx, ecx
        je drvinst_LBB0_18
        cmp dword[live], 0
        jne drvinst_LBB0_18
        mov eax, dword[icon]
        shl eax, 10
        shl rax, 2
        xor ecx, ecx
        lea r8, [icons]
        lea r9, [pixels]
drvinst_LBB0_16:
        cmp rcx, 1024
        je drvinst_LBB0_24
        lea rdx, [rax + 4*rcx]
        mov edx, dword[r8 + rdx]
        mov esi, ecx
        shr esi, 5
        imul esi, esi, 600
        mov edi, ecx
        and edi, 31
        add edi, esi
        mov dword[r9 + 4*rdi + 29904], edx
        inc rcx
        jmp drvinst_LBB0_16
drvinst_LBB0_18:
        test ecx, ecx
        je drvinst_LBB0_30
        movsxd rax, dword[selected]
        imul r13, rax, 40
        lea r15, [rbx + r13]
        add r15, 8
        mov edi, 276
        push 16
        pop rsi
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        mov eax, dword[r15 - 8]
        cmp rax, 7
        ja drvinst_LBB0_21
        lea rdx, [classes.rel]
        movsxd rcx, dword[rdx + 4*rax]
        add rcx, rdx
        mov edi, 276
        push 46
        pop rsi
        mov edx, 1184274
        call draw_text
drvinst_LBB0_21:
        add r13, rbx
        mov byte[rbp - 69], 0
        mov ecx, dword[r13 + 4]
        lea r15, [rbp - 69]
        push 10
        pop rsi
drvinst_LBB0_22:
        mov eax, ecx
        xor edx, edx
        div esi
        or dl, 48
        mov byte[r15 - 1], dl
        dec r15
        cmp ecx, 9
        mov ecx, eax
        ja drvinst_LBB0_22
        mov edi, 276
        push 76
        pop r13
        mov esi, r13d
        mov edx, 1184274
        lea rcx, [drvinst_L_str_7]
        call draw_text
        mov edi, 420
        mov esi, r13d
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        mov edi, 276
        push 118
        pop rsi
        mov edx, 1184274
        lea rcx, [drvinst_L_str_8]
        call draw_text
        jmp drvinst_LBB0_30
drvinst_LBB0_24:
        movsxd rcx, dword[selected]
        shl rcx, 6
        add rcx, r12
        mov edi, 320
        push 12
        pop rsi
        mov edx, 1184274
        call draw_text
        mov edi, 320
        push 32
        pop rsi
        mov edx, 1184274
        lea rcx, [version]
        call draw_text
        cmp byte[readme], 0
        je drvinst_LBB0_26
        xor r8d, r8d
        cmp dword[focus], 0
        sete r8b
        mov edi, 276
        push 58
        pop rsi
        push 90
        pop rdx
        lea rcx, [drvinst_L_str_5]
        call button
        cmp byte[readme], 0
        mov edi, 374
        mov eax, 276
        cmove edi, eax
        jmp drvinst_LBB0_27
drvinst_LBB0_26:
        mov edi, 276
drvinst_LBB0_27:
        cmp dword[ready], 1
        push -1
        pop r8
        jne drvinst_LBB0_29
        mov r8d, dword[focus]
drvinst_LBB0_29:
        push 58
        pop rsi
        push 90
        pop rdx
        lea rcx, [drvinst_L_str_6]
        call button
        mov edi, 276
        push 102
        pop rsi
        push 38
        pop r15
        mov edx, r15d
        mov ecx, 316
        lea r8, [description]
        call wrap
        mov edi, 276
        mov esi, 320
        mov edx, r15d
        mov ecx, 358
        lea r8, [installer]
        call wrap
drvinst_LBB0_30:
        mov rcx, qword[notice]
        mov edi, 276
        mov esi, 366
        mov edx, 1184274
        call draw_text
drvinst_LBB0_31:
        mov edi, 600
        mov esi, 400
        call present
        mov esi, 2059
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js drvinst_LBB0_83
        mov r15, rax
        test r15b, 1
        jne drvinst_LBB0_38
drvinst_LBB0_33:
        test r15b, 2
        je drvinst_LBB0_56
        call click_event
        cmp eax, -1
        je drvinst_LBB0_56
        movzx edx, ax
        shr eax, 16
        cmp byte[accepted], 0
        je drvinst_LBB0_53
        lea ecx, [rax - 10]
        cmp ecx, 28
        setb sil
        lea ecx, [rdx - 12]
        cmp ecx, 252
        setb dil
        and dil, sil
        cmp dil, 1
        jne drvinst_LBB0_60
        xor edi, edi
        cmp edx, 140
        setae dil
        jmp drvinst_LBB0_55
drvinst_LBB0_38:
        call key_event
        mov r13d, eax
        shr r13d, 8
        cmp r13d, 1
        je drvinst_LBB0_83
        cmp byte[accepted], 0
        je drvinst_LBB0_51
        cmp r13d, 337
        je drvinst_LBB0_68
        cmp r13d, 327
        je drvinst_LBB0_69
        cmp r13d, 328
        je drvinst_LBB0_64
        cmp r13d, 329
        je drvinst_LBB0_68
        cmp r13d, 331
        je drvinst_LBB0_63
        cmp r13d, 333
        je drvinst_LBB0_63
        cmp r13d, 335
        je drvinst_LBB0_69
        cmp r13d, 336
        je drvinst_LBB0_64
        cmp r13d, 63
        jne drvinst_LBB0_70
        mov edi, dword[live]
        jmp drvinst_LBB0_50
drvinst_LBB0_51:
        cmp r13d, 28
        jne drvinst_LBB0_1
        mov byte[accepted], 1
        xor edi, edi
        call refresh
        jmp drvinst_LBB0_1
drvinst_LBB0_53:
        add edx, -30
        cmp edx, 160
        setb cl
        add eax, -226
        cmp eax, 28
        setb al
        and al, cl
        cmp al, 1
        jne drvinst_LBB0_56
        mov byte[accepted], 1
        xor edi, edi
drvinst_LBB0_55:
        call refresh
drvinst_LBB0_56:
        test r15b, 8
        je drvinst_LBB0_1
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je drvinst_LBB0_1
        test byte[accepted], 1
        je drvinst_LBB0_1
        mov ecx, dword[selected]
        xor edx, edx
        test rax, rax
        sets dl
        lea edi, [rcx + 2*rdx]
        dec edi
        call select_driver
        jmp drvinst_LBB0_1
drvinst_LBB0_60:
        cmp ecx, 252
        setb sil
        lea ecx, [rax - 50]
        cmp ecx, 330
        setb dil
        and dil, sil
        cmp dil, 1
        jne drvinst_LBB0_77
        mov eax, ecx
        xor edx, edx
        mov cx, 22
        div cx
        movzx edi, ax
        add edi, dword[first]
        cmp edi, dword[count]
        jge drvinst_LBB0_56
        call select_driver
        jmp drvinst_LBB0_56
drvinst_LBB0_63:
        xor edi, edi
        cmp r13d, 333
        sete dil
drvinst_LBB0_50:
        call refresh
        jmp drvinst_LBB0_70
drvinst_LBB0_64:
        xor eax, eax
        cmp r13d, 328
        setne al
        mov ecx, dword[selected]
        lea edi, [rcx + 2*rax]
        dec edi
        call select_driver
        mov eax, r13d
        add eax, -327
        je drvinst_LBB0_69
        ror eax, 1
        cmp eax, 5
        je drvinst_LBB0_68
        cmp eax, 4
        je drvinst_LBB0_69
        cmp eax, 1
        jne drvinst_LBB0_70
drvinst_LBB0_68:
        cmp r13d, 329
        push 15
        pop rdi
        push -15
        pop rax
        cmove edi, eax
        add edi, dword[selected]
        call select_driver
        cmp r13d, 335
        jne drvinst_LBB0_70
drvinst_LBB0_69:
        mov edi, dword[count]
        dec edi
        cmp r13d, 327
        mov eax, 0
        cmove edi, eax
        call select_driver
drvinst_LBB0_70:
        cmp r13d, 15
        jne drvinst_LBB0_75
        cmp dword[live], 0
        jne drvinst_LBB0_75
        cmp byte[readme], 0
        je drvinst_LBB0_75
        cmp dword[ready], 1
        jne drvinst_LBB0_75
        xor eax, eax
        cmp dword[focus], 0
        sete al
        mov dword[focus], eax
        jmp drvinst_LBB0_33
drvinst_LBB0_75:
        cmp r13d, 28
        jne drvinst_LBB0_33
        mov edi, dword[focus]
        call activate
        jmp drvinst_LBB0_33
drvinst_LBB0_77:
        cmp dword[live], 0
        sete cl
        add eax, -58
        cmp eax, 28
        setb al
        cmp edx, 276
        setae sil
        and sil, al
        and sil, cl
        cmp sil, 1
        jne drvinst_LBB0_56
        mov al, byte[readme]
        test al, al
        mov ecx, 374
        mov esi, 276
        cmove ecx, esi
        cmp edx, ecx
        setae sil
        add ecx, 90
        cmp edx, ecx
        setb cl
        and cl, sil
        cmp cl, 1
        jne drvinst_LBB0_80
        push 1
        pop rdi
        jmp drvinst_LBB0_82
drvinst_LBB0_80:
        test al, al
        setne al
        cmp edx, 366
        setb cl
        and cl, al
        cmp cl, 1
        jne drvinst_LBB0_56
        xor edi, edi
drvinst_LBB0_82:
        call activate
        jmp drvinst_LBB0_56
drvinst_LBB0_83:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
refresh:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov dword[live], edi
        and dword[selected], 0
        and dword[first], 0
        test edi, edi
        je drvinst_LBB1_3
        lea rdx, [snapshot]
        xor ebx, ebx
        push 13
        pop rdi
        push 104
        pop rsi
        mov ecx, 1280
        xor r8d, r8d
        call native_call
        mov rcx, rax
        cmp rax, 33
        cmovae ecx, ebx
drvinst_LBB1_2:
        mov dword[count], ecx
        xor edi, edi
        pop rbx
        pop r14
        pop rbp
        jmp select_driver
drvinst_LBB1_3:
        lea rdi, [drvinst_L_str_17]
        lea rbx, [ini]
        mov edx, 65536
        mov rsi, rbx
        call load_bounded
        mov dword[bytes], eax
        cmp eax, 3
        setge cl
        mov dl, byte[ini]
        xor dl, -17
        mov sil, byte[ini+1]
        xor sil, -69
        or sil, dl
        mov dl, byte[ini+2]
        xor dl, -65
        or dl, sil
        sete dl
        and dl, cl
        movzx ecx, dl
        lea edi, [rcx + 2*rcx]
        movsxd rdx, eax
        xor ecx, ecx
        lea rsi, [names]
drvinst_LBB1_4:
        mov r11d, edi
drvinst_LBB1_5:
        cmp r11d, eax
        jge drvinst_LBB1_2
        cmp ecx, 127
        ja drvinst_LBB1_2
        movsxd r8, r11d
        mov r9, r8
drvinst_LBB1_8:
        cmp rdx, r9
        je drvinst_LBB1_9
        movzx edi, byte[r9 + rbx]
        cmp edi, 10
        je drvinst_LBB1_10
        cmp edi, 13
        je drvinst_LBB1_10
        inc r9
        jmp drvinst_LBB1_8
drvinst_LBB1_9:
        mov r9d, eax
drvinst_LBB1_10:
        lea edi, [r9 + 1]
        movsxd r14, r9d
        cmp r14d, r11d
        cmovg r11d, r14d
drvinst_LBB1_11:
        cmp r8, r14
        jge drvinst_LBB1_12
        movzx r10d, byte[r8 + rbx]
        cmp r10d, 32
        je drvinst_LBB1_23
        cmp r10d, 9
        jne drvinst_LBB1_13
drvinst_LBB1_23:
        inc r8
        jmp drvinst_LBB1_11
drvinst_LBB1_12:
        mov r8d, r11d
drvinst_LBB1_13:
        movsxd r10, r8d
        cmp r9d, r10d
        cmovge r9d, r10d
drvinst_LBB1_14:
        cmp r14, r10
        jle drvinst_LBB1_25
        movzx r11d, byte[r14 + rbx - 1]
        cmp r11d, 32
        je drvinst_LBB1_17
        cmp r11d, 9
        jne drvinst_LBB1_24
drvinst_LBB1_17:
        dec r14
        jmp drvinst_LBB1_14
drvinst_LBB1_24:
        mov r9d, r14d
drvinst_LBB1_25:
        mov r14d, r9d
        sub r14d, r8d
        mov r11d, edi
        cmp r14d, 3
        jl drvinst_LBB1_5
        cmp byte[r10 + rbx], 91
        mov r11d, edi
        jne drvinst_LBB1_5
        movsxd r14, r9d
        cmp byte[r14 + rbx - 1], 93
        mov r11d, edi
        jne drvinst_LBB1_5
        dec r14
        mov r9d, r14d
        inc r8d
        cmp r14d, r8d
        cmovg r8d, r14d
drvinst_LBB1_29:
        inc r10
        cmp r10, r14
        jge drvinst_LBB1_33
        movzx r11d, byte[r10 + rbx]
        cmp r11d, 32
        je drvinst_LBB1_29
        cmp r11d, 9
        je drvinst_LBB1_29
        mov r8d, r10d
drvinst_LBB1_33:
        movsxd r10, r8d
        cmp r10d, r9d
        cmovl r9d, r10d
drvinst_LBB1_34:
        cmp r14, r10
        jle drvinst_LBB1_39
        movzx r11d, byte[r14 + rbx - 1]
        cmp r11d, 32
        je drvinst_LBB1_37
        cmp r11d, 9
        jne drvinst_LBB1_38
drvinst_LBB1_37:
        dec r14
        jmp drvinst_LBB1_34
drvinst_LBB1_38:
        mov r9d, r14d
drvinst_LBB1_39:
        mov r14d, r9d
        mov r11d, edi
        sub r14d, r8d
        je drvinst_LBB1_5
        mov r11d, edi
        cmp r14d, 63
        jg drvinst_LBB1_5
        movsxd r9, r9d
        mov r8, rsi
drvinst_LBB1_42:
        cmp r10, r9
        jge drvinst_LBB1_44
        mov r11b, byte[r10 + rbx]
        inc r10
        mov byte[r8], r11b
        inc r8
        jmp drvinst_LBB1_42
drvinst_LBB1_44:
        inc ecx
        mov byte[r8], 0
        add rsi, 64
        jmp drvinst_LBB1_4
select_driver:
        lea rax, [drvinst_L_str_18]
        mov qword[notice], rax
        mov ecx, dword[count]
        test ecx, ecx
        je drvinst_LBB2_1
        dec ecx
        cmp edi, ecx
        cmovl ecx, edi
        xor eax, eax
        test edi, edi
        cmovns eax, ecx
        mov dword[selected], eax
        mov ecx, dword[first]
        cmp eax, ecx
        setge sil
        cmovl ecx, eax
        lea edx, [rcx + 15]
        cmp eax, edx
        setl dil
        test sil, dil
        jne drvinst_LBB2_4
        lea esi, [rax - 14]
        cmp eax, edx
        cmovge ecx, esi
        mov dword[first], ecx
drvinst_LBB2_4:
        cmp dword[live], 0
        je drvinst_LBB2_5
        ret
drvinst_LBB2_1:
        cmp dword[live], 0
        lea rax, [drvinst_L_str_20]
        lea rcx, [drvinst_L_str_19]
        cmove rcx, rax
        mov qword[notice], rcx
        ret
drvinst_LBB2_5:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rdi, [drvinst_L_str_21]
        lea rbx, [rbp - 16]
        push 8
        pop rdx
        mov rsi, rbx
        call field
        xor eax, eax
drvinst_LBB2_6:
        movzx ecx, byte[rbx]
        lea edx, [rcx - 48]
        cmp dl, 10
        jae drvinst_LBB2_7
        imul eax, eax, 10
        add eax, ecx
        add eax, -48
        inc rbx
        jmp drvinst_LBB2_6
drvinst_LBB2_7:
        cmp eax, 37
        je drvinst_LBB2_8
        cmp eax, 61
        jne drvinst_LBB2_11
        push 2
        pop rax
        jmp drvinst_LBB2_13
drvinst_LBB2_8:
        xor eax, eax
        jmp drvinst_LBB2_13
drvinst_LBB2_11:
        xor ecx, ecx
        cmp eax, 64
        sete cl
        lea eax, [2*rcx + 1]
drvinst_LBB2_13:
        mov dword[icon], eax
        lea rdi, [drvinst_L_str_22]
        lea rsi, [version]
        push 33
        pop rdx
        call field
        lea rdi, [drvinst_L_str_23]
        lea rsi, [description]
        mov edx, 1024
        call field
        lea rdi, [drvinst_L_str_24]
        lea rsi, [readme]
        mov edx, 4096
        call field
        lea rdi, [drvinst_L_str_25]
        lea rsi, [installer]
        mov edx, 4096
        call field
        call native_package
        cmp byte[readme], 0
        mov dword[ready], eax
        sete cl
        test eax, eax
        lea rdx, [drvinst_L_str_27]
        lea rsi, [drvinst_L_str_28]
        cmovs rsi, rdx
        cmp eax, 1
        sete al
        lea rdx, [drvinst_L_str_26]
        cmovne rdx, rsi
        or al, cl
        movzx eax, al
        mov dword[focus], eax
        mov qword[notice], rdx
        add rsp, 8
        pop rbx
        pop rbp
        ret
activate:
        push rbp
        mov rbp, rsp
        cmp dword[live], 0
        jne drvinst_LBB3_11
        cmp dword[count], 0
        je drvinst_LBB3_11
        test edi, edi
        je drvinst_LBB3_3
        cmp dword[ready], 1
        jne drvinst_LBB3_11
        call native_package
        cmp eax, 1
        jne drvinst_LBB3_9
        lea rdx, [installer]
        push 10
        pop rdi
        push 26
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle drvinst_LBB3_9
        lea rdx, [drvinst_L_str_32]
        mov qword[notice], rdx
        push 13
        pop rdi
        push 63
        pop rsi
        push 18
        pop rcx
        xor r8d, r8d
        pop rbp
        jmp native_call
drvinst_LBB3_3:
        cmp byte[readme], 47
        jne drvinst_LBB3_11
        lea rdx, [drvinst_L_str_29]
        lea rcx, [readme]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns drvinst_LBB3_11
        lea rax, [drvinst_L_str_30]
        jmp drvinst_LBB3_10
drvinst_LBB3_9:
        lea rax, [drvinst_L_str_31]
drvinst_LBB3_10:
        mov qword[notice], rax
drvinst_LBB3_11:
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov edi, edi
        movsxd rax, esi
        movsxd rcx, ecx
        sub rdx, rdi
        imul rsi, rax, 2400
        lea rdi, [rsi + 4*rdi]
        lea rsi, [pixels]
        add rsi, rdi
drvinst_LBB4_1:
        cmp rax, rcx
        jge drvinst_LBB4_6
        xor edi, edi
drvinst_LBB4_3:
        cmp rdx, rdi
        je drvinst_LBB4_4
        mov dword[rsi + 4*rdi], r8d
        inc rdi
        jmp drvinst_LBB4_3
drvinst_LBB4_4:
        inc rax
        add rsi, 2400
        jmp drvinst_LBB4_1
drvinst_LBB4_6:
        pop rbp
        ret
wrap:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r15, r8
        mov ebx, ecx
        mov r14d, esi
        mov dword[rbp - 44], edi
        add ebx, -16
        mov r13d, edx
drvinst_LBB5_1:
        cmp byte[r15], 0
        je drvinst_LBB5_14
        cmp r14d, ebx
        ja drvinst_LBB5_14
        xor eax, eax
        xor r12d, r12d
drvinst_LBB5_4:
        cmp r13, rax
        je drvinst_LBB5_10
        movzx ecx, byte[r15 + rax]
        cmp ecx, 32
        je drvinst_LBB5_8
        test ecx, ecx
        je drvinst_LBB5_7
        jmp drvinst_LBB5_9
drvinst_LBB5_8:
        mov r12d, eax
drvinst_LBB5_9:
        mov byte[rbp + rax - 128], cl
        inc rax
        jmp drvinst_LBB5_4
drvinst_LBB5_10:
        mov rax, r13
        mov ecx, r13d
        jmp drvinst_LBB5_11
drvinst_LBB5_7:
        mov ecx, eax
drvinst_LBB5_11:
        test r12d, r12d
        cmove r12d, ecx
        cmp byte[r15 + rax], 0
        cmove r12d, ecx
        mov byte[rbp + r12 - 128], 0
        mov edi, dword[rbp - 44]
        mov esi, r14d
        mov edx, 1184274
        lea rcx, [rbp - 128]
        call draw_text
        add r15, r12
        dec r15
drvinst_LBB5_12:
        cmp byte[r15 + 1], 32
        lea r15, [r15 + 1]
        je drvinst_LBB5_12
        add r14d, 18
        jmp drvinst_LBB5_1
drvinst_LBB5_14:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r14d, esi
        mov r15d, edi
        imul eax, esi, 600
        lea rcx, [pixels]
        lea rax, [rcx + 4*rax]
        mov ecx, edi
        lea rdi, [rax + 4*rcx]
        test r8d, r8d
        mov eax, 3303044
        mov ecx, 14475495
        cmovg ecx, eax
        mov eax, 1184274
        mov esi, 7829367
        cmove esi, eax
        mov r12d, 16777215
        cmovle r12d, esi
        push 28
        pop r8
        xor esi, esi
        call draw_button
        add r14d, 6
        add r15d, 10
        mov edi, r15d
        mov esi, r14d
        mov edx, r12d
        mov rcx, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp draw_text
field:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov r9d, edx
        mov rbx, rsi
        mov rsi, rdi
        movsxd rax, dword[selected]
        shl rax, 6
        lea rdi, [names]
        add rdi, rax
        mov ecx, dword[bytes]
        lea rdx, [ini]
        mov r8, rbx
        call get_setting
        test eax, eax
        jne drvinst_LBB7_2
        mov byte[rbx], 0
drvinst_LBB7_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
native_package:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor ebx, ebx
        cmp byte[installer], 47
        jne drvinst_LBB8_3
        lea rsi, [installer]
        xor ebx, ebx
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js drvinst_LBB8_3
        mov r14, rax
        lea rbx, [rbp - 32]
        and qword[rbx], 0
        push 5
        pop rdi
        push 8
        pop rcx
        mov rsi, rax
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov r15, rax
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor r15, 8
        mov rax, 3544421212362126923
        xor rax, qword[rbx]
        xor ebx, ebx
        or rax, r15
        sete bl
        dec ebx
        or ebx, 1
drvinst_LBB8_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
drvinst_L_str:
        db 67,65,85,84,73,79,78,0
drvinst_L_str_1:
        db 73,110,115,116,97,108,108,105,110,103,32,97,100,100,105,116,105,111,110,97,108,32,100,114,105,118,101,114,115,32,99,97,110,32,97,102,102,101,99,116,32,111,112,101,114,97,116,105,110,103,32,115,121,115,116,101,109,32,115,116,97,98,105,108,105,116,121,32,97,110,100,32,109,97,121,32,100,97,109,97,103,101,32,104,97,114,100,119,97,114,101,46,32,79,110,108,121,32,114,117,110,32,112,97,99,107,97,103,101,115,32,121,111,117,32,116,114,117,115,116,46,0
drvinst_L_str_2:
        db 73,32,97,99,99,101,112,116,32,116,104,101,32,114,105,115,107,0
drvinst_L_str_3:
        db 80,97,99,107,97,103,101,115,0
drvinst_L_str_4:
        db 73,110,32,117,115,101,0
drvinst_L_str_5:
        db 82,101,97,100,109,101,0
drvinst_L_str_6:
        db 73,110,115,116,97,108,108,0
        align 4
classes.rel:
        dd drvinst_L_str_9-classes.rel
        dd drvinst_L_str_10-classes.rel
        dd drvinst_L_str_11-classes.rel
        dd drvinst_L_str_12-classes.rel
        dd drvinst_L_str_13-classes.rel
        dd drvinst_L_str_14-classes.rel
        dd drvinst_L_str_15-classes.rel
        dd drvinst_L_str_16-classes.rel
drvinst_L_str_7:
        db 66,111,117,110,100,32,105,110,115,116,97,110,99,101,115,0
drvinst_L_str_8:
        db 70,53,32,114,101,102,114,101,115,104,101,115,32,116,104,101,32,107,101,114,110,101,108,32,115,110,97,112,115,104,111,116,46,0
drvinst_L_str_9:
        db 80,108,97,116,102,111,114,109,0
drvinst_L_str_10:
        db 68,105,115,112,108,97,121,0
drvinst_L_str_11:
        db 73,110,112,117,116,0
drvinst_L_str_12:
        db 83,116,111,114,97,103,101,0
drvinst_L_str_13:
        db 78,101,116,119,111,114,107,0
drvinst_L_str_14:
        db 65,117,100,105,111,0
drvinst_L_str_15:
        db 85,83,66,0
drvinst_L_str_16:
        db 83,101,114,105,97,108,0
drvinst_L_str_17:
        db 47,75,79,76,73,66,82,73,79,83,47,68,82,73,86,69,82,83,47,68,82,86,73,78,70,46,73,78,73,0
drvinst_L_str_18:
        db 1 dup 0
drvinst_L_str_19:
        db 78,111,32,98,111,117,110,100,32,100,114,105,118,101,114,115,46,0
drvinst_L_str_20:
        db 68,114,105,118,101,114,32,99,97,116,97,108,111,103,32,117,110,97,118,97,105,108,97,98,108,101,46,0
drvinst_L_str_21:
        db 105,99,111,110,0
drvinst_L_str_22:
        db 118,101,114,0
drvinst_L_str_23:
        db 100,101,115,99,114,105,112,116,105,111,110,95,101,110,0
drvinst_L_str_24:
        db 114,101,97,100,109,101,0
drvinst_L_str_25:
        db 105,110,115,116,97,108,108,0
drvinst_L_str_26:
        db 78,97,116,105,118,101,32,105,110,115,116,97,108,108,101,114,32,97,118,97,105,108,97,98,108,101,46,0
drvinst_L_str_27:
        db 85,110,115,117,112,112,111,114,116,101,100,32,101,120,101,99,117,116,97,98,108,101,32,102,111,114,109,97,116,46,0
drvinst_L_str_28:
        db 78,97,116,105,118,101,32,105,110,115,116,97,108,108,101,114,32,110,111,116,32,112,97,99,107,97,103,101,100,46,0
drvinst_L_str_29:
        db 47,80,82,79,71,82,65,77,83,47,79,80,69,78,46,66,73,78,0
drvinst_L_str_30:
        db 67,97,110,110,111,116,32,111,112,101,110,32,82,101,97,100,109,101,46,0
drvinst_L_str_31:
        db 73,110,115,116,97,108,108,101,114,32,99,111,117,108,100,32,110,111,116,32,115,116,97,114,116,46,0
drvinst_L_str_32:
        db 73,110,115,116,97,108,108,101,114,32,115,116,97,114,116,101,100,46,0
virtual at drvinst_bss
        align 4
accepted:
        rb 1
        align 4
live:
        rb 4
        align 4
selected:
        rb 4
        align 4
count:
        rb 4
        align 16
readme:
        rb 4096
        align 4
ready:
        rb 4
        align 4
focus:
        rb 4
        align 4
first:
        rb 4
        align 16
snapshot:
        rb 1280
        align 16
names:
        rb 8192
        align 4
icon:
        rb 4
        align 16
version:
        rb 33
        align 16
description:
        rb 1024
        align 16
installer:
        rb 4096
        align 8
notice:
        rb 8
        align 16
ini:
        rb 65536
        align 4
bytes:
        rb 4
end virtual
