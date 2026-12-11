; Generated native x86-64 assembly.
haconfig_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        lea rcx, [settings]
        push 13
        pop rdi
        push 93
        pop rsi
        xor edx, edx
        xor r8d, r8d
        call native_call
        push 1
        pop rbx
        test rax, rax
        js haconfig_LBB0_97
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 24249020
        mov ecx, 7340168
        xor r8d, r8d
        call native_call
        test rax, rax
        js haconfig_LBB0_97
        lea rdx, [haconfig_L_str]
        push 13
        pop rbx
        push 35
        pop rsi
        push 17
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
        xor edi, edi
        call select_field
        push 14
        pop r15
        push 16
        pop rbx
        push 13
        pop r14
haconfig_LBB0_3:
        call poll_file_dialog
        test eax, eax
        je haconfig_LBB0_9
        mov edi, dword[picked_row]
        mov rax, rdi
        shl rax, 8
        lea rcx, [settings]
        lea rdx, [rax + rcx]
        add rdx, 16
        xor ecx, ecx
        lea r8, [dialog_path]
haconfig_LBB0_5:
        cmp rcx, 127
        je haconfig_LBB0_8
        mov sil, byte[rcx + r8]
        test sil, sil
        je haconfig_LBB0_8
        mov byte[rdx + rcx], sil
        inc rcx
        jmp haconfig_LBB0_5
haconfig_LBB0_8:
        lea rdx, [settings]
        add rax, rdx
        mov byte[rcx + rax + 16], 0
        add edi, edi
        call select_field
haconfig_LBB0_9:
        xor edi, edi
        xor esi, esi
        mov edx, 700
        mov ecx, 370
        mov r8d, 15790320
        call box
        mov edi, r15d
        mov esi, ebx
        mov edx, 1184274
        lea rcx, [haconfig_L_str_1]
        call draw_text
        mov eax, dword[settings+4]
        lea rdx, [modes.rel]
        movsxd rcx, dword[rdx + 4*rax]
        add rcx, rdx
        push 73
        pop rdi
        mov esi, r14d
        mov edx, 168
        call button
        mov edi, 264
        mov esi, ebx
        mov edx, 1184274
        lea rcx, [haconfig_L_str_2]
        call draw_text
        cmp byte[capture_key], 0
        lea rcx, [haconfig_L_str_3]
        je haconfig_LBB0_10
haconfig_LBB0_24:
        mov edi, 307
        mov esi, r14d
        mov edx, 150
        call button
        mov edi, 475
        mov esi, ebx
        mov edx, 1184274
        lea rcx, [haconfig_L_str_4]
        call draw_text
        mov edi, 535
        mov esi, r14d
        push 24
        pop r12
        mov edx, r12d
        lea rcx, [haconfig_L_str_5]
        call button
        mov esi, dword[settings+12]
        lea r13, [rbp - 49]
        mov rdi, r13
        call number
        mov edi, 568
        mov esi, ebx
        mov edx, 1184274
        mov rcx, r13
        call draw_text
        mov edi, 600
        mov esi, r14d
        mov edx, r12d
        lea rcx, [haconfig_L_str_6]
        call button
        mov edi, r15d
        push 52
        pop rbx
        mov esi, ebx
        mov edx, 1184274
        lea rcx, [haconfig_L_str_7]
        call draw_text
        push 112
        pop rdi
        mov esi, ebx
        mov edx, 1184274
        lea rcx, [haconfig_L_str_8]
        call draw_text
        mov r12, -216
        push 1
        pop rax
        mov r14d, eax
        lea rbx, [corners.rel]
