; Generated native x86-64 assembly.
player_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        or qword[source], -1
        test rdi, rdi
        je vorbis_player_LBB0_3
        cmp byte[rdi], 0
        je vorbis_player_LBB0_3
        call open_track
        jmp vorbis_player_LBB0_4
vorbis_player_LBB0_3:
        mov byte[playing], 0
        lea rax, [vorbis_player_L_str_1]
        mov qword[status], rax
        mov byte[dirty], 1
vorbis_player_LBB0_4:
        push 13
        pop r13
vorbis_player_LBB0_5:
        cmp qword[dialog_pid], 0
        je vorbis_player_LBB0_8
        call picked_file
        test rax, rax
        je vorbis_player_LBB0_8
        mov rdi, rax
        call open_track
vorbis_player_LBB0_8:
        cmp byte[playing], 1
        jne vorbis_player_LBB0_48
        mov rdi, r13
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js vorbis_player_LBB0_44
        cmp rax, 1
        ja vorbis_player_LBB0_48
        mov qword[rbp - 80], rax
        xor eax, eax
        cmp dword[channels], 2
        setae al
        mov qword[rbp - 64], rax
        inc rax
        mov qword[rbp - 72], rax
        mov rbx, qword[position]
        xor r14d, r14d
vorbis_player_LBB0_12:
        cmp r14d, 1024
        je vorbis_player_LBB0_103
        mov qword[rbp - 48], r14
        mov rsi, qword[total]
        mov rax, rbx
        xor edx, edx
        mov ecx, 48000
        div rcx
        mov qword[rbp - 88], rdx
        mov rcx, rax
        lea rax, [rsi - 1]
        cmp rax, rcx
        jb vorbis_player_LBB0_102
        mov r15, rcx
        lea rax, [rcx + 1]
        mov qword[rbp - 56], rax
        mov ecx, dword[valid]
        lea r8, [samples]
vorbis_player_LBB0_15:
        mov rax, qword[first]
        mov edx, ecx
        add rdx, rax
        cmp qword[rbp - 56], rdx
        jb vorbis_player_LBB0_39
        xor r13d, r13d
        mov esi, dword[channels]
        test ecx, ecx
        setne r12b
        je vorbis_player_LBB0_21
        dec ecx
        add rax, rcx
        mov qword[first], rax
        imul ecx, esi
        lea rax, [rsi + rsi]
        xor edx, edx
vorbis_player_LBB0_18:
        cmp rax, rdx
        je vorbis_player_LBB0_20
        mov edi, ecx
        movzx edi, word[r8 + 2*rdi]
        mov word[rdx + r8], di
        add rdx, 2
        inc ecx
        jmp vorbis_player_LBB0_18
vorbis_player_LBB0_20:
        mov rax, rsi
        jmp vorbis_player_LBB0_22
vorbis_player_LBB0_21:
        xor eax, eax
vorbis_player_LBB0_22:
        lea r14, [r8 + 2*rax]
        mov rdi, qword[ogg]
        test rdi, rdi
        je vorbis_player_LBB0_33
        mov ecx, esi
        shl ecx, 11
        mov rdx, r14
        call qword[vorbis.3]
        mov ecx, dword[channels]
        cmp rcx, 5
        setb dl
        cmp rcx, 3
        setne sil
        test sil, dl
        jne vorbis_player_LBB0_34
        lea edx, [rcx - 1]
        xor esi, esi
        test eax, eax
        mov edi, eax
        cmovle edi, esi
        lea r8, [rcx + rcx]
vorbis_player_LBB0_25:
        cmp esi, edi
        je vorbis_player_LBB0_34
        movd xmm0, dword[r14 + 2]
        pshuflw xmm0, xmm0, 225
        movd dword[r14 + 2], xmm0
        cmp ecx, 6
        jb vorbis_player_LBB0_32
        movzx r9d, word[r14 + 2*rdx]
        mov r10, rdx
vorbis_player_LBB0_28:
        cmp r10d, 3
        jle vorbis_player_LBB0_30
        movzx r11d, word[r14 + 2*r10 - 2]
        mov word[r14 + 2*r10], r11w
        dec r10
        jmp vorbis_player_LBB0_28
vorbis_player_LBB0_30:
        mov word[r14 + 6], r9w
        cmp ecx, 7
        jne vorbis_player_LBB0_32
        movzx r9d, word[r14 + 12]
        mov r10d, dword[r14 + 8]
        mov dword[r14 + 10], r10d
        mov word[r14 + 8], r9w
vorbis_player_LBB0_32:
        inc esi
        add r14, r8
        jmp vorbis_player_LBB0_25
vorbis_player_LBB0_33:
        mov rdi, qword[track]
        mov esi, 2048
        mov rdx, r14
        call qword[decode]
vorbis_player_LBB0_34:
        mov r13b, r12b
        mov ecx, r13d
        add ecx, eax
        mov dword[valid], ecx
        cmp dword[source+24], 0
        lea r8, [samples]
        jne vorbis_player_LBB0_47
        test eax, eax
        jne vorbis_player_LBB0_15
        mov rdx, qword[total]
        mov rax, qword[first]
        mov esi, ecx
        add rsi, rax
        test rdx, rdx
        je vorbis_player_LBB0_38
        cmp rsi, rdx
        jne vorbis_player_LBB0_47
vorbis_player_LBB0_38:
        mov qword[total], rsi
        mov rdx, r15
        cmp r15, rsi
        jb vorbis_player_LBB0_40
        jmp vorbis_player_LBB0_102
vorbis_player_LBB0_39:
        mov rdx, r15
vorbis_player_LBB0_40:
        mov qword[rbp - 56], rbx
        sub edx, eax
        lea r14d, [rdx + 1]
        cmp r14d, ecx
        mov r15, rdx
        cmovae r14d, edx
        mov rbx, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        shl ebx, cl
        add rbx, rbx
        xor r13d, r13d
