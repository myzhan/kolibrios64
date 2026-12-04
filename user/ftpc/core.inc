; Generated native x86-64 assembly.
ftp_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 984
        mov rbx, rdi
        lea rdi, [fields]
        lea rdx, [ftp_L_str]
        mov esi, 256
        call copy
        lea rdi, [fields+512]
        lea rdx, [ftp_L_str_1]
        mov esi, 256
        call copy
        lea rdi, [fields+768]
        lea rdx, [ftp_L_str_2]
        mov esi, 256
        call copy
        lea rdi, [fields+1024]
        lea rdx, [ftp_L_str_3]
        mov esi, 256
        call copy
        call layout
        call draw
        lea rsi, [ftp_L_str_22]
        mov rdi, rbx
        call starts
        lea rdx, [rbx + 6]
        test eax, eax
        cmove rdx, rbx
        cmp byte[rdx], 0
        je ftp_LBB0_16
        lea rdi, [rbp - 1024]
        mov esi, 512
        call copy
        test eax, eax
        je ftp_LBB0_16
        lea rdi, [rbp - 1024]
        call safe
        test eax, eax
        je ftp_LBB0_16
        lea rbx, [rbp - 1024]
        push 47
        pop rsi
        mov rdi, rbx
        call find
        test rax, rax
        je ftp_LBB0_6
        mov r14, rax
        lea rdi, [fields+1024]
        mov esi, 256
        mov rdx, rax
        call copy
        test eax, eax
        je ftp_LBB0_16
        mov byte[r14], 0
ftp_LBB0_6:
        push 64
        pop rsi
        mov rdi, rbx
        call find
        test rax, rax
        je ftp_LBB0_11
        mov r14, rax
        mov byte[rax], 0
        lea rdi, [rbp - 1024]
        push 58
        pop rsi
        call find
        test rax, rax
        je ftp_LBB0_9
        mov rdx, rax
        inc rdx
        mov byte[rax], 0
        lea rdi, [fields+256]
        mov esi, 256
        call copy
        test eax, eax
        je ftp_LBB0_16
ftp_LBB0_9:
        lea rdi, [fields]
        lea rdx, [rbp - 1024]
        mov esi, 256
        call copy
        test eax, eax
        je ftp_LBB0_16
        inc r14
        mov rbx, r14
ftp_LBB0_11:
        push 58
        pop rsi
        mov rdi, rbx
        call find
        test rax, rax
        je ftp_LBB0_13
        mov rdx, rax
        inc rdx
        mov byte[rax], 0
        lea rdi, [fields+768]
        push 6
        pop rsi
        call copy
        test eax, eax
        je ftp_LBB0_16
ftp_LBB0_13:
        cmp byte[rbx], 0
        je ftp_LBB0_16
        lea rdi, [fields+512]
        mov esi, 256
        mov rdx, rbx
        call copy
        test eax, eax
        je ftp_LBB0_16
        call connect_server
ftp_LBB0_16:
        push 15
        pop r14
        push 3
        pop r15
        push -1
        pop rbx
ftp_LBB0_17:
        mov rdi, r14
        mov rsi, r15
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13, rax
        test r13b, 1
        je ftp_LBB0_70
        call key_event
        mov r12d, eax
        test r12w, r12w
        js ftp_LBB0_70
        mov ebx, r12d
        sar ebx, 8
        cmp ebx, 1
        jne ftp_LBB0_22
        cmp dword[editor], 0
        je ftp_LBB0_30
        and dword[editor], 0
        call ready
        jmp ftp_LBB0_61
ftp_LBB0_22:
        movzx eax, r12b
        cmp byte[connected], 0
        je ftp_LBB0_26
        mov r15d, dword[editor]
        test r15, r15
        je ftp_LBB0_32
        mov dword[rbp - 44], eax
        mov r14, r15
        shl r14, 8
        lea rax, [edit_text]
        add r14, rax
        mov rdi, r14
        call length
        cmp ebx, 28
        jne ftp_LBB0_35
        mov edi, r15d
        call submit_editor
        jmp ftp_LBB0_40
ftp_LBB0_26:
        mov dword[rbp - 44], eax
        mov r15d, dword[field]
        mov r14, r15
        shl r14, 8
        lea rax, [fields]
        add r14, rax
        mov rdi, r14
        call length
        cmp ebx, 339
        je ftp_LBB0_41
        cmp ebx, 28
        je ftp_LBB0_39
        cmp ebx, 15
        jne ftp_LBB0_42
        inc r15d
        mov eax, r15d
        xor edx, edx
        push 5
        pop rcx
        div ecx
        mov dword[field], edx
        jmp ftp_LBB0_68
ftp_LBB0_30:
        cmp dword[confirm], 0
        push -1
        pop rbx
        je ftp_LBB0_37
        and dword[confirm], 0
        call ready
        jmp ftp_LBB0_70
ftp_LBB0_32:
        cmp ebx, 28
        push 3
        pop r15
        jne ftp_LBB0_44
        mov eax, dword[confirm]
        mov ecx, eax
        and ecx, -2
        cmp ecx, 2
        jne ftp_LBB0_59
        xor edi, edi
        cmp eax, 3
        sete dil
        call remove_remote
        jmp ftp_LBB0_60
ftp_LBB0_35:
        cmp ebx, 14
        sete cl
        test eax, eax
        setne dl
        and dl, cl
        movsxd rcx, eax
        cmp dl, 1
        jne ftp_LBB0_53
        mov byte[r14 + rcx - 1], 0
        push 3
        pop r15
        jmp ftp_LBB0_55
ftp_LBB0_37:
        cmp byte[connected], 1
        jne ftp_LBB0_128
        call disconnect
        lea rdi, [ftp_L_str_50]
        call status
        jmp ftp_LBB0_70
ftp_LBB0_39:
        call connect_server
ftp_LBB0_40:
        push 15
        pop r14
        push 3
        pop r15
        jmp ftp_LBB0_61
ftp_LBB0_41:
        mov byte[r14], 0
        jmp ftp_LBB0_68
ftp_LBB0_42:
        cmp ebx, 14
        sete cl
        test eax, eax
        setne dl
        and dl, cl
        movsxd rcx, eax
        cmp dl, 1
        jne ftp_LBB0_56
        mov byte[r14 + rcx - 1], 0
        jmp ftp_LBB0_68
ftp_LBB0_44:
        and dword[confirm], 0
        mov edi, dword[active]
        cmp ebx, 333
        sete al
        cmp ebx, 14
        je ftp_LBB0_66
        cmp ebx, 336
        je ftp_LBB0_65
        cmp ebx, 63
        je ftp_LBB0_67
        cmp ebx, 328
        je ftp_LBB0_65
        cmp ebx, 331
        je ftp_LBB0_52
        cmp ebx, 333
        je ftp_LBB0_52
        cmp ebx, 15
        push -1
        pop rbx
        jne ftp_LBB0_69
        test rdi, rdi
        sete al
ftp_LBB0_52:
        movzx eax, al
        mov dword[active], eax
        jmp ftp_LBB0_68
ftp_LBB0_53:
        cmp ebx, 339
        push 3
        pop r15
        jne ftp_LBB0_62
        mov byte[r14], 0
ftp_LBB0_55:
        push -1
        pop rbx
ftp_LBB0_64:
        call draw
        push 15
        pop r14
        jmp ftp_LBB0_70
ftp_LBB0_56:
        mov edx, dword[rbp - 44]
        add edx, -32
        cmp edx, 94
        push -1
        pop rbx
        ja ftp_LBB0_69
        cmp r15d, 3
        mov edx, 253
        push 5
        pop rsi
        cmove edx, esi
        cmp eax, edx
        jge ftp_LBB0_69
        mov byte[r14 + rcx], r12b
        mov byte[r14 + rcx + 1], 0
        jmp ftp_LBB0_69
ftp_LBB0_59:
        call activate
ftp_LBB0_60:
        push 15
        pop r14
ftp_LBB0_61:
        push -1
        pop rbx
        jmp ftp_LBB0_70
ftp_LBB0_62:
        mov edx, dword[rbp - 44]
        add edx, -32
        cmp edx, 95
        setb dl
        cmp eax, 255
        setl al
        and al, dl
        cmp al, 1
        push -1
        pop rbx
        jne ftp_LBB0_64
        mov byte[r14 + rcx], r12b
        mov byte[r14 + rcx + 1], 0
        jmp ftp_LBB0_64
ftp_LBB0_65:
        imul rax, rdi, 58640
        lea rdx, [panes]
        lea rdi, [rdx + rax]
        xor ecx, ecx
        cmp ebx, 328
        setne cl
        mov eax, dword[rax + rdx + 58628]
        lea esi, [rax + 2*rcx]
        dec esi
        call select_row
        jmp ftp_LBB0_68
ftp_LBB0_66:
        lea rsi, [ftp_L_str_41]
        call change_dir
        jmp ftp_LBB0_68
ftp_LBB0_67:
        call refresh
ftp_LBB0_68:
        push -1
        pop rbx
ftp_LBB0_69:
        call draw
        push 15
        pop r14
        push 3
        pop r15
ftp_LBB0_70:
        test r13b, 2
        je ftp_LBB0_17
        call click_event
        test eax, eax
        js ftp_LBB0_17
        mov ecx, eax
        movzx esi, cx
        cmp byte[connected], 0
        je ftp_LBB0_80
        xor r8d, r8d
        cmp esi, 409
        setae r9b
        lea eax, [rcx - 6881280]
        cmp eax, 13828095
        ja ftp_LBB0_85
        mov edx, 409
        cmp esi, edx
        push 50
        pop rax
        cmovae eax, edx
        cmp esi, eax
        setae dl
        add eax, 340
        cmp esi, eax
        setb al
        and al, dl
        cmp al, 1
        jne ftp_LBB0_17
        shr ecx, 16
        xor eax, eax
        cmp esi, 409
        setae al
        and dword[editor], 0
        imul rdi, rax, 58640
        add ecx, -105
        mov eax, ecx
        xor edx, edx
        push 15
        pop rcx
        div ecx
        lea rcx, [panes]
        add eax, dword[rdi + rcx + 58632]
        cmp eax, dword[rdi + rcx + 58624]
        jge ftp_LBB0_17
        mov r8b, r9b
        lea rcx, [panes]
        add rdi, rcx
        cmp dword[active], r8d
        jne ftp_LBB0_96
        cmp dword[rdi + 58628], eax
        jne ftp_LBB0_96
        cmp dword[confirm], 1
        jg ftp_LBB0_96
        call activate
        jmp ftp_LBB0_84