haconfig_LBB0_25:
        test r12, r12
        je haconfig_LBB0_26
        movsxd rcx, dword[rbx]
        lea rax, [corners.rel]
        add rcx, rax
        lea esi, [r12 + 300]
        mov edi, r15d
        mov edx, 1184274
        call draw_text
        lea esi, [r12 + 324]
        mov edi, r15d
        mov edx, 1184274
        lea rcx, [haconfig_L_str_9]
        call draw_text
        lea esi, [r14 - 1]
        lea r13d, [r12 + 298]
        mov edi, r13d
        call field_text
        lea edi, [r12 + 322]
        mov esi, r14d
        call field_text
        mov edi, 651
        mov esi, r13d
        push 36
        pop rdx
        lea rcx, [haconfig_L_str_10]
        call button
        add rbx, 4
        add r12, 54
        add r14d, 2
        jmp haconfig_LBB0_25
haconfig_LBB0_26:
        mov edi, r15d
        mov esi, 310
        push 83
        pop rdx
        lea rcx, [haconfig_L_str_11]
        call button
        push 112
        pop rdi
        mov esi, 314
        mov edx, 1184274
        lea rcx, [haconfig_L_str_12]
        call draw_text
        mov eax, dword[status]
        mov edi, r15d
        mov esi, 343
        cmp eax, -2
        je haconfig_LBB0_31
        cmp eax, -1
        je haconfig_LBB0_30
        cmp eax, 1
        jne haconfig_LBB0_32
        mov edx, 3303044
        lea rcx, [haconfig_L_str_13]
        jmp haconfig_LBB0_33
haconfig_LBB0_10:
        mov esi, dword[settings+8]
        cmp esi, 29
        je haconfig_LBB0_19
        cmp esi, 312
        je haconfig_LBB0_22
        cmp esi, 54
        je haconfig_LBB0_18
        cmp esi, 56
        je haconfig_LBB0_21
        lea rcx, [haconfig_L_str_21]
        cmp esi, 57
        je haconfig_LBB0_24
        cmp esi, 285
        je haconfig_LBB0_20
        cmp esi, 42
        jne haconfig_LBB0_23
        lea rcx, [haconfig_L_str_22]
        jmp haconfig_LBB0_24
haconfig_LBB0_30:
        mov edx, 10826818
        lea rcx, [haconfig_L_str_14]
        jmp haconfig_LBB0_33
haconfig_LBB0_31:
        mov edx, 10826818
        lea rcx, [haconfig_L_str_15]
        jmp haconfig_LBB0_33
haconfig_LBB0_32:
        mov edx, 1184274
        lea rcx, [haconfig_L_str_16]
haconfig_LBB0_33:
        call draw_text
        mov edi, 700
        mov esi, 370
        call present
        xor eax, eax
        cmp qword[dialog_pid], 1
        setae al
        lea rdx, [rax + 4*rax]
        dec rdx
        xor ebx, ebx
        push 15
        pop rdi
        push 19
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov rax, -9223372036854775792
        test r14, rax
        jne haconfig_LBB0_97
        test r14b, 1
        je haconfig_LBB0_77
        call key_event
        mov r12d, eax
        test r12w, r12w
        js haconfig_LBB0_77
        and dword[status], 0
        mov r13d, r12d
        shr r13d, 8
        cmp byte[capture_key], 1
        jne haconfig_LBB0_39
        mov byte[capture_key], 0
        cmp r13d, 1
        sete al
        test r12w, 32512
        sete cl
        or cl, al
        jne haconfig_LBB0_77
        mov dword[settings+8], r13d
        jmp haconfig_LBB0_77
