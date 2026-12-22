; Generated native x86-64 assembly.
_Z17evalBrainFuckCodePKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        mov r14, rdi
        call _ZL10cmm_lengthPKc
        test eax, eax
        je cmm_LBB0_56
        mov r12d, eax
        mov r15d, eax
        lea rdi, [4*r15]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB0_2
        mov rbx, rax
        xor eax, eax
        lea rdi, [cmm_L_str_7]
        mov ecx, r12d
cmm_LBB0_4:
        cmp r15, rax
        je cmm_LBB0_11
        movzx edx, byte[r14 + rax]
        cmp edx, 93
        je cmm_LBB0_8
        cmp edx, 91
        jne cmm_LBB0_10
        mov dword[rbx + 4*rax], ecx
        mov ecx, eax
        jmp cmm_LBB0_10
cmm_LBB0_8:
        cmp ecx, r12d
        je cmm_LBB0_13
        mov edx, ecx
        mov esi, dword[rbx + 4*rdx]
        mov dword[rbx + 4*rdx], eax
        mov dword[rbx + 4*rax], ecx
        mov ecx, esi
cmm_LBB0_10:
        inc rax
        jmp cmm_LBB0_4
cmm_LBB0_11:
        cmp ecx, r12d
        jne cmm_LBB0_12
        xor eax, eax
        lea rdx, [memory]
cmm_LBB0_16:
        cmp rax, 30000
        je cmm_LBB0_17
        mov byte[rax + rdx], 0
        inc rax
        jmp cmm_LBB0_16
cmm_LBB0_2:
        lea rdi, [cmm_L_str]
        jmp cmm_LBB0_14
cmm_LBB0_12:
        lea rdi, [cmm_L_str_8]
        jmp cmm_LBB0_13
cmm_LBB0_17:
        mov esi, 15000
        push 1
        pop rdi
        xor r8d, r8d
        mov qword[rbp - 56], 0
        xor r12d, r12d
cmm_LBB0_18:
        cmp r12d, r15d
        jae cmm_LBB0_19
        test di, 4095
        jne cmm_LBB0_29
        mov r13, r8
        mov dword[rbp - 44], edi
        mov dword[rbp - 48], esi
        xor edi, edi
        call _ZL8con_readb
        test eax, eax
        js cmm_LBB0_22
        call _ZL10con_getch2v
        cmp al, 27
        je cmm_LBB0_24
        mov rdx, qword[rbp - 56]
        mov ecx, edx
        mov r8, r13
        sub ecx, r8d
        cmp ecx, 255
        ja cmm_LBB0_27
        movzx ecx, dl
        inc edx
        mov byte[rbp + rcx - 320], al
        mov eax, edx
        mov qword[rbp - 56], rax
cmm_LBB0_27:
        lea rdx, [memory]
        mov esi, dword[rbp - 48]
        mov edi, dword[rbp - 44]
        jmp cmm_LBB0_28
cmm_LBB0_22:
        lea rdx, [memory]
        mov esi, dword[rbp - 48]
        mov edi, dword[rbp - 44]
        mov r8, r13
cmm_LBB0_28:
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB0_19
cmm_LBB0_29:
        mov eax, r12d
        movzx ecx, byte[r14 + rax]
        mov r13d, esi
        cmp ecx, 93
        je cmm_LBB0_41
        cmp ecx, 44
        je cmm_LBB0_42
        cmp ecx, 45
        je cmm_LBB0_38
        cmp ecx, 46
        je cmm_LBB0_48
        cmp ecx, 60
        je cmm_LBB0_52
        cmp ecx, 62
        je cmm_LBB0_49
        cmp ecx, 91
        je cmm_LBB0_39
        cmp ecx, 43
        jne cmm_LBB0_55
        inc byte[r13 + rdx]
        jmp cmm_LBB0_55
cmm_LBB0_52:
        test esi, esi
        je cmm_LBB0_53
        dec esi
        jmp cmm_LBB0_55
cmm_LBB0_39:
        cmp byte[r13 + rdx], 0
        je cmm_LBB0_40
        jmp cmm_LBB0_55
cmm_LBB0_49:
        cmp esi, 29999
        je cmm_LBB0_50
        inc esi
        jmp cmm_LBB0_55
cmm_LBB0_42:
        cmp r8d, dword[rbp - 56]
        jne cmm_LBB0_46
        mov qword[rbp - 64], r8
        mov dword[rbp - 44], edi
        mov dword[rbp - 48], esi
        call _ZL10con_getch2v
        test eax, eax
        sete cl
        test al, al
        setne dl
        or dl, cl
        jne cmm_LBB0_45
        mov ecx, eax
        shr ecx, 8
        mov dword[_ZL9con_state+52], ecx
