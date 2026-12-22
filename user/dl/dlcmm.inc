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
        align 2, 0x90
_ZN8checkbox5clickEj:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp esi, dword[rdi + 20]
        setne bl
        or bl, byte[rdi + 9]
        jne cmm_LBB4_2
        xor byte[rdi + 8], 1
        call _ZN8checkbox6redrawEv
cmm_LBB4_2:
        xor bl, 1
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN8checkbox6redrawEv:
        push rbp
        mov rbp, rsp
        mov esi, dword[rdi + 12]
        mov edx, dword[rdi + 16]
        pop rbp
        jmp _ZN8checkbox4drawEjj
        align 2, 0x90
_ZN8checkbox4drawEjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, edx
        mov r12d, esi
        mov rbx, rdi
        mov eax, dword[_ZL2sc+32]
        mov dword[rbp - 44], eax
        mov r13d, dword[rdi + 20]
        test r13d, r13d
        jne cmm_LBB6_7
        mov eax, dword[_ZL9cmm_count]
        imul rax, rax, 20
        add rax, 20
        push 2
        pop r13
        lea rcx, [_ZL11cmm_buttons]
        mov edx, 16777215
cmm_LBB6_2:
        xor esi, esi
cmm_LBB6_3:
        lea rdi, [rsi + 20]
        cmp rax, rdi
        je cmm_LBB6_6
        mov r8d, dword[rsi + rcx + 16]
        and r8d, edx
        mov rsi, rdi
        cmp r8d, r13d
        jne cmm_LBB6_3
        inc r13d
        jmp cmm_LBB6_2
cmm_LBB6_6:
        mov dword[rbx + 20], r13d
cmm_LBB6_7:
        mov dword[rbx + 12], r12d
        mov dword[rbx + 16], r15d
        dec r12d
        dec r15d
        mov rdi, qword[rbx]
        call _ZL10cmm_lengthPKc
        lea edx, [8*rax + 31]
        add r13d, 536870912
        or r13d, 1073741824
        push 16
        pop rcx
        mov edi, r12d
        mov esi, r15d
        mov r8d, r13d
        xor r9d, r9d
        call _ZL12DefineButtoniiiijj
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        mov r8d, dword[rbx + 20]
        push 14
        pop r15
        mov edx, r15d
        mov ecx, r15d
        xor r9d, r9d
        call _ZL12DefineButtoniiiijj
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        mov r8d, dword[_ZL2sc+36]
        mov edx, r15d
        mov ecx, r15d
        call _ZL13DrawRectangleiiiij
        cmp byte[rbx + 9], 1
        jne cmm_LBB6_9
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        inc edi
        inc esi
        push 12
        pop rcx
        mov edx, ecx
        mov r8d, 16777215
        call _ZL13DrawRectangleiiiij
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        add edi, 2
        add esi, 2
        push 11
        pop rcx
        mov edx, ecx
        mov r8d, 13421772
        call _ZL7DrawBariiiij
        mov edi, dword[_ZL2sc+20]
        mov esi, dword[_ZL2sc+32]
        mov edx, 128
        call _Z9MixColorsjjj
        mov edx, eax
        jmp cmm_LBB6_25
cmm_LBB6_9:
        cmp byte[rbx + 8], 0
        je cmm_LBB6_10
        mov rax, qword[_ZZN8checkbox4drawEjjE13checkbox_flag]
        test rax, rax
        jne cmm_LBB6_13
        call cmm_checkbox_image
        mov qword[_ZZN8checkbox4drawEjjE13checkbox_flag], rax
        test rax, rax
        je cmm_LBB6_22
cmm_LBB6_13:
        mov edi, dword[rbx + 12]
        mov r8d, dword[rbx + 16]
        lea r10d, [rdi + 1]
        lea r11d, [r8 + 1]
        cmp r10d, -12
        setl cl
        cmp r11d, -12
        setl dl
        or dl, cl
        jne cmm_LBB6_24
        mov ecx, dword[frame_w]
        mov edx, ecx
        sub edx, r10d
        setg sil
        mov r9d, dword[frame_h]
        sub r9d, r11d
        setg r15b
        and r15b, sil
        cmp r15b, 1
        jne cmm_LBB6_24
        push 13
        pop rsi
        cmp edx, esi
        cmovge edx, esi
        cmp r9d, esi
        cmovl esi, r9d
        not r8d
        mov r9d, r11d
        sar r9d, 31
        and r9d, r8d
        not edi
        mov r8d, r10d
        sar r8d, 31
        and r8d, edi
        movsxd rdi, r8d
        movsxd r8, r9d
        xor r9d, r9d
        test r10d, r10d
        cmovle r10d, r9d
        test r11d, r11d
        cmovg r9d, r11d
        imul r9d, ecx
        add r9d, r10d
        lea r10, [rdi + 2*rdi]
        add r10, 2
        add rax, r10
        lea r10, [frame]
cmm_LBB6_16:
        cmp r8, rsi
        jge cmm_LBB6_17
        imul r11, r8, 39
        add r11, rax
        mov r15d, r9d
        mov r12, rdi
cmm_LBB6_19:
        cmp r12, rdx
        jge cmm_LBB6_20
        movzx r13d, word[r11 - 2]
        movzx r14d, byte[r11]
        shl r14d, 16
        or r14d, r13d
        mov r13d, r15d
        mov dword[r10 + 4*r13], r14d
        inc r12
        inc r15d
        add r11, 3
        jmp cmm_LBB6_19
cmm_LBB6_20:
        inc r8
        add r9d, ecx
        jmp cmm_LBB6_16
cmm_LBB6_10:
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        inc edi
        inc esi
        push 12
        pop rcx
        mov edx, ecx
        mov r8d, 14540253
        mov r9d, 16777215
        call _ZL15DrawRectangle3Diiiijj
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        add edi, 2
        add esi, 2
        push 11
        pop rcx
        mov edx, ecx
        mov r8d, 16777215
cmm_LBB6_23:
        call _ZL7DrawBariiiij
        jmp cmm_LBB6_24
cmm_LBB6_17:
        mov byte[_ZL9cmm_dirty], 1
cmm_LBB6_24:
        mov edx, dword[rbp - 44]
cmm_LBB6_25:
        mov rcx, qword[rbx]
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        test rcx, rcx
        je cmm_LBB6_27
        add edi, 22
        mov r8d, dword[_ZL2sc+20]
        call _ZL15WriteTextWithBgiiijPKcj
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
cmm_LBB6_27:
        dec edi
        dec esi
        mov r8d, dword[_ZL2sc+8]
        mov r9d, dword[_ZL2sc+12]
        push 16
        pop rcx
        mov edx, ecx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL15DrawRectangle3Diiiijj
cmm_LBB6_22:
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        add edi, 2
        add esi, 2
        push 11
        pop rcx
        mov edx, ecx
        mov r8d, 5817148
        jmp cmm_LBB6_23
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB7_1
        push -1
        pop rax
cmm_LBB7_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB7_3
        jmp cmm_LBB7_4
cmm_LBB7_1:
        xor eax, eax
cmm_LBB7_4:
        pop rbp
        ret
_ZL12DefineButtoniiiijj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        test r8d, r8d
        js cmm_LBB8_1
        mov r15d, edx
        test edx, edx
        jle cmm_LBB8_19
        mov r14d, ecx
        mov r12d, esi
        mov r13d, edi
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB8_8:
        cmp rax, rcx
        je cmm_LBB8_11
        cmp dword[rdx], ebx
        je cmm_LBB8_12
        inc rcx
        add rdx, 20
        jmp cmm_LBB8_8
cmm_LBB8_1:
        mov eax, dword[_ZL9cmm_count]
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB8_2:
        cmp rax, rcx
        je cmm_LBB8_18
        mov edi, dword[rcx + rdx + 16]
        xor edi, ebx
        test edi, 16777215
        je cmm_LBB8_5
        lea rdi, [rdx + rcx]
        mov r8d, esi
        inc esi
        imul r8, r8, 20
        mov r9d, dword[rdi + 16]
        mov dword[r8 + rdx + 16], r9d
        mov r9, qword[rdi]
        mov rdi, qword[rdi + 8]
        mov qword[r8 + rdx + 8], rdi
        mov qword[r8 + rdx], r9
cmm_LBB8_5:
        add rcx, 20
        jmp cmm_LBB8_2
cmm_LBB8_18:
        mov dword[_ZL9cmm_count], esi
        jmp cmm_LBB8_19
cmm_LBB8_11:
        mov ecx, eax
cmm_LBB8_12:
        cmp ecx, 512
        je cmm_LBB8_19
        cmp ecx, eax
        jne cmm_LBB8_15
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB8_15:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov dword[rax + rcx], r13d
        mov dword[rax + rcx + 4], r12d
        mov dword[rax + rcx + 8], r15d
        mov dword[rax + rcx + 12], r14d
        mov dword[rax + rcx + 16], ebx
        cmp ebx, 1073741823
        ja cmm_LBB8_19
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, r9d
        call _ZL7DrawBariiiij
        cmp ebx, 536870911
        ja cmm_LBB8_19
        dec r15d
        dec r14d
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, 16777215
        mov r9d, 8421504
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL15DrawRectangle3Diiiijj
cmm_LBB8_19:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL13DrawRectangleiiiij:
        push rbp
        mov rbp, rsp
        mov r9d, r8d
        pop rbp
        jmp _ZL15DrawRectangle3Diiiijj
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB10_4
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
cmm_LBB10_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB10_6
        jmp cmm_LBB10_3
cmm_LBB10_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB10_6:
        cmp r11, rdx
        jl cmm_LBB10_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB10_2
cmm_LBB10_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB10_4:
        ret
_ZL15DrawRectangle3Diiiijj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 48], r9d
        mov dword[rbp - 44], r8d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        lea edx, [r15 + 1]
        push 1
        pop rcx
        call _ZL7DrawBariiiij
        lea ebx, [r12 + 1]
        lea ecx, [r14 - 1]
        mov edi, r13d
        mov esi, ebx
        push 1
        pop rdx
        mov r8d, dword[rbp - 44]
        call _ZL7DrawBariiiij
        lea edi, [r15 + r13]
        mov esi, ebx
        push 1
        pop rdx
        mov ecx, r14d
        mov ebx, dword[rbp - 48]
        mov r8d, ebx
        call _ZL7DrawBariiiij
        add r14d, r12d
        mov edi, r13d
        mov esi, r14d
        mov edx, r15d
        push 1
        pop rcx
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
_ZL15WriteTextWithBgiiijPKcj:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov rax, rcx
        mov ecx, edx
        mov dword[rsp], r8d
        push 1
        pop r9
        mov edx, 208
        mov r8, rax
        call _ZL9cmm_writeiiijPKcij
        add rsp, 16
        pop rbp
        ret