haconfig_LBB0_39:
        mov edx, dword[focus_field]
        mov ecx, edx
        shr ecx, 1
        mov qword[rbp - 72], rcx
        shl rcx, 8
        lea rax, [settings]
        mov qword[rbp - 88], rcx
        add rax, rcx
        mov dword[rbp - 44], edx
        mov ecx, edx
        shl ecx, 7
        movzx ecx, cl
        mov qword[rbp - 80], rcx
        lea rdi, [rcx + rax]
        add rdi, 16
        mov qword[rbp - 64], rdi
        call length
        cmp r13d, 14
        je haconfig_LBB0_70
        cmp r13d, 15
        je haconfig_LBB0_76
        cmp r13d, 28
        je haconfig_LBB0_60
        cmp r13d, 59
        je haconfig_LBB0_59
        cmp r13d, 60
        je haconfig_LBB0_60
        cmp r13d, 61
        je haconfig_LBB0_61
        cmp r13d, 62
        je haconfig_LBB0_62
        cmp r13d, 65
        je haconfig_LBB0_63
        cmp r13d, 327
        je haconfig_LBB0_64
        cmp r13d, 331
        je haconfig_LBB0_66
        cmp r13d, 333
        je haconfig_LBB0_68
        cmp r13d, 335
        je haconfig_LBB0_65
        cmp r13d, 339
        je haconfig_LBB0_58
        cmp r13d, 1
        je haconfig_LBB0_97
        movzx ecx, r12b
        add ecx, -32
        cmp ecx, 94
        ja haconfig_LBB0_77
        cmp eax, 126
        ja haconfig_LBB0_77
        inc eax
        mov ecx, dword[caret]
        mov rdi, qword[rbp - 64]
haconfig_LBB0_56:
        cmp rax, rcx
        jbe haconfig_LBB0_57
        lea rdx, [rax - 1]
        mov esi, edx
        mov sil, byte[rdi + rsi]
        mov byte[rdi + rax], sil
        mov rax, rdx
        jmp haconfig_LBB0_56
haconfig_LBB0_21:
        lea rcx, [haconfig_L_str_26]
        jmp haconfig_LBB0_24
haconfig_LBB0_20:
        lea rcx, [haconfig_L_str_25]
        jmp haconfig_LBB0_24
haconfig_LBB0_19:
        lea rcx, [haconfig_L_str_24]
        jmp haconfig_LBB0_24
haconfig_LBB0_23:
        lea r12, [rbp - 49]
        mov rdi, r12
        call number
        mov rcx, r12
        jmp haconfig_LBB0_24
haconfig_LBB0_18:
        lea rcx, [haconfig_L_str_23]
        jmp haconfig_LBB0_24
haconfig_LBB0_22:
        lea rcx, [haconfig_L_str_27]
        jmp haconfig_LBB0_24
haconfig_LBB0_60:
        call apply
        jmp haconfig_LBB0_77
haconfig_LBB0_76:
        mov edi, dword[rbp - 44]
        inc edi
        and edi, 7
        call select_field
        jmp haconfig_LBB0_77
haconfig_LBB0_63:
        mov rax, qword[rbp - 64]
        mov byte[rax], 0
haconfig_LBB0_64:
        and dword[caret], 0
        jmp haconfig_LBB0_77
haconfig_LBB0_66:
        mov eax, dword[caret]
        test eax, eax
        je haconfig_LBB0_77
        dec eax
        mov dword[caret], eax
        jmp haconfig_LBB0_77
haconfig_LBB0_65:
        mov dword[caret], eax
        jmp haconfig_LBB0_77
haconfig_LBB0_68:
        mov ecx, dword[caret]
        cmp ecx, eax
        jae haconfig_LBB0_77
        inc ecx
        mov dword[caret], ecx
        jmp haconfig_LBB0_77
haconfig_LBB0_70:
        mov ecx, dword[caret]
        test ecx, ecx
        je haconfig_LBB0_77
        dec ecx
        mov dword[caret], ecx
        jmp haconfig_LBB0_72
haconfig_LBB0_58:
        mov ecx, dword[caret]
haconfig_LBB0_72:
        mov ecx, ecx
        mov eax, eax
        mov rsi, qword[rbp - 88]
        add rsi, qword[rbp - 80]
        lea rdx, [settings]
        add rdx, rsi
        add rdx, 17
haconfig_LBB0_73:
        cmp rcx, rax
        jae haconfig_LBB0_77
        mov sil, byte[rdx + rcx]
        mov byte[rdx + rcx - 1], sil
        inc rcx
        jmp haconfig_LBB0_73
haconfig_LBB0_61:
        mov rdi, qword[rbp - 72]
        call choose
        jmp haconfig_LBB0_77
