; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        call _ZL16cmm_load_consolei
        call _ZL8con_initiiiiPKc
        call _ZL13con_set_flagsj
        lea rdi, [cmm_L_str_1]
        push 12
        pop rsi
        call _ZL16con_write_stringPKcj
        call _ZL8con_exiti
        call _ZL11ExitProcessv
_ZL16cmm_load_consolei:
        push rbp
        mov rbp, rsp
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
        pop rbp
        ret
_ZL8con_initiiiiPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rax, qword[_ZL9con_state]
        test rax, rax
        je cmm_LBB2_2
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB2_2:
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
        je cmm_LBB2_31
        mov rax, 107374182480
        mov qword[_ZL9con_state+16], rax
        mov rax, 1288490188880
        mov qword[_ZL9con_state+8], rax
        mov rax, qword[_ZL8cmm_bins+96]
        test rax, rax
        je cmm_LBB2_5
        mov rcx, qword[rax]
        mov qword[_ZL8cmm_bins+96], rcx
        mov ebx, 640
        mov r14d, 400
        jmp cmm_LBB2_10
cmm_LBB2_5:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea rbx, [rdx + 65552]
        cmp rbx, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB2_6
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
        js cmm_LBB2_32
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB2_9
cmm_LBB2_6:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB2_9:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], 12
        mov qword[_ZZL16cmm_try_allocatemE4used], rbx
        mov ebx, dword[_ZL9con_state+16]
        mov r14d, dword[_ZL9con_state+20]
        shl ebx, 3
        shl r14d, 4
cmm_LBB2_10:
        mov qword[_ZL9con_state], rax
        mov eax, -65536
        lea ecx, [rbx + rax]
        cmp ecx, -65535
        jb cmm_LBB2_33
        add eax, r14d
        cmp eax, -65535
        jb cmm_LBB2_33
        mov eax, ebx
        mov edx, r14d
        mov rcx, rdx
        imul rcx, rax
        cmp rcx, 480000
        ja cmm_LBB2_33
        mov esi, dword[cmm_frame_pixels]
        cmp rcx, rsi
        ja cmm_LBB2_33
        cmp dword[frame_w], ebx
        jne cmm_LBB2_18
        cmp dword[frame_h], r14d
        jne cmm_LBB2_18
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB2_18
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB2_20
cmm_LBB2_18:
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
        js cmm_LBB2_33
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], ebx
        mov dword[frame_h], r14d
cmm_LBB2_20:
        lea rdx, [cmm_L_str]
        xor r15d, r15d
        push 13
        pop rdi
        push 35
        pop rsi
        push 5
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
cmm_LBB2_21:
        cmp esi, eax
        je cmm_LBB2_26
        mov rdi, rbx
        mov r8d, r15d
cmm_LBB2_23:
        sub rdi, 1
        jb cmm_LBB2_24
        mov r9d, r8d
        and dword[rdx + 4*r9], 0
        inc r8d
        jmp cmm_LBB2_23
cmm_LBB2_24:
        inc esi
        add r15d, ecx
        jmp cmm_LBB2_21
cmm_LBB2_26:
        and qword[_ZL9con_state+32], 0
        and qword[_ZL9con_state+40], 0
        and qword[_ZL9con_state+24], 0
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB2_27
        lea rdi, [cmm_L_str_3]
        push 1
        pop rsi
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZL8con_sendPKhj
cmm_LBB2_27:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB2_31
        mov r14d, dword[_ZL9con_state+12]
        xor ebx, ebx
        test r14d, r14d
        cmovle r14d, ebx
cmm_LBB2_29:
        cmp r14d, ebx
        je cmm_LBB2_30
        mov edi, ebx
        call _ZL13con_clear_rowi
        inc ebx
        jmp cmm_LBB2_29
cmm_LBB2_30:
        mov byte[_ZL9con_state+73], 1
cmm_LBB2_31:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB2_32:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
cmm_LBB2_33:
        call _ZL11ExitProcessv
_ZL13con_set_flagsj:
        mov eax, 512
        and eax, dword[_ZL9con_state+56]
        or eax, 31
        mov dword[_ZL9con_state+56], eax
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB3_4
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        lea rsi, [cmm_L__const__ZL13con_set_flagsj_seq]
        push 37
        pop rcx
        lea rdi, [rbp - 64]
        rep movsb
        lea rsi, [rbp - 55]
        xor edi, edi
        push 31
        pop r8
        lea r9, [_ZL11con_palette]
        push 16
        pop r10
        mov r11b, 100
        mov bl, 10