ftp_LBB0_80:
        cmp ecx, 9175040
        setb al
        cmp esi, 75
        setae dl
        and dl, al
        cmp dl, 1
        jne ftp_LBB0_82
        mov eax, ecx
        xor edx, edx
        mov edi, 1835008
        div edi
        mov dword[field], eax
ftp_LBB0_82:
        add esi, -162
        cmp esi, 65
        setae al
        add ecx, -9830400
        cmp ecx, 1638400
        setae cl
        or cl, al
        jne ftp_LBB0_84
        call connect_server
ftp_LBB0_84:
        call draw
        jmp ftp_LBB0_17
ftp_LBB0_85:
        lea eax, [rcx - 1310720]
        cmp eax, 1966079
        ja ftp_LBB0_88
        and dword[confirm], 0
        lea eax, [rsi - 50]
        cmp eax, 114
        setae al
        cmp ecx, 1638400
        setb cl
        or cl, al
        jne ftp_LBB0_91
        call disconnect
        lea rdi, [ftp_L_str_50]
        call status
        jmp ftp_LBB0_84
ftp_LBB0_88:
        lea eax, [rcx - 3276800]
        cmp eax, 1638399
        ja ftp_LBB0_93
        and dword[editor], 0
        and dword[confirm], 0
        lea eax, [rsi - 575]
        cmp eax, 39
        ja ftp_LBB0_97
        call refresh
        jmp ftp_LBB0_84
ftp_LBB0_91:
        lea eax, [rsi - 409]
        cmp eax, 308
        ja ftp_LBB0_100
        mov dword[editor], 3
        jmp ftp_LBB0_84
ftp_LBB0_93:
        lea eax, [rcx - 5242880]
        cmp eax, 1638399
        ja ftp_LBB0_103
        and dword[confirm], 0
        lea eax, [rsi - 50]
        cmp eax, 279
        ja ftp_LBB0_106
        mov dword[editor], 1
        lea rdi, [edit_text+256]
        mov esi, 256
        lea rdx, [panes+58368]
        call copy
        jmp ftp_LBB0_84
ftp_LBB0_96:
        and dword[confirm], 0
        mov dword[active], r8d
        mov esi, eax
        call select_row
        jmp ftp_LBB0_84
ftp_LBB0_97:
        lea eax, [rsi - 620]
        cmp eax, 39
        ja ftp_LBB0_108
        xor edi, edi
        jmp ftp_LBB0_99
ftp_LBB0_100:
        add esi, -724
        cmp esi, 25
        ja ftp_LBB0_84
        push 3
        jmp ftp_LBB0_102
ftp_LBB0_103:
        add ecx, -21364736
        cmp ecx, 1638399
        ja ftp_LBB0_84
        lea eax, [rsi - 50]
        cmp eax, 79
        ja ftp_LBB0_110
        xor eax, eax
        cmp dword[show_log], 0
        sete al
        mov dword[show_log], eax
        call layout
        jmp ftp_LBB0_84
ftp_LBB0_106:
        lea eax, [rsi - 336]
        cmp eax, 59
        ja ftp_LBB0_118
        push 1
ftp_LBB0_102:
        pop rdi
        call submit_editor
        jmp ftp_LBB0_84
ftp_LBB0_108:
        lea eax, [rsi - 710]
        cmp eax, 39
        ja ftp_LBB0_120
        push 1
        pop rdi
ftp_LBB0_99:
        call remove_remote
        jmp ftp_LBB0_84
ftp_LBB0_110:
        add esi, -134
        cmp esi, 44
        ja ftp_LBB0_84
        cmp dword[show_log], 0
        je ftp_LBB0_84
        mov eax, dword[log_count]
        xor esi, esi
        test eax, eax
        mov edi, 0
        cmovg edi, eax
        mov r8d, dword[log_next]
        sub r8d, eax
        add r8d, 10
        xor r9d, r9d
        push 10
        pop r12
        lea r13, [log_lines]
ftp_LBB0_113:
        movsxd rcx, esi
        cmp r9d, edi
        je ftp_LBB0_126
        lea eax, [r8 + r9]
        cdq
        idiv r12d
        movsxd rax, edx
        imul rax, rax, 96
        add rax, r13
        lea rdx, [rcx + rbp]
        add rdx, -1024
        shl rcx, 32
        xor r10d, r10d
ftp_LBB0_115:
        mov r11b, byte[rax + r10]
        test r11b, r11b
        je ftp_LBB0_117
        mov byte[rdx + r10], r11b
        mov r11, 4294967296
        add rcx, r11
        inc r10
        jmp ftp_LBB0_115
ftp_LBB0_117:
        add esi, r10d
        inc esi
        sar rcx, 32
        mov byte[rbp + rcx - 1024], 10
        inc r9d
        jmp ftp_LBB0_113
ftp_LBB0_118:
        lea eax, [rsi - 409]
        cmp eax, 294
        ja ftp_LBB0_124
        mov dword[editor], 2
        jmp ftp_LBB0_84
ftp_LBB0_120:
        add esi, -665
        cmp esi, 39
        ja ftp_LBB0_84
        mov byte[names_only], 1
        mov dword[show_log], 1
        call layout
        call remote_list
        test eax, eax
        jne ftp_LBB0_123
        lea rdi, [ftp_L_str_66]
        call session_error
ftp_LBB0_123:
        mov byte[names_only], 0
        jmp ftp_LBB0_84
ftp_LBB0_124:
        add esi, -710
        cmp esi, 39
        ja ftp_LBB0_84
        push 2
        jmp ftp_LBB0_102
ftp_LBB0_126:
        test esi, esi
        je ftp_LBB0_84
        push 13
        pop rdi
        push 6
        pop rsi
        lea rdx, [rbp - 1024]
        xor r8d, r8d
        call native_call
        jmp ftp_LBB0_84
ftp_LBB0_128:
        add rsp, 984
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
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r15d, esi
        mov r14, rdi
        mov rdi, rdx
        call length
        mov ecx, eax
        xor eax, eax
        cmp ecx, r15d
        jge ftp_LBB1_4
        movsxd rcx, ecx
        xor edx, edx
        push 1
        pop rax
ftp_LBB1_2:
        cmp rdx, rcx
        jg ftp_LBB1_4
        mov sil, byte[rbx + rdx]
        mov byte[r14 + rdx], sil
        inc rdx
        jmp ftp_LBB1_2
ftp_LBB1_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
layout:
        push rbp
        mov rbp, rsp
        cmp dword[show_log], 0
        mov eax, 371
        mov ecx, 531
        cmove ecx, eax
        cmp byte[connected], 0
        mov eax, 830
        mov esi, 390
        cmovne esi, eax
        mov dword[width], esi
        mov edx, 206
        cmovne edx, ecx
        mov dword[height], edx
        mov eax, 1310755
        mov ecx, 19661120
        cmovne rcx, rax
        shl edx, 16
        or edx, esi
        push 13
        pop rdi
        push 31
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
        sub rsp, 24
        mov edx, dword[width]
        mov ecx, dword[height]
        xor edi, edi
        xor esi, esi
        mov r8d, 15132390
        call rect
        cmp byte[connected], 0
        je ftp_LBB3_1
        lea rcx, [ftp_L_str_10]
        push 50
        pop r14
        push 25
        pop rsi
        push 114
        pop rdx
        mov edi, r14d
        call button
        xor r8d, r8d
        cmp dword[editor], 3
        sete r8b
        lea rcx, [edit_text+768]
        push 20
        pop rbx
        mov edi, 409
        mov esi, ebx
        mov edx, 309
        call edit_box
        lea rcx, [ftp_L_str_11]
        push 26
        pop rdx
        mov edi, 724
        mov esi, ebx
        call button
        lea rcx, [ftp_L_str_12]
        push 40
        pop r15
        mov edi, 575
        mov esi, r14d
        mov edx, r15d
        call button
        lea rcx, [ftp_L_str_13]
        mov edi, 620
        mov esi, r14d
        mov edx, r15d
        call button
        lea rcx, [ftp_L_str_14]
        mov edi, 665
        mov esi, r14d
        mov edx, r15d
        call button
        lea rcx, [ftp_L_str_15]
        mov edi, 710
        mov esi, r14d
        mov edx, r15d
        call button
        xor r8d, r8d
        cmp dword[editor], 1
        sete r8b
        lea rax, [edit_text+256]
        lea rcx, [panes+58368]
        cmove rcx, rax
        push 80
        pop rbx
        mov edi, r14d
        mov esi, ebx
        mov edx, 280
        call edit_box
        lea rcx, [ftp_L_str_16]
        push 60
        pop rdx
        mov edi, 336
        mov esi, ebx
        call button
        xor r8d, r8d
        cmp dword[editor], 2
        sete r8b
        lea rax, [edit_text+512]
        lea rcx, [panes+117008]
        cmove rcx, rax
        mov edi, 409
        mov esi, ebx
        mov edx, 295
        call edit_box
        lea rcx, [ftp_L_str_17]
        mov edi, 710
        mov esi, ebx
        mov edx, r15d
        call button
        xor ecx, ecx
ftp_LBB3_7:
        cmp rcx, 2
        je ftp_LBB3_8
        imul r13, rcx, 58640
        lea rax, [panes]
        add r13, rax
        test rcx, rcx
        mov r12d, 409
        push 50
        pop rax
        cmove r12d, eax
        mov eax, dword[active]
        mov qword[rbp - 56], rcx
        cmp rcx, rax
        mov r8d, 11184810
        mov eax, 6719658
        cmove r8d, eax
        mov edi, r12d
        push 105
        pop rsi
        mov edx, 340
        mov ecx, 212
        call rect
        lea edi, [r12 + 1]
        mov dword[rbp - 44], edi
        push 106
        pop rbx
        mov esi, ebx
        mov edx, 338
        mov ecx, 210
        mov r8d, 16777215
        call rect
        lea eax, [r12 + 2]
        mov dword[rbp - 48], eax
        add r12d, 12
        xor r14d, r14d
