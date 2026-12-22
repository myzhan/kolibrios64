; Generated native x86-64 assembly.
        align 2, 0x90
_ZN4_rgb10DwordToRgbEj:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov byte[rdi], al
        mov byte[rdi + 1], ah
        shr eax, 16
        mov byte[rdi + 2], al
        pop rbp
        ret
        align 2, 0x90
_ZN4_rgb6SetRgbEjjj:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 2], sil
        mov byte[rdi + 1], dl
        mov byte[rdi], cl
        pop rbp
        ret
        align 2, 0x90
_ZN4_rgb10RgbToDwordEv:
        push rbp
        mov rbp, rsp
        movzx ecx, word[rdi + 1]
        shl ecx, 8
        movzx eax, byte[rdi]
        or eax, ecx
        pop rbp
        ret
_Z9MixColorsjjj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r8d, edx
        mov eax, edi
        mov r10d, edi
        shr r10d, 8
        shr edi, 16
        mov r9d, esi
        shr r9d, 8
        mov ecx, esi
        shr ecx, 16
        mov ebx, 255
        mov r14d, 255
        sub r14d, edx
        and eax, ebx
        imul eax, edx
        xor edx, edx
        div ebx
        mov r11d, eax
        and esi, ebx
        imul esi, r14d
        mov eax, esi
        xor edx, edx
        div ebx
        mov esi, eax
        add esi, r11d
        and r10d, ebx
        imul r10d, r8d
        mov eax, r10d
        xor edx, edx
        div ebx
        mov r10d, eax
        and r9d, ebx
        imul r9d, r14d
        mov eax, r9d
        xor edx, edx
        div ebx
        mov r9d, eax
        add r9d, r10d
        and r9d, ebx
        and edi, ebx
        imul edi, r8d
        mov eax, edi
        xor edx, edx
        div ebx
        mov edi, eax
        and ecx, ebx
        imul ecx, r14d
        mov eax, ecx
        xor edx, edx
        div ebx
        add eax, edi
        shl eax, 8
        movzx eax, ax
        or eax, r9d
        shl eax, 8
        and esi, ebx
        or esi, eax
        mov eax, esi
        pop rbx
        pop r14
        pop rbp
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rbx, [_ZL11cmm_buttons]
        push 13
        pop r12
        push 2
        pop r14
cmm_LBB4_1:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB4_2
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB4_13
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB4_13:
        xor eax, eax
        cmp dword[_ZL9cmm_count], 0
        setne al
        lea rsi, [rax + rax + 2065]
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB4_56
        mov r13, rax
        test r13b, 16
        jne cmm_LBB4_56
        bt r13d, 11
        jb cmm_LBB4_3
        test r13b, 2
        je cmm_LBB4_30
        push 3
        pop rdi
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB4_18
cmm_LBB4_30:
        test r13b, 1
        je cmm_LBB4_1
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        mov edx, eax
        test al, al
        je cmm_LBB4_32
cmm_LBB4_53:
        movzx esi, cl
        bt rax, 56
        setae al
        cmp esi, 28
        setne cl
        cmp esi, 53
        setne sil
        or sil, al
        cmp sil, 1
        jne cmm_LBB4_1
        or al, cl
        je cmm_LBB4_1
        cmp dl, 27
        jne cmm_LBB4_1
        jmp cmm_LBB4_56
cmm_LBB4_2:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        mov rdi, r12
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB4_3:
        mov rdi, r12
        push 120
        pop rsi
        lea rdx, [_ZL2sc]
        push 40
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov rdi, r12
        push 9
        pop r15
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        movzx eax, ax
        add eax, -423
        cdq
        idiv r14d
        mov r13d, eax
        mov rdi, r12
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r15, rax
        shr r15d, 16
        call cmm_workarea
        shr rax, 32
        sub r15d, eax
        add r15d, -290
        mov eax, r15d
        cdq
        idiv r14d
        cmp dword[cmm_frame_pixels], 122669
        jbe cmm_LBB4_56
        mov r15d, eax
        cmp dword[frame_w], 423
        jne cmm_LBB4_8
        cmp dword[frame_h], 290
        jne cmm_LBB4_8
        cmp dword[_ZL8cmm_left], r13d
        jne cmm_LBB4_8
        cmp dword[_ZL7cmm_top], r15d
        je cmm_LBB4_10
cmm_LBB4_8:
        movzx eax, r13w
        mov ecx, r15d
        shl ecx, 16
        or ecx, eax
        mov edx, 19005863
        mov rdi, r12
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB4_56
        mov dword[_ZL8cmm_left], r13d
        mov dword[_ZL7cmm_top], r15d
        mov dword[frame_w], 423
        mov dword[frame_h], 290