_Z15ProcessKeyPressv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        call cmm_box_event
        mov qword[_ZL7cmm_key], rax
        mov rcx, rax
        shr rcx, 32
        mov byte[_ZL12key_scancode], cl
        movzx ecx, cl
        shl ecx, 16
        shl eax, 8
        movzx eax, ax
        or eax, ecx
        mov dword[_ZL3EAX], eax
        call _ZL10cmm_canvasv
        mov rax, qword[_ZL7cmm_key]
        mov rcx, rax
        shr rcx, 40
        mov edx, ecx
        and edx, 12
        cmp edx, 4
        setne sil
        mov rdx, qword[ed+40]
        test rdx, rdx
        sete dil
        or dil, sil
        cmp dil, 1
        jne cmm_LBB13_3
        mov sil, byte[_ZL12key_scancode]
        jmp cmm_LBB13_2
cmm_LBB13_3:
        mov edi, dword[ed+56]
        mov r8d, edi
        and r8d, 2050
        mov sil, byte[_ZL12key_scancode]
        cmp r8d, 2
        jne cmm_LBB13_2
        lea r8d, [rsi - 45]
        cmp r8b, 1
        ja cmm_LBB13_13
        test dil, 4
        je cmm_LBB13_33
        mov eax, dword[ed+64]
        movzx ecx, word[ed+76]
        cmp eax, ecx
        je cmm_LBB13_33
        mov esi, dword[ed+60]
        cmp esi, ecx
        jb cmm_LBB13_33
        cmp eax, esi
        ja cmm_LBB13_33
        cmp esi, dword[ed+32]
        ja cmm_LBB13_33
        mov esi, eax
        sub esi, ecx
        mov edi, ecx
        cmovb edi, eax
        add rdx, rdi
        sub ecx, eax
        cmovb ecx, esi
        push 13
        pop rdi
        push 1
        pop r8
        mov esi, 131
        call cmm_call
        test rax, rax
        jne cmm_LBB13_33
        cmp byte[_ZL12key_scancode], 45
        jne cmm_LBB13_33
        lea rdi, [ed]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        xor edx, edx
        xor ecx, ecx
        call qword[_ZL7cmm_box+24]
        jmp cmm_LBB13_33
cmm_LBB13_13:
        cmp sil, 47
        jne cmm_LBB13_2
        lea rdi, [rbp - 56]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB13_33
        mov r12, rax
        sub r12d, 1
        jb cmm_LBB13_33
        mov rcx, qword[rbp - 56]
        lea r8, [rbp - 48]
        mov edi, r12d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        mov r15, rax
        add rax, -8388609
        cmp rax, -8388608
        jb cmm_LBB13_33
        cmp r15, 196605
        ja cmm_LBB13_33
        cmp dword[rbp - 48], 0
        jne cmm_LBB13_33
        lea rdi, [r15 + 13]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB13_33
        mov rbx, rax
        mov r14, rax
        add r14, 12
        mov rcx, qword[rbp - 56]
        lea r8, [rbp - 48]
        mov edi, r12d
        mov rsi, r14
        mov rdx, r15
        call cmm_clip_read
        cmp rax, r15
        jne cmm_LBB13_32
        lea eax, [r15 + 12]
        mov dword[rbx], eax
        mov eax, dword[rbp - 48]
        xor ecx, ecx
        cmp eax, 1
        sete cl
        xor ecx, 3
        test eax, eax
        cmove ecx, eax
        mov dword[rbx + 4], ecx
        jne cmm_LBB13_23
        mov eax, dword[rbp - 44]
        mov dword[rbx + 8], eax
cmm_LBB13_23:
        mov byte[rbx + r15 + 12], 0
        mov ecx, dword[rbx]
        mov eax, ecx
        add eax, -12
        je cmm_LBB13_24
        add ecx, -13
        cmp byte[r14 + rcx], 0
        cmove eax, ecx
        jmp cmm_LBB13_26
cmm_LBB13_2:
        movzx r8d, cl
        movzx ecx, sil
        lea rdi, [ed]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov edx, eax
        call qword[_ZL7cmm_box+32]
cmm_LBB13_33:
        mov eax, dword[_ZL3EAX]
        shr eax, 16
        mov dword[_ZL3EAX], eax
        cmp al, 28
        jne cmm_LBB13_35
        push 2
        pop rdi
        call _Z18ProcessButtonClicki
        mov al, byte[_ZL3EAX]
cmm_LBB13_35:
        cmp al, 1
        jne cmm_LBB13_37
        push 3
        pop rdi
        call _Z18ProcessButtonClicki
cmm_LBB13_37:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB13_24:
        xor eax, eax
cmm_LBB13_26:
        mov r15d, eax
        test eax, eax
        je cmm_LBB13_30
        mov r13d, dword[rbx + 8]
        cmp r13d, 1
        je cmm_LBB13_30
        mov rdi, r15
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB13_32
        mov r12, rax
        mov rdi, r14
        mov rsi, rax
        mov edx, r15d
        mov ecx, r13d
        call cmm_clip_convert
        mov r15, rax
        mov eax, dword[r12 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r12], rdx
        mov qword[rcx + 8*rax], r12
cmm_LBB13_30:
        test r15, r15
        jle cmm_LBB13_32
        lea rdi, [ed]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdx, r14
        mov ecx, r15d
        call qword[_ZL7cmm_box+24]
cmm_LBB13_32:
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
        jmp cmm_LBB13_33
_Z18ProcessButtonClicki:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        lea rdi, [autoclose]
        mov esi, ebx
        call _ZN8checkbox5clickEj
        test al, al
        je cmm_LBB14_1
cmm_LBB14_15:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB14_1:
        cmp ebx, 2
        je cmm_LBB14_8
        cmp ebx, 3
        je cmm_LBB14_9
        cmp ebx, 4
        je cmm_LBB14_12
        cmp ebx, 5
        je cmm_LBB14_14
        cmp ebx, 6
        je cmm_LBB14_10
        cmp ebx, 1
        jne cmm_LBB14_15
        call _Z6DlExitv
cmm_LBB14_10:
        xor eax, eax
        mov byte[open_file], al
        mov byte[save_path_set], al
        mov byte[speed_test], al
        jmp cmm_LBB14_11
cmm_LBB14_9:
        call _Z15StopDownloadingv
cmm_LBB14_11:
        call _Z12InitDownloadv
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z10DrawWindowv
cmm_LBB14_12:
        lea rdx, [cmm_L_str_27]
        jmp cmm_LBB14_13
cmm_LBB14_14:
        lea rdx, [cmm_L_str_20]
cmm_LBB14_13:
        lea rcx, [filepath]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp cmm_call
cmm_LBB14_8:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z16StartDownloadingv
_Z13LoadIniConfigv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea rbx, [cmm_L_str]
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov r12d, eax
        xor r13d, r13d
        lea r14, [settings_file]
cmm_LBB15_1:
        cmp r13, 3
        je cmm_LBB15_10
        lea rax, [cmm_L__const__ZL11cmm_get_iniILm256EEPcRAT__cPKc_dirs]
        mov r15, qword[rax + 8*r13]
        mov rdi, r15
        call _ZL10cmm_lengthPKc
        mov eax, eax
        add rax, r12
        cmp rax, 255
        ja cmm_LBB15_9
        mov rax, r14
cmm_LBB15_4:
        mov cl, byte[r15]
        test cl, cl
        je cmm_LBB15_5
        inc r15
        mov byte[rax], cl
        inc rax
        jmp cmm_LBB15_4
cmm_LBB15_5:
        xor ecx, ecx
cmm_LBB15_6:
        mov dl, byte[rcx + rbx]
        mov byte[rax + rcx], dl
        inc rcx
        cmp rcx, 8
        jne cmm_LBB15_6
        cmp r13, 2
        je cmm_LBB15_11
        push 34
        pop rdi
        mov rsi, r14
        lea rdx, [rbp - 80]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB15_11
cmm_LBB15_9:
        inc r13
        jmp cmm_LBB15_1
cmm_LBB15_10:
        mov byte[settings_file], 0
cmm_LBB15_11:
        lea rax, [settings_file]
        mov qword[ini], rax
        lea rdi, [ini]
        lea rax, [cmm_L_str_1]
        mov qword[ini+8], rax
        lea rsi, [cmm_L_str_2]
        lea rdx, [proxy_address]
        mov ecx, 256
        xor r8d, r8d
        call _ZNK4_ini9GetStringEPKcmjS1_
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK4_ini9GetStringEPKcmjS1_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, r8
        mov r14d, ecx
        mov r15, rdx
        mov r12, rsi
        mov r13, rdi
        call _ZL12cmm_load_inib
        mov rax, qword[_ZL7cmm_ini+32]
        mov rdi, qword[r13]
        mov rsi, qword[r13 + 8]
        mov rdx, r12
        mov rcx, r15
        mov r8d, r14d
        mov r9, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
_Z18ResetDownloadSpeedm:
        push rbp
        mov rbp, rsp
        and dword[netdata_received], 0
        mov qword[speed_time], rdi
        and dword[speed], 0
        pop rbp
        ret
_Z22CalculateDownloadSpeedjm:
        push rbp
        mov rbp, rsp
        mov rcx, rsi
        sub rcx, qword[speed_time]
        cmp rcx, 200
        jb cmm_LBB18_2
        mov eax, edi
        sub eax, dword[netdata_received]
        imul rax, rax, 100
        xor edx, edx
        div rcx
        shr rax, 10
        mov dword[speed], eax
        mov qword[speed_time], rsi
        mov dword[netdata_received], edi
cmm_LBB18_2:
        pop rbp
        ret
_Z14DownloadStatusjm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, edi
        mov r13d, edi
        shr r13d, 10
        call _Z22CalculateDownloadSpeedjm
        lea rbx, [received_status]
        lea rdx, [cmm_L_str_3]
        push 70
        pop r15
        push -1
        pop r14
        mov rdi, rbx
        mov rsi, r15
        xor ecx, ecx
        mov r8, r14
        call _ZL16cmm_string_write9CmmOutputmbm
        shr r12d, 20
        mov edi, r12d
        call _ZL4itoai
        push 1
        pop r12
        mov rdi, rbx
        mov rsi, r15
        mov rdx, rax
        mov ecx, r12d
        mov r8, r14
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_4]
        mov rdi, rbx
        mov rsi, r15
        mov ecx, r12d
        mov r8, r14
        call _ZL16cmm_string_write9CmmOutputmbm
        and r13d, 1023
        mov cx, 103
        mov eax, r13d
        xor edx, edx
        div cx
        movzx edi, ax
        call _ZL4itoai
        mov rdi, rbx
        mov rsi, r15
        mov rdx, rax
        mov ecx, r12d
        mov r8, r14
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_5]
        mov rdi, rbx
        mov rsi, r15
        mov ecx, r12d
        mov r8, r14
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, dword[speed]
        call _ZL4itoai
        mov rdi, rbx
        mov rsi, r15
        mov rdx, rax
        mov ecx, r12d
        mov r8, r14
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_6]
        mov rdi, rbx
        mov rsi, r15
        mov ecx, r12d
        mov r8, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL16cmm_string_write9CmmOutputmbm