haconfig_LBB0_62:
        mov byte[capture_key], 1
        jmp haconfig_LBB0_77
haconfig_LBB0_59:
        mov eax, dword[settings+4]
        inc eax
        and eax, 3
        mov dword[settings+4], eax
        jmp haconfig_LBB0_77
haconfig_LBB0_57:
        lea eax, [rcx + 1]
        mov dword[caret], eax
        mov byte[rdi + rcx], r12b
haconfig_LBB0_77:
        test r14b, 2
        push 16
        pop rbx
        push 13
        pop r14
        je haconfig_LBB0_3
        call click_event
        movzx ecx, ax
        cmp ecx, 700
        setae dl
        cmp eax, 24248320
        setae sil
        or sil, dl
        jne haconfig_LBB0_80
        and dword[status], 0
haconfig_LBB0_80:
        lea edx, [rax - 851968]
        cmp edx, 1507327
        ja haconfig_LBB0_89
        lea eax, [rcx - 73]
        cmp eax, 167
        ja haconfig_LBB0_83
        mov eax, dword[settings+4]
        inc eax
        and eax, 3
        mov dword[settings+4], eax
        jmp haconfig_LBB0_3
haconfig_LBB0_89:
        lea edx, [rax - 20316160]
        cmp edx, 1507328
        setb dl
        lea esi, [rcx - 14]
        cmp esi, 83
        setb sil
        and sil, dl
        cmp sil, 1
        jne haconfig_LBB0_91
        call apply
        jmp haconfig_LBB0_3
haconfig_LBB0_83:
        lea eax, [rcx - 307]
        cmp eax, 149
        ja haconfig_LBB0_85
        mov byte[capture_key], 1
        jmp haconfig_LBB0_3
haconfig_LBB0_91:
        lea edx, [rax - 5373952]
        cmp edx, 14155775
        ja haconfig_LBB0_3
        shr eax, 16
        add eax, -82
        xor edx, edx
        push 54
        pop rsi
        div esi
        lea esi, [rcx - 651]
        cmp esi, 36
        setb sil
        cmp edx, 22
        setb dil
        and dil, sil
        cmp dil, 1
        jne haconfig_LBB0_94
        mov edi, eax
        call choose
        jmp haconfig_LBB0_3
haconfig_LBB0_85:
        lea eax, [rcx - 535]
        cmp eax, 24
        setb dl
        mov eax, dword[settings+12]
        cmp eax, 2
        setae sil
        and sil, dl
        cmp sil, 1
        jne haconfig_LBB0_87
        dec eax
        mov dword[settings+12], eax
        jmp haconfig_LBB0_3
haconfig_LBB0_94:
        add ecx, -112
        cmp ecx, 533
        ja haconfig_LBB0_3
        cmp edx, 22
        setb cl
        lea esi, [rdx - 24]
        cmp esi, 22
        setb sil
        or sil, cl
        cmp sil, 1
        jne haconfig_LBB0_3
        xor ecx, ecx
        cmp edx, 24
        setae cl
        lea edi, [rcx + 2*rax]
        call select_field
        jmp haconfig_LBB0_3
haconfig_LBB0_87:
        add ecx, -600
        cmp ecx, 24
        setb cl
        cmp eax, 255
        setb dl
        and dl, cl
        cmp dl, 1
        jne haconfig_LBB0_3
        inc eax
        mov dword[settings+12], eax
        jmp haconfig_LBB0_3
haconfig_LBB0_97:
        mov eax, ebx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
select_field:
        push rbp
        mov rbp, rsp
        mov dword[focus_field], edi
        mov eax, edi
        shr eax, 1
        shl rax, 8
        lea rcx, [settings]
        add rcx, rax
        shl edi, 7
        movzx eax, dil
        lea rdi, [rax + rcx]
        add rdi, 16
        call length
        mov dword[caret], eax
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
haconfig_LBB2_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne haconfig_LBB2_1
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        mov edi, esi
        imul rdi, rdi, 700
        lea r9, [pixels]
