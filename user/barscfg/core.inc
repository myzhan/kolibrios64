; Generated native x86-64 assembly.
barscfg_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        lea r13, [dock_config]
        push 13
        pop rdi
        push 95
        pop rsi
        push 6
        pop rdx
        mov rcx, r13
        xor r8d, r8d
        call native_call
        push 1
        pop r12
        test rax, rax
        js barscfg_LBB0_144
        lea rcx, [taskbar_config]
        push 13
        pop rdi
        push 96
        pop rsi
        xor edx, edx
        xor r8d, r8d
        call native_call
        test rax, rax
        js barscfg_LBB0_144
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 29164220
        mov ecx, 7274646
        xor r8d, r8d
        call native_call
        test rax, rax
        js barscfg_LBB0_144
        lea rdx, [barscfg_L_str]
        push 13
        pop rbx
        push 35
        pop rsi
        push 6
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 10
        pop rbx
barscfg_LBB0_4:
        call poll_file_dialog
        test eax, eax
        je barscfg_LBB0_10
        mov edi, dword[browse_pin]
        imul rax, rdi, 8232
        lea rdx, [rax + r13]
        add rdx, 56
        xor ecx, ecx
        lea r8, [dialog_path]
barscfg_LBB0_6:
        cmp rcx, 4095
        je barscfg_LBB0_9
        mov sil, byte[rcx + r8]
        test sil, sil
        je barscfg_LBB0_9
        mov byte[rdx + rcx], sil
        inc rcx
        jmp barscfg_LBB0_6
barscfg_LBB0_9:
        add rax, r13
        mov byte[rcx + rax + 56], 0
        call select_pin
        mov dword[edit_field], 2
barscfg_LBB0_10:
        xor edi, edi
        xor esi, esi
        mov edx, 700
        mov ecx, 445
        mov r8d, 15790320
        call box
        cmp dword[taskbar_page], 0
        je barscfg_LBB0_18
        lea r15, [bar_options.rel]
        xor r12d, r12d
        mov r13d, 14869736
barscfg_LBB0_12:
        cmp r12, 10
        je barscfg_LBB0_14
        mov rax, r12
        sub rax, 5
        mov ebx, 0
        mov ecx, 301
        cmovae ebx, ecx
        cmovb eax, r12d
        lea edi, [rbx + 17]
        imul r14d, eax, 36
        mov eax, dword[taskbar_config+4]
        bt eax, r12d
        mov ecx, 14348026
        cmovae ecx, r13d
        lea esi, [r14 + 22]
        lea r8, [barscfg_L_str_10]
        lea rax, [barscfg_L_str_11]
        cmovae r8, rax
        mov edx, 278
        call button
        add ebx, 53
        add r14d, 25
        movsxd rcx, dword[r15]
        lea rax, [bar_options.rel]
        add rcx, rax
        mov edi, ebx
        mov esi, r14d
        mov edx, 1184274
        call draw_text
        inc r12
        add r15, 4
        jmp barscfg_LBB0_12
barscfg_LBB0_14:
        xor r13d, r13d
        lea r15, [bar_sizes.rel]
barscfg_LBB0_15:
        cmp r13, 120
        je barscfg_LBB0_17
        xor eax, eax
        cmp r13, 40
        setne al
        lea rax, [4*rax + 12]
        test r13, r13
        push 8
        pop rcx
        cmove rax, rcx
        lea rcx, [taskbar_config]
        mov ebx, dword[rax + rcx]
        mov eax, ebx
        xor edx, edx
        push 10
        pop rcx
        div ecx
        add al, 48
        mov byte[rbp - 96], al
        or dl, 48
        mov byte[rbp - 95], dl
        mov byte[rbp - 94], 0
        movsxd rcx, dword[r15]
        lea rax, [bar_sizes.rel]
        add rcx, rax
        lea r14d, [r13 + 216]
        push 17
        pop rdi
        mov qword[rbp - 56], r15
        mov esi, r14d
        mov edx, 1184274
        call draw_text
        lea r12d, [r13 + 213]
        mov edi, 204
        mov esi, r12d
        push 25
        pop r15
        mov edx, r15d
        mov ecx, 14869736
        lea r8, [barscfg_L_str_12]
        call button
        cmp ebx, 10
        lea rcx, [rbp - 96]
        lea rax, [rbp - 95]
        cmovb rcx, rax
        mov edi, 244
        mov esi, r14d
        mov edx, 1184274
        call draw_text
        mov edi, 280
        mov esi, r12d
        mov edx, r15d
        mov ecx, 14869736
        lea r8, [barscfg_L_str_13]
        call button
        mov r15, qword[rbp - 56]
        add r15, 4
        add r13, 40
        jmp barscfg_LBB0_15
barscfg_LBB0_17:
        mov edi, 318
        mov esi, 216
        mov edx, 1184274
        lea rcx, [barscfg_L_str_14]
        call draw_text
        mov eax, dword[taskbar_config+20]
        lea rcx, [keyboard_layouts.rel]
        movsxd r8, dword[rcx + 4*rax]
        add r8, rcx
        mov edi, 318
        mov esi, 253
        mov edx, 175
        mov ecx, 14869736
        call button
        mov edi, 318
        mov esi, 293
        mov edx, 235
        mov ecx, 14869736
        lea r8, [barscfg_L_str_15]
        call button
        push 17
        pop rdi
        mov esi, 370
        mov edx, 1184274
        lea rcx, [barscfg_L_str_16]
        call draw_text
        lea r13, [dock_config]
        jmp barscfg_LBB0_35
