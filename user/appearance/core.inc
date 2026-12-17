; Generated native x86-64 assembly.
appearance_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 2097152
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle appearance_LBB0_87
        mov qword[entries], rax
        lea rdi, [directory]
        lea rsi, [appearance_L_str]
        call copy
        mov dword[mode], 2
        xor edi, edi
        call select_page
        lea r13, [pages.rel]
        push 8
        pop r14
appearance_LBB0_2:
        call read_button_style
        xor edi, edi
        xor esi, esi
        mov edx, 560
        mov ecx, 445
        mov r8d, 15790320
        call box
        mov r12d, r14d
        mov rbx, r13
        xor r15d, r15d
appearance_LBB0_3:
        cmp r15, 3
        je appearance_LBB0_5
        movsxd rcx, dword[rbx]
        add rcx, r13
        mov eax, dword[page]
        xor r8d, r8d
        cmp r15, rax
        sete r8b
        mov edi, r12d
        mov esi, r14d
        mov edx, 178
        call button
        inc r15
        add rbx, 4
        add r12d, 182
        jmp appearance_LBB0_3
appearance_LBB0_5:
        mov edi, r14d
        push 50
        pop rsi
        mov edx, 260
        mov ecx, 354
        mov r8d, 16777215
        call box
        mov eax, dword[first]
        movsxd rbx, eax
appearance_LBB0_6:
        movsxd rcx, dword[count]
        cmp rbx, rcx
        jge appearance_LBB0_18
        lea ecx, [rax + 16]
        movsxd rcx, ecx
        cmp rbx, rcx
        jge appearance_LBB0_18
        mov ecx, ebx
        sub ecx, eax
        imul r12d, ecx, 22
        mov r15d, dword[current]
        cmp r15d, ebx
        jne appearance_LBB0_10
        lea esi, [r12 + 51]
        push 9
        pop rdi
        mov edx, 258
        push 22
        pop rcx
        mov r8d, 3303044
        call box
appearance_LBB0_10:
        test rbx, rbx
        je appearance_LBB0_12
        mov rdi, rbx
        shl rdi, 12
        add rdi, qword[entries]
        call leaf
        jmp appearance_LBB0_13
appearance_LBB0_12:
        cmp dword[page], 2
        lea rax, [appearance_L_str_25]
        lea rcx, [appearance_L_str_24]
        cmove rax, rcx
appearance_LBB0_13:
        xor ecx, ecx
appearance_LBB0_14:
        cmp rcx, 30
        je appearance_LBB0_17
        mov dl, byte[rax + rcx]
        test dl, dl
        je appearance_LBB0_17
        mov byte[rbp + rcx - 80], dl
        inc rcx
        jmp appearance_LBB0_14
appearance_LBB0_17:
        add r12d, 54
        cmp r15d, ebx
        mov byte[rbp + rcx - 80], 0
        mov edx, 1184274
        mov eax, 16777215
        cmove edx, eax
        push 16
        pop rdi
        mov esi, r12d
        lea rcx, [rbp - 80]
        call draw_text
        inc rbx
        mov eax, dword[first]
        jmp appearance_LBB0_6
appearance_LBB0_18:
        mov eax, dword[page]
        test eax, eax
        je appearance_LBB0_30
        cmp eax, 1
        jne appearance_LBB0_31
        lea rax, [thumbnail]
        lea rcx, [pixels+113168]
        xor edx, edx
appearance_LBB0_21:
        cmp rdx, 180
        je appearance_LBB0_26
        xor esi, esi
appearance_LBB0_23:
        cmp rsi, 240
        je appearance_LBB0_25
        mov edi, dword[rax + 4*rsi]
        mov dword[rcx + 4*rsi], edi
        inc rsi
        jmp appearance_LBB0_23
appearance_LBB0_25:
        inc rdx
        add rcx, 2240
        add rax, 960
        jmp appearance_LBB0_21
appearance_LBB0_26:
        mov r12d, 292
        mov edi, 292
        mov esi, 242
        mov edx, 1184274
        lea rcx, [appearance_L_str_31]
        call draw_text
        lea rbx, [modes.rel]
        xor r15d, r15d
appearance_LBB0_27:
        cmp r15, 3
        je appearance_LBB0_29
        movsxd rcx, dword[rbx]
        lea rax, [modes.rel]
        add rcx, rax
        mov eax, dword[mode]
        xor r8d, r8d
        cmp r15, rax
        sete r8b
        mov edi, r12d
        mov esi, 264
        push 78
        pop rdx
        call button
        inc r15
        add rbx, 4
        add r12d, 81
        jmp appearance_LBB0_27
appearance_LBB0_29:
        mov edi, 292
        mov esi, 304
        mov edx, 240
        lea rcx, [appearance_L_str_32]
        xor r8d, r8d
        call button
        mov edi, 292
        mov esi, 344
        mov edx, 240
        lea rcx, [appearance_L_str_33]
        jmp appearance_LBB0_32
