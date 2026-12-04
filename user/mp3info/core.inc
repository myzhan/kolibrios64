; Generated native x86-64 assembly.
mp3info_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        call open_path
        push 15
        pop rbx
        push 3
        pop r14
mp3info_LBB0_1:
        call picked_file
        test rax, rax
        je mp3info_LBB0_3
        mov rdi, rax
        call open_path
mp3info_LBB0_3:
        call picker_open
        cmp eax, 1
        mov edx, 0
        sbb rdx, rdx
        or rdx, 5
        mov rdi, rbx
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r15b, 1
        je mp3info_LBB0_8
        call key_event
        shr rax, 8
        cmp eax, 61
        je mp3info_LBB0_7
        cmp eax, 1
        je mp3info_LBB0_6
        jmp mp3info_LBB0_8
mp3info_LBB0_7:
        call open_file_dialog
mp3info_LBB0_8:
        test r15b, 2
        je mp3info_LBB0_1
        call click_event
        lea ecx, [rax - 17301504]
        cmp ecx, 1310719
        ja mp3info_LBB0_1
        and eax, 65534
        add eax, -18
        cmp eax, 87
        ja mp3info_LBB0_1
        call open_file_dialog
        jmp mp3info_LBB0_1
mp3info_LBB0_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
open_path:
        xor edx, edx
        push 127
        pop rcx
        lea rax, [path]
mp3info_LBB1_1:
        cmp edx, 127
        je mp3info_LBB1_4
        mov sil, byte[rdi + rdx]
        test sil, sil
        je mp3info_LBB1_3
        mov byte[rdx + rax], sil
        inc rdx
        jmp mp3info_LBB1_1
mp3info_LBB1_3:
        mov rcx, rdx
mp3info_LBB1_4:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov byte[rcx + rax], 0
        cmp byte[path], 0
        je mp3info_LBB1_5
        lea rdi, [info]
        mov ecx, 232
        xor eax, eax
        rep stosb
        lea rsi, [path]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js mp3info_LBB1_7
        mov rbx, rax
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        test rax, rax
        js mp3info_LBB1_9
        mov r12, rax
        mov qword[info+40], rax
        cmp rax, 128
        mov qword[rbp - 48], rbx
        jae mp3info_LBB1_12
        mov r14, r12
        jmp mp3info_LBB1_19
mp3info_LBB1_5:
        lea r14, [mp3info_L_str]
        jmp mp3info_LBB1_76
mp3info_LBB1_7:
        lea r14, [mp3info_L_str_1]
        jmp mp3info_LBB1_76
mp3info_LBB1_12:
        mov r14, r12
        add r14, -128
        lea rdx, [rbp - 208]
        mov rdi, rbx
        mov rsi, r14
        mov ecx, 128
        call read_at
        test eax, eax
        je mp3info_LBB1_21
        cmp byte[rbp - 208], 84
        jne mp3info_LBB1_21
        cmp byte[rbp - 207], 65
        jne mp3info_LBB1_21
        cmp byte[rbp - 206], 71
        jne mp3info_LBB1_21
        mov r15, r14
        mov dword[info+88], 1
        cmp byte[rbp - 83], 0
        sete cl
        mov al, byte[rbp - 82]
        test al, al
        setne dl
        and dl, cl
        cmp dl, 1
        jne mp3info_LBB1_18
        movzx eax, al
        mov dword[info+88], 2
        mov dword[info+92], eax
mp3info_LBB1_18:
        lea rsi, [rbp - 205]
        lea rdi, [info+100]
        push 30
        pop r14
        mov edx, r14d
        call tag_text
        lea rsi, [rbp - 175]
        lea rdi, [info+131]
        mov edx, r14d
        call tag_text
        lea rsi, [rbp - 145]
        lea rdi, [info+162]
        mov edx, r14d
        call tag_text
        lea rsi, [rbp - 115]
        lea rdi, [info+193]
        push 4
        pop rdx
        call tag_text
        lea r14, [rbp - 111]
        xor eax, eax
        cmp dword[info+92], 0
        sete al
        lea edx, [2*rax + 28]
        lea rdi, [info+198]
        mov rsi, r14
        call tag_text
        movzx eax, byte[r14 + 30]
        mov dword[info+96], eax
        mov r14, r15