ftp_LBB3_15:
        cmp ebx, 316
        je ftp_LBB3_17
        mov r15d, dword[r13 + 58632]
        lea rax, [r14 + r15]
        cmp eax, dword[r13 + 58624]
        jge ftp_LBB3_17
        cmp eax, dword[r13 + 58628]
        jne ftp_LBB3_20
        mov eax, dword[active]
        cmp qword[rbp - 56], rax
        mov r8d, 14540253
        mov eax, 11852031
        cmove r8d, eax
        mov edi, dword[rbp - 44]
        mov esi, ebx
        mov edx, 338
        push 15
        pop rcx
        call rect
ftp_LBB3_20:
        movsxd rax, r15d
        add rax, r14
        imul r15, rax, 228
        add r15, r13
        cmp dword[r15 + 224], 0
        je ftp_LBB3_22
        mov edi, dword[rbp - 48]
        mov esi, ebx
        lea rdx, [ftp_L_str_3]
        push 1
        pop rcx
        mov r8d, 2250120
        xor r9d, r9d
        call text
ftp_LBB3_22:
        mov edi, r12d
        mov esi, ebx
        mov rdx, r15
        push 40
        pop rcx
        mov r8d, 2697513
        xor r9d, r9d
        call text
        add ebx, 15
        inc r14
        jmp ftp_LBB3_15
ftp_LBB3_17:
        mov rcx, qword[rbp - 56]
        inc rcx
        jmp ftp_LBB3_7
ftp_LBB3_1:
        lea r15, [ftp_L__const_draw_labels_rel]
        mov r14, -140
        lea rbx, [fields]
        xor r12d, r12d
ftp_LBB3_2:
        test r14, r14
        je ftp_LBB3_3
        cmp r14, -56
        mov r13d, 300
        push 56
        pop rax
        cmove r13d, eax
        movsxd rdx, dword[r15]
        lea rax, [ftp_L__const_draw_labels_rel]
        add rdx, rax
        lea esi, [r14 + 147]
        push 3
        pop rdi
        push 9
        pop rcx
        mov r8d, 3355443
        xor r9d, r9d
        call text
        mov eax, dword[field]
        cmp r12, rax
        mov r8d, 9744078
        mov eax, 3368601
        cmove r8d, eax
        lea esi, [r14 + 145]
        push 75
        pop rdi
        mov edx, r13d
        push 22
        pop rcx
        call rect
        lea edx, [r13 - 2]
        lea esi, [r14 + 146]
        push 76
        pop rdi
        push 20
        pop rcx
        mov r8d, 16777215
        call rect
        mov rdi, rbx
        call length
        add r13d, -8
        shr r13d, 3
        sub eax, r13d
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        lea rdx, [rax + rbx]
        xor r9d, r9d
        cmp r14, -112
        sete r9b
        lea esi, [r14 + 148]
        push 79
        pop rdi
        mov ecx, r13d
        xor r8d, r8d
        call text
        inc r12
        add r15, 4
        add r14, 28
        add rbx, 256
        jmp ftp_LBB3_2
ftp_LBB3_8:
        cmp dword[show_log], 0
        lea rax, [ftp_L_str_19]
        lea rcx, [ftp_L_str_18]
        cmove rcx, rax
        push 50
        pop rdi
        push 80
        pop rdx
        mov esi, 326
        call button
        cmp dword[show_log], 0
        je ftp_LBB3_10
        lea rcx, [ftp_L_str_20]
        push 45
        pop rdx
        mov edi, 134
        mov esi, 326
        call button
ftp_LBB3_10:
        lea rdx, [message]
        push 78
        pop rcx
        mov edi, 185
        mov esi, 323
        mov r8d, 3355443
        xor r9d, r9d
        call text
        lea rdx, [ftp_L_str_21]
        push 50
        pop rdi
        push 93
        pop rcx
        mov esi, 347
        mov r8d, 5592405
        xor r9d, r9d
        call text
        cmp dword[show_log], 0
        je ftp_LBB3_4
        push 50
        pop rdi
        mov ebx, 371
        mov esi, 371
        mov edx, 750
        mov ecx, 160
        mov r8d, 16777215
        call rect
        push 10
        pop r12
        push 54
        pop r14
        push 92
        pop r15
        mov r13d, r12d
ftp_LBB3_12:
        lea eax, [r13 - 10]
        mov ecx, dword[log_count]
        cmp eax, ecx
        jge ftp_LBB3_4
        mov eax, dword[log_next]
        sub eax, ecx
        add eax, r13d
        cdq
        idiv r12d
        movsxd rax, edx
        imul rdx, rax, 96
        lea rax, [log_lines]
        add rdx, rax
        mov edi, r14d
        mov esi, ebx
        mov ecx, r15d
        mov r8d, 3355443
        xor r9d, r9d
        call text
        add ebx, 16
        inc r13d
        jmp ftp_LBB3_12
ftp_LBB3_3:
        lea rcx, [ftp_L_str_9]
        push 65
        pop rdx
        mov edi, 162
        mov esi, 150
        call button
        lea rdx, [message]
        push 3
        pop rdi
        push 47
        pop rcx
        mov esi, 185
        mov r8d, 10035746
        xor r9d, r9d
        call text
ftp_LBB3_4:
        mov edi, dword[width]
        mov esi, dword[height]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
connect_server:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        lea rax, [fields+768]
        lea rdi, [rbp - 24]
        mov qword[rdi], rax
        call decimal
        test eax, eax
        jle ftp_LBB4_3
        mov r14d, eax
        mov rax, qword[rbp - 24]
        cmp byte[rax], 0
        jne ftp_LBB4_3
        cmp byte[fields+512], 0
        je ftp_LBB4_3
        cmp byte[fields+1024], 0
        lea rax, [fields+1024]
        lea rbx, [ftp_L_str_3]
        cmovne rbx, rax
        lea rdi, [ftp_L_str_24]
        call status
        call reset_deadline
        lea rdi, [fields+512]
        call resolve_start
ftp_LBB4_6:
        mov qword[peer], rax
        test rax, rax
        jne ftp_LBB4_9
        call wait_io
        test eax, eax
        je ftp_LBB4_9
        call resolve_poll
        jmp ftp_LBB4_6
ftp_LBB4_3:
        lea rdi, [ftp_L_str_23]
ftp_LBB4_4:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp status
ftp_LBB4_9:
        push 13
        pop rdi
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdx, qword[peer]
        test rdx, rdx
        jle ftp_LBB4_10
        mov ecx, r14d
        push 13
        pop rdi
        push 52
        pop rsi
        xor r8d, r8d
        call native_call
        mov qword[ctrl], rax
        test rax, rax
        jle ftp_LBB4_12
        call reply
        cmp eax, 120
        jne ftp_LBB4_16
        call reply
ftp_LBB4_16:
        cmp eax, 220
        jne ftp_LBB4_17
        lea rdi, [ftp_L_str_28]
        lea rsi, [fields]
        call command
        cmp eax, 331
        jne ftp_LBB4_20
        lea rdi, [ftp_L_str_29]
        lea rsi, [fields+256]
        call command
ftp_LBB4_20:
        cmp eax, 230
        jne ftp_LBB4_21
        lea rdi, [ftp_L_str_31]
        lea rsi, [ftp_L_str_32]
        call command
        cmp eax, 200
        jne ftp_LBB4_24
        lea rdi, [ftp_L_str_33]
        mov rsi, rbx
        call command
        add eax, -200
        cmp eax, 100
        jae ftp_LBB4_24
        lea rdi, [panes+58368]
        lea r14, [ftp_L_str_3]
        mov esi, 256
        mov rdx, r14
        call copy
        cmp byte[rbx], 47
        jne ftp_LBB4_27
        mov r14, rbx
        jmp ftp_LBB4_28
ftp_LBB4_10:
        lea rdi, [ftp_L_str_25]
        jmp ftp_LBB4_4
ftp_LBB4_12:
        lea rdi, [ftp_L_str_26]
        jmp ftp_LBB4_13
ftp_LBB4_17:
        lea rdi, [ftp_L_str_27]
        jmp ftp_LBB4_13
ftp_LBB4_21:
        lea rdi, [ftp_L_str_30]
        jmp ftp_LBB4_13
ftp_LBB4_24:
        lea rdi, [ftp_L_str_34]
ftp_LBB4_13:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp session_error
ftp_LBB4_27:
        lea rdi, [panes+117008]
        mov rsi, r14
        mov rdx, rbx
        call join
        test eax, eax
        jne ftp_LBB4_29
ftp_LBB4_28:
        lea rdi, [panes+117008]
        mov esi, 256
        mov rdx, r14
        call copy
ftp_LBB4_29:
        lea rdi, [ftp_L_str_35]
        xor esi, esi
        call command
        cmp eax, 257
        jne ftp_LBB4_34
        cmp byte[line+4], 34
        jne ftp_LBB4_34
        lea rdi, [line+5]
        push 34
        pop rsi
        call find
        test rax, rax
        je ftp_LBB4_34
        cmp byte[line+5], 47
        jne ftp_LBB4_34
        mov byte[rax], 0
        lea rdi, [panes+117008]
        lea rdx, [line+5]
        mov esi, 256
        call copy
ftp_LBB4_34:
        mov byte[connected], 1
        mov dword[active], 1
        call layout
        lea rdi, [ftp_L_str_36]
        call status
        call local_list
        test eax, eax
        je ftp_LBB4_36
        call remote_list
        test eax, eax
        je ftp_LBB4_36
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp ready
ftp_LBB4_36:
        lea rdi, [ftp_L_str_37]
        jmp ftp_LBB4_13
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
ftp_LBB5_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne ftp_LBB5_1
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        mov rdi, 4301258752
ftp_LBB6_1:
        mov r9, rax
        cmp esi, ecx
        jge ftp_LBB6_5
        jmp ftp_LBB6_2
ftp_LBB6_4:
        movsxd r10, dword[width]
        movsxd r11, esi
        imul r11, r10
        add r11, r9
        mov dword[rdi + 4*r11], r8d
        inc r9
ftp_LBB6_2:
        cmp r9d, edx
        jb ftp_LBB6_4
        inc esi
        jmp ftp_LBB6_1
ftp_LBB6_5:
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], r9d
        mov r14d, r8d
        mov r15d, ecx
        mov r12, rdx
        mov r13d, esi
        mov ebx, edi
        call glyphs
        mov edx, 672
        mov rsi, 4301258752
ftp_LBB7_1:
        movzx edi, byte[r12]
        test rdi, rdi
        je ftp_LBB7_11
        test r15d, r15d
        jle ftp_LBB7_11
        dec r15d
        shl edi, 4
        cmp dword[rbp - 44], 0
        cmovne rdi, rdx
        add rdi, rax
        mov r8d, r13d
        xor r9d, r9d