appearance_LBB0_30:
        push 13
        pop rdi
        push 120
        pop rsi
        lea rdx, [colors]
        push 40
        pop rcx
        xor r8d, r8d
        call native_call
        mov edi, 292
        push 56
        pop rsi
        mov edx, 1184274
        lea rcx, [appearance_L_str_26]
        call draw_text
        mov r8d, dword[colors]
        mov edi, 292
        push 86
        pop rsi
        mov edx, 240
        mov ecx, 134
        call box
        mov r8d, dword[colors+4]
        mov edi, 294
        push 88
        pop rsi
        mov edx, 236
        push 26
        pop rcx
        call box
        mov edx, dword[colors+16]
        mov edi, 302
        push 93
        pop rsi
        lea rcx, [appearance_L_str_27]
        call draw_text
        mov r8d, dword[colors+20]
        mov edi, 294
        push 114
        pop rsi
        mov edx, 236
        push 104
        pop rbx
        mov ecx, ebx
        call box
        mov edx, dword[colors+32]
        mov edi, 304
        mov esi, 130
        lea rcx, [appearance_L_str_28]
        call draw_text
        mov ecx, dword[colors+24]
        lea rdi, [pixels+373056]
        xor esi, esi
        mov edx, ebx
        push 28
        pop r8
        call draw_button
        mov edx, dword[colors+28]
        mov edi, 332
        mov esi, 172
        lea rcx, [appearance_L_str_29]
        call draw_text
        mov edi, 292
        mov esi, 244
        mov edx, 240
        lea rcx, [appearance_L_str_30]
        jmp appearance_LBB0_32
appearance_LBB0_31:
        mov eax, dword[minutes]
        xor edx, edx
        push 10
        pop rcx
        div ecx
        add al, 48
        mov byte[rbp - 80], al
        or dl, 48
        mov byte[rbp - 79], dl
        mov byte[rbp - 78], 0
        mov edi, 292
        push 56
        pop rbx
        mov esi, ebx
        mov edx, 1184274
        lea rcx, [appearance_L_str_34]
        call draw_text
        mov edi, 486
        mov esi, ebx
        mov edx, 1184274
        lea rcx, [rbp - 80]
        call draw_text
        mov edi, 292
        push 91
        pop rsi
        mov edx, 240
        push 6
        pop rcx
        mov r8d, 11184810
        call box
        imul eax, dword[minutes], 228
        add eax, -228
        cdq
        push 89
        pop rcx
        idiv ecx
        lea edi, [rax + 292]
        push 84
        pop rsi
        push 12
        pop rdx
        push 20
        pop rcx
        mov r8d, 3303044
        call box
        mov edi, 292
        mov esi, 128
        push 112
        pop rbx
        mov edx, ebx
        lea rcx, [appearance_L_str_33]
        xor r8d, r8d
        call button
        mov edi, 420
        mov esi, 128
        mov edx, ebx
        lea rcx, [appearance_L_str_35]
appearance_LBB0_32:
        xor r8d, r8d
        call button
        mov rcx, qword[notice]
        push 12
        pop rdi
        mov esi, 416
        mov edx, 1184274
        call draw_text
        mov edi, 560
        mov esi, 445
        call present
        mov esi, 2075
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
        jne appearance_LBB0_87
        test r12b, 1
        je appearance_LBB0_58
        call key_event
        mov ebx, eax
        shr ebx, 8
        cmp ebx, 1
        je appearance_LBB0_87
        add eax, -15104
        cmp eax, 767
        ja appearance_LBB0_37
        lea edi, [rbx - 59]
        call select_page
appearance_LBB0_37:
        cmp ebx, 336
        je appearance_LBB0_47
        cmp ebx, 327
        je appearance_LBB0_43
        cmp ebx, 328
        je appearance_LBB0_45
        cmp ebx, 335
        je appearance_LBB0_44
        cmp ebx, 15
        jne appearance_LBB0_49
        mov eax, dword[page]
        lea edi, [rax + 1]
        cmp eax, 2
        mov eax, 0
        cmove edi, eax
        call select_page
        jmp appearance_LBB0_49
appearance_LBB0_43:
        xor edi, edi
        jmp appearance_LBB0_48
appearance_LBB0_44:
        mov edi, dword[count]
        jmp appearance_LBB0_46
appearance_LBB0_45:
        mov edi, dword[current]
appearance_LBB0_46:
        dec edi
        jmp appearance_LBB0_48
appearance_LBB0_47:
        mov edi, dword[current]
        inc edi
appearance_LBB0_48:
        call choose
appearance_LBB0_49:
        cmp ebx, 331
        sete cl
        mov eax, dword[minutes]
        cmp eax, 2
        setge dl
        and dl, cl
        cmp dl, 1
        jne appearance_LBB0_52
        dec eax
        jmp appearance_LBB0_51
appearance_LBB0_52:
        cmp ebx, 333
        sete cl
        cmp eax, 90
        setl dl
        and dl, cl
        cmp dl, 1
        jne appearance_LBB0_54
        inc eax
appearance_LBB0_51:
        mov dword[minutes], eax