mp3info_LBB1_19:
        cmp r14, 10
        jb mp3info_LBB1_26
        mov r12, r14
mp3info_LBB1_21:
        lea r14, [rbp - 208]
        push 10
        pop rbx
        mov rdi, qword[rbp - 48]
        xor esi, esi
        mov rdx, r14
        mov ecx, ebx
        call read_at
        test eax, eax
        sete cl
        mov al, byte[r14]
        mov dl, byte[r14 + 1]
        xor al, 73
        xor dl, 68
        or dl, al
        mov al, byte[r14 + 2]
        xor al, 51
        or al, dl
        setne dl
        mov al, byte[r14 + 3]
        lea esi, [rax - 5]
        cmp sil, -3
        setb sil
        or sil, cl
        or sil, dl
        mov cl, byte[r14 + 4]
        cmp cl, -1
        sete dl
        or dl, sil
        je mp3info_LBB1_22
mp3info_LBB1_25:
        mov r14, r12
        mov rbx, qword[rbp - 48]
mp3info_LBB1_26:
        xor r13d, r13d
mp3info_LBB1_32:
        lea r12, [window]
mp3info_LBB1_33:
        lea rax, [r13 + 4]
        cmp rax, r14
        ja mp3info_LBB1_34
        mov r15, r14
        sub r14, r13
        mov eax, 4099
        cmp r14, rax
        cmovae r14, rax
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r12
        mov ecx, r14d
        call read_at
        test eax, eax
        je mp3info_LBB1_9
        mov qword[rbp - 56], r13
        lea rax, [r14 + r13]
        mov qword[rbp - 64], rax
        xor ebx, ebx
mp3info_LBB1_37:
        lea rax, [rbx + 4]
        cmp rax, r14
        ja mp3info_LBB1_51
        cmp byte[rbx + r12], -1
        je mp3info_LBB1_39
mp3info_LBB1_50:
        inc rbx
        jmp mp3info_LBB1_37
mp3info_LBB1_39:
        lea rdi, [r12 + rbx]
        lea rsi, [rbp - 208]
        call decode_header
        test eax, eax
        je mp3info_LBB1_50
        mov rax, qword[rbp - 56]
        lea r13, [rbx + rax]
        mov esi, dword[rbp - 192]
        add rsi, r13
        cmp rsi, r15
        ja mp3info_LBB1_50
        je mp3info_LBB1_53
        lea rax, [rsi + 4]
        cmp rax, r15
        ja mp3info_LBB1_50
        cmp rax, qword[rbp - 64]
        jbe mp3info_LBB1_44
        mov rdi, qword[rbp - 48]
        lea rdx, [rbp - 68]
        push 4
        pop rcx
        call read_at
        lea rsi, [rbp - 68]
        test eax, eax
        je mp3info_LBB1_52
        jmp mp3info_LBB1_46
mp3info_LBB1_44:
        sub rsi, qword[rbp - 56]
        add rsi, r12
mp3info_LBB1_46:
        mov rdi, rsi
        lea rsi, [rbp - 244]
        call decode_header
        test eax, eax
        je mp3info_LBB1_50
        mov eax, dword[rbp - 244]
        cmp eax, dword[rbp - 208]
        jne mp3info_LBB1_50
        mov eax, dword[rbp - 240]
        cmp eax, dword[rbp - 204]
        jne mp3info_LBB1_50
        mov eax, dword[rbp - 236]
        cmp eax, dword[rbp - 200]
        je mp3info_LBB1_53
        jmp mp3info_LBB1_50
mp3info_LBB1_51:
        mov r13, qword[rbp - 56]
        add r13, 4096
        mov rbx, qword[rbp - 48]
        mov r14, r15
        jmp mp3info_LBB1_33
mp3info_LBB1_9:
        lea r14, [mp3info_L_str_2]
        jmp mp3info_LBB1_75
