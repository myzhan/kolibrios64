; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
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
        je cmm_LBB0_2
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB0_2:
        lea rdi, [_ZL9con_state]
        xor r12d, r12d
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
        je cmm_LBB0_32
        mov rax, 107374182480
        mov qword[_ZL9con_state+16], rax
        mov rax, 1288490188880
        mov qword[_ZL9con_state+8], rax
        mov rax, qword[_ZL8cmm_bins+96]
        test rax, rax
        je cmm_LBB0_5
        mov rcx, qword[rax]
        mov qword[_ZL8cmm_bins+96], rcx
        mov ebx, 640
        mov r14d, 400
        jmp cmm_LBB0_10
cmm_LBB0_5:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea rbx, [rdx + 65552]
        cmp rbx, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB0_6
        add rdx, 131087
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
        js cmm_LBB0_102
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB0_9
cmm_LBB0_6:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB0_9:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], 12
        mov qword[_ZZL16cmm_try_allocatemE4used], rbx
        mov ebx, dword[_ZL9con_state+16]
        mov r14d, dword[_ZL9con_state+20]
        shl ebx, 3
        shl r14d, 4
cmm_LBB0_10:
        mov qword[_ZL9con_state], rax
        mov eax, -65536
        lea ecx, [r14 + rax]
        cmp ecx, -65535
        jb cmm_LBB0_103
        add eax, ebx
        cmp eax, -65535
        jb cmm_LBB0_103
        mov eax, ebx
        mov edx, r14d
        mov rcx, rax
        imul rcx, rdx
        cmp rcx, 480000
        ja cmm_LBB0_103
        mov esi, dword[cmm_frame_pixels]
        cmp rcx, rsi
        ja cmm_LBB0_103
        cmp dword[frame_w], ebx
        jne cmm_LBB0_18
        cmp dword[frame_h], r14d
        jne cmm_LBB0_18
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB0_18
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB0_20
cmm_LBB0_18:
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
        js cmm_LBB0_103
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], ebx
        mov dword[frame_h], r14d
cmm_LBB0_20:
        lea rdx, [cmm_L_str]
        xor r15d, r15d
        push 13
        pop rdi
        push 35
        pop rsi
        push 15
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov eax, dword[frame_h]
        cmp r14d, eax
        cmovl eax, r14d
        mov ecx, dword[frame_w]
        cmp ebx, ecx
        cmovge ebx, ecx
        test ebx, ebx
        cmovle ebx, r15d
        test eax, eax
        cmovle eax, r15d
        lea rdx, [frame]
        xor esi, esi
cmm_LBB0_21:
        cmp esi, eax
        je cmm_LBB0_26
        mov rdi, rbx
        mov r8d, r15d
cmm_LBB0_23:
        sub rdi, 1
        jb cmm_LBB0_24
        mov r9d, r8d
        and dword[rdx + 4*r9], 0
        inc r8d
        jmp cmm_LBB0_23
cmm_LBB0_24:
        inc esi
        add r15d, ecx
        jmp cmm_LBB0_21
cmm_LBB0_26:
        and qword[_ZL9con_state+32], 0
        and qword[_ZL9con_state+40], 0
        and qword[_ZL9con_state+24], 0
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB0_28
        lea rdi, [cmm_L_str_5]
        push 1
        pop rsi
        call _ZL8con_sendPKhj
        jmp cmm_LBB0_32
cmm_LBB0_28:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB0_32
        mov r14d, dword[_ZL9con_state+12]
        xor ebx, ebx
        test r14d, r14d
        cmovle r14d, ebx
cmm_LBB0_30:
        cmp r14d, ebx
        je cmm_LBB0_31
        mov edi, ebx
        call _ZL13con_clear_rowi
        inc ebx
        jmp cmm_LBB0_30
cmm_LBB0_31:
        mov byte[_ZL9con_state+73], 1
cmm_LBB0_32:
        lea rdi, [cmm_L_str_1]
        call _ZL16con_write_asciizPKc
        xor eax, eax