appearance_LBB0_58:
        test r12b, 2
        je appearance_LBB0_84
        call click_event
        cmp eax, -1
        je appearance_LBB0_84
        mov r15d, eax
        movzx ebx, r15w
        mov esi, eax
        shr esi, 16
        lea eax, [rsi - 8]
        cmp eax, 28
        setb cl
        lea eax, [rbx - 8]
        cmp eax, 546
        setb dl
        and dl, cl
        cmp dl, 1
        jne appearance_LBB0_62
        xor edx, edx
        mov cx, 182
        div cx
        movzx edi, ax
        call select_page
        jmp appearance_LBB0_84
appearance_LBB0_62:
        cmp eax, 260
        setb cl
        lea eax, [rsi - 51]
        cmp eax, 352
        setb dl
        and dl, cl
        cmp dl, 1
        jne appearance_LBB0_64
        xor edx, edx
        mov cx, 22
        div cx
        movzx edi, ax
        add edi, dword[first]
        call choose
        jmp appearance_LBB0_84
appearance_LBB0_54:
        cmp ebx, 57
        je appearance_LBB0_57
        cmp ebx, 28
        jne appearance_LBB0_58
        call apply
        jmp appearance_LBB0_58
appearance_LBB0_64:
        lea eax, [rbx - 532]
        cmp eax, -240
        jb appearance_LBB0_84
        mov eax, dword[page]
        test eax, eax
        sete cl
        lea edx, [rsi - 244]
        cmp edx, 28
        setb dl
        and dl, cl
        cmp dl, 1
        mov qword[rbp - 48], rsi
        jne appearance_LBB0_67
        call open_item
        mov rsi, qword[rbp - 48]
        mov eax, dword[page]
appearance_LBB0_67:
        cmp eax, 1
        jne appearance_LBB0_76
        lea eax, [rsi - 264]
        cmp eax, 27
        ja appearance_LBB0_70
        lea eax, [r15 - 36]
        movzx eax, al
        mov cl, 81
        div cl
        movzx eax, al
        mov dword[mode], eax
        call apply
        jmp appearance_LBB0_75
appearance_LBB0_57:
        call open_item
        jmp appearance_LBB0_58
appearance_LBB0_70:
        lea eax, [rsi - 304]
        cmp eax, 27
        ja appearance_LBB0_73
        lea rdi, [directory]
        call pick_folder
        mov rsi, qword[rbp - 48]
        test eax, eax
        je appearance_LBB0_76
        push 1
        pop rdi
        call select_page
        jmp appearance_LBB0_75
appearance_LBB0_73:
        lea eax, [rsi - 344]
        cmp eax, 27
        ja appearance_LBB0_76
        call open_item
appearance_LBB0_75:
        mov rsi, qword[rbp - 48]
appearance_LBB0_76:
        cmp dword[page], 2
        jne appearance_LBB0_84
        lea eax, [rsi - 80]
        cmp eax, 29
        ja appearance_LBB0_79
        imul eax, r15d, 89
        add eax, -25988
        xor edx, edx
        mov cx, 239
        div cx
        inc eax
        movzx eax, ax
        mov dword[minutes], eax
        jmp appearance_LBB0_84
appearance_LBB0_79:
        add esi, -128
        cmp esi, 27
        ja appearance_LBB0_84
        cmp ebx, 403
        ja appearance_LBB0_82
        call open_item
        jmp appearance_LBB0_84
appearance_LBB0_82:
        cmp ebx, 420
        jb appearance_LBB0_84
        call apply
appearance_LBB0_84:
        test r12b, 8
        je appearance_LBB0_2
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je appearance_LBB0_2
        mov eax, dword[current]
        setle cl
        movzx ecx, cl
        lea edi, [rax + 2*rcx]
        dec edi
        call choose
        jmp appearance_LBB0_2
appearance_LBB0_87:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
appearance_LBB1_1:
        mov cl, byte[rsi]
        test cl, cl
        je appearance_LBB1_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp appearance_LBB1_1
appearance_LBB1_3:
        mov byte[rax], 0
        pop rbp
        ret
select_page:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 8216
        and dword[count], 0
        and dword[first], 0
        and dword[current], 0
        mov ebx, edi
        mov dword[page], edi
        lea r14, [appearance_L_str_1]
        mov qword[notice], r14
        call load_settings
        cmp ebx, 2
        jne appearance_LBB2_21
        lea r15, [saver_section]
        lea rsi, [appearance_L_str_2]
        lea rdx, [active]
        mov rdi, r15
        mov ecx, 4096
        call get
        lea rsi, [appearance_L_str_3]
        lea rbx, [rbp - 4160]
        push 12
        pop rcx
        mov rdi, r15
        mov rdx, rbx
        call get
        and dword[minutes], 0
        xor eax, eax
appearance_LBB2_2:
        mov cl, byte[rbx]
        test cl, cl
        je appearance_LBB2_7
        cmp cl, 48
        jl appearance_LBB2_8
        cmp cl, 57
        ja appearance_LBB2_8
        cmp eax, 90
        jg appearance_LBB2_8
        imul edx, eax, 10
        add cl, -48
        movzx eax, cl
        add eax, edx
        mov dword[minutes], eax
        inc rbx
        jmp appearance_LBB2_2