mp3info_LBB1_53:
        mov eax, dword[rbp - 176]
        mov dword[info+32], eax
        movups xmm0, dqword[rbp - 208]
        movups xmm1, dqword[rbp - 192]
        movups dqword[info+16], xmm1
        movups dqword[info], xmm0
        mov qword[info+48], r13
        sub r15, r13
        mov ecx, dword[info+12]
        mov dword[info+72], ecx
        mov esi, dword[info+16]
        xor r14d, r14d
        mov rax, r15
        xor edx, edx
        div rsi
        mov qword[info+56], rax
        lea rax, [8*r15]
        xor edx, edx
        div rcx
        mov qword[info+64], rax
        cmp dword[info+4], 3
        mov rbx, qword[rbp - 48]
        jne mp3info_LBB1_75
        mov qword[rbp - 64], r15
        xor eax, eax
        cmp dword[info+24], 3
        setne al
        push 17
        pop rcx
        push 32
        pop rdx
        cmove edx, ecx
        cmp dword[info], 3
        lea eax, [8*rax + 9]
        cmove eax, edx
        mov r11d, dword[info+28]
        lea ecx, [rax + 2*r11]
        lea r10d, [rax + 2*r11]
        add r10d, 12
        push -4
        pop r9
        sub r9d, ecx
mp3info_LBB1_55:
        cmp r14d, r11d
        ja mp3info_LBB1_73
        mov r15, r14
        mov ebx, dword[info+16]
        cmp r10d, ebx
        ja mp3info_LBB1_72
        add ebx, r9d
        cmp ebx, 16
        push 16
        pop r14
        cmovb r14d, ebx
        lea eax, [r10 - 8]
        mov esi, eax
        add rsi, qword[info+48]
        mov rdi, qword[rbp - 48]
        lea rdx, [rbp - 208]
        mov ecx, r14d
        mov dword[rbp - 56], r9d
        mov r13, r10
        call read_at
        mov r9d, dword[rbp - 56]
        test eax, eax
        je mp3info_LBB1_73
        mov r10, r13
        mov r11d, dword[info+28]
        mov r12d, dword[rbp - 208]
        bswap r12d
        cmp r12d, 1483304551
        je mp3info_LBB1_60
        cmp r12d, 1231971951
        jne mp3info_LBB1_72
mp3info_LBB1_60:
        movzx esi, byte[rbp - 201]
        push 8
        pop rax
        mov edi, eax
        cmp ebx, 12
        jb mp3info_LBB1_64
        mov eax, esi
        push 8
        pop rcx
        mov edi, ecx
        and eax, 1
        je mp3info_LBB1_64
        mov eax, dword[rbp - 200]
        bswap eax
        push 12
        pop rcx
        mov edi, ecx
        test eax, eax
        je mp3info_LBB1_64
        mov eax, eax
        mov qword[info+56], rax
        push 12
        pop rax
        mov edi, eax
mp3info_LBB1_64:
        mov eax, dword[info+20]
        imul rax, qword[info+56]
        imul rcx, rax, 1000
        mov r8d, dword[info+8]
        mov rax, rcx
        xor edx, edx
        div r8
        mov qword[info+64], rax
        test sil, 2
        jne mp3info_LBB1_65
mp3info_LBB1_70:
        xor eax, eax
        cmp r12d, 1483304551
        sete al
        mov dword[info+76], eax
        cmp r12d, 1231971951
        je mp3info_LBB1_73
        cmp r12d, 1483304551
        je mp3info_LBB1_73
mp3info_LBB1_72:
        mov r14, r15
        inc r14d
        add r10d, -2
        add r9d, 2
        jmp mp3info_LBB1_55
mp3info_LBB1_65:
        lea edx, [rdi + 4]
        cmp edx, r14d
        ja mp3info_LBB1_70
        cmp rcx, r8
        jb mp3info_LBB1_70
        mov ecx, edi
        lea rdi, [rcx + rbp]
        add rdi, -208
        mov r14, rax
        mov rbx, r11
        call be32
        mov r11, rbx
        mov r10, r13
        mov r9d, dword[rbp - 56]
        test eax, eax
        je mp3info_LBB1_70
        mov eax, eax
        cmp qword[rbp - 64], rax
        jb mp3info_LBB1_70
        mov rcx, r14
        shr rcx, 1
        lea rax, [rcx + 8*rax]
        xor edx, edx
        div r14
        mov dword[info+72], eax
        jmp mp3info_LBB1_70
mp3info_LBB1_22:
        movzx eax, al
        movzx ecx, cl
        xor esi, esi
        xor edx, edx
