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
        mov rbx, rdi
        or qword[source], -1
        lea rdx, [flac_player_L_str_3]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[library], rax
        test rax, rax
        jle flac_player_LBB0_9
        lea rcx, [flac_player_L_str_4]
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
        lea rcx, [flac_player_L_str_5]
        mov rdi, r15
        mov rsi, r12
        xor r8d, r8d
        call native_call
        test r14, r14
        jle flac_player_LBB0_8
        cmp dword[r14], 65537
        setne cl
        test rax, rax
        setle dl
        or dl, cl
        jne flac_player_LBB0_8
        call rax
        cmp eax, 1
        jne flac_player_LBB0_8
        mov rdx, qword[library]
        lea rcx, [flac_player_L_str_6]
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
        lea rcx, [flac_player_L_str_7]
        mov rdi, r14
        mov rsi, r15
        xor r8d, r8d
        call native_call
        mov qword[close_stream], rax
        mov rdx, qword[library]
        lea rcx, [flac_player_L_str_8]
        mov rdi, r14
        mov rsi, r15
        xor r8d, r8d
        call native_call
        mov qword[decode], rax
        mov rdx, qword[library]
        lea rcx, [flac_player_L_str_9]
        mov rdi, r14
        mov rsi, r15
        xor r8d, r8d
        call native_call
        mov qword[seek_frame], rax
        cmp qword[open_stream], 0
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
        je flac_player_LBB0_8
        test rbx, rbx
        je flac_player_LBB0_115
        cmp byte[rbx], 0
        je flac_player_LBB0_115
        mov rdi, rbx
        call open_track
        jmp flac_player_LBB0_116
flac_player_LBB0_8:
        mov rdx, qword[library]
        push 10
        pop rdi
        push 25
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[library], 0
flac_player_LBB0_9:
        mov byte[playing], 0
        lea rax, [flac_player_L_str]
        mov qword[status], rax
        mov byte[dirty], 1
        mov al, 1
        mov dword[rbp - 44], eax
flac_player_LBB0_10:
        cmp qword[dialog_pid], 0
        je flac_player_LBB0_13
        call picked_file
        test rax, rax
        je flac_player_LBB0_13
        mov rdi, rax
        call open_track
flac_player_LBB0_13:
        cmp byte[playing], 1
        jne flac_player_LBB0_40
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js flac_player_LBB0_35
        cmp rax, 1
        ja flac_player_LBB0_40
        mov qword[rbp - 72], rax
        xor eax, eax
        cmp dword[channels], 2
        setae al
        mov qword[rbp - 56], rax
        inc rax
        mov qword[rbp - 64], rax
        mov r15, qword[position]
        xor r13d, r13d
flac_player_LBB0_17:
        cmp r13d, 1024
        lea r9, [samples]
        je flac_player_LBB0_92
        mov rsi, qword[total]
        mov rax, r15
        xor edx, edx
        mov ecx, 48000
        div rcx
        mov qword[rbp - 96], rdx
        lea rcx, [rsi - 1]
        cmp rcx, rax
        jb flac_player_LBB0_91
        mov rbx, rax
        lea r14, [rax + 1]
        mov ecx, dword[valid]
flac_player_LBB0_20:
        mov rax, qword[first]
        mov edx, ecx
        add rdx, rax
        cmp r14, rdx
        jb flac_player_LBB0_31
        xor r12d, r12d
        test ecx, ecx
        setne dl
        je flac_player_LBB0_25
        mov esi, dword[channels]
        dec ecx
        add rax, rcx
        mov qword[first], rax
        imul ecx, esi
        lea rax, [rsi + rsi]
        xor edi, edi
flac_player_LBB0_23:
        cmp rax, rdi
        je flac_player_LBB0_26
        mov r8d, ecx
        movzx r8d, word[r9 + 2*r8]
        mov word[rdi + r9], r8w
        add rdi, 2
        inc ecx
        jmp flac_player_LBB0_23
flac_player_LBB0_25:
        xor esi, esi