_ZL16cmm_string_write9CmmOutputmbm:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, r8
        test rdx, rdx
        setne al
        test rsi, rsi
        setne r8b
        and r8b, al
        cmp r8b, 1
        jne cmm_LBB20_1
        xor r14d, r14d
        test cl, cl
        je cmm_LBB20_3
cmm_LBB20_10:
        cmp rsi, r14
        je cmm_LBB20_1
        cmp byte[rdi + r14], 0
        je cmm_LBB20_3
        inc r14
        jmp cmm_LBB20_10
cmm_LBB20_3:
        sub rsi, r14
        cmp rsi, rbx
        cmovb rbx, rsi
        xor eax, eax
cmm_LBB20_4:
        cmp rbx, rax
        je cmm_LBB20_7
        cmp byte[rdx + rax], 0
        je cmm_LBB20_6
        inc rax
        jmp cmm_LBB20_4
cmm_LBB20_6:
        mov rbx, rax
cmm_LBB20_7:
        cmp rbx, rsi
        jne cmm_LBB20_8
cmm_LBB20_1:
        xor eax, eax
cmm_LBB20_9:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB20_8:
        add r14, rdi
        mov rdi, r14
        mov rsi, rdx
        mov edx, ebx
        call _ZL6memmovmmj
        mov byte[rbx + r14], 0
        mov al, 1
        jmp cmm_LBB20_9
_ZL4itoai:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [_ZZL4itoaiE3buf+10]
        push 10
        pop r8
cmm_LBB21_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB21_1
        test edi, edi
        js cmm_LBB21_4
        inc rcx
        jmp cmm_LBB21_5
cmm_LBB21_4:
        mov byte[rcx], 45
cmm_LBB21_5:
        mov rax, rcx
        pop rbp
        ret
_Z12DrawDlButtoniiPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdx
        mov r8d, esi
        mov r15d, edi
        mov r12d, dword[_ZL2sc+24]
        mov r14d, dword[_ZL2sc+28]
        push 102
        pop rsi
        push 24
        pop rcx
        mov edx, 148
        mov r9d, r12d
        call _ZL12DefineButtoniiiijj
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov esi, eax
        mov di, 255
        xor r8d, r8d
        xor ecx, ecx
cmm_LBB22_1:
        cmp ecx, 23
        ja cmm_LBB22_3
        mov eax, r12d
        shr eax, cl
        movzx eax, al
        imul eax, eax, 230
        xor edx, edx
        div di
        movzx eax, ax
        shl eax, cl
        or r8d, eax
        add ecx, 8
        jmp cmm_LBB22_1
cmm_LBB22_3:
        shl esi, 3
        mov eax, 148
        sub eax, esi
        sar eax, 1
        lea r12d, [r15 + rax]
        inc r12d
        lea edi, [r15 + rax + 2]
        push 109
        pop rsi
        mov edx, 144
        mov ecx, r8d
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        push 108
        pop rsi
        mov edi, r12d
        mov edx, 144
        mov ecx, r14d
        mov r8, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_Z10DrawWindowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp byte[invisible], 0
        je cmm_LBB23_2
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB23_2:
        cmp dword[cmm_frame_pixels], 102569
        jbe cmm_LBB23_20
        mov r14d, dword[win_x]
        mov r15d, dword[win_y]
        mov ebx, dword[_ZL2sc+20]
        cmp dword[frame_w], 526
        jne cmm_LBB23_7
        cmp dword[frame_h], 195
        jne cmm_LBB23_7
        cmp dword[_ZL8cmm_left], r14d
        jne cmm_LBB23_7
        cmp dword[_ZL7cmm_top], r15d
        je cmm_LBB23_9
cmm_LBB23_7:
        movzx eax, r14w
        mov ecx, r15d
        shl ecx, 16
        or ecx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 12780046
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB23_20
        mov dword[_ZL8cmm_left], r14d
        mov dword[_ZL7cmm_top], r15d
        mov dword[frame_w], 526
        mov dword[frame_h], 195
cmm_LBB23_9:
        lea rdx, [cmm_L_str_7]
        push 13
        pop rdi
        push 35
        pop rsi
        push 16
        pop rcx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 526
        mov ecx, 195
        mov r8d, ebx
        call _ZL7DrawBariiiij
        mov eax, dword[_ZL2sc+36]
        mov dword[ed+20], eax
        mov dword[ed+24], eax
        mov dword[pb+40], eax
        mov al, byte[complete]
        mov byte[autoclose+9], al
        cmp qword[http+8], 0
        je cmm_LBB23_11
        lea rdx, [cmm_L_str_8]
        push 3
        jmp cmm_LBB23_14
cmm_LBB23_11:
        test al, al
        je cmm_LBB23_13
        lea rdx, [cmm_L_str_9]
        push 15
        pop rdi
        push 5
        pop rsi
        call _Z12DrawDlButtoniiPKc
        lea rdx, [cmm_L_str_10]
        push 4
        pop rsi
        mov edi, 189
        call _Z12DrawDlButtoniiPKc
        lea rdx, [cmm_L_str_11]
        push 6
        pop rsi
        mov edi, 363
        jmp cmm_LBB23_16
cmm_LBB23_13:
        lea rdx, [cmm_L_str_12]
        push 2
cmm_LBB23_14:
        pop rsi
        mov edi, 189
cmm_LBB23_16:
        call _Z12DrawDlButtoniiPKc
        lea rbx, [pb]
        mov esi, dword[pb+8]
        add esi, 22
        mov edx, dword[_ZL2sc+32]
        mov rcx, qword[active_status]
        mov r8d, dword[_ZL2sc+20]
        push 15
        pop r14
        mov edi, r14d
        call _ZL15WriteTextWithBgiiijPKcj
        mov r8d, dword[_ZL2sc+12]
        push 1
        pop r15
        mov edi, r14d
        mov esi, 137
        mov edx, 496
        mov ecx, r15d
        call _ZL7DrawBariiiij
        mov r8d, dword[_ZL2sc+8]
        mov edi, r14d
        mov esi, 138
        mov edx, 496
        mov ecx, r15d
        call _ZL7DrawBariiiij
        mov edx, dword[_ZL2sc+32]
        mov r8d, dword[_ZL2sc+20]
        lea rcx, [cmm_L_str_13]
        mov edi, r14d
        mov esi, 147
        call _ZL15WriteTextWithBgiiijPKcj
        mov edx, dword[_ZL2sc+32]
        cmp byte[filepath], 0
        jne cmm_LBB23_18
        mov rcx, qword[save_dir]
        jmp cmm_LBB23_19
cmm_LBB23_18:
        lea rcx, [filepath]
cmm_LBB23_19:
        mov r8d, dword[_ZL2sc+12]
        push 123
        pop rdi
        mov esi, 147
        call _ZL15WriteTextWithBgiiijPKcj
        call _ZL10cmm_canvasv
        lea rdi, [ed]
        lea r15, [_ZZL10cmm_canvasvE6canvas]
        mov rsi, r15
        call qword[_ZL7cmm_box+8]
        call _ZL10cmm_canvasv
        mov rdi, rbx
        mov rsi, r15
        call qword[_ZL7cmm_box+48]
        lea rdi, [autoclose]
        mov esi, r14d
        mov edx, 171
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZN8checkbox4drawEjj
cmm_LBB23_20:
        call _ZL11ExitProcessv
_Z15StopDownloadingv:
        cmp byte[staged], 1
        jne cmm_LBB24_2
        push rbp
        mov rbp, rsp
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        pop rbp
cmm_LBB24_2:
        mov byte[staged], 0
        lea rdi, [http]
        jmp _ZN5_http4stopEv
        align 2, 0x90
_ZN5_http4stopEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[rdi + 8]
        test rbx, rbx
        je cmm_LBB25_2
        call _ZN5_http5hfreeEv
cmm_LBB25_2:
        test rbx, rbx
        setne al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z6DlExitv:
        push rbp
        mov rbp, rsp
        call _Z15StopDownloadingv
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
_Z12InitDownloadv:
        push rbp
        mov rbp, rsp
        and dword[pb], 0
        mov dword[pb+28], 100
        mov eax, dword[_ZL2sc+12]
        mov dword[pb+32], eax
        mov dword[pb+36], 2719741
        cmp byte[save_path_set], 0
        jne cmm_LBB28_2
        mov byte[filepath], 0
cmm_LBB28_2:
        mov byte[complete], 0
        lea rax, [cmm_L_str_14]
        mov qword[active_status], rax
        and dword[redirect_count], 0
        mov edi, 16386
        pop rbp
        jmp _ZL18EditBox_UpdateTextmj
_ZL18EditBox_UpdateTextmj:
        push rbp
        mov rbp, rsp
        mov dword[ed+56], edi
        mov eax, dword[ed+32]
        mov rcx, qword[ed+40]
        xor edx, edx
cmm_LBB29_1:
        mov dword[ed+60], edx
        cmp rax, rdx
        je cmm_LBB29_4
        lea rsi, [rdx + 1]
        cmp byte[rcx + rdx], 0
        mov rdx, rsi
        jne cmm_LBB29_1
        dec esi
        mov eax, esi
cmm_LBB29_4:
        cmp dword[ed+64], eax
        jbe cmm_LBB29_6
        mov dword[ed+64], eax
cmm_LBB29_6:
        pop rbp
        ret
_Z14DownloadBrokenPKc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[invisible], 1
        je cmm_LBB30_1
        mov rbx, rdi
        call _Z15StopDownloadingv
        mov dword[pb+36], 16077651
        push 1
        pop rax
        mov dword[pb], eax
        mov dword[pb+28], eax
        mov qword[active_status], rbx
        mov edi, 16386
        call _ZL18EditBox_UpdateTextmj
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z10DrawWindowv
cmm_LBB30_1:
        call _Z6DlExitv
_Z16StartDownloadingv:
        push rbp
        mov rbp, rsp
        cmp qword[http+8], 0
        jne cmm_LBB31_6
        cmp byte[complete], 0
        jne cmm_LBB31_6
        call _Z12InitDownloadv
        call cmm_ticks
        mov qword[last_draw], rax
        mov qword[start_time], rax
        and dword[netdata_received], 0
        mov qword[speed_time], rax
        and dword[speed], 0
        lea rdi, [uEdit]
        lea rsi, [cmm_L_str_15]
        push 8
        pop rdx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB31_7
        cmp byte[proxy_address], 0
        jne cmm_LBB31_7
        lea rdi, [cmm_L_str_16]
        jmp cmm_LBB31_5
