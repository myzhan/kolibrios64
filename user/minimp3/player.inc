; Generated native x86-64 assembly.
player_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov qword[rbp - 56], rdi
        or qword[source.0], -1
        lea rdx, [minimp3_player_L_str_3]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[library], rax
        test rax, rax
        jle minimp3_player_LBB0_5
        lea rcx, [minimp3_player_L_str_4]
        push 10
        pop r13
        push 29
        pop rbx
        mov rdi, r13
        mov rsi, rbx
        mov rdx, rax
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov rdx, qword[library]
        lea rcx, [minimp3_player_L_str_5]
        mov rdi, r13
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        mov r15, rax
        mov rdx, qword[library]
        lea rcx, [minimp3_player_L_str_6]
        mov rdi, r13
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov rdx, qword[library]
        lea rcx, [minimp3_player_L_str_7]
        mov rdi, r13
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        mov qword[mp3_init], rax
        mov rdx, qword[library]
        lea rcx, [minimp3_player_L_str_8]
        mov rdi, r13
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        test r14, r14
        setg cl
        test r15, r15
        setg dl
        and dl, cl
        test r12, r12
        setg cl
        cmp qword[mp3_init], 0
        mov qword[mp3_decode], rax
        setg sil
        and sil, cl
        and sil, dl
        test rax, rax
        setg al
        and al, sil
        cmp al, 1
        jne minimp3_player_LBB0_5
        call r14
        cmp eax, 1
        jne minimp3_player_LBB0_5
        call r15
        cmp eax, 1
        jne minimp3_player_LBB0_5
        call r12
        test eax, eax
        je minimp3_player_LBB0_132
minimp3_player_LBB0_5:
        mov byte[playing], 0
        lea rax, [minimp3_player_L_str]
        mov qword[status], rax
        mov byte[dirty], 1
        mov r12b, 1
minimp3_player_LBB0_6:
        push 13
        pop r13
        mov dword[rbp - 44], r12d
minimp3_player_LBB0_7:
        cmp qword[dialog_pid], 0
        je minimp3_player_LBB0_10
        call picked_file
        test rax, rax
        je minimp3_player_LBB0_10
        mov rdi, rax
        call open_track
minimp3_player_LBB0_10:
        cmp byte[playing], 1
        jne minimp3_player_LBB0_57
        mov rdi, r13
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js minimp3_player_LBB0_52
        cmp rax, 1
        ja minimp3_player_LBB0_57
        mov qword[rbp - 120], rax
        xor eax, eax
        cmp dword[channels], 2
        setae al
        mov qword[rbp - 72], rax
        inc rax
        mov qword[rbp - 56], rax
        mov r15, qword[position]
        xor ecx, ecx
minimp3_player_LBB0_14:
        cmp ecx, 1024
        lea rbx, [compressed]
        je minimp3_player_LBB0_109
        mov qword[rbp - 64], rcx
        mov rsi, qword[total]
        mov qword[rbp - 80], r15
        mov rax, r15
        xor edx, edx
        mov ecx, 48000
        div rcx
        mov qword[rbp - 136], rdx
        lea rcx, [rsi - 1]
        cmp rcx, rax
        jb minimp3_player_LBB0_108
        mov r14, rax
        inc rax
        mov qword[rbp - 128], rax
        mov eax, dword[valid]
minimp3_player_LBB0_17:
        mov rcx, qword[first]
        mov edx, eax
        add rdx, rcx
        cmp qword[rbp - 128], rdx
        jb minimp3_player_LBB0_44
        xor r15d, r15d
        test eax, eax
        setne dl
        je minimp3_player_LBB0_22
        mov esi, dword[channels]
        dec eax
        add rcx, rax
        mov qword[first], rcx
        imul eax, esi
        lea rcx, [rsi + rsi]
        xor edi, edi
        lea r9, [samples]
minimp3_player_LBB0_20:
        cmp rcx, rdi
        je minimp3_player_LBB0_23
        mov r8d, eax
        movzx r8d, word[r9 + 2*r8]
        mov word[rdi + r9], r8w
        add rdi, 2
        inc eax
        jmp minimp3_player_LBB0_20
minimp3_player_LBB0_22:
        xor esi, esi
        lea r9, [samples]
minimp3_player_LBB0_23:
        mov r15b, dl
        lea r12, [r9 + 2*rsi]
minimp3_player_LBB0_24:
        xor r13d, r13d
        cmp qword[left], 0
        je minimp3_player_LBB0_40
        call refill
        test eax, eax
        je minimp3_player_LBB0_39
        xorps xmm0, xmm0
        movaps dqword[rbp - 112], xmm0
        and qword[rbp - 96], 0
        mov esi, dword[start]
        mov edx, dword[limit]
        sub edx, esi
        add rsi, rbx
        lea rdi, [decoder]
        mov rcx, r12
        lea r8, [rbp - 112]
        call qword[mp3_decode]
        mov edx, dword[rbp - 112]
        test edx, edx
        jle minimp3_player_LBB0_39
        mov ecx, dword[limit]
        mov esi, dword[start]
        sub ecx, esi
        cmp edx, ecx
        ja minimp3_player_LBB0_39
        cmp dword[rbp - 108], 0
        jne minimp3_player_LBB0_39
        cmp dword[rbp - 96], 3
        jne minimp3_player_LBB0_39
        mov ecx, dword[rbp - 104]
        cmp ecx, dword[channels]
        jne minimp3_player_LBB0_39
        mov edi, dword[rbp - 100]
        cmp edi, dword[hz]
        jne minimp3_player_LBB0_39
        add esi, edx
        mov dword[start], esi
        mov edx, dword[skip]
        mov esi, dword[frame_samples]
        mov edi, edx
        sub edi, esi
        jb minimp3_player_LBB0_34
        mov dword[skip], edi
        jmp minimp3_player_LBB0_24
minimp3_player_LBB0_34:
        cmp eax, esi
        jne minimp3_player_LBB0_39
        sub eax, edx
        mov rsi, qword[left]
        cmp rsi, rax
        mov r13, rax
        cmovb r13, rsi
        test edx, edx
        je minimp3_player_LBB0_43
        imul edx, ecx
        imul ecx, r13d
        xor eax, eax