mp3info_LBB1_23:
        cmp rsi, 4
        je mp3info_LBB1_28
        movsx edi, byte[rbp + rsi - 202]
        test edi, edi
        js mp3info_LBB1_25
        shl edx, 7
        or edx, edi
        inc rsi
        jmp mp3info_LBB1_23
mp3info_LBB1_73:
        xor r14d, r14d
        jmp mp3info_LBB1_74
mp3info_LBB1_34:
        lea r14, [mp3info_L_str_3]
        jmp mp3info_LBB1_75
mp3info_LBB1_28:
        test byte[rbp - 203], 16
        push 20
        pop rsi
        cmove esi, ebx
        cmp eax, 4
        cmovne esi, ebx
        add esi, edx
        cmp r12, rsi
        jae mp3info_LBB1_30
        xor r13d, r13d
        jmp mp3info_LBB1_31
mp3info_LBB1_52:
        lea r14, [mp3info_L_str_2]
mp3info_LBB1_74:
        mov rbx, qword[rbp - 48]
mp3info_LBB1_75:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
mp3info_LBB1_76:
        mov qword[status], r14
        lea rax, [pixels]
        xor ecx, ecx
        mov edx, 14475495
mp3info_LBB1_77:
        cmp rcx, 176320
        je mp3info_LBB1_78
        cmp rcx, 21888
        mov esi, 15790320
        cmovb esi, edx
        mov dword[rax], esi
        inc rcx
        add rax, 4
        jmp mp3info_LBB1_77
mp3info_LBB1_78:
        lea rcx, [mp3info_L_str_4]
        push 18
        pop rdi
        push 10
        pop rbx
        mov esi, ebx
        mov edx, 2105376
        call draw_text
        lea rcx, [path]
        push 100
        pop rdi
        mov esi, ebx
        mov edx, 2105376
        call draw_text
        mov eax, 264
        lea rcx, [pixels+642120]
mp3info_LBB1_79:
        cmp rax, 284
        je mp3info_LBB1_84
        xor edx, edx
mp3info_LBB1_81:
        cmp rdx, 88
        je mp3info_LBB1_82
        mov dword[rcx + 4*rdx], 14475495
        inc rdx
        jmp mp3info_LBB1_81
mp3info_LBB1_82:
        inc rax
        add rcx, 2432
        jmp mp3info_LBB1_79
mp3info_LBB1_84:
        lea rcx, [mp3info_L_str_5]
        push 30
        pop rdi
        mov esi, 266
        mov edx, 2105376
        call draw_text
        mov rcx, qword[status]
        test rcx, rcx
        je mp3info_LBB1_86
        push 18
        pop rdi
        push 66
        pop rsi
        jmp mp3info_LBB1_98
mp3info_LBB1_86:
        movaps xmm0, dqword[mp3info_L__const_draw_line]
        movaps dqword[rbp - 208], xmm0
        and qword[rbp - 195], 0
        lea rcx, [mp3info_L_str_6]
        push 18
        pop rbx
        push 46
        pop r14
        mov edi, ebx
        mov esi, r14d
        mov edx, 2105376
        call draw_text
        mov eax, dword[info]
        lea rcx, [draw.versions]
        lea rcx, [rcx + 4*rax]
        mov edi, 162
        mov esi, r14d
        mov edx, 2105376
        call draw_text
        lea rcx, [mp3info_L_str_7]
        push 66
        pop r14
        mov edi, ebx
        mov esi, r14d
        mov edx, 2105376
        call draw_text
        mov edx, dword[info+4]
        mov edi, 162
        mov esi, r14d
        call numeric
        lea rcx, [mp3info_L_str_8]
        push 86
        pop r14
        mov edi, ebx
        mov esi, r14d
        mov edx, 2105376
        call draw_text
        mov eax, dword[info+24]
        imul rax, rax, 14
        lea rcx, [draw.modes]
        add rcx, rax
        mov edi, 162
        mov esi, r14d
        mov edx, 2105376
        call draw_text
        lea rcx, [mp3info_L_str_9]
        push 106
        pop r14
        mov edi, ebx
        mov esi, r14d
        mov edx, 2105376
        call draw_text
        mov edx, dword[info+8]
        mov edi, 162
        mov esi, r14d
        call numeric
        lea rcx, [mp3info_L_str_10]
        push 126
        pop r14
        mov edi, ebx
        mov esi, r14d
        mov edx, 2105376
        call draw_text
        mov edx, dword[info+72]
        mov edi, 162
        mov esi, r14d
        call numeric
        cmp dword[info+76], 0
        je mp3info_LBB1_88
        lea rcx, [mp3info_L_str_11]
        push 126
        pop rsi
        mov edi, 226
        mov edx, 2105376
        call draw_text