appearance_LBB2_21:
        test ebx, ebx
        lea rax, [appearance_L_str_7]
        lea rsi, [appearance_L_str_8]
        cmove rsi, rax
        lea r15, [style]
        lea rax, [appearance_L_str_9]
        lea r12, [appearance_L_str_10]
        cmove r12, rax
        lea r14, [rbp - 8256]
        mov rdi, r15
        mov rdx, r14
        mov ecx, 4096
        call get
        lea rdx, [active]
        mov rdi, r15
        mov rsi, r12
        mov ecx, 4096
        call get
        cmp ebx, 1
        jne appearance_LBB2_25
        cmp byte[active], 92
        jne appearance_LBB2_25
        lea rdi, [active]
        call length
        cmp eax, 4
        jl appearance_LBB2_25
        movzx eax, byte[active+1]
        lea rdi, [active]
        lea ecx, [rax - 65]
        lea edx, [rax + 32]
        cmp cl, 26
        movzx ecx, dl
        cmovae ecx, eax
        xor eax, eax
        cmp cl, 116
        sete al
        mov dword[mode], eax
        lea rsi, [active+4]
        call copy
appearance_LBB2_25:
        test ebx, ebx
        lea rax, [appearance_L_str_11]
        lea rsi, [appearance_L_str_12]
        cmove rsi, rax
        lea rax, [appearance_L_str_13]
        lea r15, [directory]
        cmove r15, rax
        cmp byte[rbp - 8256], 47
        lea rdi, [appearance_L_str_1]
        cmove rsi, r14
        call append_entry
        lea r14, [rbp - 4160]
        mov rdi, r14
        mov rsi, r15
        call copy
        cmp rax, r14
        je appearance_LBB2_56
        cmp byte[rax - 1], 47
        je appearance_LBB2_28
        lea rsi, [appearance_L_str_14]
        mov rdi, rax
        call copy
appearance_LBB2_28:
        push 4
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js appearance_LBB2_56
        mov r15, rax
        lea r12, [record]
appearance_LBB2_30:
        cmp dword[count], 511
        jg appearance_LBB2_55
        mov r8d, 1024
        push 13
        pop rdi
        push 105
        pop rsi
        mov rdx, r15
        mov rcx, r12
        call native_call
        cmp rax, 1024
        jne appearance_LBB2_55
        test byte[record], 16
        jne appearance_LBB2_30
        cmp byte[record+32], 0
        lea r13, [record+32]
        jne appearance_LBB2_37
        xor ecx, ecx
        push -11
        pop rax
appearance_LBB2_35:
        movsxd rsi, ecx
        test rax, rax
        je appearance_LBB2_36
        mov dl, byte[rax + r12 + 27]
        cmp dl, 32
        je appearance_LBB2_44
        cmp rax, -3
        jne appearance_LBB2_43
        lea ecx, [rsi + 1]
        mov byte[rbp + rsi - 53], 46
appearance_LBB2_43:
        movsxd rsi, ecx
        inc ecx
        mov byte[rbp + rsi - 53], dl
appearance_LBB2_44:
        inc rax
        jmp appearance_LBB2_35
appearance_LBB2_36:
        mov byte[rbp + rsi - 53], 0
        lea r13, [rbp - 53]
appearance_LBB2_37:
        lea rax, [r13 + 1]
        lea r14, [appearance_L_str_1]
appearance_LBB2_38:
        mov cl, byte[rax - 1]
        test cl, cl
        je appearance_LBB2_45
        cmp cl, 46
        cmove r14, rax
        inc rax
        jmp appearance_LBB2_38
appearance_LBB2_45:
        cmp dword[page], 0
        lea rsi, [appearance_L_str_15]
        je appearance_LBB2_53
        mov rdi, r14
        lea rsi, [appearance_L_str_16]
        call same
        test eax, eax
        jne appearance_LBB2_54
        mov rdi, r14
        lea rsi, [appearance_L_str_17]
        call same
        test eax, eax
        jne appearance_LBB2_54
        mov rdi, r14
        lea rsi, [appearance_L_str_18]
        call same
        test eax, eax
        jne appearance_LBB2_54
        mov rdi, r14
        lea rsi, [appearance_L_str_19]
        call same
        test eax, eax
        jne appearance_LBB2_54
        mov rdi, r14
        lea rsi, [appearance_L_str_20]
        call same
        test eax, eax
        jne appearance_LBB2_54
        mov rdi, r14
        lea rsi, [appearance_L_str_21]
        call same
        test eax, eax
        jne appearance_LBB2_54
        mov rdi, r14
        lea rsi, [appearance_L_str_22]
        call same
        lea rsi, [appearance_L_str_23]
        test eax, eax
        jne appearance_LBB2_54
appearance_LBB2_53:
        mov rdi, r14
        call same
        test eax, eax
        je appearance_LBB2_30
appearance_LBB2_54:
        lea rdi, [rbp - 4160]
        mov rsi, r13
        call append_entry
        jmp appearance_LBB2_30
appearance_LBB2_55:
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
appearance_LBB2_56:
        cmp byte[active], 47
        jne appearance_LBB2_60
        cmp dword[current], 0
        jne appearance_LBB2_60
        mov rdi, qword[entries]
        lea rsi, [active]
        call same
        test eax, eax
        jne appearance_LBB2_60
        lea rdi, [appearance_L_str_1]
        lea rsi, [active]
        call append_entry