cmm_LBB3_2:
        cmp rdi, 2
        je cmm_LBB3_3
        lea ecx, [4*rdi]
        mov eax, r8d
        shr eax, cl
        and eax, 15
        mov r14d, dword[r9 + 4*rax]
        mov ecx, r10d
        xor r15d, r15d
cmm_LBB3_6:
        cmp r15, 3
        je cmm_LBB3_7
        mov eax, r14d
        shr eax, cl
        movzx edx, al
        mov eax, edx
        div r11b
        or al, 48
        mov byte[rsi + 4*r15 - 2], al
        mov eax, edx
        div bl
        movzx edx, ah
        movzx eax, al
        div bl
        movzx eax, ah
        or al, 48
        mov byte[rsi + 4*r15 - 1], al
        or dl, 48
        mov byte[rsi + 4*r15], dl
        inc r15
        add ecx, -8
        jmp cmm_LBB3_6
cmm_LBB3_7:
        inc rdi
        add rsi, 17
        jmp cmm_LBB3_2
cmm_LBB3_3:
        lea rdi, [rbp - 64]
        push 36
        pop rsi
        call _ZL8con_sendPKhj
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
cmm_LBB3_4:
        ret
_ZL16con_write_stringPKcj:
        test rdi, rdi
        je cmm_LBB4_6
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
        jne cmm_LBB4_15
        mov r15d, esi
        xor r12d, r12d
        lea r14, [rbp - 304]
        lea r13, [_ZL11con_unicode]
        xor esi, esi
cmm_LBB4_3:
        cmp r15, r12
        je cmm_LBB4_4
        mov cl, byte[rbx + r12]
        test cl, cl
        js cmm_LBB4_9
        lea eax, [rsi + 1]
        jmp cmm_LBB4_12
cmm_LBB4_9:
        movzx eax, cl
        and eax, 127
        movzx ecx, word[r13 + 2*rax]
        mov ax, 192
        cmp cx, 2048
        jb cmm_LBB4_11
        movzx eax, cx
        shr eax, 12
        or al, -32
        mov edx, esi
        inc esi
        mov byte[rbp + rdx - 304], al
        mov ax, 128
cmm_LBB4_11:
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
cmm_LBB4_12:
        mov edx, esi
        mov byte[rbp + rdx - 304], cl
        cmp eax, 254
        jb cmm_LBB4_14
        mov rdi, r14
        mov esi, eax
        call _ZL8con_sendPKhj
        xor eax, eax
cmm_LBB4_14:
        inc r12
        mov esi, eax
        jmp cmm_LBB4_3
cmm_LBB4_15:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB4_5
        mov eax, esi
        mov qword[rbp - 48], rax
        xor r13d, r13d
        lea r12, [cmm_L_str_4]
        push 1
        pop r15
cmm_LBB4_17:
        cmp r13, qword[rbp - 48]
        je cmm_LBB4_5
        movzx eax, byte[rbx + r13]
        mov r14d, dword[_ZL9con_state+56]
        bt r14d, 8
        jb cmm_LBB4_34
        cmp eax, 8
        je cmm_LBB4_25
        cmp eax, 9
        je cmm_LBB4_31
        cmp eax, 10
        je cmm_LBB4_24
        cmp eax, 13
        jne cmm_LBB4_34
        and dword[_ZL9con_state+24], 0
        jmp cmm_LBB4_36
cmm_LBB4_34:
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
        jne cmm_LBB4_36
        and dword[_ZL9con_state+24], 0
        inc r12d
        mov dword[_ZL9con_state+28], r12d
        jmp cmm_LBB4_36
cmm_LBB4_31:
        mov r14d, dword[_ZL9con_state+24]
        or r14d, -8
cmm_LBB4_32:
        test r14d, r14d
        je cmm_LBB4_37
        mov rdi, r12
        mov esi, r15d
        call _ZL16con_write_stringPKcj
        inc r14d
        jmp cmm_LBB4_32
cmm_LBB4_24:
        and dword[_ZL9con_state+24], 0
        inc dword[_ZL9con_state+28]
        jmp cmm_LBB4_36
cmm_LBB4_25:
        mov r12d, dword[_ZL9con_state+24]
        test r12d, r12d
        je cmm_LBB4_27
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        mov edi, dword[_ZL9con_state+28]
        jmp cmm_LBB4_30
cmm_LBB4_27:
        mov edi, dword[_ZL9con_state+28]
        test edi, edi
        je cmm_LBB4_28
        mov r12d, dword[_ZL9con_state+8]
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        dec edi
        mov dword[_ZL9con_state+28], edi
        jmp cmm_LBB4_30