vorbis_player_LBB0_41:
        cmp qword[rbp - 72], r13
        je vorbis_player_LBB0_43
        mov edi, r15d
        mov esi, r13d
        call channel
        mov r12d, eax
        mov edi, r14d
        mov esi, r13d
        call channel
        sub eax, r12d
        cdqe
        imul rax, qword[rbp - 88]
        cqo
        mov ecx, 48000
        idiv rcx
        add eax, r12d
        lea rcx, [rbx + 2*r13]
        lea rdx, [output]
        mov word[rdx + rcx], ax
        inc r13
        jmp vorbis_player_LBB0_41
vorbis_player_LBB0_43:
        mov r14, qword[rbp - 48]
        inc r14d
        mov eax, dword[hz]
        mov rbx, qword[rbp - 56]
        add rbx, rax
        push 13
        pop r13
        jmp vorbis_player_LBB0_12
vorbis_player_LBB0_44:
        cmp rax, -12
        lea rax, [vorbis_player_L_str_32]
        lea rcx, [vorbis_player_L_str_31]
        cmove rax, rcx
        mov byte[playing], 0
vorbis_player_LBB0_45:
        mov qword[status], rax
vorbis_player_LBB0_46:
        mov byte[dirty], 1
        jmp vorbis_player_LBB0_49
vorbis_player_LBB0_47:
        lea rdi, [vorbis_player_L_str_16]
        call unload
        push 13
        pop r13
vorbis_player_LBB0_48:
        cmp byte[dirty], 0
        je vorbis_player_LBB0_68
vorbis_player_LBB0_49:
        xor edi, edi
        xor esi, esi
        mov edx, 464
        mov ecx, 180
        mov r8d, 1582386
        call rect
        lea rax, [name+1]
        lea rcx, [name]
vorbis_player_LBB0_50:
        movzx edx, byte[rax - 1]
        cmp edx, 47
        je vorbis_player_LBB0_52
        test edx, edx
        jne vorbis_player_LBB0_53
        jmp vorbis_player_LBB0_54
vorbis_player_LBB0_52:
        mov rcx, rax
vorbis_player_LBB0_53:
        inc rax
        jmp vorbis_player_LBB0_50
vorbis_player_LBB0_54:
        cmp byte[rcx], 0
        lea rax, [vorbis_player_L_str_37]
        cmove rcx, rax
        push 16
        pop rbx
        mov edi, ebx
        push 12
        pop rsi
        mov edx, 11397364
        call draw_text
        mov rcx, qword[status]
        mov edi, ebx
        push 38
        pop rbx
        mov esi, ebx
        mov edx, 15330802
        call draw_text
        mov rax, qword[ogg]
        or rax, qword[track]
        je vorbis_player_LBB0_57
        mov edx, dword[hz]
        mov edi, 202
        mov esi, ebx
        call number
        mov edi, 258
        mov esi, ebx
        mov edx, 15330802
        lea rcx, [vorbis_player_L_str_38]
        call draw_text
        cmp qword[ogg], 0
        je vorbis_player_LBB0_58
        mov edi, 290
        mov esi, ebx
        mov edx, 15330802
        lea rcx, [vorbis_player_L_str_39]
        jmp vorbis_player_LBB0_59
vorbis_player_LBB0_57:
        xor r12d, r12d
        xor r14d, r14d
        jmp vorbis_player_LBB0_60
vorbis_player_LBB0_58:
        mov edx, dword[bits]
        mov edi, 290
        mov esi, ebx
        call number
        mov edi, 310
        mov esi, ebx
        mov edx, 15330802
        lea rcx, [vorbis_player_L_str_40]
vorbis_player_LBB0_59:
        call draw_text
        mov edx, dword[channels]
        mov edi, 349
        mov esi, ebx
        call number
        mov edi, 360
        mov esi, ebx
        mov edx, 15330802
        lea rcx, [vorbis_player_L_str_41]
        call draw_text
        mov r14, qword[track]
        mov r12, qword[ogg]
vorbis_player_LBB0_60:
        push 16
        pop rdi
        push 68
        pop rsi
        mov edx, 432
        push 10
        pop rcx
        mov r8d, 2505548
        call rect
        mov rax, r14
        or rax, r12
        setne al
        mov rbx, qword[total]
        test rbx, rbx
        setne cl
        and cl, al
        cmp cl, 1
        jne vorbis_player_LBB0_64
        mov rax, qword[position]
        xor edx, edx
        mov ecx, 48000
        div rcx
        mov edx, 432
        cmp rax, rbx
        jae vorbis_player_LBB0_63
        imul rax, rax, 432
        xor edx, edx
        div rbx
        mov rdx, rax
vorbis_player_LBB0_63:
        push 16
        pop rdi
        push 68
        pop rsi
        push 10
        pop rcx
        mov r8d, 5358269
        call rect
        mov ecx, dword[hz]
        mov rax, rbx
        xor edx, edx
        div rcx
        mov edi, 376
        mov rsi, rax
        call stamp
        mov r14, qword[track]
        mov r12, qword[ogg]
vorbis_player_LBB0_64:
        or r12, r14
        je vorbis_player_LBB0_66
        mov rax, qword[position]
        xor edx, edx
        mov ecx, 48000
        div rcx
        mov ecx, dword[hz]
        xor edx, edx
        div rcx
        mov rsi, rax
        jmp vorbis_player_LBB0_67
vorbis_player_LBB0_66:
        xor esi, esi
vorbis_player_LBB0_67:
        push 16
        pop rbx
        mov edi, ebx
        call stamp
        mov edi, ebx
        push 56
        pop r14
        mov esi, r14d
        lea rdx, [vorbis_player_L_str_42]
        call button
        cmp byte[playing], 0
        lea rdx, [vorbis_player_L_str_44]
        lea rax, [vorbis_player_L_str_43]
        cmovne rdx, rax
        push 80
        pop rdi
        push 72
        pop rsi
        call button
        mov edi, 160
        mov esi, r14d
        lea rdx, [vorbis_player_L_str_45]
        call button
        cmp dword[repeat_track], 0
        lea rdx, [vorbis_player_L_str_46]
        lea rax, [vorbis_player_L_str_47]
        cmove rdx, rax
        mov edi, 224
        push 112
        pop rsi
        call button
        mov edi, 344
        push 28
        pop r14
        mov esi, r14d
        lea rdx, [vorbis_player_L_str_48]
        call button
        mov edi, 420
        mov esi, r14d
        lea rdx, [vorbis_player_L_str_49]
        call button
        mov rdi, r13
        push 80
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, 4294967296
        cmp rax, rcx
        cmovae rax, rcx
        mov edi, 384
        push 120
        pop rsi
        mov edx, eax
        call number
        mov edi, ebx
        mov esi, 152
        mov edx, 11320525
        lea rcx, [vorbis_player_L_str_50]
        call draw_text
        mov edi, 464
        mov esi, 180
        call present
        mov byte[dirty], 0