minimp3_player_LBB0_37:
        cmp rcx, rax
        je minimp3_player_LBB0_42
        lea edi, [rdx + rax]
        movzx edi, word[r12 + 2*rdi]
        mov word[r12 + 2*rax], di
        inc rax
        jmp minimp3_player_LBB0_37
minimp3_player_LBB0_39:
        cmp qword[left], 0
        jne minimp3_player_LBB0_55
minimp3_player_LBB0_40:
        add r15d, r13d
        mov dword[valid], r15d
        cmp byte[source.3], 0
        jne minimp3_player_LBB0_56
        mov eax, r15d
        test r13d, r13d
        jne minimp3_player_LBB0_17
        jmp minimp3_player_LBB0_45
minimp3_player_LBB0_42:
        and dword[skip], 0
minimp3_player_LBB0_43:
        sub rsi, r13
        mov qword[left], rsi
        jmp minimp3_player_LBB0_40
minimp3_player_LBB0_44:
        mov r15d, eax
        mov rax, r14
        jmp minimp3_player_LBB0_48
minimp3_player_LBB0_45:
        mov rax, qword[total]
        mov rcx, qword[first]
        mov esi, r15d
        add rsi, rcx
        test rax, rax
        je minimp3_player_LBB0_47
        cmp rsi, rax
        jne minimp3_player_LBB0_56
minimp3_player_LBB0_47:
        mov qword[total], rsi
        mov rax, r14
        cmp r14, rsi
        jae minimp3_player_LBB0_108
minimp3_player_LBB0_48:
        sub eax, ecx
        lea r12d, [rax + 1]
        cmp r12d, r15d
        mov r14, rax
        cmovae r12d, eax
        mov rbx, qword[rbp - 64]
        mov rcx, qword[rbp - 72]
        shl ebx, cl
        add rbx, rbx
        xor r13d, r13d
minimp3_player_LBB0_49:
        cmp qword[rbp - 56], r13
        je minimp3_player_LBB0_51
        mov edi, r14d
        mov esi, r13d
        call channel
        mov r15d, eax
        mov edi, r12d
        mov esi, r13d
        call channel
        sub eax, r15d
        cdqe
        imul rax, qword[rbp - 136]
        cqo
        mov ecx, 48000
        idiv rcx
        add eax, r15d
        lea rcx, [rbx + 2*r13]
        lea rdx, [output]
        mov word[rdx + rcx], ax
        inc r13
        jmp minimp3_player_LBB0_49
minimp3_player_LBB0_51:
        mov rcx, qword[rbp - 64]
        inc ecx
        mov eax, dword[hz]
        mov r15, qword[rbp - 80]
        add r15, rax
        mov r12d, dword[rbp - 44]
        push 13
        pop r13
        jmp minimp3_player_LBB0_14
minimp3_player_LBB0_52:
        cmp rax, -12
        lea rax, [minimp3_player_L_str_30]
        lea rcx, [minimp3_player_L_str_29]
        cmove rax, rcx
        mov byte[playing], 0
minimp3_player_LBB0_53:
        mov qword[status], rax
minimp3_player_LBB0_54:
        mov byte[dirty], 1
        jmp minimp3_player_LBB0_58
minimp3_player_LBB0_55:
        mov byte[source.3], 1
        mov dword[valid], r15d
minimp3_player_LBB0_56:
        lea rdi, [minimp3_player_L_str_15]
        call unload
        mov r12d, dword[rbp - 44]
        push 13
        pop r13
minimp3_player_LBB0_57:
        cmp byte[dirty], 0
        je minimp3_player_LBB0_74
minimp3_player_LBB0_58:
        xor edi, edi
        xor esi, esi
        mov edx, 464
        mov ecx, 180
        mov r8d, 1582386
        call rect
        lea rax, [name+1]
        lea rcx, [name]
minimp3_player_LBB0_59:
        movzx edx, byte[rax - 1]
        cmp edx, 47
        je minimp3_player_LBB0_61
        test edx, edx
        jne minimp3_player_LBB0_62
        jmp minimp3_player_LBB0_63
minimp3_player_LBB0_61:
        mov rcx, rax
minimp3_player_LBB0_62:
        inc rax
        jmp minimp3_player_LBB0_59
minimp3_player_LBB0_63:
        cmp byte[rcx], 0
        lea rax, [minimp3_player_L_str_34]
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
        cmp byte[mp3_active], 0
        je minimp3_player_LBB0_65
        mov edx, dword[hz]
        mov edi, 202
        mov esi, ebx
        call number
        mov edi, 258
        mov esi, ebx
        mov edx, 15330802
        lea rcx, [minimp3_player_L_str_35]
        call draw_text
        mov edi, 290
        mov esi, ebx
        mov edx, 15330802
        lea rcx, [minimp3_player_L_str_36]
        call draw_text
        mov edx, dword[channels]
        mov edi, 349
        mov esi, ebx
        call number
        mov edi, 360
        mov esi, ebx
        mov edx, 15330802
        lea rcx, [minimp3_player_L_str_37]
        call draw_text
        mov r15b, byte[mp3_active]
        jmp minimp3_player_LBB0_66
minimp3_player_LBB0_65:
        xor r15d, r15d
minimp3_player_LBB0_66:
        push 16
        pop rdi
        push 68
        pop rsi
        mov edx, 432
        push 10
        pop rcx
        mov r8d, 2505548
        call rect
        mov rbx, qword[total]
        test rbx, rbx
        setne al
        and al, r15b
        cmp al, 1
        jne minimp3_player_LBB0_70
        mov rax, qword[position]
        xor edx, edx
        mov ecx, 48000
        div rcx
        mov edx, 432
        cmp rax, rbx
        jae minimp3_player_LBB0_69
        imul rax, rax, 432
        xor edx, edx
        div rbx
        mov rdx, rax
minimp3_player_LBB0_69:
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
        cmp byte[mp3_active], 0
        mov esi, 0
        jne minimp3_player_LBB0_71
        jmp minimp3_player_LBB0_73
minimp3_player_LBB0_70:
        test r15b, 1
        je minimp3_player_LBB0_72