mp3info_LBB1_88:
        lea rcx, [mp3info_L_str_12]
        mov edi, ebx
        mov esi, 146
        mov edx, 2105376
        call draw_text
        mov rdx, qword[info+40]
        mov edi, 162
        mov esi, 146
        call numeric
        lea rcx, [mp3info_L_str_13]
        mov edi, ebx
        mov esi, 166
        mov edx, 2105376
        call draw_text
        mov rdx, qword[info+64]
        mov edi, 162
        mov esi, 166
        call numeric
        lea rcx, [mp3info_L_str_14]
        mov edi, ebx
        mov esi, 186
        mov edx, 2105376
        call draw_text
        mov edx, dword[info+16]
        mov edi, 162
        mov esi, 186
        call numeric
        lea rcx, [mp3info_L_str_15]
        mov edi, ebx
        mov esi, 206
        mov edx, 2105376
        call draw_text
        mov rdx, qword[info+56]
        mov edi, 162
        mov esi, 206
        call numeric
        lea rcx, [mp3info_L_str_16]
        mov edi, ebx
        mov esi, 226
        mov edx, 2105376
        call draw_text
        mov rdx, qword[info+48]
        mov edi, 162
        mov esi, 226
        call numeric
        cmp dword[info+32], 0
        lea rax, [mp3info_L_str_18]
        lea rcx, [mp3info_L_str_17]
        cmove rcx, rax
        mov edi, ebx
        mov esi, 246
        mov edx, 2105376
        call draw_text
        cmp dword[info+28], 0
        lea rax, [mp3info_L_str_20]
        lea rcx, [mp3info_L_str_19]
        cmove rcx, rax
        mov edi, 162
        mov esi, 246
        mov edx, 2105376
        call draw_text
        mov eax, dword[info+88]
        test eax, eax
        lea rcx, [mp3info_L_str_23]
        lea rdx, [mp3info_L_str_22]
        cmove rdx, rcx
        cmp eax, 2
        lea rcx, [mp3info_L_str_21]
        cmovne rcx, rdx
        push 46
        pop rsi
        mov edi, 280
        mov edx, 2105376
        call draw_text
        cmp dword[info+88], 0
        je mp3info_LBB1_94
        lea rcx, [mp3info_L_str_24]
        push 66
        pop rsi
        mov edi, 280
        mov edx, 2105376
        call draw_text
        mov edx, dword[info+92]
        test rdx, rdx
        je mp3info_LBB1_91
        push 66
        pop rsi
        mov edi, 360
        call numeric
mp3info_LBB1_91:
        lea rcx, [mp3info_L_str_25]
        push 86
        pop rbx
        mov edi, 280
        mov esi, ebx
        mov edx, 2105376
        call draw_text
        lea rcx, [info+100]
        mov edi, 360
        mov esi, ebx
        mov edx, 2105376
        call draw_text
        lea rcx, [mp3info_L_str_26]
        push 106
        pop rbx
        mov edi, 280
        mov esi, ebx
        mov edx, 2105376
        call draw_text
        lea rcx, [info+131]
        mov edi, 360
        mov esi, ebx
        mov edx, 2105376
        call draw_text
        lea rcx, [mp3info_L_str_27]
        push 126
        pop rbx
        mov edi, 280
        mov esi, ebx
        mov edx, 2105376
        call draw_text
        lea rcx, [info+162]
        mov edi, 360
        mov esi, ebx
        mov edx, 2105376
        call draw_text
        lea rcx, [mp3info_L_str_28]
        mov edi, 280
        mov esi, 146
        mov edx, 2105376
        call draw_text
        lea rcx, [info+193]
        mov edi, 360
        mov esi, 146
        mov edx, 2105376
        call draw_text
        lea rcx, [mp3info_L_str_29]
        mov edi, 280
        mov esi, 166
        mov edx, 2105376
        call draw_text
        mov edx, dword[info+96]
        cmp rdx, 255
        je mp3info_LBB1_93
        mov edi, 360
        mov esi, 166
        call numeric