flac_player_LBB0_26:
        mov r12b, dl
        lea rdx, [r9 + 2*rsi]
        mov rdi, qword[track]
        mov esi, 2048
        call qword[decode]
        mov ecx, r12d
        add ecx, eax
        mov dword[valid], ecx
        cmp dword[source+24], 0
        jne flac_player_LBB0_38
        test eax, eax
        lea r9, [samples]
        jne flac_player_LBB0_20
        mov rdx, qword[total]
        mov rax, qword[first]
        mov esi, ecx
        add rsi, rax
        test rdx, rdx
        je flac_player_LBB0_30
        cmp rsi, rdx
        jne flac_player_LBB0_38
flac_player_LBB0_30:
        mov qword[total], rsi
        cmp rbx, rsi
        jae flac_player_LBB0_91
flac_player_LBB0_31:
        mov qword[rbp - 88], r15
        sub ebx, eax
        mov rax, rbx
        lea r14d, [rbx + 1]
        cmp r14d, ecx
        cmovae r14d, eax
        mov qword[rbp - 80], r13
        mov r15d, r13d
        mov rcx, qword[rbp - 56]
        shl r15d, cl
        add r15, r15
        xor r13d, r13d
flac_player_LBB0_32:
        cmp qword[rbp - 64], r13
        je flac_player_LBB0_34
        mov edi, ebx
        mov esi, r13d
        call channel
        mov r12d, eax
        mov edi, r14d
        mov esi, r13d
        call channel
        sub eax, r12d
        cdqe
        imul rax, qword[rbp - 96]
        cqo
        mov ecx, 48000
        idiv rcx
        add eax, r12d
        lea rcx, [r15 + 2*r13]
        lea rdx, [output]
        mov word[rdx + rcx], ax
        inc r13
        jmp flac_player_LBB0_32
flac_player_LBB0_34:
        mov r13, qword[rbp - 80]
        inc r13d
        mov eax, dword[hz]
        mov r15, qword[rbp - 88]
        add r15, rax
        jmp flac_player_LBB0_17
flac_player_LBB0_35:
        cmp rax, -12
        lea rax, [flac_player_L_str_16]
        lea rcx, [flac_player_L_str_15]
        cmove rax, rcx
        mov byte[playing], 0
flac_player_LBB0_36:
        mov qword[status], rax
flac_player_LBB0_37:
        mov byte[dirty], 1
        jmp flac_player_LBB0_41
flac_player_LBB0_38:
        lea rdi, [flac_player_L_str_17]
flac_player_LBB0_39:
        call unload
flac_player_LBB0_40:
        cmp byte[dirty], 0
        je flac_player_LBB0_57
flac_player_LBB0_41:
        xor edi, edi
        xor esi, esi
        mov edx, 464
        mov ecx, 180
        mov r8d, 1582386
        call rect
        lea rax, [name+1]
        lea rcx, [name]
        push 38
        pop r15
flac_player_LBB0_42:
        movzx edx, byte[rax - 1]
        cmp edx, 47
        je flac_player_LBB0_44
        test edx, edx
        jne flac_player_LBB0_45
        jmp flac_player_LBB0_46
flac_player_LBB0_44:
        mov rcx, rax
flac_player_LBB0_45:
        inc rax
        jmp flac_player_LBB0_42
flac_player_LBB0_46:
        cmp byte[rcx], 0
        lea rax, [flac_player_L_str_22]
        cmove rcx, rax
        push 16
        pop r14
        mov edi, r14d
        push 12
        pop rsi
        mov edx, 11397364
        call draw_text
        mov rcx, qword[status]
        mov edi, r14d
        mov esi, r15d
        mov edx, 15330802
        call draw_text
        cmp qword[track], 0
        je flac_player_LBB0_48
        mov edx, dword[hz]
        mov edi, 202
        mov esi, r15d
        call number
        mov edi, 258
        mov esi, r15d
        mov edx, 15330802
        lea rcx, [flac_player_L_str_23]
        call draw_text
        mov edx, dword[bits]
        mov edi, 290
        mov esi, r15d
        call number
        mov edi, 310
        mov esi, r15d
        mov edx, 15330802
        lea rcx, [flac_player_L_str_24]
        call draw_text
        mov edx, dword[channels]
        mov edi, 349
        mov esi, r15d
        call number
        mov edi, 360
        mov esi, r15d
        mov edx, 15330802
        lea rcx, [flac_player_L_str_25]
        call draw_text
        mov r15, qword[track]
        jmp flac_player_LBB0_49
