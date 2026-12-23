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
_Z7str2colmj:
        push rbp
        mov rbp, rsp
        push 5
        pop rax
cmm_LBB4_1:
        test eax, eax
        js cmm_LBB4_2
        mov ecx, esi
        and ecx, 15
        lea edx, [rcx + 48]
        lea r8d, [rcx + 55]
        cmp ecx, 10
        movzx ecx, r8b
        movzx edx, dl
        cmovae edx, ecx
        mov ecx, eax
        mov byte[rdi + rcx], dl
        shr esi, 4
        dec eax
        jmp cmm_LBB4_1
cmm_LBB4_2:
        mov byte[rdi + 6], 0
        pop rbp
        ret
_Z7rgb2strmi:
        push rbp
        mov rbp, rsp
        push 100
        pop rcx
        mov eax, esi
        cdq
        idiv ecx
        add al, 48
        mov byte[rdi], al
        push 10
        pop r8
        mov eax, esi
        cdq
        idiv r8d
        mov ecx, edx
        cdq
        idiv r8d
        add dl, 48
        mov byte[rdi + 1], dl
        add cl, 48
        mov byte[rdi + 2], cl
        pop rbp
        ret
_Z24EventUpdateWindowContentv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        movsxd rax, dword[selected]
        lea rcx, [pixels]
        mov esi, 16777215
        and esi, dword[rcx + 4*rax]
        mov dword[picked_color], esi
        lea rbx, [picked_color_string]
        mov rdi, rbx
        call _Z7str2colmj
        mov eax, dword[picked_color]
        mov byte[rgb], al
        mov byte[rgb+1], ah
        shr eax, 16
        mov byte[rgb+2], al
        movzx esi, al
        lea r14, [picked_rgb_string]
        mov rdi, r14
        call _Z7rgb2strmi
        movzx esi, byte[rgb+1]
        lea rdi, [picked_rgb_string+4]
        call _Z7rgb2strmi
        movzx esi, byte[rgb]
        lea rdi, [picked_rgb_string+8]
        call _Z7rgb2strmi
        mov al, 44
        mov byte[picked_rgb_string+7], al
        mov byte[picked_rgb_string+3], al
        mov byte[picked_rgb_string+11], 0
        mov r8d, dword[picked_color]
        push 42
        pop rdi
        push 14
        pop r15
        push 64
        pop rdx
        push 20
        pop rcx
        mov esi, r15d
        call _ZL7DrawBariiiij
        cmp dword[copied], 3
        lea r13, [cmm_L_str]
        cmove rbx, r13
        push 34
        pop r12
        push 48
        pop rsi
        mov edi, r12d
        mov rdx, rbx
        call _ZL9WriteTextiiijPKc
        cmp dword[copied], 4
        cmove r15d, r12d
        cmove r14, r13
        push 80
        pop rsi
        mov edi, r15d
        mov rdx, r14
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
cmm_LBB7_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB7_5
        jmp cmm_LBB7_2
cmm_LBB7_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB7_2:
        cmp r11, rdx
        jl cmm_LBB7_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB7_1
cmm_LBB7_5:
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
        test rdx, rdx
        setne cl
        mov qword[rbp - 56], rsi
        cmp esi, dword[frame_h]
        mov r15d, edi
        setl dil
        mov eax, dword[frame_w]
        cmp r15d, eax
        setl sil
        and sil, dil
        and sil, cl
        cmp sil, 1
        jne cmm_LBB8_12
        push 1
        pop r12
cmm_LBB8_2:
        movzx ecx, byte[rdx]
        mov qword[rbp - 48], rcx
        test rcx, rcx
        je cmm_LBB8_12
        cmp r15d, eax
        jge cmm_LBB8_12
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 48], rax
        xor esi, esi
        mov qword[rbp - 64], rdx
cmm_LBB8_5:
        cmp rsi, 16
        je cmm_LBB8_13
        mov rax, qword[rbp - 48]
        add rax, rsi
        lea rcx, [cmm_font8]
        movzx ebx, byte[rcx + rax]
        mov rax, qword[rbp - 56]
        mov qword[rbp - 72], rsi
        lea r13d, [rax + rsi]
        xor r14d, r14d