ftp_LBB7_4:
        cmp r9, 16
        je ftp_LBB7_12
        xor ecx, ecx
ftp_LBB7_6:
        cmp ecx, 8
        je ftp_LBB7_7
        movzx r10d, byte[rdi + r9]
        shl r10d, cl
        test r10b, r10b
        jns ftp_LBB7_10
        mov r10d, dword[width]
        imul r10d, r8d
        add r10d, ebx
        add r10d, ecx
        movsxd r10, r10d
        mov dword[rsi + 4*r10], r14d
ftp_LBB7_10:
        inc ecx
        jmp ftp_LBB7_6
ftp_LBB7_7:
        inc r9
        inc r8d
        jmp ftp_LBB7_4
ftp_LBB7_12:
        inc r12
        add ebx, 8
        jmp ftp_LBB7_1
ftp_LBB7_11:
        add rsp, 8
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
        mov r14d, edx
        mov r15d, esi
        mov r12d, edi
        push 25
        pop rcx
        mov r8d, 8947848
        call rect
        lea edi, [r12 + 1]
        lea esi, [r15 + 1]
        lea edx, [r14 - 2]
        push 23
        pop rcx
        mov r8d, 13421772
        call rect
        add r12d, 4
        add r15d, 4
        add r14d, -4
        shr r14d, 3
        mov edi, r12d
        mov esi, r15d
        mov rdx, rbx
        mov ecx, r14d
        mov r8d, 3355443
        xor r9d, r9d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp text
edit_box:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r14d, edx
        mov r15d, esi
        mov r12d, edi
        test r8d, r8d
        mov eax, 9744078
        mov r8d, 3368601
        cmove r8d, eax
        push 21
        pop rcx
        call rect
        lea edi, [r12 + 1]
        lea esi, [r15 + 1]
        lea edx, [r14 - 2]
        push 19
        pop rcx
        mov r8d, 16777215
        call rect
        add r14d, -8
        shr r14d, 3
        mov rdi, rbx
        call length
        sub eax, r14d
        add r12d, 4
        add r15d, 2
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        add rbx, rax
        mov edi, r12d
        mov esi, r15d
        mov rdx, rbx
        mov ecx, r14d
        mov r8d, 3355443
        xor r9d, r9d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp text
starts:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rax
ftp_LBB10_1:
        mov dl, byte[rsi + rcx]
        test dl, dl
        je ftp_LBB10_4
        cmp byte[rdi + rcx], dl
        lea rcx, [rcx + 1]
        je ftp_LBB10_1
        xor eax, eax
ftp_LBB10_4:
        pop rbp
        ret
safe:
        push rbp
        mov rbp, rsp
        push 1
        pop rcx
ftp_LBB11_1:
        mov dl, byte[rdi]
        test dl, dl
        je ftp_LBB11_2
        xor eax, eax
        cmp dl, 32
        jb ftp_LBB11_5
        inc rdi
        cmp dl, 127
        jne ftp_LBB11_1
        jmp ftp_LBB11_5
ftp_LBB11_2:
        mov eax, ecx
ftp_LBB11_5:
        pop rbp
        ret
find:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        dec rax
ftp_LBB12_1:
        movsx ecx, byte[rax + 1]
        inc rax
        test ecx, ecx
        je ftp_LBB12_3
        cmp esi, ecx
        jne ftp_LBB12_1
ftp_LBB12_3:
        xor edx, edx
        test cl, cl
        cmove rax, rdx
        pop rbp
        ret
decimal:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        mov dl, byte[rcx]
        add dl, -58
        push -1
        pop rax
        cmp dl, -10
        jb ftp_LBB13_5
        xor edx, edx
ftp_LBB13_2:
        mov sil, byte[rcx]
        add sil, -48
        cmp sil, 9
        ja ftp_LBB13_3
        imul esi, edx, 10
        lea r8, [rcx + 1]
        mov qword[rdi], r8
        movsx ecx, byte[rcx]
        lea edx, [rsi + rcx]
        add edx, -48
        add esi, ecx
        mov rcx, r8
        cmp esi, 65584
        jl ftp_LBB13_2
        jmp ftp_LBB13_5
ftp_LBB13_3:
        mov eax, edx
ftp_LBB13_5:
        pop rbp
        ret
status:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [message]
ftp_LBB14_1:
        mov dl, byte[rdi + rax]
        test dl, dl
        je ftp_LBB14_4
        cmp rax, 254
        ja ftp_LBB14_4
        mov byte[rax + rcx], dl
        inc rax
        jmp ftp_LBB14_1
ftp_LBB14_4:
        mov byte[rax + rcx], 0
        pop rbp
        jmp draw
reset_deadline:
        push rbp
        mov rbp, rsp
        call clock_ticks
        add rax, 1500
        mov qword[deadline], rax
        pop rbp
        ret
wait_io:
        push rbp
        mov rbp, rsp
        push 15
        pop rdi
        push 1
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 1
        je ftp_LBB16_3
        call key_event
        and eax, -256
        cmp eax, 256
        jne ftp_LBB16_3
        lea rdi, [ftp_L_str_38]
        jmp ftp_LBB16_5
ftp_LBB16_3:
        call clock_ticks
        cmp rax, qword[deadline]
        jge ftp_LBB16_4
        push 1
        pop rax
        jmp ftp_LBB16_6
ftp_LBB16_4:
        lea rdi, [ftp_L_str_39]
ftp_LBB16_5:
        call status
        xor eax, eax
ftp_LBB16_6:
        pop rbp
        ret
session_error:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call disconnect
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp status
reply:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call next_line
        xor ebx, ebx
        test eax, eax
        je ftp_LBB18_13
        lea r14, [line]
        mov rdi, r14
        call length
        cmp eax, 4
        jl ftp_LBB18_13
        xor eax, eax
ftp_LBB18_3:
        cmp rax, 3
        je ftp_LBB18_6
        mov cl, byte[rax + r14]
        add cl, -58
        inc rax
        cmp cl, -10
        jae ftp_LBB18_3
        xor ebx, ebx
        jmp ftp_LBB18_13
ftp_LBB18_6:
        movsx eax, byte[line]
        mov dword[rbp - 48], eax
        mov byte[rbp - 44], al
        movsx r12d, byte[line+1]
        mov byte[rbp - 43], r12b
        movsx r13d, byte[line+2]
        mov byte[rbp - 42], r13b
        mov byte[rbp - 41], 0
        movzx eax, byte[line+3]
        cmp eax, 32
        je ftp_LBB18_12
        xor ebx, ebx
        cmp eax, 45
        jne ftp_LBB18_13
        lea r14, [line]
        lea r15, [rbp - 44]
ftp_LBB18_9:
        call next_line
        test eax, eax
        je ftp_LBB18_13
        mov rdi, r14
        mov rsi, r15
        call starts
        mov cl, byte[line+3]
        test eax, eax
        je ftp_LBB18_9
        cmp cl, 32
        jne ftp_LBB18_9
ftp_LBB18_12:
        imul eax, dword[rbp - 48], 100
        imul ecx, r12d, 10
        add ecx, eax
        lea ebx, [rcx + r13]
        add ebx, -5328
        lea rdi, [line]
        call log_message
ftp_LBB18_13:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
command:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12, rsi
        mov rbx, rdi
        call length
        mov r15d, eax
        lea r14, [command_buf]
        mov rdi, r14
        mov esi, 520
        mov rdx, rbx
        call copy
        test r12, r12
        je ftp_LBB19_4
        mov rdi, r12
        call safe
        test eax, eax
        je ftp_LBB19_5
        mov rdi, r12
        call length
        add eax, r15d
        cmp eax, 516
        jg ftp_LBB19_5
        movsxd rax, r15d
        lea rdi, [rax + r14]
        inc rdi
        mov byte[rdi - 1], 32
        mov esi, 519
        sub esi, r15d
        mov rdx, r12
        call copy
        mov rdi, r12
        call length
        add r15d, eax
        inc r15d
ftp_LBB19_4:
        movsxd r15, r15d
        mov word[r15 + r14], 2573
        add r15d, 2
        call reset_deadline
        mov rdi, rbx
        call log_message
        mov rdi, qword[ctrl]
        mov rsi, r14
        mov edx, r15d
        call send_all
        test eax, eax
        je ftp_LBB19_5
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp reply
ftp_LBB19_5:
        xor eax, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
join:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12b, byte[rdx]
        test r12b, r12b
        je ftp_LBB20_15
        mov rbx, rdx
        mov r15, rsi
        mov r14, rdi
        mov rdi, rdx
        call safe
        test eax, eax
        je ftp_LBB20_15
        lea rsi, [ftp_L_str_40]
        mov rdi, rbx
        call equal
        test eax, eax
        jne ftp_LBB20_15
        lea rsi, [ftp_L_str_41]
        mov rdi, rbx
        call equal
        test eax, eax
        je ftp_LBB20_4
ftp_LBB20_15:
        xor eax, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ftp_LBB20_4:
        lea rax, [rbx + 1]
ftp_LBB20_5:
        test r12b, r12b
        je ftp_LBB20_9
        movzx ecx, r12b
        cmp ecx, 47
        je ftp_LBB20_15
        cmp ecx, 92
        je ftp_LBB20_15
        mov r12b, byte[rax]
        inc rax
        jmp ftp_LBB20_5
ftp_LBB20_9:
        mov rdi, r15
        call length
        mov r12d, eax
        mov rdi, rbx
        call length
        add eax, r12d
        cmp eax, 254
        jg ftp_LBB20_15
        mov rdi, r14
        mov esi, 256
        mov rdx, r15
        call copy
        test r12d, r12d
        je ftp_LBB20_11
        movsxd rax, r12d
        cmp byte[r14 + rax - 1], 47
        jne ftp_LBB20_13
        jmp ftp_LBB20_14
ftp_LBB20_11:
        xor eax, eax
ftp_LBB20_13:
        inc r12d
        mov byte[r14 + rax], 47
        movsxd rax, r12d
ftp_LBB20_14:
        add r14, rax
        mov esi, 256
        sub esi, r12d
        mov rdi, r14
        mov rdx, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp copy
