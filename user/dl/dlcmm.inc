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
        push 16
        pop rcx
        mov edi, r12d
        mov esi, r15d
        mov r8d, r13d
        call _ZL18DefineHiddenButtoniiiij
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
_ZL18DefineHiddenButtoniiiij:
        push rbp
        mov rbp, rsp
        or r8d, 1073741824
        xor r9d, r9d
        pop rbp
        jmp _ZL12DefineButtoniiiijj
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB8_1
        push -1
        pop rax
cmm_LBB8_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB8_3
        jmp cmm_LBB8_4
cmm_LBB8_1:
        xor eax, eax
cmm_LBB8_4:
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
        js cmm_LBB9_1
        mov r15d, edx
        test edx, edx
        jle cmm_LBB9_19
        mov r14d, ecx
        mov r12d, esi
        mov r13d, edi
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB9_8:
        cmp rax, rcx
        je cmm_LBB9_11
        cmp dword[rdx], ebx
        je cmm_LBB9_12
        inc rcx
        add rdx, 20
        jmp cmm_LBB9_8
cmm_LBB9_1:
        mov eax, dword[_ZL9cmm_count]
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB9_2:
        cmp rax, rcx
        je cmm_LBB9_18
        mov edi, dword[rcx + rdx + 16]
        xor edi, ebx
        test edi, 16777215
        je cmm_LBB9_5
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
cmm_LBB9_5:
        add rcx, 20
        jmp cmm_LBB9_2
cmm_LBB9_18:
        mov dword[_ZL9cmm_count], esi
        jmp cmm_LBB9_19
cmm_LBB9_11:
        mov ecx, eax
cmm_LBB9_12:
        cmp ecx, 512
        je cmm_LBB9_19
        cmp ecx, eax
        jne cmm_LBB9_15
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB9_15:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov dword[rax + rcx], r13d
        mov dword[rax + rcx + 4], r12d
        mov dword[rax + rcx + 8], r15d
        mov dword[rax + rcx + 12], r14d
        mov dword[rax + rcx + 16], ebx
        cmp ebx, 1073741823
        ja cmm_LBB9_19
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, r9d
        call _ZL7DrawBariiiij
        cmp ebx, 536870911
        ja cmm_LBB9_19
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
cmm_LBB9_19:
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
        jne cmm_LBB11_4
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
cmm_LBB11_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB11_6
        jmp cmm_LBB11_3
cmm_LBB11_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB11_6:
        cmp r11, rdx
        jl cmm_LBB11_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB11_2
cmm_LBB11_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB11_4:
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
        call _ZL6GetKeyv
        call _ZL12edit_box_keym
        mov eax, dword[_ZL3EAX]
        shr eax, 16
        mov dword[_ZL3EAX], eax
        cmp al, 28
        jne cmm_LBB14_2
        push 2
        pop rdi
        call _Z18ProcessButtonClicki
        mov al, byte[_ZL3EAX]
cmm_LBB14_2:
        cmp al, 1
        jne cmm_LBB14_3
        push 3
        pop rdi
        pop rbp
        jmp _Z18ProcessButtonClicki
cmm_LBB14_3:
        pop rbp
        ret
_ZL6GetKeyv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call cmm_box_event
        mov r14, rax
        mov qword[_ZL7cmm_key], rax
        mov rbx, rax
        shr rbx, 32
        mov edi, 255
        and ebx, edi
        mov dword[_ZL12key_scancode], ebx
        and edi, r14d
        mov esi, ebx
        call _ZL17cmm_key_characterhh
        shr r14, 56
        movzx eax, al
        shl eax, 8
        cmp ebx, 28
        mov ecx, 3328
        cmovne ecx, eax
        test r14b, 1
        cmove ecx, eax
        cmp ebx, 53
        mov eax, 12032
        cmovne eax, ecx
        test r14b, 1
        cmove eax, ecx
        shl ebx, 16
        or ebx, eax
        mov dword[_ZL11key_editbox], ebx
        mov dword[_ZL3EAX], ebx
        pop rbx
        pop r14
        pop rbp
        ret
_ZL12edit_box_keym:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12d, dword[_ZL11key_editbox]
        mov r15d, r12d
        shr r15d, 16
        mov ebx, r12d
        shr ebx, 8
        mov r13d, ebx
        and r13d, 255
        je cmm_LBB16_1
        xor r14d, r14d
        xor edi, edi
        mov esi, r15d
        call _ZL17cmm_key_characterhh
        cmp al, bl
        cmove r13d, r14d
        jmp cmm_LBB16_3
cmm_LBB16_1:
        xor r13d, r13d
cmm_LBB16_3:
        call _ZL11edit_canvasm
        mov rbx, rax
        mov rax, qword[_ZL7cmm_key]
        mov rcx, rax
        shr rcx, 40
        mov esi, dword[ed+56]
        mov r14d, esi
        and r14d, 65536
        shr eax, 8
        and eax, 2097151
        cmove eax, r13d
        cmp r12d, dword[_ZL11key_editbox]
        cmovne eax, r13d
        test r14d, r14d
        cmove eax, r13d
        mov edi, ecx
        and edi, 12
        xor edi, 4
        mov rdx, qword[ed+40]
        test rdx, rdx
        setne r8b
        mov r9d, esi
        and r9d, 2050
        xor r9d, 2
        or r9d, edi
        sete dil
        and dil, r8b
        cmp dil, 1
        jne cmm_LBB16_45
        lea edi, [r15 - 45]
        cmp edi, 1
        ja cmm_LBB16_13
        test sil, 4
        je cmm_LBB16_43
        mov eax, dword[ed+64]
        movzx ecx, word[ed+76]
        cmp eax, ecx
        je cmm_LBB16_43
        mov esi, dword[ed+60]
        cmp esi, ecx
        jb cmm_LBB16_43
        cmp eax, esi
        ja cmm_LBB16_43
        cmp esi, dword[ed+32]
        ja cmm_LBB16_43
        mov esi, eax
        sub esi, ecx
        mov edi, ecx
        cmovb edi, eax
        add rdx, rdi
        sub ecx, eax
        cmovb ecx, esi
        shr r14d, 16
        xor r14, 1
        push 13
        pop rdi
        mov esi, 131
        mov r8, r14
        call cmm_call
        cmp r15d, 45
        jne cmm_LBB16_43
        test rax, rax
        jne cmm_LBB16_43
        mov rax, qword[_ZL7cmm_box+24]
        lea rdi, [ed]
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
cmm_LBB16_13:
        cmp r15d, 47
        jne cmm_LBB16_45
        lea rdi, [rbp - 64]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB16_43
        mov r12, rax
        sub r12d, 1
        jb cmm_LBB16_43
        mov rcx, qword[rbp - 64]
        lea r8, [rbp - 56]
        mov edi, r12d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        mov r13, rax
        add rax, -8388609
        cmp rax, -8388608
        jb cmm_LBB16_43
        cmp r13, 196605
        ja cmm_LBB16_43
        mov eax, dword[rbp - 56]
        and eax, -5
        jne cmm_LBB16_43
        lea rdi, [r13 + 13]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB16_43
        mov r15, rax
        mov rsi, rax
        add rsi, 12
        mov rcx, qword[rbp - 64]
        lea r8, [rbp - 56]
        mov edi, r12d
        mov qword[rbp - 48], rsi
        mov rdx, r13
        call cmm_clip_read
        cmp rax, r13
        jne cmm_LBB16_42
        lea eax, [r13 + 12]
        mov dword[r15], eax
        mov ecx, dword[rbp - 56]
        test ecx, ecx
        je cmm_LBB16_24
        cmp ecx, 4
        mov rdi, qword[rbp - 48]
        jne cmm_LBB16_25
        push 1
        pop rax
        jmp cmm_LBB16_26
cmm_LBB16_45:
        movzx r8d, cl
        mov r9, qword[_ZL7cmm_box+32]
        lea rdi, [ed]
        mov rsi, rbx
        mov edx, eax
        mov ecx, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp r9
cmm_LBB16_24:
        xor eax, eax
        mov rdi, qword[rbp - 48]
        jmp cmm_LBB16_26
cmm_LBB16_25:
        xor eax, eax
        cmp ecx, 1
        sete al
        xor eax, 3
cmm_LBB16_26:
        mov dword[r15 + 4], eax
        mov edx, dword[rbp - 52]
        mov dword[r15 + 8], edx
        mov byte[r15 + r13 + 12], 0
        mov eax, dword[r15]
        mov r13d, eax
        add r13d, -12
        je cmm_LBB16_27
        add eax, -13
        cmp byte[rdi + rax], 0
        cmove r13d, eax
        jmp cmm_LBB16_29
cmm_LBB16_27:
        xor r13d, r13d
cmm_LBB16_29:
        test r14d, r14d
        je cmm_LBB16_39
        test edx, edx
        je cmm_LBB16_38
        lea eax, [r13 - 1]
        cmp eax, dword[ed+32]
        jae cmm_LBB16_42
        mov r12d, r13d
        imul rdi, r12, 6
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB16_42
        mov r14, rax
        xor eax, eax
        mov rdx, qword[rbp - 48]
cmm_LBB16_34:
        cmp r12, rax
        je cmm_LBB16_35
        mov cl, byte[rdx + rax]
        mov byte[r14 + rax], cl
        inc rax
        jmp cmm_LBB16_34
cmm_LBB16_39:
        mov esi, r13d
        call _ZL10cmm_to_oemPcjj
        mov rcx, rax
        jmp cmm_LBB16_40
cmm_LBB16_38:
        mov ecx, r13d
cmm_LBB16_40:
        test rcx, rcx
        jle cmm_LBB16_42
        lea rdi, [ed]
        mov rsi, rbx
        mov rdx, qword[rbp - 48]
        call qword[_ZL7cmm_box+24]
        jmp cmm_LBB16_42
cmm_LBB16_35:
        lea eax, [r13 + 2*r13]
        mov rsi, r14
        add rsi, rax
        mov ecx, dword[r15 + 8]
        mov rdi, r14
        mov edx, r13d
        call cmm_clip_expand
        test rax, rax
        jle cmm_LBB16_37
        lea rdi, [ed]
        mov rsi, rbx
        mov rdx, r14
        mov ecx, eax
        call qword[_ZL7cmm_box+24]
cmm_LBB16_37:
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
cmm_LBB16_42:
        mov eax, dword[r15 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r15], rdx
        mov qword[rcx + 8*rax], r15
cmm_LBB16_43:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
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
        je cmm_LBB17_1
cmm_LBB17_22:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB17_1:
        cmp ebx, 2
        je cmm_LBB17_13
        cmp ebx, 3
        je cmm_LBB17_17
        cmp ebx, 4
        je cmm_LBB17_21
        cmp ebx, 5
        je cmm_LBB17_14
        cmp ebx, 6
        je cmm_LBB17_19
        cmp ebx, 7
        je cmm_LBB17_10
        cmp ebx, 8
        je cmm_LBB17_12
        cmp ebx, 1
        jne cmm_LBB17_22
        jmp cmm_LBB17_9
cmm_LBB17_12:
        push 1
        pop rdi
        jmp cmm_LBB17_11
cmm_LBB17_19:
        xor eax, eax
        mov byte[open_file], al
        mov byte[save_path_set], al
        mov byte[speed_test], al
        and dword[image_action], 0
        jmp cmm_LBB17_20
cmm_LBB17_10:
        xor edi, edi
cmm_LBB17_11:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z17ChooseDestinationb
cmm_LBB17_13:
        cmp byte[complete], 1
        jne cmm_LBB17_16
cmm_LBB17_14:
        lea rdx, [cmm_L_str_34]
        jmp cmm_LBB17_15
cmm_LBB17_21:
        lea rdx, [cmm_L_str_46]
cmm_LBB17_15:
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
cmm_LBB17_17:
        cmp qword[http+8], 0
        je cmm_LBB17_9
        call _Z15StopDownloadingv
cmm_LBB17_20:
        call _Z12InitDownloadv
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z10DrawWindowv
cmm_LBB17_16:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z16StartDownloadingv
cmm_LBB17_9:
        call _Z6DlExitv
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
cmm_LBB18_1:
        cmp r13, 3
        je cmm_LBB18_10
        lea rax, [cmm_L__const__ZL11cmm_get_iniILm256EEPcRAT__cPKc_dirs]
        mov r15, qword[rax + 8*r13]
        mov rdi, r15
        call _ZL10cmm_lengthPKc
        mov eax, eax
        add rax, r12
        cmp rax, 255
        ja cmm_LBB18_9
        mov rax, r14
cmm_LBB18_4:
        mov cl, byte[r15]
        test cl, cl
        je cmm_LBB18_5
        inc r15
        mov byte[rax], cl
        inc rax
        jmp cmm_LBB18_4
cmm_LBB18_5:
        xor ecx, ecx
cmm_LBB18_6:
        mov dl, byte[rcx + rbx]
        mov byte[rax + rcx], dl
        inc rcx
        cmp rcx, 8
        jne cmm_LBB18_6
        cmp r13, 2
        je cmm_LBB18_11
        push 34
        pop rdi
        mov rsi, r14
        lea rdx, [rbp - 80]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB18_11
cmm_LBB18_9:
        inc r13
        jmp cmm_LBB18_1
cmm_LBB18_10:
        mov byte[settings_file], 0
cmm_LBB18_11:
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
        jb cmm_LBB21_2
        mov eax, edi
        sub eax, dword[netdata_received]
        imul rax, rax, 100
        xor edx, edx
        div rcx
        shr rax, 10
        mov dword[speed], eax
        mov qword[speed_time], rsi
        mov dword[netdata_received], edi
cmm_LBB21_2:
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
        jne cmm_LBB23_1
        xor r14d, r14d
        test cl, cl
        je cmm_LBB23_3
cmm_LBB23_10:
        cmp rsi, r14
        je cmm_LBB23_1
        cmp byte[rdi + r14], 0
        je cmm_LBB23_3
        inc r14
        jmp cmm_LBB23_10
cmm_LBB23_3:
        sub rsi, r14
        cmp rsi, rbx
        cmovb rbx, rsi
        xor eax, eax
cmm_LBB23_4:
        cmp rbx, rax
        je cmm_LBB23_7
        cmp byte[rdx + rax], 0
        je cmm_LBB23_6
        inc rax
        jmp cmm_LBB23_4
cmm_LBB23_6:
        mov rbx, rax
cmm_LBB23_7:
        cmp rbx, rsi
        jne cmm_LBB23_8
cmm_LBB23_1:
        xor eax, eax