cmm_LBB0_33:
        add eax, 100
        mov dword[rbp - 60], eax
        xor ebx, ebx
cmm_LBB0_34:
        cmp ebx, 100
        je cmm_LBB0_56
        mov edi, 1000
        call _ZL11demo_mallocm
        mov r15, rax
        mov edi, 10000
        call _ZL11demo_mallocm
        mov r13, rax
        mov edi, 1000
        call _ZL11demo_mallocm
        mov r14, rax
        test r15, r15
        sete al
        test r13, r13
        sete cl
        or cl, al
        test r14, r14
        sete al
        or al, cl
        jne cmm_LBB0_36
        xor eax, eax
cmm_LBB0_38:
        cmp rax, 1000
        je cmm_LBB0_39
        mov byte[r14 + rax], al
        inc rax
        jmp cmm_LBB0_38
cmm_LBB0_39:
        mov edi, 2000
        call _ZL11demo_mallocm
        test rax, rax
        je cmm_LBB0_36
        mov rcx, qword[r14 - 8]
        mov edx, 2000
        cmp rcx, rdx
        cmovae rcx, rdx
        xor edx, edx
cmm_LBB0_41:
        cmp rcx, rdx
        je cmm_LBB0_44
        mov sil, byte[r14 + rdx]
        mov byte[rax + rdx], sil
        inc rdx
        jmp cmm_LBB0_41
cmm_LBB0_36:
        xor eax, eax
        xor ecx, ecx
cmm_LBB0_47:
        test r13, r13
        je cmm_LBB0_49
        mov rdx, r13
        add rdx, -16
        mov rsi, qword[r13 - 16]
        lea r8, [_ZL6stacks]
        mov rdi, qword[r8 + 8*rsi]
        mov qword[r13 - 8], rdi
        mov qword[r8 + 8*rsi], rdx
cmm_LBB0_49:
        test r15, r15
        je cmm_LBB0_51
        mov rdx, r15
        add rdx, -16
        mov rsi, qword[r15 - 16]
        lea r8, [_ZL6stacks]
        mov rdi, qword[r8 + 8*rsi]
        mov qword[r15 - 8], rdi
        mov qword[r8 + 8*rsi], rdx
cmm_LBB0_51:
        test rax, rax
        cmovne r14, rax
        test r14, r14
        je cmm_LBB0_53
        lea rax, [r14 - 16]
        mov rdx, qword[r14 - 16]
        lea rdi, [_ZL6stacks]
        mov rsi, qword[rdi + 8*rdx]
        mov qword[r14 - 8], rsi
        mov qword[rdi + 8*rdx], rax
cmm_LBB0_53:
        cmp dword[_ZL9allocated], 4
        sete al
        inc ebx
        test cl, al
        jne cmm_LBB0_34
        jmp cmm_LBB0_54
cmm_LBB0_44:
        lea rcx, [r14 - 16]
        mov rdx, qword[r14 - 16]
        lea rdi, [_ZL6stacks]
        mov rsi, qword[rdi + 8*rdx]
        mov qword[r14 - 8], rsi
        mov qword[rdi + 8*rdx], rcx
        xor edx, edx
cmm_LBB0_45:
        cmp rdx, 1000
        sete cl
        je cmm_LBB0_47
        lea rsi, [rdx + 1]
        lea edi, [rsi - 1]
        cmp dil, byte[rax + rdx]
        mov rdx, rsi
        je cmm_LBB0_45
        jmp cmm_LBB0_47
cmm_LBB0_56:
        mov eax, dword[_ZL9allocated]
        mov qword[rbp - 160], rax
        mov byte[rbp - 152], r12b
        mov eax, dword[rbp - 60]
        mov qword[rbp - 144], rax
        mov byte[rbp - 136], r12b
        and qword[rbp - 128], 0
        mov byte[rbp - 120], r12b
        mov qword[rbp - 56], 0
        lea r13, [cmm_L_str_3]