mp3info_LBB1_93:
        lea rcx, [mp3info_L_str_30]
        mov edi, 280
        mov esi, 186
        mov edx, 2105376
        call draw_text
        lea rcx, [info+198]
        mov edi, 360
        mov esi, 186
        mov edx, 2105376
        call draw_text
mp3info_LBB1_94:
        lea rcx, [mp3info_L_str_31]
        mov edi, 280
        mov esi, 226
        mov edx, 2105376
        call draw_text
        mov eax, dword[info+80]
        test eax, eax
        je mp3info_LBB1_95
        add al, 48
        lea rdi, [rbp - 204]
        mov byte[rdi - 2], al
        mov esi, dword[info+84]
        call number
        lea rcx, [rbp - 208]
        jmp mp3info_LBB1_97
mp3info_LBB1_95:
        lea rcx, [mp3info_L_str_32]
mp3info_LBB1_97:
        mov edi, 360
        mov esi, 226
mp3info_LBB1_98:
        mov edx, 2105376
        call draw_text
        mov edi, 608
        mov esi, 290
        call present
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mp3info_LBB1_30:
        mov r13, rsi
        mov dword[info+80], eax
        mov dword[info+84], ecx
mp3info_LBB1_31:
        mov r14, r12
        mov rbx, qword[rbp - 48]
        jmp mp3info_LBB1_32
read_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, ecx
        mov rbx, rdx
        mov r13, rsi
        mov r14, rdi
        xor r15d, r15d
        push 7
        pop rdi
        mov rsi, r14
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r13
        jne mp3info_LBB2_2
        mov r12d, r12d
        push 5
        pop rdi
        mov rsi, r14
        mov rdx, rbx
        mov rcx, r12
        xor r8d, r8d
        call native_call
        xor r15d, r15d
        cmp rax, r12
        sete r15b
mp3info_LBB2_2:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tag_text:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
        push 63
        pop rdx
mp3info_LBB3_1:
        cmp rax, rcx
        je mp3info_LBB3_4
        movzx r8d, byte[rsi + rcx]
        test r8d, r8d
        je mp3info_LBB3_3
        cmp r8b, -16
        jb mp3info_LBB3_9
        add r8b, -16
        jmp mp3info_LBB3_17
mp3info_LBB3_9:
        cmp r8b, -64
        jb mp3info_LBB3_11
        add r8b, -64
        jmp mp3info_LBB3_17
mp3info_LBB3_11:
        cmp r8d, 168
        je mp3info_LBB3_12
        cmp r8d, 184
        jne mp3info_LBB3_15
        mov r8b, -15
        jmp mp3info_LBB3_17
mp3info_LBB3_12:
        mov r8b, -16
        jmp mp3info_LBB3_17
mp3info_LBB3_15:
        lea r9d, [r8 - 32]
        cmp r9b, 95
        jb mp3info_LBB3_17
        mov r8d, edx
mp3info_LBB3_17:
        mov byte[rdi + rcx], r8b
        inc rcx
        jmp mp3info_LBB3_1
mp3info_LBB3_3:
        mov rax, rcx
mp3info_LBB3_4:
        mov rcx, rax
        sub rax, 1
        jb mp3info_LBB3_6
        cmp byte[rdi + rcx - 1], 32
        je mp3info_LBB3_4
mp3info_LBB3_6:
        mov eax, ecx
        mov byte[rdi + rax], 0
        pop rbp
        ret