barscfg_LBB0_18:
        mov eax, dword[selected]
        imul rsi, rax, 8232
        mov ecx, dword[rsi + r13 + 16]
        cmp ecx, 100
        jb barscfg_LBB0_20
        mov eax, ecx
        xor edx, edx
        push 100
        pop rdi
        div edi
        add al, 48
        mov byte[rbp - 44], al
        push 1
        pop rdi
        jmp barscfg_LBB0_21
barscfg_LBB0_20:
        xor edi, edi
        cmp ecx, 10
        jb barscfg_LBB0_22
barscfg_LBB0_21:
        mov eax, ecx
        xor edx, edx
        div ebx
        xor edx, edx
        div ebx
        or dl, 48
        mov eax, edi
        inc edi
        mov byte[rbp + rax - 44], dl
barscfg_LBB0_22:
        lea r14, [rsi + r13]
        add r14, 16
        mov eax, ecx
        xor edx, edx
        div ebx
        or dl, 48
        mov eax, edi
        mov byte[rbp + rax - 44], dl
        mov byte[rbp + rax - 43], 0
        push 17
        pop rdi
        push 18
        pop rsi
        mov edx, 1184274
        lea rcx, [barscfg_L_str_39]
        call draw_text
        mov ebx, 151
        lea r15, [edges.rel]
        xor r12d, r12d
barscfg_LBB0_23:
        cmp r12, 5
        je barscfg_LBB0_25
        mov eax, dword[dock_config+4]
        cmp r12, rax
        mov ecx, 14869736
        mov eax, 14348026
        cmove ecx, eax
        movsxd r8, dword[r15]
        lea rax, [edges.rel]
        add r8, rax
        mov edi, ebx
        push 14
        pop rsi
        push 98
        pop rdx
        call button
        inc r12
        add r15, 4
        add ebx, 105
        jmp barscfg_LBB0_23
barscfg_LBB0_25:
        test byte[dock_config+8], 1
        lea r8, [barscfg_L_str_40]
        lea rax, [barscfg_L_str_41]
        cmove r8, rax
        push 17
        pop rbx
        mov edi, ebx
        push 50
        pop r15
        mov esi, r15d
        mov edx, 137
        mov ecx, 14869736
        call button
        test byte[dock_config+8], 2
        lea r8, [barscfg_L_str_42]
        lea rax, [barscfg_L_str_43]
        cmove r8, rax
        mov edi, 165
        mov esi, r15d
        mov edx, 161
        mov ecx, 14869736
        call button
        cmp dword[r14 + 4], 1
        lea r8, [barscfg_L_str_45]
        lea rax, [barscfg_L_str_44]
        cmove r8, rax
        mov edi, 340
        mov esi, r15d
        mov edx, 243
        mov ecx, 14869736
        call button
        mov edi, ebx
        push 90
        pop rsi
        mov edx, 1184274
        lea rcx, [barscfg_L_str_46]
        call draw_text
        mov edi, ebx
        push 114
        pop rsi
        mov edx, 225
        mov ecx, 242
        mov r8d, 16777215
        call box
        xor ebx, ebx
        lea r15, [barscfg_L_str_47]
barscfg_LBB0_26:
        cmp ebx, 11
        je barscfg_LBB0_34
        mov eax, dword[list_top]
        add eax, ebx
        cmp eax, dword[dock_config+12]
        jae barscfg_LBB0_34
        imul rcx, rax, 8232
        add rcx, r13
        add rcx, 24
        xor edx, edx
barscfg_LBB0_29:
        cmp rdx, 26
        je barscfg_LBB0_32
        mov sil, byte[rcx + rdx]
        test sil, sil
        je barscfg_LBB0_33
        mov byte[rbp + rdx - 96], sil
        inc rdx
        jmp barscfg_LBB0_29
barscfg_LBB0_32:
        push 26
        pop rcx
        mov edx, ecx
barscfg_LBB0_33:
        imul esi, ebx, 22
        add esi, 114
        cmp eax, dword[selected]
        mov eax, edx
        mov byte[rbp + rax - 96], 0
        mov ecx, 16777215
        mov eax, 14348026
        cmove ecx, eax
        test edx, edx
        lea r8, [rbp - 96]
        cmove r8, r15
        push 17
        pop rdi
        mov edx, 225
        call button
        inc ebx
        jmp barscfg_LBB0_26