minimp3_player_LBB0_71:
        mov rax, qword[position]
        xor edx, edx
        mov ecx, 48000
        div rcx
        mov ecx, dword[hz]
        xor edx, edx
        div rcx
        mov rsi, rax
        jmp minimp3_player_LBB0_73
minimp3_player_LBB0_72:
        xor esi, esi
minimp3_player_LBB0_73:
        push 16
        pop rbx
        mov edi, ebx
        call stamp
        mov edi, ebx
        push 56
        pop r15
        mov esi, r15d
        lea rdx, [minimp3_player_L_str_38]
        call button
        cmp byte[playing], 0
        lea rdx, [minimp3_player_L_str_40]
        lea rax, [minimp3_player_L_str_39]
        cmovne rdx, rax
        push 80
        pop rdi
        push 72
        pop rsi
        call button
        mov edi, 160
        mov esi, r15d
        lea rdx, [minimp3_player_L_str_41]
        call button
        cmp dword[repeat_track], 0
        lea rdx, [minimp3_player_L_str_42]
        lea rax, [minimp3_player_L_str_43]
        cmove rdx, rax
        mov edi, 224
        push 112
        pop rsi
        call button
        mov edi, 344
        push 28
        pop r15
        mov esi, r15d
        lea rdx, [minimp3_player_L_str_44]
        call button
        mov edi, 420
        mov esi, r15d
        lea rdx, [minimp3_player_L_str_45]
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
        lea rcx, [minimp3_player_L_str_46]
        call draw_text
        mov edi, 464
        mov esi, 180
        call present
        mov byte[dirty], 0
minimp3_player_LBB0_74:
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
        js minimp3_player_LBB0_129
        je minimp3_player_LBB0_7
        mov rbx, rax
        mov byte[dirty], 1
        test bl, 1
        je minimp3_player_LBB0_79
        call key_event
        mov ecx, eax
        shr ecx, 8
        cmp ecx, 1
        je minimp3_player_LBB0_129
        test r12b, r12b
        je minimp3_player_LBB0_83
minimp3_player_LBB0_79:
        test bl, 2
        je minimp3_player_LBB0_126
        call click_event
        test r12b, r12b
        jne minimp3_player_LBB0_126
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
        jne minimp3_player_LBB0_92
        mov eax, esi
        imul rcx, rax
        mov rax, rcx
        xor edx, edx
        mov ecx, 432
        div rcx
        mov rdi, rax
        call seek
        jmp minimp3_player_LBB0_126
minimp3_player_LBB0_83:
        mov rax, qword[position]
        xor edx, edx
        mov esi, 48000
        div rsi
        cmp cl, 19
        je minimp3_player_LBB0_107
        movzx ecx, cl
        cmp ecx, 31
        je minimp3_player_LBB0_102
        cmp ecx, 57
        je minimp3_player_LBB0_106
        cmp ecx, 61
        je minimp3_player_LBB0_105
        cmp ecx, 72
        je minimp3_player_LBB0_97
        imul edx, dword[hz], 5
        cmp ecx, 75
        je minimp3_player_LBB0_101
        cmp ecx, 77
        je minimp3_player_LBB0_98
        cmp ecx, 80
        je minimp3_player_LBB0_103
        cmp ecx, 1
        jne minimp3_player_LBB0_79
        jmp minimp3_player_LBB0_129
minimp3_player_LBB0_92:
        add eax, -140
        cmp eax, -24
        jb minimp3_player_LBB0_126
        cmp esi, 55
        ja minimp3_player_LBB0_95
        call browse
        jmp minimp3_player_LBB0_126
minimp3_player_LBB0_95:
        lea eax, [rdx - 80]
        cmp eax, 71
        ja minimp3_player_LBB0_111
        call toggle
        jmp minimp3_player_LBB0_126
minimp3_player_LBB0_97:
        push 1
        pop rdi
        jmp minimp3_player_LBB0_104
minimp3_player_LBB0_98:
        cmp qword[total], 0
        je minimp3_player_LBB0_79
        add rax, rdx
        mov rdi, rax
        jmp minimp3_player_LBB0_100
minimp3_player_LBB0_101:
        sub rax, rdx
        mov edi, 0
        cmovae rdi, rax
minimp3_player_LBB0_100:
        call seek
        jmp minimp3_player_LBB0_79
minimp3_player_LBB0_102:
        call rewind_track
        jmp minimp3_player_LBB0_79
minimp3_player_LBB0_103:
        xor edi, edi
minimp3_player_LBB0_104:
        call volume
        jmp minimp3_player_LBB0_79
minimp3_player_LBB0_105:
        call browse
        jmp minimp3_player_LBB0_79
minimp3_player_LBB0_106:
        call toggle
        jmp minimp3_player_LBB0_79
minimp3_player_LBB0_107:
        xor eax, eax
        cmp dword[repeat_track], 0
        sete al
        mov dword[repeat_track], eax
        jmp minimp3_player_LBB0_79
minimp3_player_LBB0_108:
        mov rcx, qword[rbp - 64]
        test ecx, ecx
        mov r12d, dword[rbp - 44]
        push 13
        pop r13
        mov r15, qword[rbp - 80]
        je minimp3_player_LBB0_116
minimp3_player_LBB0_109:
        mov rbx, rcx
        mov rcx, qword[rbp - 72]
        shl ebx, cl
        add ebx, ebx
        mov rdi, r13
        push 61
        pop rsi
        lea rdx, [output]
        mov rcx, rbx
        mov r8, qword[rbp - 56]
        call native_call
        cmp rax, rbx
        jne minimp3_player_LBB0_113
        mov qword[position], r15
        jmp minimp3_player_LBB0_54
minimp3_player_LBB0_111:
        lea eax, [rdx - 160]
        cmp eax, 55
        ja minimp3_player_LBB0_114
        call rewind_track
        jmp minimp3_player_LBB0_126
minimp3_player_LBB0_113:
        mov byte[playing], 0
        lea rax, [minimp3_player_L_str_33]
        jmp minimp3_player_LBB0_53