local_list:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        lea rsi, [panes+58368]
        xor r14d, r14d
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 64], rax
        test rax, rax
        js ftp_LBB21_19
        lea rdi, [panes]
        call clear_pane
        lea rcx, [chunk]
        mov r13d, 256
ftp_LBB21_2:
        mov r8d, 4096
        push 13
        pop rdi
        push 30
        pop rsi
        mov rdx, qword[rbp - 64]
        call native_call
        mov r12, rax
        test rax, rax
        jle ftp_LBB21_18
        lea r14, [chunk+24]
        lea rbx, [chunk+16]
        xor r15d, r15d
        lea rcx, [chunk]
ftp_LBB21_4:
        cmp r12, r15
        jle ftp_LBB21_2
        movzx edx, byte[r15 + rcx]
        test dl, 8
        jne ftp_LBB21_17
        lea rax, [rcx + r15]
        xor ecx, ecx
ftp_LBB21_7:
        cmp rcx, 8
        je ftp_LBB21_8
        mov sil, byte[rbx + rcx]
        cmp sil, 32
        je ftp_LBB21_10
        mov byte[rbp + rcx - 53], sil
        inc rcx
        jmp ftp_LBB21_7
ftp_LBB21_8:
        push 8
        pop rcx
ftp_LBB21_10:
        cmp byte[rax + 24], 32
        je ftp_LBB21_12
        mov esi, ecx
        inc ecx
        mov byte[rbp + rsi - 53], 46
ftp_LBB21_12:
        mov esi, ecx
        add ecx, 3
        lea r8, [rsi + rbp]
        add r8, -53
        xor edi, edi
ftp_LBB21_13:
        cmp rdi, 3
        je ftp_LBB21_16
        mov r9b, byte[r14 + rdi]
        cmp r9b, 32
        je ftp_LBB21_15
        mov byte[r8 + rdi], r9b
        inc rdi
        jmp ftp_LBB21_13
ftp_LBB21_15:
        add esi, edi
        mov ecx, esi
ftp_LBB21_16:
        movsxd rcx, ecx
        mov byte[rbp + rcx - 53], 0
        lea rsi, [rax + 32]
        cmp byte[rax + 32], 0
        lea rax, [rbp - 53]
        cmove rsi, rax
        shr edx, 4
        and edx, 1
        lea rdi, [panes]
        call add_entry
        lea rcx, [chunk]
ftp_LBB21_17:
        add r15, r13
        add rbx, r13
        add r14, r13
        jmp ftp_LBB21_4
ftp_LBB21_18:
        push 6
        pop rdi
        mov rsi, qword[rbp - 64]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor r14d, r14d
        test r12, r12
        sete r14b
ftp_LBB21_19:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
remote_list:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call passive
        test eax, eax
        je ftp_LBB22_1
        movzx eax, byte[names_only]
        mov ecx, eax
        xor ecx, 1
        mov qword[rbp - 48], rcx
        lea rcx, [ftp_L_str_42]
        lea rdi, [ftp_L_str_43]
        test eax, eax
        cmovne rdi, rcx
        xor r14d, r14d
        xor esi, esi
        call command
        cmp eax, 400
        jl ftp_LBB22_6
        test byte[names_only], 1
        jne ftp_LBB22_6
        lea rdi, [data]
        call close_stream
        call passive
        test eax, eax
        je ftp_LBB22_1
        lea rdi, [ftp_L_str_12]
        mov qword[rbp - 48], 0
        xor esi, esi
        call command
ftp_LBB22_6:
        cmp eax, 150
        je ftp_LBB22_8
        cmp eax, 125
        jne ftp_LBB22_27
ftp_LBB22_8:
        cmp byte[names_only], 0
        jne ftp_LBB22_10
        lea rdi, [panes+58640]
        call clear_pane
ftp_LBB22_10:
        xor r13d, r13d
        lea r15, [chunk]
        xor ebx, ebx
ftp_LBB22_11:
        mov rdi, qword[data]
        mov rsi, r15
        mov edx, 4096
        call receive
        mov r14, rax
        test rax, rax
        jle ftp_LBB22_23
        xor r12d, r12d
        lea rdi, [line]
ftp_LBB22_13:
        cmp r14, r12
        je ftp_LBB22_11
        movzx eax, byte[r12 + r15]
        cmp eax, 13
        je ftp_LBB22_22
        movsxd rcx, r13d
        cmp eax, 10
        jne ftp_LBB22_19
        mov byte[rcx + rdi], 0
        xor r13d, r13d
        test ebx, ebx
        jne ftp_LBB22_17
        mov rdi, qword[rbp - 48]
        call list_line
        lea rdi, [line]
ftp_LBB22_17:
        xor ebx, ebx
        jmp ftp_LBB22_22
ftp_LBB22_19:
        cmp r13d, 1023
        setge dl
        test al, al
        sete sil
        or sil, dl
        jne ftp_LBB22_20
        inc r13d
        mov byte[rcx + rdi], al
        jmp ftp_LBB22_22
ftp_LBB22_20:
        push 1
        pop rbx
ftp_LBB22_22:
        inc r12
        jmp ftp_LBB22_13
ftp_LBB22_23:
        test r13d, r13d
        sete al
        test ebx, ebx
        setne cl
        or cl, al
        jne ftp_LBB22_25
        movsxd rax, r13d
        lea rcx, [line]
        mov byte[rax + rcx], 0
        mov rdi, qword[rbp - 48]
        call list_line
ftp_LBB22_25:
        lea rdi, [data]
        call close_stream
        test r14, r14
        je ftp_LBB22_26
ftp_LBB22_1:
        xor r14d, r14d
ftp_LBB22_27:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ftp_LBB22_26:
        call reply
        cmp eax, 226
        sete cl
        cmp eax, 250
        sete al
        or al, cl
        movzx r14d, al
        jmp ftp_LBB22_27
ready:
        push rbp
        mov rbp, rsp
        mov eax, dword[panes+117276]
        or eax, dword[panes+58636]
        lea rax, [ftp_L_str_48]
        lea rdi, [ftp_L_str_49]
        cmovne rdi, rax
        pop rbp
        jmp status
disconnect:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rdi, [data]
        call close_stream
        lea rdi, [ctrl]
        call close_stream
        xor ebx, ebx
        push 13
        pop rdi
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and dword[show_log], 0
        and dword[editor], 0
        and dword[confirm], 0
        and dword[ctrl_pos], 0
        and dword[ctrl_len], 0
        mov byte[names_only], bl
        mov byte[connected], bl
        mov byte[filter], bl
        mov byte[edit_text+768], bl
        call layout
        add rsp, 8
        pop rbx
        pop rbp
        jmp draw
close_stream:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov r8, qword[rdi]
        test r8, r8
        jle ftp_LBB25_2
        push 13
        pop rdi
        push 55
        pop rsi
        xor edx, edx
        xor ecx, ecx
        call native_call
ftp_LBB25_2:
        and qword[rbx], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
next_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ecx, dword[ctrl_pos]
        xor r14d, r14d
        mov eax, dword[ctrl_len]
        lea rbx, [ctrl_buf]
        lea r15, [line]
ftp_LBB26_1:
        cmp ecx, eax
        jne ftp_LBB26_5
        mov rdi, qword[ctrl]
        mov rsi, rbx
        mov edx, 1024
        call receive
        test rax, rax
        jle ftp_LBB26_3
        mov dword[ctrl_len], eax
        xor ecx, ecx
ftp_LBB26_5:
        movsxd rdx, ecx
        inc ecx
        mov dword[ctrl_pos], ecx
        mov sil, byte[rdx + rbx]
        mov edx, r14d
        cmp sil, 10
        je ftp_LBB26_6
        cmp r14d, 1023
        setb dil
        cmp sil, 13
        setne r8b
        and r8b, dil
        cmp r8b, 1
        jne ftp_LBB26_1
        inc r14d
        mov byte[rdx + r15], sil
        jmp ftp_LBB26_1
ftp_LBB26_6:
        mov byte[rdx + r15], 0
        push 1
        pop rax
        jmp ftp_LBB26_7
ftp_LBB26_3:
        xor eax, eax
ftp_LBB26_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
log_message:
        push rbp
        mov rbp, rsp
        mov eax, dword[log_next]
        imul rcx, rax, 96
        xor edx, edx
        lea rsi, [log_lines]
ftp_LBB27_1:
        cmp rdx, 95
        je ftp_LBB27_4
        mov r8b, byte[rdi + rdx]
        test r8b, r8b
        je ftp_LBB27_4
        lea r9, [rcx + rdx]
        mov byte[rsi + r9], r8b
        inc rdx
        jmp ftp_LBB27_1
ftp_LBB27_4:
        add rsi, rcx
        mov byte[rdx + rsi], 0
        inc eax
        push 10
        pop rcx
        xor edx, edx
        div ecx
        mov dword[log_next], edx
        mov eax, dword[log_count]
        cmp eax, 9
        jg ftp_LBB27_6
        inc eax
        mov dword[log_count], eax
ftp_LBB27_6:
        pop rbp
        ret
receive:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov r15d, edx
        push 54
        pop r13
ftp_LBB28_1:
        push 13
        pop rdi
        mov rsi, r13
        mov rdx, rbx
        mov rcx, r15
        mov r8, r14
        call native_call
        cmp rax, -12
        jne ftp_LBB28_2
        call wait_io
        test eax, eax
        jne ftp_LBB28_1
        push -1
        pop r12
        jmp ftp_LBB28_6
ftp_LBB28_2:
        mov r12, rax
        test rax, rax
        jle ftp_LBB28_6
        call reset_deadline
ftp_LBB28_6:
        mov rax, r12
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
send_all:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edx
        mov r15, rsi
        mov r12, rdi
        push 13
        pop r13
        push 53
        pop rbx
ftp_LBB29_1:
        test r14d, r14d
        je ftp_LBB29_2
        mov dword[rbp - 44], r14d
        movsxd r14, r14d
ftp_LBB29_4:
        mov rdi, r13
        mov rsi, rbx
        mov rdx, r15
        mov rcx, r14
        mov r8, r12
        call native_call
        cmp rax, -12
        jne ftp_LBB29_5
        call wait_io
        test eax, eax
        jne ftp_LBB29_4
        jmp ftp_LBB29_9
ftp_LBB29_5:
        test rax, rax
        jle ftp_LBB29_6
        mov r14d, dword[rbp - 44]
        sub r14d, eax
        add r15, rax
        call reset_deadline
        jmp ftp_LBB29_1