haconfig_LBB3_1:
        mov r10, rax
        cmp esi, ecx
        jae haconfig_LBB3_5
        jmp haconfig_LBB3_2
haconfig_LBB3_4:
        lea r11d, [rdi + r10]
        mov dword[r9 + 4*r11], r8d
        inc r10
haconfig_LBB3_2:
        cmp r10, rdx
        jb haconfig_LBB3_4
        inc esi
        add rdi, 700
        jmp haconfig_LBB3_1
haconfig_LBB3_5:
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rcx
        mov r14d, esi
        mov r15d, edi
        push 23
        pop rcx
        mov r8d, 14869736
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
number:
        push rbp
        mov rbp, rsp
        sub rsp, 4
        xor ecx, ecx
        push 10
        pop r8
haconfig_LBB5_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 4], dl
        cmp esi, 9
        mov esi, eax
        ja haconfig_LBB5_1
        mov ecx, ecx
        mov rax, rcx
haconfig_LBB5_3:
        sub rax, 1
        jb haconfig_LBB5_5
        mov cl, byte[rbp + rcx - 5]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp haconfig_LBB5_3
haconfig_LBB5_5:
        mov byte[rdi], 0
        add rsp, 4
        pop rbp
        ret
field_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 72
        mov ebx, edi
        mov eax, esi
        shr eax, 1
        shl rax, 8
        lea rcx, [settings]
        add rcx, rax
        mov eax, esi
        shl eax, 7
        movzx edx, al
        cmp esi, dword[focus_field]
        sete al
        mov r14b, byte[capture_key]
        xor r14b, 1
        and r14b, al
        mov esi, dword[caret]
        xor eax, eax
        cmp esi, 65
        lea r15d, [rsi - 64]
        cmovb r15d, eax
        add rcx, rdx
        add rcx, 16
        test r14b, r14b
        cmove r15d, eax
haconfig_LBB6_1:
        cmp rax, 65
        je haconfig_LBB6_4
        lea edx, [r15 + rax]
        mov dl, byte[rcx + rdx]
        test dl, dl
        je haconfig_LBB6_4
        mov byte[rbp + rax - 96], dl
        inc rax
        jmp haconfig_LBB6_1
haconfig_LBB6_4:
        mov byte[rbp + rax - 96], 0
        test r14b, r14b
        mov eax, 14348026
        mov r8d, 16777215
        cmovne r8d, eax
        push 112
        pop rdi
        push 22
        pop rcx
        mov esi, ebx
        mov edx, 534
        call box
        lea esi, [rbx + 2]
        push 117
        pop rdi
        lea rcx, [rbp - 96]
        mov edx, 1184274
        call draw_text
        test r14b, r14b
        je haconfig_LBB6_6
        mov eax, dword[caret]
        sub eax, r15d
        lea edi, [8*rax + 117]
        add ebx, 18
        push 7
        pop rdx
        push 1
        pop rcx
        mov esi, ebx
        mov r8d, 3303044
        call box
haconfig_LBB6_6:
        add rsp, 72
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
apply:
        push rbp
        mov rbp, rsp
        lea rcx, [settings]
        push 13
        pop rdi
        push 93
        pop rsi
        push 1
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
choose:
        cmp qword[dialog_pid], 0
        je haconfig_LBB8_1
haconfig_LBB8_3:
        ret
haconfig_LBB8_1:
        push rbp
        mov rbp, rsp
        mov dword[picked_row], edi
        call open_file_dialog
        test rax, rax
        pop rbp
        jns haconfig_LBB8_3
        mov dword[status], -2
        ret
haconfig_L_str:
        db 72,111,116,32,65,110,103,108,101,115,32,67,111,110,102,105,103,0
haconfig_L_str_1:
        db 77,111,100,101,0
        align 4