vorbis_player_LBB0_68:
        mov r8, qword[dialog_pid]
        xor esi, esi
        test r8, r8
        setne sil
        shl esi, 8
        or rsi, 2091
        movzx edx, byte[playing]
        dec rdx
        or rdx, 1
        push 15
        pop rdi
        xor ecx, ecx
        call native_call
        test rax, rax
        js vorbis_player_LBB0_121
        je vorbis_player_LBB0_5
        mov rbx, rax
        mov byte[dirty], 1
        test bl, 1
        jne vorbis_player_LBB0_74
vorbis_player_LBB0_71:
        test bl, 2
        je vorbis_player_LBB0_117
        call click_event
        movzx edx, ax
        shr eax, 16
        lea ecx, [rax - 64]
        cmp ecx, 19
        setb cl
        lea esi, [rdx - 16]
        cmp esi, 432
        setb dil
        and dil, cl
        mov rcx, qword[total]
        test rcx, rcx
        setne r8b
        and r8b, dil
        cmp r8b, 1
        jne vorbis_player_LBB0_84
        mov eax, esi
        imul rcx, rax
        mov rax, rcx
        xor edx, edx
        mov ecx, 432
        div rcx
        mov rdi, rax
        call seek
        jmp vorbis_player_LBB0_117
vorbis_player_LBB0_74:
        call key_event
        mov ecx, eax
        shr ecx, 8
        cmp ecx, 1
        je vorbis_player_LBB0_121
        mov rax, qword[position]
        xor edx, edx
        mov esi, 48000
        div rsi
        cmp cl, 19
        je vorbis_player_LBB0_99
        movzx ecx, cl
        cmp ecx, 31
        je vorbis_player_LBB0_94
        cmp ecx, 57
        je vorbis_player_LBB0_98
        cmp ecx, 61
        je vorbis_player_LBB0_97
        cmp ecx, 72
        je vorbis_player_LBB0_89
        imul edx, dword[hz], 5
        cmp ecx, 75
        je vorbis_player_LBB0_93
        cmp ecx, 77
        je vorbis_player_LBB0_90
        cmp ecx, 80
        je vorbis_player_LBB0_95
        cmp ecx, 1
        jne vorbis_player_LBB0_71
        jmp vorbis_player_LBB0_121
vorbis_player_LBB0_84:
        add eax, -140
        cmp eax, -24
        jb vorbis_player_LBB0_117
        cmp esi, 55
        ja vorbis_player_LBB0_87
        call browse
        jmp vorbis_player_LBB0_117
vorbis_player_LBB0_87:
        lea eax, [rdx - 80]
        cmp eax, 71
        ja vorbis_player_LBB0_100
        call toggle
        jmp vorbis_player_LBB0_117
vorbis_player_LBB0_89:
        push 1
        pop rdi
        jmp vorbis_player_LBB0_96
vorbis_player_LBB0_90:
        cmp qword[total], 0
        je vorbis_player_LBB0_71
        add rax, rdx
        mov rdi, rax
        jmp vorbis_player_LBB0_92
vorbis_player_LBB0_93:
        sub rax, rdx
        mov edi, 0
        cmovae rdi, rax
vorbis_player_LBB0_92:
        call seek
        jmp vorbis_player_LBB0_71
vorbis_player_LBB0_94:
        call rewind_track
        jmp vorbis_player_LBB0_71
vorbis_player_LBB0_95:
        xor edi, edi
vorbis_player_LBB0_96:
        call volume
        jmp vorbis_player_LBB0_71
vorbis_player_LBB0_97:
        call browse
        jmp vorbis_player_LBB0_71
vorbis_player_LBB0_98:
        call toggle
        jmp vorbis_player_LBB0_71
vorbis_player_LBB0_99:
        xor eax, eax
        cmp dword[repeat_track], 0
        sete al
        mov dword[repeat_track], eax
        jmp vorbis_player_LBB0_71
vorbis_player_LBB0_100:
        lea eax, [rdx - 160]
        cmp eax, 55
        ja vorbis_player_LBB0_106
        call rewind_track
        jmp vorbis_player_LBB0_117
vorbis_player_LBB0_102:
        mov r14, qword[rbp - 48]
        test r14d, r14d
        push 13
        pop r13
        je vorbis_player_LBB0_108
vorbis_player_LBB0_103:
        mov rcx, qword[rbp - 64]
        shl r14d, cl
        add r14d, r14d
        mov rdi, r13
        push 61
        pop rsi
        lea rdx, [output]
        mov rcx, r14
        mov r8, qword[rbp - 72]
        call native_call
        cmp rax, r14
        jne vorbis_player_LBB0_105
        mov qword[position], rbx
        jmp vorbis_player_LBB0_46
vorbis_player_LBB0_105:
        mov byte[playing], 0
        lea rax, [vorbis_player_L_str_35]
        jmp vorbis_player_LBB0_45
vorbis_player_LBB0_106:
        lea eax, [rdx - 224]
        cmp eax, 111
        ja vorbis_player_LBB0_112
        xor eax, eax
        cmp dword[repeat_track], 0
        sete al
        mov dword[repeat_track], eax
        jmp vorbis_player_LBB0_117
vorbis_player_LBB0_108:
        test rsi, rsi
        je vorbis_player_LBB0_119
        cmp qword[rbp - 80], 0
        jne vorbis_player_LBB0_48
        cmp dword[repeat_track], 0
        je vorbis_player_LBB0_120
        xor edi, edi
        call seek
        jmp vorbis_player_LBB0_48