barscfg_LBB0_34:
        mov edi, 269
        push 90
        pop rsi
        mov edx, 1184274
        lea rcx, [barscfg_L_str_48]
        call draw_text
        lea rdx, [r14 + 8]
        push 114
        pop rdi
        push 1
        pop rsi
        call field
        mov edi, 269
        mov esi, 151
        mov edx, 1184274
        lea rcx, [barscfg_L_str_49]
        call draw_text
        lea rdx, [r14 + 40]
        mov edi, 174
        push 2
        pop rsi
        call field
        mov edi, 269
        mov esi, 203
        push 94
        pop rdx
        mov ecx, 14869736
        lea r8, [barscfg_L_str_50]
        call button
        mov edi, 269
        mov esi, 238
        mov edx, 1184274
        lea rcx, [barscfg_L_str_51]
        call draw_text
        add r14, 4136
        mov edi, 261
        push 3
        pop rsi
        mov rdx, r14
        call field
        mov edi, 269
        mov esi, 300
        mov edx, 1184274
        lea rcx, [barscfg_L_str_52]
        call draw_text
        mov edi, 323
        push 4
        pop rsi
        lea rdx, [rbp - 44]
        call field
        push 17
        pop rdi
        mov esi, 370
        push 91
        pop rdx
        mov ecx, 14869736
        lea r8, [barscfg_L_str_53]
        call button
        push 120
        pop rdi
        mov esi, 370
        push 122
        pop rdx
        mov ecx, 14869736
        lea r8, [barscfg_L_str_54]
        call button
barscfg_LBB0_35:
        mov edi, 269
        mov esi, 370
        push 104
        pop rdx
        mov ecx, 14348026
        lea r8, [barscfg_L_str_1]
        call button
        cmp dword[taskbar_page], 0
        mov ecx, 14348026
        mov eax, 14869736
        cmove ecx, eax
        mov edi, 400
        mov esi, 370
        push 109
        pop rbx
        mov edx, ebx
        lea r8, [barscfg_L_str_2]
        call button
        cmp dword[taskbar_page], 0
        mov ecx, 14869736
        mov eax, 14348026
        cmove ecx, eax
        mov edi, 525
        mov esi, 370
        mov edx, ebx
        lea r8, [barscfg_L_str_3]
        call button
        mov eax, dword[status]
        lea rcx, [barscfg_L_str_6]
        cmp eax, -2
        je barscfg_LBB0_39
        cmp eax, 2
        jne barscfg_LBB0_38
        lea rcx, [barscfg_L_str_7]
        jmp barscfg_LBB0_39
barscfg_LBB0_38:
        cmp dword[taskbar_page], 0
        lea rcx, [barscfg_L_str_4]
        lea rdx, [barscfg_L_str_5]
        cmove rcx, rdx
        test eax, eax
        lea rdx, [barscfg_L_str_9]
        cmovne rcx, rdx
        lea rdx, [barscfg_L_str_8]
        cmovs rcx, rdx
barscfg_LBB0_39:
        test eax, eax
        mov edx, 3303044
        mov eax, 1184274
        cmove edx, eax
        mov eax, 11942471
        cmovs edx, eax
        push 17
        pop rdi
        mov esi, 408
        call draw_text
        mov edi, 700
        mov esi, 445
        call present
        mov r8, qword[dialog_pid]
        xor esi, esi
        test r8, r8
        setne sil
        shl esi, 8
        or rsi, 19
        xor r12d, r12d
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        call native_call
        mov r14, rax
        mov rax, -9223372036854775792
        test r14, rax
        jne barscfg_LBB0_144
        test r14b, 1
        je barscfg_LBB0_47
        call key_event
        mov ecx, eax
        test cx, cx
        js barscfg_LBB0_47
        mov ebx, ecx
        shr ebx, 8
        and dword[status], 0
        cmp ebx, 64
        je barscfg_LBB0_46
        cmp ebx, 1
        je barscfg_LBB0_144
        mov eax, ecx
        and eax, -41216
        cmp eax, 7168
        jne barscfg_LBB0_54
        call apply
        jmp barscfg_LBB0_47
barscfg_LBB0_46:
        xor byte[taskbar_page], 1
barscfg_LBB0_47:
        test r14b, 2
        push 10
        pop rbx
        je barscfg_LBB0_4
        call click_event
        movzx esi, ax
        mov ecx, eax
        shr ecx, 16
        cmp esi, 700
        setae dl
        cmp eax, 29163520
        setae dil
        or dil, dl
        jne barscfg_LBB0_4
        and dword[status], 0
        lea edi, [rax - 24248320]
        cmp edi, 1441791
        ja barscfg_LBB0_59
        lea edx, [rsi - 400]
        cmp edx, 108
        ja barscfg_LBB0_52
        mov dword[taskbar_page], 1
        jmp barscfg_LBB0_4
barscfg_LBB0_52:
        lea edx, [rsi - 525]
        cmp edx, 108
        ja barscfg_LBB0_57
        and dword[taskbar_page], 0
        jmp barscfg_LBB0_4
barscfg_LBB0_54:
        cmp dword[taskbar_page], 0
        je barscfg_LBB0_70
        cmp ebx, 63
        jne barscfg_LBB0_47
        call reload_taskbar
        jmp barscfg_LBB0_47
barscfg_LBB0_57:
        lea edx, [rsi - 269]
        cmp edx, 103
        ja barscfg_LBB0_59
        call apply
        jmp barscfg_LBB0_4