cmm_LBB8_7:
        cmp r14d, 8
        je cmm_LBB8_8
        bt ebx, r14d
        jae cmm_LBB8_11
        lea edi, [r15 + r14]
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        xor r8d, r8d
        call _ZL7DrawBariiiij
cmm_LBB8_11:
        inc r14d
        jmp cmm_LBB8_7
cmm_LBB8_8:
        mov rsi, qword[rbp - 72]
        inc rsi
        mov rdx, qword[rbp - 64]
        jmp cmm_LBB8_5
cmm_LBB8_13:
        inc rdx
        add r15d, 8
        mov eax, dword[frame_w]
        jmp cmm_LBB8_2
cmm_LBB8_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        cmp dword[cmm_frame_pixels], 24751
        jbe cmm_LBB9_23
        cmp dword[frame_w], 221
        jne cmm_LBB9_5
        cmp dword[frame_h], 112
        jne cmm_LBB9_5
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB9_5
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB9_7
cmm_LBB9_5:
        movzx r8d, byte[_ZL9cmm_layer]
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 7340253
        mov ecx, 6553700
        call cmm_call
        test rax, rax
        js cmm_LBB9_23
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], 221
        mov dword[frame_h], 112
cmm_LBB9_7:
        lea rdx, [cmm_L_str_1]
        push 13
        pop rdi
        push 35
        pop rsi
        push 5
        pop rcx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        push 112
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 221
        mov r8d, 14538703
        call _ZL7DrawBariiiij
        push 8
        pop rdi
        push 12
        pop rsi
        push 24
        pop rcx
        mov edx, ecx
        mov r8d, 9341311
        call _ZL7DrawBariiiij
        cmp byte[pick_active], 0
        mov eax, 12705279
        mov r8d, 16777215
        cmovne r8d, eax
        push 9
        pop rdi
        push 13
        pop rsi
        push 22
        pop rcx
        mov edx, ecx
        call _ZL7DrawBariiiij
        mov esi, dword[frame_w]
        mov di, 11
        lea r8, [pipet_icon]
        mov r9d, dword[frame_h]
        mov r10w, 18
        lea r11, [frame]
        xor ecx, ecx
cmm_LBB9_8:
        mov eax, ecx
        xor edx, edx
        div r10w
        cmp rcx, 324
        je cmm_LBB9_9
        mov ebx, dword[r8]
        cmp ebx, 16777215
        ja cmm_LBB9_18
        imul eax, eax, 18
        mov edx, edi
        sub edx, eax
        movzx r14d, dx
        mov eax, ecx
        xor edx, edx
        div r10w
        cmp esi, r14d
        jbe cmm_LBB9_18
        add eax, 15
        movzx eax, ax
        cmp r9d, eax
        jbe cmm_LBB9_18
        imul eax, esi
        lea rax, [r11 + 4*rax]
        mov dword[rax + 4*r14], ebx
        mov byte[_ZL9cmm_dirty], 1
cmm_LBB9_18:
        inc rcx
        inc edi
        add r8, 4
        jmp cmm_LBB9_8
cmm_LBB9_9:
        push 8
        pop rdi
        push 12
        pop r15
        push 24
        pop rbx
        push 2
        pop r8
        mov esi, r15d
        mov edx, ebx
        mov ecx, ebx
        call _ZL18DefineHiddenButtoniiiij
        push 40
        pop rdi
        push 68
        pop rdx
        mov esi, r15d
        mov ecx, ebx
        mov r8d, 9341311
        call _ZL7DrawBariiiij
        xor ebx, ebx
        push 45
        pop r15
        push 8
        pop r14
        push 24
        pop r12
cmm_LBB9_10:
        cmp r15d, 109
        je cmm_LBB9_11
        lea r13d, [r15 - 1]
        mov edi, r14d
        mov esi, r13d
        push 100
        pop rdx
        mov ecx, r12d
        mov r8d, 9341311
        call _ZL7DrawBariiiij
        push 9
        pop rdi
        mov esi, r15d
        push 98
        pop rdx
        push 22
        pop rcx
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea r8d, [rbx + 3]
        mov edi, r14d
        mov esi, r13d
        push 100
        pop rdx
        mov ecx, r12d
        call _ZL18DefineHiddenButtoniiiij
        inc ebx
        add r15d, 32
        jmp cmm_LBB9_10