minimp3_player_LBB0_114:
        lea eax, [rdx - 224]
        cmp eax, 111
        ja minimp3_player_LBB0_120
        xor eax, eax
        cmp dword[repeat_track], 0
        sete al
        mov dword[repeat_track], eax
        jmp minimp3_player_LBB0_126
minimp3_player_LBB0_116:
        test rsi, rsi
        je minimp3_player_LBB0_122
        cmp qword[rbp - 120], 0
        jne minimp3_player_LBB0_57
        cmp dword[repeat_track], 0
        je minimp3_player_LBB0_128
        xor edi, edi
        call seek
        jmp minimp3_player_LBB0_57
minimp3_player_LBB0_120:
        lea eax, [rdx - 344]
        cmp eax, 27
        ja minimp3_player_LBB0_123
        xor edi, edi
        jmp minimp3_player_LBB0_125
minimp3_player_LBB0_122:
        lea rdi, [minimp3_player_L_str_31]
        call unload
        jmp minimp3_player_LBB0_57
minimp3_player_LBB0_123:
        add edx, -420
        cmp edx, 27
        ja minimp3_player_LBB0_126
        push 1
        pop rdi
minimp3_player_LBB0_125:
        call volume
minimp3_player_LBB0_126:
        test bl, 8
        je minimp3_player_LBB0_7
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
        jmp minimp3_player_LBB0_7
minimp3_player_LBB0_128:
        mov byte[playing], 0
        lea rax, [minimp3_player_L_str_32]
        jmp minimp3_player_LBB0_53
minimp3_player_LBB0_129:
        lea rdi, [minimp3_player_L_str_2]
        call unload
        mov rdx, qword[library]
        test rdx, rdx
        jle minimp3_player_LBB0_131
        push 10
        pop rdi
        push 25
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
minimp3_player_LBB0_131:
        xor eax, eax
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
minimp3_player_LBB0_132:
        mov rdi, qword[rbp - 56]
        test rdi, rdi
        je minimp3_player_LBB0_135
        cmp byte[rdi], 0
        je minimp3_player_LBB0_135
        call open_track
        jmp minimp3_player_LBB0_136
minimp3_player_LBB0_135:
        mov byte[playing], 0
        lea rax, [minimp3_player_L_str_1]
        mov qword[status], rax
        mov byte[dirty], 1
minimp3_player_LBB0_136:
        xor r12d, r12d
        jmp minimp3_player_LBB0_6
open_track:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rbx, rdi
        lea rdi, [minimp3_player_L_str_1]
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
minimp3_player_LBB1_1:
        mov dil, byte[rcx + rdx]
        mov r8d, edi
        xor r8b, 34
        or r8b, al
        sete r8b
        test dil, dil
        je minimp3_player_LBB1_5
        cmp rdx, 4094
        ja minimp3_player_LBB1_5
        test r8b, r8b
        jne minimp3_player_LBB1_5
        mov byte[rdx + rsi], dil
        inc rdx
        jmp minimp3_player_LBB1_1
minimp3_player_LBB1_5:
        mov byte[rdx + rsi], 0
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[source.0], rax
        test rax, rax
        js minimp3_player_LBB1_11
        mov byte[source.3], 0
        and qword[source.2], 0
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov qword[source.1], rax
        test rax, rax
        jle minimp3_player_LBB1_10
        xor edi, edi
        call seek_file
        test eax, eax
        je minimp3_player_LBB1_10
        mov rdi, qword[source.1]
        cmp rdi, 2147483647
        jle minimp3_player_LBB1_13
        lea rbx, [minimp3_player_L_str_13]
        jmp minimp3_player_LBB1_68
minimp3_player_LBB1_10:
        lea rdi, [minimp3_player_L_str_10]
        jmp minimp3_player_LBB1_12
minimp3_player_LBB1_11:
        lea rdi, [minimp3_player_L_str_9]
minimp3_player_LBB1_12:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp unload
minimp3_player_LBB1_13:
        mov qword[data_end], rdi
        cmp rdi, 128
        jl minimp3_player_LBB1_18
        add rdi, -128
        call mp3_position
        test eax, eax
        je minimp3_player_LBB1_67
        lea rdi, [rbp - 80]
        push 3
        pop rsi
        call read_file
        cmp rax, 3
        jne minimp3_player_LBB1_67
        lea rsi, [minimp3_player_L_str_21]
        lea rdi, [rbp - 80]
        call tag
        mov rdi, qword[data_end]
        test eax, eax
        je minimp3_player_LBB1_18
        add rdi, -128
        mov qword[data_end], rdi
minimp3_player_LBB1_18:
        cmp rdi, 32
        jl minimp3_player_LBB1_25
        add rdi, -32
        call mp3_position
        test eax, eax
        je minimp3_player_LBB1_67
        lea rdi, [rbp - 80]
        push 32
        pop rsi
        call read_file
        cmp rax, 32
        jne minimp3_player_LBB1_67
        lea rsi, [minimp3_player_L_str_22]
        lea rdi, [rbp - 80]
        call tag
        test eax, eax
        je minimp3_player_LBB1_25
        mov eax, dword[rbp - 68]
        cmp eax, 32
        jb minimp3_player_LBB1_67
        mov ecx, eax
        mov rax, qword[data_end]
        sub rax, rcx
        jl minimp3_player_LBB1_67
        mov qword[data_end], rax
minimp3_player_LBB1_25:
        xor ebx, ebx
        lea r14, [rbp - 80]
        push 10
        pop r15
        lea r12, [minimp3_player_L_str_23]