decode_header:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        call be32
        mov esi, eax
        mov ecx, eax
        and ecx, 3
        xor eax, eax
        cmp ecx, 2
        je mp3info_LBB4_10
        mov ecx, esi
        shr ecx, 10
        and ecx, 3
        cmp ecx, 3
        je mp3info_LBB4_10
        mov r8d, esi
        shr r8d, 17
        and r8d, 3
        je mp3info_LBB4_10
        cmp esi, -2097152
        jb mp3info_LBB4_10
        mov edi, esi
        shr edi, 19
        and edi, 3
        cmp edi, 1
        je mp3info_LBB4_10
        xor edx, edx
        cmp edi, 3
        setne dl
        mov r9d, r8d
        xor r9d, 3
        imul rdx, rdx, 96
        lea r10, [decode_header.bitrates]
        shl r9d, 5
        add r9, r10
        add r9, rdx
        mov edx, esi
        shr edx, 11
        and edx, 30
        movzx r9d, word[rdx + r9]
        test r9d, r9d
        je mp3info_LBB4_10
        push 4
        pop r10
        sub r10d, r8d
        mov eax, ecx
        lea rcx, [decode_header.rates]
        mov r11d, dword[rcx + 4*rax]
        cmp edi, 2
        sete al
        mov cl, 2
        sub cl, al
        xor eax, eax
        cmp edi, 3
        movzx ecx, cl
        cmove ecx, eax
        mov eax, 576
        mov edx, 1152
        cmove eax, edx
        shr r11d, cl
        cmp r8d, 1
        cmovne eax, edx
        cmp r8d, 3
        mov ecx, 384
        cmovne ecx, eax
        mov r14d, esi
        shr r14d, 9
        and r14d, 1
        mov eax, ecx
        shr eax, 3
        imul eax, r9d
        imul eax, eax, 1000
        xor edx, edx
        div r11d
        cmp r8d, 3
        jne mp3info_LBB4_7
        imul eax, r9d, 12000
        xor edx, edx
        div r11d
        add eax, r14d
        shl eax, 2
        jmp mp3info_LBB4_9
mp3info_LBB4_7:
        add eax, r14d
mp3info_LBB4_9:
        mov edx, esi
        shr edx, 6
        and edx, 3
        xor r8d, r8d
        bt esi, 16
        setae r8b
        mov dword[rbx], edi
        mov dword[rbx + 4], r10d
        mov dword[rbx + 8], r11d
        mov dword[rbx + 12], r9d
        mov dword[rbx + 16], eax
        mov dword[rbx + 20], ecx
        mov dword[rbx + 24], edx
        mov dword[rbx + 28], r8d
        mov dword[rbx + 32], r14d
        push 1
        pop rax
mp3info_LBB4_10:
        pop rbx
        pop r14
        pop rbp
        ret
be32:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
numeric:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov ebx, esi
        mov r14d, edi
        lea r15, [rbp - 48]
        mov rdi, r15
        mov rsi, rdx
        call number
        mov edi, r14d
        mov esi, ebx
        mov edx, 2105376
        mov rcx, r15
        call draw_text
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor ecx, ecx
        push 10
        pop r8
mp3info_LBB7_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 32], dl
        cmp rsi, 9
        mov rsi, rax
        ja mp3info_LBB7_1
        mov ecx, ecx
        mov rax, rcx
mp3info_LBB7_3:
        sub rax, 1
        jb mp3info_LBB7_5
        mov cl, byte[rbp + rcx - 33]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp mp3info_LBB7_3
mp3info_LBB7_5:
        mov byte[rdi], 0
        add rsp, 32
        pop rbp
        ret
mp3info_L_str:
        db 83,101,108,101,99,116,32,97,110,32,77,80,69,71,32,97,117,100,105,111,32,102,105,108,101,46,0
mp3info_L_str_1:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,102,105,108,101,46,0
mp3info_L_str_2:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,116,104,101,32,102,105,108,101,46,0
mp3info_L_str_3:
        db 78,111,32,99,111,109,112,108,101,116,101,32,77,80,69,71,32,97,117,100,105,111,32,102,114,97,109,101,115,46,0
        align 16