cmm_LBB23_9:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB23_8:
        add r14, rdi
        mov rdi, r14
        mov rsi, rdx
        mov edx, ebx
        call _ZL6memmovmmj
        mov byte[rbx + r14], 0
        mov al, 1
        jmp cmm_LBB23_9
_ZL4itoai:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [_ZZL4itoaiE3buf+10]
        push 10
        pop r8
cmm_LBB24_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB24_1
        test edi, edi
        js cmm_LBB24_4
        inc rcx
        jmp cmm_LBB24_5
cmm_LBB24_4:
        mov byte[rcx], 45
cmm_LBB24_5:
        mov rax, rcx
        pop rbp
        ret
_Z10DrawWindowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        cmp byte[invisible], 0
        je cmm_LBB25_2
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB25_2:
        lea rax, [cmm_L_str_10]
        lea r14, [cmm_L_str_11]
        cmp byte[speed_test], 0
        cmovne r14, rax
        cmp dword[cmm_frame_pixels], 102569
        jbe cmm_LBB25_25
        mov r15d, dword[win_x]
        mov r12d, dword[win_y]
        mov ebx, dword[_ZL2sc+20]
        cmp dword[frame_w], 526
        jne cmm_LBB25_7
        cmp dword[frame_h], 195
        jne cmm_LBB25_7
        cmp dword[_ZL8cmm_left], r15d
        jne cmm_LBB25_7
        cmp dword[_ZL7cmm_top], r12d
        je cmm_LBB25_9
cmm_LBB25_7:
        movzx eax, r15w
        mov ecx, r12d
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
        js cmm_LBB25_25
        mov dword[_ZL8cmm_left], r15d
        mov dword[_ZL7cmm_top], r12d
        mov dword[frame_w], 526
        mov dword[frame_h], 195
cmm_LBB25_9:
        push -1
        pop rcx
cmm_LBB25_10:
        cmp byte[r14 + rcx + 1], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB25_10
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, r14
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
        je cmm_LBB25_13
        lea rdx, [cmm_L_str_12]
        push 3
        jmp cmm_LBB25_19
cmm_LBB25_13:
        test al, al
        je cmm_LBB25_15
        lea rdx, [cmm_L_str_13]
        push 15
        pop rdi
        push 5
        pop rsi
        call _Z12DrawDlButtoniiPKc
        lea rdx, [cmm_L_str_14]
        push 4
        pop rsi
        mov edi, 189
        call _Z12DrawDlButtoniiPKc
        lea rdx, [cmm_L_str_15]
        push 6
        pop rsi
        mov edi, 363
        jmp cmm_LBB25_21
cmm_LBB25_15:
        cmp byte[speed_test], 0
        je cmm_LBB25_17
        lea rdx, [cmm_L_str_18]
        jmp cmm_LBB25_18
cmm_LBB25_17:
        lea rdx, [cmm_L_str_16]
        push 15
        pop rdi
        push 7
        pop rsi
        call _Z12DrawDlButtoniiPKc
        lea rdx, [cmm_L_str_17]
        push 8
        pop rsi
        mov edi, 363
        call _Z12DrawDlButtoniiPKc
        lea rax, [cmm_L_str_18]
        lea rdx, [cmm_L_str_19]
        cmp byte[speed_test], 0
        cmovne rdx, rax
cmm_LBB25_18:
        push 2
cmm_LBB25_19:
        pop rsi
        mov edi, 189
cmm_LBB25_21:
        call _Z12DrawDlButtoniiPKc
        mov esi, dword[pb+8]
        add esi, 22
        mov edx, dword[_ZL2sc+32]
        mov rcx, qword[active_status]
        mov r8d, dword[_ZL2sc+20]
        push 15
        pop rbx
        mov edi, ebx
        call _ZL15WriteTextWithBgiiijPKcj
        mov r8d, dword[_ZL2sc+12]
        push 1
        pop r14
        mov edi, ebx
        mov esi, 137
        mov edx, 496
        mov ecx, r14d
        call _ZL7DrawBariiiij
        mov r8d, dword[_ZL2sc+8]
        mov edi, ebx
        mov esi, 138
        mov edx, 496
        mov ecx, r14d
        call _ZL7DrawBariiiij
        cmp byte[speed_test], 1
        jne cmm_LBB25_23
        mov ecx, dword[_ZL2sc+32]
        lea r8, [cmm_L_str_20]
        mov edi, ebx
        mov esi, 147
        mov edx, 144
        call _ZL9WriteTextiiijPKc
        mov ecx, dword[_ZL2sc+32]
        lea r8, [cmm_L_str_21]
        mov edi, ebx
        mov esi, 171
        mov edx, 144
        call _ZL9WriteTextiiijPKc
        jmp cmm_LBB25_24
cmm_LBB25_23:
        call _Z15DrawDestinationv
        lea rdi, [autoclose]
        push 15
        pop rsi
        mov edx, 171
        call _ZN8checkbox4drawEjj
cmm_LBB25_24:
        call _ZL11edit_canvasm
        lea rdi, [ed]
        mov rsi, rax
        call qword[_ZL7cmm_box+8]
        call _ZL10cmm_canvasv
        mov rax, qword[_ZL7cmm_box+48]
        lea rdi, [pb]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp rax
cmm_LBB25_25:
        call _ZL11ExitProcessv
_Z17ChooseDestinationb:
        cmp qword[http+8], 0
        jne cmm_LBB26_49
        cmp byte[complete], 0
        jne cmm_LBB26_49
        cmp byte[speed_test], 0
        jne cmm_LBB26_49
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edi
        xor r15d, r15d
        mov byte[chosen_leaf], r15b
        mov byte[chosen_path], r15b
        lea r14, [chosen_dir]
        lea rdx, [save_dir]
        push -1
        pop r8
        mov esi, 4096
        mov rdi, r14
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        cmp byte[save_path_set], 1
        jne cmm_LBB26_10
        lea r12, [filepath]
        xor ecx, ecx
cmm_LBB26_5:
        mov eax, r15d
        mov dl, byte[rcx + r12]
        inc rcx
        cmp dl, 47
        cmove r15d, ecx
        test dl, dl
        jne cmm_LBB26_5
        mov r15d, eax
        test eax, eax
        je cmm_LBB26_8
        lea rdx, [filepath]
        push -1
        pop r8
        mov esi, 4096
        mov rdi, r14
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov byte[r15 + r14], 0
cmm_LBB26_8:
        test bl, bl
        je cmm_LBB26_10
        add r15, r12
        lea rdi, [chosen_leaf]
        push -1
        pop r8
        mov esi, 1024
        mov rdx, r15
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB26_10:
        lea rdi, [chosen_dir]
        call _ZL10dir_existsIPcEbT_
        test al, al
        jne cmm_LBB26_12
        lea rdi, [chosen_dir]
        lea rdx, [cmm_L_str_7]
        push -1
        pop r8
        mov esi, 4096
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB26_12:
        movzx ecx, bl
        push 2
        pop rax
        sub eax, ecx
        mov dword[destination_dialog], eax
        and dword[destination_dialog+72], 0
        mov rsi, qword[destination_dialog+80]
        test rsi, rsi
        je cmm_LBB26_19
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB26_19
        cmp qword[_ZL8cmm_proc], 0
        je cmm_LBB26_15
cmm_LBB26_21:
        mov dword[_ZL8cmm_proc+32], eax
        mov rax, qword[destination_dialog+48]
        mov qword[_ZL8cmm_proc+9256], rax
        and qword[_ZL8cmm_proc+9264], 0
        mov rdx, qword[destination_dialog+88]
        lea rdi, [_ZL8cmm_proc+40]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB26_19
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+8]
        cmp dword[_ZL8cmm_proc+36], 2
        je cmm_LBB26_19
        mov rsi, qword[destination_dialog+32]
        test rsi, rsi
        je cmm_LBB26_25
        mov rdx, qword[destination_dialog+40]
        lea rdi, [_ZL8cmm_proc+4136]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB26_19
cmm_LBB26_25:
        mov rax, qword[destination_dialog+96]
        test rax, rax
        je cmm_LBB26_29
        mov rdx, qword[destination_dialog+104]
        mov byte[_ZL8cmm_proc+8232], 0
        mov ecx, 1024
        cmp rdx, rcx
        cmovb rcx, rdx
        xor edx, edx
        lea rsi, [_ZL8cmm_proc]
cmm_LBB26_27:
        cmp rcx, rdx
        je cmm_LBB26_19
        mov dil, byte[rax + rdx]
        mov byte[rdx + rsi + 8232], dil
        inc rdx
        test dil, dil
        jne cmm_LBB26_27
cmm_LBB26_29:
        mov rax, qword[destination_dialog+112]
        cmp dword[_ZL8cmm_proc+32], 0
        sete cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB26_39
        mov ecx, dword[rax]
        test ecx, ecx
        je cmm_LBB26_39
        lea edx, [rcx - 95]
        cmp edx, -90
        jb cmm_LBB26_19
        lea edx, [rcx - 5]
        cmp byte[rax + rdx + 4], 0
        jne cmm_LBB26_19
        mov rsi, rax
        add rsi, 4
        add ecx, -4
        push 1
        pop rdx
cmm_LBB26_34:
        cmp rcx, 2
        jb cmm_LBB26_38
        cmp byte[rax + rcx + 2], 0
        jne cmm_LBB26_37
        dec rcx
        jmp cmm_LBB26_34
cmm_LBB26_49:
        ret
cmm_LBB26_15:
        lea rdx, [cmm_L_str_63]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB26_19
        mov r14, rax
        lea rcx, [cmm_L_str_64]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB26_18
        mov qword[_ZL8cmm_proc+8], rax
        lea rcx, [cmm_L_str_65]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB26_18
        mov qword[_ZL8cmm_proc+16], rax
        mov qword[_ZL8cmm_proc], r14
        mov eax, dword[destination_dialog]
        mov rsi, qword[destination_dialog+80]
        jmp cmm_LBB26_21
cmm_LBB26_18:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB26_19:
        lea rax, [cmm_L_str_8]
        mov qword[active_status], rax
cmm_LBB26_48:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _Z10DrawWindowv
cmm_LBB26_37:
        mov edx, ecx
cmm_LBB26_38:
        mov dword[_ZL8cmm_proc+9280], edx
        lea r14, [_ZL8cmm_proc+9280]
        lea rdi, [_ZL8cmm_proc+9284]
        call _ZL6memmovmmj
        mov qword[_ZL8cmm_proc+9264], r14
cmm_LBB26_39:
        mov rax, qword[destination_dialog+64]
        mov qword[_ZL8cmm_proc+24], rax
        test rax, rax
        lea rcx, [_ZL17cmm_dialog_redrawv]
        cmove rcx, rax
        mov qword[_ZL8cmm_proc+9272], rcx
        mov byte[_ZL8cmm_proc+9376], 1
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+16]
        mov byte[_ZL8cmm_proc+9376], 0
        cmp eax, 2
        je cmm_LBB26_19
        cmp eax, 1
        jne cmm_LBB26_48
        mov rdi, qword[destination_dialog+80]
        mov rsi, qword[destination_dialog+88]
        lea rdx, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB26_19
        mov r14, qword[destination_dialog+32]
        mov rsi, qword[destination_dialog+40]
        lea rdx, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB26_19
        mov rdi, qword[destination_dialog+96]
        mov rsi, qword[destination_dialog+104]
        lea rdx, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB26_19
        lea rsi, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[destination_dialog+96]
        lea rsi, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[destination_dialog+80]
        lea rsi, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov dword[destination_dialog+72], 1
        lea rdi, [save_dir]
        lea rdx, [chosen_dir]
        push -1
        pop r8
        mov esi, 4096
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov byte[save_path_set], bl
        test bl, bl
        je cmm_LBB26_46
        lea rdi, [filepath]
        lea rdx, [chosen_path]
        push -1
        pop r8
        mov esi, 4096
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        jmp cmm_LBB26_47
cmm_LBB26_46:
        mov byte[filepath], 0
cmm_LBB26_47:
        call _Z12InitDownloadv
        jmp cmm_LBB26_48
_ZL10dir_existsIPcEbT_:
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
_Z12InitDownloadv:
        push rbp
        mov rbp, rsp
        cmp byte[from_web], 1
        jne cmm_LBB28_4
        cmp dword[image_action], 0
        je cmm_LBB28_3
        mov byte[autoclose+8], 0
cmm_LBB28_3:
        and dword[image_action], 0
        mov byte[from_web], 0
cmm_LBB28_4:
        and dword[pb], 0
        mov dword[pb+28], 100
        mov eax, dword[_ZL2sc+12]
        mov dword[pb+32], eax
        mov dword[pb+36], 2719741
        cmp byte[save_path_set], 0
        jne cmm_LBB28_6
        mov byte[filepath], 0
cmm_LBB28_6:
        mov byte[complete], 0
        lea rax, [cmm_L_str_22]
        mov qword[active_status], rax
        and dword[redirect_count], 0
        mov edi, 16386
        pop rbp
        jmp _ZL18EditBox_UpdateTextmj
_Z15DrawDestinationv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 4160
        mov bl, byte[staged]
        or bl, byte[save_path_set]
        mov r14b, byte[complete]
        mov edx, dword[_ZL2sc+32]
        mov r8d, dword[_ZL2sc+20]
        lea rcx, [cmm_L_str_9]
        push 15
        pop rdi
        mov esi, 147
        call _ZL15WriteTextWithBgiiijPKcj
        mov eax, dword[_ZL2sc+32]
        mov ecx, dword[_ZL2sc+12]
        mov dword[rbp - 72], 1
        mov rdx, 109212325331533971
        mov qword[rbp - 68], rdx
        mov rdx, 4294967297
        mov qword[rbp - 60], rdx
        mov dword[rbp - 52], eax
        mov dword[rbp - 48], ecx
        lea rax, [filepath]
        lea rcx, [save_dir]
        test r14b, 1
        cmovne rcx, rax
        test bl, 1
        cmovne rcx, rax
        mov qword[rbp - 40], rcx
        lea rax, [rbp - 4176]
        mov qword[rbp - 32], rax
        mov rax, 17592186044416
        mov qword[rbp - 24], rax
        call _ZL12cmm_load_boxi
        mov rax, qword[_ZZL16PathShow_preparemE7prepare]
        test rax, rax
        jne cmm_LBB29_3
        mov rdx, qword[_ZL7cmm_box]
        lea rcx, [cmm_L_str_66]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB29_10
        mov qword[_ZZL16PathShow_preparemE7prepare], rax