barscfg_LBB0_59:
        cmp dword[taskbar_page], 0
        je barscfg_LBB0_64
        lea edi, [rcx - 22]
        movzx eax, dil
        mov dl, 36
        div dl
        movzx edx, ah
        cmp edi, 179
        ja barscfg_LBB0_66
        cmp dl, 21
        ja barscfg_LBB0_66
        lea ecx, [rsi - 17]
        cmp ecx, 277
        ja barscfg_LBB0_81
        push 1
        jmp barscfg_LBB0_83
barscfg_LBB0_64:
        lea edx, [rax - 917504]
        cmp edx, 1441792
        setb r8b
        lea edx, [rsi - 151]
        cmp edx, 518
        setb r9b
        and r9b, r8b
        cmp r9b, 1
        jne barscfg_LBB0_68
        mov eax, edx
        xor edx, edx
        mov cx, 105
        div cx
        movzx eax, ax
        mov dword[dock_config+4], eax
        jmp barscfg_LBB0_4
barscfg_LBB0_66:
        lea eax, [rsi - 318]
        cmp eax, 175
        setb dil
        lea edx, [rcx - 253]
        cmp edx, 22
        setb r8b
        and r8b, dil
        cmp r8b, 1
        jne barscfg_LBB0_79
        mov eax, dword[taskbar_config+20]
        inc eax
        xor edx, edx
        push 9
        pop rcx
        div ecx
        mov dword[taskbar_config+20], edx
        jmp barscfg_LBB0_4
barscfg_LBB0_68:
        lea r8d, [rax - 3276800]
        cmp r8d, 1441792
        setb r9b
        lea edx, [rsi - 17]
        cmp edx, 137
        setb r10b
        and r10b, r9b
        cmp r10b, 1
        jne barscfg_LBB0_85
        xor byte[dock_config+8], 1
        jmp barscfg_LBB0_4
barscfg_LBB0_70:
        cmp ebx, 336
        je barscfg_LBB0_114
        cmp ebx, 59
        je barscfg_LBB0_105
        cmp ebx, 61
        je barscfg_LBB0_113
        cmp ebx, 62
        je barscfg_LBB0_112
        cmp ebx, 63
        je barscfg_LBB0_100
        cmp ebx, 66
        je barscfg_LBB0_104
        cmp ebx, 328
        je barscfg_LBB0_101
        cmp ebx, 15
        jne barscfg_LBB0_106
        mov eax, dword[edit_field]
        inc eax
        xor edx, edx
        push 5
        pop rcx
        div ecx
        mov dword[edit_field], edx
        jmp barscfg_LBB0_47
barscfg_LBB0_79:
        cmp eax, 235
        setb al
        lea edi, [rcx - 293]
        cmp edi, 22
        setb dil
        and dil, al
        cmp dil, 1
        jne barscfg_LBB0_87
        call reload_taskbar
        jmp barscfg_LBB0_4
barscfg_LBB0_81:
        add esi, -318
        cmp esi, 277
        ja barscfg_LBB0_4
        push 32
barscfg_LBB0_83:
        pop rdx
        mov ecx, eax
        shl edx, cl
        xor dword[taskbar_config+4], edx
        jmp barscfg_LBB0_4
barscfg_LBB0_85:
        cmp r8d, 1441792
        setb r9b
        lea r10d, [rsi - 165]
        cmp r10d, 161
        setb r10b
        and r10b, r9b
        cmp r10b, 1
        jne barscfg_LBB0_92
        xor byte[dock_config+8], 2
        jmp barscfg_LBB0_4
barscfg_LBB0_87:
        add ecx, -213
        movzx eax, cl
        mov dil, 40
        div dil
        movzx eax, ah
        cmp ecx, 119
        ja barscfg_LBB0_4
        cmp al, 21
        ja barscfg_LBB0_4
        lea eax, [rcx - 40]
        xor edi, edi
        cmp al, 40
        setae dil
        cmp edx, 40
        push 98
        pop rdx
        push 16
        pop rax
        cmovb edx, eax
        lea rax, [4*rdi + 12]
        cmp ecx, 40
        push 8
        pop rdi
        cmovb rax, rdi
        push 99
        pop rdi
        cmovb edx, edi
        lea edi, [rsi - 204]
        cmp edi, 24
        ja barscfg_LBB0_96
        cmp ecx, 40
        mov edx, 0
        push 20
        pop rcx
        cmovb edx, ecx
        lea rcx, [taskbar_config]
        mov ecx, dword[rax + rcx]
        cmp ecx, edx
        jbe barscfg_LBB0_4
        dec ecx
        jmp barscfg_LBB0_99
barscfg_LBB0_92:
        cmp r8d, 1441792
        setb r8b
        lea r9d, [rsi - 340]
        cmp r9d, 243
        setb r9b
        and r9b, r8b
        cmp r9b, 1
        jne barscfg_LBB0_94
        mov eax, dword[selected]
        imul rax, rax, 8232
        xor ecx, ecx
        cmp dword[rax + r13 + 20], 1
        setne cl
        mov dword[rax + r13 + 20], ecx
        jmp barscfg_LBB0_4