vorbis_player_LBB0_112:
        lea eax, [rdx - 344]
        cmp eax, 27
        ja vorbis_player_LBB0_114
        xor edi, edi
        jmp vorbis_player_LBB0_116
vorbis_player_LBB0_114:
        add edx, -420
        cmp edx, 27
        ja vorbis_player_LBB0_117
        push 1
        pop rdi
vorbis_player_LBB0_116:
        call volume
vorbis_player_LBB0_117:
        test bl, 8
        je vorbis_player_LBB0_5
        mov rdi, r13
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        shr rax, 63
        mov edi, eax
        call volume
        jmp vorbis_player_LBB0_5
vorbis_player_LBB0_119:
        lea rdi, [vorbis_player_L_str_33]
        call unload
        jmp vorbis_player_LBB0_48
vorbis_player_LBB0_120:
        mov byte[playing], 0
        lea rax, [vorbis_player_L_str_34]
        jmp vorbis_player_LBB0_45
vorbis_player_LBB0_121:
        lea rdi, [vorbis_player_L_str_2]
        call unload
        mov rdx, qword[vorbis_lib]
        test rdx, rdx
        jle vorbis_player_LBB0_123
        push 10
        pop rdi
        push 25
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
vorbis_player_LBB0_123:
        mov rdx, qword[library]
        test rdx, rdx
        jle vorbis_player_LBB0_125
        push 10
        pop rdi
        push 25
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
vorbis_player_LBB0_125:
        xor eax, eax
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
open_track:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 344
        mov rbx, rdi
        lea rdi, [vorbis_player_L_str_1]
        call unload
        and dword[hz], 0
        and dword[valid], 0
        and qword[total], 0
        and qword[first], 0
        and qword[position], 0
        mov al, byte[rbx]
        xor ecx, ecx
        cmp al, 34
        sete cl
        add rcx, rbx
        xor edx, edx
        xor al, 34
        lea rsi, [name]
vorbis_player_LBB1_1:
        mov dil, byte[rcx + rdx]
        mov r8d, edi
        xor r8b, 34
        or r8b, al
        sete r8b
        test dil, dil
        je vorbis_player_LBB1_5
        cmp rdx, 4094
        ja vorbis_player_LBB1_5
        test r8b, r8b
        jne vorbis_player_LBB1_5
        mov byte[rdx + rsi], dil
        inc rdx
        jmp vorbis_player_LBB1_1
vorbis_player_LBB1_5:
        mov byte[rdx + rsi], 0
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[source], rax
        test rax, rax
        js vorbis_player_LBB1_18
        and dword[source+24], 0
        and qword[source+16], 0
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov qword[source+8], rax
        test rax, rax
        jle vorbis_player_LBB1_17
        lea rdi, [source]
        xor esi, esi
        xor edx, edx
        call seek_file
        test eax, eax
        je vorbis_player_LBB1_17
        lea rdi, [source]
        lea rsi, [rbp - 80]
        push 27
        pop rdx
        call read_file
        lea rbx, [vorbis_player_L_str_8]
        cmp rax, 27
        jne vorbis_player_LBB1_57
        lea rsi, [vorbis_player_L_str_7]
        lea r14, [rbp - 80]
        push 4
        pop rdx
        mov rdi, r14
        call different
        test eax, eax
        sete al
        cmp byte[r14 + 4], 0
        sete cl
        and cl, al
        cmp byte[r14 + 5], 2
        sete dl
        mov al, byte[r14 + 26]
        test al, al
        setne sil
        and sil, dl
        and sil, cl
        cmp sil, 1
        jne vorbis_player_LBB1_57
        movzx edx, al
        lea rdi, [source]
        lea rsi, [rbp - 384]
        call read_file
        movzx ecx, byte[rbp - 54]
        cmp rax, rcx
        jne vorbis_player_LBB1_57
        cmp byte[rbp - 384], 7
        jb vorbis_player_LBB1_57
        lea rdi, [source]
        lea rsi, [rbp - 51]
        push 7
        pop rdx
        call read_file
        cmp rax, 7
        jne vorbis_player_LBB1_57
        lea r14, [source]
        mov rdi, r14
        xor esi, esi
        call file_seek
        test eax, eax
        je vorbis_player_LBB1_57
        lea rsi, [vorbis_player_L_str_9]
        lea rdi, [rbp - 51]
        push 5
        pop rdx
        call different
        test eax, eax
        je vorbis_player_LBB1_20
        lea rsi, [vorbis_player_L_str_10]
        lea rdi, [rbp - 51]
        push 7
        pop rdx
        call different
        test eax, eax
        je vorbis_player_LBB1_27
        lea rbx, [vorbis_player_L_str_11]
        jmp vorbis_player_LBB1_57
vorbis_player_LBB1_17:
        lea rdi, [vorbis_player_L_str_4]
        jmp vorbis_player_LBB1_19
vorbis_player_LBB1_18:
        lea rdi, [vorbis_player_L_str_3]
vorbis_player_LBB1_19:
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp unload
vorbis_player_LBB1_20:
        cmp qword[library], 0
        jle vorbis_player_LBB1_29
        mov r8, qword[open_stream]
vorbis_player_LBB1_22:
        lea rdi, [read_file]
        lea rsi, [seek_file]
        lea rdx, [source]
        xor ecx, ecx
        call r8
        mov qword[track], rax
        test rax, rax
        je vorbis_player_LBB1_41
        movzx edx, byte[rax + 52]
        mov dword[channels], edx
        movzx ecx, byte[rax + 53]
        mov dword[bits], ecx
        mov ecx, dword[rax + 48]
        mov dword[hz], ecx
        mov rax, qword[rax + 56]
        mov qword[total], rax
vorbis_player_LBB1_24:
        add edx, -9
        cmp edx, -8
        jb vorbis_player_LBB1_42
        add ecx, -655351
        cmp ecx, -655351
        jbe vorbis_player_LBB1_42
        mov al, 1
        mov byte[playing], al
        lea rcx, [vorbis_player_L_str_6]
        mov qword[status], rcx
        mov byte[dirty], al
        jmp vorbis_player_LBB1_59