cmm_LBB29_3:
        lea rdi, [rbp - 72]
        call rax
        call _ZL10cmm_canvasv
        mov rax, qword[_ZZL13PathShow_drawmE4draw]
        test rax, rax
        jne cmm_LBB29_6
        mov rdx, qword[_ZL7cmm_box]
        lea rcx, [cmm_L_str_67]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB29_10
        mov qword[_ZZL13PathShow_drawmE4draw], rax
cmm_LBB29_6:
        lea rdi, [rbp - 72]
        cmp dword[rdi], 1
        lea rcx, [_ZZL13PathShow_drawmE7unicode]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        cmove rsi, rcx
        call rax
        cmp qword[http+8], 0
        jne cmm_LBB29_9
        cmp byte[complete], 0
        jne cmm_LBB29_9
        push 15
        pop rdi
        push 20
        pop rcx
        push 7
        pop r8
        mov esi, 145
        mov edx, 496
        call _ZL18DefineHiddenButtoniiiij
cmm_LBB29_9:
        add rsp, 4160
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB29_10:
        call _ZL11ExitProcessv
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
cmm_LBB30_1:
        cmp ecx, 23
        ja cmm_LBB30_3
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
        jmp cmm_LBB30_1
cmm_LBB30_3:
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
_Z15StopDownloadingv:
        cmp byte[staged], 1
        jne cmm_LBB32_2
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
cmm_LBB32_2:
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
        je cmm_LBB33_2
        call _ZN5_http5hfreeEv
cmm_LBB33_2:
        test rbx, rbx
        setne al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z6DlFailv:
        push rbp
        mov rbp, rsp
        call _Z15StopDownloadingv
        push 1
        pop rsi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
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
_ZL18EditBox_UpdateTextmj:
        push rbp
        mov rbp, rsp
        mov dword[ed+56], edi
        mov eax, dword[ed+32]
        mov rcx, qword[ed+40]
        xor edx, edx
cmm_LBB37_1:
        mov dword[ed+60], edx
        cmp rax, rdx
        je cmm_LBB37_4
        lea rsi, [rdx + 1]
        cmp byte[rcx + rdx], 0
        mov rdx, rsi
        jne cmm_LBB37_1
        dec esi
        mov eax, esi
cmm_LBB37_4:
        cmp dword[ed+64], eax
        jbe cmm_LBB37_6
        mov dword[ed+64], eax
cmm_LBB37_6:
        pop rbp
        ret
_Z14DownloadBrokenPKc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[invisible], 1
        je cmm_LBB38_1
        mov rbx, rdi
        call _Z15StopDownloadingv
        push 2
        pop rdi
        mov rsi, rbx
        call _ZL10cmm_noticejPKcS0_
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
cmm_LBB38_1:
        call _Z6DlFailv
_ZL10cmm_noticejPKcS0_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 288
        mov rbx, rsi
        mov r15d, edi
        lea r14, [cmm_L_str_23]
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        mov r12d, eax
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        lea ecx, [r12 - 121]
        cmp ecx, -120
        setb cl
        lea edx, [rax - 121]
        cmp edx, -120
        setb dl
        or dl, cl
        jne cmm_LBB39_6
        mov edx, r12d
        lea rcx, [rdx + 1]
        lea esi, [rcx + rax]
        mov dword[rbp - 308], esi
        mov dword[rbp - 304], r15d
        mov qword[rbp - 300], 4
        mov dword[rbp - 292], 100
        xor esi, esi
cmm_LBB39_2:
        cmp rdx, rsi
        je cmm_LBB39_3
        mov dil, byte[rsi + r14]
        mov byte[rbp + rsi - 288], dil
        inc rsi
        jmp cmm_LBB39_2
cmm_LBB39_3:
        mov byte[rbp + rdx - 288], 10
        mov eax, eax
        lea rdx, [rbp - 308]
        add rcx, rdx
        add rcx, 20
        xor edx, edx
        push 32
        pop rsi
cmm_LBB39_4:
        cmp rax, rdx
        je cmm_LBB39_5
        movzx edi, byte[rbx + rdx]
        cmp dil, 33
        cmovb edi, esi
        mov byte[rcx + rdx], dil
        inc rdx
        jmp cmm_LBB39_4
cmm_LBB39_5:
        push 13
        pop rdi
        push 76
        pop rsi
        lea rdx, [rbp - 308]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB39_6:
        add rsp, 288
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_Z16StartDownloadingv:
        push rbp
        mov rbp, rsp
        cmp qword[http+8], 0
        jne cmm_LBB40_6
        cmp byte[complete], 0
        jne cmm_LBB40_6
        call _Z12InitDownloadv
        call cmm_ticks
        mov qword[last_draw], rax
        mov qword[start_time], rax
        and dword[netdata_received], 0
        mov qword[speed_time], rax
        and dword[speed], 0
        lea rdi, [uEdit]
        lea rsi, [cmm_L_str_24]
        push 8
        pop rdx
        xor ecx, ecx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB40_7
        cmp byte[proxy_address], 0
        jne cmm_LBB40_7
        lea rdi, [cmm_L_str_25]
        jmp cmm_LBB40_5
cmm_LBB40_6:
        pop rbp
        ret
cmm_LBB40_7:
        lea rdi, [http]
        lea rsi, [uEdit]
        call _ZN5_http3getImEEmT_
        test rax, rax
        je cmm_LBB40_9
        mov dword[pb+32], 16777215
        lea rax, [cmm_L_str_27]
        mov qword[active_status], rax
        mov edi, 2048
        call _ZL18EditBox_UpdateTextmj
        pop rbp
        jmp _Z10DrawWindowv
cmm_LBB40_9:
        lea rdi, [cmm_L_str_26]
cmm_LBB40_5:
        pop rbp
        jmp _Z14DownloadBrokenPKc
_ZL15cmm_str_comparePKhS0_ji:
        push rbp
        mov rbp, rsp
        push rbx
        mov edx, edx
        xor eax, eax
        xor r8d, r8d
cmm_LBB41_1:
        cmp edx, r8d
        je cmm_LBB41_7
        mov r9b, byte[rdi + r8]
        mov r10b, byte[rsi + r8]
        test ecx, ecx
        je cmm_LBB41_4
        lea r11d, [r9 - 65]
        lea ebx, [r9 + 32]
        cmp r11b, 26
        movzx r11d, r9b
        movzx r9d, bl
        cmovae r9d, r11d
        lea r11d, [r10 - 65]
        lea ebx, [r10 + 32]
        cmp r11b, 26
        movzx r11d, r10b
        movzx r10d, bl
        cmovae r10d, r11d
cmm_LBB41_4:
        test r9b, r9b
        je cmm_LBB41_6
        inc r8
        cmp r9b, r10b
        je cmm_LBB41_1
cmm_LBB41_6:
        movzx ecx, r10b
        movzx eax, r9b
        sub eax, ecx
cmm_LBB41_7:
        pop rbx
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
        sub rsp, 56
        lea rdi, [http]
        call _ZN5_http6targetEv
        test rax, rax
        je cmm_LBB43_1
        mov rbx, rax
        mov cl, byte[rax]
        xor r13d, r13d
        test cl, cl
        je cmm_LBB43_24
        mov rax, rbx
        inc rax
        push 1
        pop rsi
        xor r12d, r12d
cmm_LBB43_4:
        test cl, cl
        je cmm_LBB43_5
        cmp cl, -16
        mov edx, esi
        sbb edx, -1
        cmp cl, -64
        cmovl edx, r13d
        add r12d, edx
        mov cl, byte[rax]
        inc rax
        jmp cmm_LBB43_4
cmm_LBB43_5:
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov r15d, eax
        lea r14, [filepath]
        lea rdx, [save_dir]
cmm_LBB43_6:
        cmp dword[attempt], 65535
        jg cmm_LBB43_1
        xor r13d, r13d
        mov esi, 4096
        mov rdi, r14
        xor ecx, ecx
        push -1
        pop r8
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB43_24
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        test eax, eax
        je cmm_LBB43_1
        dec eax
        cmp byte[rax + r14], 47
        je cmm_LBB43_11
        mov esi, 4096
        mov rdi, r14
        push 47
        pop rdx
        call _ZL15cmm_string_char9CmmOutputh
        test al, al
        je cmm_LBB43_1
cmm_LBB43_11:
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        mov r13, r14
        mov dword[rbp - 44], eax
        mov edi, dword[attempt]
        push 1
        pop r14
        mov eax, r14d
        test edi, edi
        je cmm_LBB43_15
        call _ZL4itoai
        mov esi, 4096
        mov rdi, r13
        mov rdx, rax
        mov ecx, r14d
        push -1
        pop r8
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB43_1
        mov esi, 4096
        mov rdi, r13
        push 95
        pop rdx
        call _ZL15cmm_string_char9CmmOutputh
        test al, al
        je cmm_LBB43_1
        mov eax, dword[attempt]
        inc eax
        lea r13, [filepath]
cmm_LBB43_15:
        mov dword[attempt], eax
        mov rdi, r13
        call _ZL10cmm_lengthPKc
        mov dl, byte[rbx]
        mov ecx, eax
        sub ecx, dword[rbp - 44]
cmm_LBB43_16:
        test dl, dl
        je cmm_LBB43_1
        lea esi, [rcx + r12]
        cmp esi, 255
        ja cmm_LBB43_19
        lea esi, [r15 + rax]
        cmp esi, 4096
        jb cmm_LBB43_21
cmm_LBB43_19:
        dec r15d
        mov sil, byte[rbx + 1]
        inc rbx
        cmp sil, -64
        jl cmm_LBB43_19
        cmp dl, -16
        mov edi, 0
        adc edi, -2
        add edi, r12d
        mov edx, esi
        mov r12d, edi
        jmp cmm_LBB43_16
cmm_LBB43_21:
        mov esi, 4096
        mov ecx, r14d
        lea r14, [filepath]
        mov rdi, r14
        mov rdx, rbx
        push -1
        pop r8
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB43_1
        push 34
        pop rdi
        mov rsi, r14
        lea rdx, [rbp - 88]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        lea rdx, [save_dir]
        je cmm_LBB43_6
        mov r13b, 1
        jmp cmm_LBB43_24
cmm_LBB43_1:
        xor r13d, r13d
cmm_LBB43_24:
        mov eax, r13d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN5_http6targetEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi + 8]
        test rdi, rdi
        je cmm_LBB44_5
        mov rax, qword[_ZL8cmm_http+48]
        test rax, rax
        jne cmm_LBB44_4
        mov rdx, qword[_ZL8cmm_http]
        lea rcx, [cmm_L_str_68]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB44_5
        mov qword[_ZL8cmm_http+48], rax
        mov rdi, qword[rbx + 8]
cmm_LBB44_4:
        add rsp, 8
        pop rbx
        pop rbp
        jmp rax
cmm_LBB44_5:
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
        je cmm_LBB46_2
cmm_LBB46_1:
        mov bl, 1
cmm_LBB46_15:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB46_2:
        cmp byte[staged], 0
        jne cmm_LBB46_12
        and dword[attempt], 0
        cmp byte[save_path_set], 0
        je cmm_LBB46_5
        xor ecx, ecx
        jmp cmm_LBB46_10
cmm_LBB46_5:
        lea rdi, [save_dir]
        call _ZL10dir_existsIPcEbT_
        test al, al
        jne cmm_LBB46_7
        lea rsi, [save_dir]
        push 1
        pop rdi
        xor edx, edx
        xor ecx, ecx
        call _ZL11cmm_file_oplmmjm
cmm_LBB46_7:
        call _Z11choose_namev
        test al, al
        je cmm_LBB46_8
        movzx ecx, byte[save_path_set]
        xor rcx, 1
cmm_LBB46_10:
        lea rdx, [filepath]
        xor ebx, ebx
        push 11
        pop rdi
        push 6
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB46_15
        mov byte[staged], 1
cmm_LBB46_12:
        mov rdx, qword[http+8]
        test rdx, rdx
        je cmm_LBB46_1
        mov ecx, dword[rdx + 32]
        mov bl, 1
        test rcx, rcx
        je cmm_LBB46_15
        add rdx, 40
        push 11
        pop rdi
        push 7
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        sete bl
        jmp cmm_LBB46_15
cmm_LBB46_8:
        xor ebx, ebx
        jmp cmm_LBB46_15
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
_Z23DrawDownloadingProgressv:
        mov edi, dword[http+20]
        mov eax, dword[http+16]
        mov dword[pb+28], eax
        mov dword[pb], edi
        test eax, eax
        jne cmm_LBB48_2
        mov eax, edi
        shr eax, 10
        mov dword[pb+28], 100
        push 100
        pop rcx
        xor edx, edx
        div ecx
        mov dword[pb], edx
cmm_LBB48_2:
        push rbp
        mov rbp, rsp
        mov rsi, qword[last_draw]
        call _Z14DownloadStatusjm
        lea rax, [received_status]
        mov qword[active_status], rax
        pop rbp
        jmp _Z10DrawWindowv
_Z12report_savedv:
        cmp byte[invisible], 0
        jne cmm_LBB49_5
        cmp dword[image_action], 0
        jne cmm_LBB49_5
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 4232
        lea rdx, [filepath]
        lea rbx, [rbp - 4256]
        xor r15d, r15d
        push -1
        pop r14
        mov esi, 4096
        mov rdi, rbx
        xor ecx, ecx
        mov r8, r14
        call _ZL16cmm_string_write9CmmOutputmbm
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov rdi, rbx
        mov esi, eax
        xor edx, edx
        call _ZL10cmm_to_oemPcjj
        test rax, rax
        cmovle rax, r15
        mov byte[rbp + rax - 4256], 0
        lea rdx, [cmm_L_str_28]
        lea rdi, [rbp - 160]
        push 121
        pop rsi
        xor ecx, ecx
        mov r8, r14
        call _ZL16cmm_string_write9CmmOutputmbm
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        cmp eax, 107
        jl cmm_LBB49_4
        mov r14d, eax
        lea rdx, [cmm_L_str_29]
        lea rdi, [rbp - 160]
        push 121
        pop rsi
        push 1
        pop rcx
        push -1
        pop r8
        call _ZL16cmm_string_write9CmmOutputmbm
        mov eax, r14d
        lea rbx, [rax + rbp]
        add rbx, -4359
cmm_LBB49_4:
        lea r14, [rbp - 160]
        push 121
        pop rsi
        push 1
        pop rcx
        push -1
        pop r8
        mov rdi, r14
        mov rdx, rbx
        call _ZL16cmm_string_write9CmmOutputmbm
        push 10
        pop rdi
        mov rsi, r14
        call _ZL10cmm_noticejPKcS0_
        add rsp, 4232
        pop rbx
        pop r14
        pop r15
        pop rbp
