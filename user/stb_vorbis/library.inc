; Generated native x86-64 assembly.
qsort:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1112
        mov qword[rbp - 88], rcx
        mov r15, rdx
        lea eax, [4*rdx]
        lea r13, [rbp - 1152]
        mov qword[r13], rdi
        dec rsi
        imul rsi, rdx
        add rsi, rdi
        mov qword[r13 + 8], rsi
        cdqe
        mov qword[rbp - 96], rax
        mov r14, rdx
        neg r14
        lea rax, [rdx + rdx]
        mov qword[rbp - 120], rax
        mov qword[rbp - 56], rdx
vorbis_library_LBB0_1:
        mov r12, qword[r13]
        mov rsi, qword[r13 + 8]
        mov rax, rsi
        sub rax, r12
        sar rax, 1
        lea rcx, [r12 + rax]
        xor edx, edx
        div r15
        sub rcx, rdx
        lea rax, [rcx + r15]
        mov qword[rbp - 48], rsi
        mov rdx, rsi
vorbis_library_LBB0_2:
        cmp rcx, rax
        jae vorbis_library_LBB0_3
        mov sil, byte[rdx]
        mov dil, byte[rcx]
        mov byte[rdx], dil
        inc rdx
        mov byte[rcx], sil
        inc rcx
        jmp vorbis_library_LBB0_2
vorbis_library_LBB0_3:
        mov rbx, r12
        mov qword[rbp - 72], r12
vorbis_library_LBB0_4:
        mov rdi, qword[rbp - 48]
        cmp r12, rdi
        jae vorbis_library_LBB0_11
        mov rsi, r12
        call qword[rbp - 88]
        test eax, eax
        jle vorbis_library_LBB0_10
        lea rax, [r12 + r15]
        xor ecx, ecx
vorbis_library_LBB0_7:
        lea rdx, [r12 + rcx]
        cmp rdx, rax
        jae vorbis_library_LBB0_9
        mov sil, byte[rbx + rcx]
        mov dil, byte[rdx]
        mov byte[rbx + rcx], dil
        mov byte[rdx], sil
        inc rcx
        jmp vorbis_library_LBB0_7
vorbis_library_LBB0_9:
        add rbx, r15
vorbis_library_LBB0_10:
        add r12, r15
        jmp vorbis_library_LBB0_4
vorbis_library_LBB0_11:
        lea rax, [rdi + r15]
        xor ecx, ecx
        mov r12, qword[rbp - 72]
vorbis_library_LBB0_12:
        mov rdx, qword[rbp - 48]
        add rdx, rcx
        cmp rdx, rax
        jae vorbis_library_LBB0_14
        mov sil, byte[rbx + rcx]
        mov dil, byte[rdx]
        mov byte[rbx + rcx], dil
        mov byte[rdx], sil
        inc rcx
        jmp vorbis_library_LBB0_12
vorbis_library_LBB0_14:
        lea rax, [r13 - 16]
        mov qword[rbp - 80], rax
        mov rax, rbx
        sub rax, r12
        mov rcx, qword[rbp - 48]
        sub rcx, rbx
        cmp rax, rcx
        jge vorbis_library_LBB0_40
        mov qword[rbp - 128], rax
        cmp rcx, qword[rbp - 96]
        jle vorbis_library_LBB0_16
        lea rax, [rbx + r15]
        mov rcx, qword[rbp - 48]
        cmp rax, rcx
        jae vorbis_library_LBB0_28
        mov qword[r13], rax
        mov qword[r13 + 8], rcx
        mov qword[rbp - 80], r13
        jmp vorbis_library_LBB0_28
vorbis_library_LBB0_40:
        cmp rax, qword[rbp - 96]
        jle vorbis_library_LBB0_41
        lea rax, [rbx + r14]
        cmp r12, rax
        jae vorbis_library_LBB0_53
        mov qword[r13], r12
        mov qword[r13 + 8], rax
        mov qword[rbp - 80], r13
vorbis_library_LBB0_53:
        cmp rcx, qword[rbp - 96]
        jle vorbis_library_LBB0_54
        add rbx, r15
        mov r12, rbx
        mov rax, qword[rbp - 48]
        cmp rbx, rax
        jmp vorbis_library_LBB0_65
vorbis_library_LBB0_16:
        mov rax, qword[rbp - 120]
        lea rcx, [rbx + rax]
        add r15, rbx
        mov qword[rbp - 64], r15
vorbis_library_LBB0_17:
        mov qword[rbp - 104], r15
        mov r12, rcx
        mov qword[rbp - 112], rcx
        cmp rcx, qword[rbp - 48]
        ja vorbis_library_LBB0_18
vorbis_library_LBB0_20:
        lea r13, [r12 + r14]
        cmp r13, qword[rbp - 64]
        jb vorbis_library_LBB0_25
        mov rdi, r13
        mov rsi, r12
        call qword[rbp - 88]
        test eax, eax
        jle vorbis_library_LBB0_25
        xor eax, eax
vorbis_library_LBB0_23:
        lea rcx, [r15 + rax]
        cmp rcx, r12
        jae vorbis_library_LBB0_19
        mov dl, byte[r12 + rax]
        mov sil, byte[rcx]
        mov byte[r12 + rax], sil
        mov byte[rcx], dl
        inc rax
        jmp vorbis_library_LBB0_23
vorbis_library_LBB0_19:
        add r15, r14
        mov r12, r13
        jmp vorbis_library_LBB0_20
vorbis_library_LBB0_25:
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 112]
        add rcx, rax
        mov r15, qword[rbp - 104]
        add r15, rax
        jmp vorbis_library_LBB0_17
vorbis_library_LBB0_41:
        lea rax, [r12 + r15]
        mov qword[rbp - 104], rcx
vorbis_library_LBB0_43:
        lea rdx, [r12 + r15]
        cmp rdx, rbx
        jae vorbis_library_LBB0_53
        mov qword[rbp - 112], rdx
        mov qword[rbp - 64], rax
        mov r15, rax
vorbis_library_LBB0_45:
        cmp r12, qword[rbp - 72]
        jb vorbis_library_LBB0_42
        mov rax, qword[rbp - 56]
        lea r13, [r12 + rax]
        mov rdi, r12
        mov rsi, r13
        call qword[rbp - 88]
        test eax, eax
        jle vorbis_library_LBB0_42
        xor eax, eax
vorbis_library_LBB0_48:
        lea rcx, [r12 + rax]
        cmp rcx, r13
        jae vorbis_library_LBB0_50
        mov dl, byte[r15 + rax]
        mov sil, byte[rcx]
        mov byte[r15 + rax], sil
        mov byte[rcx], dl
        inc rax
        jmp vorbis_library_LBB0_48
vorbis_library_LBB0_50:
        add r12, r14
        add r15, r14
        jmp vorbis_library_LBB0_45
vorbis_library_LBB0_42:
        mov r15, qword[rbp - 56]
        mov rax, qword[rbp - 64]
        add rax, r15
        mov r12, qword[rbp - 112]
        mov rcx, qword[rbp - 104]
        jmp vorbis_library_LBB0_43
vorbis_library_LBB0_54:
        mov rax, qword[rbp - 120]
        lea rcx, [rbx + rax]
        add rbx, r15
        mov r15, rbx
vorbis_library_LBB0_55:
        mov qword[rbp - 64], r15
        mov r12, rcx
        mov qword[rbp - 72], rcx
        cmp rcx, qword[rbp - 48]
        ja vorbis_library_LBB0_56
vorbis_library_LBB0_58:
        lea r13, [r12 + r14]
        cmp r13, rbx
        jb vorbis_library_LBB0_63
        mov rdi, r13
        mov rsi, r12
        call qword[rbp - 88]
        test eax, eax
        jle vorbis_library_LBB0_63
        xor eax, eax
vorbis_library_LBB0_61:
        lea rcx, [r15 + rax]
        cmp rcx, r12
        jae vorbis_library_LBB0_57
        mov dl, byte[r12 + rax]
        mov sil, byte[rcx]
        mov byte[r12 + rax], sil
        mov byte[rcx], dl
        inc rax
        jmp vorbis_library_LBB0_61
vorbis_library_LBB0_57:
        add r15, r14
        mov r12, r13
        jmp vorbis_library_LBB0_58
vorbis_library_LBB0_63:
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 72]
        add rcx, rax
        mov r15, qword[rbp - 64]
        add r15, rax
        jmp vorbis_library_LBB0_55
vorbis_library_LBB0_18:
        mov r15, qword[rbp - 56]
        mov r12, qword[rbp - 72]
vorbis_library_LBB0_28:
        mov rax, qword[rbp - 128]
        cmp rax, qword[rbp - 96]
        jle vorbis_library_LBB0_29
        add rbx, r14
        mov rax, rbx
        cmp r12, rbx
vorbis_library_LBB0_65:
        mov rcx, qword[rbp - 80]
        jae vorbis_library_LBB0_67
        mov qword[rcx + 16], r12
        mov qword[rcx + 24], rax
        add rcx, 16
        jmp vorbis_library_LBB0_67
vorbis_library_LBB0_29:
        lea r13, [r12 + r15]
        mov rax, r15
        mov r15, r12
vorbis_library_LBB0_31:
        add rax, r15
        cmp rax, rbx
        jae vorbis_library_LBB0_56
        mov qword[rbp - 48], rax
        mov qword[rbp - 64], r13
vorbis_library_LBB0_33:
        cmp r15, r12
        jb vorbis_library_LBB0_30
        mov rax, qword[rbp - 56]
        lea r12, [r15 + rax]
        mov rdi, r15
        mov rsi, r12
        call qword[rbp - 88]
        test eax, eax
        jle vorbis_library_LBB0_30
        xor eax, eax
vorbis_library_LBB0_36:
        lea rcx, [r15 + rax]
        cmp rcx, r12
        jae vorbis_library_LBB0_38
        mov dl, byte[r13 + rax]
        mov sil, byte[rcx]
        mov byte[r13 + rax], sil
        mov byte[rcx], dl
        inc rax
        jmp vorbis_library_LBB0_36
vorbis_library_LBB0_38:
        add r15, r14
        add r13, r14
        mov r12, qword[rbp - 72]
        jmp vorbis_library_LBB0_33
vorbis_library_LBB0_30:
        mov rax, qword[rbp - 56]
        mov r13, qword[rbp - 64]
        add r13, rax
        mov r15, qword[rbp - 48]
        mov r12, qword[rbp - 72]
        jmp vorbis_library_LBB0_31
vorbis_library_LBB0_56:
        mov r15, qword[rbp - 56]
        mov rcx, qword[rbp - 80]
vorbis_library_LBB0_67:
        mov r13, rcx
        lea rax, [rbp - 1152]
        cmp rcx, rax
        jae vorbis_library_LBB0_1
        add rsp, 1112
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stb_vorbis_close:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
stb_vorbis_get_sample_offset:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 1412], 0
        je vorbis_library_LBB2_1
        mov eax, dword[rdi + 1408]
        jmp vorbis_library_LBB2_3
vorbis_library_LBB2_1:
        push -1
        pop rax
vorbis_library_LBB2_3:
        pop rbp
        ret
stb_vorbis_get_info:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, dword[rsi]
        mov dword[rdi], ecx
        movdqu xmm0, dqword[rsi + 4]
        pshufd xmm0, xmm0, 180
        movdqu dqword[rdi + 4], xmm0
        mov ecx, dword[rsi + 172]
        sar ecx, 1
        mov dword[rdi + 20], ecx
        pop rbp
        ret
stb_vorbis_get_comment:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov rcx, qword[rsi + 24]
        mov qword[rdi], rcx
        mov ecx, dword[rsi + 32]
        mov dword[rdi + 8], ecx
        mov rcx, qword[rsi + 40]
        mov qword[rdi + 16], rcx
        pop rbp
        ret
stb_vorbis_get_error:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 156]
        and dword[rdi + 156], 0
        pop rbp
        ret
stb_vorbis_flush_pushdata:
        push rbp
        mov rbp, rsp
        and dword[rdi + 1272], 0
        and dword[rdi + 1808], 0
        and qword[rdi + 1800], 0
        and dword[rdi + 1412], 0
        mov byte[rdi + 1765], 0
        and qword[rdi + 1892], 0
        pop rbp
        ret
stb_vorbis_decode_frame_pushdata:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 56], rsi
        mov rbx, rdi
        cmp byte[rdi + 92], 0
        je vorbis_library_LBB7_26
        mov r12, r9
        mov r11d, edx
        cmp dword[rbx + 1808], 0
        mov qword[rbp - 48], rbx
        js vorbis_library_LBB7_28
        and dword[r12], 0
        mov eax, dword[rbx + 1808]
        xor ecx, ecx
        test eax, eax
        mov edx, 0
        cmovg edx, eax
        imul rdx, rdx, 20
vorbis_library_LBB7_3:
        cmp rdx, rcx
        je vorbis_library_LBB7_5
        and dword[rbx + rcx + 1824], 0
        add rcx, 20
        jmp vorbis_library_LBB7_3
vorbis_library_LBB7_5:
        cmp eax, 3
        jg vorbis_library_LBB7_44
        xor eax, eax
        cmp r11d, 4
        jl vorbis_library_LBB7_63
        add r11d, -3
        mov r13, qword[rbp - 56]
        lea rax, [r13 - 1]
        mov qword[rbp - 96], rax
        lea rax, [rbx + 1812]
        mov qword[rbp - 64], rax
        lea r12, [r13 + 27]
        xor r14d, r14d
        lea rbx, [crc_table]
vorbis_library_LBB7_8:
        cmp r14, r11
        je vorbis_library_LBB7_43
        mov rax, qword[rbp - 56]
        cmp byte[rax + r14], 79
        jne vorbis_library_LBB7_25
        mov rax, qword[rbp - 56]
        lea rdi, [rax + r14]
        mov qword[rbp - 72], rdi
        lea rsi, [ogg_page_header]
        push 4
        pop rdx
        mov r15, rbx
        mov rbx, r11
        call memcmp
        mov r11, rbx
        mov rbx, r15
        test eax, eax
        jne vorbis_library_LBB7_25
        mov r15, qword[rbp - 72]
        lea rax, [r14 + 26]
        cmp r11d, eax
        jle vorbis_library_LBB7_42
        lea rcx, [r14 + 27]
        mov rdx, qword[rbp - 56]
        movzx edx, byte[rdx + r14 + 26]
        lea esi, [rcx + rdx]
        cmp esi, r11d
        jge vorbis_library_LBB7_42
        mov esi, edx
        add edx, 27
        xor edi, edi
vorbis_library_LBB7_14:
        cmp rsi, rdi
        je vorbis_library_LBB7_16
        movzx r8d, byte[r12 + rdi]
        add edx, r8d
        inc rdi
        jmp vorbis_library_LBB7_14
vorbis_library_LBB7_16:
        xor esi, esi
        push -22
        pop rdi
vorbis_library_LBB7_17:
        test rdi, rdi
        je vorbis_library_LBB7_19
        movzx r8d, byte[r13 + rdi + 22]
        mov r9d, esi
        shl r9d, 8
        shr esi, 24
        xor esi, r8d
        xor r9d, dword[rbx + 4*rsi]
        inc rdi
        mov esi, r9d
        jmp vorbis_library_LBB7_17
vorbis_library_LBB7_19:
        push 4
        pop rdi
vorbis_library_LBB7_20:
        sub edi, 1
        jb vorbis_library_LBB7_22
        mov r8d, esi
        shl r8d, 8
        shr esi, 24
        xor r8d, dword[rbx + 4*rsi]
        mov esi, r8d
        jmp vorbis_library_LBB7_20
vorbis_library_LBB7_22:
        mov r9, qword[rbp - 48]
        movsxd r8, dword[r9 + 1808]
        lea edi, [r8 + 1]
        mov dword[r9 + 1808], edi
        add edx, -26
        imul r8, r8, 20
        mov r9, qword[rbp - 64]
        mov dword[r9 + r8 + 4], edx
        mov dword[r9 + r8 + 8], esi
        mov edx, dword[r15 + 22]
        mov dword[r9 + r8], edx
        mov rdx, qword[rbp - 56]
        movzx edx, byte[rdx + rax]
        add rcx, qword[rbp - 96]
        cmp byte[rdx + rcx], -1
        push -1
        pop rcx
        je vorbis_library_LBB7_24
        mov ecx, dword[r15 + 6]
vorbis_library_LBB7_24:
        add r8, qword[rbp - 64]
        mov dword[r8 + 16], ecx
        mov dword[r8 + 12], eax
        cmp edi, 4
        je vorbis_library_LBB7_43
vorbis_library_LBB7_25:
        inc r14
        inc r12
        inc r13
        jmp vorbis_library_LBB7_8
vorbis_library_LBB7_26:
        mov dword[rbx + 156], 2
vorbis_library_LBB7_27:
        xor eax, eax
        jmp vorbis_library_LBB7_63
vorbis_library_LBB7_28:
        mov r14, r8
        mov r15, rcx
        mov rcx, qword[rbp - 56]
        mov qword[rbx + 64], rcx
        movsxd rax, r11d
        add rax, rcx
        mov qword[rbx + 80], rax
        and dword[rbx + 156], 0
        mov rdi, rbx
        call is_whole_packet_present
        test eax, eax
        je vorbis_library_LBB7_36
        lea rsi, [rbp - 84]
        lea rdx, [rbp - 76]
        lea rcx, [rbp - 80]
        mov rdi, rbx
        call vorbis_decode_packet
        test eax, eax
        je vorbis_library_LBB7_37
        mov esi, dword[rbp - 84]
        mov r13d, dword[rbp - 76]
        mov ecx, dword[rbp - 80]
        mov rdi, rbx
        mov edx, r13d
        call vorbis_finish_frame
        mov edx, dword[rbx + 4]
        movsxd rsi, r13d
        lea rcx, [rbx + 1016]
        xor edi, edi
        test edx, edx
        mov r8d, 0
        cmovg r8d, edx
        shl rsi, 2
vorbis_library_LBB7_31:
        cmp r8, rdi
        je vorbis_library_LBB7_33
        mov r9, qword[rcx + 8*rdi - 128]
        add r9, rsi
        mov qword[rcx + 8*rdi], r9
        inc rdi
        jmp vorbis_library_LBB7_31
vorbis_library_LBB7_33:
        test r15, r15
        je vorbis_library_LBB7_35
        mov dword[r15], edx
vorbis_library_LBB7_35:
        mov dword[r12], eax
        mov qword[r14], rcx
        jmp vorbis_library_LBB7_62
vorbis_library_LBB7_36:
        and dword[r12], 0
        jmp vorbis_library_LBB7_27
vorbis_library_LBB7_37:
        mov r14d, dword[rbx + 156]
        cmp r14d, 32
        je vorbis_library_LBB7_56
        cmp r14d, 35
        jne vorbis_library_LBB7_57
        mov rbx, qword[rbp - 48]
        and dword[rbx + 156], 0
vorbis_library_LBB7_40:
        mov rdi, rbx
        call get8_packet
        cmp eax, -1
        je vorbis_library_LBB7_61
        cmp dword[rbx + 152], 0
        je vorbis_library_LBB7_40
        jmp vorbis_library_LBB7_61
vorbis_library_LBB7_42:
        mov r11d, r14d
vorbis_library_LBB7_43:
        mov rbx, qword[rbp - 48]
vorbis_library_LBB7_44:
        lea rcx, [rbx + 1812]
        mov edx, dword[rbx + 1808]
        xor esi, esi
        lea rdi, [crc_table]
        mov qword[rbp - 64], rcx
vorbis_library_LBB7_45:
        mov eax, esi
        imul r8, rax, 20
        add r8, rcx
        mov qword[rbp - 72], rsi
vorbis_library_LBB7_46:
        cmp esi, edx
        jge vorbis_library_LBB7_54
        movsxd r9, dword[r8 + 12]
        mov r10d, dword[r8 + 4]
        mov rcx, r11
        sub r11d, r9d
        cmp r10d, r11d
        mov eax, r11d
        cmovl eax, r10d
        test eax, eax
        mov r15d, 0
        cmovg r15d, eax
        mov r14d, dword[r8 + 8]
        mov r12, r9
        add r12, qword[rbp - 56]
        xor r13d, r13d
vorbis_library_LBB7_48:
        cmp r15, r13
        je vorbis_library_LBB7_50
        movzx ebx, byte[r12 + r13]
        mov esi, r14d
        shl esi, 8
        shr r14d, 24
        xor r14d, ebx
        xor esi, dword[rdi + 4*r14]
        inc r13
        mov r14d, esi
        jmp vorbis_library_LBB7_48
vorbis_library_LBB7_50:
        mov esi, r10d
        sub esi, eax
        mov dword[r8 + 4], esi
        mov dword[r8 + 8], r14d
        cmp r10d, r11d
        jg vorbis_library_LBB7_53
        cmp r14d, dword[r8]
        je vorbis_library_LBB7_55
        mov r11, rcx
        dec edx
        mov rax, qword[rbp - 48]
        mov dword[rax + 1808], edx
        movsxd rax, edx
        imul rax, rax, 20
        mov rcx, qword[rbp - 64]
        mov esi, dword[rcx + rax + 16]
        mov dword[r8 + 16], esi
        movups xmm0, dqword[rcx + rax]
        movups dqword[r8], xmm0
        mov rsi, qword[rbp - 72]
        jmp vorbis_library_LBB7_46
vorbis_library_LBB7_53:
        mov rsi, qword[rbp - 72]
        inc esi
        mov r11, rcx
        mov rcx, qword[rbp - 64]
        jmp vorbis_library_LBB7_45
vorbis_library_LBB7_54:
        mov eax, r11d
        jmp vorbis_library_LBB7_63
vorbis_library_LBB7_55:
        mov rsi, qword[rbp - 48]
        or dword[rsi + 1808], -1
        and dword[rsi + 1272], 0
        or dword[rsi + 1768], -1
        add eax, r9d
        mov ecx, dword[r8 + 16]
        mov dword[rsi + 1408], ecx
        xor edx, edx
        push -1
        pop rdi
        cmp ecx, edi
        setne dl
        mov dword[rsi + 1412], edx
        jmp vorbis_library_LBB7_63
vorbis_library_LBB7_56:
        mov rax, qword[rbp - 48]
        cmp dword[rax + 1272], 0
        je vorbis_library_LBB7_58
vorbis_library_LBB7_57:
        mov rbx, qword[rbp - 48]
        mov rdi, rbx
        call stb_vorbis_flush_pushdata
        mov dword[rbx + 156], r14d
        and dword[r12], 0
        push 1
        pop rax
        jmp vorbis_library_LBB7_63
vorbis_library_LBB7_58:
        mov rbx, qword[rbp - 48]
        and dword[rbx + 156], 0
vorbis_library_LBB7_59:
        mov rdi, rbx
        call get8_packet
        cmp eax, -1
        je vorbis_library_LBB7_61
        cmp dword[rbx + 152], 0
        je vorbis_library_LBB7_59
vorbis_library_LBB7_61:
        and dword[r12], 0
vorbis_library_LBB7_62:
        mov eax, dword[rbx + 64]
        sub eax, dword[rbp - 56]
vorbis_library_LBB7_63:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
is_whole_packet_present:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        movsxd rdx, dword[rdi + 1768]
        mov r15, qword[rdi + 64]
        push 1
        pop r14
        cmp rdx, -1
        setne r12b
        je vorbis_library_LBB8_1
        movsxd rax, dword[rbx + 1504]
        cmp edx, eax
        mov ecx, eax
        cmovg ecx, edx
vorbis_library_LBB8_3:
        cmp rdx, rax
        jge vorbis_library_LBB8_6
        movzx esi, byte[rbx + rdx + 1508]
        add r15, rsi
        cmp rsi, 255
        jne vorbis_library_LBB8_5
        inc rdx
        jmp vorbis_library_LBB8_3
vorbis_library_LBB8_1:
        mov dl, 1
        jmp vorbis_library_LBB8_8
vorbis_library_LBB8_5:
        mov ecx, edx
vorbis_library_LBB8_6:
        cmp r15, qword[rbx + 80]
        ja vorbis_library_LBB8_13
        cmp ecx, eax
        sete al
        cmp ecx, -1
        sete dl
        or dl, al
vorbis_library_LBB8_8:
        push 4
        pop r13
vorbis_library_LBB8_9:
        test dl, 1
        je vorbis_library_LBB8_14
        lea rax, [r15 + 26]
        cmp rax, qword[rbx + 80]
        jae vorbis_library_LBB8_13
        mov rdi, r15
        lea rsi, [ogg_page_header]
        mov rdx, r13
        call memcmp
        test eax, eax
        jne vorbis_library_LBB8_12
        cmp byte[r15 + 4], 0
        jne vorbis_library_LBB8_12
        test r12b, 1
        je vorbis_library_LBB8_17
        test byte[r15 + 5], 1
        je vorbis_library_LBB8_12
        jmp vorbis_library_LBB8_20
vorbis_library_LBB8_17:
        cmp dword[rbx + 1272], 0
        je vorbis_library_LBB8_20
        test byte[r15 + 5], 1
        jne vorbis_library_LBB8_12
vorbis_library_LBB8_20:
        movzx edx, byte[r15 + 26]
        lea rax, [r15 + rdx]
        add rax, 27
        mov rcx, qword[rbx + 80]
        cmp rax, rcx
        ja vorbis_library_LBB8_13
        add r15, 27
        xor esi, esi
vorbis_library_LBB8_22:
        cmp rdx, rsi
        je vorbis_library_LBB8_23
        movzx edi, byte[r15 + rsi]
        add rax, rdi
        cmp rdi, 255
        jne vorbis_library_LBB8_24
        inc rsi
        jmp vorbis_library_LBB8_22
vorbis_library_LBB8_23:
        mov esi, edx
vorbis_library_LBB8_24:
        cmp esi, edx
        sete dl
        mov r12b, 1
        mov r15, rax
        cmp rax, rcx
        jbe vorbis_library_LBB8_9
        jmp vorbis_library_LBB8_13
vorbis_library_LBB8_12:
        push 21
        pop r14
vorbis_library_LBB8_13:
        mov dword[rbx + 156], r14d
        xor r14d, r14d
vorbis_library_LBB8_14:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
vorbis_library_LCPI9_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
vorbis_decode_packet:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2760
        mov rbx, rcx
        mov r15, rdx
        mov qword[rbp - 216], rsi
        mov r14, rdi
        lea rdx, [rbp - 364]
        lea r8, [rbp - 264]
        lea r9, [rbp - 268]
        mov rsi, r15
        call vorbis_decode_initial
        test eax, eax
        je vorbis_library_LBB9_1
        movsxd rax, dword[rbp - 268]
        imul rax, rax, 6
        lea rcx, [r14 + rax]
        add rcx, 500
        mov eax, dword[r15]
        mov dword[rbp - 148], eax
        mov eax, dword[rbx]
        mov dword[rbp - 196], eax
        mov eax, dword[rbp - 264]
        mov dword[rbp - 200], eax
        movzx eax, byte[rcx]
        mov qword[rbp - 360], rcx
        movzx ecx, byte[rcx + 1]
        imul rcx, rcx, 48
        add rcx, qword[r14 + 488]
        movsxd rax, dword[r14 + 4*rax + 160]
        mov qword[rbp - 176], rax
        sar eax, 1
        mov qword[rbp - 112], rax
        neg eax
        mov dword[rbp - 236], eax
        push 1
        pop rsi
        xor eax, eax
        mov rdi, r14
        mov qword[rbp - 48], r14
        mov qword[rbp - 280], r15
        mov r14, rcx
        mov qword[rbp - 128], rcx
vorbis_library_LBB9_3:
        movsxd rdx, dword[rdi + 4]
        cmp rax, rdx
        jge vorbis_library_LBB9_53
        mov rdx, rax
        mov rax, qword[r14 + 8]
        lea rcx, [rdx + 2*rdx]
        movzx eax, byte[rax + rcx + 2]
        mov qword[rbp - 136], rdx
        and dword[rbp + 4*rdx - 2800], 0
        movzx ebx, byte[r14 + rax + 17]
        cmp word[rdi + 2*rbx + 196], 0
        je vorbis_library_LBB9_5
        mov r15, qword[rdi + 328]
        call get_bits
        mov rdi, qword[rbp - 48]
        test eax, eax
        je vorbis_library_LBB9_51
        imul rax, rbx, 1596
        mov qword[rbp - 168], r15
        mov qword[rbp - 160], rax
        lea r12, [r15 + rax]
        movzx eax, byte[r12 + 1588]
        lea rcx, [vorbis_decode_packet_rest.range_list]
        mov ecx, dword[rcx + 4*rax - 4]
        mov rax, qword[rbp - 136]
        mov rbx, qword[rdi + 8*rax + 1280]
        mov dword[rbp - 144], ecx
        mov edi, ecx
        call ilog
        lea r15d, [rax - 1]
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        call get_bits
        mov word[rbx], ax
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        call get_bits
        mov rdi, qword[rbp - 48]
        mov qword[rbp - 56], rbx
        mov word[rbx + 2], ax
        lea rax, [r12 + 82]
        mov qword[rbp - 96], rax
        xor r15d, r15d
        push 2
        pop rsi
        mov qword[rbp - 120], r12
vorbis_library_LBB9_8:
        movzx eax, byte[r12]
        cmp r15, rax
        jae vorbis_library_LBB9_31
        movzx r8d, byte[r12 + r15 + 1]
        movzx ebx, byte[r12 + r8 + 33]
        movzx ecx, byte[r12 + r8 + 49]
        push -1
        pop r14
        shl r14d, cl
        mov dword[rbp - 64], ecx
        test ecx, ecx
        mov qword[rbp - 88], r8
        mov qword[rbp - 72], r15
        je vorbis_library_LBB9_10
        movzx eax, byte[r12 + r8 + 65]
        imul r13, rax, 2120
        add r13, qword[rdi + 184]
        cmp dword[rdi + 1784], 9
        jg vorbis_library_LBB9_13
        mov r12d, esi
        call prep_huffman
        mov esi, r12d
        mov r8, qword[rbp - 88]
        mov rdi, qword[rbp - 48]
vorbis_library_LBB9_13:
        mov eax, dword[rdi + 1780]
        mov ecx, eax
        and ecx, 1023
        movsx r12d, word[r13 + 2*rcx + 48]
        test r12d, r12d
        js vorbis_library_LBB9_15
        mov rcx, qword[r13 + 8]
        movsxd rdx, r12d
        movzx ecx, byte[rcx + rdx]
        shr eax, cl
        mov dword[rdi + 1780], eax
        mov eax, dword[rdi + 1784]
        sub eax, ecx
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        push -1
        pop rcx
        cmovs r12d, ecx
        mov dword[rdi + 1784], eax
        jmp vorbis_library_LBB9_16
vorbis_library_LBB9_10:
        xor r12d, r12d
        jmp vorbis_library_LBB9_18
vorbis_library_LBB9_15:
        mov r12d, esi
        mov rsi, r13
        call codebook_decode_scalar_raw
        mov esi, r12d
        mov r8, qword[rbp - 88]
        mov rdi, qword[rbp - 48]
        mov r12d, eax
vorbis_library_LBB9_16:
        cmp byte[r13 + 27], 0
        je vorbis_library_LBB9_18
        mov rax, qword[r13 + 2104]
        movsxd rcx, r12d
        mov r12d, dword[rax + 4*rcx]
vorbis_library_LBB9_18:
        not r14d
        movsxd r15, esi
        add ebx, r15d
        mov dword[rbp - 80], ebx
        movsxd rbx, ebx
vorbis_library_LBB9_19:
        cmp rbx, r15
        je vorbis_library_LBB9_30
        mov eax, r12d
        and eax, r14d
        mov ecx, r8d
        shl ecx, 4
        add rcx, qword[rbp - 96]
        movsx rax, word[rcx + 2*rax]
        mov ecx, dword[rbp - 64]
        sar r12d, cl
        test rax, rax
        js vorbis_library_LBB9_21
        imul r13, rax, 2120
        add r13, qword[rdi + 184]
        cmp dword[rdi + 1784], 9
        jg vorbis_library_LBB9_24
        call prep_huffman
        mov r8, qword[rbp - 88]
        mov rdi, qword[rbp - 48]
vorbis_library_LBB9_24:
        mov edx, dword[rdi + 1780]
        mov eax, edx
        and eax, 1023
        movsx eax, word[r13 + 2*rax + 48]
        test eax, eax
        js vorbis_library_LBB9_26
        mov rcx, qword[r13 + 8]
        movsxd rsi, eax
        movzx ecx, byte[rcx + rsi]
        shr edx, cl
        mov dword[rdi + 1780], edx
        mov edx, dword[rdi + 1784]
        sub edx, ecx
        test edx, edx
        mov ecx, 0
        cmovle edx, ecx
        push -1
        pop rcx
        cmovs eax, ecx
        mov dword[rdi + 1784], edx
        jmp vorbis_library_LBB9_27
vorbis_library_LBB9_21:
        xor eax, eax
        jmp vorbis_library_LBB9_29
vorbis_library_LBB9_26:
        mov rsi, r13
        call codebook_decode_scalar_raw
        mov r8, qword[rbp - 88]
        mov rdi, qword[rbp - 48]
vorbis_library_LBB9_27:
        cmp byte[r13 + 27], 0
        je vorbis_library_LBB9_29
        mov rcx, qword[r13 + 2104]
        cdqe
        mov eax, dword[rcx + 4*rax]
vorbis_library_LBB9_29:
        mov rcx, qword[rbp - 56]
        mov word[rcx + 2*r15], ax
        inc r15
        jmp vorbis_library_LBB9_19
vorbis_library_LBB9_30:
        mov r15, qword[rbp - 72]
        inc r15
        mov esi, dword[rbp - 80]
        mov r12, qword[rbp - 120]
        jmp vorbis_library_LBB9_8
vorbis_library_LBB9_31:
        cmp dword[rdi + 1784], -1
        mov r14, qword[rbp - 128]
        je vorbis_library_LBB9_51
        mov word[rbp - 1776], 257
        movsxd rcx, dword[r12 + 1592]
        mov rax, qword[rbp - 168]
        mov rdx, qword[rbp - 160]
        lea rsi, [rax + rdx]
        add rsi, 1093
        xor r12d, r12d
vorbis_library_LBB9_33:
        lea rax, [r12 + 2]
        cmp rax, rcx
        jge vorbis_library_LBB9_34
        movzx r8d, byte[rsi + 2*r12 - 1]
        movzx r9d, byte[rsi + 2*r12]
        movzx eax, word[rsi + 2*r12 - 751]
        lea edx, [r8 + r8]
        mov rdi, qword[rbp - 120]
        movzx r10d, word[rdi + rdx + 338]
        lea r11d, [r9 + r9]
        movzx ebx, word[rdi + r11 + 338]
        mov rdi, qword[rbp - 56]
        movsx r14d, word[rdi + rdx]
        movsx r11d, word[rdi + r11]
        sub ebx, r10d
        mov edx, r11d
        sub edx, r14d
        mov r15d, r14d
        sub r15d, r11d
        cmovl r15d, edx
        movzx edx, r15w
        sub eax, r10d
        imul eax, edx
        cdq
        idiv ebx
        mov edx, eax
        neg edx
        cmp r11d, r14d
        cmovns edx, eax
        add edx, r14d
        movsx eax, word[rdi + 2*r12 + 4]
        test eax, eax
        je vorbis_library_LBB9_44
        mov r10d, dword[rbp - 144]
        sub r10d, edx
        cmp r10d, edx
        mov r11d, edx
        cmovl r11d, r10d
        add r11d, r11d
        mov dil, 1
        mov byte[rbp + r9 - 1776], dil
        mov byte[rbp + r8 - 1776], dil
        mov byte[rbp + r12 - 1774], dil
        cmp r11d, eax
        jle vorbis_library_LBB9_39
        test al, 1
        jne vorbis_library_LBB9_42
        shr eax, 1
        add edx, eax
        jmp vorbis_library_LBB9_45
