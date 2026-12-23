; Generated native x86-64 assembly.
kterm_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        lea rbx, [rbp - 48]
        and dword[rbx], 0
        call pixels
        mov qword[canvas], rax
        mov rdi, rbx
        call serial_port_get_version
        test eax, eax
        jne kt_LBB0_2
        mov eax, dword[rbp - 48]
        cmp eax, 131072
        setb cl
        test ax, ax
        setne al
        test cl, al
        jne kt_LBB0_3
kt_LBB0_2:
        lea rax, [kt_L_str]
        mov qword[message], rax
kt_LBB0_3:
        push 1
        pop r15
        lea r14, [rbp - 304]
        mov ebx, 255
kt_LBB0_4:
        call paint
kt_LBB0_5:
        cmp dword[handle], 1
        mov edi, 0
        sbb rdi, rdi
        or rdi, 10
        test byte[closing], 1
        cmovne rdi, r15
        cmp dword[pending], 0
        cmovne rdi, r15
        call wait_input
        test eax, eax
        js kt_LBB0_122
        mov r12d, eax
        test r12b, 1
        je kt_LBB0_42
        call key_event
        test ax, ax
        js kt_LBB0_42
        mov ecx, eax
        and ecx, ebx
        mov r8d, eax
        shr r8d, 8
        and r8d, ebx
        cmp byte[settings], 1
        jne kt_LBB0_12
        cmp r8d, 1
        jne kt_LBB0_15
        cmp dword[popup], 0
        je kt_LBB0_23
        and dword[popup], 0
        jmp kt_LBB0_42
kt_LBB0_12:
        cmp r8d, 1
        je kt_LBB0_122
        cmp ecx, 13
        jne kt_LBB0_19
        call send_text
        jmp kt_LBB0_42
kt_LBB0_15:
        cmp al, 8
        je kt_LBB0_29
        movzx eax, al
        cmp eax, 9
        je kt_LBB0_28
        cmp eax, 13
        jne kt_LBB0_30
        call apply_settings
        jmp kt_LBB0_42
kt_LBB0_19:
        cmp r8d, 81
        je kt_LBB0_24
        cmp r8d, 73
        jne kt_LBB0_25
        push 8
        jmp kt_LBB0_22
kt_LBB0_23:
        mov byte[settings], 0
        jmp kt_LBB0_42
kt_LBB0_24:
        push -8
kt_LBB0_22:
        pop rdi
        call scroll
        jmp kt_LBB0_42
kt_LBB0_25:
        cmp r8d, 75
        sete sil
        mov edx, dword[cursor]
        test edx, edx
        setne dil
        and dil, sil
        cmp dil, 1
        jne kt_LBB0_33
        dec edx
        jmp kt_LBB0_27
kt_LBB0_28:
        mov eax, dword[focus]
        inc eax
        xor edx, edx
        push 3
        pop rcx
        div ecx
        mov dword[focus], edx
        mov byte[replace], 1
        jmp kt_LBB0_42
kt_LBB0_29:
        mov ecx, dword[focus]
        lea rsi, [edit]
        mov eax, dword[rsi + 4*rcx]
        xor edx, edx
        push 10
        pop rdi
        div edi
        mov dword[rsi + 4*rcx], eax
        mov byte[replace], 0
        jmp kt_LBB0_42
kt_LBB0_30:
        add ecx, -48
        cmp ecx, 9
        ja kt_LBB0_42
        mov eax, dword[focus]
        cmp byte[replace], 0
        je kt_LBB0_38
        lea rdx, [edit]
        and dword[rdx + 4*rax], 0
        xor edx, edx
        jmp kt_LBB0_39
kt_LBB0_33:
        cmp r8d, 77
        sete sil
        mov edi, dword[len]
        cmp edx, edi
        setl r9b
        and r9b, sil
        cmp r9b, 1
        jne kt_LBB0_35
        inc edx
kt_LBB0_27:
        mov dword[cursor], edx
        jmp kt_LBB0_42
kt_LBB0_35:
        cmp r8d, 79
        je kt_LBB0_41
        cmp r8d, 71
        jne kt_LBB0_110
        and dword[cursor], 0
        jmp kt_LBB0_42
kt_LBB0_38:
        lea rdx, [edit]
        mov edx, dword[rdx + 4*rax]
kt_LBB0_39:
        mov byte[replace], 0
        cmp eax, 2
        mov esi, 100000
        push 1
        pop rdi
        cmove esi, edi
        cmp edx, esi
        jae kt_LBB0_42
        imul edx, edx, 10
        add edx, ecx
        lea rcx, [edit]
        mov dword[rcx + 4*rax], edx
        jmp kt_LBB0_42
kt_LBB0_41:
        mov dword[cursor], edi