cmm_LBB49_5:
        ret
_Z13dispatch_filev:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 4096
        mov bl, 1
        mov eax, dword[image_action]
        cmp eax, 115
        je cmm_LBB50_16
        cmp eax, 105
        jne cmm_LBB50_3
        lea rdx, [cmm_L_str_30]
cmm_LBB50_14:
        lea rcx, [filepath]
        push 10
        pop rdi
        push 26
        pop rsi
cmm_LBB50_15:
        xor r8d, r8d
        call cmm_call
        test eax, eax
        setg bl
        jmp cmm_LBB50_16
cmm_LBB50_3:
        cmp byte[from_web], 0
        jne cmm_LBB50_16
        lea r14, [filepath]
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        cmp eax, 5
        jl cmm_LBB50_12
        mov eax, eax
        lea rdi, [rax + r14]
        add rdi, -4
        lea rsi, [cmm_L_str_31]
        push -1
        pop rdx
        push 1
        pop rcx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        je cmm_LBB50_6
cmm_LBB50_12:
        cmp byte[open_file], 1
        jne cmm_LBB50_16
        lea rdx, [cmm_L_str_34]
        jmp cmm_LBB50_14
cmm_LBB50_6:
        lea rdi, [filepath]
        push 34
        pop rsi
        call _ZL10cmm_strchrPKhh
        test rax, rax
        je cmm_LBB50_8
cmm_LBB50_7:
        xor ebx, ebx
cmm_LBB50_16:
        mov eax, ebx
        add rsp, 4096
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB50_8:
        lea rdx, [cmm_L_str_32]
        lea rdi, [rbp - 4112]
        xor ebx, ebx
        push -1
        pop r8
        mov esi, 4096
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB50_16
        lea rdx, [filepath]
        lea rdi, [rbp - 4112]
        push 1
        pop rcx
        push -1
        pop r8
        mov esi, 4096
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB50_7
        lea rdi, [rbp - 4112]
        push 34
        pop rdx
        mov esi, 4096
        call _ZL15cmm_string_char9CmmOutputh
        test al, al
        je cmm_LBB50_7
        lea rdx, [cmm_L_str_33]
        push 10
        pop rdi
        push 26
        pop rsi
        lea rcx, [rbp - 4112]
        jmp cmm_LBB50_15
_ZL10cmm_strchrPKhh:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov rcx, rdi
cmm_LBB51_1:
        mov dl, byte[rcx]
        test dl, dl
        je cmm_LBB51_2
        cmp dl, sil
        je cmm_LBB51_3
        inc rcx
        inc rax
        jmp cmm_LBB51_1
cmm_LBB51_2:
        xor eax, eax
cmm_LBB51_3:
        pop rbp
        ret
_Z12test_summaryv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        call cmm_ticks
        mov rcx, rax
        mov rdi, qword[start_time]
        mov r8d, dword[http+20]
        mov byte[rbp - 41], 0
        push 10
        pop r9
        mov r10d, r9d
        mov esi, r8d
cmm_LBB52_1:
        mov eax, esi
        xor edx, edx
        div r9d
        or dl, 48
        mov r12d, r10d
        mov byte[rbp + r12 - 52], dl
        dec r10d
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB52_1
        imul rax, r8, 100
        sub rcx, rdi
        push 1
        pop rsi
        cmovne rsi, rcx
        xor edx, edx
        div rsi
        mov r13, rax
        shr r13, 10
        lea rbx, [test_result]
        lea rdx, [cmm_L_str_35]
        push 80
        pop r15
        push -1
        pop r8
        mov rdi, rbx
        mov rsi, r15
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rax, [rbp - 52]
        add r12, rax
        push 1
        pop r14
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r12
        mov ecx, r14d
        push -1
        pop r12
        mov r8, r12
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_36]
        mov rdi, rbx
        mov rsi, r15
        mov ecx, r14d
        mov r8, r12
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, r13d
        call _ZL4itoai
        mov rdi, rbx
        mov rsi, r15
        mov rdx, rax
        mov ecx, r14d
        mov r8, r12
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_37]
        mov rdi, rbx
        mov rsi, r15
        mov ecx, r14d
        mov r8, r12
        call _ZL16cmm_string_write9CmmOutputmbm
        mov qword[active_status], rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z16CompleteDownloadv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp byte[staged], 1
        jne cmm_LBB53_8
        push 8
        pop rsi
        lea rbx, [filepath]
        push 11
        pop r14
cmm_LBB53_2:
        mov rdi, r14
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp rax, -4
        jne cmm_LBB53_6
        cmp byte[save_path_set], 0
        jne cmm_LBB53_6
        call _Z11choose_namev
        mov rsi, r14
        test al, al
        jne cmm_LBB53_2
        jmp cmm_LBB53_5
cmm_LBB53_6:
        test rax, rax
        je cmm_LBB53_7
cmm_LBB53_5:
        lea rdi, [cmm_L_str_38]
        pop rbx
        pop r14
        pop rbp
        jmp _Z14DownloadBrokenPKc
cmm_LBB53_7:
        mov byte[staged], 0
cmm_LBB53_8:
        call _Z15StopDownloadingv
        lea rbx, [cmm_L_str_40]
        cmp byte[speed_test], 0
        jne cmm_LBB53_14
        call _Z13dispatch_filev
        test al, al
        je cmm_LBB53_11
        call _Z12report_savedv
        jmp cmm_LBB53_14
cmm_LBB53_11:
        cmp byte[invisible], 0
        je cmm_LBB53_13
        lea rbx, [cmm_L_str_39]
        jmp cmm_LBB53_14
cmm_LBB53_13:
        lea rbx, [cmm_L_str_39]
        push 3
        pop rdi
        mov rsi, rbx
        call _ZL10cmm_noticejPKcS0_
cmm_LBB53_14:
        cmp byte[autoclose+8], 1
        je cmm_LBB53_20
        push 1
        pop rax
        mov dword[pb+28], eax
        mov dword[pb], eax
        mov dword[pb+36], 7657984
        mov qword[active_status], rbx
        cmp byte[speed_test], 0
        je cmm_LBB53_16
        call _Z12test_summaryv
        mov al, byte[speed_test]
        xor al, 1
        mov byte[complete], al
        jne cmm_LBB53_19
        mov edi, 16386
        call _ZL18EditBox_UpdateTextmj
        jmp cmm_LBB53_19
cmm_LBB53_16:
        mov byte[complete], 1
cmm_LBB53_19:
        pop rbx
        pop r14
        pop rbp
        jmp _Z10DrawWindowv
cmm_LBB53_20:
        call _Z6DlExitv
_Z15MonitorProgressv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[http+8], 0
        je cmm_LBB54_28
        cmp byte[invisible], 1
        jne cmm_LBB54_3
        call cmm_ticks
        sub rax, qword[start_time]
        cmp rax, 2501
        jae cmm_LBB54_29
cmm_LBB54_3:
        lea rdi, [http]
        push 1
        pop rsi
        call _ZN5_http7receiveEb
        mov eax, dword[http+48]
        bt eax, 20
        jb cmm_LBB54_4
        test al, 2
        je cmm_LBB54_14
        mov eax, -200
        add eax, dword[http+24]
        cmp eax, 99
        ja cmm_LBB54_14
        cmp byte[from_web], 1
        jne cmm_LBB54_12
        cmp byte[staged], 0
        jne cmm_LBB54_12
        call _ZL11edit_canvasm
        lea rdi, [ed]
        lea rdx, [web+4]
        mov rsi, rax
        call qword[_ZL7cmm_box+16]
        cmp dword[web], 2
        jne cmm_LBB54_12
        mov dword[image_action], 105
        mov byte[autoclose+8], 1
cmm_LBB54_12:
        call _Z8SaveSpanv
        test al, al
        je cmm_LBB54_13
cmm_LBB54_14:
        cmp dword[http+28], 0
        je cmm_LBB54_18
        cmp byte[invisible], 0
        jne cmm_LBB54_28
        call cmm_ticks
        sub rax, qword[last_draw]
        cmp rax, 10
        jb cmm_LBB54_28
        call cmm_ticks
        mov qword[last_draw], rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z23DrawDownloadingProgressv
cmm_LBB54_18:
        test byte[http+48], 4
        jne cmm_LBB54_19
cmm_LBB54_4:
        lea rdi, [cmm_L_str_41]
cmm_LBB54_5:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z14DownloadBrokenPKc
cmm_LBB54_13:
        lea rdi, [cmm_L_str_42]
        jmp cmm_LBB54_5
cmm_LBB54_19:
        mov eax, -300
        add eax, dword[http+24]
        cmp eax, 99
        ja cmm_LBB54_25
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
        jne cmm_LBB54_22
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        cmp eax, dword[ed+32]
        jbe cmm_LBB54_23
cmm_LBB54_22:
        lea rdi, [cmm_L_str_43]
        jmp cmm_LBB54_5
cmm_LBB54_25:
        cmp eax, -101
        ja cmm_LBB54_27
        lea rdi, [cmm_L_str_45]
        jmp cmm_LBB54_5
cmm_LBB54_27:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z16CompleteDownloadv
cmm_LBB54_23:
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
        je cmm_LBB54_24
cmm_LBB54_28:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB54_24:
        lea rdi, [cmm_L_str_44]
        jmp cmm_LBB54_5
cmm_LBB54_29:
        call _Z6DlFailv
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
        je cmm_LBB55_33
        mov rbx, rdi
        cmp dword[rdi + 28], 0
        je cmm_LBB55_33
        mov r15d, esi
        cmp dword[rbx + 20], 0
        je cmm_LBB55_5
        cmp dword[rbx + 52], 0
        sete al
        cmp r15b, al
        je cmm_LBB55_5
        and dword[r14 + 32], 0
        mov eax, -1048581
        and eax, dword[rbx + 48]
        or eax, 1048576
        mov dword[rbx + 48], eax
        jmp cmm_LBB55_32
cmm_LBB55_5:
        mov rdi, r14
        call qword[_ZL8cmm_http+32]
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
        js cmm_LBB55_9
        test r15b, r15b
        je cmm_LBB55_10
        mov eax, dword[r14 + 32]
        add eax, dword[rbx + 20]
        jae cmm_LBB55_20
        and ecx, -1048581
        or ecx, 1048576
        jmp cmm_LBB55_31
cmm_LBB55_9:
        and ecx, -1048581
        or ecx, 1048576
        mov dword[rbx + 48], ecx
        jmp cmm_LBB55_33
cmm_LBB55_10:
        mov edx, dword[rbx + 20]
        mov edi, dword[rbx + 52]
        mov esi, dword[r14 + 32]
        add rdx, rsi
        cmp rdx, rdi
        jb cmm_LBB55_24
        test esi, esi
        sete sil
        test eax, eax
        setne al
        test al, sil
        jne cmm_LBB55_24
        mov eax, 4096
cmm_LBB55_13:
        mov r15d, eax
        mov edi, eax
        cmp rdx, rdi
        jb cmm_LBB55_15
        lea eax, [r15 + r15]
        cmp r15d, 33554432
        jb cmm_LBB55_13
cmm_LBB55_15:
        cmp rdx, rdi
        jae cmm_LBB55_30
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB55_29
        xor ecx, ecx
cmm_LBB55_18:
        mov esi, dword[rbx + 20]
        mov rdx, qword[rbx + 32]
        cmp rcx, rsi
        jae cmm_LBB55_21
        mov dl, byte[rdx + rcx]
        mov byte[rax + rcx], dl
        inc rcx
        jmp cmm_LBB55_18
cmm_LBB55_20:
        mov dword[rbx + 20], eax
        jmp cmm_LBB55_33