flac_player_LBB0_48:
        xor r15d, r15d
flac_player_LBB0_49:
        push 16
        pop rdi
        push 68
        pop rsi
        mov edx, 432
        push 10
        pop rcx
        mov r8d, 2505548
        call rect
        test r15, r15
        setne al
        mov r14, qword[total]
        test r14, r14
        setne cl
        and cl, al
        cmp cl, 1
        jne flac_player_LBB0_53
        mov rax, qword[position]
        xor edx, edx
        mov ecx, 48000
        div rcx
        mov edx, 432
        cmp rax, r14
        jae flac_player_LBB0_52
        imul rax, rax, 432
        xor edx, edx
        div r14
        mov rdx, rax
flac_player_LBB0_52:
        push 16
        pop rdi
        push 68
        pop rsi
        push 10
        pop rcx
        mov r8d, 5358269
        call rect
        mov ecx, dword[hz]
        mov rax, r14
        xor edx, edx
        div rcx
        mov edi, 376
        mov rsi, rax
        call stamp
        mov r15, qword[track]
flac_player_LBB0_53:
        test r15, r15
        je flac_player_LBB0_55
        mov rax, qword[position]
        xor edx, edx
        mov ecx, 48000
        div rcx
        mov ecx, dword[hz]
        xor edx, edx
        div rcx
        mov rsi, rax
        jmp flac_player_LBB0_56
flac_player_LBB0_55:
        xor esi, esi
flac_player_LBB0_56:
        push 16
        pop r14
        mov edi, r14d
        call stamp
        mov edi, r14d
        push 56
        pop r15
        mov esi, r15d
        lea rdx, [flac_player_L_str_26]
        call button
        cmp byte[playing], 0
        lea rdx, [flac_player_L_str_28]
        lea rax, [flac_player_L_str_27]
        cmovne rdx, rax
        push 80
        pop rdi
        push 72
        pop rsi
        call button
        mov edi, 160
        mov esi, r15d
        lea rdx, [flac_player_L_str_29]
        call button
        cmp dword[repeat_track], 0
        lea rdx, [flac_player_L_str_30]
        lea rax, [flac_player_L_str_31]
        cmove rdx, rax
        mov edi, 224
        push 112
        pop rsi
        call button
        mov edi, 344
        push 28
        pop r15
        mov esi, r15d
        lea rdx, [flac_player_L_str_32]
        call button
        mov edi, 420
        mov esi, r15d
        lea rdx, [flac_player_L_str_33]
        call button
        push 13
        pop rdi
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
        mov edi, r14d
        mov esi, 152
        mov edx, 11320525
        lea rcx, [flac_player_L_str_34]
        call draw_text
        mov edi, 464
        mov esi, 180
        call present
        mov byte[dirty], 0
flac_player_LBB0_57:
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
        js flac_player_LBB0_112
        je flac_player_LBB0_10
        mov r13, rax
        mov byte[dirty], 1
        test r13b, 1
        je flac_player_LBB0_62
        call key_event
        mov ecx, eax
        shr ecx, 8
        cmp ecx, 1
        je flac_player_LBB0_112
        cmp byte[rbp - 44], 0
        je flac_player_LBB0_66
flac_player_LBB0_62:
        test r13b, 2
        je flac_player_LBB0_109
        call click_event
        cmp byte[rbp - 44], 0
        jne flac_player_LBB0_109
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
        jne flac_player_LBB0_75
        mov eax, esi
        imul rcx, rax
        mov rax, rcx
        xor edx, edx
        mov ecx, 432
        div rcx
        mov rdi, rax
        call seek
        jmp flac_player_LBB0_109
flac_player_LBB0_66:
        mov rax, qword[position]
        xor edx, edx
        mov esi, 48000
        div rsi
        cmp cl, 19
        je flac_player_LBB0_90
        movzx ecx, cl
        cmp ecx, 31
        je flac_player_LBB0_85
        cmp ecx, 57
        je flac_player_LBB0_89
        cmp ecx, 61
        je flac_player_LBB0_88
        cmp ecx, 72
        je flac_player_LBB0_80
        imul edx, dword[hz], 5
        cmp ecx, 75
        je flac_player_LBB0_84
        cmp ecx, 77
        je flac_player_LBB0_81
        cmp ecx, 80
        je flac_player_LBB0_86
        cmp ecx, 1
        jne flac_player_LBB0_62
        jmp flac_player_LBB0_112