vorbis_library_LBB9_44:
        mov byte[rbp + r12 - 1774], 0
        jmp vorbis_library_LBB9_45
vorbis_library_LBB9_39:
        cmp r10d, edx
        mov rdi, qword[rbp - 48]
        mov r14, qword[rbp - 128]
        jg vorbis_library_LBB9_47
        not eax
        add eax, dword[rbp - 144]
        mov edx, eax
        jmp vorbis_library_LBB9_46
vorbis_library_LBB9_42:
        inc eax
        shr eax, 1
        sub edx, eax
vorbis_library_LBB9_45:
        mov rdi, qword[rbp - 48]
        mov r14, qword[rbp - 128]
vorbis_library_LBB9_46:
        mov rax, qword[rbp - 56]
        mov word[rax + 2*r12 + 4], dx
vorbis_library_LBB9_47:
        inc r12
        jmp vorbis_library_LBB9_33
vorbis_library_LBB9_51:
        mov rax, qword[rbp - 136]
        mov dword[rbp + 4*rax - 2800], 1
        push 1
        pop rsi
        jmp vorbis_library_LBB9_52
vorbis_library_LBB9_34:
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        xor eax, eax
        push 1
        pop rsi
vorbis_library_LBB9_35:
        cmp rcx, rax
        je vorbis_library_LBB9_36
        cmp byte[rbp + rax - 1776], 0
        jne vorbis_library_LBB9_50
        mov rdx, qword[rbp - 56]
        or word[rdx + 2*rax], -1
vorbis_library_LBB9_50:
        inc rax
        jmp vorbis_library_LBB9_35
vorbis_library_LBB9_36:
        mov rax, qword[rbp - 136]
vorbis_library_LBB9_52:
        inc rax
        jmp vorbis_library_LBB9_3
vorbis_library_LBB9_53:
        shl rdx, 2
        lea rdi, [rbp - 1776]
        lea rsi, [rbp - 2800]
        call memcpy
        movzx eax, word[r14]
        lea rax, [rax + 2*rax]
        xor ecx, ecx
vorbis_library_LBB9_54:
        cmp rax, rcx
        je vorbis_library_LBB9_55
        mov rsi, qword[r14 + 8]
        movzx edx, byte[rsi + rcx]
        cmp dword[rbp + 4*rdx - 2800], 0
        je vorbis_library_LBB9_63
        movzx esi, byte[rsi + rcx + 1]
        cmp dword[rbp + 4*rsi - 2800], 0
        je vorbis_library_LBB9_65
        jmp vorbis_library_LBB9_66
vorbis_library_LBB9_63:
        movzx esi, byte[rsi + rcx + 1]
vorbis_library_LBB9_65:
        and dword[rbp + 4*rsi - 2800], 0
        and dword[rbp + 4*rdx - 2800], 0
vorbis_library_LBB9_66:
        add rcx, 3
        jmp vorbis_library_LBB9_54
vorbis_library_LBB9_55:
        movsxd rax, dword[rbp - 112]
        mov qword[rbp - 224], rax
        lea rax, [4*rax]
        mov qword[rbp - 144], rax
        xor r15d, r15d
        mov r11, qword[rbp - 48]
vorbis_library_LBB9_56:
        movzx eax, byte[r14 + 16]
        cmp r15, rax
        jae vorbis_library_LBB9_186
        mov edi, dword[r11 + 4]
        xor eax, eax
        test edi, edi
        mov esi, 0
        cmovg esi, edi
        lea rcx, [rsi + 2*rsi]
        mov edx, 444
        xor r12d, r12d
vorbis_library_LBB9_58:
        cmp rcx, rax
        je vorbis_library_LBB9_70
        mov r8, qword[r14 + 8]
        movzx r8d, byte[r8 + rax + 2]
        cmp r15, r8
        jne vorbis_library_LBB9_69
        cmp dword[rbp + rdx - 3244], 0
        je vorbis_library_LBB9_67
        mov r8b, 1
        xor r9d, r9d
        jmp vorbis_library_LBB9_68
vorbis_library_LBB9_67:
        mov r9, qword[r11 + 2*rdx]
        xor r8d, r8d
vorbis_library_LBB9_68:
        movsxd r12, r12d
        mov byte[rbp + r12 - 752], r8b
        mov qword[rbp + 8*r12 - 496], r9
        inc r12d
vorbis_library_LBB9_69:
        add rdx, 4
        add rax, 3
        jmp vorbis_library_LBB9_58
vorbis_library_LBB9_70:
        movzx ebx, byte[r14 + r15 + 32]
        mov r8, qword[r11 + 472]
        movzx ecx, word[r11 + 2*rbx + 340]
        shl ebx, 5
        movzx eax, byte[r8 + rbx + 13]
        imul rdx, rax, 2120
        mov word[rbp - 208], cx
        cmp cx, 2
        sete cl
        mov rax, qword[rbp - 112]
        shl eax, cl
        mov rcx, qword[r11 + 184]
        movsxd rcx, dword[rcx + rdx]
        mov qword[rbp - 88], rcx
        mov ecx, dword[r8 + rbx]
        mov edx, dword[r8 + rbx + 4]
        cmp ecx, eax
        cmovae ecx, eax
        cmp edx, eax
        cmovb eax, edx
        sub eax, ecx
        xor edx, edx
        mov qword[rbp - 64], r8
        div dword[r8 + rbx + 8]
        mov r13d, dword[r11 + 148]
        mov qword[rbp - 96], rax
        lea r14d, [8*rax]
        cmp qword[r11 + 128], 0
        je vorbis_library_LBB9_71
        lea esi, [r14 + 8]
        imul esi, edi
        mov rdi, r11
        call setup_temp_malloc
        mov r8, rax
        mov rax, qword[rbp - 48]
        mov edi, dword[rax + 4]
        test edi, edi
        mov esi, 0
        cmovg esi, edi
        jmp vorbis_library_LBB9_73
vorbis_library_LBB9_71:
        xor r8d, r8d
vorbis_library_LBB9_73:
        add qword[rbp - 64], rbx
        movsxd rax, edi
        lea rax, [r8 + 8*rax]
        movsxd rcx, r14d
        xor edx, edx
vorbis_library_LBB9_74:
        cmp rsi, rdx
        je vorbis_library_LBB9_75
        mov qword[r8 + 8*rdx], rax
        add rax, rcx
        inc rdx
        jmp vorbis_library_LBB9_74
vorbis_library_LBB9_75:
        mov qword[rbp - 56], r8
        test r12d, r12d
        mov r14d, 0
        cmovg r14d, r12d
        xor ebx, ebx
vorbis_library_LBB9_76:
        cmp r14, rbx
        je vorbis_library_LBB9_80
        cmp byte[rbp + rbx - 752], 0
        jne vorbis_library_LBB9_79
        mov rdi, qword[rbp + 8*rbx - 496]
        xor esi, esi
        mov rdx, qword[rbp - 144]
        call memset
vorbis_library_LBB9_79:
        inc rbx
        jmp vorbis_library_LBB9_76
vorbis_library_LBB9_80:
        cmp r12d, 1
        mov qword[rbp - 232], r15
        mov dword[rbp - 152], r13d
        je vorbis_library_LBB9_135
        cmp word[rbp - 208], 2
        jne vorbis_library_LBB9_135
        xor eax, eax
vorbis_library_LBB9_83:
        cmp r14, rax
        je vorbis_library_LBB9_87
        cmp byte[rbp + rax - 752], 0
        je vorbis_library_LBB9_86
        inc rax
        jmp vorbis_library_LBB9_83
vorbis_library_LBB9_135:
        mov qword[rbp - 120], r14
        xor eax, eax
vorbis_library_LBB9_136:
        mov qword[rbp - 184], rax
        cmp rax, 8
        je vorbis_library_LBB9_185
        mov qword[rbp - 192], 0
        xor r14d, r14d
        mov rdi, qword[rbp - 48]
        mov rax, qword[rbp - 120]
vorbis_library_LBB9_138:
        cmp r14d, dword[rbp - 96]
        jge vorbis_library_LBB9_184
        cmp qword[rbp - 184], 0
        mov rdx, qword[rbp - 64]
        je vorbis_library_LBB9_140
vorbis_library_LBB9_153:
        xor ecx, ecx
vorbis_library_LBB9_154:
        cmp rcx, qword[rbp - 88]
        jge vorbis_library_LBB9_183
        cmp r14d, dword[rbp - 96]
        jge vorbis_library_LBB9_183
        xor edx, edx
        mov dword[rbp - 160], r14d
        mov qword[rbp - 168], rcx
vorbis_library_LBB9_157:
        cmp rdx, rax
        je vorbis_library_LBB9_182
        mov qword[rbp - 72], rdx
        cmp byte[rbp + rdx - 752], 0
        je vorbis_library_LBB9_159
vorbis_library_LBB9_181:
        mov rdx, qword[rbp - 72]
        inc rdx
        mov rax, qword[rbp - 120]
        mov r14d, dword[rbp - 160]
        mov rcx, qword[rbp - 168]
        jmp vorbis_library_LBB9_157
vorbis_library_LBB9_159:
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 72]
        mov rax, qword[rax + 8*rcx]
        mov rcx, qword[rbp - 192]
        mov rax, qword[rax + 8*rcx]
        mov rcx, qword[rbp - 168]
        movzx eax, byte[rax + rcx]
        shl eax, 4
        mov rcx, qword[rbp - 64]
        add rax, qword[rcx + 24]
        mov rcx, qword[rbp - 184]
        movsx rax, word[rax + 2*rcx]
        test rax, rax
        js vorbis_library_LBB9_181
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rdx]
        mov r8d, dword[rdx + 8]
        mov r10d, r8d
        imul r10d, dword[rbp - 160]
        imul r13, rax, 2120
        add r13, qword[rdi + 184]
        mov rax, qword[rbp - 72]
        mov r15, qword[rbp + 8*rax - 496]
        cmp word[rbp - 208], 0
        je vorbis_library_LBB9_168
        add r10d, ecx
        xor r12d, r12d
        mov dword[rbp - 80], r8d
vorbis_library_LBB9_162:
        mov r14d, r8d
        sub r14d, r12d
        jle vorbis_library_LBB9_181
        mov ebx, r10d
        mov rsi, r13
        call codebook_decode_start
        test eax, eax
        xorps xmm1, xmm1
        js vorbis_library_LBB9_185
        mov r10d, ebx
        movsxd rdx, ebx
        mov ecx, dword[r13]
        cmp r14d, ecx
        cmovge r14d, ecx
        imul eax, ecx
        test r14d, r14d
        mov esi, 0
        cmovle r14d, esi
        lea rdx, [r15 + 4*rdx]
        cmp byte[r13 + 26], 0
        cdqe
        je vorbis_library_LBB9_177
        shl rax, 2
        xorps xmm0, xmm0
        xor esi, esi
        mov rdi, qword[rbp - 48]
vorbis_library_LBB9_166:
        cmp r14, rsi
        je vorbis_library_LBB9_180
        mov r8, qword[r13 + 32]
        add r8, rax
        addss xmm0, dword[r8 + 4*rsi]
        movss xmm1, dword[rdx + 4*rsi]
        addss xmm1, xmm0
        movss dword[rdx + 4*rsi], xmm1
        addss xmm0, dword[r13 + 16]
        inc rsi
        jmp vorbis_library_LBB9_166
vorbis_library_LBB9_177:
        shl rax, 2
        xor esi, esi
        mov rdi, qword[rbp - 48]
vorbis_library_LBB9_178:
        cmp r14, rsi
        je vorbis_library_LBB9_180
        mov r8, qword[r13 + 32]
        add r8, rax
        movss xmm0, dword[r8 + 4*rsi]
        addss xmm0, xmm1
        addss xmm0, dword[rdx + 4*rsi]
        movss dword[rdx + 4*rsi], xmm0
        inc rsi
        jmp vorbis_library_LBB9_178
vorbis_library_LBB9_180:
        add r12d, ecx
        add r10d, ecx
        mov r8d, dword[rbp - 80]
        jmp vorbis_library_LBB9_162
vorbis_library_LBB9_168:
        mov eax, r8d
        cdq
        idiv dword[r13]
        movsxd rbx, eax
        test ebx, ebx
        mov eax, 0
        cmovg eax, ebx
        mov qword[rbp - 136], rax
        add r10d, ecx
        movsxd rax, r10d
        lea r12, [r15 + 4*rax]
        shl rbx, 2
        sub r8d, eax
        xor r14d, r14d
vorbis_library_LBB9_169:
        cmp r14, qword[rbp - 136]
        je vorbis_library_LBB9_181
        mov r15d, r8d
        mov rsi, r13
        call codebook_decode_start
        test eax, eax
        js vorbis_library_LBB9_185
        mov ecx, dword[r13]
        imul eax, ecx
        cdqe
        mov r8d, r15d
        cmp ecx, r15d
        cmovge ecx, r15d
        test ecx, ecx
        mov edx, 0
        cmovle ecx, edx
        xorps xmm0, xmm0
        mov rdx, r12
        mov rdi, qword[rbp - 48]
vorbis_library_LBB9_172:
        sub rcx, 1
        jb vorbis_library_LBB9_176
        mov rsi, qword[r13 + 32]
        movss xmm1, dword[rsi + 4*rax]
        addss xmm1, xmm0
        movss xmm2, dword[rdx]
        addss xmm2, xmm1
        movss dword[rdx], xmm2
        cmp byte[r13 + 26], 0
        je vorbis_library_LBB9_175
        movaps xmm0, xmm1
vorbis_library_LBB9_175:
        add rdx, rbx
        inc rax
        jmp vorbis_library_LBB9_172
vorbis_library_LBB9_176:
        inc r14
        add r12, 4
        dec r8d
        jmp vorbis_library_LBB9_169
vorbis_library_LBB9_182:
        inc rcx
        inc r14d
        jmp vorbis_library_LBB9_154
vorbis_library_LBB9_140:
        xor ebx, ebx
vorbis_library_LBB9_141:
        cmp rax, rbx
        je vorbis_library_LBB9_153
        cmp byte[rbp + rbx - 752], 0
        jne vorbis_library_LBB9_152
        movzx eax, byte[rdx + 13]
        imul r12, rax, 2120
        add r12, qword[rdi + 184]
        cmp dword[rdi + 1784], 9
        jg vorbis_library_LBB9_145
        call prep_huffman
        mov rdi, qword[rbp - 48]
vorbis_library_LBB9_145:
        mov edx, dword[rdi + 1780]
        mov eax, edx
        and eax, 1023
        movsx eax, word[r12 + 2*rax + 48]
        test eax, eax
        js vorbis_library_LBB9_147
        mov rcx, qword[r12 + 8]
        movsxd rsi, eax
        movzx ecx, byte[rcx + rsi]
        shr edx, cl
        mov dword[rdi + 1780], edx
        mov edx, dword[rdi + 1784]
        sub edx, ecx
        test edx, edx
        mov ecx, 0
        cmovle edx, ecx
        push -1
        pop rcx
        cmovs eax, ecx
        mov dword[rdi + 1784], edx
        jmp vorbis_library_LBB9_148
vorbis_library_LBB9_147:
        mov rsi, r12
        call codebook_decode_scalar_raw
vorbis_library_LBB9_148:
        cmp byte[r12 + 27], 0
        je vorbis_library_LBB9_150
        mov rcx, qword[r12 + 2104]
        cdqe
        mov eax, dword[rcx + 4*rax]
vorbis_library_LBB9_150:
        cmp eax, -1
        je vorbis_library_LBB9_185
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rdx + 16]
        cdqe
        mov rax, qword[rcx + 8*rax]
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rcx + 8*rbx]
        mov rsi, qword[rbp - 192]
        mov qword[rcx + 8*rsi], rax
        mov rdi, qword[rbp - 48]
        mov rax, qword[rbp - 120]
vorbis_library_LBB9_152:
        inc rbx
        jmp vorbis_library_LBB9_141
vorbis_library_LBB9_183:
        inc qword[rbp - 192]
        jmp vorbis_library_LBB9_138
vorbis_library_LBB9_184:
        mov rax, qword[rbp - 184]
        inc rax
        jmp vorbis_library_LBB9_136
vorbis_library_LBB9_86:
        mov r14d, eax
vorbis_library_LBB9_87:
        cmp r14d, r12d
        jne vorbis_library_LBB9_88
vorbis_library_LBB9_185:
        mov r11, qword[rbp - 48]
        mov eax, dword[rbp - 152]
        mov dword[r11 + 148], eax
        mov r15, qword[rbp - 232]
        inc r15
        mov r14, qword[rbp - 128]
        jmp vorbis_library_LBB9_56
vorbis_library_LBB9_88:
        xor esi, esi
vorbis_library_LBB9_89:
        cmp rsi, 8
        je vorbis_library_LBB9_185
        cmp r12d, 2
        mov qword[rbp - 72], rsi
        jne vorbis_library_LBB9_112
        xor ebx, ebx
        xor r14d, r14d
        mov rdi, qword[rbp - 48]
vorbis_library_LBB9_92:
        cmp r14d, dword[rbp - 96]
        mov rdx, qword[rbp - 64]
        jge vorbis_library_LBB9_134
        mov eax, dword[rdx + 8]
        imul eax, r14d
        add eax, dword[rdx]
        mov ecx, eax
        and ecx, 1
        sar eax, 1
        mov dword[rbp - 104], ecx
        mov dword[rbp - 100], eax
        test rsi, rsi
        jne vorbis_library_LBB9_103
        movzx eax, byte[rdx + 13]
        imul r13, rax, 2120
        add r13, qword[rdi + 184]
        cmp dword[rdi + 1784], 9
        jg vorbis_library_LBB9_96
        call prep_huffman
        mov rdi, qword[rbp - 48]
vorbis_library_LBB9_96:
        mov edx, dword[rdi + 1780]
        mov eax, edx
        and eax, 1023
        movsx eax, word[r13 + 2*rax + 48]
        test eax, eax
        js vorbis_library_LBB9_98
        mov rcx, qword[r13 + 8]
        movsxd rsi, eax
        movzx ecx, byte[rcx + rsi]
        shr edx, cl
        mov dword[rdi + 1780], edx
        mov edx, dword[rdi + 1784]
        sub edx, ecx
        test edx, edx
        mov ecx, 0
        cmovle edx, ecx
        push -1
        pop rcx
        cmovs eax, ecx
        mov dword[rdi + 1784], edx
        jmp vorbis_library_LBB9_99
vorbis_library_LBB9_98:
        mov rsi, r13
        call codebook_decode_scalar_raw
vorbis_library_LBB9_99:
        cmp byte[r13 + 27], 0
        je vorbis_library_LBB9_101
        mov rcx, qword[r13 + 2104]
        cdqe
        mov eax, dword[rcx + 4*rax]
vorbis_library_LBB9_101:
        cmp eax, -1
        je vorbis_library_LBB9_185
        mov rcx, qword[rbp - 64]
        mov rcx, qword[rcx + 16]
        cdqe
        mov rax, qword[rcx + 8*rax]
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rcx]
        mov qword[rcx + 8*rbx], rax
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 72]
vorbis_library_LBB9_103:
        mov r13d, r14d
        xor r15d, r15d
        mov dword[rbp - 80], r14d
vorbis_library_LBB9_104:
        cmp r15, qword[rbp - 88]
        jge vorbis_library_LBB9_111
        lea eax, [r15 + r13]
        cmp eax, dword[rbp - 96]
        jge vorbis_library_LBB9_111
        mov rdx, qword[rbp - 64]
        mov eax, dword[rdx + 8]
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rcx]
        mov rcx, qword[rcx + 8*rbx]
        movzx ecx, byte[rcx + r15]
        shl ecx, 4
        add rcx, qword[rdx + 24]
        movsx rcx, word[rcx + 2*rsi]
        test rcx, rcx
        js vorbis_library_LBB9_109
        imul rsi, rcx, 2120
        add rsi, qword[rdi + 184]
        lea rdx, [rbp - 496]
        push 2
        pop rcx
        lea r8, [rbp - 104]
        lea r9, [rbp - 100]
        push rax
        push qword[rbp - 112]
        call codebook_decode_deinterleave_repeat
        pop rcx
        pop rdx
        test eax, eax
        je vorbis_library_LBB9_185
        inc r14d
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 72]
        jmp vorbis_library_LBB9_110
vorbis_library_LBB9_109:
        inc r14d
        lea ecx, [r15 + r13]
        inc ecx
        imul eax, ecx
        add eax, dword[rdx]
        mov ecx, eax
        and ecx, 1
        mov dword[rbp - 104], ecx
        sar eax, 1
        mov dword[rbp - 100], eax
vorbis_library_LBB9_110:
        inc r15
        jmp vorbis_library_LBB9_104
vorbis_library_LBB9_111:
        inc rbx
        mov r14d, dword[rbp - 80]
        add r14d, r15d
        jmp vorbis_library_LBB9_92
vorbis_library_LBB9_112:
        mov rdi, qword[rbp - 48]
        mov r14, qword[rbp - 64]
        jle vorbis_library_LBB9_134
        mov qword[rbp - 80], 0
        xor ebx, ebx
vorbis_library_LBB9_114:
        cmp ebx, dword[rbp - 96]
        jge vorbis_library_LBB9_134
        mov eax, dword[r14 + 8]
        imul eax, ebx
        add eax, dword[r14]
        cdq
        idiv r12d
        mov dword[rbp - 104], edx
        mov dword[rbp - 100], eax
        test rsi, rsi
        jne vorbis_library_LBB9_125
        movzx eax, byte[r14 + 13]
        imul r13, rax, 2120
        add r13, qword[rdi + 184]
        cmp dword[rdi + 1784], 9
        jg vorbis_library_LBB9_118
        call prep_huffman
        mov rdi, qword[rbp - 48]
vorbis_library_LBB9_118:
        mov edx, dword[rdi + 1780]
        mov eax, edx
        and eax, 1023
        movsx eax, word[r13 + 2*rax + 48]
        test eax, eax
        js vorbis_library_LBB9_120
        mov rcx, qword[r13 + 8]
        movsxd rsi, eax
        movzx ecx, byte[rcx + rsi]
        shr edx, cl
        mov dword[rdi + 1780], edx
        mov edx, dword[rdi + 1784]
        sub edx, ecx
        test edx, edx
        mov ecx, 0
        cmovle edx, ecx
        push -1
        pop rcx
        cmovs eax, ecx
        mov dword[rdi + 1784], edx
        jmp vorbis_library_LBB9_121
vorbis_library_LBB9_120:
        mov rsi, r13
        call codebook_decode_scalar_raw
vorbis_library_LBB9_121:
        cmp byte[r13 + 27], 0
        je vorbis_library_LBB9_123
        mov rcx, qword[r13 + 2104]
        cdqe
        mov eax, dword[rcx + 4*rax]
vorbis_library_LBB9_123:
        cmp eax, -1
        je vorbis_library_LBB9_185
        mov rcx, qword[r14 + 16]
        cdqe
        mov rax, qword[rcx + 8*rax]
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rcx]
        mov rdx, qword[rbp - 80]
        mov qword[rcx + 8*rdx], rax
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 72]
vorbis_library_LBB9_125:
        mov r13d, ebx
        xor r15d, r15d
        mov dword[rbp - 120], ebx
vorbis_library_LBB9_126:
        cmp r15, qword[rbp - 88]
        jge vorbis_library_LBB9_133
        lea eax, [r15 + r13]
        cmp eax, dword[rbp - 96]
        jge vorbis_library_LBB9_133
        mov eax, dword[r14 + 8]
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rcx]
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rcx + 8*rdx]
        movzx ecx, byte[rcx + r15]
        shl ecx, 4
        add rcx, qword[r14 + 24]
        movsx rcx, word[rcx + 2*rsi]
        test rcx, rcx
        js vorbis_library_LBB9_131
        imul rsi, rcx, 2120
        add rsi, qword[rdi + 184]
        lea rdx, [rbp - 496]
        mov ecx, r12d
        lea r8, [rbp - 104]
        lea r9, [rbp - 100]
        push rax
        push qword[rbp - 112]
        call codebook_decode_deinterleave_repeat
        pop rcx
        pop rdx
        test eax, eax
        je vorbis_library_LBB9_185
        inc ebx
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 72]
        jmp vorbis_library_LBB9_132
vorbis_library_LBB9_131:
        lea ecx, [r15 + r13]
        inc ecx
        imul eax, ecx
        add eax, dword[r14]
        cdq
        idiv r12d
        inc ebx
        mov dword[rbp - 104], edx
        mov dword[rbp - 100], eax
vorbis_library_LBB9_132:
        inc r15
        jmp vorbis_library_LBB9_126
vorbis_library_LBB9_133:
        inc qword[rbp - 80]
        mov ebx, dword[rbp - 120]
        add ebx, r15d
        jmp vorbis_library_LBB9_114
vorbis_library_LBB9_134:
        inc rsi
        jmp vorbis_library_LBB9_89
vorbis_library_LBB9_186:
        movzx eax, word[r14]
        xor ecx, ecx
        mov rdx, qword[rbp - 112]
        test edx, edx
        cmovg ecx, edx
        xorps xmm0, xmm0
vorbis_library_LBB9_187:
        test rax, rax
        jle vorbis_library_LBB9_188
        dec rax
        mov rsi, qword[r14 + 8]
        lea rdi, [rax + 2*rax]
        movzx edx, byte[rsi + rdi]
        mov rdx, qword[r11 + 8*rdx + 888]
        movzx esi, byte[rsi + rdi + 1]
        mov rsi, qword[r11 + 8*rsi + 888]
        xor edi, edi
vorbis_library_LBB9_195:
        cmp rcx, rdi
        je vorbis_library_LBB9_187
        movss xmm1, dword[rdx + 4*rdi]
        ucomiss xmm1, xmm0
        movss xmm2, dword[rsi + 4*rdi]
        jbe vorbis_library_LBB9_200
        ucomiss xmm2, xmm0
        jbe vorbis_library_LBB9_199
        movaps xmm3, xmm1
        subss xmm3, xmm2
        jmp vorbis_library_LBB9_203
vorbis_library_LBB9_200:
        ucomiss xmm2, xmm0
        jbe vorbis_library_LBB9_202
        addss xmm2, xmm1
        movaps xmm3, xmm2
        jmp vorbis_library_LBB9_203
vorbis_library_LBB9_199:
        addss xmm2, xmm1
        movaps xmm3, xmm1
        movaps xmm1, xmm2
        jmp vorbis_library_LBB9_203
vorbis_library_LBB9_202:
        movaps xmm3, xmm1
        subss xmm1, xmm2
vorbis_library_LBB9_203:
        movss dword[rdx + 4*rdi], xmm1
        movss dword[rsi + 4*rdi], xmm3
        inc rdi
        jmp vorbis_library_LBB9_195
vorbis_library_LBB9_188:
        mov ebx, dword[rbp - 112]
        xor r12d, r12d
        mov qword[rbp - 80], rbx
vorbis_library_LBB9_189:
        movsxd rax, dword[r11 + 4]
        cmp r12, rax
        jge vorbis_library_LBB9_190
        cmp dword[rbp + 4*r12 - 1776], 0
        mov rdi, qword[r11 + 8*r12 + 888]
        je vorbis_library_LBB9_207
        xor esi, esi
        mov rdx, qword[rbp - 144]
        call memset
        mov r11, qword[rbp - 48]
vorbis_library_LBB9_206:
        inc r12
        mov r14, qword[rbp - 128]
        jmp vorbis_library_LBB9_189
vorbis_library_LBB9_207:
        mov rax, qword[r14 + 8]
        lea rcx, [r12 + 2*r12]
        movzx eax, byte[rax + rcx + 2]
        movzx eax, byte[r14 + rax + 17]
        cmp word[r11 + 2*rax + 196], 0
        je vorbis_library_LBB9_208
        mov qword[rbp - 72], r12
        mov rdx, qword[r11 + 8*r12 + 1280]
        mov rcx, qword[r11 + 328]
        imul rax, rax, 1596
        lea rsi, [rcx + rax]
        movsx r10d, word[rdx]
        movzx r8d, byte[rcx + rax + 1588]
        imul r10d, r8d
        movsxd rcx, dword[rcx + rax + 1592]
        xor r9d, r9d
        push 1
        pop r13
        mov qword[rbp - 56], rdx
        mov qword[rbp - 64], rsi
        mov dword[rbp - 96], r8d
        mov qword[rbp - 88], rcx
vorbis_library_LBB9_210:
        mov r15d, r9d
        cmp r13, rcx
        jge vorbis_library_LBB9_222
        movzx eax, byte[rsi + r13 + 838]
        movsx ebx, word[rdx + 2*rax]
        test ebx, ebx
        js vorbis_library_LBB9_214
        imul ebx, r8d
        movzx r12d, word[rsi + 2*rax + 338]
        mov r11d, r12d
        sub r11d, r9d
        jne vorbis_library_LBB9_215
        mov r10d, ebx
        mov r11, qword[rbp - 48]
        jmp vorbis_library_LBB9_214
vorbis_library_LBB9_215:
        mov ecx, ebx
        sub ecx, r10d
        mov esi, r10d
        sub esi, ebx
        cmovl esi, ecx
        mov eax, ecx
        cdq
        idiv r11d
        mov r8d, eax
        neg r8d
        cmovs r8d, eax
        mov rdx, qword[rbp - 112]
        cmp r12d, edx
        cmovl edx, r12d
        cmp r9d, edx
        jge vorbis_library_LBB9_216
        sar ecx, 31
        or ecx, 1
        imul r8d, r11d
        sub esi, r8d
        movzx r8d, r10b
        lea r9, [inverse_db_table]
        movss xmm0, dword[r9 + 4*r8]
        mulss xmm0, dword[rdi + 4*r15]
        movss dword[rdi + 4*r15], xmm0
        mov edx, edx
        inc r15
        xor r9d, r9d
vorbis_library_LBB9_218:
        cmp r15, rdx
        jae vorbis_library_LBB9_216
        add r9d, esi
        xor r8d, r8d
        mov r14d, 0
        cmp r9d, r11d
        jl vorbis_library_LBB9_221
        mov r8d, ecx
        mov r14d, r11d
vorbis_library_LBB9_221:
        sub r9d, r14d
        add r10d, eax
        add r10d, r8d
        movzx r8d, r10b
        lea r14, [inverse_db_table]
        movss xmm0, dword[r14 + 4*r8]
        mulss xmm0, dword[rdi + 4*r15]
        movss dword[rdi + 4*r15], xmm0
        inc r15
        jmp vorbis_library_LBB9_218
vorbis_library_LBB9_216:
        mov r9d, r12d
        mov r10d, ebx
        mov r11, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov r8d, dword[rbp - 96]
        mov rcx, qword[rbp - 88]
vorbis_library_LBB9_214:
        inc r13
        jmp vorbis_library_LBB9_210
vorbis_library_LBB9_222:
        cmp r9d, dword[rbp - 112]
        mov rbx, qword[rbp - 80]
        mov r12, qword[rbp - 72]
        jge vorbis_library_LBB9_206
        movsxd rax, r10d
vorbis_library_LBB9_224:
        cmp rbx, r15
        je vorbis_library_LBB9_206
        lea rcx, [inverse_db_table]
        movss xmm0, dword[rcx + 4*rax]
        mulss xmm0, dword[rdi + 4*r15]
        movss dword[rdi + 4*r15], xmm0
        inc r15
        jmp vorbis_library_LBB9_224
vorbis_library_LBB9_208:
        mov dword[r11 + 156], 21
        jmp vorbis_library_LBB9_206
vorbis_library_LBB9_190:
        mov r9, qword[rbp - 176]
        mov ecx, r9d
        sar ecx, 2
        mov edx, r9d
        sar edx, 3
        movsxd rcx, ecx
        mov r10d, r9d
        sar r10d, 4
        mov r8, qword[rbp - 112]
        lea ebx, [r8 - 1]
        mov esi, ebx
        sub esi, edx
        mov dword[rbp - 152], esi
        lea esi, [rdx + rdx]
        imul edi, edx, -3
        movsxd r14, edx
        mov qword[rbp - 352], r14
        neg edx
        mov dword[rbp - 260], edx
        mov edx, ebx
        sub edx, ecx
        mov dword[rbp - 256], edx
        mov edx, r9d
        sar edx, 5
        mov dword[rbp - 232], r10d
        neg r10d
        mov dword[rbp - 252], r10d
        neg esi
        add esi, r8d
        dec esi
        mov dword[rbp - 248], esi
        mov rsi, qword[rbp - 144]
        add edi, r8d
        dec edi
        mov dword[rbp - 244], edi
        mov dword[rbp - 136], edx
        shl edx, 4
        neg edx
        movsxd rdx, edx
        mov qword[rbp - 344], rdx
        lea rdx, [4*rcx + 4]
        mov qword[rbp - 336], rdx
        lea rdx, [4*rcx + 12]
        mov qword[rbp - 328], rdx
        lea rcx, [4*rcx - 16]
        mov qword[rbp - 320], rcx
        mov rcx, qword[rbp - 224]
        lea rdx, [4*rcx - 8]
        mov qword[rbp - 312], rdx
        lea r14, [4*rcx - 4]
        lea rdx, [4*rcx - 32]
        mov qword[rbp - 296], rdx
        lea rcx, [4*rcx - 16]
        mov qword[rbp - 224], rcx
        lea ecx, [4*r8]
        mov dword[rbp - 240], ecx
        mov dword[rbp - 80], ebx
        movsxd rcx, ebx
        mov qword[rbp - 288], rcx
        push 8
        pop r12
        xor ecx, ecx
        mov qword[rbp - 304], r14
vorbis_library_LBB9_191:
        cdqe
        cmp rcx, rax
        jge vorbis_library_LBB9_264
        mov qword[rbp - 168], rcx
        mov rax, qword[r11 + 8*rcx + 888]
        mov qword[rbp - 56], rax
        mov rax, qword[rbp - 360]
        movzx ebx, byte[rax]
        mov eax, dword[r11 + 148]
        mov dword[rbp - 160], eax
        cmp qword[r11 + 128], 0
        je vorbis_library_LBB9_193
        mov rdi, r11
        mov esi, dword[rbp - 240]
        call setup_temp_malloc
        mov rsi, qword[rbp - 144]
        mov r11, qword[rbp - 48]
        mov r8, rax
        jmp vorbis_library_LBB9_227
vorbis_library_LBB9_193:
        xor r8d, r8d
vorbis_library_LBB9_227:
        mov rdi, qword[rbp - 56]
        lea r9, [rdi + 12]
        mov rcx, qword[r11 + 8*rbx + 1416]
        mov rax, qword[rbp - 312]
        add rax, r8
        mov rdx, rsi
        mov qword[rbp - 64], rcx
        mov rsi, rdi
vorbis_library_LBB9_228:
        test rdx, rdx
        je vorbis_library_LBB9_230
        movss xmm0, dword[rsi]
        movss xmm1, dword[rsi + 8]
        mulss xmm0, dword[rcx]
        mulss xmm1, dword[rcx + 4]
        subss xmm0, xmm1
        movss dword[rax + 4], xmm0
        movss xmm0, dword[rsi]
        movss xmm1, dword[rsi + 8]
        mulss xmm0, dword[rcx + 4]
        mulss xmm1, dword[rcx]
        addss xmm1, xmm0
        movss dword[rax], xmm1
        add rcx, 8
        add rsi, 16
        add rdx, -16
        add rax, -8
        jmp vorbis_library_LBB9_228