vorbis_player_LBB1_27:
        cmp qword[source+8], 2147483647
        jle vorbis_player_LBB1_35
        lea rbx, [vorbis_player_L_str_12]
        jmp vorbis_player_LBB1_57
vorbis_player_LBB1_29:
        lea rdx, [vorbis_player_L_str_17]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[library], rax
        lea rbx, [vorbis_player_L_str]
        test rax, rax
        jle vorbis_player_LBB1_57
        lea rcx, [vorbis_player_L_str_18]
        push 10
        pop r15
        push 29
        pop r12
        mov rdi, r15
        mov rsi, r12
        mov rdx, rax
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov rdx, qword[library]
        lea rcx, [vorbis_player_L_str_19]
        mov rdi, r15
        mov rsi, r12
        xor r8d, r8d
        call native_call
        test r14, r14
        jle vorbis_player_LBB1_34
        cmp dword[r14], 65537
        setne cl
        test rax, rax
        setle dl
        or dl, cl
        jne vorbis_player_LBB1_34
        call rax
        cmp eax, 1
        jne vorbis_player_LBB1_34
        mov rdx, qword[library]
        lea rcx, [vorbis_player_L_str_20]
        push 10
        pop r14
        push 29
        pop r15
        mov rdi, r14
        mov rsi, r15
        xor r8d, r8d
        call native_call
        mov qword[open_stream], rax
        mov rdx, qword[library]
        lea rcx, [vorbis_player_L_str_21]
        mov rdi, r14
        mov rsi, r15
        xor r8d, r8d
        call native_call
        mov qword[close_stream], rax
        mov rdx, qword[library]
        lea rcx, [vorbis_player_L_str_22]
        mov rdi, r14
        mov rsi, r15
        xor r8d, r8d
        call native_call
        mov qword[decode], rax
        mov rdx, qword[library]
        lea rcx, [vorbis_player_L_str_23]
        mov rdi, r14
        mov rsi, r15
        xor r8d, r8d
        call native_call
        mov qword[seek_frame], rax
        mov r8, qword[open_stream]
        test r8, r8
        setg cl
        cmp qword[close_stream], 0
        setg dl
        and dl, cl
        cmp qword[decode], 0
        setg cl
        and cl, dl
        test rax, rax
        setg al
        test cl, al
        jne vorbis_player_LBB1_22
vorbis_player_LBB1_34:
        mov rdx, qword[library]
        push 10
        pop rdi
        push 25
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[library], 0
        jmp vorbis_player_LBB1_57
vorbis_player_LBB1_35:
        cmp qword[vorbis.0], 0
        je vorbis_player_LBB1_43
vorbis_player_LBB1_36:
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 8388608
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle vorbis_player_LBB1_54
        lea rcx, [rbp - 96]
        mov qword[rcx], rax
        mov qword[rcx + 8], 8388608
        mov qword[input], r14
        lea rdi, [input]
        lea rax, [read_file]
        mov qword[input+8], rax
        lea rax, [file_seek]
        mov qword[input+16], rax
        mov r8, qword[source+8]
        mov qword[input+24], r8
        xorps xmm0, xmm0
        movups dqword[input+32], xmm0
        and qword[input+48], 0
        lea rdx, [rbp - 44]
        and dword[rdx], 0
        xor esi, esi
        call qword[vorbis.0]
        mov qword[ogg], rax
        test rax, rax
        je vorbis_player_LBB1_56
        lea rbx, [rbp - 120]
        mov rdi, rbx
        mov rsi, rax
        call qword[vorbis.2]
        mov eax, dword[rbx]
        mov ecx, dword[rbx + 4]
        mov dword[channels], ecx
        mov dword[hz], eax
        and dword[bits], 0
        mov rdi, qword[ogg]
        call qword[vorbis.5]
        mov ecx, eax
        mov qword[total], rcx
        lea rbx, [vorbis_player_L_str_16]
        test eax, eax
        je vorbis_player_LBB1_57
        cmp dword[source+24], 0
        jne vorbis_player_LBB1_57
        mov edx, dword[channels]
        mov ecx, dword[hz]
        jmp vorbis_player_LBB1_24
vorbis_player_LBB1_41:
        lea rbx, [vorbis_player_L_str_24]
        jmp vorbis_player_LBB1_57
vorbis_player_LBB1_42:
        lea rdi, [vorbis_player_L_str_5]
        jmp vorbis_player_LBB1_58
vorbis_player_LBB1_43:
        lea rdx, [vorbis_player_L_str_25]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rbx, [vorbis_player_L_str_13]
        test rax, rax
        jle vorbis_player_LBB1_57
        lea rcx, [vorbis_player_L_str_18]
        push 10
        pop r13
        mov r15, rax
        push 29
        pop rsi
        mov rdi, r13
        mov rdx, rax
        xor r8d, r8d
        call native_call
        mov r12, rax
        lea rcx, [vorbis_player_L_str_19]
        mov rdi, r13
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        test r12, r12
        jle vorbis_player_LBB1_55
        cmp dword[r12], 65537
        setne cl
        test rax, rax
        setle dl
        or dl, cl
        jne vorbis_player_LBB1_55
        call rax
        cmp eax, 1
        jne vorbis_player_LBB1_55
        lea rcx, [vorbis_player_L_str_26]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        mov qword[vorbis.0], rax
        test rax, rax
        jle vorbis_player_LBB1_55
        lea rcx, [vorbis_player_L_str_21]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        mov qword[vorbis.1], rax
        test rax, rax
        jle vorbis_player_LBB1_55
        lea rcx, [vorbis_player_L_str_27]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        mov qword[vorbis.2], rax
        test rax, rax
        jle vorbis_player_LBB1_55
        lea rcx, [vorbis_player_L_str_28]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        mov qword[vorbis.3], rax
        test rax, rax
        jle vorbis_player_LBB1_55
        lea rcx, [vorbis_player_L_str_29]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        mov qword[vorbis.4], rax
        test rax, rax
        jle vorbis_player_LBB1_55
        lea rcx, [vorbis_player_L_str_30]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        mov qword[vorbis.5], rax
        test rax, rax
        jle vorbis_player_LBB1_55
        mov qword[vorbis_lib], r15
        jmp vorbis_player_LBB1_36