cmm_LBB9_11:
        push 116
        pop rdi
        push 12
        pop r15
        push 88
        pop rcx
        mov esi, r15d
        mov edx, ecx
        mov r8d, 9341311
        call _ZL7DrawBariiiij
        lea r12, [pixels]
        xor ecx, ecx
        mov dl, 7
        xor ebx, ebx
cmm_LBB9_12:
        movzx eax, bl
        div dl
        cmp rbx, 49
        je cmm_LBB9_13
        movzx eax, al
        imul eax, eax, 84
        mov qword[rbp - 64], rcx
        sub cl, al
        movzx eax, cl
        mov qword[rbp - 56], rax
        lea edi, [rax + 118]
        movzx eax, bl
        div dl
        movzx eax, al
        imul eax, eax, 12
        movzx r14d, al
        lea r13d, [r14 + 14]
        mov r8d, dword[r12]
        mov dword[rbp - 44], edi
        mov esi, r13d
        mov edx, r15d
        mov ecx, r15d
        call _ZL7DrawBariiiij
        mov eax, dword[selected]
        cmp rbx, rax
        jne cmm_LBB9_22
        mov edi, dword[rbp - 44]
        mov esi, r13d
        mov edx, r15d
        mov ecx, r15d
        mov r8d, 16711680
        call _ZL7DrawBariiiij
        mov rdi, qword[rbp - 56]
        add edi, 120
        add r14d, 16
        mov r8d, dword[r12]
        mov esi, r14d
        push 8
        pop rcx
        mov edx, ecx
        call _ZL7DrawBariiiij
cmm_LBB9_22:
        lea r8d, [rbx + 10]
        mov edi, dword[rbp - 44]
        mov esi, r13d
        mov edx, r15d
        mov ecx, r15d
        call _ZL18DefineHiddenButtoniiiij
        inc rbx
        mov rcx, qword[rbp - 64]
        add cl, 12
        add r12, 4
        mov dl, 7
        jmp cmm_LBB9_12
cmm_LBB9_13:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z24EventUpdateWindowContentv
cmm_LBB9_23:
        call _ZL11ExitProcessv
_ZL18DefineHiddenButtoniiiij:
        mov eax, dword[_ZL9cmm_count]
        test r8d, r8d
        js cmm_LBB10_1
        push rbp
        mov rbp, rsp
        or r8d, 1073741824
        lea r10, [_ZL11cmm_buttons+16]
        xor r9d, r9d
cmm_LBB10_7:
        cmp rax, r9
        je cmm_LBB10_10
        cmp dword[r10], r8d
        je cmm_LBB10_11
        inc r9
        add r10, 20
        jmp cmm_LBB10_7
cmm_LBB10_1:
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB10_2:
        cmp rax, rcx
        je cmm_LBB10_16
        mov edi, dword[rcx + rdx + 16]
        xor edi, r8d
        test edi, 16777215
        je cmm_LBB10_5
        lea rdi, [rdx + rcx]
        mov r9d, esi
        inc esi
        imul r9, r9, 20
        mov r10d, dword[rdi + 16]
        mov dword[r9 + rdx + 16], r10d
        mov r10, qword[rdi]
        mov rdi, qword[rdi + 8]
        mov qword[r9 + rdx + 8], rdi
        mov qword[r9 + rdx], r10
cmm_LBB10_5:
        add rcx, 20
        jmp cmm_LBB10_2
cmm_LBB10_16:
        mov dword[_ZL9cmm_count], esi
        ret
cmm_LBB10_10:
        mov r9d, eax
cmm_LBB10_11:
        cmp r9d, 512
        je cmm_LBB10_15
        cmp r9d, eax
        jne cmm_LBB10_14
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB10_14:
        mov eax, r9d
        imul rax, rax, 20
        lea r9, [_ZL11cmm_buttons]
        mov dword[rax + r9], edi
        mov dword[rax + r9 + 4], esi
        mov dword[rax + r9 + 8], edx
        mov dword[rax + r9 + 12], ecx
        mov dword[rax + r9 + 16], r8d