minimp3_player_LBB1_26:
        lea rcx, [rbx + 10]
        mov rax, qword[data_end]
        cmp rcx, rax
        jge minimp3_player_LBB1_35
        mov rdi, rbx
        call mp3_position
        test eax, eax
        je minimp3_player_LBB1_67
        mov rdi, r14
        mov rsi, r15
        call read_file
        cmp rax, 10
        jne minimp3_player_LBB1_67
        mov rdi, r14
        mov rsi, r12
        call tag
        test eax, eax
        je minimp3_player_LBB1_34
        mov al, byte[rbp - 77]
        lea ecx, [rax - 5]
        cmp cl, -3
        jb minimp3_player_LBB1_67
        movzx edi, byte[rbp - 74]
        movzx ecx, byte[rbp - 73]
        mov r8d, ecx
        or r8d, edi
        movzx edx, byte[rbp - 72]
        movzx esi, byte[rbp - 71]
        mov r9d, edx
        or r9d, esi
        or r9d, r8d
        cmp r9d, 127
        ja minimp3_player_LBB1_67
        shl edi, 21
        shl ecx, 14
        add ecx, edi
        shl edx, 7
        add edx, ecx
        lea ecx, [rsi + rdx]
        add ecx, 10
        add rbx, rcx
        cmp al, 4
        jne minimp3_player_LBB1_26
        lea rax, [rbx + 10]
        test byte[rbp - 75], 16
        cmovne rbx, rax
        jmp minimp3_player_LBB1_26
minimp3_player_LBB1_34:
        mov rax, qword[data_end]
minimp3_player_LBB1_35:
        cmp rbx, rax
        jge minimp3_player_LBB1_67
        mov rdi, rbx
        call mp3_position
        lea rbx, [minimp3_player_L_str_14]
        test eax, eax
        je minimp3_player_LBB1_68
        and dword[tail], 0
        and dword[lead], 0
        mov qword[rbp - 88], 0
minimp3_player_LBB1_38:
        call refill
        test eax, eax
        je minimp3_player_LBB1_73
        xorps xmm0, xmm0
        movaps dqword[rbp - 80], xmm0
        and qword[rbp - 64], 0
        mov r13d, dword[start]
        mov edx, dword[limit]
        sub edx, r13d
        lea rax, [compressed]
        add r13, rax
        lea rdi, [decoder]
        mov rsi, r13
        xor ecx, ecx
        lea r8, [rbp - 80]
        call qword[mp3_decode]
        test eax, eax
        je minimp3_player_LBB1_71
        mov r10d, dword[rbp - 80]
        test r10d, r10d
        jle minimp3_player_LBB1_71
        mov r15d, dword[limit]
        mov r8d, dword[start]
        mov ecx, r15d
        sub ecx, r8d
        cmp r10d, ecx
        ja minimp3_player_LBB1_71
        mov r12d, dword[rbp - 76]
        test r12d, r12d
        js minimp3_player_LBB1_71
        lea ecx, [r12 + 4]
        cmp ecx, r10d
        jg minimp3_player_LBB1_71
        cmp dword[rbp - 64], 3
        jne minimp3_player_LBB1_79
        mov ecx, dword[hz]
        test ecx, ecx
        je minimp3_player_LBB1_48
        cmp eax, dword[frame_samples]
        jne minimp3_player_LBB1_72
        mov edx, dword[rbp - 72]
        mov r9d, dword[rbp - 68]
        mov r14d, dword[channels]
        jmp minimp3_player_LBB1_50
minimp3_player_LBB1_48:
        mov r14d, dword[rbp - 72]
        mov r9d, dword[rbp - 68]
        mov dword[channels], r14d
        mov dword[hz], r9d
        mov dword[frame_samples], eax
        mov esi, r10d
        sub esi, r12d
        xor eax, eax
        cmp r14d, 1
        push 32
        pop rcx
        push 17
        pop rdx
        cmove ecx, edx
        setne al
        test byte[r13 + r12 + 1], 8
        lea eax, [8*rax + 9]
        cmovne eax, ecx
        lea ecx, [rax + 12]
        cmp ecx, esi
        jle minimp3_player_LBB1_58
        mov edx, r14d
        mov ecx, r9d
minimp3_player_LBB1_50:
        cmp edx, r14d
        jne minimp3_player_LBB1_72
        cmp r9d, ecx
        jne minimp3_player_LBB1_72
        mov rdx, qword[rbp - 88]
        test edx, edx
        je minimp3_player_LBB1_54
        test r12d, r12d
        jne minimp3_player_LBB1_80
minimp3_player_LBB1_54:
        cmp edx, 1048575
        ja minimp3_player_LBB1_81
        test dl, 31
        jne minimp3_player_LBB1_57
        mov eax, r8d
        sub eax, r15d
        add eax, r12d
        add eax, dword[source.2]
        mov ecx, edx
        shr ecx, 3
        lea rsi, [points]
        mov dword[rcx + rsi], eax
minimp3_player_LBB1_57:
        add r8d, r10d
        mov dword[start], r8d
        inc edx
        mov qword[rbp - 88], rdx
        jmp minimp3_player_LBB1_38
minimp3_player_LBB1_58:
        mov qword[rbp - 120], rcx
        mov dword[rbp - 96], esi
        add r13, r12
        mov eax, eax
        mov qword[rbp - 112], rax
        lea rdi, [rax + r13]
        add rdi, 4
        mov dword[rbp - 48], r10d
        mov qword[rbp - 104], rdi
        lea rsi, [minimp3_player_L_str_24]
        mov dword[rbp - 44], r8d
        mov dword[rbp - 92], r9d
        call tag
        mov r8d, dword[rbp - 44]
        mov r10d, dword[rbp - 48]
        test eax, eax
        jne minimp3_player_LBB1_60
        mov rdi, qword[rbp - 104]
        lea rsi, [minimp3_player_L_str_25]
        call tag
        mov r9d, dword[rbp - 92]
        mov r8d, dword[rbp - 44]
        mov r10d, dword[rbp - 48]
        mov edx, r14d
        mov ecx, r9d
        test eax, eax
        je minimp3_player_LBB1_50
minimp3_player_LBB1_60:
        mov rax, qword[rbp - 112]
        add rax, r13
        movzx edx, byte[rax + 11]
        mov ecx, edx
        and ecx, 1
        mov esi, edx
        and esi, 2
        mov eax, edx
        shl eax, 29
        sar eax, 31
        and eax, 100
        shr edx, 1
        and edx, 4
        mov r9, qword[rbp - 120]
        lea ecx, [r9 + 4*rcx]
        lea ecx, [rcx + 2*rsi]
        add ecx, edx
        lea edx, [rax + rcx]
        add edx, 24
        cmp edx, dword[rbp - 96]
        ja minimp3_player_LBB1_66
        add ecx, eax
        mov eax, ecx
        add r13, rax
        mov rdi, r13
        lea rsi, [minimp3_player_L_str_26]
        call tag
        mov r8d, dword[rbp - 44]
        mov r10d, dword[rbp - 48]
        test eax, eax
        jne minimp3_player_LBB1_64
        mov rdi, r13
        lea rsi, [minimp3_player_L_str_27]
        call tag
        mov r8d, dword[rbp - 44]
        mov r10d, dword[rbp - 48]
        test eax, eax
        jne minimp3_player_LBB1_64
        mov rdi, r13
        lea rsi, [minimp3_player_L_str_28]
        call tag
        mov r8d, dword[rbp - 44]
        mov r10d, dword[rbp - 48]
        test eax, eax
        je minimp3_player_LBB1_66