vorbis_player_LBB1_54:
        lea rbx, [vorbis_player_L_str_14]
        jmp vorbis_player_LBB1_57
vorbis_player_LBB1_55:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[vorbis.0], 0
        jmp vorbis_player_LBB1_57
vorbis_player_LBB1_56:
        push 13
        pop rdi
        push 57
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp dword[rbp - 44], 3
        lea rax, [vorbis_player_L_str_14]
        lea rbx, [vorbis_player_L_str_15]
        cmove rbx, rax
vorbis_player_LBB1_57:
        mov rdi, rbx
vorbis_player_LBB1_58:
        call unload
vorbis_player_LBB1_59:
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
volume:
        push rbp
        mov rbp, rsp
        xor edx, edx
        cmp edi, 1
        adc rdx, 2
        push 13
        pop rdi
        push 80
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
unload:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        cmp qword[ogg], 0
        je vorbis_player_LBB3_2
        push 13
        pop r14
        push 81
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, qword[ogg]
        call qword[vorbis.1]
        and qword[ogg], 0
        push 57
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
vorbis_player_LBB3_2:
        cmp qword[track], 0
        je vorbis_player_LBB3_4
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, qword[track]
        call qword[close_stream]
vorbis_player_LBB3_4:
        mov rsi, qword[source]
        test rsi, rsi
        js vorbis_player_LBB3_6
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
vorbis_player_LBB3_6:
        and qword[track], 0
        or qword[source], -1
        mov byte[playing], 0
        mov qword[status], rbx
        mov byte[dirty], 1
        pop rbx
        pop r14
        pop rbp
        ret
seek_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        xor ebx, ebx
        test edx, edx
        je vorbis_player_LBB4_1
        mov r15, qword[r14 + 16]
        jmp vorbis_player_LBB4_3
vorbis_player_LBB4_1:
        xor r15d, r15d
vorbis_player_LBB4_3:
        test esi, esi
        js vorbis_player_LBB4_7
        movsxd rax, esi
        add r15, rax
        cmp r15, qword[r14 + 8]
        jg vorbis_player_LBB4_7
        mov rsi, qword[r14]
        xor ebx, ebx
        push 7
        pop rdi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r15
        jne vorbis_player_LBB4_7
        mov qword[r14 + 16], r15
        push 1
        pop rbx
vorbis_player_LBB4_7:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
read_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdx
        mov r12, rsi
        mov r15, rdi
        xor ebx, ebx
        mov r13d, 16384
vorbis_player_LBB5_1:
        mov rcx, r14
        sub rcx, rbx
        jbe vorbis_player_LBB5_5
        mov rax, qword[r15 + 16]
        cmp rax, qword[r15 + 8]
        jge vorbis_player_LBB5_5
        cmp rcx, r13
        cmovae rcx, r13
        mov rsi, qword[r15]
        lea rdx, [r12 + rbx]
        push 5
        pop rdi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle vorbis_player_LBB5_4
        add qword[r15 + 16], rax
        add rbx, rax
        jmp vorbis_player_LBB5_1
vorbis_player_LBB5_4:
        mov dword[r15 + 24], 1
vorbis_player_LBB5_5:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
different:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor eax, eax
vorbis_player_LBB6_1:
        mov rdx, rax
        cmp rcx, rax
        je vorbis_player_LBB6_3
        movzx r8d, byte[rdi + rdx]
        movsx r9d, byte[rsi + rdx]
        lea rax, [rdx + 1]
        cmp r8d, r9d
        je vorbis_player_LBB6_1
vorbis_player_LBB6_3:
        xor eax, eax
        cmp rdx, rcx
        setb al
        pop rbp
        ret
file_seek:
        push rbp
        mov rbp, rsp
        xor edx, edx
        pop rbp
        jmp seek_file
channel:
        mov ecx, dword[channels]
        imul edi, ecx
        lea rdx, [samples]
        lea r10, [rdx + 2*rdi]
        mov eax, esi
        movsx eax, word[r10 + 2*rax]
        cmp rcx, 3
        jb vorbis_player_LBB8_9
        add eax, eax
        push 2
        pop r11
        cmp ecx, 4
        jne vorbis_player_LBB8_3
        mov r8d, r11d
        jmp vorbis_player_LBB8_4
vorbis_player_LBB8_3:
        movsx r8d, word[r10 + 4]
        add eax, r8d
        push 3
        pop r8
vorbis_player_LBB8_4:
        xor r9d, r9d
        cmp rcx, 5
        setne r9b
        add r9d, 3
        cmp rcx, 4
        cmove r9d, r11d
        cmp rcx, 7
        jne vorbis_player_LBB8_6
        movsx r9d, word[r10 + 8]
        add eax, r9d
        inc r8d
        push 5
        pop r9
vorbis_player_LBB8_6:
        push rbp
        mov rbp, rsp
        add r9d, esi
        lea rsi, [r9 + r9]
        lea rsi, [rsi + 2*rdi]
        add rdx, rsi
vorbis_player_LBB8_7:
        cmp r9, rcx
        jae vorbis_player_LBB8_8
        movsx esi, word[rdx]
        add eax, esi
        inc r8d
        add r9, 2
        add rdx, 4
        jmp vorbis_player_LBB8_7
vorbis_player_LBB8_8:
        cdq
        idiv r8d
        pop rbp
vorbis_player_LBB8_9:
        ret
seek:
        mov rcx, qword[ogg]
        xor eax, eax
        or rcx, qword[track]
        je vorbis_player_LBB9_8
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[total]
        dec rbx
        cmp rbx, rdi
        cmovae rbx, rdi
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, qword[ogg]
        test rdi, rdi
        je vorbis_player_LBB9_3
        mov esi, ebx
        call qword[vorbis.4]
        jmp vorbis_player_LBB9_4
vorbis_player_LBB9_3:
        mov rdi, qword[track]
        mov rsi, rbx
        call qword[seek_frame]