kt_LBB0_42:
        test r12b, 2
        je kt_LBB0_86
        call click_event
        cmp eax, -1
        je kt_LBB0_86
        movzx ecx, ax
        sar eax, 16
        cmp byte[settings], 1
        jne kt_LBB0_49
        cmp dword[popup], 0
        je kt_LBB0_55
        and dword[popup], 0
        add ecx, -106
        cmp ecx, 194
        setae cl
        cmp eax, 57
        setl dl
        or dl, cl
        jne kt_LBB0_86
        imul ecx, dword[nports], 17
        add ecx, 57
        cmp eax, ecx
        jge kt_LBB0_86
        add eax, -57
        xor edx, edx
        mov cx, 17
        div cx
        movzx eax, ax
        imul rax, rax, 88
        lea rcx, [ports]
        mov eax, dword[rax + rcx]
        mov dword[edit], eax
        jmp kt_LBB0_86
kt_LBB0_49:
        lea edx, [rax - 5]
        cmp edx, 23
        ja kt_LBB0_52
        lea eax, [rcx - 5]
        cmp eax, 23
        ja kt_LBB0_58
        mov al, 1
        mov byte[settings], al
        and dword[popup], 0
        and dword[focus], 0
        mov byte[replace], al
        mov eax, dword[port]
        mov dword[edit], eax
        mov eax, dword[config+4]
        mov dword[edit+4], eax
        movzx eax, byte[config+8]
        mov dword[edit+8], eax
        mov eax, dword[suffix]
kt_LBB0_77:
        mov dword[ending], eax
        jmp kt_LBB0_86
kt_LBB0_52:
        lea edx, [rax - 169]
        cmp edx, 21
        ja kt_LBB0_61
        lea eax, [rcx - 346]
        cmp eax, 40
        ja kt_LBB0_68
        call send_text
        jmp kt_LBB0_86
kt_LBB0_55:
        lea edx, [rax - 189]
        cmp edx, 23
        ja kt_LBB0_65
        lea eax, [rcx - 244]
        cmp eax, 57
        ja kt_LBB0_72
        call apply_settings
        jmp kt_LBB0_86
kt_LBB0_58:
        lea eax, [rcx - 34]
        cmp eax, 23
        ja kt_LBB0_70
        cmp dword[handle], 0
        je kt_LBB0_80
        mov byte[closing], 1
        jmp kt_LBB0_86
kt_LBB0_61:
        add ecx, -370
        cmp ecx, 17
        setae cl
        lea edx, [rax - 34]
        cmp edx, 130
        setae dl
        or dl, cl
        jne kt_LBB0_86
        cmp eax, 51
        ja kt_LBB0_78
        push 1
        jmp kt_LBB0_64
kt_LBB0_65:
        lea edx, [rcx - 178]
        cmp edx, 24
        setae dl
        lea esi, [rax - 31]
        cmp esi, 24
        setae sil
        or sil, dl
        jne kt_LBB0_74
        and dword[nports], 0
        lea rdi, [ports]
        mov esi, 704
        mov rdx, r14
        lea rcx, [nports]
        call serial_port_enum
        test eax, eax
        jne kt_LBB0_86
        xor eax, eax
        cmp dword[nports], 0
        setne al
        mov dword[popup], eax
        jmp kt_LBB0_86
kt_LBB0_68:
        lea eax, [rcx - 8]
        cmp eax, 333
        ja kt_LBB0_86
        mov eax, dword[cursor]
        cmp eax, 41
        push 40
        pop rdx
        cmovl eax, edx
        add ecx, -4
        shr ecx, 3
        add eax, ecx
        add eax, -40
        mov ecx, dword[len]
        cmp eax, ecx
        cmovl ecx, eax
        mov dword[cursor], ecx
        jmp kt_LBB0_86
kt_LBB0_70:
        add ecx, -63
        cmp ecx, 23
        ja kt_LBB0_86
        and dword[offset], 0
        and dword[count], 0
        and dword[first], 0
        jmp kt_LBB0_86
kt_LBB0_72:
        add ecx, -308
        cmp ecx, 61
        ja kt_LBB0_86
        mov byte[settings], 0
        jmp kt_LBB0_86
kt_LBB0_74:
        add eax, -32
        cmp eax, 89
        ja kt_LBB0_86
        lea edx, [rcx - 212]
        cmp edx, 157
        ja kt_LBB0_83
        movzx eax, al
        mov cl, 30
        div cl
        movzx eax, al
        jmp kt_LBB0_77
kt_LBB0_78:
        cmp eax, 146
        jb kt_LBB0_82
        push -1
kt_LBB0_64:
        pop rdi
        call scroll
        jmp kt_LBB0_86