cmm_LBB31_6:
        pop rbp
        ret
cmm_LBB31_7:
        lea rdi, [http]
        lea rsi, [uEdit]
        call _ZN5_http3getImEEmT_
        test rax, rax
        je cmm_LBB31_9
        mov dword[pb+32], 16777215
        lea rax, [cmm_L_str_18]
        mov qword[active_status], rax
        mov edi, 2048
        call _ZL18EditBox_UpdateTextmj
        pop rbp
        jmp _Z10DrawWindowv
cmm_LBB31_9:
        lea rdi, [cmm_L_str_17]
cmm_LBB31_5:
        pop rbp
        jmp _Z14DownloadBrokenPKc
_ZL15cmm_str_comparePKhS0_ji:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor eax, eax
        xor edx, edx
cmm_LBB32_1:
        cmp ecx, edx
        je cmm_LBB32_5
        movzx r8d, byte[rsi + rdx]
        mov r9b, byte[rdi + rdx]
        cmp r9b, r8b
        jne cmm_LBB32_4
        inc rdx
        test r9b, r9b
        jne cmm_LBB32_1
cmm_LBB32_4:
        movzx eax, r9b
        sub eax, r8d
cmm_LBB32_5:
        pop rbp
        ret
        align 2, 0x90
_ZN5_http3getImEEmT_:
        push rbp
        mov rbp, rsp
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp _ZN5_http5beginEmPKhjb
_Z11choose_namev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea rdi, [http]
        call _ZN5_http6targetEv
        test rax, rax
        je cmm_LBB34_1
        mov rbx, rax
        xor r12d, r12d
        cmp byte[rax], 0
        je cmm_LBB34_15
        cmp dword[attempt], 9
        jg cmm_LBB34_15
        lea r14, [filepath]
        push -1
        pop r15
        push 1
        pop r13
cmm_LBB34_6:
        mov rdx, qword[save_dir]
        xor r12d, r12d
        mov esi, 4096
        mov rdi, r14
        xor ecx, ecx
        mov r8, r15
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB34_15
        mov esi, 4096
        mov rdi, r14
        push 47
        pop rdx
        call _ZL15cmm_string_char9CmmOutputh
        test al, al
        je cmm_LBB34_1
        mov edi, dword[attempt]
        mov eax, r13d
        test edi, edi
        je cmm_LBB34_12
        call _ZL4itoai
        mov esi, 4096
        mov rdi, r14
        mov rdx, rax
        mov ecx, r13d
        mov r8, r15
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB34_1
        mov esi, 4096
        mov rdi, r14
        push 95
        pop rdx
        call _ZL15cmm_string_char9CmmOutputh
        test al, al
        je cmm_LBB34_1
        mov eax, dword[attempt]
        inc eax
cmm_LBB34_12:
        mov dword[attempt], eax
        mov esi, 4096
        mov rdi, r14
        mov rdx, rbx
        mov ecx, r13d
        mov r8, r15
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB34_1
        push 34
        pop rdi
        mov rsi, r14
        lea rdx, [rbp - 80]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB34_14
        cmp dword[attempt], 9
        jle cmm_LBB34_6
cmm_LBB34_1:
        xor r12d, r12d
cmm_LBB34_15:
        mov eax, r12d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB34_14:
        mov r12b, 1
        jmp cmm_LBB34_15
        align 2, 0x90
_ZN5_http6targetEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi + 8]
        test rdi, rdi
        je cmm_LBB35_5
        mov rax, qword[_ZL8cmm_http+40]
        test rax, rax
        jne cmm_LBB35_4
        mov rdx, qword[_ZL8cmm_http]
        lea rcx, [cmm_L_str_39]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB35_5
        mov qword[_ZL8cmm_http+40], rax
        mov rdi, qword[rbx + 8]
cmm_LBB35_4:
        add rsp, 8
        pop rbx
        pop rbp
        jmp rax
cmm_LBB35_5:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL15cmm_string_char9CmmOutputh:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 1]
        mov byte[rax], dl
        push 1
        pop rcx
        push 1
        pop r8
        mov rdx, rax
        call _ZL16cmm_string_write9CmmOutputmbm
        add rsp, 16
        pop rbp
        ret
_Z8SaveSpanv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[speed_test], 0
        je cmm_LBB37_2
cmm_LBB37_1:
        mov bl, 1
cmm_LBB37_13:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB37_2:
        cmp byte[staged], 0
        jne cmm_LBB37_10
        and dword[attempt], 0
        cmp byte[save_path_set], 0
        je cmm_LBB37_5
        xor ecx, ecx
        jmp cmm_LBB37_8
cmm_LBB37_5:
        call _Z11choose_namev
        test al, al
        je cmm_LBB37_6
        movzx ecx, byte[save_path_set]
        xor rcx, 1
cmm_LBB37_8:
        lea rdx, [filepath]
        xor ebx, ebx
        push 11
        pop rdi
        push 6
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB37_13
        mov byte[staged], 1
cmm_LBB37_10:
        mov rdx, qword[http+8]
        test rdx, rdx
        je cmm_LBB37_1
        mov ecx, dword[rdx + 32]
        mov bl, 1
        test rcx, rcx
        je cmm_LBB37_13
        add rdx, 40
        push 11
        pop rdi
        push 7
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        sete bl
        jmp cmm_LBB37_13
cmm_LBB37_6:
        xor ebx, ebx
        jmp cmm_LBB37_13
_Z23DrawDownloadingProgressv:
        mov edi, dword[http+20]
        mov eax, dword[http+16]
        mov dword[pb+28], eax
        mov dword[pb], edi
        test eax, eax
        jne cmm_LBB38_2
        mov eax, edi
        shr eax, 10
        mov dword[pb+28], 100
        push 100
        pop rcx
        xor edx, edx
        div ecx
        mov dword[pb], edx
cmm_LBB38_2:
        push rbp
        mov rbp, rsp
        mov rsi, qword[last_draw]
        call _Z14DownloadStatusjm
        lea rax, [received_status]
        mov qword[active_status], rax
        pop rbp
        jmp _Z10DrawWindowv
_Z16CompleteDownloadv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp byte[staged], 1
        jne cmm_LBB39_8
        push 8
        pop rsi
        lea rbx, [filepath]
        push 11
        pop r14
cmm_LBB39_2:
        mov rdi, r14
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp rax, -4
        jne cmm_LBB39_6
        cmp byte[save_path_set], 0
        jne cmm_LBB39_6
        call _Z11choose_namev
        mov rsi, r14
        test al, al
        jne cmm_LBB39_2
        jmp cmm_LBB39_5
cmm_LBB39_6:
        test rax, rax
        je cmm_LBB39_7
cmm_LBB39_5:
        lea rdi, [cmm_L_str_19]
        pop rbx
        pop r14
        pop rbp
        jmp _Z14DownloadBrokenPKc
cmm_LBB39_7:
        mov byte[staged], 0
cmm_LBB39_8:
        call _Z15StopDownloadingv
        cmp byte[open_file], 1
        jne cmm_LBB39_10
        lea rdx, [cmm_L_str_20]
        lea rcx, [filepath]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
cmm_LBB39_10:
        cmp byte[autoclose+8], 1
        je cmm_LBB39_14
        push 1
        pop rax
        mov dword[pb+28], eax
        mov dword[pb], eax
        mov dword[pb+36], 7657984
        lea rax, [cmm_L_str_21]
        mov qword[active_status], rax
        mov al, byte[speed_test]
        xor al, 1
        mov byte[complete], al
        jne cmm_LBB39_13
        mov edi, 16386
        call _ZL18EditBox_UpdateTextmj
cmm_LBB39_13:
        pop rbx
        pop r14
        pop rbp
        jmp _Z10DrawWindowv
cmm_LBB39_14:
        call _Z6DlExitv
_Z15MonitorProgressv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[http+8], 0
        je cmm_LBB40_24
        cmp byte[invisible], 1
        jne cmm_LBB40_3
        call cmm_ticks
        sub rax, qword[start_time]
        cmp rax, 2501
        jae cmm_LBB40_25
cmm_LBB40_3:
        lea rdi, [http]
        push 1
        pop rsi
        call _ZN5_http7receiveEb
        mov eax, dword[http+48]
        bt eax, 20
        jb cmm_LBB40_4
        test al, 2
        je cmm_LBB40_10
        mov eax, -200
        add eax, dword[http+24]
        cmp eax, 99
        ja cmm_LBB40_10
        call _Z8SaveSpanv
        test al, al
        je cmm_LBB40_9
cmm_LBB40_10:
        cmp dword[http+28], 0
        je cmm_LBB40_14
        cmp byte[invisible], 0
        jne cmm_LBB40_24
        call cmm_ticks
        sub rax, qword[last_draw]
        cmp rax, 10
        jb cmm_LBB40_24
        call cmm_ticks
        mov qword[last_draw], rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z23DrawDownloadingProgressv
cmm_LBB40_14:
        test byte[http+48], 4
        jne cmm_LBB40_15
cmm_LBB40_4:
        lea rdi, [cmm_L_str_22]
cmm_LBB40_5:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z14DownloadBrokenPKc
cmm_LBB40_9:
        lea rdi, [cmm_L_str_23]
        jmp cmm_LBB40_5
cmm_LBB40_15:
        mov eax, -300
        add eax, dword[http+24]
        cmp eax, 99
        ja cmm_LBB40_21
        lea rdi, [http]
        call _ZN5_http6targetEv
        mov rbx, rax
        mov eax, dword[redirect_count]
        lea ecx, [rax + 1]
        mov dword[redirect_count], ecx
        cmp eax, 4
        setge al
        test rbx, rbx
        sete cl
        or cl, al
        jne cmm_LBB40_18
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        cmp eax, dword[ed+32]
        jbe cmm_LBB40_19
cmm_LBB40_18:
        lea rdi, [cmm_L_str_24]
        jmp cmm_LBB40_5
cmm_LBB40_21:
        cmp eax, -101
        ja cmm_LBB40_23
        lea rdi, [cmm_L_str_26]
        jmp cmm_LBB40_5
cmm_LBB40_23:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z16CompleteDownloadv
cmm_LBB40_19:
        mov rdi, rbx
        call _ZL17edit_box_set_textIPKcEvmT_
        lea rbx, [http]
        mov rdi, rbx
        call _ZN5_http4stopEv
        call cmm_ticks
        and dword[netdata_received], 0
        mov qword[speed_time], rax
        and dword[speed], 0
        lea rsi, [uEdit]
        mov rdi, rbx
        call _ZN5_http3getImEEmT_
        test rax, rax
        je cmm_LBB40_20