vorbis_library_LBB9_230:
        mov rdx, qword[rbp - 56]
        lea r10, [rdx + r14]
        xor edx, edx
vorbis_library_LBB9_231:
        lea rsi, [rax + rdx]
        cmp rsi, r8
        jb vorbis_library_LBB9_233
        movss xmm0, dword[r10 + 2*rdx - 8]
        mulss xmm0, dword[rcx + 4]
        movss xmm1, dword[r10 + 2*rdx]
        mulss xmm1, dword[rcx]
        subss xmm0, xmm1
        movss dword[rsi + 4], xmm0
        movss xmm0, dword[r10 + 2*rdx]
        movss xmm1, dword[r10 + 2*rdx - 8]
        xorps xmm1, dqword[vorbis_library_LCPI9_0]
        mulss xmm1, dword[rcx]
        mulss xmm0, dword[rcx + 4]
        subss xmm1, xmm0
        movss dword[rsi], xmm1
        add rcx, 8
        add rdx, -8
        jmp vorbis_library_LBB9_231
vorbis_library_LBB9_233:
        mov rax, qword[rbp - 336]
        add rax, r8
        mov rcx, qword[rbp - 328]
        mov rdx, qword[rbp - 56]
        add rcx, rdx
        mov rdx, qword[rbp - 296]
        mov rsi, qword[rbp - 64]
        add rdx, rsi
        xor esi, esi
vorbis_library_LBB9_234:
        cmp rdx, qword[rbp - 64]
        jb vorbis_library_LBB9_236
        movss xmm0, dword[rax + rsi - 4]
        movss xmm1, dword[rax + rsi]
        movss xmm2, dword[r8 + rsi + 4]
        movaps xmm3, xmm1
        subss xmm3, xmm2
        subss xmm0, dword[r8 + rsi]
        addss xmm1, xmm2
        movss dword[rcx + rsi - 8], xmm1
        movss xmm1, dword[rax + rsi - 4]
        addss xmm1, dword[r8 + rsi]
        movss dword[rcx + rsi - 12], xmm1
        movss xmm1, dword[rdx + 16]
        mulss xmm1, xmm3
        movss xmm2, dword[rdx + 20]
        mulss xmm2, xmm0
        subss xmm1, xmm2
        mov rdi, qword[rbp - 56]
        movss dword[rdi + rsi + 4], xmm1
        mulss xmm0, dword[rdx + 16]
        mulss xmm3, dword[rdx + 20]
        addss xmm3, xmm0
        movss dword[rdi + rsi], xmm3
        movss xmm0, dword[rax + rsi + 4]
        movss xmm1, dword[rax + rsi + 8]
        movss xmm2, dword[r8 + rsi + 12]
        movaps xmm3, xmm1
        subss xmm0, dword[r8 + rsi + 8]
        addss xmm1, xmm2
        movss dword[rcx + rsi], xmm1
        movss xmm1, dword[rax + rsi + 4]
        addss xmm1, dword[r8 + rsi + 8]
        subss xmm3, xmm2
        movss dword[rcx + rsi - 4], xmm1
        movss xmm1, dword[rdx]
        mulss xmm1, xmm3
        movss xmm2, dword[rdx + 4]
        mulss xmm2, xmm0
        subss xmm1, xmm2
        movss dword[rdi + rsi + 12], xmm1
        mulss xmm0, dword[rdx]
        mulss xmm3, dword[rdx + 4]
        addss xmm3, xmm0
        movss dword[rdi + rsi + 8], xmm3
        add rsi, 16
        add rdx, -32
        jmp vorbis_library_LBB9_234
vorbis_library_LBB9_236:
        mov qword[rbp - 128], r10
        mov qword[rbp - 184], rbx
        mov qword[rbp - 208], r9
        mov qword[rbp - 192], r8
        mov rdi, qword[rbp - 176]
        call ilog
        mov qword[rbp - 72], rax
        mov r14d, dword[rbp - 232]
        mov edi, r14d
        mov r13, qword[rbp - 56]
        mov rsi, r13
        mov edx, dword[rbp - 80]
        mov r15d, dword[rbp - 260]
        mov ecx, r15d
        mov rbx, qword[rbp - 64]
        mov r8, rbx
        call imdct_step3_iter0_loop
        mov edi, r14d
        mov rsi, r13
        mov edx, dword[rbp - 256]
        mov ecx, r15d
        mov r8, rbx
        call imdct_step3_iter0_loop
        mov edi, dword[rbp - 136]
        mov rsi, r13
        mov edx, dword[rbp - 80]
        mov r14d, dword[rbp - 252]
        mov ecx, r14d
        mov r8, rbx
        push 16
        pop r9
        call imdct_step3_inner_r_loop
        mov r15d, dword[rbp - 136]
        mov edi, r15d
        mov rsi, r13
        mov edx, dword[rbp - 152]
        mov ecx, r14d
        mov r8, rbx
        push 16
        pop r9
        call imdct_step3_inner_r_loop
        mov edi, r15d
        mov rsi, r13
        mov edx, dword[rbp - 248]
        mov ecx, r14d
        mov r8, rbx
        push 16
        pop r9
        call imdct_step3_inner_r_loop
        mov edi, r15d
        mov rsi, r13
        mov edx, dword[rbp - 244]
        mov ecx, r14d
        mov r8, rbx
        push 16
        pop r9
        call imdct_step3_inner_r_loop
        mov rax, qword[rbp - 72]
        add eax, -4
        sar eax, 1
        mov dword[rbp - 120], eax
        push 2
        pop rax
        mov ebx, eax
vorbis_library_LBB9_238:
        cmp ebx, dword[rbp - 120]
        jge vorbis_library_LBB9_239
        lea ecx, [rbx + 2]
        mov rax, qword[rbp - 176]
        mov r14d, eax
        sar r14d, cl
        push 2
        pop r13
        mov ecx, ebx
        shl r13d, cl
        lea ecx, [rbx + 4]
        mov rdx, rbx
        mov ebx, eax
        sar ebx, cl
        mov dword[rbp - 96], r14d
        sar r14d, 1
        neg r14d
        mov r15d, r12d
        mov qword[rbp - 88], rdx
        mov ecx, edx
        shl r15d, cl
        test r13d, r13d
        mov eax, 0
        cmovle r13d, eax
        mov r12d, dword[rbp - 80]
vorbis_library_LBB9_241:
        sub r13d, 1
        jb vorbis_library_LBB9_237
        mov edi, ebx
        mov rsi, qword[rbp - 56]
        mov edx, r12d
        mov ecx, r14d
        mov r8, qword[rbp - 64]
        mov r9d, r15d
        call imdct_step3_inner_r_loop
        sub r12d, dword[rbp - 96]
        jmp vorbis_library_LBB9_241
vorbis_library_LBB9_237:
        mov rbx, qword[rbp - 88]
        inc ebx
        push 8
        pop r12
        jmp vorbis_library_LBB9_238
vorbis_library_LBB9_239:
        mov rax, qword[rbp - 72]
        add eax, -7
        mov qword[rbp - 72], rax
vorbis_library_LBB9_244:
        cmp ebx, dword[rbp - 72]
        jge vorbis_library_LBB9_251
        lea ecx, [rbx + 2]
        mov rax, qword[rbp - 176]
        mov r8d, eax
        sar r8d, cl
        mov edi, r12d
        mov ecx, ebx
        shl edi, cl
        lea ecx, [rbx + 6]
        sar eax, cl
        push 2
        pop rdx
        mov ecx, ebx
        shl edx, cl
        movsxd rsi, r8d
        mov r10d, r8d
        sar r10d, 1
        push 16
        pop r8
        shl r8d, cl
        push 24
        pop r9
        shl r9d, cl
        movsxd rdi, edi
        movsxd r8, r8d
        movsxd r9, r9d
        push 32
        pop r11
        mov r13, rbx
        shl r11d, cl
        movsxd rcx, r11d
        shl rsi, 2
        neg rsi
        movsxd r10, r10d
        not r10
        shl r10, 2
        mov r11, qword[rbp - 128]
        mov rbx, qword[rbp - 64]
vorbis_library_LBB9_246:
        test eax, eax
        jle vorbis_library_LBB9_243
        movsd xmm0, qword[rbx]
        movsd xmm1, qword[rbx + 4*rdi]
        movsd xmm2, qword[rbx + 4*r8]
        movsd xmm3, qword[rbx + 4*r9]
        movaps xmm4, xmm0
        shufps xmm4, xmm0, 225
        movaps xmm5, xmm1
        shufps xmm5, xmm1, 225
        movaps xmm6, xmm2
        shufps xmm6, xmm2, 225
        movaps xmm7, xmm3
        shufps xmm7, xmm3, 225
        mov r14, r11
        mov r15d, edx
vorbis_library_LBB9_248:
        test r15d, r15d
        jle vorbis_library_LBB9_250
        movss xmm8, dword[r14 - 4]
        movss xmm9, dword[r14]
        movss xmm10, dword[r14 + r10 + 4]
        movaps xmm11, xmm9
        subss xmm11, xmm10
        movaps xmm12, xmm8
        subss xmm12, dword[r14 + r10]
        addss xmm9, xmm10
        movss dword[r14], xmm9
        addss xmm8, dword[r14 + r10]
        movss dword[r14 - 4], xmm8
        shufps xmm12, xmm12, 0
        mulps xmm12, xmm0
        shufps xmm11, xmm11, 0
        mulps xmm11, xmm4
        movaps xmm8, xmm11
        addps xmm8, xmm12
        subps xmm11, xmm12
        shufps xmm11, xmm8, 1
        shufps xmm11, xmm8, 226
        movlps qword[r14 + r10], xmm11
        movss xmm8, dword[r14 - 12]
        movss xmm9, dword[r14 - 8]
        movss xmm10, dword[r14 + r10 - 4]
        movaps xmm11, xmm9
        movaps xmm12, xmm8
        subss xmm12, dword[r14 + r10 - 8]
        addss xmm9, xmm10
        movss dword[r14 - 8], xmm9
        addss xmm8, dword[r14 + r10 - 8]
        subss xmm11, xmm10
        movss dword[r14 - 12], xmm8
        shufps xmm12, xmm12, 0
        mulps xmm12, xmm1
        shufps xmm11, xmm11, 0
        mulps xmm11, xmm5
        movaps xmm8, xmm11
        addps xmm8, xmm12
        subps xmm11, xmm12
        shufps xmm11, xmm8, 1
        shufps xmm11, xmm8, 226
        movlps qword[r14 + r10 - 8], xmm11
        movss xmm8, dword[r14 - 20]
        movss xmm9, dword[r14 - 16]
        movss xmm10, dword[r14 + r10 - 12]
        movaps xmm11, xmm9
        subss xmm11, xmm10
        movaps xmm12, xmm8
        subss xmm12, dword[r14 + r10 - 16]
        addss xmm9, xmm10
        movss dword[r14 - 16], xmm9
        addss xmm8, dword[r14 + r10 - 16]
        movss dword[r14 - 20], xmm8
        shufps xmm12, xmm12, 0
        mulps xmm12, xmm2
        shufps xmm11, xmm11, 0
        mulps xmm11, xmm6
        movaps xmm8, xmm11
        addps xmm8, xmm12
        subps xmm11, xmm12
        shufps xmm11, xmm8, 1
        shufps xmm11, xmm8, 226
        movlps qword[r14 + r10 - 16], xmm11
        movss xmm8, dword[r14 - 28]
        movss xmm9, dword[r14 - 24]
        movss xmm10, dword[r14 + r10 - 20]
        movaps xmm11, xmm9
        subss xmm11, xmm10
        movaps xmm12, xmm8
        subss xmm12, dword[r14 + r10 - 24]
        addss xmm9, xmm10
        movss dword[r14 - 24], xmm9
        addss xmm8, dword[r14 + r10 - 24]
        movss dword[r14 - 28], xmm8
        shufps xmm12, xmm12, 0
        mulps xmm12, xmm3
        shufps xmm11, xmm11, 0
        mulps xmm11, xmm7
        movaps xmm8, xmm11
        addps xmm8, xmm12
        subps xmm11, xmm12
        shufps xmm11, xmm8, 1
        shufps xmm11, xmm8, 226
        movlps qword[r14 + r10 - 24], xmm11
        dec r15d
        add r14, rsi
        jmp vorbis_library_LBB9_248
vorbis_library_LBB9_250:
        lea rbx, [rbx + 4*rcx]
        dec eax
        add r11, -32
        jmp vorbis_library_LBB9_246
vorbis_library_LBB9_243:
        mov rbx, r13
        inc ebx
        jmp vorbis_library_LBB9_244
vorbis_library_LBB9_251:
        mov rax, qword[rbp - 352]
        mov rcx, qword[rbp - 64]
        movss xmm0, dword[rcx + 4*rax]
        movss dword[rbp - 64], xmm0
        mov rax, qword[rbp - 288]
        mov rcx, qword[rbp - 56]
        lea r15, [rcx + 4*rax]
        mov rax, qword[rbp - 344]
        lea r14, [r15 + 4*rax]
vorbis_library_LBB9_252:
        cmp r15, r14
        jbe vorbis_library_LBB9_254
        movups xmm0, dqword[r15 - 20]
        movups xmm1, dqword[r15 - 52]
        movaps xmm2, xmm0
        subps xmm2, xmm1
        movaps xmm3, xmm2
        shufps xmm3, xmm2, 255
        movhlps xmm2, xmm2
        movaps xmm4, xmm3
        addss xmm4, xmm2
        movss xmm5, dword[rbp - 64]
        mulss xmm4, xmm5
        movss dword[r15 - 40], xmm4
        subss xmm2, xmm3
        mulss xmm2, xmm5
        movss dword[r15 - 44], xmm2
        movaps xmm2, xmm0
        addps xmm2, xmm1
        movups dqword[r15 - 20], xmm2
        movaps xmm2, xmm0
        shufps xmm2, xmm1, 16
        shufps xmm2, xmm1, 226
        shufps xmm1, xmm0, 16
        shufps xmm1, xmm0, 226
        subps xmm2, xmm1
        movlps qword[r15 - 52], xmm2
        movsd xmm0, qword[r15 - 4]
        movss xmm1, dword[r15]
        movups xmm2, dqword[r15 - 36]
        movss xmm3, dword[r15 - 28]
        lea rbx, [r15 - 32]
        addss xmm1, dword[r15 - 32]
        movss dword[r15], xmm1
        movaps xmm1, xmm0
        addss xmm1, xmm2
        movss dword[r15 - 4], xmm1
        movsd xmm1, qword[r15 - 60]
        movss xmm4, dword[r15 - 56]
        subss xmm4, dword[r15 - 24]
        subss xmm3, xmm1
        movlhps xmm1, xmm1
        subps xmm0, xmm2
        addps xmm1, xmm2
        movsd xmm1, xmm0
        movupd dqword[r15 - 36], xmm1
        movaps xmm0, xmm4
        addss xmm0, xmm3
        mulss xmm0, xmm5
        movss dword[r15 - 56], xmm0
        subss xmm4, xmm3
        mulss xmm4, xmm5
        movss dword[r15 - 60], xmm4
        mov rdi, r15
        call iter_54
        mov rdi, rbx
        call iter_54
        add r15, -64
        jmp vorbis_library_LBB9_252
vorbis_library_LBB9_254:
        mov r11, qword[rbp - 48]
        mov r10, qword[rbp - 184]
        mov rax, qword[r11 + 8*r10 + 1480]
        mov rcx, qword[rbp - 320]
        mov r8, qword[rbp - 192]
        add rcx, r8
        mov r14, qword[rbp - 304]
        lea rdx, [r8 + r14]
        mov r9, qword[rbp - 208]
vorbis_library_LBB9_255:
        cmp rcx, r8
        jb vorbis_library_LBB9_257
        movzx esi, word[rax]
        mov rdi, qword[rbp - 56]
        movss xmm0, dword[rdi + 4*rsi]
        movss dword[rdx], xmm0
        movss xmm0, dword[rdi + 4*rsi + 4]
        movss dword[rdx - 4], xmm0
        movss xmm0, dword[rdi + 4*rsi + 8]
        movss dword[rcx + 12], xmm0
        movss xmm0, dword[rdi + 4*rsi + 12]
        movss dword[rcx + 8], xmm0
        movzx esi, word[rax + 2]
        movss xmm0, dword[rdi + 4*rsi]
        movss dword[rdx - 8], xmm0
        movss xmm0, dword[rdi + 4*rsi + 4]
        movss dword[rdx - 12], xmm0
        movss xmm0, dword[rdi + 4*rsi + 8]
        movss dword[rcx + 4], xmm0
        movss xmm0, dword[rdi + 4*rsi + 12]
        movss dword[rcx], xmm0
        add rax, 4
        add rcx, -16
        add rdx, -16
        jmp vorbis_library_LBB9_255
vorbis_library_LBB9_257:
        mov rax, qword[r11 + 8*r10 + 1448]
        add rax, 12
        mov rcx, qword[rbp - 224]
        add rcx, r8
        mov rdx, r8
        mov rsi, qword[rbp - 144]
vorbis_library_LBB9_258:
        cmp rdx, rcx
        jae vorbis_library_LBB9_260
        movss xmm1, dword[rdx]
        movss xmm0, dword[rdx + 4]
        movss xmm2, dword[rcx + 8]
        movss xmm3, dword[rcx + 12]
        movaps xmm4, xmm1
        subss xmm4, xmm2
        movaps xmm5, xmm0
        addss xmm5, xmm3
        movss xmm6, dword[rax - 12]
        movss xmm7, dword[rax - 8]
        movaps xmm8, xmm4
        mulss xmm8, xmm7
        mulss xmm7, xmm5
        mulss xmm5, xmm6
        addss xmm5, xmm8
        mulss xmm4, xmm6
        subss xmm7, xmm4
        addss xmm1, xmm2
        subss xmm0, xmm3
        movaps xmm2, xmm1
        addss xmm2, xmm5
        movss dword[rdx], xmm2
        movaps xmm2, xmm0
        addss xmm2, xmm7
        movss dword[rdx + 4], xmm2
        subss xmm1, xmm5
        movss dword[rcx + 8], xmm1
        subss xmm7, xmm0
        movss dword[rcx + 12], xmm7
        movss xmm1, dword[rdx + 8]
        movss xmm0, dword[rdx + 12]
        movss xmm2, dword[rcx]
        movss xmm3, dword[rcx + 4]
        movaps xmm4, xmm1
        subss xmm4, xmm2
        movaps xmm5, xmm0
        addss xmm5, xmm3
        movss xmm6, dword[rax - 4]
        movss xmm7, dword[rax]
        movaps xmm8, xmm4
        mulss xmm8, xmm7
        mulss xmm7, xmm5
        mulss xmm5, xmm6
        addss xmm5, xmm8
        mulss xmm4, xmm6
        subss xmm7, xmm4
        addss xmm1, xmm2
        subss xmm0, xmm3
        movaps xmm2, xmm1
        addss xmm2, xmm5
        movss dword[rdx + 8], xmm2
        movaps xmm2, xmm0
        addss xmm2, xmm7
        movss dword[rdx + 12], xmm2
        subss xmm1, xmm5
        movss dword[rcx], xmm1
        subss xmm7, xmm0
        movss dword[rcx + 4], xmm7
        add rdx, 16
        add rax, 16
        add rcx, -16
        jmp vorbis_library_LBB9_258
vorbis_library_LBB9_260:
        mov rax, qword[r11 + 8*r10 + 1432]
        add qword[rbp - 56], -4
        add rax, -4
        lea rcx, [r8 - 32]
vorbis_library_LBB9_261:
        lea rdx, [rcx + rsi]
        cmp rdx, r8
        jb vorbis_library_LBB9_263
        movss xmm0, dword[rax + rsi - 4]
        movss xmm1, dword[rax + rsi]
        movss xmm2, dword[rcx + rsi + 24]
        movss xmm3, dword[rcx + rsi + 28]
        movaps xmm4, xmm2
        mulss xmm4, xmm1
        mulss xmm1, xmm3
        mulss xmm3, xmm0
        subss xmm4, xmm3
        movaps xmm5, dqword[vorbis_library_LCPI9_0]
        xorps xmm2, xmm5
        mulss xmm2, xmm0
        subss xmm2, xmm1
        movss dword[r9 - 12], xmm4
        xorps xmm4, xmm5
        mov rdi, qword[rbp - 56]
        movss dword[rdi + rsi], xmm4
        movss dword[r9 + rsi - 12], xmm2
        mov rdx, qword[rbp - 176]
        movss dword[rdi + 4*rdx], xmm2
        movss xmm0, dword[rax + rsi - 12]
        movss xmm1, dword[rax + rsi - 8]
        movss xmm2, dword[rcx + rsi + 16]
        movss xmm3, dword[rcx + rsi + 20]
        movaps xmm4, xmm2
        mulss xmm4, xmm1
        mulss xmm1, xmm3
        mulss xmm3, xmm0
        subss xmm4, xmm3
        xorps xmm2, xmm5
        mulss xmm2, xmm0
        subss xmm2, xmm1
        movss dword[r9 - 8], xmm4
        xorps xmm4, xmm5
        movss dword[rdi + rsi - 4], xmm4
        movss dword[r9 + rsi - 8], xmm2
        movss dword[rdi + 4*rdx - 4], xmm2
        movss xmm0, dword[rax + rsi - 20]
        movss xmm1, dword[rax + rsi - 16]
        movss xmm2, dword[rcx + rsi + 8]
        movss xmm3, dword[rcx + rsi + 12]
        movaps xmm4, xmm2
        mulss xmm4, xmm1
        mulss xmm1, xmm3
        mulss xmm3, xmm0
        subss xmm4, xmm3
        xorps xmm2, xmm5
        mulss xmm2, xmm0
        subss xmm2, xmm1
        movss dword[r9 - 4], xmm4
        xorps xmm4, xmm5
        movss dword[rdi + rsi - 8], xmm4
        movss dword[r9 + rsi - 4], xmm2
        movss dword[rdi + 4*rdx - 8], xmm2
        movss xmm0, dword[rax + rsi - 28]
        movss xmm1, dword[rax + rsi - 24]
        movss xmm2, dword[rcx + rsi]
        movss xmm3, dword[rcx + rsi + 4]
        movaps xmm4, xmm2
        mulss xmm4, xmm1
        mulss xmm1, xmm3
        mulss xmm3, xmm0
        subss xmm4, xmm3
        xorps xmm2, xmm5
        mulss xmm2, xmm0
        subss xmm2, xmm1
        movss dword[r9], xmm4
        xorps xmm4, xmm5
        movss dword[rdi + rsi - 12], xmm4
        movss dword[r9 + rsi], xmm2
        movss dword[rdi + 4*rdx - 12], xmm2
        add r9, 16
        add rdi, -16
        mov qword[rbp - 56], rdi
        add rax, -32
        add rcx, -32
        jmp vorbis_library_LBB9_261
vorbis_library_LBB9_263:
        mov eax, dword[rbp - 160]
        mov dword[r11 + 148], eax
        mov rcx, qword[rbp - 168]
        inc rcx
        mov eax, dword[r11 + 4]
        jmp vorbis_library_LBB9_191
vorbis_library_LBB9_264:
        mov rdi, r11
        call flush_packet
        mov rsi, qword[rbp - 48]
        cmp byte[rsi + 1765], 0
        je vorbis_library_LBB9_266
        mov eax, dword[rbp - 236]
        mov dword[rsi + 1408], eax
        mov edi, dword[rbp - 200]
        mov rax, qword[rbp - 176]
        sub eax, edi
        mov dword[rsi + 1800], eax
        mov dword[rsi + 1412], 1
        mov byte[rsi + 1765], 0
        mov edx, dword[rbp - 148]
        mov r9d, dword[rbp - 196]
vorbis_library_LBB9_271:
        mov eax, dword[rsi + 1412]
        mov ecx, dword[rsi + 1776]
        cmp ecx, dword[rsi + 1792]
        jne vorbis_library_LBB9_277
        test eax, eax
        je vorbis_library_LBB9_276
        test byte[rsi + 1763], 4
        je vorbis_library_LBB9_276
        mov ecx, dword[rsi + 1408]
        mov eax, dword[rsi + 1796]
        mov r8d, edx
        mov edx, edi
        sub edx, r8d
        add edx, ecx
        cmp eax, edx
        mov edx, r8d
        jae vorbis_library_LBB9_276
        mov r8d, edx
        xor edx, edx
        sub eax, ecx
        cmovb eax, edx
        add eax, r8d
        cmp eax, edi
        cmovge eax, edi
        mov rcx, qword[rbp - 216]
        mov dword[rcx], eax
        add dword[rsi + 1408], eax
        jmp vorbis_library_LBB9_281
vorbis_library_LBB9_5:
        mov dword[rdi + 156], 21
vorbis_library_LBB9_1:
        xor eax, eax
        jmp vorbis_library_LBB9_282
vorbis_library_LBB9_277:
        test eax, eax
        mov rcx, qword[rbp - 216]
        je vorbis_library_LBB9_280
        mov eax, dword[rsi + 1408]
        jmp vorbis_library_LBB9_279
vorbis_library_LBB9_276:
        mov eax, edx
        sub eax, dword[rbp - 112]
        add eax, dword[rsi + 1796]
        mov dword[rsi + 1412], 1
        mov rcx, qword[rbp - 216]
vorbis_library_LBB9_279:
        sub r9d, edx
        add r9d, eax
        mov dword[rsi + 1408], r9d
vorbis_library_LBB9_280:
        mov dword[rcx], edi
vorbis_library_LBB9_281:
        push 1
        pop rax
vorbis_library_LBB9_282:
        add rsp, 2760
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
vorbis_library_LBB9_266:
        mov eax, dword[rsi + 1800]
        test eax, eax
        mov edi, dword[rbp - 200]
        mov r9d, dword[rbp - 196]
        je vorbis_library_LBB9_267
        mov edx, r9d
        mov r8d, dword[rbp - 148]
        sub edx, r8d
        mov ecx, eax
        sub ecx, edx
        jge vorbis_library_LBB9_269
        add r8d, eax
        mov rax, qword[rbp - 280]
        mov dword[rax], r8d
        and dword[rsi + 1800], 0
        mov edx, r8d
        jmp vorbis_library_LBB9_271
vorbis_library_LBB9_267:
        mov edx, dword[rbp - 148]
        jmp vorbis_library_LBB9_271
vorbis_library_LBB9_269:
        mov dword[rsi + 1800], ecx
        mov rax, qword[rbp - 280]
        mov dword[rax], r9d
        mov edx, r9d
        jmp vorbis_library_LBB9_271
get8_packet:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call get8_packet_raw
        and dword[rbx + 1784], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
vorbis_finish_frame:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        mov eax, ecx
        mov ecx, dword[rdi + 1272]
        test ecx, ecx
        je vorbis_library_LBB11_1
        lea r9d, [rcx + rcx]
        mov r8d, 1464
        cmp r9d, dword[rdi + 168]
        je vorbis_library_LBB11_10
        mov r8d, 1472
        cmp r9d, dword[rdi + 172]
        jne vorbis_library_LBB11_9
vorbis_library_LBB11_10:
        mov r9, qword[rdi + r8]
        test r9, r9
        je vorbis_library_LBB11_9
        mov r8d, dword[rdi + 4]
        mov dword[rbp - 44], edx
        movsxd r10, edx
        xor r11d, r11d
        test ecx, ecx
        mov ebx, 0
        cmovg ebx, ecx
        test r8d, r8d
        cmovle r8d, r11d
        mov qword[rbp - 56], rcx
        lea r14d, [rcx - 1]
        shl r10, 2
        mov edx, esi
vorbis_library_LBB11_12:
        cmp r11, r8
        je vorbis_library_LBB11_2
        mov r15d, r14d
        xor r12d, r12d
vorbis_library_LBB11_14:
        cmp rbx, r12
        je vorbis_library_LBB11_16
        mov r13, qword[rdi + 8*r11 + 888]
        add r13, r10
        movss xmm0, dword[r13 + 4*r12]
        mulss xmm0, dword[r9 + 4*r12]
        mov rcx, qword[rdi + 8*r11 + 1144]
        movss xmm1, dword[rcx + 4*r12]
        movsxd r15, r15d
        mulss xmm1, dword[r9 + 4*r15]
        addss xmm1, xmm0
        movss dword[r13 + 4*r12], xmm1
        inc r12
        dec r15d
        jmp vorbis_library_LBB11_14
vorbis_library_LBB11_16:
        inc r11
        jmp vorbis_library_LBB11_12
vorbis_library_LBB11_1:
        mov qword[rbp - 56], rcx
        mov dword[rbp - 44], edx
        mov r9d, dword[rdi + 4]
        xor r8d, r8d
        test r9d, r9d
        cmovg r8d, r9d
        mov edx, esi
vorbis_library_LBB11_2:
        mov ecx, edx
        sub ecx, eax
        mov dword[rdi + 1272], ecx
        movsxd r9, eax
        movsxd r10, edx
        lea r11, [4*r9]
        xor ebx, ebx
vorbis_library_LBB11_3:
        cmp rbx, r8
        je vorbis_library_LBB11_18
        xor r14d, r14d
vorbis_library_LBB11_5:
        lea rcx, [r9 + r14]
        cmp rcx, r10
        jge vorbis_library_LBB11_17
        mov rcx, qword[rdi + 8*rbx + 888]
        add rcx, r11
        movss xmm0, dword[rcx + 4*r14]
        mov rcx, qword[rdi + 8*rbx + 1144]
        movss dword[rcx + 4*r14], xmm0
        inc r14
        jmp vorbis_library_LBB11_5
vorbis_library_LBB11_17:
        inc rbx
        jmp vorbis_library_LBB11_3
vorbis_library_LBB11_18:
        cmp dword[rbp - 56], 0
        je vorbis_library_LBB11_9
        cmp edx, eax
        cmovl eax, edx
        sub eax, dword[rbp - 44]
        add dword[rdi + 1804], eax
        jmp vorbis_library_LBB11_20
vorbis_library_LBB11_9:
        xor eax, eax
vorbis_library_LBB11_20:
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stb_vorbis_open_pushdata:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1912
        mov rbx, rcx
        mov r14, rdx
        mov r12d, esi
        mov r15, rdi
        lea r13, [rbp - 1944]
        mov rdi, r13
        mov rsi, r8
        call vorbis_init
        mov qword[r13 + 64], r15
        movsxd rax, r12d
        add rax, r15
        mov qword[r13 + 80], rax
        mov byte[r13 + 92], 1
        mov rdi, r13
        call start_decoder
        test eax, eax
        je vorbis_library_LBB12_1
        lea rdi, [rbp - 1944]
        call vorbis_alloc
        xor edx, edx
        test rax, rax
        je vorbis_library_LBB12_6
        lea rsi, [rbp - 1944]
        mov ecx, 1904
        mov rdi, rax
        rep movsb
        mov ecx, dword[rax + 64]
        sub ecx, r15d
        mov dword[r14], ecx
        jmp vorbis_library_LBB12_8
vorbis_library_LBB12_1:
        cmp dword[rbp - 1792], 0
        jne vorbis_library_LBB12_2
        mov edx, dword[rbp - 1788]
        jmp vorbis_library_LBB12_4
vorbis_library_LBB12_6:
        xor eax, eax
        jmp vorbis_library_LBB12_9
vorbis_library_LBB12_2:
        push 1
        pop rdx
vorbis_library_LBB12_4:
        xor eax, eax
vorbis_library_LBB12_8:
        mov dword[rbx], edx
vorbis_library_LBB12_9:
        add rsp, 1912
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
vorbis_init:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        mov edx, 1904
        xor esi, esi
        call memset
        test r14, r14
        je vorbis_library_LBB13_2
        movups xmm0, dqword[r14]
        movups dqword[rbx + 128], xmm0
        mov eax, dword[rbx + 136]
        and eax, -8
        mov dword[rbx + 136], eax
        mov dword[rbx + 148], eax
vorbis_library_LBB13_2:
        and qword[rbx + 152], 0
        and qword[rbx + 64], 0
        and qword[rbx + 184], 0
        or dword[rbx + 1808], -1
        and dword[rbx + 60], 0
        and qword[rbx + 48], 0
        pop rbx
        pop r14
        pop rbp
        ret
start_decoder:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1080
        mov rbx, rdi
        mov byte[rdi + 1765], 1
        call start_page
        xor r15d, r15d
        test eax, eax
        je vorbis_library_LBB14_371
        movzx eax, byte[rbx + 1763]
        test al, 2
        je vorbis_library_LBB14_2
        test al, 4
        jne vorbis_library_LBB14_2
        test al, 1
        jne vorbis_library_LBB14_2
        cmp dword[rbx + 1504], 1
        jne vorbis_library_LBB14_2
        movzx eax, byte[rbx + 1508]
        cmp eax, 30
        je vorbis_library_LBB14_15
        cmp eax, 64
        jne vorbis_library_LBB14_2
        lea r14, [rbp - 84]
        push 6
        pop rdx
        mov rdi, rbx
        mov rsi, r14
        call getn
        cmp dword[r14], 1752394086
        jne vorbis_library_LBB14_2
        cmp byte[rbp - 80], 101
        jne vorbis_library_LBB14_2
        test eax, eax
        je vorbis_library_LBB14_2
        cmp byte[rbp - 79], 97
        jne vorbis_library_LBB14_2
        mov rdi, rbx
        call get8
        cmp al, 100
        jne vorbis_library_LBB14_2
        mov rdi, rbx
        call get8
        test al, al
        jne vorbis_library_LBB14_2
        mov dword[rbx + 156], 38
        jmp vorbis_library_LBB14_371
vorbis_library_LBB14_15:
        mov rdi, rbx
        call get8
        cmp al, 1
        jne vorbis_library_LBB14_2
        lea rsi, [rbp - 84]
        push 6
        pop rdx
        mov rdi, rbx
        call getn
        test eax, eax
        je vorbis_library_LBB14_17
        lea rdi, [rbp - 84]
        call vorbis_validate
        test eax, eax
        je vorbis_library_LBB14_2
        mov rdi, rbx
        call get32
        test eax, eax
        je vorbis_library_LBB14_20
vorbis_library_LBB14_2:
        mov dword[rbx + 156], 34
vorbis_library_LBB14_371:
        mov eax, r15d
        add rsp, 1080
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
vorbis_library_LBB14_17:
        mov dword[rbx + 156], 10
        jmp vorbis_library_LBB14_371
vorbis_library_LBB14_20:
        mov rdi, rbx
        call get8
        movzx ecx, al
        mov dword[rbx + 4], ecx
        test cl, cl
        je vorbis_library_LBB14_2
        cmp al, 17
        jb vorbis_library_LBB14_23
        mov dword[rbx + 156], 5
        jmp vorbis_library_LBB14_371
vorbis_library_LBB14_23:
        mov rdi, rbx
        call get32
        mov dword[rbx], eax
        test eax, eax
        je vorbis_library_LBB14_2
        mov rdi, rbx
        call get32
        mov rdi, rbx
        call get32
        mov rdi, rbx
        call get32
        mov rdi, rbx
        call get8
        movzx esi, al
        mov edx, esi
        and edx, 15
        shr esi, 4
        push 1
        pop r8
        mov edi, r8d
        mov ecx, edx
        shl edi, cl
        mov ecx, esi
        shl r8d, cl
        mov dword[rbx + 168], edi
        mov dword[rbx + 172], r8d
        lea ecx, [rdx - 14]
        cmp ecx, -9
        jbe vorbis_library_LBB14_25
        add al, 32
        jns vorbis_library_LBB14_25
        cmp edx, esi
        jbe vorbis_library_LBB14_28
vorbis_library_LBB14_25:
        mov dword[rbx + 156], 20
        jmp vorbis_library_LBB14_371