ftp_LBB29_2:
        push 1
        pop rax
        jmp ftp_LBB29_9
ftp_LBB29_6:
        xor eax, eax
ftp_LBB29_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
ftp_LBB30_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je ftp_LBB30_4
        cmp cl, dl
        jne ftp_LBB30_4
        inc rax
        jmp ftp_LBB30_1
ftp_LBB30_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
clear_pane:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        xorps xmm0, xmm0
        movups dqword[rdi + 58624], xmm0
        add rdi, 58368
        lea rsi, [ftp_L_str_3]
        call equal
        test eax, eax
        jne ftp_LBB31_2
        lea rdx, [ftp_L_str_41]
        mov rdi, rbx
        mov esi, 224
        call copy
        push 1
        pop rax
        mov dword[rbx + 224], eax
        mov dword[rbx + 58624], eax
ftp_LBB31_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
add_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12b, byte[rsi]
        test r12b, r12b
        je ftp_LBB32_18
        mov ebx, edx
        mov r15, rsi
        mov r14, rdi
        mov rdi, rsi
        call safe
        test eax, eax
        je ftp_LBB32_18
        lea rsi, [ftp_L_str_40]
        mov rdi, r15
        call equal
        test eax, eax
        jne ftp_LBB32_18
        lea rsi, [ftp_L_str_41]
        mov rdi, r15
        call equal
        test eax, eax
        je ftp_LBB32_4
ftp_LBB32_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ftp_LBB32_4:
        lea rax, [r15 + 1]
ftp_LBB32_5:
        test r12b, r12b
        je ftp_LBB32_9
        movzx ecx, r12b
        cmp ecx, 47
        je ftp_LBB32_18
        cmp ecx, 92
        je ftp_LBB32_18
        mov r12b, byte[rax]
        inc rax
        jmp ftp_LBB32_5
ftp_LBB32_9:
        lea rax, [panes+58640]
        cmp r14, rax
        jne ftp_LBB32_14
        cmp byte[filter], 0
        je ftp_LBB32_14
        lea r12, [filter]
        mov r13, r15
ftp_LBB32_12:
        cmp byte[r13], 0
        je ftp_LBB32_18
        mov rdi, r13
        mov rsi, r12
        call starts
        inc r13
        test eax, eax
        je ftp_LBB32_12
ftp_LBB32_14:
        movsxd r12, dword[r14 + 58624]
        cmp r12, 255
        jg ftp_LBB32_16
        mov rdi, r15
        call length
        cmp eax, 224
        jl ftp_LBB32_17
ftp_LBB32_16:
        mov dword[r14 + 58636], 1
        jmp ftp_LBB32_18
ftp_LBB32_17:
        lea eax, [r12 + 1]
        mov dword[r14 + 58624], eax
        imul r12, r12, 228
        lea rdi, [r14 + r12]
        mov esi, 224
        mov rdx, r15
        call copy
        mov dword[r14 + r12 + 224], ebx
        jmp ftp_LBB32_18
passive:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        lea rdi, [ftp_L_str_44]
        xor ebx, ebx
        xor esi, esi
        call command
        cmp eax, 229
        jne ftp_LBB33_2
        push 1
        pop rbx
ftp_LBB33_4:
        mov edi, ebx
        call passive_port
        mov ebx, 0
        test eax, eax
        je ftp_LBB33_11
        mov rdx, qword[peer]
        movsxd rcx, eax
        xor ebx, ebx
        push 13
        pop rdi
        push 52
        pop rsi
        xor r8d, r8d
        call native_call
        mov qword[data], rax
        test rax, rax
        jle ftp_LBB33_11
        push 13
        pop r14
        push 56
        pop r15
        push 1
        pop r12
ftp_LBB33_7:
        mov r8, qword[data]
        mov rdi, r14
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        call native_call
        cmp rax, 1
        je ftp_LBB33_8
        xor ebx, ebx
        test rax, rax
        js ftp_LBB33_11
        call wait_io
        test eax, eax
        jne ftp_LBB33_7
        jmp ftp_LBB33_11
ftp_LBB33_2:
        cmp eax, 400
        jl ftp_LBB33_11
        lea rdi, [ftp_L_str_45]
        xor ebx, ebx
        xor esi, esi
        call command
        cmp eax, 227
        je ftp_LBB33_4
        jmp ftp_LBB33_11
ftp_LBB33_8:
        mov ebx, r12d
ftp_LBB33_11:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
list_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp byte[names_only], 1
        jne ftp_LBB34_1
        lea rdi, [line]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp log_message
ftp_LBB34_1:
        test edi, edi
        je ftp_LBB34_12
        lea r14, [line]
        push 32
        pop rsi
        mov rdi, r14
        call find
        test rax, rax
        je ftp_LBB34_24
        mov rbx, rax
        inc rbx
        mov byte[rax], 0
        lea r15, [ftp_L_str_46]
        lea r12, [ftp_L_str_47]
        push 59
        pop r13
ftp_LBB34_4:
        test r14, r14
        je ftp_LBB34_24
        cmp byte[r14], 0
        je ftp_LBB34_24
        mov rdi, r14
        mov rsi, r15
        call istarts
        test eax, eax
        jne ftp_LBB34_7
        mov rdi, r14
        mov rsi, r12
        call istarts
        test eax, eax
        jne ftp_LBB34_10
        mov rdi, r14
        mov esi, r13d
        call find
        lea r14, [rax + 1]
        test rax, rax
        cmove r14, rax
        jmp ftp_LBB34_4
ftp_LBB34_12:
        movzx eax, byte[line]
        cmp eax, 100
        je ftp_LBB34_14
        cmp eax, 45
        jne ftp_LBB34_24
ftp_LBB34_14:
        xor ecx, ecx
        lea rsi, [line]
        mov rdx, 4294967809
        mov edi, eax
ftp_LBB34_15:
        cmp ecx, 8
        je ftp_LBB34_16
ftp_LBB34_17:
        cmp dil, 32
        ja ftp_LBB34_19
        movzx edi, dil
        bt rdx, rdi
        jb ftp_LBB34_20
ftp_LBB34_19:
        mov dil, byte[rsi + 1]
        inc rsi
        jmp ftp_LBB34_17
ftp_LBB34_22:
        inc rsi
ftp_LBB34_20:
        movzx edi, byte[rsi]
        cmp edi, 32
        je ftp_LBB34_22
        cmp edi, 9
        je ftp_LBB34_22
        inc ecx
        jmp ftp_LBB34_15
ftp_LBB34_24:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ftp_LBB34_16:
        xor edx, edx
        cmp al, 100
        sete dl
        lea rdi, [panes+58640]
        jmp ftp_LBB34_8
ftp_LBB34_7:
        lea rdi, [panes+58640]
        push 1
        pop rdx
        mov rsi, rbx
        jmp ftp_LBB34_8
ftp_LBB34_10:
        lea rdi, [panes+58640]
        mov rsi, rbx
        xor edx, edx
ftp_LBB34_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp add_entry
passive_port:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r14d, edi
        lea rdi, [line]
        push 40
        pop rsi
        call find
        xor ebx, ebx
        test rax, rax
        je ftp_LBB35_11
        lea rcx, [rax + 1]
        mov qword[rbp - 40], rcx
        test r14d, r14d
        je ftp_LBB35_2
        lea rcx, [rax + 2]
        mov qword[rbp - 40], rcx
        mov r14b, byte[rax + 1]
        test r14b, r14b
        je ftp_LBB35_11
        lea rcx, [rax + 3]
        mov qword[rbp - 40], rcx
        cmp byte[rax + 2], r14b
        jne ftp_LBB35_11
        mov rcx, rax
        add rcx, 4
        mov qword[rbp - 40], rcx
        cmp byte[rax + 3], r14b
        jne ftp_LBB35_11
        lea rdi, [rbp - 40]
        call decimal
        test eax, eax
        jle ftp_LBB35_11
        mov rcx, qword[rbp - 40]
        cmp byte[rcx], r14b
        jne ftp_LBB35_11
        xor ebx, ebx
        cmp byte[rcx + 1], 41
        cmove ebx, eax
        jmp ftp_LBB35_11
ftp_LBB35_2:
        xor r15d, r15d
        lea r14, [rbp - 40]
        xor r12d, r12d
ftp_LBB35_3:
        cmp r12d, 6
        je ftp_LBB35_4
        mov rdi, r14
        call decimal
        xor ebx, ebx
        cmp eax, 255
        ja ftp_LBB35_11
        mov rcx, qword[rbp - 40]
        lea rdx, [rcx + 1]
        mov qword[rbp - 40], rdx
        movsx ecx, byte[rcx]
        xor edx, edx
        cmp r12d, 5
        setne dl
        lea edx, [rdx + 2*rdx]
        add edx, 41
        cmp edx, ecx
        jne ftp_LBB35_11
        mov ecx, r15d
        shl ecx, 8
        or eax, ecx
        cmp r12d, 4
        cmovae r15d, eax
        inc r12d
        jmp ftp_LBB35_3
ftp_LBB35_4:
        mov ebx, r15d
ftp_LBB35_11:
        mov eax, ebx
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
istarts:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rax
ftp_LBB36_1:
        movsx edx, byte[rsi + rcx]
        test edx, edx
        je ftp_LBB36_4
        movsx r8d, byte[rdi + rcx]
        lea r9d, [r8 - 65]
        mov r10d, r8d
        or r10d, 32
        cmp r9b, 26
        cmovae r10d, r8d
        cmp r10d, edx
        jne ftp_LBB36_3
        inc rcx
        jmp ftp_LBB36_1
ftp_LBB36_3:
        xor eax, eax
ftp_LBB36_4:
        pop rbp
        ret
submit_editor:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 264
        mov eax, edi
        shl rax, 8
        lea rbx, [edit_text]
        add rbx, rax
        and dword[editor], 0
        and dword[confirm], 0
        cmp edi, 2
        je ftp_LBB37_3
        cmp edi, 3
        jne ftp_LBB37_6
        lea rdi, [filter]
        mov esi, 256
        mov rdx, rbx
        call copy
        add rsp, 264
        pop rbx
        pop rbp
        jmp refresh
ftp_LBB37_3:
        lea rsi, [panes+117008]
        lea rdi, [rbp - 272]
        mov rdx, rbx
        call join
        test eax, eax
        je ftp_LBB37_11
        lea rdi, [ftp_L_str_17]
        mov rsi, rbx
        call command
        add eax, -200
        cmp eax, 100
        jae ftp_LBB37_11
        mov byte[rbx], 0
        call refresh
        jmp ftp_LBB37_13