barscfg_LBB0_94:
        cmp edx, 225
        setae r9b
        lea r8d, [rax - 7471104]
        cmp r8d, 15859712
        setae r10b
        or r10b, r9b
        jne barscfg_LBB0_115
        add ecx, -114
        mov eax, ecx
        xor edx, edx
        push 22
        pop rcx
        div ecx
        add eax, dword[list_top]
        mov edi, eax
        call select_pin
        and dword[edit_field], 0
        jmp barscfg_LBB0_4
barscfg_LBB0_96:
        add esi, -280
        cmp esi, 24
        ja barscfg_LBB0_4
        lea rcx, [taskbar_config]
        mov ecx, dword[rax + rcx]
        cmp ecx, edx
        jae barscfg_LBB0_4
        inc ecx
barscfg_LBB0_99:
        lea rdx, [taskbar_config]
        mov dword[rax + rdx], ecx
        jmp barscfg_LBB0_4
barscfg_LBB0_100:
        call add_pin
        jmp barscfg_LBB0_47
barscfg_LBB0_101:
        mov edi, dword[selected]
        test edi, edi
        je barscfg_LBB0_47
        dec edi
        jmp barscfg_LBB0_103
barscfg_LBB0_104:
        call remove_pin
        jmp barscfg_LBB0_47
barscfg_LBB0_105:
        mov eax, dword[dock_config+4]
        inc eax
        xor edx, edx
        push 5
        pop rcx
        div ecx
        mov dword[dock_config+4], edx
        jmp barscfg_LBB0_47
barscfg_LBB0_106:
        mov r12d, dword[edit_field]
        test r12d, r12d
        je barscfg_LBB0_47
        movzx edx, cl
        mov eax, dword[selected]
        imul rax, rax, 8232
        lea r15, [rax + r13]
        add r15, 16
        push 8
        pop rax
        cmp r12d, 1
        je barscfg_LBB0_122
        cmp r12d, 4
        jne barscfg_LBB0_121
        cmp ebx, 14
        je barscfg_LBB0_132
        cmp ebx, 65
        jne barscfg_LBB0_134
        and dword[r15], 0
        jmp barscfg_LBB0_47
barscfg_LBB0_112:
        mov eax, dword[selected]
        imul rax, rax, 8232
        xor ecx, ecx
        cmp dword[rax + r13 + 20], 1
        setne cl
        mov dword[rax + r13 + 20], ecx
        jmp barscfg_LBB0_47
barscfg_LBB0_113:
        call browse
        jmp barscfg_LBB0_47
barscfg_LBB0_114:
        mov edi, dword[selected]
        inc edi
barscfg_LBB0_103:
        call select_pin
        jmp barscfg_LBB0_47
barscfg_LBB0_115:
        lea ecx, [rsi - 269]
        cmp ecx, 413
        ja barscfg_LBB0_118
        cmp r8d, 1441791
        ja barscfg_LBB0_127
        mov dword[edit_field], 1
        jmp barscfg_LBB0_4
barscfg_LBB0_118:
        cmp edi, 1441791
        ja barscfg_LBB0_4
        cmp edx, 90
        ja barscfg_LBB0_136
        call add_pin
        jmp barscfg_LBB0_4
barscfg_LBB0_121:
        xor eax, eax
        cmp r12d, 2
        setne al
        shl eax, 12
        or rax, 40
barscfg_LBB0_122:
        mov dword[rbp - 60], edx
        mov dword[rbp - 56], ecx
        add r15, rax
        mov rdi, r15
        call length
        cmp ebx, 65
        jne barscfg_LBB0_124
        mov byte[r15], 0
        jmp barscfg_LBB0_47
barscfg_LBB0_124:
        cmp ebx, 14
        jne barscfg_LBB0_129
        test eax, eax
        je barscfg_LBB0_129
        dec eax
        mov byte[r15 + rax], 0
        jmp barscfg_LBB0_47
barscfg_LBB0_127:
        lea ecx, [rax - 11403264]
        cmp ecx, 1441791
        ja barscfg_LBB0_138
        mov dword[edit_field], 2
        jmp barscfg_LBB0_4
barscfg_LBB0_129:
        mov esi, dword[rbp - 60]
        add esi, -32
        cmp r12d, 1
        mov ecx, 4095
        push 31
        pop rdx
        cmove ecx, edx
        cmp esi, 94
        mov edx, dword[rbp - 56]
        ja barscfg_LBB0_47
        cmp eax, ecx
        jae barscfg_LBB0_47
        mov eax, eax
        mov byte[r15 + rax], dl
        mov byte[r15 + rax + 1], 0
        jmp barscfg_LBB0_47
barscfg_LBB0_132:
        mov eax, dword[r15]
        xor edx, edx
        push 10
        pop rcx
        div ecx
barscfg_LBB0_133:
        mov dword[r15], eax
        jmp barscfg_LBB0_47
barscfg_LBB0_134:
        add edx, -48
        cmp edx, 9
        ja barscfg_LBB0_47
        imul eax, dword[r15], 10
        add eax, edx
        cmp eax, 130
        ja barscfg_LBB0_47
        jmp barscfg_LBB0_133
barscfg_LBB0_136:
        add esi, -120
        cmp esi, 121
        ja barscfg_LBB0_4
        call remove_pin
        jmp barscfg_LBB0_4