cmm_LBB4_28:
        xor r12d, r12d
        xor edi, edi
cmm_LBB4_30:
        shl r14d, 8
        or r14d, 32
        call _ZL8con_linei
        movsxd rcx, r12d
        mov word[rax + 2*rcx], r14w
cmm_LBB4_36:
        call _ZL10con_followv
        lea r12, [cmm_L_str_4]
cmm_LBB4_37:
        inc r13
        jmp cmm_LBB4_17
cmm_LBB4_4:
        lea rdi, [rbp - 304]
        call _ZL8con_sendPKhj
cmm_LBB4_5:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB4_6:
        ret
_ZL8con_exiti:
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB5_1
        lea rdi, [cmm_L_str_5]
        push 4
        pop rsi
        jmp _ZL8con_sendPKhj
cmm_LBB5_1:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB5_56
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        and dword[_ZL9con_state+48], 0
        mov byte[_ZL9con_state+73], 1
        lea r13, [cmm_font8]
        push 15
        pop r14
        push -1
        pop r15
cmm_LBB5_3:
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB5_53
        mov ecx, dword[_ZL9con_state+52]
        test ecx, ecx
        jns cmm_LBB5_51
        cmp byte[_ZL9con_state+72], 0
        je cmm_LBB5_24
        push 63
        pop rbx
cmm_LBB5_7:
        push 14
        pop rdi
        xor esi, esi
        lea rdx, [rbp - 41]
        push 1
        pop rcx
        xor r8d, r8d
        call cmm_call
        cmp rax, 1
        jne cmm_LBB5_8
        mov ecx, dword[_ZL9con_state+64]
        movzx eax, byte[rbp - 41]
        test ecx, ecx
        je cmm_LBB5_20
        mov edx, eax
        and edx, -64
        cmp edx, 128
        jne cmm_LBB5_20
        mov edx, dword[_ZL9con_state+60]
        shl edx, 6
        and eax, 63
        or eax, edx
        mov dword[_ZL9con_state+60], eax
        dec ecx
        mov dword[_ZL9con_state+64], ecx
        jne cmm_LBB5_7
        jmp cmm_LBB5_13
cmm_LBB5_20:
        and dword[_ZL9con_state+64], 0
        test al, al
        jns cmm_LBB5_21
        lea ecx, [rax + 11]
        cmp cl, -51
        jb cmm_LBB5_17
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
        mov edx, ebx
        shr edx, cl
        mov dword[_ZL9con_state+64], ecx
        and edx, eax
        mov dword[_ZL9con_state+60], edx
        jmp cmm_LBB5_7
cmm_LBB5_24:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB5_29
        cmp byte[_ZL9con_state+73], 0
        je cmm_LBB5_29
        mov ecx, dword[_ZL9con_state+20]
        mov eax, dword[_ZL9con_state+36]
        mov qword[rbp - 80], rax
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
        mov qword[rbp - 112], rdx
        test ecx, ecx
        cmovle ecx, eax
        mov qword[rbp - 88], rcx
        xor ebx, ebx
cmm_LBB5_27:
        cmp rbx, qword[rbp - 88]
        je cmm_LBB5_28
        mov rax, qword[rbp - 80]
        lea r14d, [rax + rbx]
        mov edi, r14d
        call _ZL8con_linei
        mov rcx, qword[rbp - 72]
        lea rax, [rax + 2*rcx]
        mov qword[rbp - 104], rax
        mov qword[rbp - 96], rbx
        mov rcx, rbx
        shl rcx, 4
        xor r14d, dword[rbp - 48]
        mov dword[rbp - 56], r14d
        lea rdx, [frame]
        xor r10d, r10d
cmm_LBB5_33:
        cmp r10, qword[rbp - 112]
        je cmm_LBB5_34
        mov rax, qword[rbp - 104]
        movzx eax, word[rax + 2*r10]
        movzx edi, al
        shl edi, 4
        mov esi, eax
        shr esi, 6
        and esi, 60
        lea r8, [_ZL11con_palette]
        mov r12d, dword[rsi + r8]
        shr eax, 12
        mov r9d, dword[r8 + 4*rax]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 120], r10
        add eax, r10d
        xor eax, dword[rbp - 52]
        or eax, dword[rbp - 56]
        sete r10b
        xor r11d, r11d
cmm_LBB5_36:
        cmp r11, 16
        je cmm_LBB5_37
        mov eax, r11d
        or eax, ecx
        imul eax, dword[rbp - 60]
        cmp r11, r15
        setge r14b
        and r14b, r10b
        lea rax, [rdx + 4*rax]
        lea rbx, [rdi + r11]
        xor esi, esi