appearance_LBB2_60:
        cmp ebx, 1
        jne appearance_LBB2_62
        call preview
appearance_LBB2_62:
        mov eax, dword[current]
        cmp eax, 16
        jl appearance_LBB2_64
        add eax, -15
        mov dword[first], eax
appearance_LBB2_64:
        add rsp, 8216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
appearance_LBB2_7:
        add eax, -91
        cmp eax, -91
        ja appearance_LBB2_9
appearance_LBB2_8:
        mov dword[minutes], 10
appearance_LBB2_9:
        lea rdi, [saver_section]
        lea rsi, [appearance_L_str_4]
        lea rbx, [available]
        mov rdx, rbx
        mov ecx, 4097
        call get
        cmp byte[available], 0
        jne appearance_LBB2_11
        lea rdi, [available]
        lea rsi, [appearance_L_str_5]
        call copy
appearance_LBB2_11:
        mov rdi, r14
        mov rsi, r14
        call append_entry
        mov rdi, rbx
        call length
        push -1
        pop r15
        lea r12, [appearance_L_str_6]
appearance_LBB2_12:
        test eax, eax
        js appearance_LBB2_62
        mov r13d, eax
        je appearance_LBB2_15
        lea eax, [r13 - 1]
        cmp byte[rax + rbx], 124
        jne appearance_LBB2_12
appearance_LBB2_15:
        mov esi, r13d
        mov al, byte[rsi + rbx]
        test al, al
        je appearance_LBB2_19
        mov rdi, r14
        cmp al, 47
        je appearance_LBB2_18
        mov rdi, r12
appearance_LBB2_18:
        add rsi, rbx
        call append_entry
appearance_LBB2_19:
        mov eax, r15d
        test r13d, r13d
        je appearance_LBB2_12
        dec r13d
        mov byte[r13 + rbx], 0
        mov eax, r13d
        jmp appearance_LBB2_12
choose:
        push rbp
        mov rbp, rsp
        test edi, edi
        js appearance_LBB3_5
        cmp edi, dword[count]
        jge appearance_LBB3_5
        mov dword[current], edi
        mov eax, dword[first]
        cmp edi, eax
        setge dl
        cmovl eax, edi
        lea ecx, [rax + 16]
        cmp edi, ecx
        setl sil
        test dl, sil
        jne appearance_LBB3_4
        lea edx, [rdi - 15]
        cmp edi, ecx
        cmovge eax, edx
        mov dword[first], eax
appearance_LBB3_4:
        lea rax, [appearance_L_str_1]
        mov qword[notice], rax
        cmp dword[page], 2
        jne appearance_LBB3_6
appearance_LBB3_5:
        pop rbp
        ret
appearance_LBB3_6:
        pop rbp
        jmp apply
apply:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 4096
        movsxd r14, dword[current]
        mov rbx, r14
        shl rbx, 12
        add rbx, qword[entries]
        lea rax, [appearance_L_str_42]
        mov qword[notice], rax
        mov eax, dword[page]
        cmp eax, 1
        je appearance_LBB4_5
        test eax, eax
        jne appearance_LBB4_8
        mov rdi, rbx
        call install_skin
        test eax, eax
        je appearance_LBB4_17
        lea rax, [appearance_L_str_43]
        jmp appearance_LBB4_4
appearance_LBB4_5:
        mov rdi, rbx
        call length
        cmp eax, 4093
        jge appearance_LBB4_16
        mov rdi, rbx
        call leaf
        test r14d, r14d
        sete dl
        mov ecx, dword[mode]
        cmp ecx, 1
        sete sil
        or sil, dl
        je appearance_LBB4_21
        lea rsi, [appearance_L_str_45]
        jmp appearance_LBB4_24
appearance_LBB4_8:
        mov ecx, dword[minutes]
        xor edi, edi
        push 10
        pop rsi
        cmp ecx, 10
        jl appearance_LBB4_10
        mov eax, ecx
        xor edx, edx
        div esi
        add al, 48
        mov byte[rbp - 4112], al
        push 1
        pop rdi
appearance_LBB4_10:
        mov eax, ecx
        xor edx, edx
        div esi
        or dl, 48
        mov eax, edi
        mov byte[rbp + rax - 4112], dl
        mov byte[rbp + rax - 4111], 0
        call load_settings
        test eax, eax
        je appearance_LBB4_29
        lea rdi, [saver_section]
        lea rsi, [appearance_L_str_2]
        mov rdx, rbx
        call put
        test eax, eax
        je appearance_LBB4_29
        lea rdi, [saver_section]
        lea rsi, [appearance_L_str_3]
        lea rdx, [rbp - 4112]
        call put
        test eax, eax
        je appearance_LBB4_29
        call commit
        test eax, eax
        je appearance_LBB4_29
        push 13
        pop rdi
        push 125
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne appearance_LBB4_29
        call saved
        jmp appearance_LBB4_29
appearance_LBB4_16:
        lea rax, [appearance_L_str_44]