cmm_LBB0_45:
        lea rdx, [memory]
        mov esi, dword[rbp - 48]
        mov edi, dword[rbp - 44]
        mov r8, qword[rbp - 64]
        jmp cmm_LBB0_47
cmm_LBB0_48:
        add r13, rdx
        mov dword[rbp - 44], edi
        mov rdi, r13
        mov dword[rbp - 48], esi
        push 1
        pop rsi
        mov r13, r8
        call _ZL16con_write_stringPKcj
        mov r8, r13
        mov edi, dword[rbp - 44]
        mov esi, dword[rbp - 48]
        lea rdx, [memory]
        jmp cmm_LBB0_55
cmm_LBB0_38:
        dec byte[r13 + rdx]
        jmp cmm_LBB0_55
cmm_LBB0_41:
        cmp byte[r13 + rdx], 0
        je cmm_LBB0_55
cmm_LBB0_40:
        mov r12d, dword[rbx + 4*rax]
        jmp cmm_LBB0_55
cmm_LBB0_46:
        movzx eax, r8b
        lea ecx, [r8 + 1]
        mov al, byte[rbp + rax - 320]
        mov r8d, ecx
cmm_LBB0_47:
        mov byte[r13 + rdx], al
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB0_19
cmm_LBB0_55:
        inc r12d
        inc edi
        jmp cmm_LBB0_18
cmm_LBB0_19:
        xor edi, edi
cmm_LBB0_13:
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
        test rdi, rdi
        je cmm_LBB0_56
cmm_LBB0_14:
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL16con_write_asciizPKc
cmm_LBB0_56:
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_24:
        lea rdi, [cmm_L_str_9]
        jmp cmm_LBB0_13
cmm_LBB0_50:
        lea rdi, [cmm_L_str_10]
        jmp cmm_LBB0_13
cmm_LBB0_53:
        lea rdi, [cmm_L_str_11]
        jmp cmm_LBB0_13
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB1_1
        push -1
        pop rax
cmm_LBB1_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB1_3
        jmp cmm_LBB1_4
cmm_LBB1_1:
        xor eax, eax
cmm_LBB1_4:
        pop rbp
        ret
_ZL16cmm_try_allocatem:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        push 16
        pop rcx
        lea rdx, [_ZL8cmm_bins]
        xor ebx, ebx
cmm_LBB2_1:
        cmp rcx, rdi
        jae cmm_LBB2_4
        cmp ebx, 22
        je cmm_LBB2_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB2_1
cmm_LBB2_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB2_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB2_11
cmm_LBB2_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB2_7
        lea rdx, [r14 + 65535]
        and rdx, -65536
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rdx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB2_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB2_10
cmm_LBB2_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB2_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB2_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB2_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB2_11
_ZL16con_write_asciizPKc:
        test rdi, rdi
        je cmm_LBB3_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL10cmm_lengthPKc
        mov rdi, rbx
        mov esi, eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL16con_write_stringPKcj
cmm_LBB3_1:
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rax, qword[_ZL9con_state]
        test rax, rax
        je cmm_LBB4_2
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB4_2:
        lea rdi, [_ZL9con_state]
        push 80
        pop rcx
        xor eax, eax
        rep stosb
        mov dword[_ZL9con_state+56], 7
        mov rax, -4294967294
        mov qword[_ZL9con_state+48], rax
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp rax, 1
        sete byte[_ZL9con_state+72]
        je cmm_LBB4_26
        mov rax, 107374182480
        mov qword[_ZL9con_state+16], rax
        mov rax, 1288490188880
        mov qword[_ZL9con_state+8], rax
        mov edi, 48000
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB4_57
        mov qword[_ZL9con_state], rax
        mov r14d, dword[_ZL9con_state+16]
        shl r14d, 3
        mov eax, -65536
        lea ecx, [r14 + rax]
        cmp ecx, -65535
        jb cmm_LBB4_57
        mov r15d, dword[_ZL9con_state+20]
        shl r15d, 4
        add eax, r15d
        cmp eax, -65535
        jb cmm_LBB4_57
        mov eax, r14d
        mov edx, r15d
        mov rcx, rdx
        imul rcx, rax
        cmp rcx, 480000
        ja cmm_LBB4_57
        mov esi, dword[cmm_frame_pixels]
        cmp rcx, rsi
        ja cmm_LBB4_57
        cmp dword[frame_w], r14d
        jne cmm_LBB4_12
        cmp dword[frame_h], r15d
        jne cmm_LBB4_12
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB4_12
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB4_14
cmm_LBB4_12:
        shl rdx, 16
        or rdx, rax
        push 13
        pop rdi
        push 31
        pop rsi
        mov ecx, 3277000
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB4_57
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], r14d
        mov dword[frame_h], r15d