minimp3_player_LBB1_64:
        movzx eax, byte[r13 + 22]
        mov edx, eax
        and edx, 15
        shl edx, 8
        movzx ecx, byte[r13 + 23]
        or ecx, edx
        cmp ecx, 529
        jb minimp3_player_LBB1_66
        movzx edx, byte[r13 + 21]
        shl edx, 4
        shr eax, 4
        add eax, edx
        add eax, 529
        mov dword[lead], eax
        add ecx, -529
        mov dword[tail], ecx
minimp3_player_LBB1_66:
        add r8d, r10d
        mov dword[start], r8d
        jmp minimp3_player_LBB1_38
minimp3_player_LBB1_67:
        lea rbx, [minimp3_player_L_str_14]
minimp3_player_LBB1_68:
        mov rdi, rbx
minimp3_player_LBB1_69:
        call unload
minimp3_player_LBB1_70:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
minimp3_player_LBB1_71:
        cmp dword[rbp - 88], 0
        lea rax, [minimp3_player_L_str_14]
        lea rbx, [minimp3_player_L_str_15]
        cmove rbx, rax
        jmp minimp3_player_LBB1_68
minimp3_player_LBB1_72:
        lea rbx, [minimp3_player_L_str_17]
        jmp minimp3_player_LBB1_68
minimp3_player_LBB1_73:
        cmp byte[source.3], 0
        jne minimp3_player_LBB1_68
        mov ecx, dword[rbp - 88]
        mov eax, dword[frame_samples]
        imul rax, rcx
        mov ecx, dword[lead]
        mov edx, dword[tail]
        lea esi, [rdx + rcx]
        cmp rax, rsi
        jbe minimp3_player_LBB1_68
        add rcx, rdx
        sub rax, rcx
        mov qword[total], rax
        xor edi, edi
        call seek_mp3
        test eax, eax
        je minimp3_player_LBB1_82
        mov byte[mp3_active], 1
        mov eax, dword[channels]
        add eax, -9
        cmp eax, -8
        jb minimp3_player_LBB1_83
        mov eax, -655351
        add eax, dword[hz]
        cmp eax, -655351
        jbe minimp3_player_LBB1_83
        mov al, 1
        mov byte[playing], al
        lea rcx, [minimp3_player_L_str_12]
        mov qword[status], rcx
        mov byte[dirty], al
        jmp minimp3_player_LBB1_70
minimp3_player_LBB1_79:
        lea rbx, [minimp3_player_L_str_16]
        jmp minimp3_player_LBB1_68
minimp3_player_LBB1_80:
        lea rbx, [minimp3_player_L_str_18]
        jmp minimp3_player_LBB1_68
minimp3_player_LBB1_81:
        lea rbx, [minimp3_player_L_str_19]
        jmp minimp3_player_LBB1_68
minimp3_player_LBB1_82:
        lea rbx, [minimp3_player_L_str_20]
        jmp minimp3_player_LBB1_68
minimp3_player_LBB1_83:
        lea rdi, [minimp3_player_L_str_11]
        jmp minimp3_player_LBB1_69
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
        push rbx
        push rax
        mov rbx, rdi
        cmp byte[mp3_active], 1
        jne minimp3_player_LBB3_2
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[mp3_active], 0
minimp3_player_LBB3_2:
        mov rsi, qword[source.0]
        test rsi, rsi
        js minimp3_player_LBB3_4
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
minimp3_player_LBB3_4:
        or qword[source.0], -1
        mov byte[playing], 0
        mov qword[status], rbx
        mov byte[dirty], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
seek_file:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        test edi, edi
        js minimp3_player_LBB4_4
        movsxd r14, edi
        cmp qword[source.1], r14
        jl minimp3_player_LBB4_4
        mov rsi, qword[source.0]
        xor ebx, ebx
        push 7
        pop rdi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r14
        jne minimp3_player_LBB4_4
        mov qword[source.2], r14
        push 1
        pop rbx
minimp3_player_LBB4_4:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
refill:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[limit]
        mov edx, dword[start]
        mov ebx, eax
        sub ebx, edx
        cmp ebx, 6999
        ja minimp3_player_LBB5_6
        mov rcx, qword[data_end]
        sub rcx, qword[source.2]
        jle minimp3_player_LBB5_6
        mov eax, ebx
        xor esi, esi
        lea rdi, [compressed]
minimp3_player_LBB5_3:
        cmp rax, rsi
        je minimp3_player_LBB5_4
        lea r8d, [rdx + rsi]
        mov r8b, byte[r8 + rdi]
        mov byte[rsi + rdi], r8b
        inc rsi
        jmp minimp3_player_LBB5_3
minimp3_player_LBB5_4:
        and dword[start], 0
        mov edx, 16384
        sub edx, ebx
        cmp rcx, rdx
        cmovl rdx, rcx
        add rdi, rax
        mov esi, edx
        call read_file
        add eax, ebx
        mov dword[limit], eax
        xor ecx, ecx
        cmp byte[source.3], 0
        jne minimp3_player_LBB5_7
        mov edx, dword[start]
minimp3_player_LBB5_6:
        xor ecx, ecx
        cmp edx, eax
        setb cl
minimp3_player_LBB5_7:
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop rbp
        ret