appearance_LBB4_4:
        mov qword[notice], rax
        jmp appearance_LBB4_29
appearance_LBB4_17:
        call load_settings
        test eax, eax
        je appearance_LBB4_29
        lea rdi, [style]
        lea rsi, [appearance_L_str_9]
        mov rdx, rbx
        call put
        test eax, eax
        je appearance_LBB4_29
        call commit
        test eax, eax
        je appearance_LBB4_29
        add rsp, 4096
        pop rbx
        pop r14
        pop rbp
        jmp saved
appearance_LBB4_21:
        lea rsi, [appearance_L_str_46]
        cmp ecx, 2
        jne appearance_LBB4_24
        cmp byte[rax], 84
        jne appearance_LBB4_24
        cmp byte[rax + 1], 95
        lea rax, [appearance_L_str_45]
        lea rsi, [appearance_L_str_46]
        cmove rsi, rax
appearance_LBB4_24:
        lea r14, [rbp - 4112]
        mov rdi, r14
        call copy
        mov rdi, rax
        mov rsi, rbx
        call copy
        lea rdx, [appearance_L_str_47]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle appearance_LBB4_26
        mov rdi, rax
        call wait_result
        test eax, eax
        je appearance_LBB4_27
appearance_LBB4_26:
        lea rax, [appearance_L_str_48]
        mov qword[notice], rax
        jmp appearance_LBB4_28
appearance_LBB4_27:
        call saved
appearance_LBB4_28:
        call preview
appearance_LBB4_29:
        add rsp, 4096
        pop rbx
        pop r14
        pop rbp
        ret
open_item:
        mov ecx, dword[current]
        mov eax, dword[page]
        mov edx, eax
        xor edx, 2
        or edx, ecx
        je appearance_LBB5_3
        push rbp
        mov rbp, rsp
        movsxd rsi, ecx
        shl rsi, 12
        add rsi, qword[entries]
        cmp eax, 1
        lea rcx, [appearance_L_str_47]
        cmovne rcx, rsi
        test eax, eax
        lea rdx, [appearance_L_str_51]
        cmovne rdx, rcx
        cmp eax, 2
        lea rcx, [appearance_L_str_52]
        cmovne rcx, rsi
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        pop rbp
        jle appearance_LBB5_2
appearance_LBB5_3:
        ret
appearance_LBB5_2:
        lea rax, [appearance_L_str_53]
        mov qword[notice], rax
        ret
load_settings:
        push rbp
        mov rbp, rsp
        lea rdi, [ini_path]
        lea rsi, [data]
        mov edx, 4096
        call load_bounded
        xor ecx, ecx
        cmp eax, -3
        cmove eax, ecx
        mov dword[bytes], eax
        not eax
        shr eax, 31
        pop rbp
        ret
get:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov r9d, ecx
        mov rbx, rdx
        mov ecx, dword[bytes]
        test ecx, ecx
        js appearance_LBB7_2
        lea rdx, [data]
        mov r8, rbx
        call get_setting
        test eax, eax
        jne appearance_LBB7_3
appearance_LBB7_2:
        mov byte[rbx], 0
appearance_LBB7_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
append_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        movsxd r12, dword[count]
        cmp r12, 512
        je appearance_LBB8_5
        mov rbx, rsi
        mov r14, rdi
        call length
        mov r15d, eax
        mov rdi, rbx
        call length
        add eax, r15d
        cmp eax, 4095
        jg appearance_LBB8_5
        mov r15, r12
        shl r15, 12
        add r15, qword[entries]
        mov rdi, r15
        mov rsi, r14
        call copy
        mov rdi, rax
        mov rsi, rbx
        call copy
        lea rsi, [active]
        mov rdi, r15
        call same
        test eax, eax
        je appearance_LBB8_4
        mov dword[current], r12d
appearance_LBB8_4:
        lea eax, [r12 + 1]
        mov dword[count], eax
appearance_LBB8_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
appearance_LBB9_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne appearance_LBB9_1
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor edx, edx
appearance_LBB10_1:
        mov r9b, byte[rdi + rdx]
        mov r8b, byte[rsi + rdx]
        movzx eax, r9b
        movzx ecx, r8b
        test r9b, r9b
        je appearance_LBB10_2
        lea r8d, [rax - 65]
        lea r9d, [rax + 32]
        cmp r8b, 26
        movzx r10d, r9b
        cmovae r10d, eax
        lea r9d, [rcx - 65]
        lea r8d, [rcx + 32]
        cmp r9b, 26
        movzx r11d, r8b
        cmovae r11d, ecx
        cmp r10b, r11b
        jne appearance_LBB10_3
        inc rdx
        jmp appearance_LBB10_1
appearance_LBB10_2:
        lea r9d, [r8 - 65]
        add r8b, 32
appearance_LBB10_3:
        lea edx, [rax - 65]
        lea esi, [rax + 32]
        cmp dl, 26
        movzx edx, sil
        cmovae edx, eax
        cmp r9b, 26
        movzx eax, r8b
        cmovb ecx, eax
        xor eax, eax
        cmp dl, cl
        sete al
        pop rbp
        ret