vorbis_library_LBB14_28:
        mov rdi, rbx
        call get8
        test al, 1
        je vorbis_library_LBB14_2
        mov rdi, rbx
        call start_page
        test eax, eax
        je vorbis_library_LBB14_371
        mov rdi, rbx
        call start_packet
        test eax, eax
        je vorbis_library_LBB14_371
        mov rdi, rbx
        call next_segment
        test eax, eax
        je vorbis_library_LBB14_371
        mov rdi, rbx
        call get8_packet
        cmp eax, 3
        jne vorbis_library_LBB14_25
        xor r15d, r15d
vorbis_library_LBB14_34:
        cmp r15, 6
        je vorbis_library_LBB14_36
        mov rdi, rbx
        call get8_packet
        mov byte[rbp + r15 - 84], al
        inc r15
        jmp vorbis_library_LBB14_34
vorbis_library_LBB14_36:
        lea rdi, [rbp - 84]
        call vorbis_validate
        test eax, eax
        je vorbis_library_LBB14_37
        mov rdi, rbx
        call get32_packet
        mov r15d, eax
        lea esi, [r15 + 1]
        mov rdi, rbx
        call setup_malloc
        mov qword[rbx + 24], rax
        xor r12d, r12d
        test r15d, r15d
        mov r13d, 0
        cmovg r13d, r15d
vorbis_library_LBB14_39:
        cmp r13, r12
        je vorbis_library_LBB14_41
        mov rdi, rbx
        call get8_packet
        mov rcx, qword[rbx + 24]
        mov byte[rcx + r12], al
        inc r12
        jmp vorbis_library_LBB14_39
vorbis_library_LBB14_41:
        mov rax, qword[rbx + 24]
        movsxd rcx, r15d
        mov byte[rax + rcx], 0
        mov rdi, rbx
        call get32_packet
        mov dword[rbx + 32], eax
        lea esi, [8*rax]
        mov rdi, rbx
        call setup_malloc
        mov qword[rbx + 40], rax
        xor r12d, r12d
vorbis_library_LBB14_42:
        movsxd rax, dword[rbx + 32]
        mov rdi, rbx
        cmp r12, rax
        jge vorbis_library_LBB14_47
        call get32_packet
        mov r15d, eax
        lea esi, [r15 + 1]
        mov rdi, rbx
        call setup_malloc
        mov rcx, qword[rbx + 40]
        mov qword[rcx + 8*r12], rax
        test r15d, r15d
        mov r13d, 0
        cmovg r13d, r15d
        xor r14d, r14d
vorbis_library_LBB14_44:
        cmp r13, r14
        je vorbis_library_LBB14_46
        mov rdi, rbx
        call get8_packet
        mov rcx, qword[rbx + 40]
        mov rcx, qword[rcx + 8*r12]
        mov byte[rcx + r14], al
        inc r14
        jmp vorbis_library_LBB14_44
vorbis_library_LBB14_46:
        mov rax, qword[rbx + 40]
        mov rax, qword[rax + 8*r12]
        movsxd rcx, r15d
        mov byte[rax + rcx], 0
        inc r12
        jmp vorbis_library_LBB14_42
vorbis_library_LBB14_47:
        call get8_packet
        test al, 1
        jne vorbis_library_LBB14_48
vorbis_library_LBB14_37:
        mov dword[rbx + 156], 20
vorbis_library_LBB14_301:
        xor r15d, r15d
        jmp vorbis_library_LBB14_371
vorbis_library_LBB14_48:
        movzx esi, byte[rbx + 1764]
        mov rdi, rbx
        call skip
        mov byte[rbx + 1764], 0
vorbis_library_LBB14_49:
        mov rdi, rbx
        call next_segment
        mov r15d, eax
        mov rdi, rbx
        mov esi, eax
        call skip
        mov byte[rbx + 1764], 0
        test r15d, r15d
        jne vorbis_library_LBB14_49
        mov rdi, rbx
        call start_packet
        xor r15d, r15d
        test eax, eax
        je vorbis_library_LBB14_371
        cmp byte[rbx + 92], 0
        je vorbis_library_LBB14_52
        mov rdi, rbx
        call is_whole_packet_present
        test eax, eax
        je vorbis_library_LBB14_58
vorbis_library_LBB14_52:
        xor eax, eax
        push 8
        pop rcx
        lea rdx, [crc_table]
vorbis_library_LBB14_53:
        cmp rax, 256
        je vorbis_library_LBB14_60
        mov esi, eax
        shl esi, 24
        mov edi, ecx
vorbis_library_LBB14_55:
        sub edi, 1
        jb vorbis_library_LBB14_59
        lea r8d, [rsi + rsi]
        sar esi, 31
        and esi, 79764919
        xor esi, r8d
        jmp vorbis_library_LBB14_55
vorbis_library_LBB14_59:
        mov dword[rdx + 4*rax], esi
        inc rax
        jmp vorbis_library_LBB14_53
vorbis_library_LBB14_60:
        mov rdi, rbx
        call get8_packet
        cmp eax, 5
        jne vorbis_library_LBB14_37
        xor r15d, r15d
vorbis_library_LBB14_62:
        cmp r15, 6
        je vorbis_library_LBB14_64
        mov rdi, rbx
        call get8_packet
        mov byte[rbp + r15 - 84], al
        inc r15
        jmp vorbis_library_LBB14_62
vorbis_library_LBB14_64:
        lea rdi, [rbp - 84]
        call vorbis_validate
        test eax, eax
        je vorbis_library_LBB14_37
        push 8
        pop rsi
        mov rdi, rbx
        call get_bits
        inc eax
        mov dword[rbx + 176], eax
        imul esi, eax, 2120
        mov rdi, rbx
        call setup_malloc
        mov qword[rbx + 184], rax
        test rax, rax
        je vorbis_library_LBB14_66
        movsxd rcx, dword[rbx + 176]
        imul rdx, rcx, 2120
        mov rdi, rax
        xor esi, esi
        call memset
        push 48
        pop rax
        mov qword[rbp - 104], rax
        mov qword[rbp - 96], 0
vorbis_library_LBB14_68:
        movsxd rax, dword[rbx + 176]
        cmp qword[rbp - 96], rax
        jge vorbis_library_LBB14_239
        mov rax, qword[rbx + 184]
        mov qword[rbp - 56], rax
        mov rdi, rbx
        push 8
        pop rsi
        call get_bits
        cmp al, 66
        jne vorbis_library_LBB14_37
        mov rdi, rbx
        push 8
        pop rsi
        call get_bits
        cmp al, 67
        jne vorbis_library_LBB14_37
        mov rdi, rbx
        push 8
        pop rsi
        call get_bits
        cmp al, 86
        jne vorbis_library_LBB14_37
        imul r13, qword[rbp - 96], 2120
        add r13, qword[rbp - 56]
        mov rdi, rbx
        push 8
        pop r14
        mov esi, r14d
        call get_bits
        mov r15d, eax
        mov rdi, rbx
        mov esi, r14d
        call get_bits
        shl eax, 8
        mov ecx, 255
        and r15d, ecx
        or r15d, eax
        mov dword[r13], r15d
        mov rdi, rbx
        mov esi, r14d
        call get_bits
        mov r15d, eax
        mov rdi, rbx
        mov esi, r14d
        call get_bits
        mov r12d, eax
        mov rdi, rbx
        mov esi, r14d
        call get_bits
        shl eax, 16
        shl r12d, 8
        movzx ecx, r12w
        or ecx, eax
        mov eax, 255
        and r15d, eax
        or r15d, ecx
        mov dword[r13 + 4], r15d
        mov rdi, rbx
        push 1
        pop rsi
        call get_bits
        mov r12d, eax
        test eax, eax
        je vorbis_library_LBB14_74
        xor eax, eax
        jmp vorbis_library_LBB14_75
vorbis_library_LBB14_74:
        mov rdi, rbx
        push 1
        pop rsi
        call get_bits
vorbis_library_LBB14_75:
        mov byte[r13 + 27], al
        cmp dword[r13], 0
        jne vorbis_library_LBB14_77
        cmp dword[r13 + 4], 0
        jne vorbis_library_LBB14_37
vorbis_library_LBB14_77:
        mov esi, dword[r13 + 4]
        mov rdi, rbx
        test al, al
        je vorbis_library_LBB14_79
        call setup_temp_malloc
        mov qword[rbp - 48], rax
        jmp vorbis_library_LBB14_80
vorbis_library_LBB14_79:
        call setup_malloc
        mov qword[rbp - 48], rax
        mov qword[r13 + 8], rax
vorbis_library_LBB14_80:
        cmp qword[rbp - 48], 0
        je vorbis_library_LBB14_66
        test r12d, r12d
        je vorbis_library_LBB14_82
        mov rdi, rbx
        push 5
        pop rsi
        call get_bits
        mov r15d, eax
        inc r15d
        mov dword[rbp - 64], 0
        xor r12d, r12d
vorbis_library_LBB14_89:
        mov esi, dword[r13 + 4]
        mov edi, esi
        sub edi, r12d
        jle vorbis_library_LBB14_95
        call ilog
        mov rdi, rbx
        mov esi, eax
        call get_bits
        cmp r15d, 32
        jge vorbis_library_LBB14_37
        lea r14d, [rax + r12]
        cmp r14d, dword[r13 + 4]
        jg vorbis_library_LBB14_37
        movsxd rdi, r12d
        add rdi, qword[rbp - 48]
        movsxd rdx, eax
        mov esi, r15d
        call memset
        inc r15d
        mov r12d, r14d
        jmp vorbis_library_LBB14_89
vorbis_library_LBB14_82:
        xor r15d, r15d
        mov dword[rbp - 64], 0
vorbis_library_LBB14_83:
        movsxd rsi, dword[r13 + 4]
        cmp r15, rsi
        jge vorbis_library_LBB14_95
        cmp byte[r13 + 27], 0
        je vorbis_library_LBB14_86
        mov rdi, rbx
        push 1
        pop rsi
        call get_bits
        test eax, eax
        je vorbis_library_LBB14_93
vorbis_library_LBB14_86:
        mov rdi, rbx
        push 5
        pop rsi
        call get_bits
        inc al
        mov rcx, qword[rbp - 48]
        mov byte[rcx + r15], al
        cmp al, 32
        je vorbis_library_LBB14_37
        inc dword[rbp - 64]
        jmp vorbis_library_LBB14_94
vorbis_library_LBB14_93:
        mov rax, qword[rbp - 48]
        mov byte[rax + r15], -1
vorbis_library_LBB14_94:
        inc r15
        jmp vorbis_library_LBB14_83
vorbis_library_LBB14_95:
        cmp byte[r13 + 27], 0
        je vorbis_library_LBB14_103
        mov eax, esi
        sar eax, 2
        cmp dword[rbp - 64], eax
        jge vorbis_library_LBB14_97
        lea rax, [r13 + 2112]
        mov qword[rbp - 72], rax
        mov eax, dword[rbp - 64]
        mov dword[r13 + 2112], eax
        test eax, eax
        je vorbis_library_LBB14_107
        mov rdi, rbx
        mov esi, dword[rbp - 64]
        call setup_malloc
        mov qword[r13 + 8], rax
        test rax, rax
        je vorbis_library_LBB14_66
        mov esi, dword[r13 + 2112]
        shl esi, 2
        mov rdi, rbx
        call setup_temp_malloc
        mov qword[r13 + 40], rax
        test rax, rax
        je vorbis_library_LBB14_66
        mov rax, qword[rbp - 72]
        mov esi, dword[rax]
        shl esi, 2
        mov rdi, rbx
        call setup_temp_malloc
        test rax, rax
        je vorbis_library_LBB14_66
        mov r12, rax
        mov rax, qword[rbp - 72]
        mov eax, dword[rax]
        shl eax, 3
        jmp vorbis_library_LBB14_114
vorbis_library_LBB14_97:
        cmp esi, dword[rbx + 16]
        jle vorbis_library_LBB14_99
        mov dword[rbx + 16], esi
vorbis_library_LBB14_99:
        mov rdi, rbx
        call setup_malloc
        mov qword[r13 + 8], rax
        test rax, rax
        je vorbis_library_LBB14_66
        movsxd rdx, dword[r13 + 4]
        mov rdi, rax
        mov rsi, qword[rbp - 48]
        call memcpy
        cmp qword[rbx + 128], 0
        je vorbis_library_LBB14_102
        mov eax, dword[r13 + 4]
        add eax, 7
        and eax, -8
        add dword[rbx + 148], eax
vorbis_library_LBB14_102:
        mov rax, qword[r13 + 8]
        mov qword[rbp - 48], rax
        mov byte[r13 + 27], 0
vorbis_library_LBB14_103:
        mov esi, dword[r13 + 4]
        xor eax, eax
        test esi, esi
        mov ecx, 0
        cmovg ecx, esi
        xor edx, edx
vorbis_library_LBB14_104:
        cmp rcx, rax
        je vorbis_library_LBB14_108
        mov rdi, qword[rbp - 48]
        mov dil, byte[rdi + rax]
        add dil, -11
        cmp dil, -12
        adc edx, 0
        inc rax
        jmp vorbis_library_LBB14_104
vorbis_library_LBB14_108:
        mov dword[r13 + 2112], edx
        shl esi, 2
        mov rdi, rbx
        call setup_malloc
        mov qword[r13 + 40], rax
        test rax, rax
        je vorbis_library_LBB14_66
        lea rax, [r13 + 2112]
        mov qword[rbp - 72], rax
        mov r15d, dword[r13 + 4]
        xor r12d, r12d
vorbis_library_LBB14_116:
        mov edx, 128
        lea rdi, [rbp - 1120]
        xor esi, esi
        call memset
        test r15d, r15d
        mov ecx, 0
        cmovg ecx, r15d
        xor eax, eax
vorbis_library_LBB14_117:
        cmp rcx, rax
        je vorbis_library_LBB14_121
        mov rdx, qword[rbp - 48]
        cmp byte[rdx + rax], -1
        jne vorbis_library_LBB14_120
        inc rax
        jmp vorbis_library_LBB14_117
vorbis_library_LBB14_120:
        mov ecx, eax
vorbis_library_LBB14_121:
        cmp ecx, r15d
        jne vorbis_library_LBB14_122
vorbis_library_LBB14_140:
        mov rax, qword[rbp - 72]
        mov eax, dword[rax]
        test eax, eax
        je vorbis_library_LBB14_168
        lea esi, [4*rax + 4]
        mov rdi, rbx
        call setup_malloc
        mov qword[r13 + 2096], rax
        test rax, rax
        je vorbis_library_LBB14_66
        mov eax, dword[r13 + 2112]
        lea esi, [4*rax + 4]
        mov rdi, rbx
        call setup_malloc
        mov qword[r13 + 2104], rax
        test rax, rax
        je vorbis_library_LBB14_66
        mov rcx, rax
        add rcx, 4
        mov qword[r13 + 2104], rcx
        or dword[rax], -1
        cmp byte[r13 + 27], 0
        je vorbis_library_LBB14_147
        xor eax, eax
vorbis_library_LBB14_145:
        mov rcx, qword[rbp - 72]
        movsxd rsi, dword[rcx]
        cmp rax, rsi
        jge vorbis_library_LBB14_153
        mov rcx, qword[r13 + 40]
        mov ecx, dword[rcx + 4*rax]
        bswap ecx
        mov edx, ecx
        shr edx, 4
        mov esi, 252645135
        and edx, esi
        and ecx, esi
        shl ecx, 4
        or ecx, edx
        mov edx, ecx
        mov esi, 858993459
        and edx, esi
        shr ecx, 2
        and ecx, esi
        lea ecx, [rcx + 4*rdx]
        mov edx, ecx
        mov esi, 1431655765
        and edx, esi
        shr ecx, 1
        and ecx, esi
        lea ecx, [rcx + 2*rdx]
        mov rdx, qword[r13 + 2096]
        mov dword[rdx + 4*rax], ecx
        inc rax
        jmp vorbis_library_LBB14_145
vorbis_library_LBB14_122:
        mov eax, ecx
        cmp byte[r13 + 27], 0
        mov rdx, qword[r13 + 40]
        je vorbis_library_LBB14_123
        mov rsi, qword[rbp - 48]
        mov sil, byte[rsi + rax]
        and dword[rdx], 0
        mov rdx, qword[r13 + 8]
        mov byte[rdx], sil
        mov dword[r12], ecx
        jmp vorbis_library_LBB14_125
vorbis_library_LBB14_123:
        and dword[rdx + 4*rax], 0
vorbis_library_LBB14_125:
        mov rcx, qword[rbp - 48]
        movzx edx, byte[rcx + rax]
        push 31
        pop rcx
        xor esi, esi
vorbis_library_LBB14_126:
        cmp rdx, rsi
        je vorbis_library_LBB14_127
        push 1
        pop rdi
        shl edi, cl
        mov dword[rbp + 4*rsi - 1116], edi
        inc rsi
        dec ecx
        jmp vorbis_library_LBB14_126
vorbis_library_LBB14_127:
        push 1
        pop rdx
vorbis_library_LBB14_128:
        lea ecx, [rax + 1]
        cmp r15d, ecx
        jle vorbis_library_LBB14_140
        mov rcx, qword[rbp - 48]
        movzx ecx, byte[rcx + rax + 1]
        inc rax
        cmp ecx, 255
        je vorbis_library_LBB14_128
        mov r8d, ecx
vorbis_library_LBB14_131:
        mov esi, r8d
        sub r8d, 1
        jb vorbis_library_LBB14_37
        mov r9d, esi
        mov edi, dword[rbp + 4*r9 - 1120]
        test edi, edi
        je vorbis_library_LBB14_131
        and dword[rbp + 4*r9 - 1120], 0
        mov r8d, edi
        bswap r8d
        mov r9d, r8d
        shr r9d, 4
        mov r10d, 252645135
        and r9d, r10d
        and r8d, r10d
        shl r8d, 4
        or r8d, r9d
        mov r9d, r8d
        mov r10d, 858993459
        and r9d, r10d
        shr r8d, 2
        and r8d, r10d
        lea r8d, [r8 + 4*r9]
        mov r9d, r8d
        mov r10d, 1431655765
        and r9d, r10d
        shr r8d, 1
        and r8d, r10d
        lea r8d, [r8 + 2*r9]
        cmp byte[r13 + 27], 0
        mov r9, qword[r13 + 40]
        je vorbis_library_LBB14_134
        mov r10d, edx
        mov dword[r9 + 4*r10], r8d
        mov r8, qword[r13 + 8]
        mov byte[r8 + r10], cl
        mov dword[r12 + 4*r10], eax
        jmp vorbis_library_LBB14_136
vorbis_library_LBB14_134:
        mov dword[r9 + 4*rax], r8d
vorbis_library_LBB14_136:
        inc edx
        mov rcx, qword[rbp - 48]
        movzx r8d, byte[rcx + rax]
        cmp r8d, esi
        je vorbis_library_LBB14_128
        push 32
        pop rcx
        sub ecx, r8d
vorbis_library_LBB14_138:
        cmp r8d, esi
        jle vorbis_library_LBB14_128
        push 1
        pop r9
        shl r9d, cl
        add r9d, edi
        mov r10d, r8d
        mov dword[rbp + 4*r10 - 1120], r9d
        dec r8d
        inc ecx
        jmp vorbis_library_LBB14_138
vorbis_library_LBB14_147:
        xor eax, eax
        xor ecx, ecx
vorbis_library_LBB14_148:
        movsxd rdx, dword[r13 + 4]
        cmp rax, rdx
        jge vorbis_library_LBB14_152
        mov rdx, qword[rbp - 48]
        mov dl, byte[rdx + rax]
        inc dl
        cmp dl, 12
        jb vorbis_library_LBB14_151
        mov rdx, qword[r13 + 40]
        mov edx, dword[rdx + 4*rax]
        bswap edx
        mov esi, edx
        shr esi, 4
        mov edi, 252645135
        and esi, edi
        and edx, edi
        shl edx, 4
        or edx, esi
        mov esi, edx
        mov edi, 858993459
        and esi, edi
        shr edx, 2
        and edx, edi
        lea edx, [rdx + 4*rsi]
        mov esi, edx
        mov edi, 1431655765
        and esi, edi
        shr edx, 1
        and edx, edi
        lea edx, [rdx + 2*rsi]
        mov rsi, qword[r13 + 2096]
        movsxd rdi, ecx
        inc ecx
        mov dword[rsi + 4*rdi], edx
vorbis_library_LBB14_151:
        inc rax
        jmp vorbis_library_LBB14_148
vorbis_library_LBB14_152:
        mov rax, qword[rbp - 72]
        movsxd rsi, dword[rax]
vorbis_library_LBB14_153:
        mov rdi, qword[r13 + 2096]
        push 4
        pop rdx
        lea rcx, [uint32_compare]
        call qsort
        mov rax, qword[r13 + 2096]
        movsxd rcx, dword[r13 + 2112]
        or dword[rax + 4*rcx], -1
        lea rax, [r13 + 2112]
        cmp byte[r13 + 27], 0
        lea rcx, [r13 + 4]
        cmove rax, rcx
        mov eax, dword[rax]
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        xor ecx, ecx
vorbis_library_LBB14_154:
        cmp rcx, rax
        je vorbis_library_LBB14_168
        mov sil, byte[r13 + 27]
        test sil, sil
        je vorbis_library_LBB14_157
        mov edx, dword[r12 + 4*rcx]
        mov rdi, qword[rbp - 48]
        mov dl, byte[rdi + rdx]
        jmp vorbis_library_LBB14_158
vorbis_library_LBB14_157:
        mov rdx, qword[rbp - 48]
        mov dl, byte[rdx + rcx]
        lea edi, [rdx + 1]
        cmp dil, 12
        jb vorbis_library_LBB14_167
vorbis_library_LBB14_158:
        mov rdi, qword[r13 + 40]
        mov edi, dword[rdi + 4*rcx]
        bswap edi
        mov r8d, edi
        shr r8d, 4
        mov r9d, 252645135
        and r8d, r9d
        and edi, r9d
        shl edi, 4
        or edi, r8d
        mov r8d, edi
        mov r9d, 858993459
        and r8d, r9d
        shr edi, 2
        and edi, r9d
        lea edi, [rdi + 4*r8]
        mov r8d, edi
        mov r9d, 1431655765
        and r8d, r9d
        shr edi, 1
        and edi, r9d
        lea edi, [rdi + 2*r8]
        mov r8d, dword[r13 + 2112]
        xor r9d, r9d
vorbis_library_LBB14_159:
        cmp r8d, 2
        jl vorbis_library_LBB14_164
        mov r10d, r8d
        shr r10d, 1
        lea r11d, [r10 + r9]
        mov r14, qword[r13 + 2096]
        cmp dword[r14 + 4*r11], edi
        ja vorbis_library_LBB14_161
        sub r8d, r10d
        mov r10d, r8d
        jmp vorbis_library_LBB14_163
vorbis_library_LBB14_161:
        mov r11d, r9d
vorbis_library_LBB14_163:
        mov r9d, r11d
        mov r8d, r10d
        jmp vorbis_library_LBB14_159
vorbis_library_LBB14_164:
        mov edi, r9d
        test sil, sil
        je vorbis_library_LBB14_166
        mov esi, dword[r12 + 4*rcx]
        mov r8, qword[r13 + 2104]
        mov dword[r8 + 4*rdi], esi
        mov rsi, qword[r13 + 8]
        mov byte[rsi + rdi], dl
        jmp vorbis_library_LBB14_167
vorbis_library_LBB14_166:
        mov rdx, qword[r13 + 2104]
        mov dword[rdx + 4*rdi], ecx
vorbis_library_LBB14_167:
        inc rcx
        jmp vorbis_library_LBB14_154
vorbis_library_LBB14_168:
        mov al, byte[r13 + 27]
        test al, al
        je vorbis_library_LBB14_172
        cmp qword[rbx + 128], 0
        je vorbis_library_LBB14_171
        mov ecx, dword[r13 + 2112]
        lea ecx, [8*rcx + 14]
        and ecx, -16
        add ecx, dword[rbx + 148]
        mov edx, dword[r13 + 4]
        add edx, 7
        and edx, -8
        add edx, ecx
        mov dword[rbx + 148], edx
vorbis_library_LBB14_171:
        and qword[r13 + 40], 0
vorbis_library_LBB14_172:
        mov rcx, qword[rbp - 56]
        add rcx, qword[rbp - 104]
        mov qword[rbp - 56], rcx
        xor ecx, ecx
vorbis_library_LBB14_173:
        cmp rcx, 1024
        je vorbis_library_LBB14_175
        mov rdx, qword[rbp - 56]
        or word[rdx + 2*rcx], -1
        inc rcx
        jmp vorbis_library_LBB14_173
vorbis_library_LBB14_175:
        lea rcx, [r13 + 2112]
        lea rdx, [r13 + 4]
        test al, al
        mov qword[rbp - 56], rcx
        mov qword[rbp - 64], rdx
        cmove rcx, rdx
        mov edx, dword[rcx]
        test edx, edx
        mov ecx, 0
        cmovle edx, ecx
        mov ecx, 32767
        cmp edx, ecx
        cmovge edx, ecx
        xor esi, esi
vorbis_library_LBB14_176:
        cmp rsi, rdx
        je vorbis_library_LBB14_184
        mov rdi, qword[r13 + 8]
        cmp byte[rdi + rsi], 10
        ja vorbis_library_LBB14_183
        test al, al
        je vorbis_library_LBB14_180
        mov rcx, qword[r13 + 2096]
        mov ecx, dword[rcx + 4*rsi]
        bswap ecx
        mov r8d, ecx
        shr r8d, 4
        mov r9d, 252645135
        and r8d, r9d
        and ecx, r9d
        shl ecx, 4
        or ecx, r8d
        mov r8d, ecx
        mov r9d, 858993459
        and r8d, r9d
        shr ecx, 2
        and ecx, r9d
        lea ecx, [rcx + 4*r8]
        mov r8d, ecx
        mov r9d, 1431655765
        and r8d, r9d
        shr ecx, 1
        and ecx, r9d
        lea r8d, [rcx + 2*r8]
        jmp vorbis_library_LBB14_181
vorbis_library_LBB14_180:
        mov rcx, qword[r13 + 40]
        mov r8d, dword[rcx + 4*rsi]
        jmp vorbis_library_LBB14_181
vorbis_library_LBB14_182:
        mov ecx, r8d
        mov word[r13 + 2*rcx + 48], si
        mov cl, byte[rdi + rsi]
        push 1
        pop r9
        shl r9d, cl
        add r8d, r9d
vorbis_library_LBB14_181:
        cmp r8d, 1023
        jbe vorbis_library_LBB14_182
vorbis_library_LBB14_183:
        inc rsi
        jmp vorbis_library_LBB14_176
vorbis_library_LBB14_184:
        mov rdi, rbx
        push 4
        pop rsi
        call get_bits
        mov byte[r13 + 25], al
        movzx eax, al
        cmp eax, 3
        jae vorbis_library_LBB14_37
        test eax, eax
        je vorbis_library_LBB14_238
        mov rdi, rbx
        push 32
        pop r14
        mov esi, r14d
        call get_bits
        mov edi, eax
        call float32_unpack
        movss dword[r13 + 16], xmm0
        mov rdi, rbx
        mov esi, r14d
        call get_bits
        mov edi, eax
        call float32_unpack
        movss dword[r13 + 20], xmm0
        mov rdi, rbx
        push 4
        pop rsi
        call get_bits
        inc al
        mov byte[r13 + 24], al
        mov rdi, rbx
        push 1
        pop rsi
        call get_bits
        mov byte[r13 + 26], al
        cmp byte[r13 + 25], 1
        mov edi, dword[r13]
        mov ecx, dword[r13 + 4]
        jne vorbis_library_LBB14_197
        test ecx, ecx
        jle vorbis_library_LBB14_37
        test edi, edi
        jle vorbis_library_LBB14_37
        lea r8d, [rcx + 1]
        push 1
        pop rax
        mov esi, eax
vorbis_library_LBB14_190:
        lea eax, [rsi + 1]
        cmp eax, r8d
        jge vorbis_library_LBB14_198
        lea r9d, [r8 + rsi]
        shr r9d, 1
        xor r10d, r10d
        push 1
        pop r11
vorbis_library_LBB14_192:
        cmp edi, r10d
        je vorbis_library_LBB14_193
        mov eax, ecx
        xor edx, edx
        div r9d
        cmp r11d, eax
        jg vorbis_library_LBB14_194
        imul r11d, r9d
        inc r10d
        jmp vorbis_library_LBB14_192
vorbis_library_LBB14_193:
        mov r10d, edi
vorbis_library_LBB14_194:
        cmp r10d, edi
        cmove esi, r9d
        cmovne r8d, r9d
        jmp vorbis_library_LBB14_190
vorbis_library_LBB14_197:
        imul edi, ecx
        mov esi, edi
vorbis_library_LBB14_198:
        mov dword[r13 + 28], esi
        test esi, esi
        je vorbis_library_LBB14_37
        add esi, esi
        mov rdi, rbx
        call setup_temp_malloc
        test rax, rax
        je vorbis_library_LBB14_66
        mov r12, rax
        xor r15d, r15d
vorbis_library_LBB14_201:
        movsxd rsi, dword[r13 + 28]
        cmp r15, rsi
        jge vorbis_library_LBB14_206
        movzx esi, byte[r13 + 24]
        mov rdi, rbx
        call get_bits
        cmp eax, -1
        je vorbis_library_LBB14_203
        mov word[r12 + 2*r15], ax
        inc r15
        jmp vorbis_library_LBB14_201
vorbis_library_LBB14_206:
        cmp byte[r13 + 25], 1
        jne vorbis_library_LBB14_229
        mov al, byte[r13 + 27]
        mov byte[rbp - 48], al
        test al, al
        je vorbis_library_LBB14_209
        mov rax, qword[rbp - 72]
        mov esi, dword[rax]
        test esi, esi
        jne vorbis_library_LBB14_210
        jmp vorbis_library_LBB14_236
vorbis_library_LBB14_107:
        xor eax, eax
        xor r12d, r12d
vorbis_library_LBB14_114:
        mov r15d, dword[r13 + 4]
        add eax, r15d
        cmp eax, dword[rbx + 16]
        jbe vorbis_library_LBB14_116
        mov dword[rbx + 16], eax
        jmp vorbis_library_LBB14_116
vorbis_library_LBB14_229:
        shl esi, 2
        mov rdi, rbx
        call setup_malloc
        mov qword[r13 + 32], rax
        test rax, rax
        je vorbis_library_LBB14_211
        mov ecx, dword[r13 + 28]
        test ecx, ecx
        mov edx, 0
        cmovle ecx, edx
        xorps xmm0, xmm0
        xor edx, edx
vorbis_library_LBB14_231:
        cmp rcx, rdx
        je vorbis_library_LBB14_236
        movzx esi, word[r12 + 2*rdx]
        cvtsi2ss xmm1, esi
        mulss xmm1, dword[r13 + 20]
        addss xmm1, dword[r13 + 16]
        addss xmm1, xmm0
        movss dword[rax + 4*rdx], xmm1
        cmp byte[r13 + 26], 0
        je vorbis_library_LBB14_234
        movaps xmm0, xmm1
vorbis_library_LBB14_234:
        inc rdx
        jmp vorbis_library_LBB14_231
vorbis_library_LBB14_209:
        mov esi, dword[r13 + 4]
vorbis_library_LBB14_210:
        imul esi, dword[r13]
        shl esi, 2
        mov rdi, rbx
        call setup_malloc
        mov qword[r13 + 32], rax
        test rax, rax
        je vorbis_library_LBB14_211
        mov r14, rax
        cmp byte[rbp - 48], 0
        mov rax, qword[rbp - 56]
        cmove rax, qword[rbp - 64]
        mov ecx, dword[rax]
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        mov qword[rbp - 56], rcx
        xorps xmm0, xmm0
        xor r9d, r9d
vorbis_library_LBB14_214:
        cmp r9, qword[rbp - 56]
        je vorbis_library_LBB14_235
        cmp byte[rbp - 48], 0
        je vorbis_library_LBB14_216
        mov rax, qword[r13 + 2104]
        mov esi, dword[rax + 4*r9]
        jmp vorbis_library_LBB14_218
vorbis_library_LBB14_216:
        mov esi, r9d
vorbis_library_LBB14_218:
        movsxd r10, dword[r13]
        test r10d, r10d
        mov r11d, 0
        cmovg r11d, r10d
        mov eax, r9d
        imul eax, r10d
        cdqe
        lea r15, [r14 + 4*rax]
        xor ecx, ecx
        push 1
        pop r8
vorbis_library_LBB14_219:
        cmp r11, rcx
        je vorbis_library_LBB14_228
        mov eax, esi
        xor edx, edx
        div r8d
        mov edi, dword[r13 + 28]
        xor edx, edx
        div edi
        movsxd rax, edx
        movzx eax, word[r12 + 2*rax]
        cvtsi2ss xmm1, eax
        mulss xmm1, dword[r13 + 20]
        addss xmm1, dword[r13 + 16]
        addss xmm1, xmm0
        movss dword[r15 + 4*rcx], xmm1
        cmp byte[r13 + 26], 0
        je vorbis_library_LBB14_222
        movaps xmm0, xmm1
vorbis_library_LBB14_222:
        inc rcx
        cmp rcx, r10
        jge vorbis_library_LBB14_219
        mov eax, edi
        mul r8d
        jo vorbis_library_LBB14_224
        imul r8d, edi
        jmp vorbis_library_LBB14_219
vorbis_library_LBB14_228:
        inc r9
        jmp vorbis_library_LBB14_214
vorbis_library_LBB14_235:
        mov byte[r13 + 25], 2
vorbis_library_LBB14_236:
        cmp qword[rbx + 128], 0
        je vorbis_library_LBB14_238
        mov eax, dword[r13 + 28]
        lea eax, [2*rax + 7]
        and eax, -8
        add dword[rbx + 148], eax
vorbis_library_LBB14_238:
        inc qword[rbp - 96]
        add qword[rbp - 104], 2120
        jmp vorbis_library_LBB14_68
vorbis_library_LBB14_58:
        cmp dword[rbx + 156], 21
        jne vorbis_library_LBB14_371
        jmp vorbis_library_LBB14_25
vorbis_library_LBB14_203:
        cmp qword[rbx + 128], 0
        je vorbis_library_LBB14_37
        mov eax, dword[r13 + 28]
        lea eax, [2*rax + 7]
vorbis_library_LBB14_226:
        and eax, -8
        add dword[rbx + 148], eax
        jmp vorbis_library_LBB14_37
vorbis_library_LBB14_239:
        push 6
        pop rsi
        mov rdi, rbx
        call get_bits
        inc eax
        movzx r15d, al
        inc r15d
        push 16
        pop r14
vorbis_library_LBB14_240:
        dec r15d
        je vorbis_library_LBB14_242
        mov rdi, rbx
        mov esi, r14d
        call get_bits
        test eax, eax
        jne vorbis_library_LBB14_37
        jmp vorbis_library_LBB14_240
vorbis_library_LBB14_242:
        push 6
        pop rsi
        mov rdi, rbx
        call get_bits
        inc eax
        mov dword[rbx + 192], eax
        imul esi, eax, 1596
        mov rdi, rbx
        call setup_malloc
        mov qword[rbx + 328], rax
        test rax, rax
        je vorbis_library_LBB14_66
        mov qword[rbp - 56], 0
        push 9
        pop rax
        mov qword[rbp - 72], rax
        push 1
        pop rax
        mov qword[rbp - 96], rax
        push 82
        pop rax
        mov qword[rbp - 104], rax
        mov eax, 338
        mov qword[rbp - 120], rax
        mov eax, 838
        mov qword[rbp - 112], rax
        mov dword[rbp - 76], 0