cmm_LBB4_14:
        lea rdx, [cmm_L_str_1]
        xor r12d, r12d
        push 13
        pop rdi
        push 35
        pop rsi
        push 21
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov eax, dword[frame_h]
        cmp r15d, eax
        cmovl eax, r15d
        mov ecx, dword[frame_w]
        cmp r14d, ecx
        cmovge r14d, ecx
        test r14d, r14d
        cmovle r14d, r12d
        test eax, eax
        cmovle eax, r12d
        lea rdx, [frame]
        xor esi, esi
cmm_LBB4_15:
        cmp esi, eax
        je cmm_LBB4_20
        mov rdi, r14
        mov r8d, r12d
cmm_LBB4_17:
        sub rdi, 1
        jb cmm_LBB4_18
        mov r9d, r8d
        and dword[rdx + 4*r9], 0
        inc r8d
        jmp cmm_LBB4_17
cmm_LBB4_18:
        inc esi
        add r12d, ecx
        jmp cmm_LBB4_15
cmm_LBB4_20:
        and qword[_ZL9con_state+32], 0
        and qword[_ZL9con_state+40], 0
        and qword[_ZL9con_state+24], 0
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB4_22
        lea rdi, [cmm_L_str_13]
        push 1
        pop rsi
        call _ZL8con_sendPKhj
        jmp cmm_LBB4_26
cmm_LBB4_22:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB4_26
        mov r15d, dword[_ZL9con_state+12]
        xor r14d, r14d
        test r15d, r15d
        cmovle r15d, r14d
cmm_LBB4_24:
        cmp r15d, r14d
        je cmm_LBB4_25
        mov edi, r14d
        call _ZL13con_clear_rowi
        inc r14d
        jmp cmm_LBB4_24
cmm_LBB4_25:
        mov byte[_ZL9con_state+73], 1
cmm_LBB4_26:
        cmp byte[rbx], 0
        je cmm_LBB4_38
        push 34
        pop rdi
        lea rdx, [rbp - 80]
        push 40
        pop rcx
        mov rsi, rbx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB4_37
        test byte[rbp - 80], 24
        setne al
        mov rdi, qword[rbp - 48]
        mov ecx, 4294967294
        cmp rdi, rcx
        seta cl
        or cl, al
        jne cmm_LBB4_37
        inc rdi
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB4_37
        mov r15, rax
        mov rcx, qword[rbp - 48]
        xor r14d, r14d
        test rcx, rcx
        je cmm_LBB4_31
        push 31
        pop rdi
        mov rsi, rbx
        mov rdx, r15
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB4_33
        mov eax, dword[r15 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r15], rdx
        mov qword[rcx + 8*rax], r15
cmm_LBB4_37:
        lea rdi, [cmm_L_str_2]
        call _ZL16con_write_asciizPKc
        xor r14d, r14d
        jmp cmm_LBB4_35
cmm_LBB4_38:
        lea rdi, [cmm_L_str_3]
        call _ZL16con_write_asciizPKc
        lea rdi, [cmm_L_str_4]
        lea r15, [buffer]
        lea r12, [cmm_L_str_16]
cmm_LBB4_39:
        call _ZL16con_write_asciizPKc
        mov byte[buffer], 0
cmm_LBB4_40:
        xor r13d, r13d
cmm_LBB4_41:
        call _ZL10con_getch2v
        test eax, eax
        je cmm_LBB4_49
        mov ebx, eax
        mov byte[rbp - 80], bl
        shl eax, 24
        mov r14d, r13d
        cmp eax, 134217728
        je cmm_LBB4_50
        cmp eax, 452984832
        je cmm_LBB4_50
        cmp eax, 218103808
        je cmm_LBB4_45
        test bl, -32
        sete cl
        cmp eax, 150994944
        setne al
        test cl, al
        jne cmm_LBB4_41
        lea eax, [r13 + 1]
        cmp eax, 9999
        ja cmm_LBB4_41
        mov byte[r14 + r15], bl
        mov ebx, eax
        mov eax, eax
        mov byte[rax + r15], 0
        lea rdi, [rbp - 80]
        push 1
        pop rsi
        call _ZL16con_write_stringPKcj
        mov r13d, ebx
        jmp cmm_LBB4_41
cmm_LBB4_50:
        test r13d, r13d
        je cmm_LBB4_40
        dec r14