cmm_LBB4_10:
        mov rdi, r12
        push 35
        pop rsi
        lea rdx, [cmm_L_str]
        push 18
        pop rcx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 423
        mov ecx, 290
        mov r8d, 14737379
        call _ZL7DrawBariiiij
        call _ZL8PutImageiiiim
        mov edx, dword[_ZL2sc+24]
        mov ecx, dword[_ZL2sc+28]
        push 20
        pop rdi
        push 10
        pop rsi
        lea r8, [cmm_L_str_1]
        call _ZL14DrawCaptButtoniiiijjjPKc
        mov edx, dword[_ZL2sc+24]
        mov ecx, dword[_ZL2sc+28]
        push 60
        pop rdi
        push 11
        pop rsi
        lea r8, [cmm_L_str_2]
        call _ZL14DrawCaptButtoniiiijjjPKc
        mov edx, dword[_ZL2sc+24]
        mov ecx, dword[_ZL2sc+28]
        push 100
        pop rdi
        push 12
        pop rsi
        lea r8, [cmm_L_str_3]
        call _ZL14DrawCaptButtoniiiijjjPKc
        jmp cmm_LBB4_1
cmm_LBB4_18:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[_ZL9cmm_count]
        imul rdx, rdx, 20
cmm_LBB4_19:
        test rdx, rdx
        je cmm_LBB4_30
        mov esi, ecx
        sub esi, dword[rdx + rbx - 20]
        cmp esi, dword[rdx + rbx - 12]
        jae cmm_LBB4_22
        mov esi, eax
        sub esi, dword[rdx + rbx - 16]
        cmp esi, dword[rdx + rbx - 8]
        jb cmm_LBB4_23
cmm_LBB4_22:
        add rdx, -20
        jmp cmm_LBB4_19
cmm_LBB4_32:
        cmp cl, 71
        je cmm_LBB4_46
        movzx edx, cl
        cmp edx, 72
        je cmm_LBB4_44
        cmp edx, 73
        je cmm_LBB4_48
        cmp edx, 75
        je cmm_LBB4_36
        cmp edx, 83
        je cmm_LBB4_50
        cmp edx, 79
        je cmm_LBB4_47
        cmp edx, 80
        je cmm_LBB4_45
        cmp edx, 81
        je cmm_LBB4_49
        cmp edx, 82
        je cmm_LBB4_51
        cmp edx, 77
        jne cmm_LBB4_52
        mov dl, -77
        jmp cmm_LBB4_53
cmm_LBB4_23:
        movzx eax, word[rdx + rbx - 4]
        cmp eax, 10
        je cmm_LBB4_27
        cmp eax, 11
        je cmm_LBB4_28
        cmp eax, 12
        je cmm_LBB4_29
        cmp eax, 1
        jne cmm_LBB4_1
        jmp cmm_LBB4_56
cmm_LBB4_29:
        lea rdi, [image]
        mov esi, 256
        mov edx, 256
        call _Z18EventSetBackgroundmjj
        jmp cmm_LBB4_1
cmm_LBB4_27:
        call _Z10EventDraw1v
        jmp cmm_LBB4_1
cmm_LBB4_28:
        call _Z10EventDraw2v
        jmp cmm_LBB4_1
cmm_LBB4_45:
        mov dl, -79
        jmp cmm_LBB4_53
cmm_LBB4_44:
        mov dl, -78
        jmp cmm_LBB4_53
cmm_LBB4_51:
        mov dl, -71
        jmp cmm_LBB4_53
cmm_LBB4_49:
        mov dl, -73
        jmp cmm_LBB4_53
cmm_LBB4_36:
        mov dl, -80
        jmp cmm_LBB4_53
cmm_LBB4_52:
        xor edx, edx
        jmp cmm_LBB4_53
cmm_LBB4_47:
        mov dl, -75
        jmp cmm_LBB4_53
cmm_LBB4_50:
        mov dl, -74
        jmp cmm_LBB4_53
cmm_LBB4_46:
        mov dl, -76
        jmp cmm_LBB4_53
cmm_LBB4_48:
        mov dl, -72
        jmp cmm_LBB4_53
cmm_LBB4_56:
        call _ZL11ExitProcessv
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_Z10EventDraw1v:
        push rbp
        mov rbp, rsp
        lea rax, [image+2]
        xor ecx, ecx
cmm_LBB6_1:
        cmp rcx, 256
        je cmm_LBB6_6
        mov rdx, rax
        xor esi, esi