cmm_LBB55_21:
        test rdx, rdx
        je cmm_LBB55_23
        mov ecx, dword[rdx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdi, qword[rsi + 8*rcx]
        mov qword[rdx], rdi
        mov qword[rsi + 8*rcx], rdx
cmm_LBB55_23:
        mov qword[rbx + 32], rax
        mov dword[rbx + 52], r15d
cmm_LBB55_24:
        mov rax, qword[rbx + 32]
        xor ecx, ecx
cmm_LBB55_25:
        mov edx, dword[r14 + 32]
        cmp rcx, rdx
        jae cmm_LBB55_27
        mov dl, byte[r14 + rcx + 40]
        mov esi, dword[rbx + 20]
        lea edi, [rsi + 1]
        mov dword[rbx + 20], edi
        mov byte[rax + rsi], dl
        inc rcx
        jmp cmm_LBB55_25
cmm_LBB55_27:
        test rax, rax
        je cmm_LBB55_33
        mov ecx, dword[rbx + 20]
        mov byte[rax + rcx], 0
        jmp cmm_LBB55_33
cmm_LBB55_29:
        mov ecx, dword[rbx + 48]
cmm_LBB55_30:
        and ecx, -1179653
        or ecx, 1179648
cmm_LBB55_31:
        mov dword[rbx + 48], ecx
cmm_LBB55_32:
        and dword[rbx + 28], 0
cmm_LBB55_33:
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
        call _ZL11edit_canvasm
        mov rcx, qword[_ZL7cmm_box+16]
        lea rdi, [ed]
        mov rsi, rax
        mov rdx, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp rcx
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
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
        lea rsi, [cmm_L_str_47]
        push 41
        pop rdi
        lea rdx, [rbp - 80]
        xor ecx, ecx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        lea rax, [cmm_L_str_48]
        lea rdx, [cmm_L_str_49]
        cmove rdx, rax
        lea rdi, [save_dir]
        push -1
        pop r8
        mov esi, 4096
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rax, [cmm_L_str_50]
        mov qword[autoclose], rax
        mov dword[autoclose+20], 32
        call _Z12InitDownloadv
        lea rsi, [cmm_L_str_51]
        push 4
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB57_2
        lea r12, [r14 + 4]
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        mov eax, eax
        add r14, rax
        jmp cmm_LBB57_10
cmm_LBB57_2:
        lea rsi, [cmm_L_str_52]
        push 3
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB57_5
        mov al, 1
        mov byte[invisible], al
        mov byte[autoclose+8], al
cmm_LBB57_4:
        add r14, 3
        jmp cmm_LBB57_9
cmm_LBB57_5:
        lea rsi, [cmm_L_str_53]
        push 4
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        je cmm_LBB57_7
        lea rsi, [cmm_L_str_54]
        push 4
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB57_85
cmm_LBB57_7:
        movsx eax, byte[r14 + 2]
        mov dword[image_action], eax
        mov byte[autoclose+8], 1
cmm_LBB57_8:
        add r14, 4
cmm_LBB57_9:
        xor r12d, r12d
cmm_LBB57_10:
        push 124
        pop rsi
        mov rdi, r14
        call _ZL10cmm_strchrPKhh
        mov rbx, rax
        test rax, rax
        jne cmm_LBB57_12
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        mov r13d, eax
        jmp cmm_LBB57_13
cmm_LBB57_12:
        mov r13, rbx
        sub r13, r14
cmm_LBB57_13:
        cmp r13, 4096
        ja cmm_LBB57_31
        mov eax, dword[ed+32]
        cmp r13, rax
        ja cmm_LBB57_31
        test r13, r13
        je cmm_LBB57_17
        lea r15, [uEdit]
        mov rdi, r15
        mov rsi, r14
        mov edx, r13d
        call _ZL6memmovmmj
        mov byte[r13 + r15], 0
cmm_LBB57_17:
        test rbx, rbx
        je cmm_LBB57_21
        cmp byte[rbx + 1], 0
        je cmm_LBB57_31
        inc rbx
        lea rdi, [filepath]
        push -1
        pop r8
        mov esi, 4096
        mov rdx, rbx
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB57_31
        mov byte[save_path_set], 1
cmm_LBB57_21:
        cmp byte[invisible], 0
        jne cmm_LBB57_26
        mov r13, r12
        xor ebx, ebx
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
        movzx r12d, ax
        add r12d, -526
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
        cmp dword[win_x], r12d
        jle cmm_LBB57_24
        test r12d, r12d
        cmovg ebx, r12d
        mov dword[win_x], ebx
cmm_LBB57_24:
        cmp eax, r14d
        mov r12, r13
        jle cmm_LBB57_26
        xor eax, eax
        test r14d, r14d
        cmovg eax, r14d
        mov dword[win_y], eax
cmm_LBB57_26:
        test r12, r12
        jne cmm_LBB57_30
        cmp byte[uEdit], 0
        jne cmm_LBB57_32
        cmp byte[invisible], 1
        je cmm_LBB57_31
        lea rdi, [cmm_L_str_60]
        call _ZL17edit_box_set_textIPKcEvmT_
        jmp cmm_LBB57_34
cmm_LBB57_30:
        mov byte[from_web], 1
        call cmm_ticks
        mov qword[last_draw], rax
        mov qword[start_time], rax
        and dword[netdata_received], 0
        mov qword[speed_time], rax
        and dword[speed], 0
        lea rdi, [http]
        lea rdx, [web]
        mov rsi, r12
        call _ZN5_http5adoptIPKcEEmT_RN10NativeHttp14K64HttpHandoffE
        test rax, rax
        jne cmm_LBB57_33
cmm_LBB57_31:
        call _Z6DlFailv
cmm_LBB57_32:
        call _Z16StartDownloadingv
        jmp cmm_LBB57_34
cmm_LBB57_33:
        mov dword[pb+32], 16777215
        lea rax, [cmm_L_str_27]
        mov qword[active_status], rax
        mov edi, 2048
        call _ZL18EditBox_UpdateTextmj
        call _Z10DrawWindowv
cmm_LBB57_34:
        xor ebx, ebx
        cmp qword[http+8], 1
        setae r15b
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB57_44
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB57_37
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB57_37:
        mov bl, r15b
        lea rbx, [2*rbx - 1]
        mov byte[_ZL17cmm_pending_mouse], 0
        mov r12d, dword[_ZL5mouse.2]
cmm_LBB57_38:
        test r12b, 7
        mov rdx, rbx
        push 1
        pop rax
        cmovne rdx, rax
        mov esi, 2067
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r12b, 7
        je cmm_LBB57_54
        test rax, rax
        jne cmm_LBB57_54
        mov r13d, dword[_ZL5mouse.0]
        mov r14d, dword[_ZL5mouse.1]
        mov r15d, dword[_ZL5mouse.2]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp r13d, dword[_ZL5mouse.0]
        jne cmm_LBB57_46
        cmp r14d, dword[_ZL5mouse.1]
        jne cmm_LBB57_46
        mov eax, dword[_ZL5mouse.2]
        xor r15d, eax
        and r15d, 7
        and eax, 1792
        or eax, r15d
        jne cmm_LBB57_46
        test rbx, rbx
        push -1
        pop rbx
        js cmm_LBB57_38
        jmp cmm_LBB57_66
cmm_LBB57_44:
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
cmm_LBB57_45:
        call _Z10DrawWindowv
        jmp cmm_LBB57_66
cmm_LBB57_46:
        mov byte[_ZL17cmm_pending_mouse], 1
cmm_LBB57_47:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        lea rdi, [_ZL11cmm_buttons]
        jne cmm_LBB57_49
cmm_LBB57_48:
        mov byte[_ZL17cmm_pending_mouse], 1
        call _ZL11edit_canvasm
        mov edx, dword[_ZL5mouse.0]
        mov ecx, dword[_ZL5mouse.1]
        mov r8d, dword[_ZL5mouse.2]
        lea rdi, [ed]
        mov rsi, rax
        call qword[_ZL7cmm_box+40]
        jmp cmm_LBB57_66
cmm_LBB57_49:
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        imul rcx, rcx, 20
cmm_LBB57_50:
        test rcx, rcx
        je cmm_LBB57_48
        mov esi, eax
        sub esi, dword[rcx + rdi - 20]
        cmp esi, dword[rcx + rdi - 12]
        jae cmm_LBB57_53
        mov esi, edx
        sub esi, dword[rcx + rdi - 16]
        cmp esi, dword[rcx + rdi - 8]
        jb cmm_LBB57_64
cmm_LBB57_53:
        add rcx, -20
        jmp cmm_LBB57_50
cmm_LBB57_54:
        test rax, rax
        js cmm_LBB57_84
        push 1
        pop rdi
        test al, 16
        jne cmm_LBB57_65
        bt eax, 11
        jb cmm_LBB57_45
        test al, 2
        jne cmm_LBB57_47
        test al, 1
        je cmm_LBB57_66
        cmp byte[speed_test], 0
        je cmm_LBB57_70
        call _ZL6GetKeyv
        mov eax, dword[_ZL12key_scancode]
        cmp eax, 28
        je cmm_LBB57_78
        cmp eax, 1
        jne cmm_LBB57_79
        cmp qword[http+8], 0
        je cmm_LBB57_101
        push 3
        jmp cmm_LBB57_77
cmm_LBB57_64:
        movzx edi, word[rcx + rdi - 4]
cmm_LBB57_65:
        call _Z18ProcessButtonClicki
cmm_LBB57_66:
        xor ebx, ebx
cmm_LBB57_67:
        cmp qword[http+8], 0
        je cmm_LBB57_34
        cmp ebx, 31
        ja cmm_LBB57_34
        mov r14d, dword[http+20]
        call _Z15MonitorProgressv
        inc ebx
        cmp dword[http+20], r14d
        je cmm_LBB57_34
        jmp cmm_LBB57_67
cmm_LBB57_70:
        call _Z15ProcessKeyPressv
        mov eax, dword[_ZL12key_scancode]
        cmp eax, 60
        jne cmm_LBB57_72
        push 1
        pop rdi
        call _Z17ChooseDestinationb
        mov eax, dword[_ZL12key_scancode]
cmm_LBB57_72:
        cmp eax, 61
        jne cmm_LBB57_74
        xor edi, edi
        call _Z17ChooseDestinationb
        mov eax, dword[_ZL12key_scancode]
cmm_LBB57_74:
        cmp byte[complete], 1
        jne cmm_LBB57_66
        cmp eax, 49
        jne cmm_LBB57_66
        push 6
cmm_LBB57_77:
        pop rdi
        jmp cmm_LBB57_65
cmm_LBB57_78:
        call _Z16StartDownloadingv
        jmp cmm_LBB57_66
cmm_LBB57_79:
        cmp eax, 49
        jne cmm_LBB57_83
        cmp qword[http+8], 0
        jne cmm_LBB57_83
        lea rax, [test_result]
        cmp qword[active_status], rax
        jne cmm_LBB57_83
        call _Z12InitDownloadv
        lea rdi, [cmm_L_str_61]
        call _ZL17edit_box_set_textIPKcEvmT_
        jmp cmm_LBB57_45
cmm_LBB57_83:
        call _ZL12edit_box_keym
        jmp cmm_LBB57_66
cmm_LBB57_84:
        call _ZL11ExitProcessv
cmm_LBB57_85:
        lea rsi, [cmm_L_str_55]
        push 4
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB57_87
        mov al, 1
        mov byte[open_file], al
        mov byte[autoclose+8], al
        jmp cmm_LBB57_8
cmm_LBB57_87:
        lea rsi, [cmm_L_str_56]
        push 3
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB57_89
        mov byte[autoclose+8], 1
        jmp cmm_LBB57_4
cmm_LBB57_89:
        lea rsi, [cmm_L_str_57]
        push 6
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        je cmm_LBB57_97
        test r14, r14
        jne cmm_LBB57_92
        xor r12d, r12d
        xor r14d, r14d
        jmp cmm_LBB57_10
cmm_LBB57_92:
        xor eax, eax
        lea rcx, [cmm_L_str_58]
cmm_LBB57_93:
        mov dl, byte[r14 + rax]
        mov sil, byte[rax + rcx]
        test dl, dl
        je cmm_LBB57_96
        cmp dl, sil
        jne cmm_LBB57_96
        inc rax
        jmp cmm_LBB57_93
cmm_LBB57_96:
        cmp dl, sil
        jne cmm_LBB57_9
cmm_LBB57_97:
        mov byte[speed_test], 1
        lea rax, [r14 + 5]
        lea rbx, [r14 + 6]
        xor ecx, ecx
        cmp byte[r14 + 5], 0
        cmove rbx, rax
        sete cl
        neg rcx
        cmp byte[r14 + rcx + 6], 0
        jne cmm_LBB57_99
        lea rdi, [uEdit]
        lea rdx, [cmm_L_str_59]
        xor r12d, r12d
        push -1
        pop r8
        mov esi, 4097
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB57_31
        jmp cmm_LBB57_100
cmm_LBB57_99:
        xor r12d, r12d
cmm_LBB57_100:
        mov r14, rbx
        jmp cmm_LBB57_10
cmm_LBB57_101:
        call _Z6DlExitv
_ZL12cmm_load_inib:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_ini], 0
        jne cmm_LBB58_11
        lea rdx, [cmm_L_str_69]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB58_16
        mov rbx, rax
        lea rcx, [cmm_L_str_70]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_15
        mov qword[_ZL7cmm_ini+16], rax
        lea rcx, [cmm_L_str_71]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_15
        mov qword[_ZL7cmm_ini+32], rax
        lea rsi, [cmm_L_str_72]
        lea rdx, [_ZL7cmm_ini+24]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB58_15
        lea rcx, [cmm_L_str_73]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_15
        mov qword[_ZL7cmm_ini+48], rax
        lea rsi, [cmm_L_str_74]
        lea rdx, [_ZL7cmm_ini+40]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB58_15
        lea rsi, [cmm_L_str_75]
        lea rdx, [_ZL7cmm_ini+72]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB58_15
        lea rcx, [cmm_L_str_76]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_15
        mov qword[_ZL7cmm_ini+56], rax
        lea rcx, [cmm_L_str_77]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_15
        mov qword[_ZL7cmm_ini+64], rax
        mov qword[_ZL7cmm_ini], rbx
cmm_LBB58_11:
        cmp byte[_ZL7cmm_ini+8], 0
        jne cmm_LBB58_14
        call qword[_ZL7cmm_ini+16]
        test eax, eax
        jne cmm_LBB58_16
        mov byte[_ZL7cmm_ini+8], 1
cmm_LBB58_14:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB58_15:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB58_16:
        call _ZL11ExitProcessv
_ZL12cmm_load_boxi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB59_10
        lea rdx, [cmm_L_str_78]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB59_12
        mov rbx, rax
        lea rcx, [cmm_L_str_79]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB59_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_80]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB59_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_81]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB59_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_82]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB59_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_83]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB59_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_84]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB59_11
        lea rsi, [cmm_L_str_85]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB59_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB59_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB59_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB59_12:
        call _ZL11ExitProcessv
_ZL13cmm_load_httpi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL8cmm_http], 0
        jne cmm_LBB60_7
        lea rdx, [cmm_L_str_86]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB60_9
        mov rbx, rax
        lea rcx, [cmm_L_str_87]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB60_8
        mov qword[_ZL8cmm_http+8], rax
        lea rsi, [cmm_L_str_88]
        lea rdx, [_ZL8cmm_http+24]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPN10NativeHttp12K64HttpStateEEEblPKcRT_
        test al, al
        je cmm_LBB60_8
        lea rsi, [cmm_L_str_89]
        lea rdx, [_ZL8cmm_http+32]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPN10NativeHttp12K64HttpStateEEEblPKcRT_
        test al, al
        je cmm_LBB60_8
        lea rsi, [cmm_L_str_90]
        lea rdx, [_ZL8cmm_http+40]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPN10NativeHttp12K64HttpStateEEEblPKcRT_
        test al, al
        je cmm_LBB60_8
        mov qword[_ZL8cmm_http], rbx
cmm_LBB60_7:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB60_8:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB60_9:
        call _ZL11ExitProcessv
_ZL6memmovmmj:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        cmp rdi, rsi
        jbe cmm_LBB61_1
        mov rdx, rcx
cmm_LBB61_5:
        sub rdx, 1
        jb cmm_LBB61_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB61_5
cmm_LBB61_1:
        xor edx, edx
cmm_LBB61_2:
        cmp rcx, rdx
        je cmm_LBB61_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB61_2
cmm_LBB61_7:
        pop rbp
        ret
_ZL6randomj:
        cmp byte[_ZL10cmm_seeded], 1
        jne cmm_LBB62_2
        mov ecx, dword[_ZL11__generator]
        jmp cmm_LBB62_3
cmm_LBB62_2:
        push rbp
        mov rbp, rsp
        call cmm_ticks
        mov rcx, rax
        mov dword[_ZL11__generator], ecx
        mov byte[_ZL10cmm_seeded], 1
        pop rbp
cmm_LBB62_3:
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
        align 2, 0x90