ftp_LBB37_6:
        lea rdx, [panes+58368]
        lea rdi, [rbp - 272]
        mov esi, 256
        call copy
        cmp byte[rbx], 47
        jne ftp_LBB37_10
        lea rdi, [panes+58368]
        mov esi, 256
        mov rdx, rbx
        call copy
        test eax, eax
        je ftp_LBB37_10
        call local_list
        test eax, eax
        je ftp_LBB37_10
        call ready
        jmp ftp_LBB37_13
ftp_LBB37_10:
        lea rdi, [panes+58368]
        lea rdx, [rbp - 272]
        mov esi, 256
        call copy
        call local_list
        lea rdi, [ftp_L_str_52]
        jmp ftp_LBB37_12
ftp_LBB37_11:
        lea rdi, [ftp_L_str_51]
ftp_LBB37_12:
        call status
ftp_LBB37_13:
        add rsp, 264
        pop rbx
        pop rbp
        ret
remove_remote:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        movsxd rax, dword[panes+117268]
        cmp eax, dword[panes+117264]
        jge ftp_LBB38_10
        mov ebx, edi
        imul rax, rax, 228
        lea rcx, [panes]
        cmp dword[rax + rcx + 58864], edi
        jne ftp_LBB38_3
        lea r14, [rax + rcx]
        add r14, 58640
        lea rsi, [ftp_L_str_41]
        mov rdi, r14
        call equal
        test eax, eax
        je ftp_LBB38_5
ftp_LBB38_3:
        lea rdi, [ftp_L_str_53]
ftp_LBB38_4:
        pop rbx
        pop r14
        pop rbp
        jmp status
ftp_LBB38_10:
        pop rbx
        pop r14
        pop rbp
        ret
ftp_LBB38_5:
        cmp ebx, 1
        push 3
        pop rax
        sbb eax, 0
        cmp dword[confirm], eax
        jne ftp_LBB38_6
        and dword[confirm], 0
        test ebx, ebx
        lea rax, [ftp_L_str_13]
        lea rdi, [ftp_L_str_15]
        cmove rdi, rax
        mov rsi, r14
        call command
        add eax, -200
        cmp eax, 100
        jae ftp_LBB38_8
        pop rbx
        pop r14
        pop rbp
        jmp refresh
ftp_LBB38_6:
        mov dword[confirm], eax
        lea rdi, [ftp_L_str_54]
        jmp ftp_LBB38_4
ftp_LBB38_8:
        lea rdi, [ftp_L_str_55]
        jmp ftp_LBB38_4
activate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        mov ebx, dword[active]
        imul rcx, rbx, 58640
        lea rax, [panes]
        movsxd rdx, dword[rcx + rax + 58628]
        cmp edx, dword[rcx + rax + 58624]
        jge ftp_LBB39_45
        add rcx, rax
        imul rdx, rdx, 228
        lea r14, [rcx + rdx]
        cmp dword[rcx + rdx + 224], 0
        je ftp_LBB39_2
        mov edi, ebx
        mov rsi, r14
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp change_dir
ftp_LBB39_2:
        cmp dword[confirm], 0
        je ftp_LBB39_3
ftp_LBB39_16:
        test ebx, ebx
        sete bl
ftp_LBB39_17:
        and dword[confirm], 0
        lea rsi, [panes+58368]
        lea rdi, [rbp - 320]
        mov rdx, r14
        call join
        test eax, eax
        je ftp_LBB39_41
        test bl, bl
        je ftp_LBB39_21
        push 4
        pop rdi
        lea rsi, [rbp - 320]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js ftp_LBB39_41
        mov r15, rax
        lea rdi, [ftp_L_str_60]
        jmp ftp_LBB39_23
ftp_LBB39_3:
        xor ecx, ecx
        test ebx, ebx
        sete cl
        imul rcx, rcx, 58640
        movsxd rdx, dword[rcx + rax + 58624]
        xor r12d, r12d
        test edx, edx
        mov qword[rbp - 56], rdx
        cmovg r12d, edx
        lea r15, [rax + rcx]
        mov qword[rbp - 48], r12
        neg r12
        push -1
        pop r13
ftp_LBB39_4:
        lea rax, [r12 + r13]
        cmp rax, -1
        je ftp_LBB39_5
        mov rdi, r15
        mov rsi, r14
        call equal
        inc r13
        add r15, 228
        test eax, eax
        je ftp_LBB39_4
        jmp ftp_LBB39_7
ftp_LBB39_21:
        push 11
        pop rdi
        push 6
        pop rsi
        lea rdx, [rbp - 320]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js ftp_LBB39_41
        push -1
        pop r15
        lea rdi, [ftp_L_str_61]
ftp_LBB39_23:
        call status
        call passive
        xor r12d, r12d
        test eax, eax
        je ftp_LBB39_36
        lea rax, [ftp_L_str_62]
        lea rdi, [ftp_L_str_63]
        test bl, bl
        cmovne rdi, rax
        mov rsi, r14
        call command
        cmp eax, 150
        je ftp_LBB39_26
        cmp eax, 125
        jne ftp_LBB39_36
ftp_LBB39_26:
        lea r14, [chunk]
        push 7
        pop r12
ftp_LBB39_27:
        test bl, bl
        je ftp_LBB39_30
        mov ecx, 4096
        push 5
        pop rdi
        mov rsi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        mov r13, rax
        test rax, rax
        jle ftp_LBB39_33
        mov rdi, qword[data]
        mov rsi, r14
        mov edx, r13d
        call send_all
        test eax, eax
        jne ftp_LBB39_27
        jmp ftp_LBB39_32
ftp_LBB39_30:
        mov rdi, qword[data]
        mov rsi, r14
        mov edx, 4096
        call receive
        mov r13, rax
        test rax, rax
        jle ftp_LBB39_33
        push 11
        pop rdi
        mov rsi, r12
        mov rdx, r14
        mov rcx, r13
        xor r8d, r8d
        call native_call
        test rax, rax
        jns ftp_LBB39_27
ftp_LBB39_32:
        push 1
        pop r13
ftp_LBB39_33:
        lea rdi, [data]
        call close_stream
        xor r12d, r12d
        test r13, r13
        jne ftp_LBB39_36
        call reply
        cmp eax, 226
        setne cl
        cmp eax, 250
        setne al
        and al, cl
        mov ecx, ebx
        or cl, al
        je ftp_LBB39_48
        xor al, 1
        movzx r12d, al
ftp_LBB39_36:
        mov r14d, r12d
        test bl, bl
        jne ftp_LBB39_38
ftp_LBB39_37:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14d, r12d
ftp_LBB39_38:
        test r15, r15
        js ftp_LBB39_40
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
ftp_LBB39_40:
        test r14d, r14d
        je ftp_LBB39_41
        call refresh
        cmp byte[connected], 1
        jne ftp_LBB39_45
        lea rdi, [ftp_L_str_59]
        jmp ftp_LBB39_44
ftp_LBB39_41:
        lea rdi, [ftp_L_str_58]
        call session_error
        jmp ftp_LBB39_45
ftp_LBB39_5:
        mov r13, qword[rbp - 48]
ftp_LBB39_7:
        xor r15d, r15d
        cmp r13, qword[rbp - 56]
        setl r15b
        test ebx, ebx
        je ftp_LBB39_11
        lea rsi, [panes+58368]
        lea rdi, [rbp - 320]
        mov rdx, r14
        call join
        test eax, eax
        je ftp_LBB39_47
        push 4
        pop rdi
        lea rsi, [rbp - 320]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js ftp_LBB39_11
        push 6
        pop rdi
        mov rsi, rax
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop r15
ftp_LBB39_11:
        test r15d, r15d
        je ftp_LBB39_12
ftp_LBB39_15:
        mov dword[confirm], 1
        lea rdi, [ftp_L_str_57]
        jmp ftp_LBB39_44
ftp_LBB39_12:
        xor ebx, ebx
        cmp dword[active], 0
        jne ftp_LBB39_17
        cmp dword[panes+117276], 0
        jne ftp_LBB39_15
        cmp byte[filter], 0
        je ftp_LBB39_16
        jmp ftp_LBB39_15
ftp_LBB39_47:
        lea rdi, [ftp_L_str_56]
ftp_LBB39_44:
        call status
ftp_LBB39_45:
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ftp_LBB39_48:
        xor r12d, r12d
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        push 1
        pop r14
        jne ftp_LBB39_37
        jmp ftp_LBB39_38
select_row:
        push rbp
        mov rbp, rsp
        test esi, esi
        js ftp_LBB40_4
        cmp esi, dword[rdi + 58624]
        jge ftp_LBB40_4
        mov dword[rdi + 58628], esi
        mov eax, dword[rdi + 58632]
        cmp esi, eax
        setge dl
        cmovl eax, esi
        lea ecx, [rax + 14]
        cmp esi, ecx
        setl r8b
        test dl, r8b
        jne ftp_LBB40_4
        lea edx, [rsi - 13]
        cmp esi, ecx
        cmovge eax, edx
        mov dword[rdi + 58632], eax
ftp_LBB40_4:
        pop rbp
        jmp draw
change_dir:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 520
        mov r15, rsi
        mov r14d, edi
        mov eax, edi
        imul rax, rax, 58640
        lea rcx, [panes]
        lea rbx, [rax + rcx]
        add rbx, 58368
        lea rdi, [rbp - 544]
        mov esi, 256
        mov rdx, rbx
        call copy
        lea rsi, [ftp_L_str_41]
        mov rdi, r15
        call equal
        test eax, eax
        je ftp_LBB41_9
        lea r15, [rbp - 288]
        lea rdx, [rbp - 544]
        mov rdi, r15
        mov esi, 256
        call copy
        mov rdi, r15
        call length
        test eax, eax
        push 1
        pop rcx
        cmovle ecx, eax
ftp_LBB41_2:
        cmp eax, 2
        jl ftp_LBB41_5
        mov edx, eax
        cmp byte[rbp + rdx - 289], 47
        je ftp_LBB41_4
        dec eax
        jmp ftp_LBB41_2
ftp_LBB41_9:
        lea rdi, [rbp - 288]
        lea rsi, [rbp - 544]
        mov rdx, r15
        call join
        test eax, eax
        jne ftp_LBB41_6
        lea rdi, [ftp_L_str_64]
        jmp ftp_LBB41_11