vorbis_library_LBB14_244:
        movsxd rax, dword[rbx + 192]
        cmp qword[rbp - 56], rax
        jge vorbis_library_LBB14_286
        mov rdi, rbx
        push 16
        pop rsi
        call get_bits
        mov rcx, qword[rbp - 56]
        mov word[rbx + 2*rcx + 196], ax
        movzx eax, ax
        cmp eax, 2
        jae vorbis_library_LBB14_37
        test eax, eax
        je vorbis_library_LBB14_247
        mov r15, qword[rbx + 328]
        imul r14, qword[rbp - 56], 1596
        lea r13, [r15 + r14]
        mov rdi, rbx
        push 5
        pop rsi
        call get_bits
        mov byte[r15 + r14], al
        mov rcx, qword[rbp - 96]
        mov qword[rbp - 64], r15
        lea r14, [r15 + rcx]
        xor r15d, r15d
        push -1
        pop rcx
        mov r12d, ecx
vorbis_library_LBB14_252:
        movzx eax, al
        cmp r15, rax
        jae vorbis_library_LBB14_253
        mov rdi, rbx
        push 4
        pop rsi
        call get_bits
        mov byte[r14 + r15], al
        movzx eax, al
        cmp eax, r12d
        cmovg r12d, eax
        inc r15
        mov al, byte[r13]
        jmp vorbis_library_LBB14_252
vorbis_library_LBB14_253:
        inc r12d
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 64]
        add rax, rcx
        mov qword[rbp - 48], rax
        xor r14d, r14d
vorbis_library_LBB14_254:
        mov rdi, rbx
        cmp r14, r12
        je vorbis_library_LBB14_261
        push 3
        pop rsi
        call get_bits
        inc al
        mov byte[r13 + r14 + 33], al
        mov rdi, rbx
        push 2
        pop rsi
        call get_bits
        mov byte[r13 + r14 + 49], al
        test al, al
        je vorbis_library_LBB14_257
        mov rdi, rbx
        push 8
        pop rsi
        call get_bits
        mov byte[r13 + r14 + 65], al
        movzx eax, al
        cmp eax, dword[rbx + 176]
        jge vorbis_library_LBB14_37
vorbis_library_LBB14_257:
        xor r15d, r15d
vorbis_library_LBB14_258:
        mov cl, byte[r13 + r14 + 49]
        push 1
        pop rax
        shl eax, cl
        cdqe
        cmp r15, rax
        jge vorbis_library_LBB14_260
        mov rdi, rbx
        push 8
        pop rsi
        call get_bits
        dec eax
        mov rcx, qword[rbp - 48]
        mov word[rcx + 2*r15], ax
        cwde
        inc r15
        cmp dword[rbx + 176], eax
        jle vorbis_library_LBB14_37
        jmp vorbis_library_LBB14_258
vorbis_library_LBB14_260:
        inc r14
        add qword[rbp - 48], 16
        jmp vorbis_library_LBB14_254
vorbis_library_LBB14_261:
        push 2
        pop r14
        mov esi, r14d
        call get_bits
        inc al
        mov byte[r13 + 1588], al
        mov rdi, rbx
        push 4
        pop rsi
        call get_bits
        mov byte[r13 + 1589], al
        and word[r13 + 338], 0
        push 1
        pop rdx
        mov ecx, eax
        shl edx, cl
        mov word[r13 + 340], dx
        mov dword[r13 + 1592], 2
        mov eax, r14d
        xor r14d, r14d
vorbis_library_LBB14_262:
        movzx ecx, byte[r13]
        cmp r14, rcx
        jae vorbis_library_LBB14_263
        movzx r15d, byte[r13 + r14 + 1]
        xor r12d, r12d
vorbis_library_LBB14_267:
        movzx ecx, byte[r13 + r15 + 33]
        cmp r12d, ecx
        jae vorbis_library_LBB14_269
        movzx esi, byte[r13 + 1589]
        mov rdi, rbx
        call get_bits
        movsxd rcx, dword[r13 + 1592]
        mov word[r13 + 2*rcx + 338], ax
        lea eax, [rcx + 1]
        mov dword[r13 + 1592], eax
        inc r12d
        jmp vorbis_library_LBB14_267
vorbis_library_LBB14_269:
        inc r14
        jmp vorbis_library_LBB14_262
vorbis_library_LBB14_263:
        test eax, eax
        mov ecx, 0
        cmovg ecx, eax
        mov rdx, qword[rbp - 120]
        mov rsi, qword[rbp - 64]
        lea r12, [rsi + rdx]
        xor edx, edx
vorbis_library_LBB14_264:
        cmp rcx, rdx
        je vorbis_library_LBB14_270
        movzx esi, word[r12 + 2*rdx]
        mov word[rbp + 4*rdx - 1120], si
        mov word[rbp + 4*rdx - 1118], dx
        inc rdx
        jmp vorbis_library_LBB14_264
vorbis_library_LBB14_270:
        movsxd rsi, eax
        lea rdi, [rbp - 1120]
        push 4
        pop rdx
        lea rcx, [point_compare]
        call qsort
        mov ecx, dword[r13 + 1592]
        cmp ecx, 2
        push 1
        pop rax
        cmovge eax, ecx
        dec eax
        xor edx, edx
vorbis_library_LBB14_271:
        cmp rax, rdx
        je vorbis_library_LBB14_272
        movzx esi, word[rbp + 4*rdx - 1120]
        cmp si, word[rbp + 4*rdx - 1116]
        lea rdx, [rdx + 1]
        je vorbis_library_LBB14_37
        jmp vorbis_library_LBB14_271
vorbis_library_LBB14_272:
        mov rax, qword[rbp - 64]
        add rax, qword[rbp - 112]
        mov qword[rbp - 64], rax
        xor eax, eax
vorbis_library_LBB14_273:
        movsxd rdx, ecx
        cmp rax, rdx
        jge vorbis_library_LBB14_274
        mov cl, byte[rbp + 4*rax - 1118]
        mov rdx, qword[rbp - 64]
        mov byte[rdx + rax], cl
        inc rax
        mov ecx, dword[r13 + 1592]
        jmp vorbis_library_LBB14_273
vorbis_library_LBB14_274:
        push 2
        pop rax
vorbis_library_LBB14_275:
        movsxd rdx, ecx
        cmp rax, rdx
        jge vorbis_library_LBB14_285
        mov edx, 65536
        xor ecx, ecx
        xor esi, esi
        xor edi, edi
        push -1
        pop r8
vorbis_library_LBB14_277:
        cmp rax, rdi
        je vorbis_library_LBB14_283
        movzx r9d, word[r12 + 2*rdi]
        cmp r8d, r9d
        jge vorbis_library_LBB14_280
        cmp r9w, word[r13 + 2*rax + 338]
        movzx ecx, cl
        cmovb ecx, edi
        cmovb r8d, r9d
vorbis_library_LBB14_280:
        cmp edx, r9d
        jbe vorbis_library_LBB14_282
        cmp r9w, word[r13 + 2*rax + 338]
        movzx esi, sil
        cmova esi, edi
        cmova edx, r9d
vorbis_library_LBB14_282:
        inc rdi
        jmp vorbis_library_LBB14_277
vorbis_library_LBB14_283:
        mov byte[r13 + 2*rax + 1088], cl
        mov byte[r13 + 2*rax + 1089], sil
        inc rax
        mov ecx, dword[r13 + 1592]
        jmp vorbis_library_LBB14_275
vorbis_library_LBB14_285:
        mov eax, dword[rbp - 76]
        cmp ecx, eax
        cmovg eax, ecx
        mov dword[rbp - 76], eax
        inc qword[rbp - 56]
        mov eax, 1596
        add qword[rbp - 72], rax
        add qword[rbp - 96], rax
        add qword[rbp - 104], rax
        add qword[rbp - 120], rax
        add qword[rbp - 112], rax
        jmp vorbis_library_LBB14_244
vorbis_library_LBB14_224:
        cmp qword[rbx + 128], 0
        je vorbis_library_LBB14_37
        lea eax, [2*rdi + 7]
        jmp vorbis_library_LBB14_226
vorbis_library_LBB14_211:
        cmp qword[rbx + 128], 0
        je vorbis_library_LBB14_66
        mov eax, dword[r13 + 28]
        lea eax, [2*rax + 7]
        and eax, -8
        add dword[rbx + 148], eax
vorbis_library_LBB14_66:
        mov dword[rbx + 156], 3
        jmp vorbis_library_LBB14_301
vorbis_library_LBB14_286:
        push 6
        pop rsi
        mov rdi, rbx
        call get_bits
        lea esi, [rax + 1]
        mov dword[rbx + 336], esi
        shl esi, 5
        mov rdi, rbx
        call setup_malloc
        mov qword[rbx + 472], rax
        test rax, rax
        je vorbis_library_LBB14_66
        movsxd rdx, dword[rbx + 336]
        shl rdx, 5
        mov qword[rbp - 56], 0
        mov rdi, rax
        xor esi, esi
        call memset
        push 20
        pop rax
        mov dword[rbp - 64], eax
vorbis_library_LBB14_288:
        movsxd rax, dword[rbx + 336]
        cmp qword[rbp - 56], rax
        jge vorbis_library_LBB14_320
        mov r15, qword[rbp - 56]
        mov r14, r15
        shl r14, 5
        add r14, qword[rbx + 472]
        mov rdi, rbx
        push 16
        pop rsi
        call get_bits
        mov word[rbx + 2*r15 + 340], ax
        movzx eax, ax
        cmp eax, 2
        ja vorbis_library_LBB14_300
        mov rdi, rbx
        push 24
        pop r15
        mov esi, r15d
        call get_bits
        mov dword[r14], eax
        mov rdi, rbx
        mov esi, r15d
        call get_bits
        mov dword[r14 + 4], eax
        cmp eax, dword[r14]
        jb vorbis_library_LBB14_300
        mov rdi, rbx
        push 24
        pop rsi
        call get_bits
        inc eax
        mov dword[r14 + 8], eax
        mov rdi, rbx
        push 6
        pop rsi
        call get_bits
        inc al
        mov byte[r14 + 12], al
        mov rdi, rbx
        push 8
        pop rsi
        call get_bits
        mov byte[r14 + 13], al
        movzx eax, al
        cmp eax, dword[rbx + 176]
        jge vorbis_library_LBB14_300
        xor r13d, r13d
vorbis_library_LBB14_293:
        movzx esi, byte[r14 + 12]
        cmp r13, rsi
        jae vorbis_library_LBB14_298
        mov rdi, rbx
        push 3
        pop rsi
        call get_bits
        mov r15d, eax
        mov rdi, rbx
        push 1
        pop rsi
        call get_bits
        test eax, eax
        je vorbis_library_LBB14_295
        mov rdi, rbx
        push 5
        pop rsi
        call get_bits
        movzx eax, al
        shl eax, 3
        jmp vorbis_library_LBB14_297
vorbis_library_LBB14_295:
        xor eax, eax
vorbis_library_LBB14_297:
        add eax, r15d
        mov byte[rbp + r13 - 1120], al
        inc r13
        jmp vorbis_library_LBB14_293
vorbis_library_LBB14_298:
        shl esi, 4
        mov rdi, rbx
        call setup_malloc
        mov qword[r14 + 24], rax
        test rax, rax
        je vorbis_library_LBB14_299
        xor r15d, r15d
        mov qword[rbp - 48], 0
vorbis_library_LBB14_303:
        movzx ecx, byte[r14 + 12]
        cmp qword[rbp - 48], rcx
        jae vorbis_library_LBB14_311
        mov rcx, qword[rbp - 48]
        movzx r12d, byte[rbp + rcx - 1120]
        xor r13d, r13d
vorbis_library_LBB14_305:
        cmp r13, 8
        je vorbis_library_LBB14_310
        bt r12d, r13d
        jae vorbis_library_LBB14_308
        mov rdi, rbx
        push 8
        pop rsi
        call get_bits
        mov ecx, eax
        mov rax, qword[r14 + 24]
        lea rdx, [rax + r15]
        mov word[rdx + 2*r13], cx
        movsx ecx, cx
        cmp ecx, dword[rbx + 176]
        jge vorbis_library_LBB14_300
        jmp vorbis_library_LBB14_309
vorbis_library_LBB14_308:
        lea rcx, [rax + r15]
        or word[rcx + 2*r13], -1
vorbis_library_LBB14_309:
        inc r13
        jmp vorbis_library_LBB14_305
vorbis_library_LBB14_310:
        inc qword[rbp - 48]
        add r15, 16
        jmp vorbis_library_LBB14_303
vorbis_library_LBB14_311:
        mov rax, qword[rbx + 184]
        movzx ecx, byte[r14 + 13]
        imul rcx, rcx, 2120
        mov esi, dword[rax + rcx + 4]
        shl esi, 3
        mov rdi, rbx
        call setup_malloc
        mov qword[r14 + 16], rax
        test rax, rax
        je vorbis_library_LBB14_299
        mov rcx, qword[rbx + 184]
        movzx edx, byte[r14 + 13]
        imul rdx, rdx, 2120
        movsxd rdx, dword[rcx + rdx + 4]
        shl rdx, 3
        mov rdi, rax
        xor esi, esi
        call memset
        xor r13d, r13d
vorbis_library_LBB14_313:
        mov rax, qword[rbx + 184]
        movzx ecx, byte[r14 + 13]
        imul rcx, rcx, 2120
        movsxd rdx, dword[rax + rcx + 4]
        cmp r13, rdx
        jge vorbis_library_LBB14_319
        add rax, rcx
        mov r15d, dword[rax]
        mov rdi, rbx
        mov esi, r15d
        call setup_malloc
        mov rcx, qword[r14 + 16]
        mov qword[rcx + 8*r13], rax
        test rax, rax
        je vorbis_library_LBB14_299
        mov ecx, r13d
vorbis_library_LBB14_316:
        test r15d, r15d
        jle vorbis_library_LBB14_318
        movzx esi, byte[r14 + 12]
        mov eax, ecx
        cdq
        idiv esi
        mov rax, qword[r14 + 16]
        mov rax, qword[rax + 8*r13]
        mov byte[rax + r15 - 1], dl
        dec r15
        movzx esi, byte[r14 + 12]
        mov eax, ecx
        cdq
        idiv esi
        mov ecx, eax
        jmp vorbis_library_LBB14_316
vorbis_library_LBB14_318:
        inc r13
        jmp vorbis_library_LBB14_313
vorbis_library_LBB14_319:
        inc qword[rbp - 56]
        jmp vorbis_library_LBB14_288
vorbis_library_LBB14_247:
        mov r13, qword[rbx + 328]
        imul r15, qword[rbp - 56], 1596
        lea r12, [r15 + r13]
        push 8
        pop r14
        mov rdi, rbx
        mov esi, r14d
        call get_bits
        mov byte[r13 + r15], al
        push 16
        pop rsi
        mov rdi, rbx
        call get_bits
        mov word[r13 + r15 + 2], ax
        mov rdi, rbx
        push 16
        pop rsi
        call get_bits
        mov word[r13 + r15 + 4], ax
        push 6
        pop rsi
        mov rdi, rbx
        call get_bits
        mov byte[r13 + r15 + 6], al
        mov rdi, rbx
        mov esi, r14d
        call get_bits
        mov byte[r13 + r15 + 7], al
        push 4
        pop rsi
        mov rdi, rbx
        call get_bits
        inc al
        mov byte[r13 + r15 + 8], al
        add qword[rbp - 72], r13
        xor r15d, r15d
vorbis_library_LBB14_248:
        movzx eax, al
        cmp r15, rax
        jae vorbis_library_LBB14_250
        mov rdi, rbx
        mov esi, r14d
        call get_bits
        mov rcx, qword[rbp - 72]
        mov byte[rcx + r15], al
        inc r15
        mov al, byte[r12 + 8]
        jmp vorbis_library_LBB14_248
vorbis_library_LBB14_250:
        mov dword[rbx + 156], 4
        jmp vorbis_library_LBB14_301
vorbis_library_LBB14_299:
        push 3
        pop rax
        mov dword[rbp - 64], eax
vorbis_library_LBB14_300:
        mov eax, dword[rbp - 64]
        mov dword[rbx + 156], eax
        jmp vorbis_library_LBB14_301
vorbis_library_LBB14_320:
        push 6
        pop rsi
        mov rdi, rbx
        call get_bits
        inc eax
        mov dword[rbx + 480], eax
        imul esi, eax, 48
        mov rdi, rbx
        call setup_malloc
        mov qword[rbx + 488], rax
        test rax, rax
        je vorbis_library_LBB14_66
        movsxd rcx, dword[rbx + 480]
        imul rdx, rcx, 48
        mov rdi, rax
        xor esi, esi
        call memset
        push 17
        pop rax
        mov qword[rbp - 64], rax
        mov qword[rbp - 56], 0
vorbis_library_LBB14_322:
        movsxd rax, dword[rbx + 480]
        cmp qword[rbp - 56], rax
        jge vorbis_library_LBB14_349
        mov rax, qword[rbx + 488]
        mov qword[rbp - 48], rax
        mov rdi, rbx
        push 16
        pop rsi
        call get_bits
        test eax, eax
        jne vorbis_library_LBB14_37
        imul r13, qword[rbp - 56], 48
        add r13, qword[rbp - 48]
        imul esi, dword[rbx + 4], 3
        mov rdi, rbx
        call setup_malloc
        mov qword[r13 + 8], rax
        test rax, rax
        je vorbis_library_LBB14_66
        mov rdi, rbx
        push 1
        pop rsi
        call get_bits
        test eax, eax
        je vorbis_library_LBB14_326
        mov rdi, rbx
        push 4
        pop rsi
        call get_bits
        inc al
        jmp vorbis_library_LBB14_328
vorbis_library_LBB14_326:
        mov al, 1
vorbis_library_LBB14_328:
        mov byte[r13 + 16], al
        mov rdi, rbx
        push 1
        pop rsi
        call get_bits
        test eax, eax
        je vorbis_library_LBB14_335
        mov rdi, rbx
        push 8
        pop rsi
        call get_bits
        inc eax
        mov word[r13], ax
        movzx eax, ax
        mov edi, dword[rbx + 4]
        cmp edi, eax
        jl vorbis_library_LBB14_37
        push -1
        pop r15
        xor r12d, r12d
vorbis_library_LBB14_331:
        movzx eax, word[r13]
        inc r15
        cmp r15, rax
        jae vorbis_library_LBB14_336
        dec edi
        call ilog
        mov rdi, rbx
        mov esi, eax
        call get_bits
        mov rcx, qword[r13 + 8]
        mov byte[rcx + r12], al
        mov edi, dword[rbx + 4]
        dec edi
        call ilog
        mov rdi, rbx
        mov esi, eax
        call get_bits
        mov rcx, qword[r13 + 8]
        mov byte[rcx + r12 + 1], al
        movzx ecx, byte[rcx + r12]
        mov edi, dword[rbx + 4]
        cmp edi, ecx
        jle vorbis_library_LBB14_37
        movzx edx, al
        cmp edi, edx
        jbe vorbis_library_LBB14_37
        add r12, 3
        cmp cl, al
        je vorbis_library_LBB14_37
        jmp vorbis_library_LBB14_331
vorbis_library_LBB14_335:
        and word[r13], 0
vorbis_library_LBB14_336:
        mov rdi, rbx
        push 2
        pop rsi
        call get_bits
        test eax, eax
        jne vorbis_library_LBB14_37
        cmp byte[r13 + 16], 2
        jb vorbis_library_LBB14_341
        push -1
        pop r15
        push 2
        pop r12
vorbis_library_LBB14_339:
        movsxd rax, dword[rbx + 4]
        inc r15
        cmp r15, rax
        jge vorbis_library_LBB14_344
        lea r14, [r12 + 3]
        mov rdi, rbx
        push 4
        pop rsi
        call get_bits
        mov rcx, qword[r13 + 8]
        mov byte[rcx + r12], al
        movzx eax, al
        movzx ecx, byte[r13 + 16]
        mov r12, r14
        cmp eax, ecx
        jae vorbis_library_LBB14_37
        jmp vorbis_library_LBB14_339
vorbis_library_LBB14_341:
        mov eax, dword[rbx + 4]
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        lea rax, [rax + 2*rax]
        xor ecx, ecx
vorbis_library_LBB14_342:
        cmp rax, rcx
        je vorbis_library_LBB14_344
        mov rdx, qword[r13 + 8]
        mov byte[rdx + rcx + 2], 0
        add rcx, 3
        jmp vorbis_library_LBB14_342
vorbis_library_LBB14_344:
        mov rax, qword[rbp - 48]
        add rax, qword[rbp - 64]
        mov qword[rbp - 48], rax
        xor r15d, r15d
vorbis_library_LBB14_345:
        movzx eax, byte[r13 + 16]
        cmp r15, rax
        jae vorbis_library_LBB14_348
        mov rdi, rbx
        push 8
        pop r14
        mov esi, r14d
        call get_bits
        mov rdi, rbx
        mov esi, r14d
        call get_bits
        mov r12, qword[rbp - 48]
        mov byte[r12 + r15], al
        mov rdi, rbx
        mov esi, r14d
        call get_bits
        mov byte[r12 + r15 + 15], al
        movzx ecx, byte[r12 + r15]
        cmp dword[rbx + 192], ecx
        jle vorbis_library_LBB14_37
        movzx eax, al
        inc r15
        cmp eax, dword[rbx + 336]
        jge vorbis_library_LBB14_37
        jmp vorbis_library_LBB14_345
vorbis_library_LBB14_348:
        inc qword[rbp - 56]
        add qword[rbp - 64], 48
        jmp vorbis_library_LBB14_322
vorbis_library_LBB14_349:
        push 6
        pop rsi
        mov rdi, rbx
        call get_bits
        inc eax
        mov dword[rbx + 496], eax
        lea r13, [rbx + 504]
        push -1
        pop r14
        push 16
        pop r15
        push 8
        pop r12
vorbis_library_LBB14_350:
        movsxd rax, dword[rbx + 496]
        inc r14
        mov rdi, rbx
        cmp r14, rax
        jge vorbis_library_LBB14_354
        push 1
        pop rsi
        call get_bits
        mov byte[r13 - 4], al
        mov rdi, rbx
        mov esi, r15d
        call get_bits
        mov word[r13 - 2], ax
        mov rdi, rbx
        mov esi, r15d
        call get_bits
        mov word[r13], ax
        mov rdi, rbx
        mov esi, r12d
        call get_bits
        mov byte[r13 - 3], al
        cmp word[r13 - 2], 0
        jne vorbis_library_LBB14_37
        cmp word[r13], 0
        jne vorbis_library_LBB14_37
        add r13, 6
        movzx eax, al
        cmp eax, dword[rbx + 480]
        jge vorbis_library_LBB14_37
        jmp vorbis_library_LBB14_350
vorbis_library_LBB14_354:
        call flush_packet
        and dword[rbx + 1272], 0
        mov eax, dword[rbp - 76]
        add eax, eax
        mov dword[rbp - 76], eax
        xor r14d, r14d
vorbis_library_LBB14_355:
        movsxd rax, dword[rbx + 4]
        cmp r14, rax
        jge vorbis_library_LBB14_360
        mov esi, dword[rbx + 172]
        shl esi, 2
        mov rdi, rbx
        call setup_malloc
        mov qword[rbx + 8*r14 + 888], rax
        mov esi, dword[rbx + 172]
        add esi, esi
        mov rdi, rbx
        call setup_malloc
        mov qword[rbx + 8*r14 + 1144], rax
        mov rdi, rbx
        mov esi, dword[rbp - 76]
        call setup_malloc
        mov qword[rbx + 8*r14 + 1280], rax
        mov rdi, qword[rbx + 8*r14 + 888]
        test rdi, rdi
        je vorbis_library_LBB14_66
        cmp qword[rbx + 8*r14 + 1144], 0
        je vorbis_library_LBB14_66
        test rax, rax
        je vorbis_library_LBB14_66
        movsxd rdx, dword[rbx + 172]
        shl rdx, 2
        xor esi, esi
        call memset
        inc r14
        jmp vorbis_library_LBB14_355
vorbis_library_LBB14_360:
        mov edx, dword[rbx + 168]
        xor r15d, r15d
        mov rdi, rbx
        xor esi, esi
        call init_blocksize
        test eax, eax
        je vorbis_library_LBB14_371
        mov edx, dword[rbx + 172]
        push 1
        pop r14
        mov rdi, rbx
        mov esi, r14d
        call init_blocksize
        test eax, eax
        je vorbis_library_LBB14_371
        mov ecx, dword[rbx + 172]
        mov rax, qword[rbx + 168]
        mov qword[rbx + 160], rax
        mov edi, dword[rbx + 336]
        mov eax, ecx
        cdq
        push 2
        pop rsi
        idiv esi
        mov esi, eax
        xor r8d, r8d
        test edi, edi
        cmovle edi, r8d
        shl rdi, 5
        xor r9d, r9d
vorbis_library_LBB14_363:
        cmp rdi, r8
        je vorbis_library_LBB14_365
        mov r10, qword[rbx + 472]
        mov edx, dword[r10 + r8]
        mov eax, dword[r10 + r8 + 4]
        cmp edx, esi
        cmovae edx, esi
        cmp eax, esi
        cmovae eax, esi
        sub eax, edx
        xor edx, edx
        div dword[r10 + r8 + 8]
        cmp eax, r9d
        cmovg r9d, eax
        add r8, 32
        jmp vorbis_library_LBB14_363
vorbis_library_LBB14_365:
        add ecx, ecx
        lea eax, [8*r9 + 8]
        imul eax, dword[rbx + 4]
        cmp ecx, eax
        cmova eax, ecx
        mov dword[rbx + 12], eax
        cmp qword[rbx + 128], 0
        je vorbis_library_LBB14_367
        movsxd rcx, dword[rbx + 144]
        mov eax, eax
        add rax, rcx
        add rax, 1904
        mov ecx, dword[rbx + 148]
        cmp rax, rcx
        ja vorbis_library_LBB14_66
vorbis_library_LBB14_367:
        cmp dword[rbx + 1768], -1
        je vorbis_library_LBB14_368
        and dword[rbx + 96], 0
        jmp vorbis_library_LBB14_370
vorbis_library_LBB14_368:
        mov rdi, rbx
        call stb_vorbis_get_file_offset
        mov dword[rbx + 96], eax
vorbis_library_LBB14_370:
        mov r15d, r14d
        jmp vorbis_library_LBB14_371
vorbis_alloc:
        push rbp
        mov rbp, rsp
        mov esi, 1904
        pop rbp
        jmp setup_malloc
stb_vorbis_get_file_offset:
        xor eax, eax
        cmp byte[rdi + 92], 0
        je vorbis_library_LBB16_2
        ret
vorbis_library_LBB16_2:
        mov rax, qword[rdi + 64]
        test rax, rax
        je vorbis_library_LBB16_4
        sub eax, dword[rdi + 72]
        ret
vorbis_library_LBB16_4:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 48]
        mov eax, dword[rax + 48]
        sub eax, dword[rdi + 56]
        pop rbp
        ret
        align 8
vorbis_library_LCPI17_0:
        dq 0x40bf400000000000
vorbis_library_LCPI17_1:
        dq 0xc0bf400000000000
vorbis_library_LCPI17_2:
        dq 0xc0cf400000000000
stb_vorbis_seek_frame:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov rbx, rdi
        cmp byte[rdi + 92], 0
        je vorbis_library_LBB17_2
        mov dword[rbx + 156], 2
        jmp vorbis_library_LBB17_12
vorbis_library_LBB17_2:
        mov r14d, esi
        mov rdi, rbx
        call stb_vorbis_stream_length_in_samples
        test eax, eax
        je vorbis_library_LBB17_5
        cmp r14d, eax
        jbe vorbis_library_LBB17_7
        push 11
        jmp vorbis_library_LBB17_6
vorbis_library_LBB17_5:
        push 7
vorbis_library_LBB17_6:
        pop r12
        jmp vorbis_library_LBB17_11
vorbis_library_LBB17_7:
        mov eax, dword[rbx + 172]
        sub eax, dword[rbx + 168]
        sar eax, 2
        xor ecx, ecx
        mov r13d, r14d
        sub r13d, eax
        cmovb r13d, ecx
        mov eax, dword[rbx + 108]
        lea r15, [rbp - 56]
        mov dword[r15 + 8], eax
        mov rax, qword[rbx + 100]
        mov qword[r15], rax
        push 37
        pop r12
vorbis_library_LBB17_8:
        mov eax, dword[rbp - 48]
        cmp eax, -1
        jne vorbis_library_LBB17_14
        mov esi, dword[rbp - 52]
        mov rdi, rbx
        call set_file_offset
        mov rdi, rbx
        mov rsi, r15
        call get_seek_page_info
        test eax, eax
        jne vorbis_library_LBB17_8
vorbis_library_LBB17_10:
        mov rdi, rbx
        call stb_vorbis_seek_start
vorbis_library_LBB17_11:
        mov dword[rbx + 156], r12d
vorbis_library_LBB17_12:
        xor r15d, r15d
vorbis_library_LBB17_13:
        mov eax, r15d
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
vorbis_library_LBB17_14:
        cmp r13d, eax
        jbe vorbis_library_LBB17_36
        mov eax, dword[rbx + 120]
        mov dword[rbp - 60], eax
        mov edx, dword[rbx + 112]
        mov eax, dword[rbx + 116]
        mov dword[rbp - 64], eax
        mov eax, r13d
        cvtsi2sd xmm0, rax
        movsd qword[rbp - 128], xmm0
        xor edi, edi
        xorpd xmm5, xmm5
        xorpd xmm0, xmm0
        movsd qword[rbp - 112], xmm0
vorbis_library_LBB17_16:
        mov esi, dword[rbp - 52]
        mov r15d, edx
        sub r15d, esi
        je vorbis_library_LBB17_52
        cmp r15d, 65536
        mov qword[rbp - 96], rdx
        mov qword[rbp - 120], rdi
        ja vorbis_library_LBB17_19
        movsd qword[rbp - 88], xmm5
        mov rdi, rbx
        call set_file_offset
        jmp vorbis_library_LBB17_26
vorbis_library_LBB17_19:
        cmp edi, 1
        ja vorbis_library_LBB17_22
        test edi, edi
        je vorbis_library_LBB17_23
        mov eax, eax
        cvtsi2sd xmm0, rax
        movsd xmm1, qword[rbp - 128]
        subsd xmm1, xmm0
        mulsd xmm1, qword[rbp - 112]
        movsd xmm0, qword[vorbis_library_LCPI17_0]
        maxsd xmm0, xmm1
        xorpd xmm2, xmm2
        cmplesd xmm2, xmm1
        andpd xmm0, xmm2
        andnpd xmm2, xmm1
        orpd xmm2, xmm0
        movapd xmm0, xmm2
        addsd xmm0, xmm2
        movsd xmm1, qword[vorbis_library_LCPI17_1]
        cmpltsd xmm1, xmm2
        xorpd xmm3, xmm3
        cmpltsd xmm2, xmm3
        movapd xmm3, xmm1
        andnpd xmm3, xmm0
        movsd xmm4, qword[vorbis_library_LCPI17_2]
        andpd xmm1, xmm4
        orpd xmm1, xmm3
        andpd xmm1, xmm2
        andnpd xmm2, xmm0
        orpd xmm1, xmm2
        jmp vorbis_library_LBB17_24
vorbis_library_LBB17_22:
        movsd qword[rbp - 88], xmm5
        mov eax, r15d
        shr eax, 1
        add esi, eax
        add esi, -32768
        jmp vorbis_library_LBB17_25
vorbis_library_LBB17_23:
        mov eax, dword[rbp - 56]
        mov ecx, dword[rbp - 64]
        sub ecx, eax
        cvtsi2sd xmm2, rcx
        mov ecx, dword[rbp - 60]
        cvtsi2sd xmm0, rcx
        cvtsi2sd xmm1, rax
        divsd xmm2, xmm0
        mov eax, r13d
        sub eax, dword[rbp - 48]
        cvtsi2sd xmm5, rax
        movsd qword[rbp - 112], xmm2
        mulsd xmm5, xmm2
vorbis_library_LBB17_24:
        addsd xmm5, xmm1
        mov eax, esi
        cvtsi2sd xmm0, rax
        maxsd xmm0, xmm5
        lea eax, [rdx - 65536]
        cvtsi2sd xmm1, rax
        minsd xmm1, xmm0
        movsd qword[rbp - 88], xmm1
        cvttsd2si rsi, xmm1
vorbis_library_LBB17_25:
        mov rdi, rbx
        call set_file_offset
        mov rdi, rbx
        xor esi, esi
        xor edx, edx
        call vorbis_find_page
        test eax, eax
        je vorbis_library_LBB17_10
vorbis_library_LBB17_26:
        mov rdi, rbx
        lea rsi, [rbp - 76]
        call get_seek_page_info
        test eax, eax
        je vorbis_library_LBB17_10
        mov eax, dword[rbp - 68]
        cmp eax, -1
        jne vorbis_library_LBB17_29
        mov esi, dword[rbp - 72]
        mov rdi, rbx
        call set_file_offset
        jmp vorbis_library_LBB17_26
vorbis_library_LBB17_29:
        mov ecx, dword[rbp - 76]
        mov rdx, qword[rbp - 96]
        cmp ecx, edx
        jne vorbis_library_LBB17_32
        mov rdi, qword[rbp - 120]
        cmp edi, 1
        movsd xmm5, qword[rbp - 88]
        ja vorbis_library_LBB17_52
        cmp r15d, 65537
        jae vorbis_library_LBB17_35
        jmp vorbis_library_LBB17_52
vorbis_library_LBB17_32:
        cmp r13d, eax
        mov rdi, qword[rbp - 120]
        movsd xmm5, qword[rbp - 88]
        jae vorbis_library_LBB17_34
        mov edx, dword[rbp - 72]
        mov dword[rbp - 64], edx
        mov edx, ecx
        mov dword[rbp - 60], eax
        jmp vorbis_library_LBB17_35
vorbis_library_LBB17_34:
        mov ecx, dword[rbp - 68]
        mov dword[rbp - 48], ecx
        mov rcx, qword[rbp - 76]
        mov qword[rbp - 56], rcx
vorbis_library_LBB17_35:
        inc edi
        jmp vorbis_library_LBB17_16
vorbis_library_LBB17_36:
        mov rdi, rbx
        call stb_vorbis_seek_start
vorbis_library_LBB17_37:
        test eax, eax
        je vorbis_library_LBB17_12
        mov eax, dword[rbx + 1408]
        cmp eax, r14d
        ja vorbis_library_LBB17_11
        imul r13d, dword[rbx + 172], 3
        sub r13d, dword[rbx + 168]
        sar r13d, 2
        lea r12, [rbx + 500]
        push 1
        pop r15
vorbis_library_LBB17_40:
        cmp eax, r14d
        jae vorbis_library_LBB17_49
        mov rdi, rbx
        lea rsi, [rbp - 56]
        lea rdx, [rbp - 76]
        lea rcx, [rbp - 44]
        lea r8, [rbp - 132]
        lea r9, [rbp - 100]
        call vorbis_decode_initial
        test eax, eax
        je vorbis_library_LBB17_51
        mov edi, dword[rbx + 496]
        dec edi
        call ilog
        movsxd rcx, dword[rbp - 100]
        imul rcx, rcx, 6
        xor edx, edx
        cmp byte[r12 + rcx], 0
        setne dl
        lea eax, [rax + 2*rdx + 8]
        cwd
        mov cx, 8
        idiv cx
        movsx esi, ax
        add byte[rbx + 1764], sil
        sub dword[rbx + 1788], esi
        neg esi
        mov rdi, rbx
        call skip
        mov eax, dword[rbx + 1768]
        cmp eax, -1
        jne vorbis_library_LBB17_44
        mov eax, dword[rbx + 1504]