_ZN5_http5adoptIPKcEEmT_RN10NativeHttp14K64HttpHandoffE:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor r15d, r15d
        test rsi, rsi
        je cmm_LBB63_11
        mov rbx, rdi
        cmp qword[rdi + 8], 0
        jne cmm_LBB63_11
        mov r14, rdx
        mov r12, rsi
        call _ZL13cmm_load_httpi
        and qword[rbx + 24], 0
        and qword[rbx + 16], 0
        and qword[rbx + 48], 0
        and qword[rbx], 0
        and qword[rbx + 32], 0
        xor eax, eax
        cmp qword[_ZL8cmm_http+16], rax
        jne cmm_LBB63_5
        mov rdx, qword[_ZL8cmm_http]
        lea rcx, [cmm_L_str_100]
        xor r15d, r15d
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB63_11
        mov qword[_ZL8cmm_http+16], rax
cmm_LBB63_5:
        mov edi, 36904
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB63_8
        mov r15, rax
        mov rdi, rax
        mov rsi, r12
        mov rdx, r14
        call qword[_ZL8cmm_http+16]
        test eax, eax
        js cmm_LBB63_9
        add r14, 4
        mov qword[rbx], r14
        mov dword[rbx + 28], 1
        mov qword[rbx + 8], r15
        jmp cmm_LBB63_11
cmm_LBB63_8:
        mov dword[rbx + 48], 131072
        jmp cmm_LBB63_10
cmm_LBB63_9:
        mov eax, dword[r15 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r15], rdx
        mov qword[rcx + 8*rax], r15
cmm_LBB63_10:
        xor r15d, r15d
cmm_LBB63_11:
        mov rax, r15
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL9cmm_writeiiijPKcij:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov dword[rbp - 124], r9d
        mov dword[rbp - 96], ecx
        mov qword[rbp - 168], r8
        test r8, r8
        setne cl
        mov dword[rbp - 80], esi
        cmp esi, dword[frame_h]
        setl sil
        mov eax, dword[frame_w]
        mov dword[rbp - 44], edi
        cmp edi, eax
        setl dil
        and dil, sil
        and dil, cl
        cmp dil, 1
        jne cmm_LBB64_45
        mov ecx, edx
        and ecx, 15
        mov qword[rbp - 120], rcx
        lea esi, [rcx + 1]
        and edx, 16
        mov edi, edx
        shr edi, 3
        add edi, 6
        test edx, edx
        push 9
        pop rcx
        push 16
        pop rdx
        cmove edx, ecx
        lea rcx, [cmm_font6]
        lea r8, [cmm_font8]
        cmove r8, rcx
        mov qword[rbp - 176], r8
        mov dword[rbp - 128], edi
        imul edi, esi
        mov dword[rbp - 76], edi
        mov qword[rbp - 72], rdx
        mov ecx, edx
        mov dword[rbp - 48], esi
        imul ecx, esi
        mov dword[rbp - 104], ecx
cmm_LBB64_2:
        mov rcx, qword[rbp - 168]
        movzx ecx, byte[rcx]
        test ecx, ecx
        je cmm_LBB64_45
        cmp dword[rbp - 44], eax
        jge cmm_LBB64_45
        mov rbx, rcx
        cmp dword[rbp - 124], 0
        je cmm_LBB64_6
        mov edi, dword[rbp - 44]
        mov esi, dword[rbp - 80]
        mov edx, dword[rbp - 76]
        mov ecx, dword[rbp - 104]
        mov r8d, dword[rbp + 16]
        call _ZL7DrawBariiiij
cmm_LBB64_6:
        inc qword[rbp - 168]
        imul ebx, dword[rbp - 72]
        add rbx, qword[rbp - 176]
        mov qword[rbp - 112], rbx
        xor eax, eax
cmm_LBB64_7:
        cmp rax, qword[rbp - 72]
        je cmm_LBB64_46
        mov qword[rbp - 56], rax
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 56]
        movzx eax, byte[rax + rcx]
        mov dword[rbp - 84], eax
        mov eax, dword[rbp - 48]
        mov ecx, eax
        imul ecx, dword[rbp - 56]
        mov qword[rbp - 200], rcx
        mov ecx, eax
        mov rax, qword[rbp - 56]
        imul ecx, eax
        add ecx, dword[rbp - 80]
        mov dword[rbp - 100], ecx
        xor ebx, ebx
cmm_LBB64_9:
        cmp ebx, dword[rbp - 128]
        je cmm_LBB64_10
        push 1
        pop rdx
        mov ecx, ebx
        shl edx, cl
        mov eax, dword[rbp - 84]
        bt eax, ebx
        jae cmm_LBB64_14
        mov edi, ebx
        mov ecx, dword[rbp - 48]
        imul edi, ecx
        add edi, dword[rbp - 44]
        mov esi, dword[rbp - 100]
        mov edx, ecx
        mov r8d, dword[rbp - 96]
        call _ZL7DrawBariiiij
cmm_LBB64_13:
        inc ebx
        mov rax, qword[rbp - 56]
        jmp cmm_LBB64_9
cmm_LBB64_14:
        cmp dword[rbp - 120], 0
        je cmm_LBB64_13
        mov eax, ebx
        imul eax, dword[rbp - 48]
        add eax, dword[rbp - 44]
        mov dword[rbp - 136], eax
        push -1
        pop rax
        mov edi, eax
        mov qword[rbp - 184], rbx
        mov dword[rbp - 92], edx
cmm_LBB64_16:
        cmp edi, 1
        jg cmm_LBB64_13
        lea eax, [rdi + rbx]
        mov dword[rbp - 88], eax
        cmp eax, 7
        ja cmm_LBB64_44
        push 1
        pop rax
        mov ecx, dword[rbp - 88]
        shl eax, cl
        mov dword[rbp - 60], eax
        mov eax, dword[rbp - 84]
        bt eax, ecx
        jae cmm_LBB64_44
        mov ecx, ebx
        sub ecx, edi
        push 1
        pop rax
        mov dword[rbp - 64], ecx
        shl eax, cl
        mov dword[rbp - 132], eax
        push -1
        pop rax
        mov r12d, eax
        mov qword[rbp - 192], rdi
cmm_LBB64_20:
        cmp r12d, 1
        jg cmm_LBB64_44
        cmp ebx, 7
        ja cmm_LBB64_29
        mov rax, qword[rbp - 56]
        add eax, r12d
        cmp eax, dword[rbp - 72]
        jae cmm_LBB64_29
        mov eax, eax
        mov rcx, qword[rbp - 112]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 92], eax
        je cmm_LBB64_29
        mov rcx, qword[rbp - 56]
        mov esi, ecx
        sub esi, r12d
        mov edx, eax
        mov ecx, dword[rbp - 88]
        shr edx, cl
        cmp esi, dword[rbp - 72]
        jae cmm_LBB64_47
        mov ecx, esi
        mov rsi, qword[rbp - 112]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB64_26
        push 1
        pop r14
        test dword[rbp - 60], ecx
        je cmm_LBB64_36
        and ecx, dword[rbp - 92]
        jne cmm_LBB64_36
        mov rax, qword[rbp - 56]
        sub eax, r12d
        sub eax, r12d
        push 2
        pop r14
        cmp eax, dword[rbp - 72]
        jae cmm_LBB64_36
        mov esi, dword[rbp - 64]
        cmp esi, 8
        setb dl
        mov eax, eax
        mov rcx, qword[rbp - 112]
        movzx eax, byte[rcx + rax]
        xor r14d, r14d
        test dword[rbp - 60], eax
        sete cl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB64_34
        bt eax, esi
        push 2
        pop r14
        sbb r14d, 0
        jmp cmm_LBB64_36
cmm_LBB64_47:
        cmp dword[rbp - 64], 8
        setb cl
        push 1
        pop r14
        test dl, cl
        je cmm_LBB64_36
cmm_LBB64_28:
        test dword[rbp - 132], eax
        jne cmm_LBB64_29
        jmp cmm_LBB64_36
cmm_LBB64_26:
        test dword[rbp - 60], ecx
        je cmm_LBB64_27
cmm_LBB64_29:
        add r12d, 2
        mov rbx, qword[rbp - 184]
        jmp cmm_LBB64_20
cmm_LBB64_27:
        push 1
        pop r14
        cmp dword[rbp - 64], 7
        jbe cmm_LBB64_28
        jmp cmm_LBB64_36
cmm_LBB64_34:
        mov r14b, cl
        inc r14d
cmm_LBB64_36:
        xor ebx, ebx
        mov rax, qword[rbp - 120]
        mov r15d, eax
        xor ecx, ecx
        mov dword[rbp - 140], r14d
cmm_LBB64_37:
        mov rax, qword[rbp - 120]
        mov r13d, eax
        sub r13d, ecx
        je cmm_LBB64_29
        mov dword[rbp - 144], ecx
        mov ecx, dword[rbp - 48]
        sub ecx, r13d
        test edi, edi
        mov eax, 0
        cmovs ecx, eax
        add ecx, dword[rbp - 136]
        mov dword[rbp - 156], ecx
        mov dword[rbp - 148], r15d
        mov dword[rbp - 152], ebx
cmm_LBB64_39:
        sub r14d, 1
        jb cmm_LBB64_40
        test r12d, r12d
        mov esi, r15d
        cmovs esi, ebx
        mov rax, qword[rbp - 200]
        add eax, esi
        cmp eax, dword[rbp - 104]
        jae cmm_LBB64_43
        add esi, dword[rbp - 100]
        mov edi, dword[rbp - 156]
        mov edx, r13d
        push 1
        pop rcx
        mov r8d, dword[rbp - 96]
        call _ZL7DrawBariiiij
cmm_LBB64_43:
        inc ebx
        dec r15d
        jmp cmm_LBB64_39
cmm_LBB64_40:
        mov ecx, dword[rbp - 144]
        inc ecx
        mov r14d, dword[rbp - 140]
        mov ebx, dword[rbp - 152]
        add ebx, r14d
        mov r15d, dword[rbp - 148]
        sub r15d, r14d
        mov rdi, qword[rbp - 192]
        jmp cmm_LBB64_37
cmm_LBB64_44:
        add edi, 2
        jmp cmm_LBB64_16
cmm_LBB64_10:
        inc rax
        jmp cmm_LBB64_7
cmm_LBB64_46:
        mov eax, dword[rbp - 76]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB64_2
cmm_LBB64_45:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL17cmm_key_characterhh:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je cmm_LBB65_1
cmm_LBB65_22:
        pop rbp
        ret
cmm_LBB65_1:
        cmp sil, 71
        je cmm_LBB65_15
        movzx eax, sil
        cmp eax, 72
        je cmm_LBB65_13
        cmp eax, 73
        je cmm_LBB65_17
        cmp eax, 75
        je cmm_LBB65_5
        cmp eax, 83
        je cmm_LBB65_19
        cmp eax, 79
        je cmm_LBB65_16
        cmp eax, 80
        je cmm_LBB65_14
        cmp eax, 81
        je cmm_LBB65_18
        cmp eax, 82
        je cmm_LBB65_20
        cmp eax, 77
        jne cmm_LBB65_21
        mov al, -77
        jmp cmm_LBB65_22
cmm_LBB65_14:
        mov al, -79
        jmp cmm_LBB65_22
cmm_LBB65_13:
        mov al, -78
        jmp cmm_LBB65_22
cmm_LBB65_20:
        mov al, -71
        jmp cmm_LBB65_22
cmm_LBB65_18:
        mov al, -73
        jmp cmm_LBB65_22
cmm_LBB65_5:
        mov al, -80
        jmp cmm_LBB65_22
cmm_LBB65_21:
        xor eax, eax
        jmp cmm_LBB65_22
cmm_LBB65_16:
        mov al, -75
        jmp cmm_LBB65_22
cmm_LBB65_19:
        mov al, -74
        jmp cmm_LBB65_22
cmm_LBB65_15:
        mov al, -76
        jmp cmm_LBB65_22
cmm_LBB65_17:
        mov al, -72
        jmp cmm_LBB65_22
_ZL11edit_canvasm:
        push rbp
        mov rbp, rsp
        call _ZL10cmm_canvasv
        test byte[ed+58], 1
        lea rcx, [_ZZL10cmm_canvasvE6canvas]
        lea rax, [_ZZL11edit_canvasmE7unicode]
        cmove rax, rcx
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
cmm_LBB67_1:
        cmp rcx, rdi
        jae cmm_LBB67_4
        cmp ebx, 22
        je cmm_LBB67_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB67_1
cmm_LBB67_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB67_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB67_11
cmm_LBB67_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB67_7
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
        js cmm_LBB67_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB67_10
cmm_LBB67_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB67_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB67_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB67_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB67_11
_ZL10cmm_to_oemPcjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        test esi, esi
        sete al
        cmp edx, 1
        sete cl
        or cl, al
        mov eax, esi
        jne cmm_LBB68_4
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        mov rdi, rax
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB68_2
        mov r12, rax
        mov rdi, r15
        mov rsi, rax
        mov edx, r14d
        mov ecx, ebx
        call cmm_clip_convert
        mov ecx, dword[r12 - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[r12], rsi
        mov qword[rdx + 8*rcx], r12
        jmp cmm_LBB68_4
cmm_LBB68_2:
        push -1
        pop rax
cmm_LBB68_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL10cmm_canvasv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL12cmm_load_boxi
_ZL13WriteTextUTF8iiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 68], ecx
        mov dword[rbp - 52], edx
        mov dword[rbp - 64], esi
        mov dword[rbp - 60], edi
        mov qword[rbp - 80], r8
        test r8, r8
        je cmm_LBB70_55
        mov r10d, dword[rbp - 52]
        mov eax, r10d
        and eax, 16
        and r10d, 15
        inc r10d
        mov ecx, eax
        shr ecx, 3
        add ecx, 6
        mov dword[rbp - 84], ecx
        xor ecx, ecx
        test eax, eax
        sete cl
        push 9
        pop rax
        push 16
        pop rdx
        cmove edx, eax
        mov dword[rbp - 92], edx
        inc ecx
        mov dword[rbp - 96], ecx
        mov dword[rbp - 48], r10d
cmm_LBB70_2:
        mov r14d, dword[rbp - 60]
        mov rax, qword[rbp - 80]
        movzx esi, byte[rax]
        test esi, esi
        je cmm_LBB70_55
        mov eax, dword[frame_w]
        cmp r14d, eax
        jge cmm_LBB70_55
        test sil, sil
        js cmm_LBB70_6
        mov edx, esi
        push 1
        pop rcx
cmm_LBB70_17:
        mov edi, ecx
        mov r12d, edx
        jmp cmm_LBB70_18
cmm_LBB70_6:
        lea ecx, [rsi + 11]
        push 63
        pop rdx
        mov r12d, edx
        push 1
        pop rdi
        cmp cl, -51
        jb cmm_LBB70_18
        cmp sil, -16
        push 4
        pop rcx
        sbb ecx, 0
        cmp sil, -32
        push 2
        pop rdx
        cmovb ecx, edx
        push 127
        pop rdx
        shr edx, cl
        and edx, esi