cmm_LBB40_24:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB40_20:
        lea rdi, [cmm_L_str_25]
        jmp cmm_LBB40_5
cmm_LBB40_25:
        call _Z6DlExitv
        align 2, 0x90
_ZN5_http7receiveEb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, qword[rdi + 8]
        test r14, r14
        je cmm_LBB41_33
        mov rbx, rdi
        cmp dword[rdi + 28], 0
        je cmm_LBB41_33
        mov r15d, esi
        cmp dword[rbx + 20], 0
        je cmm_LBB41_5
        cmp dword[rbx + 52], 0
        sete al
        cmp r15b, al
        je cmm_LBB41_5
        and dword[r14 + 32], 0
        mov eax, -1048581
        and eax, dword[rbx + 48]
        or eax, 1048576
        mov dword[rbx + 48], eax
        jmp cmm_LBB41_32
cmm_LBB41_5:
        mov rdi, r14
        call qword[_ZL8cmm_http+24]
        mov ecx, dword[r14 + 24]
        mov dword[rbx + 48], ecx
        mov edx, dword[r14 + 28]
        mov dword[rbx + 24], edx
        mov edx, dword[r14 + 16]
        mov dword[rbx + 16], edx
        xor edx, edx
        test eax, eax
        setg dl
        mov dword[rbx + 28], edx
        js cmm_LBB41_9
        test r15b, r15b
        je cmm_LBB41_10
        mov eax, dword[r14 + 32]
        add eax, dword[rbx + 20]
        jae cmm_LBB41_20
        and ecx, -1048581
        or ecx, 1048576
        jmp cmm_LBB41_31
cmm_LBB41_9:
        and ecx, -1048581
        or ecx, 1048576
        mov dword[rbx + 48], ecx
        jmp cmm_LBB41_33
cmm_LBB41_10:
        mov edx, dword[rbx + 20]
        mov edi, dword[rbx + 52]
        mov esi, dword[r14 + 32]
        add rdx, rsi
        cmp rdx, rdi
        jb cmm_LBB41_24
        test esi, esi
        sete sil
        test eax, eax
        setne al
        test al, sil
        jne cmm_LBB41_24
        mov eax, 4096
cmm_LBB41_13:
        mov r15d, eax
        mov edi, eax
        cmp rdx, rdi
        jb cmm_LBB41_15
        lea eax, [r15 + r15]
        cmp r15d, 33554432
        jb cmm_LBB41_13
cmm_LBB41_15:
        cmp rdx, rdi
        jae cmm_LBB41_30
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB41_29
        xor ecx, ecx
cmm_LBB41_18:
        mov esi, dword[rbx + 20]
        mov rdx, qword[rbx + 32]
        cmp rcx, rsi
        jae cmm_LBB41_21
        mov dl, byte[rdx + rcx]
        mov byte[rax + rcx], dl
        inc rcx
        jmp cmm_LBB41_18
cmm_LBB41_20:
        mov dword[rbx + 20], eax
        jmp cmm_LBB41_33
cmm_LBB41_21:
        test rdx, rdx
        je cmm_LBB41_23
        mov ecx, dword[rdx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdi, qword[rsi + 8*rcx]
        mov qword[rdx], rdi
        mov qword[rsi + 8*rcx], rdx
cmm_LBB41_23:
        mov qword[rbx + 32], rax
        mov dword[rbx + 52], r15d
cmm_LBB41_24:
        mov rax, qword[rbx + 32]
        xor ecx, ecx
cmm_LBB41_25:
        mov edx, dword[r14 + 32]
        cmp rcx, rdx
        jae cmm_LBB41_27
        mov dl, byte[r14 + rcx + 40]
        mov esi, dword[rbx + 20]
        lea edi, [rsi + 1]
        mov dword[rbx + 20], edi
        mov byte[rax + rsi], dl
        inc rcx
        jmp cmm_LBB41_25
cmm_LBB41_27:
        test rax, rax
        je cmm_LBB41_33
        mov ecx, dword[rbx + 20]
        mov byte[rax + rcx], 0
        jmp cmm_LBB41_33
cmm_LBB41_29:
        mov ecx, dword[rbx + 48]
cmm_LBB41_30:
        and ecx, -1179653
        or ecx, 1179648
cmm_LBB41_31:
        mov dword[rbx + 48], ecx
cmm_LBB41_32:
        and dword[rbx + 28], 0
cmm_LBB41_33:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_ZL17edit_box_set_textIPKcEvmT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL10cmm_canvasv
        mov rax, qword[_ZL7cmm_box+16]
        lea rdi, [ed]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdx, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp rax
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdi
        call _ZL12cmm_load_inib
        call _ZL12cmm_load_boxi
        call _ZL13cmm_load_httpi
        call _Z13LoadIniConfigv
        lea rdx, [_ZL2sc]
        push 13
        pop rdi
        push 120
        pop rsi
        push 40
        pop rcx
        xor r8d, r8d
        call cmm_call
        lea rdi, [cmm_L_str_28]
        call _ZL10dir_existsIPKcEbT_
        lea rcx, [cmm_L_str_29]
        lea rdx, [cmm_L_str_30]
        test al, al
        cmovne rdx, rcx
        mov qword[save_dir], rdx
        lea rax, [cmm_L_str_31]
        mov qword[autoclose], rax
        mov dword[autoclose+20], 32
        call _Z12InitDownloadv
        lea rsi, [cmm_L_str_32]
        push 3
        pop rdx
        mov rdi, r14
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB43_2
        mov al, 1
        mov byte[invisible], al
        mov byte[autoclose+8], al
cmm_LBB43_6:
        add r14, 3
        jmp cmm_LBB43_19
cmm_LBB43_2:
        lea rsi, [cmm_L_str_33]
        push 4
        pop rdx
        mov rdi, r14
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB43_4
        mov al, 1
        mov byte[open_file], al
        mov byte[autoclose+8], al
        add r14, 4
cmm_LBB43_19:
        xor r15d, r15d
cmm_LBB43_20:
        movzx eax, byte[r14 + r15]
        test eax, eax
        je cmm_LBB43_23
        cmp eax, 124
        je cmm_LBB43_24
        inc r15
        jmp cmm_LBB43_20
cmm_LBB43_23:
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        mov r15d, eax
        mov r12b, 1
        push 1
        pop r13
        jmp cmm_LBB43_25
cmm_LBB43_24:
        lea r13, [r14 + r15]
        inc r13
        xor r12d, r12d
cmm_LBB43_25:
        cmp r15, 3999
        ja cmm_LBB43_44
        mov eax, dword[ed+32]
        cmp r15, rax
        ja cmm_LBB43_44
        test r15, r15
        je cmm_LBB43_29
        lea rbx, [uEdit]
        mov rdi, rbx
        mov rsi, r14
        mov edx, r15d
        call _ZL6memmovmmj
        mov byte[r15 + rbx], 0
cmm_LBB43_29:
        test r12b, r12b
        je cmm_LBB43_34
        cmp byte[save_path_set], 0
        jne cmm_LBB43_37
        cmp byte[speed_test], 0
        jne cmm_LBB43_37
        mov rdi, qword[save_dir]
        call _ZL10dir_existsIPKcEbT_
        test al, al
        jne cmm_LBB43_37
        mov rsi, qword[save_dir]
        push 1
        pop rdi
        xor edx, edx
        xor ecx, ecx
        call _ZL11cmm_file_oplmmjm
        jmp cmm_LBB43_37
cmm_LBB43_4:
        lea rsi, [cmm_L_str_34]
        push 3
        pop rdx
        mov rdi, r14
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB43_7
        mov byte[autoclose+8], 1
        jmp cmm_LBB43_6
cmm_LBB43_34:
        cmp byte[r13], 0
        je cmm_LBB43_44
        lea rdi, [filepath]
        push -1
        pop r8
        mov esi, 4096
        mov rdx, r13
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB43_44
        mov byte[save_path_set], 1
cmm_LBB43_37:
        cmp byte[invisible], 0
        jne cmm_LBB43_42
        xor r12d, r12d
        push 13
        pop r14
        push 9
        pop r15
        mov rdi, r14
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        movzx r13d, ax
        add r13d, -526
        mov rdi, r14
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r14, rax
        shr r14d, 16
        add r14d, -251
        call _ZL6randomj
        add eax, 110
        mov dword[win_x], eax
        call _ZL6randomj
        add eax, 100
        mov dword[win_y], eax
        cmp dword[win_x], r13d
        jle cmm_LBB43_40
        test r13d, r13d
        cmovg r12d, r13d
        mov dword[win_x], r12d
cmm_LBB43_40:
        cmp eax, r14d
        jle cmm_LBB43_42
        xor eax, eax
        test r14d, r14d
        cmovg eax, r14d
        mov dword[win_y], eax
cmm_LBB43_42:
        cmp byte[uEdit], 0
        jne cmm_LBB43_45
        cmp byte[invisible], 1
        je cmm_LBB43_44
        lea rdi, [cmm_L_str_38]
        call _ZL17edit_box_set_textIPKcEvmT_
        jmp cmm_LBB43_55
cmm_LBB43_45:
        call _Z16StartDownloadingv
        jmp cmm_LBB43_55
cmm_LBB43_47:
        push 1
        pop rdi
        test al, 16
        jne cmm_LBB43_53
        bt eax, 11
        jb cmm_LBB43_66
        test al, 2
        jne cmm_LBB43_68
        test al, 1
        je cmm_LBB43_54
        call _Z15ProcessKeyPressv
        jmp cmm_LBB43_54
cmm_LBB43_52:
        movzx edi, word[rcx + rdi - 4]
cmm_LBB43_53:
        call _Z18ProcessButtonClicki
cmm_LBB43_54:
        call _Z15MonitorProgressv
cmm_LBB43_55:
        xor ebx, ebx
        cmp qword[http+8], 1
        setae r15b
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB43_65
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB43_58
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB43_58:
        mov bl, r15b
        lea r12, [2*rbx - 1]
        mov byte[_ZL17cmm_pending_mouse], 0
        mov r15d, dword[_ZL5mouse.2]
cmm_LBB43_59:
        test r15b, 7
        mov rdx, r12
        push 1
        pop rax
        cmovne rdx, rax
        mov esi, 2067
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r15b, 7
        je cmm_LBB43_75
        test rax, rax
        jne cmm_LBB43_75
        mov r13d, dword[_ZL5mouse.0]
        mov r14d, dword[_ZL5mouse.1]
        mov ebx, dword[_ZL5mouse.2]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp r13d, dword[_ZL5mouse.0]
        jne cmm_LBB43_67
        cmp r14d, dword[_ZL5mouse.1]
        jne cmm_LBB43_67
        mov eax, dword[_ZL5mouse.2]
        xor ebx, eax
        and ebx, 7
        and eax, 1792
        or eax, ebx
        jne cmm_LBB43_67
        test r12, r12
        push -1
        pop r12
        js cmm_LBB43_59
        jmp cmm_LBB43_54
cmm_LBB43_65:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB43_66:
        call _Z10DrawWindowv
        jmp cmm_LBB43_54
cmm_LBB43_67:
        mov byte[_ZL17cmm_pending_mouse], 1
cmm_LBB43_68:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        lea rdi, [_ZL11cmm_buttons]
        jne cmm_LBB43_70
cmm_LBB43_69:
        mov byte[_ZL17cmm_pending_mouse], 1
        call _ZL10cmm_canvasv
        mov edx, dword[_ZL5mouse.0]
        mov ecx, dword[_ZL5mouse.1]
        mov r8d, dword[_ZL5mouse.2]
        lea rdi, [ed]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        call qword[_ZL7cmm_box+40]
        jmp cmm_LBB43_54
cmm_LBB43_70:
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        imul rcx, rcx, 20
cmm_LBB43_71:
        test rcx, rcx
        je cmm_LBB43_69
        mov esi, eax
        sub esi, dword[rcx + rdi - 20]
        cmp esi, dword[rcx + rdi - 12]
        jae cmm_LBB43_74
        mov esi, edx
        sub esi, dword[rcx + rdi - 16]
        cmp esi, dword[rcx + rdi - 8]
        jb cmm_LBB43_52
cmm_LBB43_74:
        add rcx, -20
        jmp cmm_LBB43_71
cmm_LBB43_75:
        test rax, rax
        jns cmm_LBB43_47
        call _ZL11ExitProcessv
cmm_LBB43_7:
        lea rsi, [cmm_L_str_35]
        push 6
        pop rdx
        mov rdi, r14
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB43_11
cmm_LBB43_8:
        mov byte[speed_test], 1
        cmp byte[r14 + 5], 0
        jne cmm_LBB43_13
        lea rdi, [uEdit]
        lea rdx, [cmm_L_str_37]
        push -1
        pop r8
        mov esi, 4000
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB43_44
        add r14, 5
        jmp cmm_LBB43_19
cmm_LBB43_44:
        call _Z6DlExitv
cmm_LBB43_11:
        test r14, r14
        jne cmm_LBB43_14
        xor r14d, r14d
        jmp cmm_LBB43_19
cmm_LBB43_13:
        add r14, 6
        jmp cmm_LBB43_19
cmm_LBB43_14:
        xor eax, eax
        lea rcx, [cmm_L_str_36]
cmm_LBB43_15:
        mov dl, byte[r14 + rax]
        mov sil, byte[rax + rcx]
        test dl, dl
        je cmm_LBB43_18
        cmp dl, sil
        jne cmm_LBB43_18
        inc rax
        jmp cmm_LBB43_15
cmm_LBB43_18:
        cmp dl, sil
        je cmm_LBB43_8
        jmp cmm_LBB43_19
_ZL12cmm_load_inib:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_ini], 0
        jne cmm_LBB44_11
        lea rdx, [cmm_L_str_40]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB44_16
        mov rbx, rax
        lea rcx, [cmm_L_str_41]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB44_15
        mov qword[_ZL7cmm_ini+16], rax
        lea rcx, [cmm_L_str_42]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB44_15
        mov qword[_ZL7cmm_ini+32], rax
        lea rsi, [cmm_L_str_43]
        lea rdx, [_ZL7cmm_ini+24]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB44_15
        lea rcx, [cmm_L_str_44]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB44_15
        mov qword[_ZL7cmm_ini+48], rax
        lea rsi, [cmm_L_str_45]
        lea rdx, [_ZL7cmm_ini+40]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB44_15
        lea rsi, [cmm_L_str_46]
        lea rdx, [_ZL7cmm_ini+72]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB44_15
        lea rcx, [cmm_L_str_47]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB44_15
        mov qword[_ZL7cmm_ini+56], rax
        lea rcx, [cmm_L_str_48]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB44_15
        mov qword[_ZL7cmm_ini+64], rax
        mov qword[_ZL7cmm_ini], rbx