cmm_LBB4_52:
        mov byte[r14 + r15], 0
        mov rdi, r12
        call _ZL16con_write_asciizPKc
        add r14, -1
        setb al
        dec r13d
        cmp bl, 8
        je cmm_LBB4_41
        test al, al
        je cmm_LBB4_41
        jmp cmm_LBB4_52
cmm_LBB4_45:
        lea eax, [r13 + 1]
        cmp eax, 9999
        ja cmm_LBB4_47
        mov byte[r14 + r15], 10
        mov r13d, eax
cmm_LBB4_47:
        mov eax, r13d
        mov byte[rax + r15], 0
        lea rdi, [cmm_L_str_15]
        call _ZL16con_write_asciizPKc
        cmp byte[buffer], 10
        je cmm_LBB4_49
        lea rdi, [cmm_L_str_5]
        call _ZL16con_write_asciizPKc
        mov rdi, r15
        call _Z17evalBrainFuckCodePKc
        test byte[_ZL9con_state+57], 2
        lea rdi, [cmm_L_str_4]
        je cmm_LBB4_39
cmm_LBB4_49:
        push 1
        pop r14
cmm_LBB4_35:
        mov edi, r14d
        call _ZL8con_exiti
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB4_31:
        xor eax, eax
        jmp cmm_LBB4_34
cmm_LBB4_33:
        mov rax, qword[rbp - 48]
cmm_LBB4_34:
        mov byte[r15 + rax], 0
        mov rdi, r15
        call _Z17evalBrainFuckCodePKc
        mov eax, dword[r15 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r15], rdx
        mov qword[rcx + 8*rax], r15
        jmp cmm_LBB4_35
cmm_LBB4_57:
        call _ZL11ExitProcessv
_ZL8con_exiti:
        push rbp
        mov rbp, rsp
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB5_1
        lea rdi, [cmm_L_str_14]
        push 4
        pop rsi
        pop rbp
        jmp _ZL8con_sendPKhj
cmm_LBB5_1:
        test edi, edi
        sete cl
        mov rax, qword[_ZL9con_state]
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB5_7
        and dword[_ZL9con_state+48], 0
        mov byte[_ZL9con_state+73], 1
cmm_LBB5_3:
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB5_6
        call _ZL10con_getch2v
        cmp al, 27
        je cmm_LBB5_6
        movzx eax, al
        cmp eax, 13
        jne cmm_LBB5_3
cmm_LBB5_6:
        mov rax, qword[_ZL9con_state]
cmm_LBB5_7:
        test rax, rax
        je cmm_LBB5_9
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB5_9:
        and qword[_ZL9con_state], 0
        pop rbp
        ret
_ZL16con_write_stringPKcj:
        test rdi, rdi
        je cmm_LBB6_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov rbx, rdi
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB6_15
        mov r15d, esi
        xor r12d, r12d
        lea r14, [rbp - 304]
        lea r13, [_ZL11con_unicode]
        xor esi, esi
cmm_LBB6_3:
        cmp r15, r12
        je cmm_LBB6_4
        mov cl, byte[rbx + r12]
        test cl, cl
        js cmm_LBB6_9
        lea eax, [rsi + 1]
        jmp cmm_LBB6_12
cmm_LBB6_9:
        movzx eax, cl
        and eax, 127
        movzx ecx, word[r13 + 2*rax]
        mov ax, 192
        cmp cx, 2048
        jb cmm_LBB6_11
        movzx eax, cx
        shr eax, 12
        or al, -32
        mov edx, esi
        inc esi
        mov byte[rbp + rdx - 304], al
        mov ax, 128
cmm_LBB6_11:
        mov edx, ecx
        shr edx, 6
        and edx, 63
        movzx edi, ax
        or edi, edx
        mov edx, esi
        mov eax, esi
        inc esi
        mov byte[rbp + rdx - 304], dil
        and cl, 63
        or cl, -128
        add eax, 2
cmm_LBB6_12:
        mov edx, esi
        mov byte[rbp + rdx - 304], cl
        cmp eax, 254
        jb cmm_LBB6_14
        mov rdi, r14
        mov esi, eax
        call _ZL8con_sendPKhj
        xor eax, eax
cmm_LBB6_14:
        inc r12
        mov esi, eax
        jmp cmm_LBB6_3
cmm_LBB6_15:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB6_5
        mov eax, esi
        mov qword[rbp - 48], rax
        xor r13d, r13d
        lea r12, [cmm_L_str_6]
        push 1
        pop r15