vorbis_library_LBB17_44:
        dec eax
        mov dword[rbx + 1768], eax
        and dword[rbx + 1784], 0
        mov eax, dword[rbp - 44]
        sub eax, dword[rbp - 56]
        add eax, dword[rbx + 1408]
        cmp eax, r14d
        ja vorbis_library_LBB17_13
        lea ecx, [rax + r13]
        cmp ecx, r14d
        jbe vorbis_library_LBB17_47
        mov rdi, rbx
        call vorbis_pump_first_frame
        jmp vorbis_library_LBB17_48
vorbis_library_LBB17_47:
        mov dword[rbx + 1408], eax
        and dword[rbx + 1272], 0
        mov rdi, rbx
        call maybe_start_packet
        mov rdi, rbx
        call flush_packet
vorbis_library_LBB17_48:
        mov eax, dword[rbx + 1408]
        jmp vorbis_library_LBB17_40
vorbis_library_LBB17_49:
        jne vorbis_library_LBB17_51
        push 1
        pop r15
        jmp vorbis_library_LBB17_13
vorbis_library_LBB17_51:
        mov dword[rbx + 156], 37
        jmp vorbis_library_LBB17_12
vorbis_library_LBB17_52:
        mov r15d, dword[rbp - 56]
        mov rdi, rbx
        mov esi, r15d
        call set_file_offset
        mov rdi, rbx
        call start_page
        test eax, eax
        je vorbis_library_LBB17_11
        mov r13d, dword[rbx + 1792]
vorbis_library_LBB17_54:
        mov eax, r13d
        inc r13d
        mov rcx, rax
vorbis_library_LBB17_55:
        test ecx, ecx
        jle vorbis_library_LBB17_57
        dec r13d
        cmp byte[rbx + rcx + 1507], -1
        lea rcx, [rcx - 1]
        je vorbis_library_LBB17_55
        jmp vorbis_library_LBB17_68
vorbis_library_LBB17_57:
        test byte[rbx + 1763], 1
        je vorbis_library_LBB17_67
        cmp r15d, 65535
        mov qword[rbp - 96], r15
        jbe vorbis_library_LBB17_60
        lea r13d, [r15 - 65536]
        mov eax, dword[rbx + 96]
        cmp r13d, eax
        jae vorbis_library_LBB17_62
        jmp vorbis_library_LBB17_61
vorbis_library_LBB17_60:
        mov eax, dword[rbx + 96]
vorbis_library_LBB17_61:
        mov r13d, eax
vorbis_library_LBB17_62:
        mov rdi, rbx
        mov esi, r13d
        call set_file_offset
        mov rdi, rbx
        lea rsi, [rbp - 44]
        xor edx, edx
        call vorbis_find_page
        test eax, eax
        je vorbis_library_LBB17_10
        mov r13d, dword[rbp - 44]
        cmp r13d, dword[rbp - 96]
        jb vorbis_library_LBB17_62
        mov rdi, rbx
        call stb_vorbis_get_file_offset
        cmp eax, dword[rbp - 96]
        jae vorbis_library_LBB17_62
        mov r15d, eax
        mov rdi, rbx
        call start_page
        test eax, eax
        je vorbis_library_LBB17_10
        mov r13d, dword[rbx + 1504]
        dec r13d
        jmp vorbis_library_LBB17_54
vorbis_library_LBB17_67:
        mov r13d, eax
        sar r13d, 31
        and r13d, eax
vorbis_library_LBB17_68:
        and dword[rbx + 1412], 0
        and dword[rbx + 1772], 0
        and qword[rbx + 1784], 0
        mov byte[rbx + 1764], 0
        and dword[rbx + 1272], 0
        mov dword[rbx + 1768], r13d
        xor r15d, r15d
        test r13d, r13d
        cmovle r13d, r15d
vorbis_library_LBB17_69:
        cmp r13, r15
        je vorbis_library_LBB17_71
        movzx esi, byte[rbx + r15 + 1508]
        mov rdi, rbx
        call skip
        inc r15
        jmp vorbis_library_LBB17_69
vorbis_library_LBB17_71:
        mov rdi, rbx
        call vorbis_pump_first_frame
        jmp vorbis_library_LBB17_37
vorbis_pump_first_frame:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov rbx, rdi
        lea rsi, [rbp - 28]
        lea rdx, [rbp - 20]
        lea rcx, [rbp - 24]
        call vorbis_decode_packet
        mov r14d, eax
        test eax, eax
        je vorbis_library_LBB18_2
        mov esi, dword[rbp - 28]
        mov edx, dword[rbp - 20]
        mov ecx, dword[rbp - 24]
        mov rdi, rbx
        call vorbis_finish_frame
vorbis_library_LBB18_2:
        mov eax, r14d
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
maybe_start_packet:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp dword[rdi + 1768], -1
        je vorbis_library_LBB19_1
vorbis_library_LBB19_11:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp start_packet
vorbis_library_LBB19_1:
        mov rdi, rbx
        call get8
        cmp dword[rbx + 152], 0
        jne vorbis_library_LBB19_10
        cmp al, 79
        jne vorbis_library_LBB19_3
        mov rdi, rbx
        call get8
        cmp al, 103
        jne vorbis_library_LBB19_3
        mov rdi, rbx
        call get8
        cmp al, 103
        jne vorbis_library_LBB19_3
        mov rdi, rbx
        call get8
        cmp al, 83
        jne vorbis_library_LBB19_3
        mov rdi, rbx
        call start_page_no_capturepattern
        test eax, eax
        je vorbis_library_LBB19_10
        test byte[rbx + 1763], 1
        je vorbis_library_LBB19_11
        and dword[rbx + 1772], 0
        mov byte[rbx + 1764], 0
        mov dword[rbx + 156], 32
        jmp vorbis_library_LBB19_10
vorbis_library_LBB19_3:
        mov dword[rbx + 156], 30
vorbis_library_LBB19_10:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
flush_packet:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
vorbis_library_LBB20_1:
        mov rdi, rbx
        call get8_packet_raw
        cmp eax, -1
        jne vorbis_library_LBB20_1
        add rsp, 8
        pop rbx
        pop rbp
        ret
stb_vorbis_seek:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        call stb_vorbis_seek_frame
        test eax, eax
        je vorbis_library_LBB21_1
        push 1
        pop r15
        sub ebx, dword[r14 + 1408]
        je vorbis_library_LBB21_4
        lea rsi, [rbp - 28]
        mov rdi, r14
        xor edx, edx
        call stb_vorbis_get_frame_float
        add dword[r14 + 1892], ebx
        jmp vorbis_library_LBB21_4
vorbis_library_LBB21_1:
        xor r15d, r15d
vorbis_library_LBB21_4:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
stb_vorbis_get_frame_float:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r15, rdi
        cmp byte[rdi + 92], 0
        je vorbis_library_LBB22_4
        mov dword[r15 + 156], 2
vorbis_library_LBB22_2:
        xor eax, eax
vorbis_library_LBB22_3:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
vorbis_library_LBB22_4:
        mov rbx, rdx
        mov r14, rsi
        lea rsi, [rbp - 44]
        lea rdx, [rbp - 36]
        lea rcx, [rbp - 40]
        mov rdi, r15
        call vorbis_decode_packet
        test eax, eax
        je vorbis_library_LBB22_12
        mov esi, dword[rbp - 44]
        mov r12d, dword[rbp - 36]
        mov ecx, dword[rbp - 40]
        mov rdi, r15
        mov edx, r12d
        call vorbis_finish_frame
        mov edx, dword[r15 + 4]
        movsxd rsi, r12d
        lea rcx, [r15 + 1016]
        xor edi, edi
        test edx, edx
        mov r8d, 0
        cmovg r8d, edx
        shl rsi, 2
vorbis_library_LBB22_6:
        cmp r8, rdi
        je vorbis_library_LBB22_8
        mov r9, qword[rcx + 8*rdi - 128]
        add r9, rsi
        mov qword[rcx + 8*rdi], r9
        inc rdi
        jmp vorbis_library_LBB22_6
vorbis_library_LBB22_8:
        mov dword[r15 + 1892], r12d
        mov esi, eax
        add esi, r12d
        mov dword[r15 + 1896], esi
        test r14, r14
        je vorbis_library_LBB22_10
        mov dword[r14], edx
vorbis_library_LBB22_10:
        test rbx, rbx
        je vorbis_library_LBB22_3
        mov qword[rbx], rcx
        jmp vorbis_library_LBB22_3
vorbis_library_LBB22_12:
        and qword[r15 + 1892], 0
        jmp vorbis_library_LBB22_2
stb_vorbis_seek_start:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp byte[rdi + 92], 0
        je vorbis_library_LBB23_2
        mov dword[rbx + 156], 2
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
vorbis_library_LBB23_2:
        mov esi, dword[rbx + 96]
        mov rdi, rbx
        call set_file_offset
        and dword[rbx + 1272], 0
        mov byte[rbx + 1765], 1
        or dword[rbx + 1768], -1
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp vorbis_pump_first_frame
set_file_offset:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[rdi + 92], 0
        je vorbis_library_LBB24_1
vorbis_library_LBB24_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
vorbis_library_LBB24_1:
        mov rbx, rdi
        and dword[rdi + 152], 0
        cmp qword[rdi + 64], 0
        je vorbis_library_LBB24_4
        mov eax, esi
        mov rcx, qword[rbx + 72]
        mov rdx, qword[rbx + 80]
        mov rsi, rdx
        sub rsi, rcx
        cmp rsi, rax
        jbe vorbis_library_LBB24_3
        add rcx, rax
        mov qword[rbx + 64], rcx
        jmp vorbis_library_LBB24_10
vorbis_library_LBB24_4:
        mov eax, dword[rbx + 56]
        add eax, esi
        setae cl
        test esi, esi
        setns dl
        test dl, cl
        jne vorbis_library_LBB24_6
        mov dword[rbx + 152], 1
        mov esi, 2147483647
        jmp vorbis_library_LBB24_7
vorbis_library_LBB24_3:
        mov qword[rbx + 64], rdx
        mov dword[rbx + 152], 1
        jmp vorbis_library_LBB24_10
vorbis_library_LBB24_6:
        mov esi, eax
vorbis_library_LBB24_7:
        mov rdi, qword[rbx + 48]
        xor edx, edx
        call fseek
        test eax, eax
        je vorbis_library_LBB24_10
        mov dword[rbx + 152], 1
        mov rdi, qword[rbx + 48]
        mov esi, dword[rbx + 56]
        push 2
        pop rdx
        add rsp, 8
        pop rbx
        pop rbp
        jmp fseek
stb_vorbis_stream_length_in_samples:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        cmp byte[rdi + 92], 0
        je vorbis_library_LBB25_2
        mov dword[rbx + 156], 2
        xor eax, eax
        jmp vorbis_library_LBB25_16
vorbis_library_LBB25_2:
        mov ecx, dword[rbx + 884]
        test ecx, ecx
        jne vorbis_library_LBB25_15
        mov rdi, rbx
        call stb_vorbis_get_file_offset
        mov r14d, eax
        mov esi, dword[rbx + 88]
        cmp esi, 65535
        jbe vorbis_library_LBB25_4
        add esi, -65536
        mov eax, dword[rbx + 96]
        cmp esi, eax
        jb vorbis_library_LBB25_6
        jmp vorbis_library_LBB25_7
vorbis_library_LBB25_4:
        mov eax, dword[rbx + 96]
vorbis_library_LBB25_6:
        mov esi, eax
vorbis_library_LBB25_7:
        mov rdi, rbx
        call set_file_offset
        lea rsi, [rbp - 44]
        lea rdx, [rbp - 48]
        mov rdi, rbx
        call vorbis_find_page
        test eax, eax
        je vorbis_library_LBB25_12
        lea r12, [rbp - 44]
        lea r13, [rbp - 48]
vorbis_library_LBB25_9:
        mov rdi, rbx
        call stb_vorbis_get_file_offset
        mov r15d, eax
        cmp dword[rbp - 48], 0
        jne vorbis_library_LBB25_11
        mov esi, dword[rbp - 44]
        mov rdi, rbx
        call set_file_offset
        mov rdi, rbx
        mov rsi, r12
        mov rdx, r13
        call vorbis_find_page
        test eax, eax
        jne vorbis_library_LBB25_9
vorbis_library_LBB25_11:
        mov rdi, rbx
        mov esi, r15d
        call set_file_offset
        lea rsi, [rbp - 54]
        push 6
        pop rdx
        mov rdi, rbx
        call getn
        mov rdi, rbx
        call get32
        mov r12d, eax
        mov rdi, rbx
        call get32
        mov ecx, r12d
        and ecx, eax
        cmp ecx, -1
        jne vorbis_library_LBB25_13
vorbis_library_LBB25_12:
        mov dword[rbx + 156], 36
        or dword[rbx + 884], -1
        jmp vorbis_library_LBB25_14
vorbis_library_LBB25_13:
        test eax, eax
        push -2
        pop rax
        cmove eax, r12d
        mov dword[rbx + 884], eax
        mov dword[rbx + 112], r15d
        mov ecx, dword[rbp - 44]
        mov dword[rbx + 116], ecx
        mov dword[rbx + 120], eax
vorbis_library_LBB25_14:
        mov rdi, rbx
        mov esi, r14d
        call set_file_offset
        mov ecx, dword[rbx + 884]
vorbis_library_LBB25_15:
        xor eax, eax
        cmp ecx, -1
        cmovne eax, ecx
vorbis_library_LBB25_16:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
vorbis_find_page:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov qword[rbp - 96], rdx
        mov qword[rbp - 88], rsi
        mov rbx, rdi
        push 1
        pop r13
        lea r12, [ogg_page_header]
vorbis_library_LBB26_1:
        cmp dword[rbx + 152], 0
        jne vorbis_library_LBB26_2
        mov rdi, rbx
        call get8
        cmp al, 79
        jne vorbis_library_LBB26_1
        mov rdi, rbx
        call stb_vorbis_get_file_offset
        mov r15d, eax
        lea eax, [r15 - 25]
        cmp eax, dword[rbx + 88]
        ja vorbis_library_LBB26_2
        mov r14, r13
vorbis_library_LBB26_6:
        cmp r14, 4
        je vorbis_library_LBB26_10
        mov rdi, rbx
        call get8
        cmp al, byte[r14 + r12]
        lea r14, [r14 + 1]
        je vorbis_library_LBB26_6
        cmp dword[rbx + 152], 0
        jne vorbis_library_LBB26_2
        jmp vorbis_library_LBB26_9
vorbis_library_LBB26_10:
        cmp dword[rbx + 152], 0
        jne vorbis_library_LBB26_2
        xor eax, eax
vorbis_library_LBB26_12:
        cmp rax, 4
        je vorbis_library_LBB26_13
        mov cl, byte[rax + r12]
        mov byte[rbp + rax - 80], cl
        inc rax
        jmp vorbis_library_LBB26_12
vorbis_library_LBB26_13:
        push 4
        pop r14
vorbis_library_LBB26_14:
        cmp r14, 27
        je vorbis_library_LBB26_16
        mov rdi, rbx
        call get8
        mov byte[rbp + r14 - 80], al
        inc r14
        jmp vorbis_library_LBB26_14
vorbis_library_LBB26_16:
        cmp dword[rbx + 152], 0
        jne vorbis_library_LBB26_2
        cmp byte[rbp - 76], 0
        lea rsi, [crc_table]
        jne vorbis_library_LBB26_9
        mov eax, dword[rbp - 58]
        mov dword[rbp - 44], eax
        xor eax, eax
vorbis_library_LBB26_19:
        cmp rax, 4
        je vorbis_library_LBB26_20
        mov byte[rbp + rax - 58], 0
        inc rax
        jmp vorbis_library_LBB26_19
vorbis_library_LBB26_20:
        mov qword[rbp - 104], r15
        xor eax, eax
        xor r15d, r15d
vorbis_library_LBB26_21:
        cmp rax, 27
        je vorbis_library_LBB26_22
        movzx ecx, byte[rbp + rax - 80]
        mov edx, r15d
        shl edx, 8
        shr r15d, 24
        xor r15d, ecx
        xor edx, dword[rsi + 4*r15]
        inc rax
        mov r15d, edx
        jmp vorbis_library_LBB26_21
vorbis_library_LBB26_22:
        movzx r14d, byte[rbp - 54]
        xor r13d, r13d
vorbis_library_LBB26_23:
        sub r14d, 1
        jb vorbis_library_LBB26_25
        mov rdi, rbx
        call get8
        movzx eax, al
        mov ecx, r15d
        shl ecx, 8
        shr r15d, 24
        xor r15d, eax
        lea rdx, [crc_table]
        xor ecx, dword[rdx + 4*r15]
        add r13d, eax
        mov r15d, ecx
        jmp vorbis_library_LBB26_23
vorbis_library_LBB26_25:
        test r13d, r13d
        je vorbis_library_LBB26_27
        cmp dword[rbx + 152], 0
        jne vorbis_library_LBB26_2
vorbis_library_LBB26_27:
        lea r14, [crc_table]
vorbis_library_LBB26_28:
        sub r13d, 1
        jb vorbis_library_LBB26_30
        mov rdi, rbx
        call get8
        mov ecx, r15d
        shl ecx, 8
        movzx eax, al
        shr r15d, 24
        xor r15d, eax
        xor ecx, dword[r14 + 4*r15]
        mov r15d, ecx
        jmp vorbis_library_LBB26_28
vorbis_library_LBB26_30:
        cmp r15d, dword[rbp - 44]
        mov r15, qword[rbp - 104]
        push 1
        pop r13
        je vorbis_library_LBB26_31
vorbis_library_LBB26_9:
        mov rdi, rbx
        mov esi, r15d
        call set_file_offset
        jmp vorbis_library_LBB26_1
vorbis_library_LBB26_2:
        xor eax, eax
vorbis_library_LBB26_36:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
vorbis_library_LBB26_31:
        mov r14, qword[rbp - 88]
        test r14, r14
        je vorbis_library_LBB26_33
        mov rdi, rbx
        call stb_vorbis_get_file_offset
        mov dword[r14], eax
vorbis_library_LBB26_33:
        mov rcx, qword[rbp - 96]
        test rcx, rcx
        je vorbis_library_LBB26_35
        movzx eax, byte[rbp - 75]
        shr eax, 2
        and eax, 1
        mov dword[rcx], eax
vorbis_library_LBB26_35:
        dec r15d
        mov rdi, rbx
        mov esi, r15d
        call set_file_offset
        push 1
        pop rax
        jmp vorbis_library_LBB26_36
getn:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, rsi
        mov rbx, rdi
        mov rsi, qword[rdi + 64]
        mov r12d, edx
        test rsi, rsi
        je vorbis_library_LBB27_3
        lea rax, [rsi + r12]
        cmp rax, qword[rbx + 80]
        jbe vorbis_library_LBB27_2
vorbis_library_LBB27_11:
        mov dword[rbx + 152], 1
        xor eax, eax
        jmp vorbis_library_LBB27_12
vorbis_library_LBB27_3:
        mov r13, qword[rbx + 48]
        mov al, 1
vorbis_library_LBB27_4:
        test al, 1
        je vorbis_library_LBB27_5
        mov r14, r12
vorbis_library_LBB27_7:
        sub r14, 1
        jb vorbis_library_LBB27_8
        mov rdi, r13
        call fgetc
        cmp eax, -1
        je vorbis_library_LBB27_11
        mov byte[r15], al
        inc r15
        jmp vorbis_library_LBB27_7
vorbis_library_LBB27_8:
        xor eax, eax
        jmp vorbis_library_LBB27_4
vorbis_library_LBB27_2:
        mov rdi, r15
        mov rdx, r12
        call memcpy
        add qword[rbx + 64], r12
vorbis_library_LBB27_5:
        push 1
        pop rax
vorbis_library_LBB27_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
get32:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        call get8
        movzx r14d, al
        mov rdi, rbx
        call get8
        movzx r15d, al
        shl r15d, 8
        or r15d, r14d
        mov rdi, rbx
        call get8
        movzx r14d, al
        shl r14d, 16
        or r14d, r15d
        mov rdi, rbx
        call get8
        movzx eax, al
        shl eax, 24
        or eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
stb_vorbis_stream_length_in_seconds:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call stb_vorbis_stream_length_in_samples
        mov eax, eax
        cvtsi2ss xmm0, rax
        mov eax, dword[rbx]
        cvtsi2ss xmm1, rax
        divss xmm0, xmm1
        add rsp, 8
        pop rbx
        pop rbp
        ret
stb_vorbis_open_file_section:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1912
        mov r14d, r8d
        mov rbx, rdx
        mov r15d, esi
        mov r12, rdi
        lea r13, [rbp - 1944]
        mov rdi, r13
        mov rsi, rcx
        call vorbis_init
        mov qword[r13 + 48], r12
        mov eax, dword[r12 + 48]
        mov dword[r13 + 56], eax
        mov dword[r13 + 88], r14d
        mov dword[r13 + 60], r15d
        mov rdi, r13
        call start_decoder
        test eax, eax
        je vorbis_library_LBB30_3
        lea rdi, [rbp - 1944]
        call vorbis_alloc
        test rax, rax
        je vorbis_library_LBB30_3
        mov r14, rax
        lea rsi, [rbp - 1944]
        mov ecx, 1904
        mov rdi, rax
        rep movsb
        mov rdi, rax
        call vorbis_pump_first_frame
        jmp vorbis_library_LBB30_6
vorbis_library_LBB30_3:
        test rbx, rbx
        je vorbis_library_LBB30_5
        mov eax, dword[rbp - 1788]
        mov dword[rbx], eax
vorbis_library_LBB30_5:
        xor r14d, r14d
vorbis_library_LBB30_6:
        mov rax, r14
        add rsp, 1912
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stb_vorbis_open_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov qword[rbp - 48], rcx
        mov r14, rdx
        mov r15d, esi
        mov r12, rdi
        mov rbx, qword[rdi + 48]
        push 2
        pop rdx
        xor esi, esi
        call fseek
        mov r13d, dword[r12 + 48]
        mov esi, ebx
        sub r13d, ebx
        mov rdi, r12
        xor edx, edx
        call fseek
        mov rdi, r12
        mov esi, r15d
        mov rdx, r14
        mov rcx, qword[rbp - 48]
        mov r8d, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp stb_vorbis_open_file_section
fseek:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        cmp edx, 2
        jne vorbis_library_LBB32_2
        add rbx, qword[r14 + 24]
vorbis_library_LBB32_2:
        push -1
        pop r15
        test rbx, rbx
        js vorbis_library_LBB32_9
        cmp rbx, qword[r14 + 24]
        jg vorbis_library_LBB32_9
        cmp rbx, qword[r14 + 32]
        jl vorbis_library_LBB32_6
        cmp rbx, qword[r14 + 40]
        jle vorbis_library_LBB32_8
vorbis_library_LBB32_6:
        mov rdi, qword[r14]
        mov esi, ebx
        call qword[r14 + 16]
        test eax, eax
        je vorbis_library_LBB32_9
        mov qword[r14 + 40], rbx
        mov qword[r14 + 32], rbx
vorbis_library_LBB32_8:
        mov qword[r14 + 48], rbx
        xor r15d, r15d
vorbis_library_LBB32_9:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
stb_vorbis_open_filename:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je vorbis_library_LBB33_2
        mov dword[rsi], 6
vorbis_library_LBB33_2:
        xor eax, eax
        pop rbp
        ret
stb_vorbis_open_memory:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 1904
        test rdi, rdi
        je vorbis_library_LBB34_1
        mov rbx, rdx
        mov r15d, esi
        mov r14, rdi
        lea r12, [rbp - 1936]
        mov rdi, r12
        mov rsi, rcx
        call vorbis_init
        mov qword[r12 + 64], r14
        movsxd rax, r15d
        lea rcx, [r14 + rax]
        mov qword[r12 + 80], rcx
        mov qword[r12 + 72], r14
        mov dword[r12 + 88], eax
        mov byte[r12 + 92], 0
        mov rdi, r12
        call start_decoder
        test eax, eax
        je vorbis_library_LBB34_5
        lea rdi, [rbp - 1936]
        call vorbis_alloc
        test rax, rax
        je vorbis_library_LBB34_5
        mov r14, rax
        lea rsi, [rbp - 1936]
        mov ecx, 1904
        mov rdi, rax
        rep movsb
        mov rdi, rax
        call vorbis_pump_first_frame
        xor eax, eax
        test rbx, rbx
        jne vorbis_library_LBB34_7
        jmp vorbis_library_LBB34_8
vorbis_library_LBB34_5:
        test rbx, rbx
        je vorbis_library_LBB34_1
        mov eax, dword[rbp - 1780]
        xor r14d, r14d
vorbis_library_LBB34_7:
        mov dword[rbx], eax
        jmp vorbis_library_LBB34_8
vorbis_library_LBB34_1:
        xor r14d, r14d
vorbis_library_LBB34_8:
        mov rax, r14
        add rsp, 1904
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
stb_vorbis_get_frame_short:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, ecx
        mov r14, rdx
        mov r15d, esi
        mov r12, rdi
        lea rdx, [rbp - 40]
        and qword[rdx], 0
        xor esi, esi
        call stb_vorbis_get_frame_float
        cmp eax, ebx
        cmovl ebx, eax
        test ebx, ebx
        je vorbis_library_LBB35_2
        mov ecx, dword[r12 + 4]
        mov r8, qword[rbp - 40]
        mov dword[rsp], ebx
        mov edi, r15d
        mov rsi, r14
        xor edx, edx
        xor r9d, r9d
        call convert_samples_short
vorbis_library_LBB35_2:
        mov eax, ebx
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 4
vorbis_library_LCPI36_0:
        dd 0x43c00000
convert_samples_short:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov r12, r8
        mov qword[rbp - 56], rsi
        movsxd rax, edx
        mov qword[rbp - 48], rax
        cmp ecx, 6
        jg vorbis_library_LBB36_23
        cmp edi, 2
        jg vorbis_library_LBB36_23
        cmp edi, ecx
        je vorbis_library_LBB36_23
        mov eax, edi
        movsxd rsi, ecx
        xor edx, edx
        test ecx, ecx
        cmovle ecx, edx
        movsxd r8, dword[rbp + 16]
        mov qword[rbp - 120], r8
        test edi, edi
        cmovle edi, edx
        movsxd rdx, r9d
        shl rdx, 2
        mov qword[rbp - 88], rdx
        lea rdx, [convert_samples_short.channel_selector]
        lea rax, [rdx + 8*rax]
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 48]
        add rax, rax
        mov qword[rbp - 48], rax
        imul rax, rsi, 6
        lea r15, [channel_position]
        add r15, rax
        xor edx, edx
        mov qword[rbp - 112], rcx
        mov qword[rbp - 96], rdi
vorbis_library_LBB36_4:
        cmp rdx, rdi
        je vorbis_library_LBB36_36
        mov rax, qword[rbp - 80]
        mov r13d, dword[rax + 4*rdx]
        mov rax, qword[rbp - 56]
        mov qword[rbp - 104], rdx
        mov r14, qword[rax + 8*rdx]
        add r14, qword[rbp - 48]
        xor r11d, r11d
        mov rbx, qword[rbp - 88]
        xor r8d, r8d
        push 32
        pop rax
        mov qword[rbp - 64], rax
vorbis_library_LBB36_6:
        cmp r8, qword[rbp - 120]
        jge vorbis_library_LBB36_22
        mov edx, 128
        lea rdi, [rbp - 256]
        xor esi, esi
        mov qword[rbp - 128], r11
        mov qword[rbp - 72], r8
        call memset
        mov r11, qword[rbp - 128]
        xor r10d, r10d
        mov rcx, qword[rbp - 112]
        mov rax, qword[rbp - 64]
        mov rdx, qword[rbp - 72]
        add eax, edx
        mov r9d, dword[rbp + 16]
        cmp r9d, eax
        mov r8d, eax
        cmovl r8d, r9d
        add r8d, r11d
        test r8d, r8d
        cmovle r8d, r10d
        xor edx, edx
vorbis_library_LBB36_8:
        cmp rdx, rcx
        je vorbis_library_LBB36_9
        movsx esi, byte[rdx + r15]
        test r13d, esi
        je vorbis_library_LBB36_20
        xor esi, esi
vorbis_library_LBB36_18:
        cmp r8, rsi
        je vorbis_library_LBB36_20
        mov rdi, qword[r12 + 8*rdx]
        add rdi, rbx
        movss xmm0, dword[rdi + 4*rsi]
        addss xmm0, dword[rbp + 4*rsi - 256]
        movss dword[rbp + 4*rsi - 256], xmm0
        inc rsi
        jmp vorbis_library_LBB36_18
vorbis_library_LBB36_20:
        inc rdx
        jmp vorbis_library_LBB36_8
vorbis_library_LBB36_9:
        cmp r9d, eax
        mov r8d, eax
        cmovl r8d, r9d
        add r8d, r11d
        test r8d, r8d
        cmovle r8d, r10d
        xor edx, edx
        movss xmm1, dword[vorbis_library_LCPI36_0]
vorbis_library_LBB36_10:
        cmp r8, rdx
        je vorbis_library_LBB36_21
        movss xmm0, dword[rbp + 4*rdx - 256]
        addss xmm0, xmm1
        movd esi, xmm0
        cmp esi, 1136623617
        jge vorbis_library_LBB36_13
        mov esi, 1136623616
vorbis_library_LBB36_13:
        mov edi, 1136689151
        cmp esi, edi
        jl vorbis_library_LBB36_15
        mov esi, 1136689151
vorbis_library_LBB36_15:
        mov word[r14 + 2*rdx], si
        inc rdx
        jmp vorbis_library_LBB36_10
vorbis_library_LBB36_21:
        mov edx, r9d
        mov r8, qword[rbp - 72]
        sub edx, r8d
        cmp eax, r9d
        mov rax, qword[rbp - 64]
        cmovg eax, edx
        mov qword[rbp - 64], rax
        add r8, 32
        add r11d, -32
        sub rbx, -128
        add r14, 64
        jmp vorbis_library_LBB36_6
vorbis_library_LBB36_22:
        mov rdx, qword[rbp - 104]
        inc rdx
        mov rdi, qword[rbp - 96]
        jmp vorbis_library_LBB36_4
vorbis_library_LBB36_23:
        cmp edi, ecx
        cmovl ecx, edi
        xor eax, eax
        mov edx, dword[rbp + 16]
        test edx, edx
        mov r11d, 0
        cmovg r11d, edx
        test ecx, ecx
        cmovle ecx, eax
        movsxd rdx, r9d
        mov rsi, qword[rbp - 48]
        add rsi, rsi
        mov qword[rbp - 48], rsi
        shl rdx, 2
        movss xmm0, dword[vorbis_library_LCPI36_0]
        mov r10d, 1136689151
vorbis_library_LBB36_24:
        cmp rax, rcx
        je vorbis_library_LBB36_25
        mov rsi, qword[rbp - 56]
        mov rsi, qword[rsi + 8*rax]
        add rsi, qword[rbp - 48]
        mov rbx, qword[r12 + 8*rax]
        add rbx, rdx
        xor r8d, r8d
vorbis_library_LBB36_29:
        cmp r11, r8
        je vorbis_library_LBB36_35
        movss xmm1, dword[rbx + 4*r8]
        addss xmm1, xmm0
        movd r9d, xmm1
        cmp r9d, 1136623617
        jge vorbis_library_LBB36_32
        mov r9d, 1136623616
vorbis_library_LBB36_32:
        cmp r9d, r10d
        jl vorbis_library_LBB36_34
        mov r9d, 1136689151
vorbis_library_LBB36_34:
        mov word[rsi + 2*r8], r9w
        inc r8
        jmp vorbis_library_LBB36_29
vorbis_library_LBB36_35:
        inc rax
        jmp vorbis_library_LBB36_24
vorbis_library_LBB36_25:
        movsxd r12, dword[rbp + 16]
        add r12, r12
        movsxd rbx, edi
vorbis_library_LBB36_26:
        cmp rcx, rbx
        jge vorbis_library_LBB36_36
        mov rax, qword[rbp - 56]
        mov rdi, qword[rax + 8*rcx]
        add rdi, qword[rbp - 48]
        xor esi, esi
        mov rdx, r12
        mov r14, rcx
        call memset
        mov rcx, r14
        inc rcx
        jmp vorbis_library_LBB36_26
vorbis_library_LBB36_36:
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
vorbis_library_LCPI37_0:
        dd 0x43c00000
convert_channels_short_interleaved:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov r14, rcx
        mov r15d, edx
        cmp edx, 6
        jg vorbis_library_LBB37_31
        cmp edi, 2
        jg vorbis_library_LBB37_31
        cmp edi, r15d
        je vorbis_library_LBB37_31
        movsxd rax, r15d
        xor ecx, ecx
        test r15d, r15d
        cmovle r15d, ecx
        movsxd rdx, r9d
        mov qword[rbp - 96], rdx
        movsxd rdx, r8d
        test edi, edi
        cmovle edi, ecx
        shl rdx, 2
        mov qword[rbp - 72], rdx
        imul rax, rax, 6
        lea r13, [channel_position]
        add r13, rax
        xor eax, eax
        mov qword[rbp - 88], r9
        mov qword[rbp - 80], rsi
        mov dword[rbp - 44], edi
vorbis_library_LBB37_4:
        cmp eax, edi
        je vorbis_library_LBB37_44
        mov dword[rbp - 48], eax
        xor ecx, ecx
        mov rbx, qword[rbp - 72]
        xor r10d, r10d
        xor r11d, r11d
        push 16
        pop rax
        mov qword[rbp - 64], rax
vorbis_library_LBB37_6:
        cmp r11, qword[rbp - 96]
        jge vorbis_library_LBB37_30
        mov qword[rbp - 112], rcx
        movsxd rax, ecx
        lea r12, [rsi + 2*rax]
        mov edx, 128
        lea rdi, [rbp - 240]
        xor esi, esi
        mov dword[rbp - 52], r10d
        mov qword[rbp - 104], r11
        call memset
        mov r11, qword[rbp - 104]
        mov r10d, dword[rbp - 52]
        xor r8d, r8d
        mov r9, qword[rbp - 88]
        mov rdx, qword[rbp - 64]
        lea eax, [rdx + r11]
        mov ecx, r9d
        sub ecx, r11d
        cmp eax, r9d
        cmovg edx, ecx
        mov qword[rbp - 64], rdx
        mov ecx, eax
        cmovg ecx, r9d
        add ecx, r10d
        test ecx, ecx
        cmovle ecx, r8d
        xor edx, edx
vorbis_library_LBB37_8:
        cmp rdx, r15
        je vorbis_library_LBB37_9
        movzx esi, byte[rdx + r13]
        and esi, 6
        je vorbis_library_LBB37_28
        cmp esi, 2
        je vorbis_library_LBB37_25
        cmp esi, 6
        jne vorbis_library_LBB37_19
        xor esi, esi
vorbis_library_LBB37_23:
        cmp rcx, rsi
        je vorbis_library_LBB37_28
        mov rdi, qword[r14 + 8*rdx]
        add rdi, rbx
        movss xmm0, dword[rdi + 4*rsi]
        addss xmm0, dword[rbp + 8*rsi - 240]
        movss dword[rbp + 8*rsi - 240], xmm0
        movss xmm0, dword[rdi + 4*rsi]
        addss xmm0, dword[rbp + 8*rsi - 236]
        movss dword[rbp + 8*rsi - 236], xmm0
        inc rsi
        jmp vorbis_library_LBB37_23