cmm_LBB44_11:
        cmp byte[_ZL7cmm_ini+8], 0
        jne cmm_LBB44_14
        call qword[_ZL7cmm_ini+16]
        test eax, eax
        jne cmm_LBB44_16
        mov byte[_ZL7cmm_ini+8], 1
cmm_LBB44_14:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB44_15:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB44_16:
        call _ZL11ExitProcessv
_ZL12cmm_load_boxi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB45_10
        lea rdx, [cmm_L_str_49]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB45_12
        mov rbx, rax
        lea rcx, [cmm_L_str_50]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB45_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_51]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB45_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_52]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB45_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_53]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB45_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_54]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB45_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_55]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB45_11
        lea rsi, [cmm_L_str_56]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB45_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB45_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB45_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB45_12:
        call _ZL11ExitProcessv
_ZL13cmm_load_httpi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL8cmm_http], 0
        jne cmm_LBB46_7
        lea rdx, [cmm_L_str_57]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB46_9
        mov rbx, rax
        lea rcx, [cmm_L_str_58]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB46_8
        mov qword[_ZL8cmm_http+8], rax
        lea rsi, [cmm_L_str_59]
        lea rdx, [_ZL8cmm_http+16]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPN10NativeHttp12K64HttpStateEEEblPKcRT_
        test al, al
        je cmm_LBB46_8
        lea rsi, [cmm_L_str_60]
        lea rdx, [_ZL8cmm_http+24]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPN10NativeHttp12K64HttpStateEEEblPKcRT_
        test al, al
        je cmm_LBB46_8
        lea rsi, [cmm_L_str_61]
        lea rdx, [_ZL8cmm_http+32]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPN10NativeHttp12K64HttpStateEEEblPKcRT_
        test al, al
        je cmm_LBB46_8
        mov qword[_ZL8cmm_http], rbx
cmm_LBB46_7:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB46_8:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB46_9:
        call _ZL11ExitProcessv
_ZL10dir_existsIPKcEbT_:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        mov rsi, rdi
        push 41
        pop rdi
        lea rdx, [rbp - 32]
        xor ecx, ecx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        sete al
        add rsp, 32
        pop rbp
        ret
_ZL6memmovmmj:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        cmp rdi, rsi
        jbe cmm_LBB48_1
        mov rdx, rcx
cmm_LBB48_5:
        sub rdx, 1
        jb cmm_LBB48_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB48_5
cmm_LBB48_1:
        xor edx, edx
cmm_LBB48_2:
        cmp rcx, rdx
        je cmm_LBB48_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB48_2
cmm_LBB48_7:
        pop rbp
        ret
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
_ZL6randomj:
        cmp byte[_ZL10cmm_seeded], 1
        jne cmm_LBB50_2
        mov ecx, dword[_ZL11__generator]
        jmp cmm_LBB50_3
cmm_LBB50_2:
        push rbp
        mov rbp, rsp
        call cmm_ticks
        mov rcx, rax
        mov dword[_ZL11__generator], ecx
        mov byte[_ZL10cmm_seeded], 1
        pop rbp
cmm_LBB50_3:
        rdtsc
        shl rdx, 32
        or rdx, rax
        shr rdx, 32
        xor eax, edx
        not eax
        rol ecx, 29
        xor ecx, -559038737
        add ecx, eax
        mov dword[_ZL11__generator], ecx
        add eax, ecx
        mov ecx, 300
        xor edx, edx
        div ecx
        mov eax, edx
        ret
_ZL9cmm_writeiiijPKcij:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 60], r9d
        mov dword[rbp - 64], ecx
        mov qword[rbp - 80], r8
        test r8, r8
        setne cl
        mov dword[rbp - 52], esi
        cmp esi, dword[frame_h]
        setl sil
        mov eax, dword[frame_w]
        mov dword[rbp - 44], edi
        cmp edi, eax
        setl dil
        and dil, sil
        and dil, cl
        cmp dil, 1
        jne cmm_LBB51_14
        mov ebx, edx
        and ebx, 15
        inc ebx
        and edx, 16
        mov esi, edx
        shr esi, 3
        add esi, 6
        test edx, edx
        push 9
        pop rcx
        push 16
        pop rdx
        cmove edx, ecx
        lea rcx, [cmm_font6]
        lea rdi, [cmm_font8]
        cmove rdi, rcx
        mov qword[rbp - 96], rdi
        mov dword[rbp - 68], esi
        imul esi, ebx
        mov dword[rbp - 48], esi
        mov qword[rbp - 88], rdx
        mov ecx, edx
        imul ecx, ebx
        mov dword[rbp - 56], ecx
cmm_LBB51_2:
        mov rcx, qword[rbp - 80]
        movzx ecx, byte[rcx]
        test rcx, rcx
        je cmm_LBB51_14
        cmp dword[rbp - 44], eax
        jge cmm_LBB51_14
        mov r14, rcx
        cmp dword[rbp - 60], 0
        je cmm_LBB51_6
        mov edi, dword[rbp - 44]
        mov esi, dword[rbp - 52]
        mov edx, dword[rbp - 48]
        mov ecx, dword[rbp - 56]
        mov r8d, dword[rbp + 16]
        call _ZL7DrawBariiiij
cmm_LBB51_6:
        inc qword[rbp - 80]
        imul r14, qword[rbp - 88]
        add r14, qword[rbp - 96]
        mov qword[rbp - 104], r14
        xor ecx, ecx
cmm_LBB51_7:
        cmp rcx, qword[rbp - 88]
        je cmm_LBB51_15
        mov rax, qword[rbp - 104]
        movzx r15d, byte[rax + rcx]
        mov r14d, ebx
        mov qword[rbp - 112], rcx
        imul r14d, ecx
        add r14d, dword[rbp - 52]
        xor r12d, r12d
        mov r13d, dword[rbp - 44]
cmm_LBB51_9:
        cmp dword[rbp - 68], r12d
        je cmm_LBB51_10
        bt r15d, r12d
        jae cmm_LBB51_13
        mov edi, r13d
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        mov r8d, dword[rbp - 64]
        call _ZL7DrawBariiiij
cmm_LBB51_13:
        inc r12d
        add r13d, ebx
        jmp cmm_LBB51_9
cmm_LBB51_10:
        mov rcx, qword[rbp - 112]
        inc rcx
        jmp cmm_LBB51_7
cmm_LBB51_15:
        mov eax, dword[rbp - 48]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB51_2