decode_header.bitrates:
        dw 0
        dw 32
        dw 64
        dw 96
        dw 128
        dw 160
        dw 192
        dw 224
        dw 256
        dw 288
        dw 320
        dw 352
        dw 384
        dw 416
        dw 448
        dw 0
        dw 0
        dw 32
        dw 48
        dw 56
        dw 64
        dw 80
        dw 96
        dw 112
        dw 128
        dw 160
        dw 192
        dw 224
        dw 256
        dw 320
        dw 384
        dw 0
        dw 0
        dw 32
        dw 40
        dw 48
        dw 56
        dw 64
        dw 80
        dw 96
        dw 112
        dw 128
        dw 160
        dw 192
        dw 224
        dw 256
        dw 320
        dw 0
        dw 0
        dw 32
        dw 48
        dw 56
        dw 64
        dw 80
        dw 96
        dw 112
        dw 128
        dw 144
        dw 160
        dw 176
        dw 192
        dw 224
        dw 256
        dw 0
        dw 0
        dw 8
        dw 16
        dw 24
        dw 32
        dw 40
        dw 48
        dw 56
        dw 64
        dw 80
        dw 96
        dw 112
        dw 128
        dw 144
        dw 160
        dw 0
        dw 0
        dw 8
        dw 16
        dw 24
        dw 32
        dw 40
        dw 48
        dw 56
        dw 64
        dw 80
        dw 96
        dw 112
        dw 128
        dw 144
        dw 160
        dw 0
        align 4
decode_header.rates:
        dd 44100
        dd 48000
        dd 32000
        align 16
draw.versions:
        db 50,46,53,0
        db 4 dup 0
        db 50,0,0,0
        db 49,0,0,0
        align 16
draw.modes:
        db 83,116,101,114,101,111,0,0,0,0,0,0,0,0
        db 74,111,105,110,116,32,115,116,101,114,101,111,0,0
        db 68,117,97,108,32,99,104,97,110,110,101,108,0,0
        db 77,111,110,111,0,0,0,0,0,0,0,0,0,0
mp3info_L_str_4:
        db 70,105,108,101,32,112,97,116,104,0
mp3info_L_str_5:
        db 79,112,101,110,32,70,51,0
        align 16
mp3info_L__const_draw_line:
        db 50
        db 46
        db 48
        db 46
        db 48
        db 16 dup 0
mp3info_L_str_6:
        db 77,80,69,71,32,86,101,114,115,105,111,110,0
mp3info_L_str_7:
        db 76,97,121,101,114,0
mp3info_L_str_8:
        db 67,104,97,110,110,101,108,115,32,77,111,100,101,0
mp3info_L_str_9:
        db 83,97,109,112,108,101,32,82,97,116,101,32,72,122,0
mp3info_L_str_10:
        db 66,105,116,32,82,97,116,101,32,107,98,112,115,0
mp3info_L_str_11:
        db 40,86,66,82,41,0
mp3info_L_str_12:
        db 70,105,108,101,32,83,105,122,101,32,98,121,116,101,115,0
mp3info_L_str_13:
        db 68,117,114,97,116,105,111,110,32,109,115,0
mp3info_L_str_14:
        db 70,114,97,109,101,32,83,105,122,101,32,98,121,116,101,115,0
mp3info_L_str_15:
        db 70,114,97,109,101,32,67,111,117,110,116,0
mp3info_L_str_16:
        db 72,101,97,100,101,114,32,70,111,117,110,100,32,65,116,0
mp3info_L_str_17:
        db 80,97,100,100,105,110,103,32,121,101,115,0
mp3info_L_str_18:
        db 80,97,100,100,105,110,103,32,110,111,0
mp3info_L_str_19:
        db 67,82,67,32,121,101,115,0
mp3info_L_str_20:
        db 67,82,67,32,110,111,0
mp3info_L_str_21:
        db 73,68,51,118,49,46,49,0
mp3info_L_str_22:
        db 73,68,51,118,49,46,48,0
mp3info_L_str_23:
        db 73,68,51,118,49,32,97,98,115,101,110,116,0
mp3info_L_str_24:
        db 84,114,97,99,107,0
mp3info_L_str_25:
        db 84,105,116,108,101,0
mp3info_L_str_26:
        db 65,114,116,105,115,116,0
mp3info_L_str_27:
        db 65,108,98,117,109,0
mp3info_L_str_28:
        db 89,101,97,114,0
mp3info_L_str_29:
        db 71,101,110,114,101,0
mp3info_L_str_30:
        db 67,111,109,109,101,110,116,0
mp3info_L_str_31:
        db 73,68,51,118,50,0
mp3info_L_str_32:
        db 97,98,115,101,110,116,0
virtual at mp3info_bss
        align 16
path:
        rb 128
        align 8
status:
        rb 8
        align 8
info:
        rb 232
        align 16
window:
        rb 4099
end virtual