cmm_LBB6_3:
        cmp rsi, 256
        je cmm_LBB6_5
        mov byte[rdx - 2], sil
        and word[rdx - 1], 0
        inc rsi
        add rdx, 768
        jmp cmm_LBB6_3
cmm_LBB6_5:
        inc rcx
        add rax, 3
        jmp cmm_LBB6_1
cmm_LBB6_6:
        pop rbp
        jmp _ZL8PutImageiiiim
_Z10EventDraw2v:
        push rbp
        mov rbp, rsp
        lea rax, [image+2]
        xor ecx, ecx
cmm_LBB7_1:
        cmp rcx, 256
        je cmm_LBB7_6
        mov rdx, rax
        xor esi, esi
cmm_LBB7_3:
        cmp rsi, 256
        je cmm_LBB7_5
        mov byte[rdx], cl
        mov byte[rdx - 1], sil
        mov byte[rdx - 2], 0
        inc rsi
        add rdx, 768
        jmp cmm_LBB7_3
cmm_LBB7_5:
        inc rcx
        add rax, 3
        jmp cmm_LBB7_1
cmm_LBB7_6:
        pop rbp
        jmp _ZL8PutImageiiiim
_Z18EventSetBackgroundmjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, edx
        mov r15d, esi
        mov rbx, rdi
        mov rax, qword[_ZL6cmm_bg.0]
        test rax, rax
        je cmm_LBB8_2
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB8_2:
        and qword[_ZL6cmm_bg.0], 0
        mov byte[_ZL6cmm_bg.5], 1
        mov edi, r15d
        mov esi, r14d
        call _ZL11cmm_bg_sizejj
        mov ecx, r15d
        imul ecx, r14d
        lea edi, [rcx + 2*rcx]
        mov dl, 1
        xor ecx, ecx
        mov r12d, edi
        test al, al
        je cmm_LBB8_19
        push 16
        pop rax
        lea rsi, [_ZL8cmm_bins]
        xor r13d, r13d
cmm_LBB8_4:
        cmp rax, r12
        jae cmm_LBB8_7
        cmp r13d, 22
        je cmm_LBB8_19
        inc r13d
        add rax, rax
        add rsi, 8
        jmp cmm_LBB8_4
cmm_LBB8_7:
        mov rcx, qword[rsi]
        test rcx, rcx
        je cmm_LBB8_9
        mov rax, qword[rcx]
        mov qword[rsi], rax
        jmp cmm_LBB8_14
cmm_LBB8_9:
        mov rcx, qword[_ZZL16cmm_try_allocatemE4used]
        lea rdx, [rax + rcx]
        add rdx, 16
        cmp rdx, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB8_10
        mov dword[rbp - 44], edi
        mov qword[rbp - 56], rdx
        add rdx, 65535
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
        js cmm_LBB8_18
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rcx, qword[_ZZL16cmm_try_allocatemE4used]
        mov edi, dword[rbp - 44]
        mov rdx, qword[rbp - 56]
        jmp cmm_LBB8_13
cmm_LBB8_10:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB8_13:
        add rcx, rax
        add rcx, 16
        mov dword[rcx - 16], r13d
        mov qword[_ZZL16cmm_try_allocatemE4used], rdx
cmm_LBB8_14:
        xor eax, eax
cmm_LBB8_15:
        cmp r12, rax
        je cmm_LBB8_16
        mov byte[rcx + rax], 0
        inc rax
        jmp cmm_LBB8_15
cmm_LBB8_16:
        mov qword[_ZL6cmm_bg.0], rcx
        mov dword[_ZL6cmm_bg.1], r15d
        mov dword[_ZL6cmm_bg.2], r14d
        mov dword[_ZL6cmm_bg.3], edi
        mov byte[_ZL6cmm_bg.5], 0
        xor edx, edx
cmm_LBB8_19:
        test rbx, rbx
        je cmm_LBB8_23
        test dl, 1
        jne cmm_LBB8_23
        test rcx, rcx
        je cmm_LBB8_23
        cmp edi, dword[_ZL6cmm_bg.3]
        ja cmm_LBB8_23
        cmp rcx, rbx
        jbe cmm_LBB8_25
        mov rax, r12
cmm_LBB8_29:
        sub rax, 1
        jb cmm_LBB8_31
        mov dl, byte[rbx + r12 - 1]
        mov byte[rcx + r12 - 1], dl
        mov r12, rax
        jmp cmm_LBB8_29
cmm_LBB8_23:
        mov byte[_ZL6cmm_bg.5], 1
        jmp cmm_LBB8_34