cmm_LBB5_39:
        cmp rsi, 8
        je cmm_LBB5_40
        mov r8d, r12d
        test r14b, r14b
        jne cmm_LBB5_43
        movzx r8d, byte[r13 + rbx]
        bt r8d, esi
        mov r8d, r12d
        cmovae r8d, r9d
cmm_LBB5_43:
        mov dword[rax + 4*rsi], r8d
        inc rsi
        jmp cmm_LBB5_39
cmm_LBB5_40:
        inc r11
        jmp cmm_LBB5_36
cmm_LBB5_37:
        mov r10, qword[rbp - 120]
        inc r10
        add rdx, 32
        jmp cmm_LBB5_33
cmm_LBB5_34:
        mov rbx, qword[rbp - 96]
        inc rbx
        jmp cmm_LBB5_27
cmm_LBB5_28:
        call cmm_present
        mov byte[_ZL9con_state+73], 0
        push 15
        pop r14
        push -1
        pop r15
cmm_LBB5_29:
        mov esi, 2073
        mov rdi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rbx, rax
        mov rax, -9223372036854775792
        test rbx, rax
        jne cmm_LBB5_9
        test rbx, rbx
        je cmm_LBB5_31
        bt ebx, 11
        jae cmm_LBB5_46
        mov byte[_ZL9con_state+73], 1
cmm_LBB5_46:
        test bl, 8
        je cmm_LBB5_48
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
cmm_LBB5_48:
        test bl, 1
        je cmm_LBB5_24
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx ecx, cl
        lea edx, [rcx - 128]
        cmp edx, -127
        jb cmm_LBB5_24
        movzx eax, al
        cmp ecx, 1
        push 27
        pop rdx
        cmove eax, edx
        cmp ecx, 28
        push 13
        pop rdx
        cmove eax, edx
        cmp ecx, 14
        push 8
        pop rdx
        cmove eax, edx
        shl ecx, 8
        or ecx, eax
        jmp cmm_LBB5_51
cmm_LBB5_8:
        push -1
        pop rcx
        cmp rax, -12
        je cmm_LBB5_51
cmm_LBB5_9:
        or byte[_ZL9con_state+57], 2
cmm_LBB5_31:
        push -1
        pop rax
        mov ecx, eax
cmm_LBB5_51:
        or dword[_ZL9con_state+52], -1
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        cmp cl, 27
        je cmm_LBB5_53
        movzx eax, cl
        cmp eax, 13
        jne cmm_LBB5_3
        jmp cmm_LBB5_53
cmm_LBB5_21:
        cmp eax, 10
        push 13
        pop rcx
        cmove eax, ecx
        mov ecx, eax
        jmp cmm_LBB5_51
cmm_LBB5_13:
        mov edi, dword[_ZL9con_state+68]
        cmp edi, 3
        sete sil
        cmp edx, 2048
        setb dl
        mov ecx, ebx
        cmp edi, 4
        je cmm_LBB5_51
        mov ecx, ebx
        and sil, dl
        jne cmm_LBB5_51
        mov ecx, 128
        xor edx, edx
cmm_LBB5_16:
        cmp rdx, 256
        je cmm_LBB5_17
        lea rsi, [_ZL11con_unicode]
        movzx esi, word[rdx + rsi]
        cmp eax, esi
        je cmm_LBB5_51
        inc ecx
        add rdx, 2
        jmp cmm_LBB5_16
cmm_LBB5_17:
        mov ecx, ebx
        jmp cmm_LBB5_51
cmm_LBB5_53:
        mov rax, qword[_ZL9con_state]
        test rax, rax
        je cmm_LBB5_55
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB5_55:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB5_56:
        and qword[_ZL9con_state], 0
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
cmm_LBB8_1:
        cmp rcx, rsi
        je cmm_LBB8_2
        mov word[rax + 2*rsi], dx
        inc rsi
        jmp cmm_LBB8_1
cmm_LBB8_2:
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
cmm_L_str:
        db 72,101,108,108,111,0
cmm_L_str_1:
        db 67,111,110,115,111,108,101,32,116,101,115,116,0
cmm_L_str_3:
        db 12,0
        align 16
cmm_L__const__ZL13con_set_flagsj_seq:
        db 27,91,51,56,59,50,59,48,48,48,59,48,48,48,59,48,48,48,59,52,56,59,50,59,48,48,48,59,48,48,48,59,48,48,48,109,0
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
cmm_L_str_4:
        db 32,0
cmm_L_str_5:
        db 27,91,48,109,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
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
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