vorbis_player_LBB9_4:
        test eax, eax
        je vorbis_player_LBB9_5
        imul rax, rbx, 48000
        and dword[valid], 0
        mov qword[position], rax
        mov qword[first], rbx
        mov byte[dirty], 1
        push 1
        pop rax
        jmp vorbis_player_LBB9_7
vorbis_player_LBB9_5:
        lea rdi, [vorbis_player_L_str_36]
        call unload
        xor eax, eax
vorbis_player_LBB9_7:
        add rsp, 8
        pop rbx
        pop rbp
vorbis_player_LBB9_8:
        ret
rect:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        mov edi, esi
        imul rdi, rdi, 464
        lea r9, [frame]
vorbis_player_LBB10_1:
        mov r10, rax
        cmp esi, ecx
        jae vorbis_player_LBB10_5
        jmp vorbis_player_LBB10_2
vorbis_player_LBB10_4:
        lea r11d, [rdi + r10]
        mov dword[r9 + 4*r11], r8d
        inc r10
vorbis_player_LBB10_2:
        cmp r10, rdx
        jb vorbis_player_LBB10_4
        inc esi
        add rdi, 464
        jmp vorbis_player_LBB10_1
vorbis_player_LBB10_5:
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov ecx, edx
        mov byte[rbp - 1], 0
        push 10
        pop r8
        mov r9d, r8d
vorbis_player_LBB11_1:
        mov eax, ecx
        xor edx, edx
        div r8d
        or dl, 48
        mov r10d, r9d
        mov byte[rbp + r10 - 12], dl
        dec r9d
        cmp ecx, 9
        mov ecx, eax
        ja vorbis_player_LBB11_1
        lea rcx, [r10 + rbp]
        add rcx, -12
        mov edx, 15330802
        call draw_text
        add rsp, 16
        pop rbp
        ret
stamp:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov ecx, 3600
        mov rax, rsi
        xor edx, edx
        div rcx
        mov ecx, 1000
        xor edx, edx
        div rcx
        mov rcx, rdx
        push 60
        pop r8
        mov rax, rsi
        xor edx, edx
        div r8
        mov rsi, rdx
        xor edx, edx
        div r8
        mov r8, rdx
        mov r9w, 100
        mov eax, ecx
        xor edx, edx
        div r9w
        or al, 48
        lea r9, [rbp - 9]
        mov byte[r9 - 1], al
        mov r10w, 10
        mov eax, ecx
        xor edx, edx
        div r10w
        movzx eax, al
        mov r10b, 10
        div r10b
        movzx eax, ah
        or al, 48
        mov byte[r9], al
        or dl, 48
        mov byte[r9 + 1], dl
        mov al, 58
        mov byte[r9 + 5], al
        mov byte[r9 + 2], al
        movzx eax, r8b
        div r10b
        movzx edx, ah
        or al, 48
        mov byte[r9 + 3], al
        or dl, 48
        mov byte[r9 + 4], dl
        movzx eax, sil
        div r10b
        movzx edx, ah
        or al, 48
        mov byte[r9 + 6], al
        or dl, 48
        mov byte[r9 + 7], dl
        mov byte[r9 + 8], 0
        cmp rcx, 100
        lea rcx, [rbp - 10]
        cmovb rcx, r9
        push 86
        pop rsi
        mov edx, 15330802
        call draw_text
        add rsp, 16
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdx
        mov edx, esi
        mov r14d, edi
        push 116
        pop rsi
        push 24
        pop rcx
        mov r8d, 2505548
        call rect
        add r14d, 8
        push 120
        pop rsi
        mov edi, r14d
        mov edx, 15330802
        mov rcx, rbx
        pop rbx
        pop r14
        pop rbp
        jmp draw_text
browse:
        cmp qword[dialog_pid], 0
        je vorbis_player_LBB14_1
vorbis_player_LBB14_3:
        ret
vorbis_player_LBB14_1:
        push rbp
        mov rbp, rsp
        call open_file_dialog
        test rax, rax
        pop rbp
        jns vorbis_player_LBB14_3
        mov byte[playing], 0
        lea rax, [vorbis_player_L_str_51]
        mov qword[status], rax
        mov byte[dirty], 1
        ret
toggle:
        mov rax, qword[ogg]
        or rax, qword[track]
        je browse
        cmp byte[playing], 1
        jne vorbis_player_LBB15_3
        mov byte[playing], 0
        lea rax, [vorbis_player_L_str_52]
        mov qword[status], rax
        mov byte[dirty], 1
        ret
vorbis_player_LBB15_3:
        mov rcx, qword[total]
        test rcx, rcx
        je vorbis_player_LBB15_6
        mov rax, qword[position]
        mov esi, 48000
        xor edx, edx
        div rsi
        cmp rax, rcx
        jb vorbis_player_LBB15_6
        push rbp
        mov rbp, rsp
        xor edi, edi
        call seek
        test eax, eax
        pop rbp
        je vorbis_player_LBB15_7
vorbis_player_LBB15_6:
        mov al, 1
        mov byte[playing], al
        lea rcx, [vorbis_player_L_str_6]
        mov qword[status], rcx
        mov byte[dirty], al
vorbis_player_LBB15_7:
        ret
rewind_track:
        push rbp
        mov rbp, rsp
        xor edi, edi
        call seek
        test eax, eax
        je vorbis_player_LBB16_2
        mov byte[playing], 0
        lea rax, [vorbis_player_L_str_2]
        mov qword[status], rax
        mov byte[dirty], 1
vorbis_player_LBB16_2:
        pop rbp
        ret
vorbis_player_L_str:
        db 68,82,95,70,76,65,67,46,75,54,52,32,117,110,97,118,97,105,108,97,98,108,101,0
vorbis_player_L_str_1:
        db 79,112,101,110,32,97,110,32,79,103,103,32,102,105,108,101,0
vorbis_player_L_str_2:
        db 83,116,111,112,112,101,100,0
vorbis_player_L_str_3:
        db 70,105,108,101,32,110,111,116,32,102,111,117,110,100,0
vorbis_player_L_str_4:
        db 67,97,110,110,111,116,32,114,101,97,100,32,102,105,108,101,0
vorbis_player_L_str_5:
        db 85,110,115,117,112,112,111,114,116,101,100,32,102,111,114,109,97,116,0