cmm_LBB0_57:
        lea rbx, [cmm_L_str_8]
        mov r14, r13
cmm_LBB0_58:
        mov al, byte[r14]
        test al, al
        je cmm_LBB0_70
        lea r13, [r14 + 2]
        xor r15d, r15d
cmm_LBB0_60:
        test al, al
        je cmm_LBB0_63
        movzx ecx, al
        cmp ecx, 37
        je cmm_LBB0_63
        mov al, byte[r14 + r15 + 1]
        inc r15
        inc r13
        jmp cmm_LBB0_60
cmm_LBB0_63:
        test r15, r15
        je cmm_LBB0_65
        mov rdi, r14
        mov esi, r15d
        call _ZL16con_write_stringPKcj
        mov al, byte[r14 + r15]
cmm_LBB0_65:
        test al, al
        je cmm_LBB0_70
        mov sil, byte[r14 + r15 + 1]
        cmp sil, 37
        jne cmm_LBB0_68
        mov rdi, rbx
        call _ZL16con_write_asciizPKc
        add r14, r15
        add r14, 2
        jmp cmm_LBB0_58
cmm_LBB0_68:
        mov rax, qword[rbp - 56]
        cmp rax, 2
        je cmm_LBB0_69
        shl rax, 4
        mov rcx, qword[rbp + rax - 160]
        mov dl, byte[rbp + rax - 152]
        cmp sil, 48
        sete r9b
        shl r9b, 4
        or r9b, 32
        mov byte[rbp - 42], r9b
        xor ebx, ebx
        mov eax, esi
cmm_LBB0_74:
        lea edi, [rax - 48]
        cmp dil, 9
        ja cmm_LBB0_76
        imul eax, ebx, 10
        movzx edi, dil
        add edi, eax
        cmp ebx, 256
        cmovb ebx, edi
        mov al, byte[r13]
        inc r13
        jmp cmm_LBB0_74
cmm_LBB0_76:
        mov edi, 256
        cmp ebx, edi
        cmovae ebx, edi
        test al, al
        je cmm_LBB0_70
        cmp al, 99
        je cmm_LBB0_80
        movzx r8d, al
        cmp r8d, 115
        jne cmm_LBB0_81
        test dl, 1
        lea rax, [cmm_L_str_9]
        mov r14, rax
        cmovne r14, rcx
        test rcx, rcx
        cmove r14, rax
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        mov r15d, eax
        mov byte[rbp - 42], 32
        mov byte[rbp - 41], 32
        jmp cmm_LBB0_93
cmm_LBB0_80:
        mov byte[rbp - 41], r9b
        mov byte[rbp - 79], cl
        lea r14, [rbp - 79]
cmm_LBB0_92:
        lea rax, [rbp - 78]
        mov r15d, eax
        sub r15d, r14d
cmm_LBB0_93:
        xor r11d, r11d
cmm_LBB0_94:
        mov rax, qword[rbp - 56]
        inc rax
        mov qword[rbp - 56], rax
        mov dword[rbp - 64], r11d
        movzx r12d, r11b
        add r12d, r15d
cmm_LBB0_95:
        cmp ebx, r12d
        jbe cmm_LBB0_97
        lea rdi, [rbp - 42]
        push 1
        pop rsi
        call _ZL16con_write_stringPKcj
        dec ebx
        jmp cmm_LBB0_95
cmm_LBB0_97:
        cmp byte[rbp - 41], 48
        sete al
        mov ecx, dword[rbp - 64]
        xor cl, 1
        or cl, al
        jne cmm_LBB0_99
        lea rdi, [cmm_L_str_10]
        call _ZL16con_write_asciizPKc
cmm_LBB0_99:
        mov rdi, r14
        mov esi, r15d
        call _ZL16con_write_stringPKcj
        xor r12d, r12d
        jmp cmm_LBB0_57