kt_LBB0_80:
        mov edi, dword[port]
        lea rsi, [config]
        lea rdx, [handle]
        call serial_port_open
        test eax, eax
        je kt_LBB0_85
        mov edi, eax
        call problem
        jmp kt_LBB0_86
kt_LBB0_82:
        mov ecx, 145
        sub ecx, eax
        mov eax, dword[count]
        cmp eax, 9
        push 8
        pop rdx
        cmovl eax, edx
        add eax, -8
        imul eax, ecx
        xor edx, edx
        push 93
        pop rcx
        div ecx
        mov dword[offset], eax
        jmp kt_LBB0_86
kt_LBB0_83:
        add ecx, -106
        cmp ecx, 69
        ja kt_LBB0_86
        movzx eax, al
        mov cl, 30
        div cl
        movzx eax, al
        mov dword[focus], eax
        mov byte[replace], 1
        jmp kt_LBB0_86
kt_LBB0_85:
        call connected
kt_LBB0_86:
        test r12b, 8
        je kt_LBB0_88
        call wheel
        neg eax
        mov edi, eax
        call scroll
kt_LBB0_88:
        mov edi, dword[handle]
        test edi, edi
        je kt_LBB0_93
        mov eax, dword[pending]
        test eax, eax
        je kt_LBB0_94
        mov esi, dword[sent]
        sub eax, esi
        mov dword[rbp - 304], eax
        lea rax, [tx]
        add rsi, rax
        mov rdx, r14
        call serial_port_write
        test eax, eax
        je kt_LBB0_95
        cmp eax, -12
        jne kt_LBB0_97
        xor r13d, r13d
        mov eax, dword[pending]
        jmp kt_LBB0_98
kt_LBB0_93:
        xor r13d, r13d
        jmp kt_LBB0_109
kt_LBB0_94:
        xor r13d, r13d
        mov al, 1
        jmp kt_LBB0_99
kt_LBB0_95:
        mov edx, dword[sent]
        add edx, dword[rbp - 304]
        mov dword[sent], edx
        mov eax, dword[pending]
        xor r13d, r13d
        cmp edx, eax
        jne kt_LBB0_98
        push 62
        pop rdi
        lea rsi, [tx]
        call log_line
        and dword[sent], 0
        and dword[pending], 0
        xor eax, eax
        push 1
        pop r13
        jmp kt_LBB0_98
kt_LBB0_97:
        and dword[pending], 0
        mov byte[closing], 1
        xor eax, eax
        xor r13d, r13d
kt_LBB0_98:
        test eax, eax
        sete al
kt_LBB0_99:
        cmp byte[closing], 1
        jne kt_LBB0_102
        test al, al
        je kt_LBB0_102
        mov edi, dword[handle]
        call serial_port_close
        cmp eax, -12
        jne kt_LBB0_107
        jmp kt_LBB0_109
kt_LBB0_102:
        mov dword[rbp - 44], 255
        mov edi, dword[handle]
        mov rsi, r14
        lea rdx, [rbp - 44]
        call serial_port_read
        test eax, eax
        sete cl
        mov edx, dword[rbp - 44]
        test edx, edx
        setne sil
        and sil, cl
        cmp sil, 1
        jne kt_LBB0_104
        push 60
        pop rdi
        mov rsi, r14
        call log_line
        jmp kt_LBB0_108
kt_LBB0_104:
        cmp eax, -12
        je kt_LBB0_109
        test eax, eax
        je kt_LBB0_109
        mov edi, dword[handle]
        call serial_port_close
kt_LBB0_107:
        and dword[sent], 0
        and dword[pending], 0
        and dword[handle], 0
        mov byte[closing], 0
        lea rax, [kt_L_str_1]
        mov qword[message], rax
kt_LBB0_108:
        push 1
        pop r13
kt_LBB0_109:
        or r13d, r12d
        jne kt_LBB0_4
        jmp kt_LBB0_5
kt_LBB0_110:
        movsxd rsi, edi
        test edx, edx
        setne r9b
        cmp ecx, 8
        sete r10b
        test r10b, r9b
        je kt_LBB0_115
kt_LBB0_111:
        dec edx
        mov dword[cursor], edx
kt_LBB0_112:
        dec rsi
        mov dword[len], esi
        movsxd rax, edx
kt_LBB0_113:
        cmp rax, rsi
        jge kt_LBB0_42
        lea rdx, [input]
        mov cl, byte[rax + rdx + 1]
        mov byte[rax + rdx], cl
        inc rax
        jmp kt_LBB0_113
kt_LBB0_115:
        cmp edx, edi
        setl r9b
        cmp r8d, 83
        sete r8b
        and r8b, r9b
        cmp r8b, 1
        jne kt_LBB0_117
        cmp ecx, 8
        je kt_LBB0_111
        jmp kt_LBB0_112