cmm_LBB51_14:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL10cmm_canvasv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL12cmm_load_boxi
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        and dword[rsp], 0
        xor r9d, r9d
        call _ZL9cmm_writeiiijPKcij
        add rsp, 16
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
cmm_LBB54_1:
        cmp rcx, rdi
        jae cmm_LBB54_4
        cmp ebx, 22
        je cmm_LBB54_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB54_1
cmm_LBB54_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB54_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB54_11
cmm_LBB54_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB54_7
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
        js cmm_LBB54_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB54_10
cmm_LBB54_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB54_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB54_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB54_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB54_11
        align 2, 0x90
_ZN5_http5hfreeEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi + 8]
        test rdi, rdi
        je cmm_LBB55_6
        call qword[_ZL8cmm_http+32]
        mov rax, qword[rbx + 8]
        test rax, rax
        je cmm_LBB55_3
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB55_3:
        mov rax, qword[rbx + 32]
        test rax, rax
        je cmm_LBB55_5
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB55_5:
        and byte[rbx + 48], -33
        and qword[rbx + 32], 0
        and qword[rbx + 8], 0
        and dword[rbx + 28], 0
        and dword[rbx + 52], 0
cmm_LBB55_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB56_2
        mov qword[rbx], rax
cmm_LBB56_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB57_2
        mov qword[rbx], rax
cmm_LBB57_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_importIPFiPN10NativeHttp12K64HttpStateEEEblPKcRT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_2
        mov qword[rbx], rax
cmm_LBB58_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB59_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB59_2:
        push rbp
        mov rbp, rsp
        push 3
        pop rdi
        call cmm_read_input
        movsx ecx, ax
        mov dword[_ZL5mouse.0], ecx
        mov ecx, eax
        sar ecx, 16
        mov dword[_ZL5mouse.1], ecx
        shr rax, 32
        mov dword[_ZL5mouse.2], eax
        pop rbp
        ret
        align 2, 0x90
_ZN5_http5beginEmPKhjb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, r8d
        mov r13d, ecx
        mov r15, rdx
        mov r14, rsi
        mov rbx, rdi
        call _ZL13cmm_load_httpi
        cmp qword[rbx + 8], 0
        je cmm_LBB60_2
        mov rdi, rbx
        call _ZN5_http4stopEv
cmm_LBB60_2:
        mov qword[rbx], r14
        and qword[rbx + 24], 0
        and qword[rbx + 16], 0
        and qword[rbx + 48], 0
        and qword[rbx + 32], 0
        test r14, r14
        je cmm_LBB60_3
        mov dword[rbp - 44], r13d
        mov edi, 36904
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB60_5
        mov r13, rax
        mov rdi, rax
        mov rsi, r14
        call qword[_ZL8cmm_http+8]
        test eax, eax
        js cmm_LBB60_7
        mov qword[rbx + 8], r13
        movzx r8d, r12b
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r15
        mov ecx, dword[rbp - 44]
        call _ZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjb
        test al, al
        je cmm_LBB60_10
        mov rdi, r13
        call qword[_ZL8cmm_http+16]
        test eax, eax
        js cmm_LBB60_10
        mov dword[rbx + 28], 1
        mov rax, qword[rbx + 8]
        jmp cmm_LBB60_12
cmm_LBB60_5:
        mov dword[rbx + 48], 131072
        jmp cmm_LBB60_3
cmm_LBB60_10:
        mov rdi, rbx
        call _ZN5_http4stopEv
        jmp cmm_LBB60_3
cmm_LBB60_7:
        mov eax, dword[r13 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r13], rdx
        mov qword[rcx + 8*rax], r13
cmm_LBB60_3:
        xor eax, eax
cmm_LBB60_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov qword[rbp - 72], rsi
        mov rax, qword[rsi]
        mov qword[rbp - 56], rax
        mov eax, dword[rsi + 12]
        add eax, -2
        mov dword[rbp - 44], eax
        test r8d, r8d
        je cmm_LBB61_6
        cmp eax, dword[rsi + 8]
        jae cmm_LBB61_2
        mov eax, eax
cmm_LBB61_4:
        cmp rax, 3
        jbe cmm_LBB61_5
        mov r9, qword[rbp - 56]
        lea r10, [rax - 1]
        mov esi, r10d
        mov sil, byte[r9 + rsi]
        mov byte[r9 + rax], sil
        mov rax, r10
        jmp cmm_LBB61_4
cmm_LBB61_5:
        inc dword[rbp - 44]
        mov rax, qword[rbp - 56]
        mov byte[rax], 80
        mov rax, qword[rbp - 56]
        mov byte[rax + 1], 79
        mov rax, qword[rbp - 56]
        mov byte[rax + 2], 83
        mov rax, qword[rbp - 56]
        mov byte[rax + 3], 84
cmm_LBB61_6:
        mov dword[rbp - 76], r8d
        mov dword[rbp - 60], ecx
        mov qword[rbp - 88], rdx
        lea rax, [rbp - 44]
        lea r12, [rbp - 112]
        mov qword[r12], rax
        lea rax, [rbp - 72]
        mov qword[r12 + 8], rax
        lea rax, [rbp - 56]
        mov qword[r12 + 16], rax
        mov rax, qword[rdi + 40]
        test rax, rax
        lea r13, [cmm_L_str_65]
        cmovne r13, rax
        lea rsi, [cmm_L_str_66]
        lea r14, [cmm_L_str_67]
        lea r15, [cmm_L_str_68]
        push 1
        pop rbx
cmm_LBB61_7:
        cmp byte[r13], 0
        je cmm_LBB61_25
        mov rdi, r13
        call _ZL9cmm_fieldPKcS0_
        test al, al
        jne cmm_LBB61_2
        mov rdi, r13
        mov rsi, r14
        call _ZL9cmm_fieldPKcS0_
        test al, al
        jne cmm_LBB61_2
        mov rdi, r13
        mov rsi, r15
        call _ZL9cmm_fieldPKcS0_
        test al, al
        jne cmm_LBB61_2
        mov rdi, r13
        lea rsi, [cmm_L_str_69]
        call _ZL9cmm_fieldPKcS0_
        test al, al
        jne cmm_LBB61_2
        xor r15d, r15d
        xor r14d, r14d
cmm_LBB61_13:
        movzx eax, byte[r13]
        cmp eax, 58
        je cmm_LBB61_19
        test eax, eax
        je cmm_LBB61_21
        cmp eax, 10
        je cmm_LBB61_21
        cmp eax, 13
        je cmm_LBB61_21
        test r14b, 1
        mov r14b, 1
        jne cmm_LBB61_20
        xor r14d, r14d
        cmp al, 33
        jb cmm_LBB61_42
        jmp cmm_LBB61_20
cmm_LBB61_19:
        test r15, r15
        movzx r14d, r14b
        cmovne r14d, ebx
cmm_LBB61_20:
        inc r13
        movsx esi, al
        mov rdi, r12
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        dec r15
        test al, al
        je cmm_LBB61_2
        jmp cmm_LBB61_13
cmm_LBB61_21:
        test r14b, 1
        je cmm_LBB61_2
        mov rdi, r12
        push 13
        pop rsi
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB61_2
        mov rdi, r12
        push 10
        pop rsi
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB61_2
        xor eax, eax
        cmp byte[r13], 13
        sete al
        xor ecx, ecx
        cmp byte[r13 + rax], 10
        sete cl
        add r13, rax
        add r13, rcx
        lea rsi, [cmm_L_str_66]
        lea r14, [cmm_L_str_67]
        lea r15, [cmm_L_str_68]
        jmp cmm_LBB61_7
cmm_LBB61_25:
        cmp byte[rbp - 76], 0
        je cmm_LBB61_36
        xor r14d, r14d
        lea r15, [cmm_L_str_70]
        lea rbx, [rbp - 112]
cmm_LBB61_27:
        cmp r14, 65
        je cmm_LBB61_29
        movsx esi, byte[r14 + r15]
        inc r14
        mov rdi, rbx
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB61_2
        jmp cmm_LBB61_27
cmm_LBB61_29:
        mov rax, qword[rbp - 72]
        mov edi, dword[rbp - 60]
        cmp edi, dword[rax + 8]
        ja cmm_LBB61_2
        test edi, edi
        setne al
        cmp qword[rbp - 88], 0
        sete cl
        test cl, al
        jne cmm_LBB61_2
        call _ZL4itoai
        mov rbx, rax
        lea r14, [rbp - 112]
cmm_LBB61_32:
        mov al, byte[rbx]
        test al, al
        je cmm_LBB61_34
        inc rbx
        movsx esi, al
        mov rdi, r14
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB61_2
        jmp cmm_LBB61_32
cmm_LBB61_34:
        lea rdi, [rbp - 112]
        push 13
        pop rsi
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB61_2
        lea rdi, [rbp - 112]
        push 10
        pop rsi
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB61_2
cmm_LBB61_36:
        lea rdi, [rbp - 112]
        push 13
        pop rsi
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB61_2
        lea rdi, [rbp - 112]
        push 10
        pop rsi
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB61_2
        mov rax, qword[rbp - 72]
        mov eax, dword[rax + 8]
        sub eax, dword[rbp - 44]
        mov ecx, dword[rbp - 60]
        cmp ecx, eax
        jbe cmm_LBB61_39
cmm_LBB61_2:
        xor r14d, r14d
cmm_LBB61_42:
        mov eax, r14d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB61_39:
        mov eax, ecx
        xor ecx, ecx
        mov r9, qword[rbp - 88]
cmm_LBB61_40:
        cmp rax, rcx
        je cmm_LBB61_41
        mov dl, byte[r9 + rcx]
        mov rsi, qword[rbp - 56]
        mov edi, dword[rbp - 44]
        lea r8d, [rdi + 1]
        mov dword[rbp - 44], r8d
        mov byte[rsi + rdi], dl
        inc rcx
        jmp cmm_LBB61_40
cmm_LBB61_41:
        mov eax, dword[rbp - 44]
        mov rcx, qword[rbp - 72]
        mov dword[rcx + 12], eax
        mov r14b, 1
        jmp cmm_LBB61_42
_ZL9cmm_fieldPKcS0_:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
cmm_LBB62_1:
        mov dl, byte[rsi + rcx]
        movzx r8d, byte[rdi + rcx]
        test dl, dl
        je cmm_LBB62_6
        xor eax, eax
        test r8d, r8d
        je cmm_LBB62_7
        cmp r8d, 58
        je cmm_LBB62_7
        lea eax, [r8 - 65]
        mov r9d, r8d
        or r9b, 32
        cmp al, 26
        movzx eax, r9b
        cmovae eax, r8d
        lea r8d, [rdx - 65]
        movzx r9d, dl
        or dl, 32
        cmp r8b, 26
        movzx edx, dl
        cmovae edx, r9d
        inc rcx
        cmp al, dl
        je cmm_LBB62_1
        xor eax, eax
        jmp cmm_LBB62_7