barscfg_LBB0_138:
        lea ecx, [rax - 13303808]
        cmp ecx, 1441792
        setb cl
        cmp esi, 363
        setb dl
        and dl, cl
        cmp dl, 1
        jne barscfg_LBB0_140
        call browse
        jmp barscfg_LBB0_4
barscfg_LBB0_140:
        lea ecx, [rax - 17104896]
        cmp ecx, 1441791
        ja barscfg_LBB0_142
        mov dword[edit_field], 3
        jmp barscfg_LBB0_4
barscfg_LBB0_142:
        add eax, -21168128
        cmp eax, 1441791
        ja barscfg_LBB0_4
        mov dword[edit_field], 4
        jmp barscfg_LBB0_4
barscfg_LBB0_144:
        mov eax, r12d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
select_pin:
        push rbp
        mov rbp, rsp
        cmp edi, dword[dock_config+12]
        jae barscfg_LBB1_5
        mov dword[selected], edi
        mov eax, dword[list_top]
        cmp edi, eax
        jb barscfg_LBB1_4
        add eax, 11
        cmp edi, eax
        jb barscfg_LBB1_5
        add edi, -10
barscfg_LBB1_4:
        mov dword[list_top], edi
barscfg_LBB1_5:
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        imul edi, esi, 700
        lea r9, [pixels]
barscfg_LBB2_1:
        mov r10, rax
        cmp esi, ecx
        jae barscfg_LBB2_5
        jmp barscfg_LBB2_2
barscfg_LBB2_4:
        lea r11d, [rdi + r10]
        mov dword[r9 + 4*r11], r8d
        inc r10
barscfg_LBB2_2:
        cmp r10, rdx
        jb barscfg_LBB2_4
        inc esi
        add rdi, 700
        jmp barscfg_LBB2_1
barscfg_LBB2_5:
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, r8
        mov r8d, ecx
        mov r14d, esi
        mov r15d, edi
        push 22
        pop rcx
        call box
        add r15d, 6
        add r14d, 3
        mov edi, r15d
        mov esi, r14d
        mov edx, 1184274
        mov rcx, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_text
field:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 56
        mov r15, rdx
        mov r14d, esi
        mov ebx, edi
        mov rdi, rdx
        call length
        mov ecx, dword[edit_field]
        lea esi, [rax - 50]
        xor edx, edx
        cmp eax, 51
        cmovb rsi, rdx
        cmp r14d, ecx
        cmovne rsi, rdx
        add rsi, r15
barscfg_LBB4_1:
        cmp rdx, 50
        je barscfg_LBB4_4
        mov al, byte[rsi + rdx]
        test al, al
        je barscfg_LBB4_4
        mov byte[rbp + rdx - 80], al
        inc rdx
        jmp barscfg_LBB4_1
barscfg_LBB4_4:
        cmp r14d, ecx
        mov byte[rbp + rdx - 80], 0
        mov eax, 14348026
        mov ecx, 16777215
        cmove ecx, eax
        lea r8, [rbp - 80]
        mov edi, 269
        mov esi, ebx
        mov edx, 414
        call button
        add rsp, 56
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
barscfg_LBB5_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne barscfg_LBB5_1
        pop rbp
        ret
apply:
        push rbp
        mov rbp, rsp
        cmp dword[taskbar_page], 0
        je barscfg_LBB6_2
        lea rcx, [taskbar_config]
        push 13
        pop rdi
        push 96
        pop rsi
        push 1
        jmp barscfg_LBB6_3
barscfg_LBB6_2:
        lea rcx, [dock_config]
        push 13
        pop rdi
        push 95
        pop rsi
        push 7
barscfg_LBB6_3:
        pop rdx
        xor r8d, r8d
        call native_call
        xor ecx, ecx
        neg rax
        setae cl
        lea eax, [2*rcx - 1]
        mov dword[status], eax
        pop rbp
        ret
reload_taskbar:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 96
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js barscfg_LBB7_1
        lea rcx, [taskbar_config]
        push 13
        pop rdi
        push 96
        pop rsi
        xor edx, edx
        xor r8d, r8d
        call native_call
        xor ecx, ecx
        test rax, rax
        setns cl
        lea eax, [4*rcx - 2]
        jmp barscfg_LBB7_3
barscfg_LBB7_1:
        push -2
        pop rax
barscfg_LBB7_3:
        mov dword[status], eax
        pop rbp
        ret
browse:
        cmp qword[dialog_pid], 0
        je barscfg_LBB8_1
barscfg_LBB8_3:
        ret
barscfg_LBB8_1:
        push rbp
        mov rbp, rsp
        mov eax, dword[selected]
        mov dword[browse_pin], eax
        call open_file_dialog
        test rax, rax
        pop rbp
        jns barscfg_LBB8_3
        or dword[status], -1
        ret