cmm_LBB8_25:
        xor eax, eax
cmm_LBB8_26:
        cmp r12, rax
        je cmm_LBB8_31
        mov dl, byte[rbx + rax]
        mov byte[rcx + rax], dl
        inc rax
        jmp cmm_LBB8_26
cmm_LBB8_31:
        cmp byte[_ZL6cmm_bg.5], 0
        jne cmm_LBB8_34
        mov rbx, qword[_ZL6cmm_bg.0]
        test rbx, rbx
        je cmm_LBB8_34
        mov r15d, dword[_ZL6cmm_bg.1]
        mov r14d, dword[_ZL6cmm_bg.2]
        mov edi, r15d
        mov esi, r14d
        call _ZL11cmm_bg_sizejj
        test al, al
        je cmm_LBB8_34
        shl r14d, 16
        or r14d, r15d
        push 13
        pop rdi
        push 34
        pop rsi
        mov r8d, 515
        mov rdx, rbx
        mov rcx, r14
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp cmm_call
cmm_LBB8_34:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB8_18:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        mov dl, byte[_ZL6cmm_bg.5]
        mov rcx, qword[_ZL6cmm_bg.0]
        mov edi, dword[rbp - 44]
        jmp cmm_LBB8_19
_ZL8PutImageiiiim:
        mov eax, dword[frame_w]
        test eax, eax
        setle cl
        mov edx, dword[frame_h]
        test edx, edx
        setle sil
        or sil, cl
        jne cmm_LBB9_4
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        mov ecx, 256
        cmp eax, ecx
        mov esi, 256
        cmovb esi, eax
        cmp edx, ecx
        cmovb ecx, edx
        lea rdx, [rsi + 2*rsi]
        xor esi, esi
        lea rdi, [image]
        lea r8, [frame]
        xor r9d, r9d
cmm_LBB9_2:
        cmp r9, rcx
        je cmm_LBB9_3
        imul r10, r9, 768
        add r10, rdi
        add r10, 2
        xor r11d, r11d
        mov ebx, esi
cmm_LBB9_6:
        cmp rdx, r11
        je cmm_LBB9_7
        movzx r14d, word[r10 + r11 - 2]
        movzx r15d, byte[r10 + r11]
        shl r15d, 16
        or r15d, r14d
        mov r14d, ebx
        mov dword[r8 + 4*r14], r15d
        inc ebx
        add r11, 3
        jmp cmm_LBB9_6
cmm_LBB9_7:
        inc r9
        add esi, eax
        jmp cmm_LBB9_2
cmm_LBB9_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop r14
        pop r15
        pop rbp
cmm_LBB9_4:
        ret
_ZL14DrawCaptButtoniiiijjjPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, r8
        mov r13d, ecx
        mov r12d, edx
        mov r15d, edi
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB10_1:
        cmp rax, rcx
        je cmm_LBB10_4
        cmp dword[rdx], esi
        je cmm_LBB10_5
        inc rcx
        add rdx, 20
        jmp cmm_LBB10_1
cmm_LBB10_4:
        mov ecx, eax
cmm_LBB10_5:
        cmp ecx, 512
        je cmm_LBB10_9
        mov dword[rbp - 44], r13d
        cmp ecx, eax
        jne cmm_LBB10_8
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB10_8:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov dword[rax + rcx], 280
        mov dword[rax + rcx + 4], r15d
        mov rdx, 128849018990
        mov qword[rax + rcx + 8], rdx
        mov dword[rax + rcx + 16], esi
        push 110
        pop r14
        push 30
        pop rcx
        mov edi, 280
        mov esi, r15d
        mov edx, r14d
        mov r8d, r12d
        call _ZL7DrawBariiiij
        push 1
        pop r13
        mov edi, 280
        mov esi, r15d
        mov edx, r14d
        mov ecx, r13d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea r14d, [r15 + 1]
        push 28
        pop rcx
        mov edi, 280
        mov esi, r14d
        mov edx, r13d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        push 29
        pop rcx
        mov edi, 389
        mov esi, r14d
        mov edx, r13d
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        lea esi, [r15 + 29]
        push 109
        pop rdx
        mov edi, 280
        mov ecx, r13d
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        mov r13d, dword[rbp - 44]
cmm_LBB10_9:
        test rbx, rbx
        je cmm_LBB10_10
        xor eax, eax
        push 118
        pop rdi
cmm_LBB10_12:
        mov ecx, eax
        inc eax
        add edi, -8
        cmp byte[rbx + rcx], 0
        jne cmm_LBB10_12
        sar edi, 1
        jmp cmm_LBB10_14