flac_player_LBB0_75:
        add eax, -140
        cmp eax, -24
        jb flac_player_LBB0_109
        cmp esi, 55
        ja flac_player_LBB0_78
        call browse
        jmp flac_player_LBB0_109
flac_player_LBB0_78:
        lea eax, [rdx - 80]
        cmp eax, 71
        ja flac_player_LBB0_95
        call toggle
        jmp flac_player_LBB0_109
flac_player_LBB0_80:
        push 1
        pop rdi
        jmp flac_player_LBB0_87
flac_player_LBB0_81:
        cmp qword[total], 0
        je flac_player_LBB0_62
        add rax, rdx
        mov rdi, rax
        jmp flac_player_LBB0_83
flac_player_LBB0_84:
        sub rax, rdx
        mov edi, 0
        cmovae rdi, rax
flac_player_LBB0_83:
        call seek
        jmp flac_player_LBB0_62
flac_player_LBB0_85:
        call rewind_track
        jmp flac_player_LBB0_62
flac_player_LBB0_86:
        xor edi, edi
flac_player_LBB0_87:
        call volume
        jmp flac_player_LBB0_62
flac_player_LBB0_88:
        call browse
        jmp flac_player_LBB0_62
flac_player_LBB0_89:
        call toggle
        jmp flac_player_LBB0_62
flac_player_LBB0_90:
        xor eax, eax
        cmp dword[repeat_track], 0
        sete al
        mov dword[repeat_track], eax
        jmp flac_player_LBB0_62
flac_player_LBB0_91:
        test r13d, r13d
        je flac_player_LBB0_97
flac_player_LBB0_92:
        mov rcx, qword[rbp - 56]
        shl r13d, cl
        add r13d, r13d
        push 13
        pop rdi
        push 61
        pop rsi
        lea rdx, [output]
        mov rcx, r13
        mov r8, qword[rbp - 64]
        call native_call
        cmp rax, r13
        jne flac_player_LBB0_94
        mov qword[position], r15
        jmp flac_player_LBB0_37
flac_player_LBB0_94:
        mov byte[playing], 0
        lea rax, [flac_player_L_str_20]
        jmp flac_player_LBB0_36
flac_player_LBB0_95:
        lea eax, [rdx - 160]
        cmp eax, 55
        ja flac_player_LBB0_101
        call rewind_track
        jmp flac_player_LBB0_109
flac_player_LBB0_97:
        test rsi, rsi
        je flac_player_LBB0_105
        cmp qword[rbp - 72], 0
        jne flac_player_LBB0_40
        cmp dword[repeat_track], 0
        je flac_player_LBB0_111
        xor edi, edi
        call seek
        jmp flac_player_LBB0_40
flac_player_LBB0_101:
        lea eax, [rdx - 224]
        cmp eax, 111
        ja flac_player_LBB0_103
        xor eax, eax
        cmp dword[repeat_track], 0
        sete al
        mov dword[repeat_track], eax
        jmp flac_player_LBB0_109
flac_player_LBB0_103:
        lea eax, [rdx - 344]
        cmp eax, 27
        ja flac_player_LBB0_106
        xor edi, edi
        jmp flac_player_LBB0_108
flac_player_LBB0_105:
        lea rdi, [flac_player_L_str_18]
        jmp flac_player_LBB0_39
flac_player_LBB0_106:
        add edx, -420
        cmp edx, 27
        ja flac_player_LBB0_109
        push 1
        pop rdi
flac_player_LBB0_108:
        call volume
flac_player_LBB0_109:
        test r13b, 8
        je flac_player_LBB0_10
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        shr rax, 63
        mov edi, eax
        call volume
        jmp flac_player_LBB0_10
flac_player_LBB0_111:
        mov byte[playing], 0
        lea rax, [flac_player_L_str_19]
        jmp flac_player_LBB0_36