add_pin:
        mov edx, dword[dock_config+12]
        cmp rdx, 16
        je barscfg_LBB9_2
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea eax, [rdx + 1]
        mov dword[dock_config+12], eax
        lea rax, [dock_config]
        imul rcx, rdx, 8232
        movups xmm0, dqword[barscfg_L_str_60+4]
        movaps dqword[rbp - 32], xmm0
        movups xmm0, dqword[barscfg_L_str_60+16]
        movups dqword[rbp - 20], xmm0
        lea rdi, [rcx + rax + 56]
        mov dword[rdi - 40], 6
        mov rax, 8245924148430241792
        mov qword[rdi - 36], rax
        movaps xmm0, dqword[rbp - 32]
        movups dqword[rdi - 28], xmm0
        movups xmm0, dqword[rbp - 20]
        movups dqword[rdi - 16], xmm0
        mov ecx, 2048
        xor eax, eax
        rep stosd
        mov edi, edx
        call select_pin
        mov dword[edit_field], 2
        add rsp, 32
        pop rbp
barscfg_LBB9_2:
        ret
remove_pin:
        mov eax, dword[dock_config+12]
        cmp eax, 2
        jb barscfg_LBB10_5
        cmp qword[dialog_pid], 0
        jne barscfg_LBB10_5
        push rbp
        mov rbp, rsp
        lea r8d, [rax - 1]
        mov dword[dock_config+12], r8d
        lea rcx, [dock_config]
        mov r9d, dword[selected]
        imul rdx, r9, 8232
        add rdx, rcx
        add rdx, 8248
        mov r10, r9
barscfg_LBB10_3:
        cmp r10, r8
        jae barscfg_LBB10_6
        lea rdi, [rdx - 8232]
        inc r10
        mov ecx, 8232
        mov rsi, rdx
        rep movsb
        add rdx, 8232
        jmp barscfg_LBB10_3
barscfg_LBB10_5:
        ret
barscfg_LBB10_6:
        add eax, -2
        cmp r9d, r8d
        cmovb eax, r9d
        mov edi, eax
        pop rbp
        jmp select_pin
barscfg_L_str:
        db 80,97,110,101,108,115,0
barscfg_L_str_1:
        db 65,112,112,108,121,0
barscfg_L_str_2:
        db 84,97,115,107,98,97,114,0
barscfg_L_str_3:
        db 68,111,99,107,121,0
barscfg_L_str_4:
        db 70,50,32,65,112,112,108,121,32,32,32,70,53,32,82,101,108,111,97,100,32,73,78,73,32,32,32,70,54,32,68,111,99,107,121,0
barscfg_L_str_5:
        db 70,50,32,65,112,112,108,121,32,32,32,70,51,32,66,114,111,119,115,101,32,32,32,70,53,32,65,100,100,32,32,32,70,54,32,84,97,115,107,98,97,114,32,32,32,70,56,32,82,101,109,111,118,101,0
barscfg_L_str_6:
        db 67,111,117,108,100,32,110,111,116,32,114,101,108,111,97,100,32,84,65,83,75,66,65,82,46,73,78,73,46,0
barscfg_L_str_7:
        db 73,78,73,32,114,101,108,111,97,100,101,100,46,32,70,50,32,115,97,118,101,115,32,116,104,101,32,112,97,110,101,108,32,115,101,116,116,105,110,103,115,46,0
barscfg_L_str_8:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,112,97,110,101,108,32,115,101,116,116,105,110,103,115,46,0
barscfg_L_str_9:
        db 83,101,116,116,105,110,103,115,32,97,112,112,108,105,101,100,46,0
barscfg_L_str_10:
        db 91,120,93,0
barscfg_L_str_11:
        db 91,32,93,0
        align 4
bar_options.rel:
        dd barscfg_L_str_17-bar_options.rel
        dd barscfg_L_str_18-bar_options.rel
        dd barscfg_L_str_19-bar_options.rel
        dd barscfg_L_str_20-bar_options.rel
        dd barscfg_L_str_21-bar_options.rel
        dd barscfg_L_str_22-bar_options.rel
        dd barscfg_L_str_23-bar_options.rel
        dd barscfg_L_str_24-bar_options.rel
        dd barscfg_L_str_25-bar_options.rel
        dd barscfg_L_str_26-bar_options.rel
        align 4
bar_sizes.rel:
        dd barscfg_L_str_27-bar_sizes.rel
        dd barscfg_L_str_28-bar_sizes.rel
        dd barscfg_L_str_29-bar_sizes.rel
barscfg_L_str_12:
        db 45,0
barscfg_L_str_13:
        db 43,0
barscfg_L_str_14:
        db 83,116,97,114,116,117,112,32,107,101,121,98,111,97,114,100,32,108,97,121,111,117,116,0
        align 4
keyboard_layouts.rel:
        dd barscfg_L_str_30-keyboard_layouts.rel
        dd barscfg_L_str_31-keyboard_layouts.rel
        dd barscfg_L_str_32-keyboard_layouts.rel
        dd barscfg_L_str_33-keyboard_layouts.rel
        dd barscfg_L_str_34-keyboard_layouts.rel
        dd barscfg_L_str_35-keyboard_layouts.rel
        dd barscfg_L_str_36-keyboard_layouts.rel
        dd barscfg_L_str_37-keyboard_layouts.rel
        dd barscfg_L_str_38-keyboard_layouts.rel