kt_LBB0_117:
        add ecx, -32
        cmp ecx, 95
        setb cl
        cmp edi, 255
        setl r8b
        and r8b, cl
        cmp r8b, 1
        jne kt_LBB0_42
        movsxd rcx, edx
kt_LBB0_119:
        cmp rsi, rcx
        jle kt_LBB0_121
        lea r9, [input]
        mov r8b, byte[rsi + r9 - 1]
        mov byte[rsi + r9], r8b
        dec rsi
        jmp kt_LBB0_119
kt_LBB0_121:
        inc edx
        mov dword[cursor], edx
        lea rdx, [input]
        mov byte[rcx + rdx], al
        inc edi
        mov dword[len], edi
        jmp kt_LBB0_42
kt_LBB0_122:
        mov edi, dword[handle]
        test edi, edi
        je kt_LBB0_124
        call serial_port_close
kt_LBB0_124:
        add rsp, 264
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
        sub rsp, 72
        xor edi, edi
        xor esi, esi
        mov edx, 392
        mov ecx, 222
        mov r8d, 15987699
        call box
        push 5
        pop rbx
        mov edi, ebx
        mov esi, ebx
        xor edx, edx
        call icon
        push 34
        pop r14
        push 1
        pop rdx
        mov edi, r14d
        mov esi, ebx
        call icon
        push 63
        pop rdi
        push 2
        pop rdx
        mov esi, ebx
        call icon
        mov edi, ebx
        mov esi, r14d
        mov edx, 382
        mov ecx, 130
        mov r8d, 16777215
        call panel
        mov r12d, dword[count]
        cmp r12d, 9
        push 8
        pop rax
        cmovl r12d, eax
        sub r12d, dword[offset]
        add r12d, -8
        push 35
        pop rbx
        mov r13d, 1024
        lea r15, [lines]
        push 7
        pop r14
        mov dword[rbp - 44], r12d
kt_LBB1_1:
        cmp ebx, 163
        je kt_LBB1_3
        cmp r12d, dword[count]
        jge kt_LBB1_3
        mov eax, dword[first]
        add eax, r12d
        cdq
        idiv r13d
        movsxd rax, edx
        imul rcx, rax, 46
        add rcx, r15
        mov edi, r14d
        mov esi, ebx
        mov edx, 1118481
        call draw_text
        add ebx, 16
        inc r12d
        jmp kt_LBB1_1
kt_LBB1_3:
        push 34
        pop rsi
        push 17
        pop rdx
        mov edi, 370
        mov ecx, 130
        mov r8d, 15066597
        call panel
        lea rcx, [kt_L_str_2]
        push 35
        pop rsi
        mov edi, 375
        mov edx, 1118481
        call draw_text
        lea rcx, [kt_L_str_3]
        mov edi, 375
        mov esi, 147
        mov edx, 1118481
        call draw_text
        mov eax, dword[count]
        cmp eax, 9
        push 8
        pop rcx
        cmovge ecx, eax
        add ecx, -8
        je kt_LBB1_4
        imul eax, dword[rbp - 44], 72
        cdq
        idiv ecx
        mov esi, eax
        add esi, 52
        jmp kt_LBB1_7
kt_LBB1_4:
        push 52
        pop rsi
kt_LBB1_7:
        push 15
        pop rdx
        push 22
        pop rbx
        mov edi, 371
        mov ecx, ebx
        mov r8d, 13421772
        call panel
        push 5
        pop rdi
        mov esi, 169
        mov edx, 337
        mov ecx, ebx
        mov r8d, 16777215
        call panel
        mov eax, dword[cursor]
        cmp eax, 41
        push 40
        pop rbx
        cmovge ebx, eax
        add ebx, -40
        movsxd rcx, dword[len]
        xor eax, eax
        lea rdx, [input]
kt_LBB1_8:
        cmp rax, 41
        je kt_LBB1_11
        lea rsi, [rbx + rax]
        cmp rsi, rcx
        jge kt_LBB1_11
        mov sil, byte[rdx + rsi]
        mov byte[rbp + rax - 112], sil
        inc rax
        jmp kt_LBB1_8