flac_player_LBB0_112:
        lea rdi, [flac_player_L_str_2]
        call unload
        mov rdx, qword[library]
        test rdx, rdx
        jle flac_player_LBB0_114
        push 10
        pop rdi
        push 25
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
flac_player_LBB0_114:
        xor eax, eax
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
flac_player_LBB0_115:
        mov byte[playing], 0
        lea rax, [flac_player_L_str_1]
        mov qword[status], rax
        mov byte[dirty], 1
flac_player_LBB0_116:
        mov dword[rbp - 44], 0
        jmp flac_player_LBB0_10
open_track:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rdi, [flac_player_L_str_1]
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
flac_player_LBB1_1:
        mov dil, byte[rcx + rdx]
        mov r8d, edi
        xor r8b, 34
        or r8b, al
        sete r8b
        test dil, dil
        je flac_player_LBB1_5
        cmp rdx, 4094
        ja flac_player_LBB1_5
        test r8b, r8b
        jne flac_player_LBB1_5
        mov byte[rdx + rsi], dil
        inc rdx
        jmp flac_player_LBB1_1
flac_player_LBB1_5:
        mov byte[rdx + rsi], 0
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[source], rax
        test rax, rax
        js flac_player_LBB1_6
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
        jle flac_player_LBB1_10
        lea rdi, [source]
        xor esi, esi
        xor edx, edx
        call seek_file
        test eax, eax
        je flac_player_LBB1_10
        lea rdi, [read_file]
        lea rsi, [seek_file]
        lea rdx, [source]
        xor ecx, ecx
        call qword[open_stream]
        mov qword[track], rax
        test rax, rax
        je flac_player_LBB1_12
        movzx ecx, byte[rax + 52]
        mov dword[channels], ecx
        movzx edx, byte[rax + 53]
        mov dword[bits], edx
        mov edx, dword[rax + 48]
        mov dword[hz], edx
        mov rax, qword[rax + 56]
        mov qword[total], rax
        add ecx, -9
        cmp ecx, -8
        setb al
        add edx, -655351
        cmp edx, -655350
        setb cl
        or cl, al
        cmp cl, 1
        jne flac_player_LBB1_15
        lea rdi, [flac_player_L_str_12]
        jmp flac_player_LBB1_7
flac_player_LBB1_10:
        lea rdi, [flac_player_L_str_11]
        jmp flac_player_LBB1_7
flac_player_LBB1_6:
        lea rdi, [flac_player_L_str_10]
flac_player_LBB1_7:
        add rsp, 8
        pop rbx
        pop rbp
        jmp unload
flac_player_LBB1_12:
        lea rdi, [flac_player_L_str_14]
        jmp flac_player_LBB1_7
flac_player_LBB1_15:
        mov al, 1
        mov byte[playing], al
        lea rcx, [flac_player_L_str_13]
        mov qword[status], rcx
        mov byte[dirty], al
        add rsp, 8
        pop rbx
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
        push rbx
        push rax
        mov rbx, rdi
        cmp qword[track], 0
        je flac_player_LBB3_2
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
flac_player_LBB3_2:
        mov rsi, qword[source]
        test rsi, rsi
        js flac_player_LBB3_4
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
flac_player_LBB3_4:
        and qword[track], 0
        or qword[source], -1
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
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        xor ebx, ebx
        test edx, edx
        je flac_player_LBB4_1
        mov r15, qword[r14 + 16]
        jmp flac_player_LBB4_3
flac_player_LBB4_1:
        xor r15d, r15d
flac_player_LBB4_3:
        test esi, esi
        js flac_player_LBB4_7
        movsxd rax, esi
        add r15, rax
        cmp r15, qword[r14 + 8]
        jg flac_player_LBB4_7
        mov rsi, qword[r14]
        xor ebx, ebx
        push 7
        pop rdi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r15
        jne flac_player_LBB4_7
        mov qword[r14 + 16], r15
        push 1
        pop rbx
flac_player_LBB4_7:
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
flac_player_LBB5_1:
        mov rcx, r14
        sub rcx, rbx
        jbe flac_player_LBB5_5
        mov rax, qword[r15 + 16]
        cmp rax, qword[r15 + 8]
        jge flac_player_LBB5_5
        cmp rcx, r13
        cmovae rcx, r13
        mov rsi, qword[r15]
        lea rdx, [r12 + rbx]
        push 5
        pop rdi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle flac_player_LBB5_4
        add qword[r15 + 16], rax
        add rbx, rax
        jmp flac_player_LBB5_1