cmm_LBB6_17:
        cmp r13, qword[rbp - 48]
        je cmm_LBB6_5
        movzx eax, byte[rbx + r13]
        mov r14d, dword[_ZL9con_state+56]
        bt r14d, 8
        jb cmm_LBB6_34
        cmp eax, 8
        je cmm_LBB6_25
        cmp eax, 9
        je cmm_LBB6_31
        cmp eax, 10
        je cmm_LBB6_24
        cmp eax, 13
        jne cmm_LBB6_34
        and dword[_ZL9con_state+24], 0
        jmp cmm_LBB6_36
cmm_LBB6_34:
        shl r14d, 8
        or r14d, eax
        mov r12d, dword[_ZL9con_state+28]
        mov edi, r12d
        call _ZL8con_linei
        movsxd rcx, dword[_ZL9con_state+24]
        mov word[rax + 2*rcx], r14w
        lea eax, [rcx + 1]
        mov dword[_ZL9con_state+24], eax
        cmp eax, dword[_ZL9con_state+8]
        jne cmm_LBB6_36
        and dword[_ZL9con_state+24], 0
        inc r12d
        mov dword[_ZL9con_state+28], r12d
        jmp cmm_LBB6_36
cmm_LBB6_31:
        mov r14d, dword[_ZL9con_state+24]
        or r14d, -8
cmm_LBB6_32:
        test r14d, r14d
        je cmm_LBB6_37
        mov rdi, r12
        mov esi, r15d
        call _ZL16con_write_stringPKcj
        inc r14d
        jmp cmm_LBB6_32
cmm_LBB6_24:
        and dword[_ZL9con_state+24], 0
        inc dword[_ZL9con_state+28]
        jmp cmm_LBB6_36
cmm_LBB6_25:
        mov r12d, dword[_ZL9con_state+24]
        test r12d, r12d
        je cmm_LBB6_27
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        mov edi, dword[_ZL9con_state+28]
        jmp cmm_LBB6_30
cmm_LBB6_27:
        mov edi, dword[_ZL9con_state+28]
        test edi, edi
        je cmm_LBB6_28
        mov r12d, dword[_ZL9con_state+8]
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        dec edi
        mov dword[_ZL9con_state+28], edi
        jmp cmm_LBB6_30
cmm_LBB6_28:
        xor r12d, r12d
        xor edi, edi
cmm_LBB6_30:
        shl r14d, 8
        or r14d, 32
        call _ZL8con_linei
        movsxd rcx, r12d
        mov word[rax + 2*rcx], r14w
cmm_LBB6_36:
        call _ZL10con_followv
        lea r12, [cmm_L_str_6]
cmm_LBB6_37:
        inc r13
        jmp cmm_LBB6_17
cmm_LBB6_4:
        lea rdi, [rbp - 304]
        call _ZL8con_sendPKhj
cmm_LBB6_5:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB6_6:
        ret
_ZL8con_sendPKhj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14, rdi
        push 14
        pop r15
        push 1
        pop r12
cmm_LBB7_1:
        test ebx, ebx
        je cmm_LBB7_4
        mov ecx, ebx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB7_3
        sub ebx, eax
        add r14, rax
        jmp cmm_LBB7_1
cmm_LBB7_3:
        or byte[_ZL9con_state+57], 2
cmm_LBB7_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL10con_followv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[_ZL9con_state+28]
        mov ebx, dword[_ZL9con_state+12]
        cmp eax, ebx
        jl cmm_LBB8_2
        mov eax, dword[_ZL9con_state+44]
        inc eax
        cdq
        idiv ebx
        mov dword[_ZL9con_state+44], edx
        dec ebx
        mov dword[_ZL9con_state+28], ebx
        mov edi, ebx
        call _ZL13con_clear_rowi
        mov eax, ebx
cmm_LBB8_2:
        cmp eax, dword[_ZL9con_state+40]
        jle cmm_LBB8_4
        mov dword[_ZL9con_state+40], eax
cmm_LBB8_4:
        mov ecx, dword[_ZL9con_state+36]
        cmp eax, ecx
        jge cmm_LBB8_6
        mov dword[_ZL9con_state+36], eax
        mov ecx, eax
cmm_LBB8_6:
        mov edx, dword[_ZL9con_state+20]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB8_8
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+36], eax
cmm_LBB8_8:
        mov eax, dword[_ZL9con_state+24]
        mov ecx, dword[_ZL9con_state+32]
        cmp eax, ecx
        jge cmm_LBB8_10
        mov dword[_ZL9con_state+32], eax
        mov ecx, eax