seek_mp3:
        push rbp
        mov rbp, rsp
        mov ecx, dword[lead]
        add rcx, rdi
        mov esi, dword[frame_samples]
        shl esi, 5
        xor r8d, r8d
        mov rax, rcx
        xor edx, edx
        div rsi
        lea edx, [rax - 1]
        test eax, eax
        cmove rdx, r8
        lea rax, [points]
        mov eax, dword[rax + 4*rdx]
        imul edx, esi
        sub ecx, edx
        mov dword[skip], ecx
        mov rcx, qword[total]
        sub rcx, rdi
        mov qword[left], rcx
        mov rdi, rax
        pop rbp
        jmp mp3_position
mp3_position:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        and dword[limit], 0
        mov rbx, rdi
        and dword[start], 0
        lea rdi, [decoder]
        call qword[mp3_init]
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp seek_file
read_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov r15, rdi
        xor ebx, ebx
        mov r13d, 16384
        push 5
        pop r12
minimp3_player_LBB8_1:
        mov rcx, r14
        sub rcx, rbx
        jbe minimp3_player_LBB8_5
        mov rax, qword[source.2]
        cmp rax, qword[source.1]
        jge minimp3_player_LBB8_5
        cmp rcx, r13
        cmovae rcx, r13
        mov rsi, qword[source.0]
        lea rdx, [r15 + rbx]
        mov rdi, r12
        xor r8d, r8d
        call native_call
        test rax, rax
        jle minimp3_player_LBB8_4
        add qword[source.2], rax
        add rbx, rax
        jmp minimp3_player_LBB8_1
minimp3_player_LBB8_4:
        mov byte[source.3], 1
minimp3_player_LBB8_5:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tag:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rax
minimp3_player_LBB9_1:
        movsx edx, byte[rsi + rcx]
        test edx, edx
        je minimp3_player_LBB9_4
        movzx r8d, byte[rdi + rcx]
        inc rcx
        cmp r8d, edx
        je minimp3_player_LBB9_1
        xor eax, eax
minimp3_player_LBB9_4:
        pop rbp
        ret
channel:
        mov ecx, dword[channels]
        imul edi, ecx
        lea rdx, [samples]
        lea r10, [rdx + 2*rdi]
        mov eax, esi
        movsx eax, word[r10 + 2*rax]
        cmp rcx, 3
        jb minimp3_player_LBB10_9
        add eax, eax
        push 2
        pop r11
        cmp ecx, 4
        jne minimp3_player_LBB10_3
        mov r8d, r11d
        jmp minimp3_player_LBB10_4
minimp3_player_LBB10_3:
        movsx r8d, word[r10 + 4]
        add eax, r8d
        push 3
        pop r8
minimp3_player_LBB10_4:
        xor r9d, r9d
        cmp rcx, 5
        setne r9b
        add r9d, 3
        cmp rcx, 4
        cmove r9d, r11d
        cmp rcx, 7
        jne minimp3_player_LBB10_6
        movsx r9d, word[r10 + 8]
        add eax, r9d
        inc r8d
        push 5
        pop r9
minimp3_player_LBB10_6:
        push rbp
        mov rbp, rsp
        add r9d, esi
        lea rsi, [r9 + r9]
        lea rsi, [rsi + 2*rdi]
        add rdx, rsi
minimp3_player_LBB10_7:
        cmp r9, rcx
        jae minimp3_player_LBB10_8
        movsx esi, word[rdx]
        add eax, esi
        inc r8d
        add r9, 2
        add rdx, 4
        jmp minimp3_player_LBB10_7
minimp3_player_LBB10_8:
        cdq
        idiv r8d
        pop rbp
minimp3_player_LBB10_9:
        ret
seek:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        cmp byte[mp3_active], 1
        jne minimp3_player_LBB11_4
        mov r14, qword[total]
        dec r14
        cmp r14, rdi
        cmovae r14, rdi
        xor ebx, ebx
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, r14
        call seek_mp3
        test eax, eax
        je minimp3_player_LBB11_2
        imul rax, r14, 48000
        and dword[valid], 0
        mov qword[position], rax
        mov qword[first], r14
        mov byte[dirty], 1
        push 1
        pop rbx
        jmp minimp3_player_LBB11_4
minimp3_player_LBB11_2:
        lea rdi, [minimp3_player_L_str_20]
        call unload
minimp3_player_LBB11_4:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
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
minimp3_player_LBB12_1:
        mov r10, rax
        cmp esi, ecx
        jae minimp3_player_LBB12_5
        jmp minimp3_player_LBB12_2
minimp3_player_LBB12_4:
        lea r11d, [rdi + r10]
        mov dword[r9 + 4*r11], r8d
        inc r10
minimp3_player_LBB12_2:
        cmp r10, rdx
        jb minimp3_player_LBB12_4
        inc esi
        add rdi, 464
        jmp minimp3_player_LBB12_1
minimp3_player_LBB12_5:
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
minimp3_player_LBB13_1:
        mov eax, ecx
        xor edx, edx
        div r8d
        or dl, 48
        mov r10d, r9d
        mov byte[rbp + r10 - 12], dl
        dec r9d
        cmp ecx, 9
        mov ecx, eax
        ja minimp3_player_LBB13_1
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
        je minimp3_player_LBB16_1
minimp3_player_LBB16_3:
        ret
minimp3_player_LBB16_1:
        push rbp
        mov rbp, rsp
        call open_file_dialog
        test rax, rax
        pop rbp
        jns minimp3_player_LBB16_3
        mov byte[playing], 0
        lea rax, [minimp3_player_L_str_47]
        mov qword[status], rax
        mov byte[dirty], 1
        ret
toggle:
        cmp byte[mp3_active], 0
        je browse
        cmp byte[playing], 1
        jne minimp3_player_LBB17_3
        mov byte[playing], 0
        lea rax, [minimp3_player_L_str_48]
        mov qword[status], rax
        mov byte[dirty], 1
        ret
minimp3_player_LBB17_3:
        mov rcx, qword[total]
        test rcx, rcx
        je minimp3_player_LBB17_6
        mov rax, qword[position]
        mov esi, 48000
        xor edx, edx
        div rsi
        cmp rax, rcx
        jb minimp3_player_LBB17_6
        push rbp
        mov rbp, rsp
        xor edi, edi
        call seek
        test eax, eax
        pop rbp
        je minimp3_player_LBB17_7