cmm_LBB70_8:
        cmp rdi, rcx
        jae cmm_LBB70_12
        mov r8, qword[rbp - 80]
        movzx r8d, byte[r8 + rdi]
        mov r9d, r8d
        and r9d, -64
        cmp r9d, 128
        jne cmm_LBB70_10
        shl edx, 6
        and r8d, 63
        or edx, r8d
        inc rdi
        jmp cmm_LBB70_8
cmm_LBB70_12:
        and sil, -16
        cmp sil, -32
        jne cmm_LBB70_14
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp edx, 2048
        jb cmm_LBB70_18
cmm_LBB70_14:
        cmp ecx, 4
        jne cmm_LBB70_16
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp edx, 65536
        jb cmm_LBB70_18
cmm_LBB70_16:
        mov esi, edx
        and esi, -2048
        cmp esi, 55296
        sete sil
        cmp edx, 1114112
        setae dil
        or dil, sil
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        je cmm_LBB70_17
        jmp cmm_LBB70_18
cmm_LBB70_10:
        push 63
        pop rcx
        mov r12d, ecx
        push 1
        pop rdi
cmm_LBB70_18:
        lea r8d, [r12 - 12288]
        cmp r8d, 28672
        setb cl
        mov r9d, dword[rbp - 84]
        shl r9d, cl
        mov ecx, r9d
        imul ecx, r10d
        add ecx, r14d
        mov dword[rbp - 60], ecx
        cmp ecx, eax
        jg cmm_LBB70_55
        add qword[rbp - 80], rdi
        cmp r8d, 28671
        mov dword[rbp - 56], r8d
        ja cmm_LBB70_31
        cmp byte[_ZZL14cmm_wide_glyphjE5tried], 1
        jne cmm_LBB70_24
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        jmp cmm_LBB70_22
cmm_LBB70_31:
        cmp r12d, 128
        jb cmm_LBB70_30
        mov edi, r12d
        mov ebx, r9d
        call compact_unicode_glyph
        mov r9d, ebx
        mov r8d, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
        mov r11, rax
        jmp cmm_LBB70_33
cmm_LBB70_24:
        mov byte[_ZZL14cmm_wide_glyphjE5tried], 1
        mov edi, 917504
        mov ebx, r9d
        call _ZL16cmm_try_allocatem
        mov qword[_ZZL14cmm_wide_glyphjE5tiles], rax
        test rax, rax
        je cmm_LBB70_30
        mov edx, 917504
        lea rdi, [cmm_L_str_62]
        mov rsi, rax
        call load_bounded
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        cmp rax, 917504
        jne cmm_LBB70_27
        mov r10d, dword[rbp - 48]
        mov r8d, dword[rbp - 56]
        mov r9d, ebx
cmm_LBB70_22:
        test rcx, rcx
        je cmm_LBB70_30
        mov eax, r12d
        shl eax, 5
        lea r11, [rcx + rax]
        add r11, -393216
cmm_LBB70_33:
        test r11, r11
        je cmm_LBB70_30
        xor ebx, ebx
        mov dword[rbp - 88], r14d
        mov qword[rbp - 112], r11
cmm_LBB70_35:
        cmp ebx, dword[rbp - 92]
        je cmm_LBB70_2
        test byte[rbp - 52], 16
        jne cmm_LBB70_56
        cmp r8d, 28672
        jae cmm_LBB70_39
        mov esi, ebx
        shl esi, 4
        mov eax, esi
        xor edx, edx
        push 9
        pop rdi
        div edi
        mov ecx, eax
        add esi, 16
        mov eax, esi
        xor edx, edx
        div edi
        jmp cmm_LBB70_40
cmm_LBB70_56:
        lea eax, [rbx + 1]
        mov ecx, ebx
        jmp cmm_LBB70_40
cmm_LBB70_39:
        imul esi, ebx, 14
        mov eax, esi
        xor edx, edx
        push 9
        pop rdi
        div edi
        mov ecx, eax
        inc ecx
        add esi, 14
        mov eax, esi
        xor edx, edx
        div edi
        inc eax
cmm_LBB70_40:
        mov ecx, ecx
        cdqe
        xor r13d, r13d
cmm_LBB70_41:
        cmp rcx, rax
        jae cmm_LBB70_42
        cmp r8d, 28671
        ja cmm_LBB70_47
        movzx edx, word[r11 + 2*rcx]
        rol dx, 8
        movzx edx, dx
        jmp cmm_LBB70_48
cmm_LBB70_47:
        movzx edx, byte[r11 + rcx]
cmm_LBB70_48:
        or r13d, edx
        inc rcx
        jmp cmm_LBB70_41
cmm_LBB70_42:
        mov qword[rbp - 120], rbx
        mov eax, ebx
        imul eax, r10d
        add eax, dword[rbp - 64]
        mov dword[rbp - 100], eax
        xor ebx, ebx
        push 16
        pop rax
        mov r15d, eax
cmm_LBB70_43:
        cmp r9d, ebx
        je cmm_LBB70_44
        cmp r8d, 28671
        ja cmm_LBB70_51
        lea eax, [r15 - 16]
        xor edx, edx
        div r9d
        mov esi, 65535
        mov ecx, eax
        shr esi, cl
        mov eax, r15d
        xor edx, edx
        div r9d
        mov edx, 65535
        mov ecx, eax
        shr edx, cl
        xor edx, esi
        jmp cmm_LBB70_52
cmm_LBB70_51:
        mov edx, dword[rbp - 96]
        mov ecx, ebx
        shl edx, cl
cmm_LBB70_52:
        test edx, r13d
        je cmm_LBB70_54
        mov edi, r14d
        mov esi, dword[rbp - 100]
        mov edx, r10d
        mov ecx, r10d
        mov r8d, dword[rbp - 68]
        mov r12d, r9d
        call _ZL7DrawBariiiij
        mov r9d, r12d
        mov r8d, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
cmm_LBB70_54:
        inc ebx
        add r15d, 16
        add r14d, r10d
        jmp cmm_LBB70_43
cmm_LBB70_44:
        mov rbx, qword[rbp - 120]
        inc ebx
        mov r14d, dword[rbp - 88]
        mov r11, qword[rbp - 112]
        jmp cmm_LBB70_35
cmm_LBB70_27:
        test rcx, rcx
        je cmm_LBB70_29
        mov eax, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdx, qword[rsi + 8*rax]
        mov qword[rcx], rdx
        mov qword[rsi + 8*rax], rcx
cmm_LBB70_29:
        and qword[_ZZL14cmm_wide_glyphjE5tiles], 0
cmm_LBB70_30:
        cmp r12d, 128
        push 63
        pop rax
        cmovae r12d, eax
        mov byte[rbp - 42], r12b
        mov byte[rbp - 41], 0
        mov edi, r14d
        mov esi, dword[rbp - 64]
        mov edx, dword[rbp - 52]
        mov ecx, dword[rbp - 68]
        lea r8, [rbp - 42]
        call _ZL9WriteTextiiijPKc
        mov r10d, dword[rbp - 48]
        jmp cmm_LBB70_2
cmm_LBB70_55:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer:
        mov byte[rdi], 0
        test rsi, rsi
        je cmm_LBB71_1
        push rbp
        mov rbp, rsp
        mov ecx, 4096
        cmp rdx, rcx
        cmovb rcx, rdx
        xor edx, edx
cmm_LBB71_4:
        cmp rcx, rdx
        setne al
        je cmm_LBB71_6
        mov r8b, byte[rsi + rdx]
        mov byte[rdi + rdx], r8b
        inc rdx
        test r8b, r8b
        jne cmm_LBB71_4
cmm_LBB71_6:
        pop rbp
        ret
cmm_LBB71_1:
        mov al, 1
        ret
_ZL17cmm_dialog_redrawv:
        push rbp
        mov rbp, rsp
        call qword[_ZL8cmm_proc+24]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB72_2
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB72_2:
        pop rbp
        ret
_ZL15cmm_dialog_fits15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB73_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        mov rdi, rdx
        call _ZL10cmm_lengthPKc
        mov eax, eax
        cmp rbx, rax
        seta al
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB73_1:
        mov al, 1
        ret
_ZL15cmm_dialog_copy15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB74_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call _ZL10cmm_lengthPKc
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZL6memmovmmj
cmm_LBB74_1:
        ret
        align 2, 0x90
_ZN5_http5hfreeEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi + 8]
        test rdi, rdi
        je cmm_LBB75_6
        call qword[_ZL8cmm_http+40]
        mov rax, qword[rbx + 8]
        test rax, rax
        je cmm_LBB75_3
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB75_3:
        mov rax, qword[rbx + 32]
        test rax, rax
        je cmm_LBB75_5
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB75_5:
        and byte[rbx + 48], -33
        and qword[rbx + 32], 0
        and qword[rbx + 8], 0
        and dword[rbx + 28], 0
        and dword[rbx + 52], 0
cmm_LBB75_6:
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
        jle cmm_LBB76_2
        mov qword[rbx], rax
cmm_LBB76_2:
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
        jle cmm_LBB77_2
        mov qword[rbx], rax
cmm_LBB77_2:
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
        jle cmm_LBB78_2
        mov qword[rbx], rax
cmm_LBB78_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB79_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB79_2:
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
        je cmm_LBB80_2
        mov rdi, rbx
        call _ZN5_http4stopEv
cmm_LBB80_2:
        mov qword[rbx], r14
        and qword[rbx + 24], 0
        and qword[rbx + 16], 0
        and qword[rbx + 48], 0
        and qword[rbx + 32], 0
        test r14, r14
        je cmm_LBB80_3
        mov dword[rbp - 44], r13d
        mov edi, 36904
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB80_5
        mov r13, rax
        mov rdi, rax
        mov rsi, r14
        call qword[_ZL8cmm_http+8]
        test eax, eax
        js cmm_LBB80_7
        mov qword[rbx + 8], r13
        movzx r8d, r12b
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r15
        mov ecx, dword[rbp - 44]
        call _ZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjb
        test al, al
        je cmm_LBB80_10
        mov rdi, r13
        call qword[_ZL8cmm_http+24]
        test eax, eax
        js cmm_LBB80_10
        mov dword[rbx + 28], 1
        mov rax, qword[rbx + 8]
        jmp cmm_LBB80_12
cmm_LBB80_5:
        mov dword[rbx + 48], 131072
        jmp cmm_LBB80_3
cmm_LBB80_10:
        mov rdi, rbx
        call _ZN5_http4stopEv
        jmp cmm_LBB80_3
cmm_LBB80_7:
        mov eax, dword[r13 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r13], rdx
        mov qword[rcx + 8*rax], r13
cmm_LBB80_3:
        xor eax, eax
cmm_LBB80_12:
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
        je cmm_LBB81_6
        cmp eax, dword[rsi + 8]
        jae cmm_LBB81_2
        mov eax, eax
cmm_LBB81_4:
        cmp rax, 3
        jbe cmm_LBB81_5
        mov r9, qword[rbp - 56]
        lea r10, [rax - 1]
        mov esi, r10d
        mov sil, byte[r9 + rsi]
        mov byte[r9 + rax], sil
        mov rax, r10
        jmp cmm_LBB81_4
cmm_LBB81_5:
        inc dword[rbp - 44]
        mov rax, qword[rbp - 56]
        mov byte[rax], 80
        mov rax, qword[rbp - 56]
        mov byte[rax + 1], 79
        mov rax, qword[rbp - 56]
        mov byte[rax + 2], 83
        mov rax, qword[rbp - 56]
        mov byte[rax + 3], 84
cmm_LBB81_6:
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
        lea r13, [cmm_L_str_94]
        cmovne r13, rax
        lea rsi, [cmm_L_str_95]
        lea r14, [cmm_L_str_96]
        lea r15, [cmm_L_str_97]
        push 1
        pop rbx
cmm_LBB81_7:
        cmp byte[r13], 0
        je cmm_LBB81_25
        mov rdi, r13
        call _ZL9cmm_fieldPKcS0_
        test al, al
        jne cmm_LBB81_2
        mov rdi, r13
        mov rsi, r14
        call _ZL9cmm_fieldPKcS0_
        test al, al
        jne cmm_LBB81_2
        mov rdi, r13
        mov rsi, r15
        call _ZL9cmm_fieldPKcS0_
        test al, al
        jne cmm_LBB81_2
        mov rdi, r13
        lea rsi, [cmm_L_str_98]
        call _ZL9cmm_fieldPKcS0_
        test al, al
        jne cmm_LBB81_2
        xor r15d, r15d
        xor r14d, r14d
cmm_LBB81_13:
        movzx eax, byte[r13]
        cmp eax, 58
        je cmm_LBB81_19
        test eax, eax
        je cmm_LBB81_21
        cmp eax, 10
        je cmm_LBB81_21
        cmp eax, 13
        je cmm_LBB81_21
        test r14b, 1
        mov r14b, 1
        jne cmm_LBB81_20
        xor r14d, r14d
        cmp al, 33
        jb cmm_LBB81_42
        jmp cmm_LBB81_20
cmm_LBB81_19:
        test r15, r15
        movzx r14d, r14b
        cmovne r14d, ebx
cmm_LBB81_20:
        inc r13
        movsx esi, al
        mov rdi, r12
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        dec r15
        test al, al
        je cmm_LBB81_2
        jmp cmm_LBB81_13
cmm_LBB81_21:
        test r14b, 1
        je cmm_LBB81_2
        mov rdi, r12
        push 13
        pop rsi
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB81_2
        mov rdi, r12
        push 10
        pop rsi
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB81_2
        xor eax, eax
        cmp byte[r13], 13
        sete al
        xor ecx, ecx
        cmp byte[r13 + rax], 10
        sete cl
        add r13, rax
        add r13, rcx
        lea rsi, [cmm_L_str_95]
        lea r14, [cmm_L_str_96]
        lea r15, [cmm_L_str_97]
        jmp cmm_LBB81_7
cmm_LBB81_25:
        cmp byte[rbp - 76], 0
        je cmm_LBB81_36
        xor r14d, r14d
        lea r15, [cmm_L_str_99]
        lea rbx, [rbp - 112]
cmm_LBB81_27:
        cmp r14, 65
        je cmm_LBB81_29
        movsx esi, byte[r14 + r15]
        inc r14
        mov rdi, rbx
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB81_2
        jmp cmm_LBB81_27