cmm_LBB0_81:
        lea edx, [r8 - 88]
        cmp edx, 32
        mov byte[rbp - 41], r9b
        ja cmm_LBB0_91
        mov rdi, 4831973377
        bt rdi, rdx
        jae cmm_LBB0_91
        lea edx, [rax - 88]
        test dl, -33
        push 10
        pop rdi
        push 16
        pop rdx
        cmove edi, edx
        cmp al, 105
        je cmm_LBB0_86
        cmp r8d, 100
        jne cmm_LBB0_85
cmm_LBB0_86:
        mov r11d, ecx
        shr r11d, 31
        mov edx, ecx
        neg edx
        cmovs edx, ecx
        mov ecx, edx
        jmp cmm_LBB0_87
cmm_LBB0_85:
        xor r11d, r11d
cmm_LBB0_87:
        xor r8d, r8d
        cmp al, 88
        setne r8b
        shl r8d, 5
        add r8d, 55
        xor r15d, r15d
        lea r14, [rbp - 78]
cmm_LBB0_88:
        mov eax, ecx
        xor edx, edx
        div edi
        lea r9d, [rdx + r8]
        mov r10d, edx
        or r10b, 48
        cmp edx, 10
        movzx edx, r10b
        cmovae edx, r9d
        mov byte[r14 - 1], dl
        dec r14
        inc r15d
        cmp edi, ecx
        mov ecx, eax
        jbe cmm_LBB0_88
        cmp sil, 48
        setne al
        mov ecx, r11d
        xor cl, 1
        or cl, al
        jne cmm_LBB0_94
        lea rdi, [cmm_L_str_10]
        call _ZL16con_write_asciizPKc
        mov byte[rbp - 41], 48
        mov r11b, 1
        jmp cmm_LBB0_94
cmm_LBB0_91:
        mov byte[rbp - 79], al
        mov byte[rbp - 80], 37
        lea r14, [rbp - 80]
        jmp cmm_LBB0_92
cmm_LBB0_69:
        add r14, r15
        mov rdi, r14
        call _ZL16con_write_asciizPKc
cmm_LBB0_70:
        xor edi, edi
        call _ZL8con_readb
        test eax, eax
        js cmm_LBB0_100
        call _ZL10con_getch2v
        cmp al, 27
        je cmm_LBB0_72
cmm_LBB0_100:
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB0_72
        push 15
        pop rdi
        xor esi, esi
        push 10
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov eax, dword[rbp - 60]
        jmp cmm_LBB0_33
cmm_LBB0_54:
        lea rdi, [cmm_L_str_2]
        call _ZL16con_write_asciizPKc
        xor edi, edi
cmm_LBB0_55:
        call _ZL8con_exiti
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_72:
        push 1
        pop rdi
        jmp cmm_LBB0_55
cmm_LBB0_102:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
cmm_LBB0_103:
        call _ZL11ExitProcessv
_ZL16con_write_asciizPKc:
        test rdi, rdi
        je cmm_LBB1_1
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
cmm_LBB1_1:
        ret
_ZL8con_exiti:
        push rbp
        mov rbp, rsp
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB2_1
        lea rdi, [cmm_L_str_7]
        push 4
        pop rsi
        pop rbp
        jmp _ZL8con_sendPKhj
cmm_LBB2_1:
        test edi, edi
        sete cl
        mov rax, qword[_ZL9con_state]
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB2_7
        and dword[_ZL9con_state+48], 0
        mov byte[_ZL9con_state+73], 1
cmm_LBB2_3:
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB2_6
        call _ZL10con_getch2v
        cmp al, 27
        je cmm_LBB2_6
        movzx eax, al
        cmp eax, 13
        jne cmm_LBB2_3
cmm_LBB2_6:
        mov rax, qword[_ZL9con_state]
cmm_LBB2_7:
        test rax, rax
        je cmm_LBB2_9
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB2_9:
        and qword[_ZL9con_state], 0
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
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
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
cmm_LBB5_1:
        test ebx, ebx
        je cmm_LBB5_4
        mov ecx, ebx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB5_3
        sub ebx, eax
        add r14, rax
        jmp cmm_LBB5_1