flac_player_LBB5_4:
        mov dword[r15 + 24], 1
flac_player_LBB5_5:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        jb flac_player_LBB6_9
        add eax, eax
        push 2
        pop r11
        cmp ecx, 4
        jne flac_player_LBB6_3
        mov r8d, r11d
        jmp flac_player_LBB6_4
flac_player_LBB6_3:
        movsx r8d, word[r10 + 4]
        add eax, r8d
        push 3
        pop r8
flac_player_LBB6_4:
        xor r9d, r9d
        cmp rcx, 5
        setne r9b
        add r9d, 3
        cmp rcx, 4
        cmove r9d, r11d
        cmp rcx, 7
        jne flac_player_LBB6_6
        movsx r9d, word[r10 + 8]
        add eax, r9d
        inc r8d
        push 5
        pop r9
flac_player_LBB6_6:
        push rbp
        mov rbp, rsp
        add r9d, esi
        lea rsi, [r9 + r9]
        lea rsi, [rsi + 2*rdi]
        add rdx, rsi
flac_player_LBB6_7:
        cmp r9, rcx
        jae flac_player_LBB6_8
        movsx esi, word[rdx]
        add eax, esi
        inc r8d
        add r9, 2
        add rdx, 4
        jmp flac_player_LBB6_7
flac_player_LBB6_8:
        cdq
        idiv r8d
        pop rbp
flac_player_LBB6_9:
        ret
seek:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp qword[track], 0
        je flac_player_LBB7_1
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
        mov rdi, qword[track]
        mov rsi, r14
        call qword[seek_frame]
        test eax, eax
        je flac_player_LBB7_3
        imul rax, r14, 48000
        and dword[valid], 0
        mov qword[position], rax
        mov qword[first], r14
        mov byte[dirty], 1
        push 1
        pop rbx
        jmp flac_player_LBB7_5
flac_player_LBB7_1:
        xor ebx, ebx
        jmp flac_player_LBB7_5
flac_player_LBB7_3:
        lea rdi, [flac_player_L_str_21]
        call unload
flac_player_LBB7_5:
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
flac_player_LBB8_1:
        mov r10, rax
        cmp esi, ecx
        jae flac_player_LBB8_5
        jmp flac_player_LBB8_2
flac_player_LBB8_4:
        lea r11d, [rdi + r10]
        mov dword[r9 + 4*r11], r8d
        inc r10
flac_player_LBB8_2:
        cmp r10, rdx
        jb flac_player_LBB8_4
        inc esi
        add rdi, 464
        jmp flac_player_LBB8_1
flac_player_LBB8_5:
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
flac_player_LBB9_1:
        mov eax, ecx
        xor edx, edx
        div r8d
        or dl, 48
        mov r10d, r9d
        mov byte[rbp + r10 - 12], dl
        dec r9d
        cmp ecx, 9
        mov ecx, eax
        ja flac_player_LBB9_1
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
        je flac_player_LBB12_1
flac_player_LBB12_3:
        ret
flac_player_LBB12_1:
        push rbp
        mov rbp, rsp
        call open_file_dialog
        test rax, rax
        pop rbp
        jns flac_player_LBB12_3
        mov byte[playing], 0
        lea rax, [flac_player_L_str_35]
        mov qword[status], rax
        mov byte[dirty], 1
        ret
toggle:
        cmp qword[track], 0
        je browse
        cmp byte[playing], 1
        jne flac_player_LBB13_3
        mov byte[playing], 0
        lea rax, [flac_player_L_str_36]
        mov qword[status], rax
        mov byte[dirty], 1
        ret
flac_player_LBB13_3:
        mov rcx, qword[total]
        test rcx, rcx
        je flac_player_LBB13_6
        mov rax, qword[position]
        mov esi, 48000
        xor edx, edx
        div rsi
        cmp rax, rcx
        jb flac_player_LBB13_6
        push rbp
        mov rbp, rsp
        xor edi, edi
        call seek
        test eax, eax
        pop rbp
        je flac_player_LBB13_7