vorbis_library_LBB37_25:
        xor esi, esi
vorbis_library_LBB37_26:
        cmp rcx, rsi
        je vorbis_library_LBB37_28
        mov rdi, qword[r14 + 8*rdx]
        add rdi, rbx
        movss xmm0, dword[rdi + 4*rsi]
        addss xmm0, dword[rbp + 8*rsi - 240]
        movss dword[rbp + 8*rsi - 240], xmm0
        inc rsi
        jmp vorbis_library_LBB37_26
vorbis_library_LBB37_19:
        xor esi, esi
vorbis_library_LBB37_20:
        cmp rcx, rsi
        je vorbis_library_LBB37_28
        mov rdi, qword[r14 + 8*rdx]
        add rdi, rbx
        movss xmm0, dword[rdi + 4*rsi]
        addss xmm0, dword[rbp + 8*rsi - 236]
        movss dword[rbp + 8*rsi - 236], xmm0
        inc rsi
        jmp vorbis_library_LBB37_20
vorbis_library_LBB37_28:
        inc rdx
        jmp vorbis_library_LBB37_8
vorbis_library_LBB37_9:
        cmp r9d, eax
        cmovl eax, r9d
        add eax, r10d
        add eax, eax
        test eax, eax
        cmovle eax, r8d
        add eax, eax
        xor ecx, ecx
        mov rsi, qword[rbp - 80]
        movss xmm1, dword[vorbis_library_LCPI37_0]
vorbis_library_LBB37_10:
        cmp rax, rcx
        je vorbis_library_LBB37_29
        movss xmm0, dword[rbp + 2*rcx - 240]
        addss xmm0, xmm1
        movd edx, xmm0
        cmp edx, 1136623617
        jge vorbis_library_LBB37_13
        mov edx, 1136623616
vorbis_library_LBB37_13:
        mov edi, 1136689151
        cmp edx, edi
        jl vorbis_library_LBB37_15
        mov edx, 1136689151
vorbis_library_LBB37_15:
        mov word[r12 + rcx], dx
        add rcx, 2
        jmp vorbis_library_LBB37_10
vorbis_library_LBB37_29:
        add r11, 16
        add r10d, -16
        add rbx, 64
        mov rcx, qword[rbp - 112]
        add ecx, 32
        jmp vorbis_library_LBB37_6
vorbis_library_LBB37_30:
        mov eax, dword[rbp - 48]
        inc eax
        mov edi, dword[rbp - 44]
        jmp vorbis_library_LBB37_4
vorbis_library_LBB37_31:
        cmp edi, r15d
        cmovl r15d, edi
        xor eax, eax
        test r15d, r15d
        cmovle r15d, eax
        movsxd rcx, r8d
        test r9d, r9d
        cmovle r9d, eax
        lea edx, [r15 + r15]
        movss xmm0, dword[vorbis_library_LCPI37_0]
        mov r10d, 1136689151
vorbis_library_LBB37_32:
        cmp rax, r9
        je vorbis_library_LBB37_44
        lea rbx, [4*rax]
        xor r11d, r11d
vorbis_library_LBB37_34:
        cmp rdx, r11
        je vorbis_library_LBB37_35
        mov r8, qword[r14 + 4*r11]
        add r8, rbx
        movss xmm1, dword[r8 + 4*rcx]
        addss xmm1, xmm0
        movd r8d, xmm1
        cmp r8d, 1136623617
        jge vorbis_library_LBB37_40
        mov r8d, 1136623616
vorbis_library_LBB37_40:
        cmp r8d, r10d
        jl vorbis_library_LBB37_42
        mov r8d, 1136689151
vorbis_library_LBB37_42:
        mov word[rsi + r11], r8w
        add r11, 2
        jmp vorbis_library_LBB37_34
vorbis_library_LBB37_35:
        add rsi, r11
        mov r8d, r15d
vorbis_library_LBB37_36:
        cmp r8d, edi
        jge vorbis_library_LBB37_43
        and word[rsi], 0
        add rsi, 2
        inc r8d
        jmp vorbis_library_LBB37_36
vorbis_library_LBB37_43:
        inc rax
        jmp vorbis_library_LBB37_32
vorbis_library_LBB37_44:
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stb_vorbis_get_frame_short_interleaved:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rdi
        mov qword[rbp - 64], rdx
        cmp esi, 1
        jne vorbis_library_LBB38_2
        push 1
        pop rsi
        lea rdx, [rbp - 64]
        mov rdi, r14
        call stb_vorbis_get_frame_short
        mov r12d, eax
        jmp vorbis_library_LBB38_6
vorbis_library_LBB38_2:
        mov rbx, rdx
        mov r15d, esi
        mov dword[rbp - 44], ecx
        xor r12d, r12d
        lea rdx, [rbp - 56]
        mov rdi, r14
        xor esi, esi
        call stb_vorbis_get_frame_float
        test eax, eax
        je vorbis_library_LBB38_6
        mov r13d, eax
        mov ecx, eax
        imul ecx, r15d
        mov eax, dword[rbp - 44]
        cmp ecx, eax
        jle vorbis_library_LBB38_5
        cdq
        idiv r15d
        mov r13d, eax
vorbis_library_LBB38_5:
        mov edx, dword[r14 + 4]
        mov rcx, qword[rbp - 56]
        mov edi, r15d
        mov rsi, rbx
        xor r8d, r8d
        mov r9d, r13d
        call convert_channels_short_interleaved
        mov r12d, r13d
vorbis_library_LBB38_6:
        mov eax, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stb_vorbis_get_samples_short_interleaved:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov eax, ecx
        mov rbx, rdx
        mov r15, rdi
        cdq
        mov dword[rbp - 44], esi
        idiv esi
        mov r14d, eax
        lea rax, [rdi + 888]
        mov qword[rbp - 56], rax
        xor r12d, r12d
vorbis_library_LBB39_1:
        mov r13d, r14d
        sub r13d, r12d
        jle vorbis_library_LBB39_7
        mov r8d, dword[r15 + 1892]
        mov eax, dword[r15 + 1896]
        sub eax, r8d
        lea ecx, [rax + r12]
        cmp ecx, r14d
        cmovl r13d, eax
        test r13d, r13d
        je vorbis_library_LBB39_4
        mov edx, dword[r15 + 4]
        mov edi, dword[rbp - 44]
        mov rsi, rbx
        mov rcx, qword[rbp - 56]
        mov r9d, r13d
        call convert_channels_short_interleaved
        mov r8d, dword[r15 + 1892]
vorbis_library_LBB39_4:
        add r12d, r13d
        add r8d, r13d
        mov dword[r15 + 1892], r8d
        cmp r12d, r14d
        je vorbis_library_LBB39_5
        imul r13d, dword[rbp - 44]
        movsxd rax, r13d
        lea rbx, [rbx + 2*rax]
        mov rdi, r15
        xor esi, esi
        lea rdx, [rbp - 64]
        call stb_vorbis_get_frame_float
        test eax, eax
        jne vorbis_library_LBB39_1
        jmp vorbis_library_LBB39_7
vorbis_library_LBB39_5:
        mov r12d, r14d
vorbis_library_LBB39_7:
        mov eax, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stb_vorbis_get_samples_short:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12d, ecx
        mov qword[rbp - 56], rdx
        mov dword[rbp - 44], esi
        mov r13, rdi
        lea r15, [rdi + 888]
        xor ebx, ebx
vorbis_library_LBB40_1:
        mov r14d, r12d
        sub r14d, ebx
        jle vorbis_library_LBB40_7
        mov r9d, dword[r13 + 1892]
        mov eax, dword[r13 + 1896]
        sub eax, r9d
        lea ecx, [rax + rbx]
        cmp ecx, r12d
        cmovl r14d, eax
        test r14d, r14d
        je vorbis_library_LBB40_4
        mov ecx, dword[r13 + 4]
        mov dword[rsp], r14d
        mov edi, dword[rbp - 44]
        mov rsi, qword[rbp - 56]
        mov edx, ebx
        mov r8, r15
        call convert_samples_short
        mov r9d, dword[r13 + 1892]
vorbis_library_LBB40_4:
        add ebx, r14d
        add r9d, r14d
        mov dword[r13 + 1892], r9d
        cmp ebx, r12d
        je vorbis_library_LBB40_5
        mov rdi, r13
        xor esi, esi
        lea rdx, [rbp - 64]
        call stb_vorbis_get_frame_float
        test eax, eax
        jne vorbis_library_LBB40_1
        jmp vorbis_library_LBB40_7
vorbis_library_LBB40_5:
        mov ebx, r12d
vorbis_library_LBB40_7:
        mov eax, ebx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stb_vorbis_decode_filename:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
        pop rbp
        ret
stb_vorbis_decode_memory:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov rbx, rcx
        mov r14, rdx
        lea rdx, [rbp - 20]
        xor ecx, ecx
        call stb_vorbis_open_memory
        test rax, rax
        je vorbis_library_LBB42_1
        mov rcx, rax
        mov eax, dword[rax + 4]
        mov dword[r14], eax
        push -2
        pop rax
        test rbx, rbx
        je vorbis_library_LBB42_4
        mov ecx, dword[rcx]
        mov dword[rbx], ecx
        jmp vorbis_library_LBB42_4
vorbis_library_LBB42_1:
        push -1
        pop rax
vorbis_library_LBB42_4:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
stb_vorbis_get_samples_float_interleaved:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov eax, ecx
        mov rbx, rdx
        mov r14d, esi
        mov r15, rdi
        cdq
        idiv esi
        mov r9d, eax
        mov r12d, dword[rdi + 4]
        cmp r12d, esi
        cmovge r12d, esi
        xor r10d, r10d
        test r12d, r12d
        cmovle r12d, r10d
        lea r13, [4*r12]
        mov dword[rbp - 44], eax
vorbis_library_LBB43_1:
        mov eax, r9d
        sub eax, r10d
        jle vorbis_library_LBB43_13
        mov edx, dword[r15 + 1896]
        movsxd rcx, dword[r15 + 1892]
        sub edx, ecx
        lea esi, [rdx + r10]
        cmp esi, r9d
        cmovl eax, edx
        test eax, eax
        mov edx, 0
        cmovg edx, eax
        xor esi, esi
vorbis_library_LBB43_3:
        cmp rsi, rdx
        je vorbis_library_LBB43_10
        xor edi, edi
vorbis_library_LBB43_5:
        cmp r13, rdi
        je vorbis_library_LBB43_6
        lea r8, [4*rsi]
        add r8, qword[r15 + 2*rdi + 888]
        movss xmm0, dword[r8 + 4*rcx]
        movss dword[rbx + rdi], xmm0
        add rdi, 4
        jmp vorbis_library_LBB43_5
vorbis_library_LBB43_6:
        add rbx, rdi
        mov edi, r12d
vorbis_library_LBB43_7:
        cmp edi, r14d
        jge vorbis_library_LBB43_9
        and dword[rbx], 0
        add rbx, 4
        inc edi
        jmp vorbis_library_LBB43_7
vorbis_library_LBB43_9:
        inc rsi
        jmp vorbis_library_LBB43_3
vorbis_library_LBB43_10:
        add r10d, eax
        add ecx, eax
        mov dword[r15 + 1892], ecx
        cmp r10d, r9d
        je vorbis_library_LBB43_11
        mov rdi, r15
        xor esi, esi
        lea rdx, [rbp - 64]
        mov qword[rbp - 56], r10
        call stb_vorbis_get_frame_float
        mov r10, qword[rbp - 56]
        mov r9d, dword[rbp - 44]
        test eax, eax
        jne vorbis_library_LBB43_1
        jmp vorbis_library_LBB43_13
vorbis_library_LBB43_11:
        mov r10d, r9d
vorbis_library_LBB43_13:
        mov eax, r10d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stb_vorbis_get_samples_float:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, ecx
        mov r14, rdx
        mov r12, rdi
        mov eax, dword[rdi + 4]
        cmp eax, esi
        cmovge eax, esi
        xor r15d, r15d
        test eax, eax
        cmovle eax, r15d
        mov qword[rbp - 56], rax
        movsxd rax, esi
        mov qword[rbp - 72], rax
        mov dword[rbp - 44], ecx
vorbis_library_LBB44_1:
        mov esi, ebx
        sub esi, r15d
        jle vorbis_library_LBB44_12
        mov eax, dword[r12 + 1892]
        mov ecx, dword[r12 + 1896]
        sub ecx, eax
        lea edx, [rcx + r15]
        cmp edx, ebx
        cmovl esi, ecx
        test esi, esi
        je vorbis_library_LBB44_9
        mov qword[rbp - 64], r15
        movsxd r15, r15d
        mov dword[rbp - 48], esi
        movsxd r13, esi
        shl r13, 2
        shl r15, 2
        xor ebx, ebx
vorbis_library_LBB44_4:
        cmp qword[rbp - 56], rbx
        je vorbis_library_LBB44_5
        mov rdi, qword[r14 + 8*rbx]
        add rdi, r15
        movsxd rsi, dword[r12 + 1892]
        shl rsi, 2
        add rsi, qword[r12 + 8*rbx + 888]
        mov rdx, r13
        call memcpy
        inc rbx
        jmp vorbis_library_LBB44_4
vorbis_library_LBB44_5:
        mov rbx, qword[rbp - 56]
vorbis_library_LBB44_6:
        cmp rbx, qword[rbp - 72]
        jge vorbis_library_LBB44_8
        mov rdi, qword[r14 + 8*rbx]
        add rdi, r15
        xor esi, esi
        mov rdx, r13
        call memset
        inc rbx
        jmp vorbis_library_LBB44_6
vorbis_library_LBB44_8:
        mov eax, dword[r12 + 1892]
        mov ebx, dword[rbp - 44]
        mov r15, qword[rbp - 64]
        mov esi, dword[rbp - 48]
vorbis_library_LBB44_9:
        add r15d, esi
        add eax, esi
        mov dword[r12 + 1892], eax
        cmp r15d, ebx
        je vorbis_library_LBB44_10
        mov rdi, r12
        xor esi, esi
        lea rdx, [rbp - 80]
        call stb_vorbis_get_frame_float
        test eax, eax
        jne vorbis_library_LBB44_1
        jmp vorbis_library_LBB44_12
vorbis_library_LBB44_10:
        mov r15d, ebx
vorbis_library_LBB44_12:
        mov eax, r15d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
vorbis_decode_initial:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15, r9
        mov qword[rbp - 64], r8
        mov rbx, rcx
        mov qword[rbp - 56], rdx
        mov qword[rbp - 48], rsi
        mov r12, rdi
        and qword[rdi + 1892], 0
        push 1
        pop r13
        xor r14d, r14d
vorbis_library_LBB45_1:
        cmp dword[r12 + 152], 0
        jne vorbis_library_LBB45_20
        mov rdi, r12
        call maybe_start_packet
        test eax, eax
        je vorbis_library_LBB45_20
        mov rdi, r12
        mov esi, r13d
        call get_bits
        test eax, eax
        je vorbis_library_LBB45_7
        cmp byte[r12 + 92], 0
        jne vorbis_library_LBB45_5
vorbis_library_LBB45_6:
        mov rdi, r12
        call get8_packet
        cmp eax, -1
        jne vorbis_library_LBB45_6
        jmp vorbis_library_LBB45_1
vorbis_library_LBB45_7:
        mov edi, dword[r12 + 496]
        dec edi
        call ilog
        mov rdi, r12
        mov esi, eax
        call get_bits
        cmp eax, -1
        je vorbis_library_LBB45_20
        cmp eax, dword[r12 + 496]
        jge vorbis_library_LBB45_20
        mov dword[r15], eax
        cdqe
        imul rax, rax, 6
        cmp byte[r12 + rax + 500], 0
        je vorbis_library_LBB45_10
        add rax, r12
        add rax, 500
        mov qword[rbp - 80], rax
        mov r14d, dword[r12 + 172]
        push 1
        pop r15
        mov rdi, r12
        mov esi, r15d
        call get_bits
        mov dword[rbp - 68], eax
        mov rdi, r12
        mov esi, r15d
        call get_bits
        test eax, eax
        setne cl
        mov eax, r14d
        sar eax, 1
        mov rdx, qword[rbp - 80]
        cmp byte[rdx], 0
        sete dl
        je vorbis_library_LBB45_12
        cmp dword[rbp - 68], 0
        mov rsi, qword[rbp - 64]
        mov rdi, qword[rbp - 56]
        mov r8, qword[rbp - 48]
        jne vorbis_library_LBB45_13
        mov edx, r14d
        sub edx, dword[r12 + 168]
        sar edx, 2
        mov dword[r8], edx
        mov edx, dword[r12 + 168]
        add edx, r14d
        sar edx, 2
        jmp vorbis_library_LBB45_16
vorbis_library_LBB45_5:
        mov dword[r12 + 156], 35
        jmp vorbis_library_LBB45_20
vorbis_library_LBB45_10:
        mov r14d, dword[r12 + 168]
        mov eax, r14d
        sar eax, 1
        mov dl, 1
        xor ecx, ecx
vorbis_library_LBB45_12:
        mov rsi, qword[rbp - 64]
        mov rdi, qword[rbp - 56]
        mov r8, qword[rbp - 48]
vorbis_library_LBB45_13:
        or cl, dl
        and dword[r8], 0
        mov edx, eax
vorbis_library_LBB45_16:
        mov dword[rdi], edx
        test cl, 1
        je vorbis_library_LBB45_17
        mov dword[rbx], eax
        jmp vorbis_library_LBB45_19
vorbis_library_LBB45_17:
        lea r14d, [r14 + 2*r14]
        mov eax, r14d
        sub eax, dword[r12 + 168]
        sar eax, 2
        mov dword[rbx], eax
        add r14d, dword[r12 + 168]
        sar r14d, 2
vorbis_library_LBB45_19:
        mov dword[rsi], r14d
        mov r14d, r13d
vorbis_library_LBB45_20:
        mov eax, r14d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
get_bits:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov edx, dword[rdi + 1784]
        xor r15d, r15d
        test edx, edx
        js vorbis_library_LBB46_10
        mov r14d, esi
        mov rbx, rdi
        cmp edx, esi
        jge vorbis_library_LBB46_9
        cmp r14d, 24
        jbe vorbis_library_LBB46_4
        push 24
        pop rsi
        mov rdi, rbx
        call get_bits
        mov r12d, eax
        add r14d, -24
        mov rdi, rbx
        mov esi, r14d
        call get_bits
        mov r15d, eax
        shl r15d, 24
        add r15d, r12d
        jmp vorbis_library_LBB46_10
vorbis_library_LBB46_4:
        test edx, edx
        jne vorbis_library_LBB46_6
        and dword[rbx + 1780], 0
vorbis_library_LBB46_6:
        cmp edx, r14d
        jge vorbis_library_LBB46_9
        mov rdi, rbx
        call get8_packet_raw
        cmp eax, -1
        je vorbis_library_LBB46_11
        mov edx, dword[rbx + 1784]
        mov ecx, edx
        shl eax, cl
        add dword[rbx + 1780], eax
        add edx, 8
        mov dword[rbx + 1784], edx
        jmp vorbis_library_LBB46_6
vorbis_library_LBB46_9:
        push -1
        pop r15
        mov ecx, r14d
        shl r15d, cl
        mov eax, dword[rbx + 1780]
        not r15d
        and r15d, eax
        shr eax, cl
        mov dword[rbx + 1780], eax
        sub edx, r14d
        mov dword[rbx + 1784], edx
vorbis_library_LBB46_10:
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
vorbis_library_LBB46_11:
        or dword[rbx + 1784], -1
        jmp vorbis_library_LBB46_10
ilog:
        push rbp
        mov rbp, rsp
        test edi, edi
        js vorbis_library_LBB47_1
        cmp edi, 16383
        ja vorbis_library_LBB47_8
        cmp edi, 15
        ja vorbis_library_LBB47_5
        mov eax, edi
        lea rcx, [ilog.log2_4]
        movsx eax, byte[rax + rcx]
        jmp vorbis_library_LBB47_15
vorbis_library_LBB47_1:
        xor eax, eax
vorbis_library_LBB47_15:
        pop rbp
        ret
vorbis_library_LBB47_8:
        cmp edi, 16777215
        ja vorbis_library_LBB47_12
        cmp edi, 524287
        ja vorbis_library_LBB47_11
        shr edi, 15
        lea rax, [ilog.log2_4]
        movsx eax, byte[rdi + rax]
        add eax, 15
        jmp vorbis_library_LBB47_15
vorbis_library_LBB47_5:
        cmp edi, 511
        ja vorbis_library_LBB47_7
        shr edi, 5
        lea rax, [ilog.log2_4]
        movsx eax, byte[rdi + rax]
        add eax, 5
        jmp vorbis_library_LBB47_15
vorbis_library_LBB47_12:
        cmp edi, 536870911
        ja vorbis_library_LBB47_14
        shr edi, 25
        lea rax, [ilog.log2_4]
        movsx eax, byte[rdi + rax]
        add eax, 25
        jmp vorbis_library_LBB47_15
vorbis_library_LBB47_11:
        shr edi, 20
        lea rax, [ilog.log2_4]
        movsx eax, byte[rdi + rax]
        add eax, 20
        jmp vorbis_library_LBB47_15
vorbis_library_LBB47_7:
        shr edi, 10
        lea rax, [ilog.log2_4]
        movsx eax, byte[rdi + rax]
        add eax, 10
        jmp vorbis_library_LBB47_15
vorbis_library_LBB47_14:
        shr edi, 30
        lea rax, [ilog.log2_4]
        movsx eax, byte[rdi + rax]
        add eax, 30
        jmp vorbis_library_LBB47_15
get8_packet_raw:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov al, byte[rdi + 1764]
        test al, al
        je vorbis_library_LBB48_1
vorbis_library_LBB48_4:
        dec al
        mov byte[rbx + 1764], al
        inc dword[rbx + 1788]
        mov rdi, rbx
        call get8
        movzx r14d, al
        jmp vorbis_library_LBB48_5
vorbis_library_LBB48_1:
        push -1
        pop r14
        cmp dword[rbx + 1772], 0
        je vorbis_library_LBB48_2
vorbis_library_LBB48_5:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
vorbis_library_LBB48_2:
        mov rdi, rbx
        call next_segment
        test eax, eax
        je vorbis_library_LBB48_5
        mov al, byte[rbx + 1764]
        jmp vorbis_library_LBB48_4
next_segment:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        cmp dword[rdi + 1772], 0
        jne vorbis_library_LBB49_11
        mov r14, rdi
        mov eax, dword[rdi + 1768]
        cmp eax, -1
        je vorbis_library_LBB49_2
vorbis_library_LBB49_6:
        lea ecx, [rax + 1]
        mov dword[r14 + 1768], ecx
        movsxd rdx, eax
        movzx ebx, byte[r14 + rdx + 1508]
        cmp ebx, 255
        je vorbis_library_LBB49_8
        mov dword[r14 + 1772], 1
        mov dword[r14 + 1776], eax
vorbis_library_LBB49_8:
        cmp ecx, dword[r14 + 1504]
        jl vorbis_library_LBB49_10
        or dword[r14 + 1768], -1
vorbis_library_LBB49_10:
        mov byte[r14 + 1764], bl
vorbis_library_LBB49_11:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
vorbis_library_LBB49_2:
        mov eax, dword[r14 + 1504]
        dec eax
        mov dword[r14 + 1776], eax
        mov rdi, r14
        call start_page
        test eax, eax
        je vorbis_library_LBB49_3
        test byte[r14 + 1763], 1
        jne vorbis_library_LBB49_5
        mov dword[r14 + 156], 32
        jmp vorbis_library_LBB49_11
vorbis_library_LBB49_3:
        mov dword[r14 + 1772], 1
        jmp vorbis_library_LBB49_11
vorbis_library_LBB49_5:
        mov eax, dword[r14 + 1768]
        jmp vorbis_library_LBB49_6
get8:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 64]
        test rax, rax
        je vorbis_library_LBB50_4
        cmp rax, qword[rbx + 80]
        jae vorbis_library_LBB50_2
        lea rcx, [rax + 1]
        mov qword[rbx + 64], rcx
        mov al, byte[rax]
        jmp vorbis_library_LBB50_5
vorbis_library_LBB50_4:
        mov rdi, qword[rbx + 48]
        call fgetc
        cmp eax, -1
        jne vorbis_library_LBB50_5
vorbis_library_LBB50_2:
        mov dword[rbx + 152], 1
        xor eax, eax
vorbis_library_LBB50_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
start_page:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call get8
        cmp al, 79
        jne vorbis_library_LBB51_4
        mov rdi, rbx
        call get8
        cmp al, 103
        jne vorbis_library_LBB51_4
        mov rdi, rbx
        call get8
        cmp al, 103
        jne vorbis_library_LBB51_4
        mov rdi, rbx
        call get8
        cmp al, 83
        jne vorbis_library_LBB51_4
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp start_page_no_capturepattern
vorbis_library_LBB51_4:
        mov dword[rbx + 156], 30
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
start_page_no_capturepattern:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        cmp byte[rdi + 1765], 0
        je vorbis_library_LBB52_3
        cmp byte[rbx + 92], 0
        jne vorbis_library_LBB52_3
        mov rdi, rbx
        call stb_vorbis_get_file_offset
        add eax, -4
        mov dword[rbx + 100], eax
vorbis_library_LBB52_3:
        mov rdi, rbx
        call get8
        test al, al
        je vorbis_library_LBB52_5
        mov dword[rbx + 156], 31
vorbis_library_LBB52_19:
        xor eax, eax
        jmp vorbis_library_LBB52_20
vorbis_library_LBB52_5:
        mov rdi, rbx
        call get8
        mov byte[rbx + 1763], al
        mov rdi, rbx
        call get32
        mov r14d, eax
        mov rdi, rbx
        call get32
        mov r12d, eax
        mov rdi, rbx
        call get32
        mov rdi, rbx
        call get32
        mov dword[rbx + 1500], eax
        mov rdi, rbx
        call get32
        mov rdi, rbx
        call get8
        movzx edx, al
        mov dword[rbx + 1504], edx
        lea r15, [rbx + 1508]
        mov rdi, rbx
        mov rsi, r15
        call getn
        test eax, eax
        je vorbis_library_LBB52_18
        mov dword[rbx + 1792], -2
        cmp r14d, -1
        jne vorbis_library_LBB52_8
        cmp r12d, -1
        je vorbis_library_LBB52_12
vorbis_library_LBB52_8:
        mov eax, dword[rbx + 1504]
        lea rcx, [rax + rbx]
        add rcx, 1507
vorbis_library_LBB52_9:
        test eax, eax
        jle vorbis_library_LBB52_12
        dec eax
        cmp byte[rcx], -1
        lea rcx, [rcx - 1]
        je vorbis_library_LBB52_9
        mov dword[rbx + 1792], eax
        mov dword[rbx + 1796], r14d
vorbis_library_LBB52_12:
        cmp byte[rbx + 1765], 0
        je vorbis_library_LBB52_17
        mov eax, dword[rbx + 1504]
        xor ecx, ecx
        test eax, eax
        mov esi, 0
        cmovg esi, eax
        xor edx, edx
vorbis_library_LBB52_14:
        cmp rsi, rcx
        je vorbis_library_LBB52_16
        movzx edi, byte[r15 + rcx]
        add edx, edi
        inc rcx
        jmp vorbis_library_LBB52_14
vorbis_library_LBB52_16:
        mov ecx, dword[rbx + 100]
        add edx, eax
        lea eax, [rcx + rdx]
        add eax, 27
        mov dword[rbx + 104], eax
        mov dword[rbx + 108], r14d
vorbis_library_LBB52_17:
        and dword[rbx + 1768], 0
        push 1
        pop rax
vorbis_library_LBB52_20:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
vorbis_library_LBB52_18:
        mov dword[rbx + 156], 10
        jmp vorbis_library_LBB52_19
fgetc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rcx, qword[rdi + 48]
        cmp rcx, qword[rdi + 40]
        jne vorbis_library_LBB53_3
        mov qword[rbx + 32], rcx
        mov rdi, qword[rbx]
        lea rsi, [rbx + 56]
        mov edx, 16384
        call qword[rbx + 8]
        add rax, qword[rbx + 40]
        mov qword[rbx + 40], rax
        mov rcx, qword[rbx + 48]
        cmp rcx, rax
        jne vorbis_library_LBB53_3
        push -1
        pop rax
        jmp vorbis_library_LBB53_4
vorbis_library_LBB53_3:
        lea rax, [rcx + 1]
        mov qword[rbx + 48], rax
        sub rcx, qword[rbx + 32]
        movzx eax, byte[rbx + rcx + 56]
vorbis_library_LBB53_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
prep_huffman:
        mov eax, dword[rdi + 1784]
        cmp eax, 24
        jg vorbis_library_LBB54_8
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        test eax, eax
        jne vorbis_library_LBB54_3
        and dword[rbx + 1780], 0
vorbis_library_LBB54_3:
        cmp dword[rbx + 1772], 0
        je vorbis_library_LBB54_5
        cmp byte[rbx + 1764], 0
        je vorbis_library_LBB54_7
vorbis_library_LBB54_5:
        mov rdi, rbx
        call get8_packet_raw
        cmp eax, -1
        je vorbis_library_LBB54_7
        mov ecx, dword[rbx + 1784]
        shl eax, cl
        add dword[rbx + 1780], eax
        lea eax, [rcx + 8]
        mov dword[rbx + 1784], eax
        cmp ecx, 17
        jl vorbis_library_LBB54_3
vorbis_library_LBB54_7:
        add rsp, 8
        pop rbx
        pop rbp
vorbis_library_LBB54_8:
        ret
codebook_decode_scalar_raw:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        call prep_huffman
        mov rsi, qword[r14 + 40]
        test rsi, rsi
        je vorbis_library_LBB55_1
        mov edi, dword[r14 + 4]
        cmp edi, 9
        jl vorbis_library_LBB55_17
        mov rcx, qword[r14 + 2096]
        test rcx, rcx
        jne vorbis_library_LBB55_5
vorbis_library_LBB55_17:
        xor edx, edx
        test edi, edi
        cmovle edi, edx
        push -1
        pop rax
vorbis_library_LBB55_18:
        cmp rdi, rdx
        je vorbis_library_LBB55_24
        mov r8, qword[r14 + 8]
        movzx ecx, byte[r8 + rdx]
        cmp ecx, 255
        je vorbis_library_LBB55_23
        mov r9d, dword[rbx + 1780]
        mov r10d, eax
        shl r10d, cl
        not r10d
        and r10d, r9d
        cmp dword[rsi + 4*rdx], r10d
        je vorbis_library_LBB55_21
vorbis_library_LBB55_23:
        inc rdx
        jmp vorbis_library_LBB55_18
vorbis_library_LBB55_1:
        mov rcx, qword[r14 + 2096]
        test rcx, rcx
        je vorbis_library_LBB55_2
vorbis_library_LBB55_5:
        mov edx, dword[rbx + 1780]
        mov eax, edx
        bswap eax
        mov esi, eax
        shr esi, 4
        mov edi, 252645135
        and esi, edi
        and eax, edi
        shl eax, 4
        or eax, esi
        mov esi, 858993459
        mov edi, eax
        and edi, esi
        shr eax, 2
        and eax, esi
        lea eax, [rax + 4*rdi]
        mov esi, 1431655765
        mov edi, eax
        and edi, esi
        shr eax, 1
        and eax, esi
        lea esi, [rax + 2*rdi]
        mov edi, dword[r14 + 2112]
        xor eax, eax
vorbis_library_LBB55_6:
        cmp edi, 2
        jl vorbis_library_LBB55_11
        mov r8d, edi
        shr r8d, 1
        lea r9d, [r8 + rax]
        cmp dword[rcx + 4*r9], esi
        ja vorbis_library_LBB55_8
        sub edi, r8d
        mov r8d, edi
        jmp vorbis_library_LBB55_10
vorbis_library_LBB55_8:
        mov r9d, eax
vorbis_library_LBB55_10:
        mov eax, r9d
        mov edi, r8d
        jmp vorbis_library_LBB55_6
vorbis_library_LBB55_11:
        cmp byte[r14 + 27], 0
        jne vorbis_library_LBB55_13
        mov rcx, qword[r14 + 2104]
        mov eax, eax
        mov eax, dword[rcx + 4*rax]
vorbis_library_LBB55_13:
        mov rcx, qword[r14 + 8]
        movsxd rsi, eax
        movzx ecx, byte[rcx + rsi]
        mov esi, dword[rbx + 1784]
        sub esi, ecx
        jge vorbis_library_LBB55_15
        push -1
        pop rax
        xor esi, esi
        jmp vorbis_library_LBB55_16
vorbis_library_LBB55_24:
        mov dword[rbx + 156], 21
        jmp vorbis_library_LBB55_25
vorbis_library_LBB55_15:
        shr edx, cl
        mov dword[rbx + 1780], edx
vorbis_library_LBB55_16:
        mov dword[rbx + 1784], esi
        jmp vorbis_library_LBB55_26
vorbis_library_LBB55_21:
        mov esi, dword[rbx + 1784]
        cmp esi, ecx
        jge vorbis_library_LBB55_22
vorbis_library_LBB55_25:
        and dword[rbx + 1784], 0
        jmp vorbis_library_LBB55_26
vorbis_library_LBB55_2:
        push -1
        pop rax
        jmp vorbis_library_LBB55_26
vorbis_library_LBB55_22:
        shr r9d, cl
        mov dword[rbx + 1780], r9d
        movzx eax, byte[r8 + rdx]
        sub esi, eax
        mov dword[rbx + 1784], esi
        mov eax, edx
vorbis_library_LBB55_26:
        pop rbx
        pop r14
        pop rbp
        ret
setup_temp_malloc:
        push rbp
        mov rbp, rsp
        cmp esi, 2147483640
        ja vorbis_library_LBB56_1
        mov rax, qword[rdi + 128]
        test rax, rax
        je vorbis_library_LBB56_1
        add esi, 7
        and esi, 2147483640
        mov ecx, dword[rdi + 148]
        mov edx, ecx
        sub edx, dword[rdi + 144]
        cmp esi, edx
        jle vorbis_library_LBB56_4
vorbis_library_LBB56_1:
        xor eax, eax
vorbis_library_LBB56_5:
        pop rbp
        ret
vorbis_library_LBB56_4:
        sub ecx, esi
        mov dword[rdi + 148], ecx
        movsxd rcx, ecx
        add rax, rcx
        jmp vorbis_library_LBB56_5
codebook_decode_deinterleave_repeat:
        cmp byte[rsi + 25], 0
        je vorbis_library_LBB57_22
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r12d, ecx
        mov r13, rdx
        mov r14, rsi
        mov r10d, dword[rbp + 24]
        mov r11d, dword[rsi]
        mov qword[rbp - 88], r9
        mov r15d, dword[r9]
        mov qword[rbp - 80], r8
        mov ebx, dword[r8]
        mov eax, dword[rbp + 16]
        imul eax, ecx
        mov dword[rbp - 68], eax
        xor r9d, r9d
        xorps xmm2, xmm2
        mov qword[rbp - 56], rdi
vorbis_library_LBB57_2:
        test r10d, r10d
        jle vorbis_library_LBB57_24
        cmp dword[rdi + 1784], 9
        jg vorbis_library_LBB57_5
        mov rdi, qword[rbp - 56]
        mov dword[rbp - 44], r10d
        mov qword[rbp - 64], r11
        call prep_huffman
        xorps xmm2, xmm2
        xor r9d, r9d
        mov r11, qword[rbp - 64]
        mov r10d, dword[rbp - 44]
        mov rdi, qword[rbp - 56]