ftp_LBB41_4:
        mov ecx, eax
ftp_LBB41_5:
        cmp ecx, 3
        push 2
        pop rax
        cmovge eax, ecx
        mov byte[rbp + rax - 289], 0
ftp_LBB41_6:
        test r14d, r14d
        je ftp_LBB41_14
        lea rdi, [ftp_L_str_33]
        lea rsi, [rbp - 288]
        call command
        add eax, -200
        cmp eax, 100
        jae ftp_LBB41_8
        lea rdx, [rbp - 288]
        mov rdi, rbx
        mov esi, 256
        call copy
        call remote_list
        test eax, eax
        jne ftp_LBB41_16
        lea rdi, [ftp_L_str_37]
        call session_error
        jmp ftp_LBB41_17
ftp_LBB41_14:
        lea rdx, [rbp - 288]
        mov rdi, rbx
        mov esi, 256
        call copy
        call local_list
        test eax, eax
        je ftp_LBB41_15
ftp_LBB41_16:
        call ready
        jmp ftp_LBB41_17
ftp_LBB41_8:
        lea rdi, [ftp_L_str_65]
        call status
ftp_LBB41_17:
        add rsp, 520
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ftp_LBB41_15:
        lea rdx, [rbp - 544]
        mov rdi, rbx
        mov esi, 256
        call copy
        call local_list
        lea rdi, [ftp_L_str_65]
ftp_LBB41_11:
        add rsp, 520
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp status
refresh:
        push rbp
        mov rbp, rsp
        call local_list
        test eax, eax
        je ftp_LBB42_2
        call remote_list
        test eax, eax
        je ftp_LBB42_2
        pop rbp
        jmp ready
ftp_LBB42_2:
        lea rdi, [ftp_L_str_37]
        pop rbp
        jmp session_error
ftp_L_str:
        db 97,110,111,110,121,109,111,117,115,0
ftp_L_str_1:
        db 102,116,112,46,107,111,108,105,98,114,105,111,115,46,111,114,103,0
ftp_L_str_2:
        db 50,49,0
ftp_L_str_3:
        db 47,0
ftp_L_str_4:
        db 85,115,101,114,110,97,109,101,58,0
ftp_L_str_5:
        db 80,97,115,115,119,111,114,100,58,0
ftp_L_str_6:
        db 83,101,114,118,101,114,58,0
ftp_L_str_7:
        db 80,111,114,116,58,0
ftp_L_str_8:
        db 80,97,116,104,58,0
        align 4
ftp_L__const_draw_labels_rel:
        dd ftp_L_str_4-ftp_L__const_draw_labels_rel
        dd ftp_L_str_5-ftp_L__const_draw_labels_rel
        dd ftp_L_str_6-ftp_L__const_draw_labels_rel
        dd ftp_L_str_7-ftp_L__const_draw_labels_rel
        dd ftp_L_str_8-ftp_L__const_draw_labels_rel
ftp_L_str_9:
        db 67,111,110,110,101,99,116,0
ftp_L_str_10:
        db 68,105,115,99,111,110,110,101,99,116,0
ftp_L_str_11:
        db 63,0
ftp_L_str_12:
        db 76,73,83,84,0
ftp_L_str_13:
        db 68,69,76,69,0
ftp_L_str_14:
        db 82,68,73,82,0
ftp_L_str_15:
        db 82,77,68,0
ftp_L_str_16:
        db 67,104,97,110,103,101,0
ftp_L_str_17:
        db 77,75,68,0
ftp_L_str_18:
        db 72,105,100,101,32,108,111,103,0
ftp_L_str_19:
        db 83,104,111,119,32,108,111,103,0
ftp_L_str_20:
        db 67,111,112,121,0
ftp_L_str_21:
        db 84,97,98,58,32,112,97,110,101,32,32,32,32,69,110,116,101,114,58,32,111,112,101,110,32,47,32,116,114,97,110,115,102,101,114,32,32,32,32,66,97,99,107,115,112,97,99,101,58,32,112,97,114,101,110,116,32,32,32,32,70,53,58,32,114,101,102,114,101,115,104,0
ftp_L_str_22:
        db 102,116,112,58,47,47,0
ftp_L_str_23:
        db 69,110,116,101,114,32,97,32,115,101,114,118,101,114,32,97,110,100,32,112,111,114,116,32,40,49,45,54,53,53,51,53,41,46,0
ftp_L_str_24:
        db 67,111,110,110,101,99,116,105,110,103,46,46,46,0
ftp_L_str_25:
        db 78,97,109,101,32,114,101,115,111,108,117,116,105,111,110,32,102,97,105,108,101,100,46,0
ftp_L_str_26:
        db 67,111,110,110,101,99,116,105,111,110,32,102,97,105,108,101,100,46,0
ftp_L_str_27:
        db 83,101,114,118,101,114,32,103,114,101,101,116,105,110,103,32,102,97,105,108,101,100,46,0
ftp_L_str_28:
        db 85,83,69,82,0
ftp_L_str_29:
        db 80,65,83,83,0
ftp_L_str_30:
        db 76,111,103,105,110,32,102,97,105,108,101,100,46,0
ftp_L_str_31:
        db 84,89,80,69,0
ftp_L_str_32:
        db 73,0
ftp_L_str_33:
        db 67,87,68,0
ftp_L_str_34:
        db 67,97,110,110,111,116,32,111,112,101,110,32,116,104,101,32,114,101,113,117,101,115,116,101,100,32,100,105,114,101,99,116,111,114,121,46,0
ftp_L_str_35:
        db 80,87,68,0
ftp_L_str_36:
        db 82,101,97,100,105,110,103,32,100,105,114,101,99,116,111,114,105,101,115,46,46,46,0
ftp_L_str_37:
        db 68,105,114,101,99,116,111,114,121,32,108,105,115,116,105,110,103,32,102,97,105,108,101,100,46,0
ftp_L_str_38:
        db 67,97,110,99,101,108,108,101,100,46,0
ftp_L_str_39:
        db 67,111,110,110,101,99,116,105,111,110,32,116,105,109,101,100,32,111,117,116,46,0
ftp_L_str_40:
        db 46,0
ftp_L_str_41:
        db 46,46,0
ftp_L_str_42:
        db 78,76,83,84,0
ftp_L_str_43:
        db 77,76,83,68,0
ftp_L_str_44:
        db 69,80,83,86,0
ftp_L_str_45:
        db 80,65,83,86,0
ftp_L_str_46:
        db 116,121,112,101,61,100,105,114,59,0
ftp_L_str_47:
        db 116,121,112,101,61,102,105,108,101,59,0
ftp_L_str_48:
        db 68,105,114,101,99,116,111,114,121,32,100,105,115,112,108,97,121,32,108,105,109,105,116,32,114,101,97,99,104,101,100,46,0
ftp_L_str_49:
        db 82,101,97,100,121,0
ftp_L_str_50:
        db 68,105,115,99,111,110,110,101,99,116,101,100,46,0
ftp_L_str_51:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,100,105,114,101,99,116,111,114,121,46,0
ftp_L_str_52:
        db 76,111,99,97,108,32,100,105,114,101,99,116,111,114,121,32,117,110,97,118,97,105,108,97,98,108,101,46,0
ftp_L_str_53:
        db 83,101,108,101,99,116,32,97,32,109,97,116,99,104,105,110,103,32,114,101,109,111,116,101,32,101,110,116,114,121,46,0
ftp_L_str_54:
        db 82,101,109,111,118,101,32,115,101,108,101,99,116,101,100,32,114,101,109,111,116,101,32,101,110,116,114,121,63,32,69,110,116,101,114,32,99,111,110,102,105,114,109,115,44,32,69,115,99,32,99,97,110,99,101,108,115,46,0
ftp_L_str_55:
        db 83,101,114,118,101,114,32,114,101,102,117,115,101,100,32,114,101,109,111,118,97,108,46,0
ftp_L_str_56:
        db 73,110,118,97,108,105,100,32,102,105,108,101,110,97,109,101,46,0
ftp_L_str_57:
        db 82,101,112,108,97,99,101,32,100,101,115,116,105,110,97,116,105,111,110,32,102,105,108,101,63,32,69,110,116,101,114,32,99,111,110,102,105,114,109,115,44,32,69,115,99,32,99,97,110,99,101,108,115,46,0
ftp_L_str_58:
        db 84,114,97,110,115,102,101,114,32,102,97,105,108,101,100,46,0
ftp_L_str_59:
        db 84,114,97,110,115,102,101,114,32,99,111,109,112,108,101,116,101,46,0
ftp_L_str_60:
        db 85,112,108,111,97,100,105,110,103,46,46,46,0
ftp_L_str_61:
        db 68,111,119,110,108,111,97,100,105,110,103,46,46,46,0
ftp_L_str_62:
        db 83,84,79,82,0
ftp_L_str_63:
        db 82,69,84,82,0
ftp_L_str_64:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,46,0
ftp_L_str_65:
        db 68,105,114,101,99,116,111,114,121,32,117,110,97,118,97,105,108,97,98,108,101,46,0
ftp_L_str_66:
        db 78,97,109,101,32,108,105,115,116,105,110,103,32,102,97,105,108,101,100,46,0
virtual at ftp_bss
        align 16
fields:
        rb 1280
        align 4
connected:
        rb 1
        align 4
width:
        rb 4
        align 4
show_log:
        rb 4
        align 4
height:
        rb 4
        align 4
field:
        rb 4
        align 16
message:
        rb 256
        align 16
edit_text:
        rb 1024
        align 4
editor:
        rb 4
        align 16
panes:
        rb 117280
        align 4
active:
        rb 4
        align 4
log_count:
        rb 4
        align 16
log_lines:
        rb 960
        align 4
log_next:
        rb 4
        align 8
peer:
        rb 8
        align 8
ctrl:
        rb 8
        align 16
line:
        rb 1024
        align 8
deadline:
        rb 8
        align 8
data:
        rb 8
        align 4
names_only:
        rb 1
        align 4
confirm:
        rb 4
        align 4
ctrl_pos:
        rb 4
        align 4
ctrl_len:
        rb 4
        align 16
filter:
        rb 256
        align 16
ctrl_buf:
        rb 1024
        align 16
command_buf:
        rb 520
        align 16
chunk:
        rb 4096
end virtual