kt_LBB1_11:
        mov byte[rbp + rax - 112], 0
        push 8
        pop rdi
        lea rcx, [rbp - 112]
        mov esi, 172
        mov edx, 1118481
        call draw_text
        mov eax, dword[cursor]
        sub eax, ebx
        lea edi, [8*rax + 8]
        push 1
        pop rbx
        push 16
        pop rcx
        mov esi, 172
        mov edx, ebx
        mov r8d, 1118481
        call box
        push 41
        pop rdx
        push 22
        pop rcx
        mov edi, 346
        mov esi, 169
        mov r8d, 8947848
        call panel
        lea rcx, [kt_L_str_4]
        mov edi, 350
        mov esi, 172
        mov edx, 16777215
        call draw_text
        push 5
        pop r14
        mov edi, r14d
        mov esi, 196
        mov edx, 382
        mov ecx, ebx
        mov r8d, 7829367
        call box
        mov rcx, qword[message]
        mov edi, r14d
        mov esi, 201
        mov edx, 1118481
        call draw_text
        cmp byte[settings], 1
        jne kt_LBB1_28
        push 12
        pop rdi
        push 2
        pop rsi
        mov edx, 368
        mov ecx, 218
        mov r8d, 15987699
        call panel
        lea rcx, [kt_L_str_5]
        push 22
        pop rdi
        push 10
        pop r14
        mov esi, r14d
        mov edx, 1118481
        call draw_text
        lea rcx, [kt_L_str_6]
        mov edi, 212
        mov esi, r14d
        mov edx, 1118481
        call draw_text
        push -30
        pop r15
        lea rbx, [edit]
        xor r12d, r12d
kt_LBB1_13:
        cmp r15, 60
        je kt_LBB1_14
        test r15, r15
        lea rcx, [kt_L_str_9]
        lea rax, [kt_L_str_8]
        cmove rcx, rax
        cmp r15, -30
        lea rax, [kt_L_str_7]
        cmove rcx, rax
        lea r13, [r15 + 65]
        push 22
        pop r14
        mov edi, r14d
        mov esi, r13d
        mov edx, 1118481
        call draw_text
        mov eax, dword[focus]
        cmp r12, rax
        mov r8d, 16777215
        mov eax, 14478074
        cmove r8d, eax
        lea esi, [r15 + 62]
        push 106
        pop rdi
        push 70
        pop rdx
        mov ecx, r14d
        call panel
        mov esi, dword[rbx]
        lea r14, [rbp - 56]
        mov rdi, r14
        call number
        push 110
        pop rdi
        mov esi, r13d
        mov edx, 1118481
        mov rcx, r14
        call draw_text
        lea esi, [r15 + 66]
        mov edi, 212
        push 13
        pop rcx
        mov edx, ecx
        mov r8d, 16777215
        call panel
        mov eax, dword[ending]
        cmp r12, rax
        jne kt_LBB1_24
        lea esi, [r15 + 69]
        mov edi, 215
        push 7
        pop rcx
        mov edx, ecx
        mov r8d, 8947848
        call box
kt_LBB1_24:
        test r15, r15
        lea rcx, [kt_L_str_12]
        lea rax, [kt_L_str_11]
        cmove rcx, rax
        cmp r15, -30
        lea rax, [kt_L_str_10]
        cmove rcx, rax
        mov edi, 232
        mov esi, r13d
        mov edx, 1118481
        call draw_text
        inc r12
        add r15, 30
        add rbx, 4
        jmp kt_LBB1_13
kt_LBB1_14:
        push 31
        pop rsi
        push 3
        pop rdx
        mov edi, 178
        call icon
        push 22
        pop rdi
        push 1
        pop rcx
        mov esi, 181
        mov edx, 348
        mov r8d, 7829367
        call box
        push 58
        pop rdx
        push 24
        pop rbx
        mov edi, 244
        mov esi, 189
        mov ecx, ebx
        mov r8d, 8947848
        call panel
        push 62
        pop rdx
        mov edi, 308
        mov esi, 189
        mov ecx, ebx
        mov r8d, 8947848
        call panel
        lea rcx, [kt_L_str_13]
        mov edi, 265
        mov esi, 193
        mov edx, 16777215
        call draw_text
        lea rcx, [kt_L_str_14]
        mov edi, 315
        mov esi, 193
        mov edx, 16777215
        call draw_text
        cmp dword[popup], 0
        je kt_LBB1_25
        imul ecx, dword[nports], 17
        add ecx, 4
        push 106
        pop rdi
        push 55
        pop rsi
        mov edx, 194
        mov r8d, 16777215
        call panel
        lea rbx, [ports+8]
        push 57
        pop r14
        xor r12d, r12d
        lea r13, [rbp - 56]
        push 110
        pop r15
kt_LBB1_16:
        mov eax, dword[nports]
        cmp r12, rax
        jae kt_LBB1_28
        mov esi, dword[rbx - 8]
        cmp dword[edit], esi
        jne kt_LBB1_19
        push 107
        pop rdi
        mov esi, r14d
        mov edx, 192
        push 17
        pop rcx
        mov r8d, 14803425
        call box
        mov esi, dword[rbx - 8]