flac_player_LBB13_6:
        mov al, 1
        mov byte[playing], al
        lea rcx, [flac_player_L_str_13]
        mov qword[status], rcx
        mov byte[dirty], al
flac_player_LBB13_7:
        ret
rewind_track:
        push rbp
        mov rbp, rsp
        xor edi, edi
        call seek
        test eax, eax
        je flac_player_LBB14_2
        mov byte[playing], 0
        lea rax, [flac_player_L_str_2]
        mov qword[status], rax
        mov byte[dirty], 1
flac_player_LBB14_2:
        pop rbp
        ret
flac_player_L_str:
        db 68,82,95,70,76,65,67,46,75,54,52,32,117,110,97,118,97,105,108,97,98,108,101,0
flac_player_L_str_1:
        db 79,112,101,110,32,97,32,70,76,65,67,32,102,105,108,101,0
flac_player_L_str_2:
        db 83,116,111,112,112,101,100,0
flac_player_L_str_3:
        db 47,76,73,66,47,68,82,95,70,76,65,67,46,75,54,52,0
flac_player_L_str_4:
        db 118,101,114,115,105,111,110,0
flac_player_L_str_5:
        db 108,105,98,95,105,110,105,116,0
flac_player_L_str_6:
        db 111,112,101,110,0
flac_player_L_str_7:
        db 99,108,111,115,101,0
flac_player_L_str_8:
        db 114,101,97,100,95,112,99,109,95,102,114,97,109,101,115,95,115,49,54,0
flac_player_L_str_9:
        db 115,101,101,107,95,116,111,95,112,99,109,95,102,114,97,109,101,0
flac_player_L_str_10:
        db 70,105,108,101,32,110,111,116,32,102,111,117,110,100,0
flac_player_L_str_11:
        db 67,97,110,110,111,116,32,114,101,97,100,32,102,105,108,101,0
flac_player_L_str_12:
        db 85,110,115,117,112,112,111,114,116,101,100,32,102,111,114,109,97,116,0
flac_player_L_str_13:
        db 80,108,97,121,105,110,103,0
flac_player_L_str_14:
        db 73,110,118,97,108,105,100,32,70,76,65,67,0
flac_player_L_str_15:
        db 80,67,77,32,98,117,115,121,0
flac_player_L_str_16:
        db 78,111,32,80,67,77,32,100,101,118,105,99,101,0
flac_player_L_str_17:
        db 84,114,117,110,99,97,116,101,100,32,70,76,65,67,0
flac_player_L_str_18:
        db 78,111,32,97,117,100,105,111,32,102,114,97,109,101,115,0
flac_player_L_str_19:
        db 70,105,110,105,115,104,101,100,0
flac_player_L_str_20:
        db 80,67,77,32,119,114,105,116,101,32,102,97,105,108,101,100,0
flac_player_L_str_21:
        db 83,101,101,107,32,102,97,105,108,101,100,0
flac_player_L_str_22:
        db 70,76,65,67,32,80,108,97,121,101,114,0
flac_player_L_str_23:
        db 72,122,0
flac_player_L_str_24:
        db 98,105,116,0
flac_player_L_str_25:
        db 99,104,97,110,110,101,108,115,0
flac_player_L_str_26:
        db 79,112,101,110,0
flac_player_L_str_27:
        db 80,97,117,115,101,0
flac_player_L_str_28:
        db 80,108,97,121,0
flac_player_L_str_29:
        db 83,116,111,112,0
flac_player_L_str_30:
        db 82,101,112,101,97,116,32,111,110,0
flac_player_L_str_31:
        db 82,101,112,101,97,116,32,111,102,102,0
flac_player_L_str_32:
        db 45,0
flac_player_L_str_33:
        db 43,0
flac_player_L_str_34:
        db 70,51,32,79,112,101,110,32,32,32,83,112,97,99,101,32,80,97,117,115,101,32,32,32,76,101,102,116,47,82,105,103,104,116,32,83,101,101,107,32,32,32,82,32,82,101,112,101,97,116,0
flac_player_L_str_35:
        db 70,105,108,101,115,32,117,110,97,118,97,105,108,97,98,108,101,0
flac_player_L_str_36:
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
library:
        rb 8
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
track:
        rb 8
        align 4
bits:
        rb 4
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