cmm_LBB10_15:
        pop rbp
        ret
_Z17EventActivatePickv:
        push rbp
        mov rbp, rsp
        or qword[press_token], -1
        mov byte[pick_active], 1
        mov dword[selected], 24
        and dword[copied], 0
        pop rbp
        ret
_Z13sample_screenv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, qword[press_token]
        lea rsi, [press_token]
        lea rbx, [sample]
        push 7
        pop rdx
        mov rdi, rbx
        call cmm_screen_pick
        cmp rax, 196
        jne cmm_LBB12_1
        cmp r14, -1
        je cmm_LBB12_5
        cmp r14, qword[press_token]
        je cmm_LBB12_5
        mov byte[pick_active], 0
        mov al, 1
        jmp cmm_LBB12_7
cmm_LBB12_1:
        xor eax, eax
cmm_LBB12_2:
        and al, 1
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB12_5:
        mov al, byte[pick_active]
        xor al, 1
cmm_LBB12_7:
        xor ecx, ecx
        lea rdx, [pixels]
        push 1
        pop rsi
cmm_LBB12_8:
        cmp rcx, 196
        je cmm_LBB12_2
        mov edi, dword[rcx + rbx]
        cmp edi, dword[rcx + rdx]
        movzx eax, al
        cmovne eax, esi
        mov dword[rcx + rdx], edi
        add rcx, 4
        jmp cmm_LBB12_8
_Z6actioni:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp edi, 2
        je cmm_LBB13_3
        mov ebx, edi
        cmp edi, 1
        je cmm_LBB13_2
        lea eax, [rbx - 3]
        cmp eax, 1
        ja cmm_LBB13_10
        cmp ebx, 3
        lea rax, [picked_color_string]
        lea rdx, [picked_rgb_string]
        cmove rdx, rax
        cmp byte[rdx], 0
        je cmm_LBB13_14
        xor eax, eax
cmm_LBB13_7:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne cmm_LBB13_7
        push 13
        pop rdi
        push 1
        pop r8
        mov esi, 131
        call cmm_call
        test rax, rax
        jne cmm_LBB13_14
        mov dword[copied], ebx
        call cmm_ticks
        add rax, 50
        mov qword[copy_until], rax
        jmp cmm_LBB13_13
cmm_LBB13_3:
        or qword[press_token], -1
        mov byte[pick_active], 1
        mov dword[selected], 24
cmm_LBB13_12:
        and dword[copied], 0
cmm_LBB13_13:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z11draw_windowv
cmm_LBB13_10:
        add ebx, -10
        cmp ebx, 48
        ja cmm_LBB13_14
        mov dword[selected], ebx
        mov byte[pick_active], 0
        jmp cmm_LBB13_12
cmm_LBB13_14:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB13_2:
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
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rdx, [cmm_L_str_2]
        lea rbx, [pipet_icon]
        push 11
        pop rdi
        push 31
        pop rsi
        mov r8d, 1296
        mov r9d, 50544
        mov rcx, rbx
        call cmm_call_at
        test eax, eax
        jne cmm_LBB15_40
cmm_LBB15_1:
        cmp dword[frame_w], 0
        je cmm_LBB15_3
        push 13
        pop rdi
        push 99
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        mov r8, rdx
        call cmm_call
        test rax, rax
        jne cmm_LBB15_4
cmm_LBB15_3:
        mov byte[_ZL9cmm_layer], 1
cmm_LBB15_4:
        or qword[press_token], -1
        mov byte[pick_active], 1
        and dword[copied], 0
        mov dword[selected], 24
        mov r12b, 1
        xor eax, eax
        lea rbx, [_ZL11cmm_buttons]
        push 72
        pop r14
        push 1
        pop r15