preview:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea r12, [thumbnail]
        xor r13d, r13d
        lea rbx, [scan]
        push 126
        pop r15
        mov r14d, 240
appearance_LBB11_1:
        cmp r13, 180
        je appearance_LBB11_7
        imul eax, r13d, 768
        xor edx, edx
        mov ecx, 180
        div ecx
        mov r8d, 4096
        push 13
        pop rdi
        mov rsi, r15
        mov rdx, rbx
        mov rcx, rax
        call native_call
        test rax, rax
        js appearance_LBB11_7
        mov rsi, r12
        xor ecx, ecx
appearance_LBB11_4:
        cmp rcx, 245760
        je appearance_LBB11_5
        mov eax, ecx
        xor edx, edx
        div r14d
        mov eax, dword[rbx + 4*rax]
        mov dword[rsi], eax
        add rcx, 1024
        add rsi, 4
        jmp appearance_LBB11_4
appearance_LBB11_5:
        inc r13
        add r12, 960
        jmp appearance_LBB11_1
appearance_LBB11_7:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        movsxd rsi, esi
        movsxd rcx, ecx
        imul rdi, rsi, 2240
        lea r9, [rdi + 4*rax]
        lea rdi, [pixels]
        add rdi, r9
appearance_LBB12_1:
        mov r9, rdi
        mov r10, rax
        cmp rsi, rcx
        jge appearance_LBB12_5
        jmp appearance_LBB12_2
appearance_LBB12_4:
        mov dword[r9], r8d
        inc r10
        add r9, 4
appearance_LBB12_2:
        cmp r10, rdx
        jb appearance_LBB12_4
        inc rsi
        add rdi, 2240
        jmp appearance_LBB12_1
appearance_LBB12_5:
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rcx
        mov r12d, edx
        mov r14d, esi
        imul eax, esi, 560
        lea rcx, [pixels]
        lea rax, [rcx + 4*rax]
        movsxd r15, edi
        lea rdi, [rax + 4*r15]
        test r8d, r8d
        mov eax, 14475495
        mov ecx, 3303044
        cmove ecx, eax
        mov eax, 1184274
        mov r13d, 16777215
        cmove r13d, eax
        push 28
        pop r8
        xor esi, esi
        call draw_button
        mov rdi, rbx
        call length
        shl eax, 3
        sub r12d, eax
        push 2
        pop rcx
        mov eax, r12d
        cdq
        idiv ecx
        add r15d, eax
        add r14d, 6
        mov edi, r15d
        mov esi, r14d
        mov edx, r13d
        mov rcx, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
leaf:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        lea rcx, [rdi + 1]
appearance_LBB14_1:
        mov dl, byte[rcx - 1]
        test dl, dl
        je appearance_LBB14_3
        cmp dl, 47
        cmove rax, rcx
        inc rcx
        jmp appearance_LBB14_1
appearance_LBB14_3:
        pop rbp
        ret
put:
        push rbp
        mov rbp, rsp
        mov r8, rdx
        mov rdx, rsi
        mov rsi, rdi
        mov ecx, dword[bytes]
        lea rdi, [data]
        mov r9d, 4096
        call ini_store
        mov dword[bytes], eax
        not eax
        shr eax, 31
        pop rbp
        ret
commit:
        push rbp
        mov rbp, rsp
        movsxd r8, dword[bytes]
        lea rdx, [ini_path]
        lea rcx, [data]
        push 11
        pop rdi
        xor esi, esi
        call native_call
        xor ecx, ecx
        test rax, rax
        sete cl
        mov eax, ecx
        pop rbp
        ret
saved:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 152
        push 13
        pop rdi
        push 29
        pop rsi
        lea rbx, [rbp - 160]
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp dword[rbx + 12], 2
        lea rcx, [appearance_L_str_49]
        lea rdx, [appearance_L_str_50]
        cmovne rcx, rdx
        test rax, rax
        cmovne rcx, rdx
        mov qword[notice], rcx
        add rsp, 152
        pop rbx
        pop rbp
        ret
appearance_L_str:
        db 47,75,79,76,73,66,82,73,79,83,47,82,69,83,47,87,65,76,76,80,65,80,69,82,83,0
appearance_L_str_1:
        db 1 dup 0
saver_section:
        db 115,99,114,101,101,110,115,97,118,101,114,0
appearance_L_str_2:
        db 112,114,111,103,114,97,109,0
appearance_L_str_3:
        db 116,105,109,101,111,117,116,0
appearance_L_str_4:
        db 97,118,97,105,108,97,98,108,101,0
appearance_L_str_5:
        db 51,100,47,99,114,111,119,110,115,99,114,124,100,101,109,111,115,47,119,101,98,124,100,101,109,111,115,47,122,101,114,111,108,105,110,101,124,100,101,109,111,115,47,115,112,105,114,97,108,0
appearance_L_str_6:
        db 47,115,121,115,47,0
style:
        db 115,116,121,108,101,0
appearance_L_str_7:
        db 100,101,102,97,117,108,116,95,115,107,105,110,0
appearance_L_str_8:
        db 100,101,102,97,117,108,116,95,119,97,108,108,112,0