cmm_LBB8_10:
        mov edx, dword[_ZL9con_state+16]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB8_12
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+32], eax
cmm_LBB8_12:
        mov byte[_ZL9con_state+73], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL8con_linei:
        push rbp
        mov rbp, rsp
        mov eax, edi
        add eax, dword[_ZL9con_state+44]
        cdq
        idiv dword[_ZL9con_state+12]
        movsxd rcx, dword[_ZL9con_state+8]
        movsxd rax, edx
        imul rax, rcx
        add rax, rax
        add rax, qword[_ZL9con_state]
        pop rbp
        ret
_ZL13con_clear_rowi:
        push rbp
        mov rbp, rsp
        call _ZL8con_linei
        mov ecx, dword[_ZL9con_state+8]
        mov edx, dword[_ZL9con_state+56]
        shl edx, 8
        or edx, 32
        xor esi, esi
        test ecx, ecx
        cmovle ecx, esi
cmm_LBB10_1:
        cmp rcx, rsi
        je cmm_LBB10_2
        mov word[rax + 2*rsi], dx
        inc rsi
        jmp cmm_LBB10_1
cmm_LBB10_2:
        pop rbp
        ret
_ZL10con_getch2v:
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        call _ZL8con_readb
        or dword[_ZL9con_state+52], -1
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        pop rbp
        ret
_ZL8con_readb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r13d, dword[_ZL9con_state+52]
        test r13d, r13d
        jns cmm_LBB12_35
        push -1
        pop rax
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB12_2
        cmp byte[_ZL9con_state+72], 0
        je cmm_LBB12_4
        xor dil, 1
        movzx ebx, dil
        push 14
        pop r14
        lea r15, [rbp - 41]
        push 1
        pop r12
        push 63
        pop r13
cmm_LBB12_21:
        mov rdi, r14
        xor esi, esi
        mov rdx, r15
        mov rcx, r12
        mov r8, rbx
        call cmm_call
        cmp rax, 1
        jne cmm_LBB12_22
        mov ecx, dword[_ZL9con_state+64]
        movzx eax, byte[rbp - 41]
        test ecx, ecx
        je cmm_LBB12_36
        mov edx, eax
        and edx, -64
        cmp edx, 128
        jne cmm_LBB12_36
        mov edx, dword[_ZL9con_state+60]
        shl edx, 6
        and eax, 63
        or eax, edx
        mov dword[_ZL9con_state+60], eax
        dec ecx
        mov dword[_ZL9con_state+64], ecx
        jne cmm_LBB12_21
        jmp cmm_LBB12_28
cmm_LBB12_36:
        and dword[_ZL9con_state+64], 0
        test al, al
        jns cmm_LBB12_37
        lea ecx, [rax + 11]
        cmp cl, -52
        jbe cmm_LBB12_39
        cmp al, -16
        push 4
        pop rcx
        sbb ecx, 0
        cmp al, -32
        push 2
        pop rdx
        cmovb ecx, edx
        mov dword[_ZL9con_state+68], ecx
        dec ecx
        mov edx, r13d
        shr edx, cl
        mov dword[_ZL9con_state+64], ecx
        and edx, eax
        mov dword[_ZL9con_state+60], edx
        jmp cmm_LBB12_21
cmm_LBB12_4:
        movzx ebx, dil
        neg rbx
        lea r12, [cmm_font8]
        push 15
        pop r14
        mov r15, -9223372036854775792
        mov qword[rbp - 80], rbx
cmm_LBB12_5:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB12_10
        cmp byte[_ZL9con_state+73], 0
        je cmm_LBB12_10
        mov ecx, dword[_ZL9con_state+20]
        mov eax, dword[_ZL9con_state+36]
        mov qword[rbp - 88], rax
        movsxd rax, dword[_ZL9con_state+32]
        mov qword[rbp - 72], rax
        mov edx, dword[_ZL9con_state+16]
        mov eax, dword[frame_w]
        mov dword[rbp - 60], eax
        mov eax, dword[_ZL9con_state+24]
        mov dword[rbp - 52], eax
        mov eax, dword[_ZL9con_state+28]
        mov dword[rbp - 48], eax
        movsxd rax, dword[_ZL9con_state+48]
        push 16
        pop r15
        sub r15, rax
        test edx, edx
        mov eax, 0
        cmovle edx, eax
        mov qword[rbp - 120], rdx
        test ecx, ecx
        cmovle ecx, eax
        mov qword[rbp - 96], rcx
        xor ebx, ebx