minimp3_player_LBB17_6:
        mov al, 1
        mov byte[playing], al
        lea rcx, [minimp3_player_L_str_12]
        mov qword[status], rcx
        mov byte[dirty], al
minimp3_player_LBB17_7:
        ret
rewind_track:
        push rbp
        mov rbp, rsp
        xor edi, edi
        call seek
        test eax, eax
        je minimp3_player_LBB18_2
        mov byte[playing], 0
        lea rax, [minimp3_player_L_str_2]
        mov qword[status], rax
        mov byte[dirty], 1
minimp3_player_LBB18_2:
        pop rbp
        ret
minimp3_player_L_str:
        db 77,73,78,73,77,80,51,32,117,110,97,118,97,105,108,97,98,108,101,0
minimp3_player_L_str_1:
        db 79,112,101,110,32,97,110,32,77,80,51,32,102,105,108,101,0
minimp3_player_L_str_2:
        db 83,116,111,112,112,101,100,0
minimp3_player_L_str_3:
        db 47,76,73,66,47,77,73,78,73,77,80,51,46,75,54,52,0
minimp3_player_L_str_4:
        db 83,84,65,82,84,0
minimp3_player_L_str_5:
        db 118,101,114,115,105,111,110,0
minimp3_player_L_str_6:
        db 118,101,114,115,105,111,110,95,109,105,110,0
minimp3_player_L_str_7:
        db 105,110,105,116,0
minimp3_player_L_str_8:
        db 100,101,99,111,100,101,0
minimp3_player_L_str_9:
        db 70,105,108,101,32,110,111,116,32,102,111,117,110,100,0
minimp3_player_L_str_10:
        db 67,97,110,110,111,116,32,114,101,97,100,32,102,105,108,101,0
minimp3_player_L_str_11:
        db 85,110,115,117,112,112,111,114,116,101,100,32,102,111,114,109,97,116,0
minimp3_player_L_str_12:
        db 80,108,97,121,105,110,103,0
minimp3_player_L_str_13:
        db 77,80,51,32,116,111,111,32,108,97,114,103,101,0
minimp3_player_L_str_14:
        db 73,110,118,97,108,105,100,32,77,80,51,0
minimp3_player_L_str_15:
        db 84,114,117,110,99,97,116,101,100,32,77,80,51,0
minimp3_player_L_str_16:
        db 78,111,116,32,76,97,121,101,114,32,73,73,73,0
minimp3_player_L_str_17:
        db 70,111,114,109,97,116,32,99,104,97,110,103,101,100,0
minimp3_player_L_str_18:
        db 68,97,109,97,103,101,100,32,77,80,51,0
minimp3_player_L_str_19:
        db 77,80,51,32,116,111,111,32,108,111,110,103,0
minimp3_player_L_str_20:
        db 83,101,101,107,32,102,97,105,108,101,100,0
minimp3_player_L_str_21:
        db 84,65,71,0
minimp3_player_L_str_22:
        db 65,80,69,84,65,71,69,88,0
minimp3_player_L_str_23:
        db 73,68,51,0
minimp3_player_L_str_24:
        db 88,105,110,103,0
minimp3_player_L_str_25:
        db 73,110,102,111,0
minimp3_player_L_str_26:
        db 76,65,77,69,0
minimp3_player_L_str_27:
        db 76,97,118,99,0
minimp3_player_L_str_28:
        db 76,97,118,102,0
minimp3_player_L_str_29:
        db 80,67,77,32,98,117,115,121,0
minimp3_player_L_str_30:
        db 78,111,32,80,67,77,32,100,101,118,105,99,101,0
minimp3_player_L_str_31:
        db 78,111,32,97,117,100,105,111,32,102,114,97,109,101,115,0
minimp3_player_L_str_32:
        db 70,105,110,105,115,104,101,100,0
minimp3_player_L_str_33:
        db 80,67,77,32,119,114,105,116,101,32,102,97,105,108,101,100,0
minimp3_player_L_str_34:
        db 109,105,110,105,109,112,51,32,80,108,97,121,101,114,0
minimp3_player_L_str_35:
        db 72,122,0
minimp3_player_L_str_36:
        db 77,80,51,0
minimp3_player_L_str_37:
        db 99,104,97,110,110,101,108,115,0
minimp3_player_L_str_38:
        db 79,112,101,110,0
minimp3_player_L_str_39:
        db 80,97,117,115,101,0
minimp3_player_L_str_40:
        db 80,108,97,121,0
minimp3_player_L_str_41:
        db 83,116,111,112,0
minimp3_player_L_str_42:
        db 82,101,112,101,97,116,32,111,110,0
minimp3_player_L_str_43:
        db 82,101,112,101,97,116,32,111,102,102,0
minimp3_player_L_str_44:
        db 45,0
minimp3_player_L_str_45:
        db 43,0
minimp3_player_L_str_46:
        db 70,51,32,79,112,101,110,32,32,32,83,112,97,99,101,32,80,97,117,115,101,32,32,32,76,101,102,116,47,82,105,103,104,116,32,83,101,101,107,32,32,32,82,32,82,101,112,101,97,116,0
minimp3_player_L_str_47:
        db 70,105,108,101,115,32,117,110,97,118,97,105,108,97,98,108,101,0
minimp3_player_L_str_48:
        db 80,97,117,115,101,100,0
virtual at player_bss
        align 8
source.0:
        rb 8
        align 8
source.1:
        rb 8
        align 8
source.2:
        rb 8
        align 8
source.3:
        rb 1
        align 4
playing:
        rb 1
        align 4
dirty:
        rb 1
        align 8
library:
        rb 8
        align 8
mp3_init:
        rb 8
        align 8
mp3_decode:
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
        align 4
tail:
        rb 4
        align 4
lead:
        rb 4
        align 16
compressed:
        rb 16384
        align 4
start:
        rb 4
        align 4
decoder:
        rb 6668
        align 4
limit:
        rb 4
        align 4
frame_samples:
        rb 4
        align 16
points:
        rb 131072
        align 4
mp3_active:
        rb 1
        align 8
data_end:
        rb 8
        align 4
skip:
        rb 4
        align 8
left:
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