appearance_L_str_9:
        db 115,107,105,110,0
appearance_L_str_10:
        db 98,103,95,112,97,114,97,109,0
appearance_L_str_11:
        db 47,83,89,83,47,68,69,70,65,85,76,84,46,83,75,78,0
appearance_L_str_12:
        db 47,83,89,83,47,72,79,77,69,46,80,78,71,0
appearance_L_str_13:
        db 47,75,79,76,73,66,82,73,79,83,47,82,69,83,47,83,75,73,78,83,0
        align 16
ini_path:
        db 47,83,69,84,84,73,78,71,83,47,83,89,83,84,69,77,46,73,78,73,0
appearance_L_str_14:
        db 47,0
appearance_L_str_15:
        db 115,107,110,0
appearance_L_str_16:
        db 112,110,103,0
appearance_L_str_17:
        db 106,112,103,0
appearance_L_str_18:
        db 106,112,101,103,0
appearance_L_str_19:
        db 98,109,112,0
appearance_L_str_20:
        db 103,105,102,0
appearance_L_str_21:
        db 112,99,120,0
appearance_L_str_22:
        db 116,103,97,0
appearance_L_str_23:
        db 112,112,109,0
        align 4
pages.rel:
        dd appearance_L_str_36-pages.rel
        dd appearance_L_str_37-pages.rel
        dd appearance_L_str_38-pages.rel
appearance_L_str_24:
        db 91,68,105,115,97,98,108,101,93,0
appearance_L_str_25:
        db 91,68,101,102,97,117,108,116,93,0
appearance_L_str_26:
        db 67,111,109,112,111,110,101,110,116,115,32,80,114,101,118,105,101,119,0
appearance_L_str_27:
        db 87,105,110,100,111,119,0
appearance_L_str_28:
        db 87,105,110,100,111,119,32,116,101,120,116,0
appearance_L_str_29:
        db 66,117,116,116,111,110,0
appearance_L_str_30:
        db 83,107,105,110,32,67,111,110,102,105,103,0
appearance_L_str_31:
        db 80,105,99,116,117,114,101,32,77,111,100,101,0
        align 4
modes.rel:
        dd appearance_L_str_39-modes.rel
        dd appearance_L_str_40-modes.rel
        dd appearance_L_str_41-modes.rel
appearance_L_str_32:
        db 83,101,108,101,99,116,32,102,111,108,100,101,114,0
appearance_L_str_33:
        db 86,105,101,119,0
appearance_L_str_34:
        db 87,97,105,116,32,105,110,32,109,105,110,117,116,101,115,0
appearance_L_str_35:
        db 83,101,116,0
appearance_L_str_36:
        db 83,107,105,110,115,0
appearance_L_str_37:
        db 87,97,108,108,112,97,112,101,114,115,0
appearance_L_str_38:
        db 83,99,114,101,101,110,115,97,118,101,114,0
appearance_L_str_39:
        db 83,116,114,101,116,99,104,0
appearance_L_str_40:
        db 84,105,108,101,100,0
appearance_L_str_41:
        db 65,117,116,111,0
appearance_L_str_42:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,115,101,116,116,105,110,103,115,46,0
appearance_L_str_43:
        db 67,97,110,110,111,116,32,108,111,97,100,32,115,107,105,110,46,0
appearance_L_str_44:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,32,102,111,114,32,75,73,86,46,0
appearance_L_str_45:
        db 92,116,32,0
appearance_L_str_46:
        db 92,115,32,0
appearance_L_str_47:
        db 47,115,121,115,47,109,101,100,105,97,47,107,105,118,0
appearance_L_str_48:
        db 67,111,117,108,100,32,110,111,116,32,97,112,112,108,121,32,111,114,32,115,97,118,101,32,116,104,101,32,119,97,108,108,112,97,112,101,114,46,0
appearance_L_str_49:
        db 83,97,118,101,100,32,111,110,32,82,65,77,32,100,105,115,107,32,117,110,116,105,108,32,115,104,117,116,100,111,119,110,46,0
appearance_L_str_50:
        db 83,101,116,116,105,110,103,115,32,115,97,118,101,100,46,0
appearance_L_str_51:
        db 47,115,121,115,47,115,107,105,110,99,102,103,0
appearance_L_str_52:
        db 64,115,115,0
appearance_L_str_53:
        db 67,97,110,110,111,116,32,111,112,101,110,32,115,101,108,101,99,116,105,111,110,46,0
virtual at appearance_bss
        align 8
entries:
        rb 8
        align 16
directory:
        rb 4096
        align 4
mode:
        rb 4
        align 4
page:
        rb 4
        align 4
current:
        rb 4
        align 4
count:
        rb 4
        align 4
minutes:
        rb 4
        align 4
first:
        rb 4
        align 8
notice:
        rb 8
        align 16
active:
        rb 4096
        align 16
available:
        rb 4097
        align 16
data:
        rb 4096
        align 4
bytes:
        rb 4
        align 16
record:
        rb 1024
        align 16
scan:
        rb 4096
        align 16
thumbnail:
        rb 172800
        align 16
colors:
        rb 40
end virtual