vorbis_player_L_str_6:
        db 80,108,97,121,105,110,103,0
vorbis_player_L_str_7:
        db 79,103,103,83,0
vorbis_player_L_str_8:
        db 73,110,118,97,108,105,100,32,79,103,103,0
vorbis_player_L_str_9:
        db 127,70,76,65,67,0
vorbis_player_L_str_10:
        db 1,118,111,114,98,105,115,0
vorbis_player_L_str_11:
        db 85,110,115,117,112,112,111,114,116,101,100,32,79,103,103,0
vorbis_player_L_str_12:
        db 79,103,103,32,116,111,111,32,108,97,114,103,101,0
vorbis_player_L_str_13:
        db 83,84,66,95,86,79,82,66,73,83,32,117,110,97,118,97,105,108,97,98,108,101,0
vorbis_player_L_str_14:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,0
vorbis_player_L_str_15:
        db 73,110,118,97,108,105,100,32,86,111,114,98,105,115,0
vorbis_player_L_str_16:
        db 84,114,117,110,99,97,116,101,100,32,79,103,103,0
vorbis_player_L_str_17:
        db 47,76,73,66,47,68,82,95,70,76,65,67,46,75,54,52,0
vorbis_player_L_str_18:
        db 118,101,114,115,105,111,110,0
vorbis_player_L_str_19:
        db 108,105,98,95,105,110,105,116,0
vorbis_player_L_str_20:
        db 111,112,101,110,0
vorbis_player_L_str_21:
        db 99,108,111,115,101,0
vorbis_player_L_str_22:
        db 114,101,97,100,95,112,99,109,95,102,114,97,109,101,115,95,115,49,54,0
vorbis_player_L_str_23:
        db 115,101,101,107,95,116,111,95,112,99,109,95,102,114,97,109,101,0
vorbis_player_L_str_24:
        db 73,110,118,97,108,105,100,32,70,76,65,67,0
vorbis_player_L_str_25:
        db 47,76,73,66,47,83,84,66,95,86,79,82,66,73,83,46,75,54,52,0
vorbis_player_L_str_26:
        db 111,112,101,110,95,102,105,108,101,95,115,101,99,116,105,111,110,0
vorbis_player_L_str_27:
        db 103,101,116,95,105,110,102,111,0
vorbis_player_L_str_28:
        db 103,101,116,95,115,97,109,112,108,101,115,95,115,104,111,114,116,95,105,110,116,101,114,108,101,97,118,101,100,0
vorbis_player_L_str_29:
        db 115,101,101,107,0
vorbis_player_L_str_30:
        db 115,116,114,101,97,109,95,108,101,110,103,116,104,95,105,110,95,115,97,109,112,108,101,115,0
vorbis_player_L_str_31:
        db 80,67,77,32,98,117,115,121,0
vorbis_player_L_str_32:
        db 78,111,32,80,67,77,32,100,101,118,105,99,101,0
vorbis_player_L_str_33:
        db 78,111,32,97,117,100,105,111,32,102,114,97,109,101,115,0
vorbis_player_L_str_34:
        db 70,105,110,105,115,104,101,100,0
vorbis_player_L_str_35:
        db 80,67,77,32,119,114,105,116,101,32,102,97,105,108,101,100,0
vorbis_player_L_str_36:
        db 83,101,101,107,32,102,97,105,108,101,100,0
vorbis_player_L_str_37:
        db 79,103,103,32,80,108,97,121,101,114,0
vorbis_player_L_str_38:
        db 72,122,0
vorbis_player_L_str_39:
        db 86,111,114,98,105,115,0
vorbis_player_L_str_40:
        db 98,105,116,0
vorbis_player_L_str_41:
        db 99,104,97,110,110,101,108,115,0
vorbis_player_L_str_42:
        db 79,112,101,110,0
vorbis_player_L_str_43:
        db 80,97,117,115,101,0
vorbis_player_L_str_44:
        db 80,108,97,121,0
vorbis_player_L_str_45:
        db 83,116,111,112,0
vorbis_player_L_str_46:
        db 82,101,112,101,97,116,32,111,110,0
vorbis_player_L_str_47:
        db 82,101,112,101,97,116,32,111,102,102,0
vorbis_player_L_str_48:
        db 45,0
vorbis_player_L_str_49:
        db 43,0
vorbis_player_L_str_50:
        db 70,51,32,79,112,101,110,32,32,32,83,112,97,99,101,32,80,97,117,115,101,32,32,32,76,101,102,116,47,82,105,103,104,116,32,83,101,101,107,32,32,32,82,32,82,101,112,101,97,116,0
vorbis_player_L_str_51:
        db 70,105,108,101,115,32,117,110,97,118,97,105,108,97,98,108,101,0
vorbis_player_L_str_52:
        db 80,97,117,115,101,100,0
virtual at player_bss
        align 8
source:
        rb 32
        align 4
playing:
        rb 1
        align 4
dirty:
        rb 1
        align 8
vorbis_lib:
        rb 8
        align 8
library:
        rb 8
        align 8
status:
        rb 8
        align 4
hz:
        rb 4
        align 4
valid:
        rb 4
        align 8
total:
        rb 8
        align 8
first:
        rb 8
        align 8
position:
        rb 8
        align 16
name:
        rb 4096
        align 4
channels:
        rb 4
        align 8
input:
        rb 16440
        align 8
vorbis.0:
        rb 8
        align 8
vorbis.1:
        rb 8
        align 8
vorbis.2:
        rb 8
        align 8
vorbis.3:
        rb 8
        align 8
vorbis.4:
        rb 8
        align 8
vorbis.5:
        rb 8
        align 8
ogg:
        rb 8
        align 4
bits:
        rb 4
        align 8
open_stream:
        rb 8
        align 8
close_stream:
        rb 8
        align 8
decode:
        rb 8
        align 8
seek_frame:
        rb 8
        align 8
track:
        rb 8
        align 16
output:
        rb 4096
        align 4
repeat_track:
        rb 4
        align 16
samples:
        rb 32784
assert $ - player_bss <= 262144
end virtual