kt_LBB1_19:
        mov rdi, r13
        call number
        mov word[rax], 58
        mov edi, r15d
        mov esi, r14d
        mov edx, 1118481
        mov rcx, r13
        call draw_text
        mov edi, 134
        mov esi, r14d
        mov edx, 1118481
        mov rcx, rbx
        call draw_text
        cmp dword[rbx - 4], 0
        je kt_LBB1_21
        mov edi, 282
        mov esi, r14d
        mov edx, 1118481
        lea rcx, [kt_L_str_15]
        call draw_text
kt_LBB1_21:
        inc r12
        add rbx, 88
        add r14d, 17
        jmp kt_LBB1_16
kt_LBB1_25:
        cmp dword[handle], 0
        je kt_LBB1_28
        mov eax, dword[edit]
        cmp eax, dword[port]
        je kt_LBB1_28
        lea rcx, [kt_L_str_16]
        push 22
        pop rdi
        mov esi, 145
        mov edx, 1118481
        call draw_text
kt_LBB1_28:
        call present_canvas
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
scroll:
        push rbp
        mov rbp, rsp
        add edi, dword[offset]
        xor eax, eax
        test edi, edi
        cmovg eax, edi
        mov ecx, dword[count]
        cmp ecx, 9
        push 8
        pop rdx
        cmovge edx, ecx
        add edx, -8
        cmp eax, edx
        cmovb edx, eax
        mov dword[offset], edx
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        movsxd rsi, esi
        movsxd rdi, edi
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        mov edx, edx
        imul rsi, rsi, 1568
        lea rsi, [rsi + 4*rdi]
        add rsi, qword[canvas]
kt_LBB3_1:
        cmp rax, rcx
        je kt_LBB3_6
        xor edi, edi
kt_LBB3_3:
        cmp rdx, rdi
        je kt_LBB3_4
        mov dword[rsi + 4*rdi], r8d
        inc rdi
        jmp kt_LBB3_3
kt_LBB3_4:
        inc rax
        add rsi, 1568
        jmp kt_LBB3_1
kt_LBB3_6:
        pop rbp
        ret
icon:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        push 24
        pop rcx
        mov edx, ecx
        mov r8d, 16777215
        call panel
        call glyphs
        imul ecx, ebx, 324
        lea rax, [rax + 4*rcx]
        mov rcx, qword[canvas]
        mov edx, r14d
        mov esi, r15d
        imul rdx, rdx, 1568
        lea rdx, [rdx + 4*rsi]
        add rcx, rdx
        add rcx, 4716
        xor edx, edx
kt_LBB4_1:
        cmp rdx, 18
        je kt_LBB4_6
        xor esi, esi
kt_LBB4_3:
        cmp rsi, 72
        je kt_LBB4_4
        mov edi, dword[rax + rsi]
        mov dword[rcx + rsi], edi
        add rsi, 4
        jmp kt_LBB4_3
kt_LBB4_4:
        inc rdx
        add rcx, 1568
        add rax, rsi
        jmp kt_LBB4_1
kt_LBB4_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
panel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        mov r8d, 7829367
        call box
        inc r13d
        inc r12d
        add r15d, -2
        add r14d, -2
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp box
number:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        push 10
        pop r14
        cmp esi, 10
        jb kt_LBB6_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call number
        mov rdi, rax
kt_LBB6_2:
        mov eax, ebx
        xor edx, edx
        div r14d
        or dl, 48
        lea rax, [rdi + 1]
        mov byte[rdi], dl
        mov byte[rdi + 1], 0
        pop rbx
        pop r14
        pop rbp
        ret
apply_settings:
        mov edi, dword[handle]
        mov eax, dword[edit]
        test edi, edi
        je kt_LBB7_2
        cmp dword[port], eax
        je kt_LBB7_2
        ret
kt_LBB7_2:
        lea edx, [rax - 9]
        cmp edx, -8
        setb r8b
        mov ecx, dword[edit+4]
        test ecx, ecx
        sete r9b
        mov esi, dword[edit+8]
        lea r10d, [rsi - 9]
        cmp r10d, -4
        setb r10b
        or r10b, r8b
        or r10b, r9b
        cmp r10b, 1
        jne kt_LBB7_3
        xor edi, edi
        cmp edx, -8
        mov byte[settings], 0
        adc edi, -1
        or edi, -3
        jmp problem
kt_LBB7_3:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        and word[rbp - 3], 0
        mov dword[rbp - 12], 12
        mov dword[rbp - 8], ecx
        mov byte[rbp - 4], sil
        mov byte[rbp - 1], 0
        test edi, edi
        je kt_LBB7_4
        lea rsi, [rbp - 12]
        call serial_port_setup
        mov byte[settings], 0
        test eax, eax
        je kt_LBB7_7
        mov edi, eax
        call problem
        jmp kt_LBB7_9