vorbis_library_LBB57_5:
        mov edx, dword[rdi + 1780]
        mov eax, edx
        and eax, 1023
        movsx eax, word[r14 + 2*rax + 48]
        test eax, eax
        js vorbis_library_LBB57_13
        mov rcx, qword[r14 + 8]
        movsxd rsi, eax
        movzx ecx, byte[rcx + rsi]
        shr edx, cl
        mov dword[rdi + 1780], edx
        mov edx, dword[rdi + 1784]
        sub edx, ecx
        test edx, edx
        cmovle edx, r9d
        mov dword[rdi + 1784], edx
        js vorbis_library_LBB57_14
        jmp vorbis_library_LBB57_7
vorbis_library_LBB57_13:
        mov rdi, qword[rbp - 56]
        mov rsi, r14
        mov dword[rbp - 44], r10d
        mov qword[rbp - 64], r11
        call codebook_decode_scalar_raw
        xorps xmm2, xmm2
        xor r9d, r9d
        mov r11, qword[rbp - 64]
        mov r10d, dword[rbp - 44]
        mov rdi, qword[rbp - 56]
        test eax, eax
        js vorbis_library_LBB57_14
vorbis_library_LBB57_7:
        mov ecx, r15d
        imul ecx, r12d
        lea edx, [r11 + rbx]
        add edx, ecx
        mov r8d, dword[rbp - 68]
        mov esi, r8d
        sub esi, ecx
        add esi, ebx
        cmp edx, r8d
        cmovg r11d, esi
        imul eax, dword[r14]
        test r11d, r11d
        mov ecx, 0
        cmovg ecx, r11d
        cmp byte[r14 + 26], 0
        cdqe
        je vorbis_library_LBB57_17
        xorps xmm0, xmm0
vorbis_library_LBB57_9:
        sub rcx, 1
        jb vorbis_library_LBB57_21
        mov rdx, qword[r14 + 32]
        addss xmm0, dword[rdx + 4*rax]
        movsxd rdx, ebx
        mov rdx, qword[r13 + 8*rdx]
        test rdx, rdx
        je vorbis_library_LBB57_12
        movsxd rsi, r15d
        movss xmm1, dword[rdx + 4*rsi]
        addss xmm1, xmm0
        movss dword[rdx + 4*rsi], xmm1
vorbis_library_LBB57_12:
        inc ebx
        xor edx, edx
        cmp ebx, r12d
        sete dl
        cmove ebx, r9d
        add r15d, edx
        inc rax
        jmp vorbis_library_LBB57_9
vorbis_library_LBB57_18:
        movsxd rdx, ebx
        mov rdx, qword[r13 + 8*rdx]
        test rdx, rdx
        je vorbis_library_LBB57_20
        mov rsi, qword[r14 + 32]
        movss xmm0, dword[rsi + 4*rax]
        addss xmm0, xmm2
        movsxd rsi, r15d
        addss xmm0, dword[rdx + 4*rsi]
        movss dword[rdx + 4*rsi], xmm0
vorbis_library_LBB57_20:
        inc ebx
        xor edx, edx
        cmp ebx, r12d
        sete dl
        cmove ebx, r9d
        add r15d, edx
        inc rax
vorbis_library_LBB57_17:
        sub rcx, 1
        jae vorbis_library_LBB57_18
vorbis_library_LBB57_21:
        sub r10d, r11d
        jmp vorbis_library_LBB57_2
vorbis_library_LBB57_22:
        mov dword[rdi + 156], 21
        xor eax, eax
        ret
vorbis_library_LBB57_24:
        mov rax, qword[rbp - 80]
        mov dword[rax], ebx
        mov rax, qword[rbp - 88]
        mov dword[rax], r15d
        push 1
        pop rax
        jmp vorbis_library_LBB57_25
vorbis_library_LBB57_14:
        cmp byte[rdi + 1764], 0
        jne vorbis_library_LBB57_16
        xor eax, eax
        cmp dword[rdi + 1772], 0
        jne vorbis_library_LBB57_25
vorbis_library_LBB57_16:
        mov dword[rdi + 156], 21
        xor eax, eax
vorbis_library_LBB57_25:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
codebook_decode_start:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        cmp byte[rsi + 25], 0
        je vorbis_library_LBB58_1
        mov r14, rsi
        cmp dword[rbx + 1784], 9
        jg vorbis_library_LBB58_4
        mov rdi, rbx
        call prep_huffman
vorbis_library_LBB58_4:
        mov edx, dword[rbx + 1780]
        mov eax, edx
        and eax, 1023
        movsx eax, word[r14 + 2*rax + 48]
        test eax, eax
        js vorbis_library_LBB58_7
        mov rcx, qword[r14 + 8]
        movsxd rsi, eax
        movzx ecx, byte[rcx + rsi]
        shr edx, cl
        mov dword[rbx + 1780], edx
        mov edx, dword[rbx + 1784]
        sub edx, ecx
        xor ecx, ecx
        test edx, edx
        cmovg ecx, edx
        mov dword[rbx + 1784], ecx
        jns vorbis_library_LBB58_11
        push -1
        pop rax
        jmp vorbis_library_LBB58_8
vorbis_library_LBB58_1:
        push -1
        pop rax
        jmp vorbis_library_LBB58_10
vorbis_library_LBB58_7:
        mov rdi, rbx
        mov rsi, r14
        call codebook_decode_scalar_raw
        test eax, eax
        jns vorbis_library_LBB58_11
vorbis_library_LBB58_8:
        cmp byte[rbx + 1764], 0
        je vorbis_library_LBB58_9
vorbis_library_LBB58_10:
        mov dword[rbx + 156], 21
vorbis_library_LBB58_11:
        pop rbx
        pop r14
        pop rbp
        ret
vorbis_library_LBB58_9:
        cmp dword[rbx + 1772], 0
        je vorbis_library_LBB58_10
        jmp vorbis_library_LBB58_11
imdct_step3_iter0_loop:
        push rbp
        mov rbp, rsp
        movsxd rax, edx
        lea rax, [rsi + 4*rax]
        movsxd rcx, ecx
        sar edi, 2
vorbis_library_LBB59_1:
        test edi, edi
        jle vorbis_library_LBB59_3
        movss xmm0, dword[rax - 4]
        movss xmm1, dword[rax]
        movss xmm2, dword[rax + 4*rcx]
        movaps xmm3, xmm1
        movaps xmm4, xmm0
        subss xmm4, dword[rax + 4*rcx - 4]
        addss xmm1, xmm2
        movss dword[rax], xmm1
        addss xmm0, dword[rax + 4*rcx - 4]
        subss xmm3, xmm2
        movss dword[rax - 4], xmm0
        movss xmm0, dword[r8]
        mulss xmm0, xmm3
        movss xmm1, dword[r8 + 4]
        mulss xmm1, xmm4
        subss xmm0, xmm1
        movss dword[rax + 4*rcx], xmm0
        mulss xmm4, dword[r8]
        mulss xmm3, dword[r8 + 4]
        addss xmm3, xmm4
        movss dword[rax + 4*rcx - 4], xmm3
        movss xmm0, dword[rax - 12]
        movss xmm1, dword[rax - 8]
        movss xmm2, dword[rax + 4*rcx - 8]
        movaps xmm3, xmm1
        subss xmm3, xmm2
        movaps xmm4, xmm0
        subss xmm4, dword[rax + 4*rcx - 12]
        addss xmm1, xmm2
        movss dword[rax - 8], xmm1
        addss xmm0, dword[rax + 4*rcx - 12]
        movss dword[rax - 12], xmm0
        movss xmm0, dword[r8 + 32]
        mulss xmm0, xmm3
        movss xmm1, dword[r8 + 36]
        mulss xmm1, xmm4
        subss xmm0, xmm1
        movss dword[rax + 4*rcx - 8], xmm0
        mulss xmm4, dword[r8 + 32]
        mulss xmm3, dword[r8 + 36]
        addss xmm3, xmm4
        movss dword[rax + 4*rcx - 12], xmm3
        movss xmm0, dword[rax - 20]
        movss xmm1, dword[rax - 16]
        movss xmm2, dword[rax + 4*rcx - 16]
        movaps xmm3, xmm1
        movaps xmm4, xmm0
        subss xmm4, dword[rax + 4*rcx - 20]
        addss xmm1, xmm2
        movss dword[rax - 16], xmm1
        addss xmm0, dword[rax + 4*rcx - 20]
        subss xmm3, xmm2
        movss dword[rax - 20], xmm0
        movss xmm0, dword[r8 + 64]
        mulss xmm0, xmm3
        movss xmm1, dword[r8 + 68]
        mulss xmm1, xmm4
        subss xmm0, xmm1
        movss dword[rax + 4*rcx - 16], xmm0
        mulss xmm4, dword[r8 + 64]
        mulss xmm3, dword[r8 + 68]
        addss xmm3, xmm4
        movss dword[rax + 4*rcx - 20], xmm3
        movss xmm0, dword[rax - 28]
        movss xmm1, dword[rax - 24]
        movss xmm2, dword[rax + 4*rcx - 24]
        movaps xmm3, xmm1
        subss xmm3, xmm2
        movaps xmm4, xmm0
        subss xmm4, dword[rax + 4*rcx - 28]
        addss xmm1, xmm2
        movss dword[rax - 24], xmm1
        addss xmm0, dword[rax + 4*rcx - 28]
        movss dword[rax - 28], xmm0
        movss xmm0, dword[r8 + 96]
        mulss xmm0, xmm3
        movss xmm1, dword[r8 + 100]
        mulss xmm1, xmm4
        subss xmm0, xmm1
        movss dword[rax + 4*rcx - 24], xmm0
        mulss xmm4, dword[r8 + 96]
        mulss xmm3, dword[r8 + 100]
        addss xmm3, xmm4
        movss dword[rax + 4*rcx - 28], xmm3
        sub r8, -128
        add rax, -32
        dec edi
        jmp vorbis_library_LBB59_1
vorbis_library_LBB59_3:
        pop rbp
        ret
imdct_step3_inner_r_loop:
        push rbp
        mov rbp, rsp
        movsxd rax, edx
        lea rax, [rsi + 4*rax]
        movsxd rcx, ecx
        sar edi, 2
        movsxd rdx, r9d
        shl rdx, 2
        lea rsi, [rdx + rdx]
vorbis_library_LBB60_1:
        test edi, edi
        jle vorbis_library_LBB60_3
        movss xmm0, dword[rax - 4]
        movss xmm1, dword[rax]
        movss xmm2, dword[rax + 4*rcx]
        movaps xmm3, xmm1
        movaps xmm4, xmm0
        subss xmm4, dword[rax + 4*rcx - 4]
        addss xmm1, xmm2
        movss dword[rax], xmm1
        addss xmm0, dword[rax + 4*rcx - 4]
        subss xmm3, xmm2
        movss dword[rax - 4], xmm0
        movss xmm0, dword[r8]
        mulss xmm0, xmm3
        movss xmm1, dword[r8 + 4]
        mulss xmm1, xmm4
        subss xmm0, xmm1
        movss dword[rax + 4*rcx], xmm0
        mulss xmm4, dword[r8]
        mulss xmm3, dword[r8 + 4]
        addss xmm3, xmm4
        movss dword[rax + 4*rcx - 4], xmm3
        movss xmm0, dword[rax - 12]
        movss xmm1, dword[rax - 8]
        movss xmm2, dword[rax + 4*rcx - 8]
        movaps xmm3, xmm1
        subss xmm3, xmm2
        movaps xmm4, xmm0
        subss xmm4, dword[rax + 4*rcx - 12]
        addss xmm1, xmm2
        movss dword[rax - 8], xmm1
        addss xmm0, dword[rax + 4*rcx - 12]
        movss dword[rax - 12], xmm0
        movss xmm0, dword[r8 + rdx]
        mulss xmm0, xmm3
        movss xmm1, dword[r8 + rdx + 4]
        mulss xmm1, xmm4
        subss xmm0, xmm1
        movss dword[rax + 4*rcx - 8], xmm0
        mulss xmm4, dword[r8 + rdx]
        lea r9, [r8 + rdx]
        mulss xmm3, dword[r8 + rdx + 4]
        addss xmm3, xmm4
        movss dword[rax + 4*rcx - 12], xmm3
        movss xmm0, dword[rax - 20]
        movss xmm1, dword[rax - 16]
        movss xmm2, dword[rax + 4*rcx - 16]
        movaps xmm3, xmm1
        movaps xmm4, xmm0
        subss xmm4, dword[rax + 4*rcx - 20]
        addss xmm1, xmm2
        movss dword[rax - 16], xmm1
        addss xmm0, dword[rax + 4*rcx - 20]
        subss xmm3, xmm2
        movss dword[rax - 20], xmm0
        movss xmm0, dword[rdx + r9]
        mulss xmm0, xmm3
        movss xmm1, dword[rdx + r9 + 4]
        mulss xmm1, xmm4
        subss xmm0, xmm1
        movss dword[rax + 4*rcx - 16], xmm0
        mulss xmm4, dword[rdx + r9]
        mulss xmm3, dword[rdx + r9 + 4]
        lea r8, [r9 + rdx]
        addss xmm3, xmm4
        movss dword[rax + 4*rcx - 20], xmm3
        movss xmm0, dword[rax - 28]
        movss xmm1, dword[rax - 24]
        movss xmm2, dword[rax + 4*rcx - 24]
        movaps xmm3, xmm1
        subss xmm3, xmm2
        movaps xmm4, xmm0
        subss xmm4, dword[rax + 4*rcx - 28]
        addss xmm1, xmm2
        movss dword[rax - 24], xmm1
        addss xmm0, dword[rax + 4*rcx - 28]
        movss dword[rax - 28], xmm0
        movss xmm0, dword[rdx + r8]
        mulss xmm0, xmm3
        movss xmm1, dword[rdx + r8 + 4]
        mulss xmm1, xmm4
        subss xmm0, xmm1
        movss dword[rax + 4*rcx - 24], xmm0
        mulss xmm4, dword[rdx + r8]
        mulss xmm3, dword[rdx + r8 + 4]
        addss xmm3, xmm4
        movss dword[rax + 4*rcx - 28], xmm3
        add rax, -32
        dec edi
        add r8, rsi
        jmp vorbis_library_LBB60_1
vorbis_library_LBB60_3:
        pop rbp
        ret
iter_54:
        push rbp
        mov rbp, rsp
        movsd xmm0, qword[rdi - 28]
        movsd xmm1, qword[rdi - 20]
        movsd xmm2, qword[rdi - 12]
        movsd xmm3, qword[rdi - 4]
        movaps xmm4, xmm2
        subps xmm4, xmm0
        shufps xmm4, xmm4, 17
        movaps xmm5, xmm3
        subps xmm5, xmm1
        movlhps xmm5, xmm5
        addps xmm3, xmm1
        addps xmm2, xmm0
        movaps xmm0, xmm3
        subps xmm0, xmm2
        addps xmm2, xmm3
        movlhps xmm0, xmm2
        movups dqword[rdi - 12], xmm0
        movaps xmm0, xmm5
        addps xmm0, xmm4
        subps xmm5, xmm4
        shufps xmm0, xmm5, 156
        shufps xmm0, xmm0, 120
        movups dqword[rdi - 28], xmm0
        pop rbp
        ret
vorbis_validate:
        push rbp
        mov rbp, rsp
        lea rsi, [vorbis_validate.vorbis]
        push 6
        pop rdx
        call memcmp
        xor ecx, ecx
        test eax, eax
        sete cl
        mov eax, ecx
        pop rbp
        ret
start_packet:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
vorbis_library_LBB63_1:
        cmp dword[rbx + 1768], -1
        jne vorbis_library_LBB63_5
        mov rdi, rbx
        call start_page
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        je vorbis_library_LBB63_6
        test byte[rbx + 1763], 1
        je vorbis_library_LBB63_1
        mov dword[rbx + 156], 32
        jmp vorbis_library_LBB63_6
vorbis_library_LBB63_5:
        and dword[rbx + 1772], 0
        and qword[rbx + 1784], 0
        mov byte[rbx + 1764], 0
        push 1
        pop rax
vorbis_library_LBB63_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
get32_packet:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        call get8_packet
        mov r14d, eax
        mov rdi, rbx
        call get8_packet
        mov r15d, eax
        shl r15d, 8
        add r15d, r14d
        mov rdi, rbx
        call get8_packet
        mov r14d, eax
        shl r14d, 16
        mov rdi, rbx
        call get8_packet
        shl eax, 24
        add eax, r14d
        add eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
setup_malloc:
        push rbp
        mov rbp, rsp
        cmp esi, 2147483640
        ja vorbis_library_LBB65_1
        add esi, 7
        and esi, 2147483640
        add dword[rdi + 8], esi
        mov rax, qword[rdi + 128]
        test rax, rax
        je vorbis_library_LBB65_1
        movsxd rcx, dword[rdi + 144]
        mov edx, dword[rdi + 148]
        sub edx, ecx
        cmp esi, edx
        jle vorbis_library_LBB65_4
vorbis_library_LBB65_1:
        xor eax, eax
vorbis_library_LBB65_5:
        pop rbp
        ret
vorbis_library_LBB65_4:
        add rax, rcx
        add esi, ecx
        mov dword[rdi + 144], esi
        jmp vorbis_library_LBB65_5
skip:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 64]
        test rax, rax
        je vorbis_library_LBB66_4
        movsxd rcx, esi
        add rax, rcx
        mov qword[rdi + 64], rax
        cmp rax, qword[rdi + 80]
        jb vorbis_library_LBB66_3
        mov dword[rdi + 152], 1
vorbis_library_LBB66_3:
        pop rbp
        ret
vorbis_library_LBB66_4:
        mov rdi, qword[rdi + 48]
        movsxd rsi, esi
        add rsi, qword[rdi + 48]
        xor edx, edx
        pop rbp
        jmp fseek
        align 16
vorbis_library_LCPI67_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
float32_unpack:
        mov eax, edi
        and eax, 2097151
        cvtsi2sd xmm0, eax
        test edi, edi
        jns vorbis_library_LBB67_2
        orpd xmm0, dqword[vorbis_library_LCPI67_0]
vorbis_library_LBB67_2:
        push rbp
        mov rbp, rsp
        shr edi, 21
        cvtsd2ss xmm0, xmm0
        and edi, 1023
        cvtss2sd xmm0, xmm0
        add edi, -788
        call ldexp
        cvtsd2ss xmm0, xmm0
        pop rbp
        ret
point_compare:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi]
        cmp ax, word[rsi]
        seta al
        sbb al, 0
        movsx eax, al
        pop rbp
        ret
        align 4
vorbis_library_LCPI69_0:
        dd 0x40490fdb
vorbis_library_LCPI69_2:
        dd 0x3f000000
        align 16
vorbis_library_LCPI69_1:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 8
vorbis_library_LCPI69_3:
        dq 0x3fe0000000000000
vorbis_library_LCPI69_4:
        dq 0x400921fb60000000
vorbis_library_LCPI69_5:
        dq 0x3ff921fb60000000
init_blocksize:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14d, edx
        mov ebx, esi
        mov r12, rdi
        mov r13d, edx
        and r13d, -4
        lea r15d, [r14 + r14]
        and r15d, -4
        mov esi, r15d
        call setup_malloc
        mov ebx, ebx
        mov qword[r12 + 8*rbx + 1416], rax
        mov rdi, r12
        mov dword[rbp - 80], r15d
        mov esi, r15d
        call setup_malloc
        mov qword[r12 + 8*rbx + 1432], rax
        mov rdi, r12
        mov esi, r13d
        call setup_malloc
        mov qword[r12 + 8*rbx + 1448], rax
        mov r15, qword[r12 + 8*rbx + 1416]
        test r15, r15
        je vorbis_library_LBB69_15
        mov rdx, rbx
        mov r13, rax
        mov rbx, qword[r12 + 8*rbx + 1432]
        test rbx, rbx
        sete al
        test r13, r13
        sete cl
        or cl, al
        jne vorbis_library_LBB69_15
        mov qword[rbp - 88], rdx
        mov qword[rbp - 96], r12
        cvtsi2ss xmm0, r14d
        movss dword[rbp - 56], xmm0
        mov qword[rbp - 64], r14
        mov eax, r14d
        sar eax, 2
        xor r12d, r12d
        test eax, eax
        mov ecx, 0
        mov dword[rbp - 76], eax
        cmovg ecx, eax
        shl ecx, 2
        mov dword[rbp - 72], ecx
        push 1
        pop r14
vorbis_library_LBB69_3:
        cmp dword[rbp - 72], r12d
        je vorbis_library_LBB69_4
        cvtsi2ss xmm0, r12d
        movss xmm1, dword[vorbis_library_LCPI69_0]
        mulss xmm0, xmm1
        divss xmm0, dword[rbp - 56]
        cvtss2sd xmm0, xmm0
        movsd qword[rbp - 48], xmm0
        call cos
        cvtsd2ss xmm0, xmm0
        movss dword[r15 + 4*r14 - 4], xmm0
        movsd xmm0, qword[rbp - 48]
        call sin
        cvtsd2ss xmm0, xmm0
        xorps xmm0, dqword[vorbis_library_LCPI69_1]
        movss dword[r15 + 4*r14], xmm0
        cvtsi2ss xmm0, r14d
        mulss xmm0, dword[vorbis_library_LCPI69_0]
        divss xmm0, dword[rbp - 56]
        movss xmm1, dword[vorbis_library_LCPI69_2]
        mulss xmm0, xmm1
        cvtss2sd xmm0, xmm0
        movsd qword[rbp - 48], xmm0
        call cos
        cvtsd2ss xmm0, xmm0
        mulss xmm0, dword[vorbis_library_LCPI69_2]
        movss dword[rbx + 4*r14 - 4], xmm0
        movsd xmm0, qword[rbp - 48]
        call sin
        cvtsd2ss xmm0, xmm0
        mulss xmm0, dword[vorbis_library_LCPI69_2]
        movss dword[rbx + 4*r14], xmm0
        add r14, 2
        add r12d, 4
        jmp vorbis_library_LBB69_3
vorbis_library_LBB69_4:
        mov rax, qword[rbp - 64]
        sar eax, 3
        xor ebx, ebx
        test eax, eax
        cmovle eax, ebx
        mov qword[rbp - 72], rax
        lea r14, [4*rax]
vorbis_library_LBB69_5:
        cmp r14d, ebx
        je vorbis_library_LBB69_7
        lea eax, [rbx + 2]
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[vorbis_library_LCPI69_0]
        divss xmm0, dword[rbp - 56]
        cvtss2sd xmm0, xmm0
        movsd qword[rbp - 48], xmm0
        call cos
        cvtsd2ss xmm0, xmm0
        movss dword[r13 + 2*rbx], xmm0
        movsd xmm0, qword[rbp - 48]
        call sin
        cvtsd2ss xmm0, xmm0
        xorps xmm0, dqword[vorbis_library_LCPI69_1]
        movss dword[r13 + 2*rbx + 4], xmm0
        add rbx, 4
        jmp vorbis_library_LBB69_5
vorbis_library_LBB69_7:
        mov r12, qword[rbp - 96]
        mov rdi, r12
        mov esi, dword[rbp - 80]
        call setup_malloc
        mov r15, rax
        mov rax, qword[rbp - 88]
        mov qword[r12 + 8*rax + 1464], r15
        test r15, r15
        mov rbx, qword[rbp - 64]
        je vorbis_library_LBB69_15
        sar ebx, 1
        cvtsi2sd xmm0, ebx
        movsd qword[rbp - 56], xmm0
        xor r14d, r14d
        test ebx, ebx
        cmovle ebx, r14d
vorbis_library_LBB69_9:
        cmp rbx, r14
        je vorbis_library_LBB69_11
        cvtsi2sd xmm0, r14d
        movsd xmm1, qword[vorbis_library_LCPI69_3]
        addsd xmm0, xmm1
        divsd xmm0, qword[rbp - 56]
        mulsd xmm0, xmm1
        mulsd xmm0, qword[vorbis_library_LCPI69_4]
        call sin
        cvtsd2ss xmm0, xmm0
        mulss xmm0, xmm0
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[vorbis_library_LCPI69_5]
        call sin
        cvtsd2ss xmm0, xmm0
        movss dword[r15 + 4*r14], xmm0
        inc r14
        jmp vorbis_library_LBB69_9
vorbis_library_LBB69_11:
        mov esi, dword[rbp - 76]
        and esi, -2
        mov rdi, r12
        call setup_malloc
        mov r15, rax
        mov rax, qword[rbp - 88]
        mov qword[r12 + 8*rax + 1480], r15
        test r15, r15
        mov rdi, qword[rbp - 64]
        je vorbis_library_LBB69_15
        call ilog
        push 36
        pop rcx
        sub ecx, eax
        mov edx, dword[rbp - 72]
        xor esi, esi
        push 1
        pop rax
        mov edi, 252645135
        mov r8d, 858993459
        mov r9d, 1431655765
vorbis_library_LBB69_13:
        cmp rdx, rsi
        je vorbis_library_LBB69_16
        mov r10d, esi
        bswap r10d
        mov r11d, r10d
        shr r11d, 4
        and r11d, edi
        and r10d, edi
        shl r10d, 4
        or r10d, r11d
        mov r11d, r10d
        and r11d, r8d
        shr r10d, 2
        and r10d, r8d
        lea r10d, [r10 + 4*r11]
        mov r11d, r10d
        and r11d, r9d
        shr r10d, 1
        and r10d, r9d
        lea r10d, [r10 + 2*r11]
        shr r10d, cl
        shl r10d, 2
        mov word[r15 + 2*rsi], r10w
        inc rsi
        jmp vorbis_library_LBB69_13
vorbis_library_LBB69_15:
        mov dword[r12 + 156], 3
        xor eax, eax
vorbis_library_LBB69_16:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
uint32_compare:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        cmp eax, dword[rsi]
        seta al
        sbb al, 0
        movsx eax, al
        pop rbp
        ret
get_seek_page_info:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 296
        mov r14, rsi
        mov rbx, rdi
        call stb_vorbis_get_file_offset
        mov dword[r14], eax
        lea r15, [rbp - 64]
        push 27
        pop rdx
        mov rdi, rbx
        mov rsi, r15
        call getn
        movdqa xmm0, dqword[r15]
        movd ecx, xmm0
        xor eax, eax
        cmp ecx, 1399285583
        jne vorbis_library_LBB71_5
        movzx edx, byte[rbp - 38]
        lea rsi, [rbp - 320]
        mov rdi, rbx
        call getn
        movzx eax, byte[rbp - 38]
        xor edx, edx
        xor ecx, ecx
vorbis_library_LBB71_2:
        cmp rax, rdx
        je vorbis_library_LBB71_4
        movzx esi, byte[rbp + rdx - 320]
        add ecx, esi
        inc rdx
        jmp vorbis_library_LBB71_2
vorbis_library_LBB71_4:
        mov esi, dword[r14]
        add ecx, eax
        lea eax, [rsi + rcx]
        add eax, 27
        mov dword[r14 + 4], eax
        mov eax, dword[rbp - 58]
        mov dword[r14 + 8], eax
        mov rdi, rbx
        call set_file_offset
        push 1
        pop rax
vorbis_library_LBB71_5:
        add rsp, 296
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ogg_page_header:
        db 79,103,103,83
        align 16
ilog.log2_4:
        db 0,1,2,2,3,3,3,3,4,4,4,4,4,4,4,4
        align 16
vorbis_decode_packet_rest.range_list:
        dd 256
        dd 128
        dd 86
        dd 64
        align 16
inverse_db_table:
        dd 0x33e4b43e
        dd 0x33f39109
        dd 0x3401b28b
        dd 0x340a203c
        dd 0x34131a23
        dd 0x341ca960
        dd 0x3426d7a7
        dd 0x3431af4b
        dd 0x343d3b50
        dd 0x34498770
        dd 0x3456a023
        dd 0x346492b8
        dd 0x34736d55
        dd 0x34819f88
        dd 0x348a0bfc
        dd 0x34930493
        dd 0x349c9269
        dd 0x34a6bf32
        dd 0x34b1953f
        dd 0x34bd1f93
        dd 0x34c969e4
        dd 0x34d680ad
        dd 0x34e47136
        dd 0x34f349a6
        dd 0x35018c88
        dd 0x3509f7c0
        dd 0x3512ef06
        dd 0x351c7b76
        dd 0x3526a6c0
        dd 0x35317b37
        dd 0x353d03da
        dd 0x35494c5e
        dd 0x3556613b
        dd 0x35644fb9
        dd 0x357325fc
        dd 0x3581798a
        dd 0x3589e386
        dd 0x3592d97c
        dd 0x359c6485
        dd 0x35a68e52
        dd 0x35b16133
        dd 0x35bce825
        dd 0x35c92edc
        dd 0x35d641ce
        dd 0x35e42e41
        dd 0x35f30257
        dd 0x3601668f
        dd 0x3609cf4f
        dd 0x3612c3f5
        dd 0x361c4d98
        dd 0x362675e8
        dd 0x36314732
        dd 0x363ccc74
        dd 0x3649115e
        dd 0x36562265
        dd 0x36640cce
        dd 0x3672deb8
        dd 0x36815397
        dd 0x3689bb1c
        dd 0x3692ae72
        dd 0x369c36af
        dd 0x36a65d81
        dd 0x36b12d35
        dd 0x36bcb0c7
        dd 0x36c8f3e4
        dd 0x36d60301
        dd 0x36e3eb60
        dd 0x36f2bb1e
        dd 0x370140a2
        dd 0x3709a6eb
        dd 0x371298f1
        dd 0x371c1fc9
        dd 0x3726451e
        dd 0x3731133d
        dd 0x373c951e
        dd 0x3748d66f
        dd 0x3755e3a2
        dd 0x3763c9f7
        dd 0x37729789
        dd 0x37812daf
        dd 0x378992be
        dd 0x37928374
        dd 0x379c08e6
        dd 0x37a62cbe
        dd 0x37b0f947
        dd 0x37bc7979
        dd 0x37c8b8fe
        dd 0x37d5c447
        dd 0x37e3a892
        dd 0x37f273f8
        dd 0x38011ac0
        dd 0x38097e93
        dd 0x38126df9
        dd 0x381bf206
        dd 0x38261462
        dd 0x3830df56
        dd 0x383c5dd8
        dd 0x38489b92
        dd 0x3855a4f2
        dd 0x38638733
        dd 0x3872506e
        dd 0x388107d3
        dd 0x38896a6b
        dd 0x38925882
        dd 0x389bdb2a
        dd 0x38a5fc09
        dd 0x38b0c568
        dd 0x38bc423b
        dd 0x38c87e29
        dd 0x38d585a0
        dd 0x38e365d9
        dd 0x38f22ce8
        dd 0x3900f4e9
        dd 0x39095646
        dd 0x3912430e
        dd 0x391bc451
        dd 0x3925e3b5
        dd 0x3930ab7f
        dd 0x393c26a2
        dd 0x394860c5
        dd 0x39556653
        dd 0x39634483
        dd 0x39720968
        dd 0x3980e201
        dd 0x39894224
        dd 0x39922d9d
        dd 0x399bad7b
        dd 0x39a5cb63
        dd 0x39b09199
        dd 0x39bc0b0d
        dd 0x39c84366
        dd 0x39d5470b
        dd 0x39e32332
        dd 0x39f1e5ed
        dd 0x3a00cf1d
        dd 0x3a092e05
        dd 0x3a121830
        dd 0x3a1b96a9
        dd 0x3a25b315
        dd 0x3a3077b7
        dd 0x3a3bef7c
        dd 0x3a48260a
        dd 0x3a5527c7
        dd 0x3a6301e6
        dd 0x3a71c278
        dd 0x3a80bc3b
        dd 0x3a8919e9
        dd 0x3a9202c6
        dd 0x3a9b7fdb
        dd 0x3aa59acb
        dd 0x3ab05dd8
        dd 0x3abbd3ef
        dd 0x3ac808b3
        dd 0x3ad50888
        dd 0x3ae2e09f
        dd 0x3af19f07
        dd 0x3b00a95c
        dd 0x3b0905d0
        dd 0x3b11ed5e
        dd 0x3b1b690f
        dd 0x3b258284
        dd 0x3b3043fd
        dd 0x3b3bb867
        dd 0x3b47eb61
        dd 0x3b54e94d
        dd 0x3b62bf5d
        dd 0x3b717b9c
        dd 0x3b80967f
        dd 0x3b88f1ba
        dd 0x3b91d7f9
        dd 0x3b9b5247
        dd 0x3ba56a41
        dd 0x3bb02a27
        dd 0x3bbb9ce2
        dd 0x3bc7ce12
        dd 0x3bd4ca17
        dd 0x3be29e20
        dd 0x3bf15835
        dd 0x3c0083a6
        dd 0x3c08dda7
        dd 0x3c11c298
        dd 0x3c1b3b82
        dd 0x3c255201
        dd 0x3c301054
        dd 0x3c3b8161
        dd 0x3c47b0c8
        dd 0x3c54aae5
        dd 0x3c627ce8
        dd 0x3c7134d4
        dd 0x3c8070cf
        dd 0x3c88c996
        dd 0x3c91ad3a
        dd 0x3c9b24c0
        dd 0x3ca539c5
        dd 0x3caff685
        dd 0x3cbb65e5
        dd 0x3cc79382
        dd 0x3cd48bb9
        dd 0x3ce25bb4
        dd 0x3cf11179
        dd 0x3d005dfb
        dd 0x3d08b589
        dd 0x3d1197df
        dd 0x3d1b0e02
        dd 0x3d25218d
        dd 0x3d2fdcb9
        dd 0x3d3b4a6d
        dd 0x3d477640
        dd 0x3d546c91
        dd 0x3d623a85
        dd 0x3d70ee22
        dd 0x3d804b2a
        dd 0x3d88a17f
        dd 0x3d918288
        dd 0x3d9af748
        dd 0x3da50958
        dd 0x3dafc2f2
        dd 0x3dbb2ef8
        dd 0x3dc75903
        dd 0x3dd44d6d
        dd 0x3de2195c
        dd 0x3df0cad1
        dd 0x3e00385b
        dd 0x3e088d77
        dd 0x3e116d33
        dd 0x3e1ae090
        dd 0x3e24f127
        dd 0x3e2fa92e
        dd 0x3e3b1387
        dd 0x3e473bca
        dd 0x3e542e4d
        dd 0x3e61f837
        dd 0x3e70a784
        dd 0x3e80258f
        dd 0x3e887973
        dd 0x3e9157e2
        dd 0x3e9ac9dc
        dd 0x3ea4d8f9
        dd 0x3eaf8f6d
        dd 0x3ebaf81b
        dd 0x3ec71e95
        dd 0x3ed40f33
        dd 0x3ee1d717
        dd 0x3ef0843d
        dd 0x3f0012c6
        dd 0x3f086572
        dd 0x3f114293
        dd 0x3f1ab32b
        dd 0x3f24c0ce
        dd 0x3f2f75b1
        dd 0x3f3adcb2
        dd 0x3f470165
        dd 0x3f53f01d
        dd 0x3f61b5fb
        dd 0x3f7060fb
        dd 0x3f800000
vorbis_validate.vorbis:
        db 118,111,114,98,105,115
        align 16
convert_samples_short.channel_selector:
        db 8 dup 0
        dd 1
        dd 0
        dd 2
        dd 4
        align 16
channel_position:
        db 6 dup 0
        db 7,0,0,0,0,0
        db 3,5,0,0,0,0
        db 3,7,5,0,0,0
        db 3,5,3,5,0,0
        db 3,7,5,3,5,0
        db 3,7,5,3,5,7
virtual at image_end
        align 16
crc_table:
        rb 1024
assert $ - image_end <= 4096
end virtual