cmm_LBB5_3:
        or byte[_ZL9con_state+57], 2
cmm_LBB5_4:
        pop rbx
        pop r12
        pop r14
        pop r15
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
cmm_LBB6_1:
        cmp rcx, rsi
        je cmm_LBB6_2
        mov word[rax + 2*rsi], dx
        inc rsi
        jmp cmm_LBB6_1
cmm_LBB6_2:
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
_ZL16con_write_stringPKcj:
        test rdi, rdi
        je cmm_LBB8_6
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
        jne cmm_LBB8_15
        mov r15d, esi
        xor r12d, r12d
        lea r14, [rbp - 304]
        lea r13, [_ZL11con_unicode]
        xor esi, esi
cmm_LBB8_3:
        cmp r15, r12
        je cmm_LBB8_4
        mov cl, byte[rbx + r12]
        test cl, cl
        js cmm_LBB8_9
        lea eax, [rsi + 1]
        jmp cmm_LBB8_12
cmm_LBB8_9:
        movzx eax, cl
        and eax, 127
        movzx ecx, word[r13 + 2*rax]
        mov ax, 192
        cmp cx, 2048
        jb cmm_LBB8_11
        movzx eax, cx
        shr eax, 12
        or al, -32
        mov edx, esi
        inc esi
        mov byte[rbp + rdx - 304], al
        mov ax, 128
cmm_LBB8_11:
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
cmm_LBB8_12:
        mov edx, esi
        mov byte[rbp + rdx - 304], cl
        cmp eax, 254
        jb cmm_LBB8_14
        mov rdi, r14
        mov esi, eax
        call _ZL8con_sendPKhj
        xor eax, eax
cmm_LBB8_14:
        inc r12
        mov esi, eax
        jmp cmm_LBB8_3
cmm_LBB8_15:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB8_5
        mov eax, esi
        mov qword[rbp - 48], rax
        xor r13d, r13d
        lea r12, [cmm_L_str_6]
        push 1
        pop r15
cmm_LBB8_17:
        cmp r13, qword[rbp - 48]
        je cmm_LBB8_5
        movzx eax, byte[rbx + r13]
        mov r14d, dword[_ZL9con_state+56]
        bt r14d, 8
        jb cmm_LBB8_34
        cmp eax, 8
        je cmm_LBB8_25
        cmp eax, 9
        je cmm_LBB8_31
        cmp eax, 10
        je cmm_LBB8_24
        cmp eax, 13
        jne cmm_LBB8_34
        and dword[_ZL9con_state+24], 0
        jmp cmm_LBB8_36
cmm_LBB8_34:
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
        jne cmm_LBB8_36
        and dword[_ZL9con_state+24], 0
        inc r12d
        mov dword[_ZL9con_state+28], r12d
        jmp cmm_LBB8_36
cmm_LBB8_31:
        mov r14d, dword[_ZL9con_state+24]
        or r14d, -8
cmm_LBB8_32:
        test r14d, r14d
        je cmm_LBB8_37
        mov rdi, r12
        mov esi, r15d
        call _ZL16con_write_stringPKcj
        inc r14d
        jmp cmm_LBB8_32
cmm_LBB8_24:
        and dword[_ZL9con_state+24], 0
        inc dword[_ZL9con_state+28]
        jmp cmm_LBB8_36
cmm_LBB8_25:
        mov r12d, dword[_ZL9con_state+24]
        test r12d, r12d
        je cmm_LBB8_27
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        mov edi, dword[_ZL9con_state+28]
        jmp cmm_LBB8_30
cmm_LBB8_27:
        mov edi, dword[_ZL9con_state+28]
        test edi, edi
        je cmm_LBB8_28
        mov r12d, dword[_ZL9con_state+8]
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        dec edi
        mov dword[_ZL9con_state+28], edi
        jmp cmm_LBB8_30