barscfg_L_str_15:
        db 82,101,108,111,97,100,32,84,65,83,75,66,65,82,46,73,78,73,32,40,70,53,41,0
barscfg_L_str_16:
        db 67,116,114,108,43,69,115,99,32,111,112,101,110,115,32,116,104,101,32,109,101,110,117,46,0
barscfg_L_str_17:
        db 83,104,111,119,32,116,97,115,107,98,97,114,0
barscfg_L_str_18:
        db 65,116,116,97,99,104,32,97,116,32,116,111,112,0
barscfg_L_str_19:
        db 77,101,110,117,32,98,117,116,116,111,110,0
barscfg_L_str_20:
        db 67,108,111,99,107,0
barscfg_L_str_21:
        db 77,105,110,105,109,105,122,101,32,97,108,108,32,111,110,32,108,101,102,116,0
barscfg_L_str_22:
        db 77,105,110,105,109,105,122,101,32,97,108,108,32,111,110,32,114,105,103,104,116,0
barscfg_L_str_23:
        db 83,111,102,116,101,110,32,116,111,112,32,101,100,103,101,0
barscfg_L_str_24:
        db 83,111,102,116,101,110,32,98,111,116,116,111,109,32,101,100,103,101,0
barscfg_L_str_25:
        db 76,97,110,103,117,97,103,101,32,115,119,105,116,99,104,101,114,0
barscfg_L_str_26:
        db 67,80,85,32,117,115,97,103,101,0
barscfg_L_str_27:
        db 80,97,110,101,108,32,104,101,105,103,104,116,0
barscfg_L_str_28:
        db 83,111,102,116,101,110,32,104,101,105,103,104,116,0
barscfg_L_str_29:
        db 66,117,116,116,111,110,32,111,102,102,115,101,116,0
barscfg_L_str_30:
        db 69,110,103,108,105,115,104,0
barscfg_L_str_31:
        db 70,105,110,110,105,115,104,0
barscfg_L_str_32:
        db 71,101,114,109,97,110,0
barscfg_L_str_33:
        db 82,117,115,115,105,97,110,0
barscfg_L_str_34:
        db 70,114,101,110,99,104,0
barscfg_L_str_35:
        db 69,115,116,111,110,105,97,110,0
barscfg_L_str_36:
        db 85,107,114,97,105,110,105,97,110,0
barscfg_L_str_37:
        db 73,116,97,108,105,97,110,0
barscfg_L_str_38:
        db 66,101,108,103,105,97,110,0
barscfg_L_str_39:
        db 68,111,99,107,32,112,111,115,105,116,105,111,110,0
        align 4
edges.rel:
        dd barscfg_L_str_55-edges.rel
        dd barscfg_L_str_56-edges.rel
        dd barscfg_L_str_57-edges.rel
        dd barscfg_L_str_58-edges.rel
        dd barscfg_L_str_59-edges.rel
barscfg_L_str_40:
        db 91,120,93,32,70,117,108,108,32,115,105,122,101,0
barscfg_L_str_41:
        db 91,32,93,32,70,117,108,108,32,115,105,122,101,0
barscfg_L_str_42:
        db 91,120,93,32,65,108,119,97,121,115,32,115,104,111,119,0
barscfg_L_str_43:
        db 91,32,93,32,65,108,119,97,121,115,32,115,104,111,119,0
barscfg_L_str_44:
        db 91,120,93,32,83,101,112,97,114,97,116,111,114,32,97,102,116,101,114,32,40,70,52,41,0
barscfg_L_str_45:
        db 91,32,93,32,83,101,112,97,114,97,116,111,114,32,97,102,116,101,114,32,40,70,52,41,0
barscfg_L_str_46:
        db 83,104,111,114,116,99,117,116,115,0
barscfg_L_str_47:
        db 40,117,110,110,97,109,101,100,41,0
barscfg_L_str_48:
        db 78,97,109,101,0
barscfg_L_str_49:
        db 80,114,111,103,114,97,109,32,112,97,116,104,0
barscfg_L_str_50:
        db 66,114,111,119,115,101,0
barscfg_L_str_51:
        db 65,114,103,117,109,101,110,116,115,0
barscfg_L_str_52:
        db 73,99,111,110,32,105,110,100,101,120,32,40,48,45,49,51,48,41,0
barscfg_L_str_53:
        db 65,100,100,0
barscfg_L_str_54:
        db 82,101,109,111,118,101,0
barscfg_L_str_55:
        db 68,105,115,97,98,108,101,100,0
barscfg_L_str_56:
        db 84,111,112,0
barscfg_L_str_57:
        db 76,101,102,116,0
barscfg_L_str_58:
        db 66,111,116,116,111,109,0
barscfg_L_str_59:
        db 82,105,103,104,116,0
        align 4
barscfg_L_str_60:
        db 83,104,111,114,116,99,117,116,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
virtual at barscfg_bss
        align 4
dock_config:
        rb 131728
        align 4
taskbar_config:
        rb 24
        align 4
browse_pin:
        rb 4
        align 4
edit_field:
        rb 4
        align 4
selected:
        rb 4
        align 4
list_top:
        rb 4
        align 4
taskbar_page:
        rb 4
        align 4
status:
        rb 4
end virtual