cmm_LBB62_6:
        cmp r8d, 58
        sete al
cmm_LBB62_7:
        pop rbp
        ret
        align 2, 0x90
_ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        mov rdx, qword[rdi + 8]
        mov eax, dword[rcx]
        mov rdx, qword[rdx]
        mov edx, dword[rdx + 8]
        cmp eax, edx
        jae cmm_LBB63_2
        mov rdi, qword[rdi + 16]
        mov rdi, qword[rdi]
        lea r8d, [rax + 1]
        mov dword[rcx], r8d
        mov byte[rdi + rax], sil
cmm_LBB63_2:
        cmp eax, edx
        setb al
        pop rbp
        ret
cmm_L_str:
        db 97,112,112,46,105,110,105,0
cmm_L_str_1:
        db 87,101,98,86,105,101,119,0
cmm_L_str_2:
        db 112,114,111,120,121,95,97,100,100,114,101,115,115,0
cmm_L_str_3:
        db 68,111,119,110,108,111,97,100,105,110,103,46,46,46,32,0
cmm_L_str_4:
        db 46,0
cmm_L_str_5:
        db 32,77,66,32,114,101,99,101,105,118,101,100,32,40,0
cmm_L_str_6:
        db 32,75,66,47,115,41,32,32,32,32,0
cmm_L_str_7:
        db 68,111,119,110,108,111,97,100,32,77,97,110,97,103,101,114,0
cmm_L_str_8:
        db 67,97,110,99,101,108,0
cmm_L_str_9:
        db 79,112,101,110,32,102,105,108,101,0
cmm_L_str_10:
        db 32,83,104,111,119,32,105,110,32,102,111,108,100,101,114,32,0
cmm_L_str_11:
        db 78,101,119,32,100,111,119,110,108,111,97,100,0
cmm_L_str_12:
        db 68,111,119,110,108,111,97,100,0
cmm_L_str_13:
        db 68,111,119,110,108,111,97,100,32,116,111,58,0
cmm_L_str_14:
        db 82,101,97,100,121,32,116,111,32,100,111,119,110,108,111,97,100,32,94,95,94,0
cmm_L_str_15:
        db 104,116,116,112,115,58,47,47,0
cmm_L_str_16:
        db 72,84,84,80,83,32,114,101,113,117,105,114,101,115,32,112,114,111,120,121,95,97,100,100,114,101,115,115,32,105,110,32,97,112,112,46,105,110,105,0
cmm_L_str_17:
        db 69,114,114,111,114,32,119,104,105,108,101,32,115,116,97,114,116,105,110,103,32,100,111,119,110,108,111,97,100,0
cmm_L_str_18:
        db 68,111,119,110,108,111,97,100,105,110,103,46,46,46,0
cmm_L_str_19:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,102,105,108,101,0
cmm_L_str_20:
        db 47,83,89,83,47,64,79,80,69,78,0
cmm_L_str_21:
        db 68,111,119,110,108,111,97,100,32,99,111,109,112,108,101,116,101,100,32,115,117,99,99,101,115,115,102,117,108,108,121,46,0
cmm_L_str_22:
        db 68,111,119,110,108,111,97,100,32,105,110,116,101,114,114,117,112,116,101,100,44,32,110,111,116,104,105,110,103,32,115,97,118,101,100,46,0
cmm_L_str_23:
        db 67,111,117,108,100,32,110,111,116,32,119,114,105,116,101,32,102,105,108,101,0
cmm_L_str_24:
        db 73,110,118,97,108,105,100,32,111,114,32,101,120,99,101,115,115,105,118,101,32,114,101,100,105,114,101,99,116,115,0
cmm_L_str_25:
        db 67,97,110,110,111,116,32,102,111,108,108,111,119,32,114,101,100,105,114,101,99,116,0
cmm_L_str_26:
        db 72,84,84,80,32,101,114,114,111,114,44,32,110,111,116,104,105,110,103,32,115,97,118,101,100,46,0
cmm_L_str_27:
        db 47,80,82,79,71,82,65,77,83,47,69,79,76,73,84,69,46,66,73,78,0
cmm_L_str_28:
        db 47,116,109,112,48,47,49,0
cmm_L_str_29:
        db 47,116,109,112,48,47,49,47,68,111,119,110,108,111,97,100,115,0
cmm_L_str_30:
        db 47,68,111,119,110,108,111,97,100,115,0
cmm_L_str_31:
        db 67,108,111,115,101,32,116,104,105,115,32,119,105,110,100,111,119,32,119,104,101,110,32,100,111,119,110,108,111,97,100,32,99,111,109,112,108,101,116,101,115,0
cmm_L_str_32:
        db 45,105,32,0
cmm_L_str_33:
        db 45,101,111,32,0
cmm_L_str_34:
        db 45,101,32,0
cmm_L_str_35:
        db 45,116,101,115,116,32,0
cmm_L_str_36:
        db 45,116,101,115,116,0
cmm_L_str_37:
        db 104,116,116,112,58,47,47,107,111,108,105,98,114,105,111,115,46,111,114,103,47,115,112,101,101,100,116,101,115,116,47,49,48,48,77,66,46,122,105,112,0
cmm_L_str_38:
        db 104,116,116,112,58,47,47,0
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_39:
        db 114,101,115,112,111,110,115,101,95,116,97,114,103,101,116,0
cmm_L_str_40:
        db 47,76,73,66,47,76,73,66,73,78,73,46,75,54,52,0
cmm_L_str_41:
        db 108,105,98,95,105,110,105,116,0
cmm_L_str_42:
        db 105,110,105,95,103,101,116,95,115,116,114,0
cmm_L_str_43:
        db 105,110,105,95,103,101,116,95,105,110,116,0
cmm_L_str_44:
        db 105,110,105,95,115,101,116,95,115,116,114,0
cmm_L_str_45:
        db 105,110,105,95,115,101,116,95,105,110,116,0
cmm_L_str_46:
        db 105,110,105,95,103,101,116,95,99,111,108,111,114,0
cmm_L_str_47:
        db 105,110,105,95,101,110,117,109,95,107,101,121,115,0
cmm_L_str_48:
        db 105,110,105,95,101,110,117,109,95,115,101,99,116,105,111,110,115,0
cmm_L_str_49:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_50:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_51:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_52:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_53:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_54:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_55:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_56:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_57:
        db 47,76,73,66,47,72,84,84,80,46,75,54,52,0
cmm_L_str_58:
        db 112,114,101,112,97,114,101,0
cmm_L_str_59:
        db 115,116,97,114,116,0
cmm_L_str_60:
        db 114,101,99,101,105,118,101,0
cmm_L_str_61:
        db 115,116,111,112,0
cmm_L_str_62:
        db 47,107,111,108,105,98,114,105,111,115,47,115,101,116,116,105,110,103,115,47,0
cmm_L_str_63:
        db 47,115,121,115,47,83,69,84,84,73,78,71,83,47,0
cmm_L_str_64:
        db 47,83,69,84,84,73,78,71,83,47,0
        align 16
cmm_L__const__ZL11cmm_get_iniILm256EEPcRAT__cPKc_dirs:
        dq cmm_L_str_62
        dq cmm_L_str_63
        dq cmm_L_str_64
cmm_L_str_65:
        db 65,99,99,101,112,116,45,76,97,110,103,117,97,103,101,58,32,101,110,10,0
cmm_L_str_66:
        db 72,111,115,116,0
cmm_L_str_67:
        db 67,111,110,110,101,99,116,105,111,110,0
cmm_L_str_68:
        db 67,111,110,116,101,110,116,45,76,101,110,103,116,104,0
cmm_L_str_69:
        db 84,114,97,110,115,102,101,114,45,69,110,99,111,100,105,110,103,0
cmm_L_str_70:
        db 67,111,110,116,101,110,116,45,84,121,112,101,58,32,97,112,112,108,105,99,97,116,105,111,110,47,120,45,119,119,119,45,102,111,114,109,45,117,114,108,101,110,99,111,100,101,100,13,10,67,111,110,116,101,110,116,45,76,101,110,103,116,104,58,32,0
align 16
cmm_initial:
        dl_shared = cmm_rw + ($ - cmm_initial)
        db 68,76,0
        align 8
        ed = cmm_rw + ($ - cmm_initial)
        dd 496
        dd 15
        dd 20
        dd 16777215
        dd 9744078
        dd 16777215
        dd 16777215
        dd 268435456
        dd 3998
        db 4 dup 0
        dq uEdit
        dq 0
        dd 16386
        dd 19
        dd 19
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        align 4
        pb = cmm_rw + ($ - cmm_initial)
        dd 0
        dd 15
        dd 52
        dd 496
        dd 17
        dd 0
        dd 0
        dd 0
        dd 16777215
        dd 0
        dd 0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
rgb:
        rb 3
        align 8
_ZZN8checkbox4drawEjjE13checkbox_flag:
        rb 8
        align 4
_ZL2sc:
        rb 40
        align 16
uEdit:
        rb 4000
        align 4
_ZL3EAX:
        rb 4
        align 16
settings_file:
        rb 256
        align 16
proxy_address:
        rb 256
        align 8
ini:
        rb 16
        align 8
http:
        rb 56
        align 8
autoclose:
        rb 24
        align 16
received_status:
        rb 70
        align 8
speed_time:
        dq 0
        align 4
netdata_received:
        dd 0
        align 4
speed:
        dd 0
        align 16
filepath:
        rb 4096
        align 8
save_dir:
        dq 0
        align 8
active_status:
        dq 0
invisible:
        db 0
open_file:
        db 0
save_path_set:
        db 0
staged:
        db 0
complete:
        db 0
speed_test:
        db 0
        align 4
redirect_count:
        dd 0
        align 4
attempt:
        dd 0
        align 4
win_x:
        dd 0
        align 4
win_y:
        dd 0
        align 8
start_time:
        dq 0
        align 8
last_draw:
        dq 0
        align 4
_ZL9cmm_count:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 4
_ZL9cmm_dirty:
        rb 1
        align 8
_ZL7cmm_key:
        rb 8
        align 1
_ZL12key_scancode:
        rb 1
        align 8
_ZL7cmm_box:
        rb 64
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
_ZL7cmm_ini:
        rb 80
        align 1
_ZZL4itoaiE3buf:
        rb 12
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
        align 8
_ZL8cmm_http:
        rb 48
        align 4
_ZL10cmm_seeded:
        rb 1
        align 4
_ZL11__generator:
        rb 4
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 4
_ZL5mouse.0:
        rb 4
        align 4
_ZL5mouse.1:
        rb 4
        align 4
_ZL5mouse.2:
        rb 4
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