kt_LBB7_4:
        mov byte[settings], 0
        mov rcx, qword[rbp - 12]
        mov qword[config], rcx
        mov ecx, dword[rbp - 4]
        mov dword[config+8], ecx
        mov dword[port], eax
        mov eax, dword[ending]
        mov dword[suffix], eax
kt_LBB7_5:
        lea rax, [kt_L_str_1]
        mov qword[message], rax
        jmp kt_LBB7_9
kt_LBB7_7:
        cmp dword[handle], 0
        mov eax, dword[edit]
        mov rcx, qword[rbp - 12]
        mov qword[config], rcx
        mov ecx, dword[rbp - 4]
        mov dword[config+8], ecx
        mov dword[port], eax
        mov eax, dword[ending]
        mov dword[suffix], eax
        je kt_LBB7_5
        call connected
kt_LBB7_9:
        add rsp, 16
        pop rbp
        ret
send_text:
        push rbp
        mov rbp, rsp
        mov eax, dword[len]
        test rax, rax
        je kt_LBB8_11
        cmp dword[handle], 0
        je kt_LBB8_11
        cmp dword[pending], 0
        jne kt_LBB8_11
        test byte[closing], 1
        jne kt_LBB8_11
        xor edx, edx
        test eax, eax
        mov esi, 0
        cmovg esi, eax
        lea rdi, [input]
        lea rcx, [tx]
kt_LBB8_5:
        cmp rsi, rdx
        je kt_LBB8_6
        mov r8b, byte[rdx + rdi]
        mov byte[rdx + rcx], r8b
        inc rdx
        jmp kt_LBB8_5
kt_LBB8_6:
        mov dword[pending], eax
        mov edx, dword[suffix]
        test edx, edx
        je kt_LBB8_10
        cmp edx, 2
        jne kt_LBB8_9
        mov byte[rax + rcx], 13
        inc eax
kt_LBB8_9:
        lea edx, [rax + 1]
        mov dword[pending], edx
        mov eax, eax
        mov byte[rax + rcx], 10
kt_LBB8_10:
        and dword[sent], 0
        and dword[cursor], 0
        and dword[len], 0
kt_LBB8_11:
        pop rbp
        ret
problem:
        push rbp
        mov rbp, rsp
        cmp edi, -12
        je kt_LBB9_1
        cmp edi, -3
        jne kt_LBB9_3
        lea rax, [kt_L_str_18]
        jmp kt_LBB9_5
kt_LBB9_1:
        lea rax, [kt_L_str_17]
        jmp kt_LBB9_5
kt_LBB9_3:
        cmp edi, -1
        lea rcx, [kt_L_str_19]
        lea rax, [kt_L_str_20]
        cmove rax, rcx
kt_LBB9_5:
        mov qword[message], rax
        pop rbp
        ret
connected:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov dword[status], 1953656656
        lea rbx, [status]
        mov esi, dword[handle]
        lea rdi, [status+4]
        call number
        mov r14b, 32
        mov byte[rax], r14b
        lea rdi, [rax + 1]
        mov esi, dword[config+4]
        call number
        mov byte[rax], r14b
        mov cl, byte[config+8]
        add cl, 48
        mov byte[rax + 1], cl
        mov word[rax + 2], 12654
        mov byte[rax + 4], 0
        mov qword[message], rbx
        pop rbx
        pop r14
        pop rbp
        ret
log_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edx
        mov r13, rsi
        mov r15d, edi
        call wall_time
        mov r12d, eax
        call next_row
        mov rdx, rax
        mov rsi, rax
        add rsi, 2
        push 16
        pop rcx
        mov dil, 10
        push 32
        pop r8
        push 58
        pop r9
kt_LBB11_1:
        test ecx, ecx
        js kt_LBB11_2
        mov eax, r12d
        shr eax, cl
        movzx eax, al
        div dil
        movzx ebx, ah
        add al, 48
        mov byte[rsi - 2], al
        or bl, 48
        test ecx, ecx
        mov eax, r9d
        cmove eax, r8d
        mov byte[rsi - 1], bl
        mov byte[rsi], al
        add ecx, -8
        add rsi, 3
        jmp kt_LBB11_1
kt_LBB11_2:
        mov byte[rdx + 9], r15b
        mov byte[rdx + 10], 32
        mov r14d, r14d
        push 11
        pop r12
        xor r15d, r15d
        push 46
        pop rbx
kt_LBB11_3:
        cmp r14d, r15d
        je kt_LBB11_7
        cmp r12d, 45
        jne kt_LBB11_6
        mov byte[rdx + 45], 0
        xor r12d, r12d
        call next_row
        mov rdx, rax