cmm_LBB12_8:
        cmp rbx, qword[rbp - 96]
        je cmm_LBB12_9
        mov rax, qword[rbp - 88]
        lea r14d, [rax + rbx]
        mov edi, r14d
        call _ZL8con_linei
        mov rcx, qword[rbp - 72]
        lea rax, [rax + 2*rcx]
        mov qword[rbp - 112], rax
        mov qword[rbp - 104], rbx
        mov rcx, rbx
        shl rcx, 4
        xor r14d, dword[rbp - 48]
        mov dword[rbp - 56], r14d
        lea rdx, [frame]
        xor r10d, r10d
cmm_LBB12_42:
        cmp r10, qword[rbp - 120]
        je cmm_LBB12_43
        mov rax, qword[rbp - 112]
        movzx eax, word[rax + 2*r10]
        movzx edi, al
        shl edi, 4
        mov esi, eax
        shr esi, 6
        and esi, 60
        lea r8, [_ZL11con_palette]
        mov r14d, dword[rsi + r8]
        shr eax, 12
        mov r9d, dword[r8 + 4*rax]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 128], r10
        add eax, r10d
        xor eax, dword[rbp - 52]
        or eax, dword[rbp - 56]
        sete r10b
        xor r11d, r11d
cmm_LBB12_45:
        cmp r11, 16
        je cmm_LBB12_46
        mov eax, r11d
        or eax, ecx
        imul eax, dword[rbp - 60]
        cmp r11, r15
        setge bl
        and bl, r10b
        lea rax, [rdx + 4*rax]
        lea r13, [rdi + r11]
        xor esi, esi
cmm_LBB12_48:
        cmp rsi, 8
        je cmm_LBB12_49
        mov r8d, r14d
        test bl, bl
        jne cmm_LBB12_52
        movzx r8d, byte[r12 + r13]
        bt r8d, esi
        mov r8d, r14d
        cmovae r8d, r9d
cmm_LBB12_52:
        mov dword[rax + 4*rsi], r8d
        inc rsi
        jmp cmm_LBB12_48
cmm_LBB12_49:
        inc r11
        jmp cmm_LBB12_45
cmm_LBB12_46:
        mov r10, qword[rbp - 128]
        inc r10
        add rdx, 32
        jmp cmm_LBB12_42
cmm_LBB12_43:
        mov rbx, qword[rbp - 104]
        inc rbx
        jmp cmm_LBB12_8
cmm_LBB12_9:
        call cmm_present
        mov byte[_ZL9con_state+73], 0
        mov rbx, qword[rbp - 80]
        push 15
        pop r14
        mov r15, -9223372036854775792
cmm_LBB12_10:
        mov esi, 2073
        mov rdi, r14
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, r15
        jne cmm_LBB12_23
        mov r13, rax
        test rax, rax
        je cmm_LBB12_24
        bt r13d, 11
        jae cmm_LBB12_14
        mov byte[_ZL9con_state+73], 1
cmm_LBB12_14:
        test r13b, 8
        je cmm_LBB12_16
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        lea eax, [rax + 2*rax]
        add eax, dword[_ZL9con_state+36]
        mov ecx, dword[_ZL9con_state+40]
        sub ecx, dword[_ZL9con_state+20]
        inc ecx
        cmp eax, ecx
        cmovl ecx, eax
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        mov dword[_ZL9con_state+36], ecx
        mov byte[_ZL9con_state+73], 1
cmm_LBB12_16:
        test r13b, 1
        je cmm_LBB12_5
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx r13d, cl
        lea ecx, [r13 - 128]
        cmp ecx, -127
        jb cmm_LBB12_5
        movzx eax, al
        cmp r13d, 1
        push 27
        pop rcx
        cmovne ecx, eax
        cmp r13d, 28
        push 13
        pop rax
        cmovne eax, ecx
        cmp r13d, 14
        push 8
        pop rcx
        cmovne ecx, eax
        shl r13d, 8
        or r13d, ecx
        jmp cmm_LBB12_19
cmm_LBB12_22:
        cmp rax, -12
        je cmm_LBB12_24
cmm_LBB12_23:
        or byte[_ZL9con_state+57], 2
cmm_LBB12_24:
        push -1
        pop rax
cmm_LBB12_2:
        mov r13d, eax
cmm_LBB12_35:
        mov eax, r13d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB12_37:
        cmp eax, 10
        push 13
        pop r13
        cmovne r13d, eax
cmm_LBB12_19:
        mov dword[_ZL9con_state+52], r13d
        jmp cmm_LBB12_35
cmm_LBB12_28:
        mov esi, dword[_ZL9con_state+68]
        cmp esi, 3
        sete cl
        cmp edx, 2048
        setb dl
        cmp esi, 4
        je cmm_LBB12_39
        and cl, dl
        jne cmm_LBB12_39
        mov ecx, 128
        xor edx, edx
        lea rsi, [_ZL11con_unicode]