cmm_LBB15_5:
        test eax, eax
        setne r13b
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB15_18
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB15_8
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB15_8:
        or r12b, r13b
        movzx edx, r12b
        and edx, 1
        dec rdx
        or rdx, 2
        xor eax, eax
        cmp dword[_ZL9cmm_count], 0
        setne al
        lea rsi, [2*rax + 2065]
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB15_39
        mov r12, rax
        push 1
        pop rdi
        test r12b, 16
        jne cmm_LBB15_29
        mov r13b, 1
        bt r12d, 11
        jb cmm_LBB15_31
        test r12b, 2
        je cmm_LBB15_13
        push 3
        pop rdi
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB15_19
cmm_LBB15_13:
        test r12b, 1
        je cmm_LBB15_30
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        cmp dl, 19
        je cmm_LBB15_26
        cmp ecx, 25
        je cmm_LBB15_27
        cmp ecx, 46
        je cmm_LBB15_24
        cmp ecx, 1
        jne cmm_LBB15_30
        jmp cmm_LBB15_39
cmm_LBB15_18:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        push 13
        pop rdi
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r13b, 1
        jmp cmm_LBB15_31
cmm_LBB15_19:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[_ZL9cmm_count]
        imul rdx, rdx, 20
cmm_LBB15_20:
        test rdx, rdx
        je cmm_LBB15_13
        mov esi, ecx
        sub esi, dword[rdx + rbx - 20]
        cmp esi, dword[rdx + rbx - 12]
        jae cmm_LBB15_23
        mov esi, eax
        sub esi, dword[rdx + rbx - 16]
        cmp esi, dword[rdx + rbx - 8]
        jb cmm_LBB15_28
cmm_LBB15_23:
        add rdx, -20
        jmp cmm_LBB15_20
cmm_LBB15_24:
        push 3
        jmp cmm_LBB15_25
cmm_LBB15_26:
        push 4
        jmp cmm_LBB15_25
cmm_LBB15_27:
        push 2
cmm_LBB15_25:
        pop rdi
cmm_LBB15_29:
        call _Z6actioni
cmm_LBB15_30:
        xor r13d, r13d
cmm_LBB15_31:
        cmp dword[copied], 0
        je cmm_LBB15_33
        call cmm_ticks
        cmp rax, qword[copy_until]
        jae cmm_LBB15_35
cmm_LBB15_33:
        cmp byte[pick_active], 0
        jne cmm_LBB15_36
        test r13b, r13b
        jne cmm_LBB15_37
        jmp cmm_LBB15_38
cmm_LBB15_35:
        and dword[copied], 0
        mov r13b, 1
        cmp byte[pick_active], 1
        jne cmm_LBB15_37
cmm_LBB15_36:
        call _Z13sample_screenv
        or al, r13b
        je cmm_LBB15_38
cmm_LBB15_37:
        call _Z11draw_windowv
cmm_LBB15_38:
        mov r12b, byte[pick_active]
        mov eax, dword[copied]
        jmp cmm_LBB15_5
cmm_LBB15_28:
        movzx edi, word[rdx + rbx - 4]
        jmp cmm_LBB15_29
cmm_LBB15_39:
        call _ZL11ExitProcessv
cmm_LBB15_40:
        xor eax, eax
cmm_LBB15_41:
        cmp rax, 1296
        je cmm_LBB15_1
        mov dword[rax + rbx], -16777216
        add rax, 4
        jmp cmm_LBB15_41
cmm_L_str:
        db 67,111,112,105,101,100,0
cmm_L_str_1:
        db 80,105,112,101,116,0
cmm_L_str_2:
        db 47,83,89,83,84,69,77,47,73,67,79,78,83,49,56,46,82,65,87,0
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
pipet_icon:
        rb 1296
        align 4
picked_color:
        dd 0
        align 16
pixels:
        rb 196
        align 16
sample:
        rb 196
picked_color_string:
        rb 7
picked_rgb_string:
        rb 12
        align 8
press_token:
        dq 0
        align 8
copy_until:
        dq 0
        align 4
selected:
        dd 0
        align 4
copied:
        dd 0
pick_active:
        db 0
        align 4
_ZL9cmm_dirty:
        rb 1
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
        align 4
_ZL9cmm_layer:
        rb 1
        align 4
_ZL9cmm_count:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