kt_LBB11_6:
        movzx eax, byte[r13 + r15]
        cmp al, 32
        cmovl eax, ebx
        movsxd rcx, r12d
        inc r12d
        mov byte[rdx + rcx], al
        inc r15
        jmp kt_LBB11_3
kt_LBB11_7:
        movsxd rax, r12d
        mov byte[rdx + rax], 0
        and dword[offset], 0
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
next_row:
        push rbp
        mov rbp, rsp
        mov ecx, dword[count]
        cmp ecx, 1024
        jne kt_LBB12_2
        mov eax, dword[first]
        inc eax
        mov ecx, 1024
        cdq
        idiv ecx
        mov dword[first], edx
        jmp kt_LBB12_3
kt_LBB12_2:
        inc ecx
        mov dword[count], ecx
        mov edx, dword[first]
kt_LBB12_3:
        lea eax, [rdx + rcx]
        dec eax
        mov ecx, 1024
        cdq
        idiv ecx
        movsxd rax, edx
        imul rcx, rax, 46
        lea rax, [lines]
        add rax, rcx
        pop rbp
        ret
kt_L_str:
        db 85,110,115,117,112,112,111,114,116,101,100,32,115,101,114,105,97,108,32,100,114,105,118,101,114,32,118,101,114,115,105,111,110,0
kt_L_str_1:
        db 78,111,116,32,99,111,110,110,101,99,116,101,100,0
kt_L_str_2:
        db 94,0
kt_L_str_3:
        db 118,0
kt_L_str_4:
        db 83,101,110,100,0
kt_L_str_5:
        db 80,111,114,116,32,115,101,116,116,105,110,103,115,0
kt_L_str_6:
        db 84,114,97,110,115,109,105,116,116,101,100,32,116,101,120,116,0
kt_L_str_7:
        db 80,111,114,116,58,0
kt_L_str_8:
        db 66,97,117,100,114,97,116,101,58,0
kt_L_str_9:
        db 68,97,116,97,32,98,105,116,115,58,0
kt_L_str_10:
        db 65,112,112,101,110,100,32,110,111,116,104,105,110,103,0
kt_L_str_11:
        db 65,112,112,101,110,100,32,76,70,0
kt_L_str_12:
        db 65,112,112,101,110,100,32,67,82,76,70,0
kt_L_str_13:
        db 79,107,0
kt_L_str_14:
        db 67,97,110,99,101,108,0
kt_L_str_15:
        db 42,0
kt_L_str_16:
        db 68,105,115,99,111,110,110,101,99,116,32,98,101,102,111,114,101,32,115,119,105,116,99,104,105,110,103,32,112,111,114,116,115,0
kt_L_str_17:
        db 84,104,101,32,112,111,114,116,32,105,115,32,97,108,114,101,97,100,121,32,105,110,32,117,115,101,0
kt_L_str_18:
        db 73,110,118,97,108,105,100,32,115,101,114,105,97,108,32,112,111,114,116,0
kt_L_str_19:
        db 73,110,118,97,108,105,100,32,112,111,114,116,32,99,111,110,102,105,103,117,114,97,116,105,111,110,0
kt_L_str_20:
        db 83,101,114,105,97,108,32,112,111,114,116,32,117,110,97,118,97,105,108,97,98,108,101,0
align 16
kt_initial:
        align 8
        message = kt_rw + ($ - kt_initial)
        dq kt_L_str_1
        align 4
        port = kt_rw + ($ - kt_initial)
        dd 2
        align 4
        config = kt_rw + ($ - kt_initial)
        dd 12
        dd 9600
        db 8
        db 0
        db 0
        db 0
        align 4
        suffix = kt_rw + ($ - kt_initial)
        dd 1
kt_initial_end:
align 8
kt_constructors:
kt_constructors_end:
virtual at kt_data
        align 8
canvas:
        rb 8
        align 4
pending:
        rb 4
        align 4
closing:
        rb 1
        align 4
handle:
        rb 4
        align 4
offset:
        rb 4
        align 4
count:
        rb 4
        align 16
lines:
        rb 47104
        align 4
first:
        rb 4
        align 4
cursor:
        rb 4
        align 4
len:
        rb 4
        align 16
input:
        rb 256
        align 4
settings:
        rb 1
        align 4
focus:
        rb 4
        align 4
edit:
        rb 12
        align 4
ending:
        rb 4
        align 4
popup:
        rb 4
        align 4
nports:
        rb 4
        align 16
ports:
        rb 704
        align 4
replace:
        rb 1
        align 16
status:
        rb 64
        align 16
tx:
        rb 258
        align 4
sent:
        rb 4
align 16
kt_rw:
        rb kt_initial_end - kt_initial
end virtual