cmm_LBB12_31:
        cmp rdx, 256
        je cmm_LBB12_39
        movzx edi, word[rdx + rsi]
        cmp eax, edi
        je cmm_LBB12_34
        inc ecx
        add rdx, 2
        jmp cmm_LBB12_31
cmm_LBB12_39:
        mov dword[_ZL9con_state+52], 63
        jmp cmm_LBB12_35
cmm_LBB12_34:
        mov dword[_ZL9con_state+52], ecx
        mov r13d, ecx
        jmp cmm_LBB12_35
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_ZL11cmm_file_oplmmjm:
        push rbp
        mov rbp, rsp
        mov rax, rdx
        mov rdx, rsi
        mov rsi, rdi
        mov r8d, ecx
        push 11
        pop rdi
        mov rcx, rax
        xor r9d, r9d
        pop rbp
        jmp cmm_call_at
cmm_L_str:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
cmm_L_str_1:
        db 66,114,97,105,110,70,42,99,107,32,105,110,116,101,114,112,114,101,116,101,114,0
cmm_L_str_2:
        db 67,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,102,105,108,101,0
cmm_L_str_3:
        db 66,114,97,105,110,70,42,99,107,32,105,110,116,101,114,112,114,101,116,101,114,32,118,49,46,48,53,0
cmm_L_str_4:
        db 13,10,13,10,69,110,116,101,114,32,99,111,100,101,58,32,0
cmm_L_str_5:
        db 79,117,116,112,117,116,58,32,0
        align 16
_ZL11con_unicode:
        dw 1040
        dw 1041
        dw 1042
        dw 1043
        dw 1044
        dw 1045
        dw 1046
        dw 1047
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1060
        dw 1061
        dw 1062
        dw 1063
        dw 1064
        dw 1065
        dw 1066
        dw 1067
        dw 1068
        dw 1069
        dw 1070
        dw 1071
        dw 1072
        dw 1073
        dw 1074
        dw 1075
        dw 1076
        dw 1077
        dw 1078
        dw 1079
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 9617
        dw 9618
        dw 9619
        dw 9474
        dw 9508
        dw 9569
        dw 9570
        dw 9558
        dw 9557
        dw 9571
        dw 9553
        dw 9559
        dw 9565
        dw 9564
        dw 9563
        dw 9488
        dw 9492
        dw 9524
        dw 9516
        dw 9500
        dw 9472
        dw 9532
        dw 9566
        dw 9567
        dw 9562
        dw 9556
        dw 9577
        dw 9574
        dw 9568
        dw 9552
        dw 9580
        dw 9575
        dw 9576
        dw 9572
        dw 9573
        dw 9561
        dw 9560
        dw 9554
        dw 9555
        dw 9579
        dw 9578
        dw 9496
        dw 9484
        dw 9608
        dw 9604
        dw 9612
        dw 9616
        dw 9600
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1092
        dw 1093
        dw 1094
        dw 1095
        dw 1096
        dw 1097
        dw 1098
        dw 1099
        dw 1100
        dw 1101
        dw 1102
        dw 1103
        dw 1025
        dw 1105
        dw 1028
        dw 1108
        dw 1031
        dw 1111
        dw 1038
        dw 1118
        dw 176
        dw 8729
        dw 183
        dw 8730
        dw 8470
        dw 164
        dw 9632
        dw 160
cmm_L_str_6:
        db 32,0
cmm_L_str_7:
        db 85,110,109,97,116,99,104,101,100,32,93,0
cmm_L_str_8:
        db 85,110,109,97,116,99,104,101,100,32,91,0
cmm_L_str_9:
        db 83,116,111,112,112,101,100,0
cmm_L_str_10:
        db 69,110,100,32,111,102,32,116,97,112,101,0
cmm_L_str_11:
        db 83,116,97,114,116,32,111,102,32,116,97,112,101,0
        align 16
_ZL11con_palette:
        dd 0
        dd 128
        dd 32768
        dd 32896
        dd 8388608
        dd 8388736
        dd 8421376
        dd 12632256
        dd 8421504
        dd 255
        dd 65280
        dd 65535
        dd 16711680
        dd 16711935
        dd 16776960
        dd 16777215
cmm_L_str_13:
        db 12,0
cmm_L_str_14:
        db 27,91,48,109,0
cmm_L_str_15:
        db 13,10,0
cmm_L_str_16:
        db 8,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
buffer:
        rb 10000
        align 16
memory:
        rb 30000
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 16
_ZL8cmm_bins:
        rb 184
        align 8
_ZL9con_state:
        rb 80
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