modes.rel:
        dd haconfig_L_str_17-modes.rel
        dd haconfig_L_str_18-modes.rel
        dd haconfig_L_str_19-modes.rel
        dd haconfig_L_str_20-modes.rel
haconfig_L_str_2:
        db 75,101,121,0
haconfig_L_str_3:
        db 80,114,101,115,115,32,97,32,107,101,121,0
haconfig_L_str_4:
        db 82,97,100,105,117,115,0
haconfig_L_str_5:
        db 45,0
haconfig_L_str_6:
        db 43,0
haconfig_L_str_7:
        db 67,111,114,110,101,114,0
haconfig_L_str_8:
        db 80,114,111,103,114,97,109,32,112,97,116,104,32,97,110,100,32,97,114,103,117,109,101,110,116,115,0
        align 4
corners.rel:
        dd haconfig_L_str_28-corners.rel
        dd haconfig_L_str_29-corners.rel
        dd haconfig_L_str_30-corners.rel
        dd haconfig_L_str_31-corners.rel
haconfig_L_str_9:
        db 65,114,103,117,109,101,110,116,115,0
haconfig_L_str_10:
        db 46,46,46,0
haconfig_L_str_11:
        db 65,112,112,108,121,0
haconfig_L_str_12:
        db 70,49,32,77,111,100,101,32,32,32,70,50,32,65,112,112,108,121,32,32,32,70,51,32,66,114,111,119,115,101,32,32,32,70,52,32,75,101,121,32,32,32,70,55,32,67,108,101,97,114,0
haconfig_L_str_13:
        db 83,101,116,116,105,110,103,115,32,97,112,112,108,105,101,100,46,0
haconfig_L_str_14:
        db 67,111,117,108,100,32,110,111,116,32,97,112,112,108,121,32,115,101,116,116,105,110,103,115,46,32,67,104,101,99,107,32,112,97,116,104,115,32,97,110,100,32,100,105,115,107,32,112,101,114,109,105,115,115,105,111,110,115,46,0
haconfig_L_str_15:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,102,105,108,101,32,112,105,99,107,101,114,46,0
haconfig_L_str_16:
        db 76,101,97,118,101,32,97,32,112,97,116,104,32,101,109,112,116,121,32,111,114,32,101,110,116,101,114,32,45,32,116,111,32,100,105,115,97,98,108,101,32,97,32,99,111,114,110,101,114,46,0
haconfig_L_str_17:
        db 68,105,115,97,98,108,101,100,0
haconfig_L_str_18:
        db 67,108,97,115,115,105,99,32,109,111,100,101,0
haconfig_L_str_19:
        db 72,111,116,32,107,101,121,32,109,111,100,101,0
haconfig_L_str_20:
        db 71,101,115,116,117,114,101,32,109,111,100,101,0
haconfig_L_str_21:
        db 83,112,97,99,101,0
haconfig_L_str_22:
        db 76,101,102,116,32,83,104,105,102,116,0
haconfig_L_str_23:
        db 82,105,103,104,116,32,83,104,105,102,116,0
haconfig_L_str_24:
        db 76,101,102,116,32,67,116,114,108,0
haconfig_L_str_25:
        db 82,105,103,104,116,32,67,116,114,108,0
haconfig_L_str_26:
        db 76,101,102,116,32,65,108,116,0
haconfig_L_str_27:
        db 82,105,103,104,116,32,65,108,116,0
haconfig_L_str_28:
        db 85,112,112,101,114,32,108,101,102,116,0
haconfig_L_str_29:
        db 76,111,119,101,114,32,108,101,102,116,0
haconfig_L_str_30:
        db 85,112,112,101,114,32,114,105,103,104,116,0
haconfig_L_str_31:
        db 76,111,119,101,114,32,114,105,103,104,116,0
virtual at haconfig_bss
        align 4
settings:
        rb 1040
        align 4
picked_row:
        rb 4
        align 4
focus_field:
        rb 4
        align 4
caret:
        rb 4
        align 4
capture_key:
        rb 1
        align 4
status:
        rb 4
end virtual