cmm_LBB10_10:
        push 55
        pop rdi
cmm_LBB10_14:
        mov si, 255
        xor r8d, r8d
        xor ecx, ecx
cmm_LBB10_15:
        cmp ecx, 24
        jae cmm_LBB10_17
        mov eax, r12d
        shr eax, cl
        movzx eax, al
        imul eax, eax, 230
        xor edx, edx
        div si
        movzx eax, ax
        shl eax, cl
        or r8d, eax
        add ecx, 8
        jmp cmm_LBB10_15
cmm_LBB10_17:
        lea r14d, [r15 + 9]
        lea r12d, [rdi + 281]
        add edi, 282
        add r15d, 10
        mov esi, r15d
        mov edx, r8d
        mov rcx, rbx
        call _ZL9WriteTextiiijPKc
        mov edi, r12d
        mov esi, r14d
        mov edx, r13d
        mov rcx, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_ZL7DrawBariiiij:
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rax, edi
        mov edx, edx
        add rdx, rax
        movsxd rdi, esi
        mov ecx, ecx
        add rcx, rdi
        xor esi, esi
        test eax, eax
        cmovle eax, esi
        test edi, edi
        cmovg esi, edi
        mov edi, dword[frame_w]
        movsxd r9, dword[frame_h]
        cmp rcx, r9
        cmovge rcx, r9
        movsxd r9, edi
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, esi
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB11_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB11_5
        jmp cmm_LBB11_2
cmm_LBB11_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB11_2:
        cmp r11, rdx
        jl cmm_LBB11_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB11_1
cmm_LBB11_5:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
        ret
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 52], edx
        test rcx, rcx
        setne r8b
        mov qword[rbp - 64], rsi
        cmp esi, dword[frame_h]
        setl dl
        mov eax, dword[frame_w]
        cmp edi, eax
        setl sil
        and sil, dl
        and sil, r8b
        cmp sil, 1
        jne cmm_LBB12_12
        mov r12d, edi
        push 1
        pop r13
cmm_LBB12_2:
        movzx edx, byte[rcx]
        mov qword[rbp - 48], rdx
        test rdx, rdx
        je cmm_LBB12_12
        cmp r12d, eax
        jge cmm_LBB12_12
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 48], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB12_5:
        cmp rdx, 16
        je cmm_LBB12_13
        mov rax, qword[rbp - 48]
        add rax, rdx
        lea rcx, [cmm_font8]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 80], rdx
        lea ebx, [rax + rdx]
        xor r14d, r14d
cmm_LBB12_7:
        cmp r14d, 8
        je cmm_LBB12_8
        bt r15d, r14d
        jae cmm_LBB12_11
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 52]
        call _ZL7DrawBariiiij
cmm_LBB12_11:
        inc r14d
        jmp cmm_LBB12_7
cmm_LBB12_8:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 72]
        jmp cmm_LBB12_5
cmm_LBB12_13:
        inc rcx
        add r12d, 8
        mov eax, dword[frame_w]
        jmp cmm_LBB12_2
cmm_LBB12_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL11cmm_bg_sizejj:
        push rbp
        mov rbp, rsp
        test edi, edi
        sete al
        test esi, esi
        sete cl
        or cl, al
        jne cmm_LBB13_1
        cmp edi, 1025
        setb cl
        cmp esi, 769
        setb dl
        mov al, 1
        test cl, dl
        jne cmm_LBB13_4
        cmp edi, 4097
        setb cl
        cmp esi, 17
        setb al
        and al, cl
        jmp cmm_LBB13_4
cmm_LBB13_1:
        xor eax, eax
cmm_LBB13_4:
        pop rbp
        ret
cmm_L_str:
        db 82,97,105,110,98,111,119,32,40,114,103,98,32,116,101,115,116,41,0
cmm_L_str_1:
        db 68,114,97,119,32,49,0
cmm_L_str_2:
        db 68,114,97,119,32,50,0
cmm_L_str_3:
        db 66,97,99,107,103,114,111,117,110,100,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
rgb:
        rb 3
        align 16
image:
        rb 196608
        align 4
_ZL2sc:
        rb 40
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL9cmm_dirty:
        rb 1
        align 4
_ZL9cmm_count:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
        align 8
_ZL6cmm_bg.0:
        rb 8
        align 8
_ZL6cmm_bg.1:
        rb 4
        align 4
_ZL6cmm_bg.2:
        rb 4
        align 8
_ZL6cmm_bg.3:
        rb 4
        align 8
_ZL6cmm_bg.5:
        rb 1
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
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