cmm_LBB8_28:
        xor r12d, r12d
        xor edi, edi
cmm_LBB8_30:
        shl r14d, 8
        or r14d, 32
        call _ZL8con_linei
        movsxd rcx, r12d
        mov word[rax + 2*rcx], r14w
cmm_LBB8_36:
        call _ZL10con_followv
        lea r12, [cmm_L_str_6]
cmm_LBB8_37:
        inc r13
        jmp cmm_LBB8_17
cmm_LBB8_4:
        lea rdi, [rbp - 304]
        call _ZL8con_sendPKhj
cmm_LBB8_5:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB8_6:
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB9_1
        push -1
        pop rax
cmm_LBB9_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB9_3
        jmp cmm_LBB9_4
cmm_LBB9_1:
        xor eax, eax
cmm_LBB9_4:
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
        jl cmm_LBB10_2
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
cmm_LBB10_2:
        cmp eax, dword[_ZL9con_state+40]
        jle cmm_LBB10_4
        mov dword[_ZL9con_state+40], eax
cmm_LBB10_4:
        mov ecx, dword[_ZL9con_state+36]
        cmp eax, ecx
        jge cmm_LBB10_6
        mov dword[_ZL9con_state+36], eax
        mov ecx, eax
cmm_LBB10_6:
        mov edx, dword[_ZL9con_state+20]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB10_8
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+36], eax
cmm_LBB10_8:
        mov eax, dword[_ZL9con_state+24]
        mov ecx, dword[_ZL9con_state+32]
        cmp eax, ecx
        jge cmm_LBB10_10
        mov dword[_ZL9con_state+32], eax
        mov ecx, eax
cmm_LBB10_10:
        mov edx, dword[_ZL9con_state+16]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB10_12
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+32], eax
cmm_LBB10_12:
        mov byte[_ZL9con_state+73], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL11demo_mallocm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        lea rcx, [rdi + 16]
        xor eax, eax
        push 16
        pop rdx
cmm_LBB11_1:
        cmp rdx, rcx
        jae cmm_LBB11_3
        add rdx, rdx
        inc eax
        jmp cmm_LBB11_1
cmm_LBB11_3:
        mov r15d, eax
        lea rax, [_ZL6stacks]
        mov r14, qword[rax + 8*r15]
        test r14, r14
        je cmm_LBB11_5
        mov rcx, qword[r14 + 8]
        mov qword[rax + 8*r15], rcx
        jmp cmm_LBB11_7
cmm_LBB11_5:
        xor r14d, r14d
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB11_8
        mov qword[rax], r15
        inc dword[_ZL9allocated]
        mov r14, rax
cmm_LBB11_7:
        mov qword[r14 + 8], rbx
        add r14, 16
cmm_LBB11_8:
        mov rax, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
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
cmm_L_str:
        db 65,108,108,111,99,97,116,105,111,110,32,116,101,115,116,0
cmm_L_str_1:
        db 109,97,108,108,111,99,32,47,32,114,101,97,108,108,111,99,32,47,32,102,114,101,101,32,32,32,69,115,99,32,116,111,32,115,116,111,112,13,10,0
cmm_L_str_2:
        db 65,108,108,111,99,97,116,105,111,110,32,111,114,32,114,101,117,115,101,32,102,97,105,108,101,100,0
cmm_L_str_3:
        db 66,108,111,99,107,115,58,32,37,117,32,32,32,82,111,117,110,100,115,58,32,37,117,13,0
cmm_L_str_5:
        db 12,0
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
        db 27,91,48,109,0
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
cmm_L_str_8:
        db 37,0
cmm_L_str_9:
        db 40,110,117,108,108,41,0
cmm_L_str_10:
        db 45,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
_ZL9allocated:
        rb 4
        align 8
_ZL9con_state:
        rb 80
        align 16
_ZL8cmm_bins:
        rb 184
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
        align 16
_ZL6stacks:
        rb 184
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