cmm_LBB81_29:
        mov rax, qword[rbp - 72]
        mov edi, dword[rbp - 60]
        cmp edi, dword[rax + 8]
        ja cmm_LBB81_2
        test edi, edi
        setne al
        cmp qword[rbp - 88], 0
        sete cl
        test cl, al
        jne cmm_LBB81_2
        call _ZL4itoai
        mov rbx, rax
        lea r14, [rbp - 112]
cmm_LBB81_32:
        mov al, byte[rbx]
        test al, al
        je cmm_LBB81_34
        inc rbx
        movsx esi, al
        mov rdi, r14
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB81_2
        jmp cmm_LBB81_32
cmm_LBB81_34:
        lea rdi, [rbp - 112]
        push 13
        pop rsi
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB81_2
        lea rdi, [rbp - 112]
        push 10
        pop rsi
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB81_2
cmm_LBB81_36:
        lea rdi, [rbp - 112]
        push 13
        pop rsi
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB81_2
        lea rdi, [rbp - 112]
        push 10
        pop rsi
        call _ZZN5_http5buildEPN10NativeHttp12K64HttpStateEPKhjbENKUlcE_clEc
        test al, al
        je cmm_LBB81_2
        mov rax, qword[rbp - 72]
        mov eax, dword[rax + 8]
        sub eax, dword[rbp - 44]
        mov ecx, dword[rbp - 60]
        cmp ecx, eax
        jbe cmm_LBB81_39
cmm_LBB81_2:
        xor r14d, r14d
cmm_LBB81_42:
        mov eax, r14d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB81_39:
        mov eax, ecx
        xor ecx, ecx
        mov r9, qword[rbp - 88]
cmm_LBB81_40:
        cmp rax, rcx
        je cmm_LBB81_41
        mov dl, byte[r9 + rcx]
        mov rsi, qword[rbp - 56]
        mov edi, dword[rbp - 44]
        lea r8d, [rdi + 1]
        mov dword[rbp - 44], r8d
        mov byte[rsi + rdi], dl
        inc rcx
        jmp cmm_LBB81_40
cmm_LBB81_41:
        mov eax, dword[rbp - 44]
        mov rcx, qword[rbp - 72]
        mov dword[rcx + 12], eax
        mov r14b, 1
        jmp cmm_LBB81_42
_ZL9cmm_fieldPKcS0_:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
cmm_LBB82_1:
        mov dl, byte[rsi + rcx]
        movzx r8d, byte[rdi + rcx]
        test dl, dl
        je cmm_LBB82_6
        xor eax, eax
        test r8d, r8d
        je cmm_LBB82_7
        cmp r8d, 58
        je cmm_LBB82_7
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
        je cmm_LBB82_1
        xor eax, eax
        jmp cmm_LBB82_7
cmm_LBB82_6:
        cmp r8d, 58
        sete al
cmm_LBB82_7:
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
        jae cmm_LBB83_2
        mov rdi, qword[rdi + 16]
        mov rdi, qword[rdi]
        lea r8d, [rax + 1]
        mov dword[rcx], r8d
        mov byte[rdi + rax], sil
cmm_LBB83_2:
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
        db 47,0
cmm_L_str_8:
        db 67,97,110,110,111,116,32,111,112,101,110,32,116,104,101,32,102,105,108,101,32,100,105,97,108,111,103,46,0
cmm_L_str_9:
        db 68,111,119,110,108,111,97,100,32,116,111,58,0
cmm_L_str_10:
        db 78,101,116,119,111,114,107,32,115,112,101,101,100,32,116,101,115,116,0
cmm_L_str_11:
        db 68,111,119,110,108,111,97,100,32,77,97,110,97,103,101,114,0
cmm_L_str_12:
        db 67,97,110,99,101,108,0
cmm_L_str_13:
        db 79,112,101,110,32,102,105,108,101,0
cmm_L_str_14:
        db 32,83,104,111,119,32,105,110,32,102,111,108,100,101,114,32,0
cmm_L_str_15:
        db 78,101,119,32,100,111,119,110,108,111,97,100,0
cmm_L_str_16:
        db 70,111,108,100,101,114,46,46,46,32,32,70,51,0
cmm_L_str_17:
        db 83,97,118,101,32,97,115,46,46,46,32,32,70,50,0
cmm_L_str_18:
        db 83,116,97,114,116,32,116,101,115,116,0
cmm_L_str_19:
        db 68,111,119,110,108,111,97,100,0
cmm_L_str_20:
        db 78,101,116,119,111,114,107,32,115,112,101,101,100,32,116,101,115,116,46,32,78,111,32,102,105,108,101,32,105,115,32,115,97,118,101,100,46,0
cmm_L_str_21:
        db 69,110,116,101,114,32,116,111,32,114,101,116,114,121,32,32,32,32,78,32,102,111,114,32,97,32,110,101,119,32,85,82,76,32,32,32,32,69,115,99,32,116,111,32,99,97,110,99,101,108,32,111,114,32,99,108,111,115,101,0
cmm_L_str_22:
        db 82,101,97,100,121,32,116,111,32,100,111,119,110,108,111,97,100,32,94,95,94,0
cmm_L_str_23:
        db 68,111,119,110,108,111,97,100,32,109,97,110,97,103,101,114,0
cmm_L_str_24:
        db 104,116,116,112,115,58,47,47,0
cmm_L_str_25:
        db 72,84,84,80,83,32,114,101,113,117,105,114,101,115,32,112,114,111,120,121,95,97,100,100,114,101,115,115,32,105,110,32,97,112,112,46,105,110,105,0
cmm_L_str_26:
        db 69,114,114,111,114,32,119,104,105,108,101,32,115,116,97,114,116,105,110,103,32,100,111,119,110,108,111,97,100,0
cmm_L_str_27:
        db 68,111,119,110,108,111,97,100,105,110,103,46,46,46,0
cmm_L_str_28:
        db 70,105,108,101,32,115,97,118,101,100,32,97,115,32,0
cmm_L_str_29:
        db 46,46,46,0
cmm_L_str_30:
        db 47,80,82,79,71,82,65,77,83,47,75,73,86,46,66,73,78,0
cmm_L_str_31:
        db 46,122,105,112,0
cmm_L_str_32:
        db 45,104,32,34,0
cmm_L_str_33:
        db 47,83,89,83,47,85,78,90,0
cmm_L_str_34:
        db 47,83,89,83,47,64,79,80,69,78,0
cmm_L_str_35:
        db 82,101,99,101,105,118,101,100,32,0
cmm_L_str_36:
        db 32,98,121,116,101,115,32,40,0
cmm_L_str_37:
        db 32,75,66,47,115,41,0
cmm_L_str_38:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,102,105,108,101,0
cmm_L_str_39:
        db 70,105,108,101,32,115,97,118,101,100,44,32,117,110,97,98,108,101,32,116,111,32,115,116,97,114,116,32,104,97,110,100,108,101,114,46,0
cmm_L_str_40:
        db 68,111,119,110,108,111,97,100,32,99,111,109,112,108,101,116,101,100,32,115,117,99,99,101,115,115,102,117,108,108,121,46,0
cmm_L_str_41:
        db 68,111,119,110,108,111,97,100,32,105,110,116,101,114,114,117,112,116,101,100,44,32,110,111,116,104,105,110,103,32,115,97,118,101,100,46,0
cmm_L_str_42:
        db 67,111,117,108,100,32,110,111,116,32,119,114,105,116,101,32,102,105,108,101,0
cmm_L_str_43:
        db 73,110,118,97,108,105,100,32,111,114,32,101,120,99,101,115,115,105,118,101,32,114,101,100,105,114,101,99,116,115,0
cmm_L_str_44:
        db 67,97,110,110,111,116,32,102,111,108,108,111,119,32,114,101,100,105,114,101,99,116,0
cmm_L_str_45:
        db 72,84,84,80,32,101,114,114,111,114,44,32,110,111,116,104,105,110,103,32,115,97,118,101,100,46,0
cmm_L_str_46:
        db 47,80,82,79,71,82,65,77,83,47,69,79,76,73,84,69,46,66,73,78,0
cmm_L_str_47:
        db 47,116,109,112,48,47,49,0
cmm_L_str_48:
        db 47,116,109,112,48,47,49,47,68,111,119,110,108,111,97,100,115,0
cmm_L_str_49:
        db 47,68,111,119,110,108,111,97,100,115,0
cmm_L_str_50:
        db 67,108,111,115,101,32,116,104,105,115,32,119,105,110,100,111,119,32,119,104,101,110,32,100,111,119,110,108,111,97,100,32,99,111,109,112,108,101,116,101,115,0
cmm_L_str_51:
        db 45,119,118,32,0
cmm_L_str_52:
        db 45,105,32,0
cmm_L_str_53:
        db 45,101,105,32,0
cmm_L_str_54:
        db 45,101,115,32,0
cmm_L_str_55:
        db 45,101,111,32,0
cmm_L_str_56:
        db 45,101,32,0
cmm_L_str_57:
        db 45,116,101,115,116,32,0
cmm_L_str_58:
        db 45,116,101,115,116,0
cmm_L_str_59:
        db 104,116,116,112,58,47,47,107,111,108,105,98,114,105,111,115,46,111,114,103,47,115,112,101,101,100,116,101,115,116,47,49,48,48,77,66,46,122,105,112,0
cmm_L_str_60:
        db 104,116,116,112,58,47,47,0
cmm_L_str_61:
        db 1 dup 0
        align 8
_ZZL11edit_canvasmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_62:
        db 47,70,79,78,84,83,47,67,74,75,49,54,46,82,65,87,0
cmm_L_str_63:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
cmm_L_str_64:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
cmm_L_str_65:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
cmm_L_str_66:
        db 80,97,116,104,83,104,111,119,95,112,114,101,112,97,114,101,0
cmm_L_str_67:
        db 80,97,116,104,83,104,111,119,95,100,114,97,119,0
        align 8
_ZZL13PathShow_drawmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
cmm_L_str_68:
        db 114,101,115,112,111,110,115,101,95,116,97,114,103,101,116,0
cmm_L_str_69:
        db 47,76,73,66,47,76,73,66,73,78,73,46,75,54,52,0
cmm_L_str_70:
        db 108,105,98,95,105,110,105,116,0
cmm_L_str_71:
        db 105,110,105,95,103,101,116,95,115,116,114,0
cmm_L_str_72:
        db 105,110,105,95,103,101,116,95,105,110,116,0
cmm_L_str_73:
        db 105,110,105,95,115,101,116,95,115,116,114,0
cmm_L_str_74:
        db 105,110,105,95,115,101,116,95,105,110,116,0
cmm_L_str_75:
        db 105,110,105,95,103,101,116,95,99,111,108,111,114,0
cmm_L_str_76:
        db 105,110,105,95,101,110,117,109,95,107,101,121,115,0
cmm_L_str_77:
        db 105,110,105,95,101,110,117,109,95,115,101,99,116,105,111,110,115,0
cmm_L_str_78:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_79:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_80:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_81:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_82:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_83:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_84:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_85:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_86:
        db 47,76,73,66,47,72,84,84,80,46,75,54,52,0
cmm_L_str_87:
        db 112,114,101,112,97,114,101,0
cmm_L_str_88:
        db 115,116,97,114,116,0
cmm_L_str_89:
        db 114,101,99,101,105,118,101,0
cmm_L_str_90:
        db 115,116,111,112,0
cmm_L_str_91:
        db 47,107,111,108,105,98,114,105,111,115,47,115,101,116,116,105,110,103,115,47,0
cmm_L_str_92:
        db 47,115,121,115,47,83,69,84,84,73,78,71,83,47,0
cmm_L_str_93:
        db 47,83,69,84,84,73,78,71,83,47,0
        align 16
cmm_L__const__ZL11cmm_get_iniILm256EEPcRAT__cPKc_dirs:
        dq cmm_L_str_91
        dq cmm_L_str_92
        dq cmm_L_str_93
cmm_L_str_94:
        db 65,99,99,101,112,116,45,76,97,110,103,117,97,103,101,58,32,101,110,10,0
cmm_L_str_95:
        db 72,111,115,116,0
cmm_L_str_96:
        db 67,111,110,110,101,99,116,105,111,110,0
cmm_L_str_97:
        db 67,111,110,116,101,110,116,45,76,101,110,103,116,104,0
cmm_L_str_98:
        db 84,114,97,110,115,102,101,114,45,69,110,99,111,100,105,110,103,0
cmm_L_str_99:
        db 67,111,110,116,101,110,116,45,84,121,112,101,58,32,97,112,112,108,105,99,97,116,105,111,110,47,120,45,119,119,119,45,102,111,114,109,45,117,114,108,101,110,99,111,100,101,100,13,10,67,111,110,116,101,110,116,45,76,101,110,103,116,104,58,32,0
cmm_L_str_100:
        db 97,100,111,112,116,0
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
        dd 4095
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
        align 16
        _ZL16open_dialog_path = cmm_rw + ($ - cmm_initial)
        db 47,115,121,115,47,70,105,108,101,32,77,97,110,97,103,101,114,115,47,79,80,69,78,68,73,65,76,0
        align 8
        destination_dialog = cmm_rw + ($ - cmm_initial)
        dd 2
        db 4 dup 0
        dq 0
        dq 0
        dq 0
        dq chosen_dir
        dq 4096
        dq 0
        dq _ZL16open_dialog_path
        dq _Z10DrawWindowv
        dd 0
        db 4 dup 0
        dq chosen_path
        dq 4096
        dq chosen_leaf
        dq 1024
        dq 0
        dw 420
        dw 0
        dw 320
        dw 0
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
        rb 4097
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
        align 4
web:
        rb 4100
from_web:
        db 0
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
        align 16
save_dir:
        rb 4096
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
        align 4
image_action:
        dd 0
        align 16
test_result:
        rb 80
        align 8
start_time:
        dq 0
        align 8
last_draw:
        dq 0
        align 16
chosen_path:
        rb 4096
        align 16
chosen_dir:
        rb 4096
        align 16
chosen_leaf:
        rb 1024
        align 4
_ZL12key_scancode:
        rb 4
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
        align 4
_ZL11key_editbox:
        rb 4
        align 8
_ZL7cmm_box:
        rb 64
        align 8
_ZZL14cmm_wide_glyphjE5tiles:
        rb 8
        align 1
_ZZL14cmm_wide_glyphjE5tried:
        rb 1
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
        align 8
_ZL8cmm_proc:
        rb 9384
        align 8
_ZZL16PathShow_preparemE7prepare:
        rb 8
        align 8
_ZZL13PathShow_drawmE4draw:
        rb 8
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
        align 8
_ZL8cmm_http:
        rb 56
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
